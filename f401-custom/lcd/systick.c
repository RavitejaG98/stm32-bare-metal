/*
 * systick.c - Bare-metal SysTick driver for Cortex-M4 (STM32F401)
 *
 * Register reference: PM0214 Cortex-M4 Programming Manual, section 4.5.
 */
#include "systick.h"

/* ---- SysTick registers ------------------------------------------------ */
#define STK_CTRL   (*(volatile uint32_t *)0xE000E010UL)
#define STK_LOAD   (*(volatile uint32_t *)0xE000E014UL)
#define STK_VAL    (*(volatile uint32_t *)0xE000E018UL)

/* Interrupt Control and State Register, for clearing a pending SysTick */
#define SCB_ICSR   (*(volatile uint32_t *)0xE000ED04UL)
#define ICSR_PENDSTCLR    (1UL << 25)

#define CTRL_ENABLE       (1UL << 0)
#define CTRL_TICKINT      (1UL << 1)
#define CTRL_CLKSOURCE    (1UL << 2)    /* 1 = processor clock (AHB)  */
#define CTRL_COUNTFLAG    (1UL << 16)   /* cleared when CTRL is read  */

#define STK_MAX_TICKS     0x01000000UL  /* 24-bit counter: LOAD+1 max  */

#define TICKS_PER_US      (SYSTICK_CLK_HZ / 1000000UL)
#define TICKS_PER_MS      (SYSTICK_CLK_HZ / 1000UL)

typedef enum {
    MODE_IDLE = 0,
    MODE_ONESHOT,   /* 2 interrupt one-shot  */
    MODE_POLL,      /* 3 polling periodic    */
    MODE_TICK       /* 4 interrupt periodic  */
} systick_mode_t;

static volatile systick_mode_t s_mode = MODE_IDLE;
static volatile uint32_t       s_millis;

/* interrupt one-shot */
static volatile uint64_t s_remaining;     /* ticks still to wait         */
static volatile uint32_t s_chunk;         /* ticks in the running chunk  */
static void (*volatile   s_oneshot_cb)(void);

/* polling periodic */
static uint32_t s_wraps_per_period;       /* counter wraps per period    */
static uint32_t s_wraps;
static uint32_t s_ms_per_wrap;

/* interrupt periodic */
static uint32_t          s_period_ms;
static volatile uint32_t s_ms_count;
static void (*volatile   s_tick_cb)(void);

/* Program and start the counter: 'ticks' counts per wrap (1..2^24). */
static void stk_start(uint32_t ticks, uint32_t use_irq)
{
    STK_CTRL = 0;
    STK_LOAD = ticks - 1UL;
    STK_VAL  = 0;                         /* also clears COUNTFLAG */
    STK_CTRL = CTRL_CLKSOURCE | CTRL_ENABLE | (use_irq ? CTRL_TICKINT : 0UL);
}

void systick_stop(void)
{
    STK_CTRL = 0;
    SCB_ICSR = ICSR_PENDSTCLR;
    s_mode   = MODE_IDLE;
}

/* ---- 1. Polling one-shot ---------------------------------------------- */
void systick_delay_us(uint32_t us)
{
    uint64_t remaining = (uint64_t)us * TICKS_PER_US;
    uint32_t chunk;

    systick_stop();

    while (remaining > 0) {
        chunk = (remaining > STK_MAX_TICKS) ? STK_MAX_TICKS : (uint32_t)remaining;
        stk_start(chunk, 0);
        while ((STK_CTRL & CTRL_COUNTFLAG) == 0) {
            /* busy-wait */
        }
        remaining -= chunk;
    }

    STK_CTRL = 0;
}

/* ---- 2. Interrupt one-shot -------------------------------------------- */
void systick_oneshot_us(uint32_t us, void (*cb)(void))
{
    uint64_t total = (uint64_t)us * TICKS_PER_US;

    systick_stop();

    if (total == 0) {                     /* nothing to wait for */
        if (cb) cb();
        return;
    }

    s_oneshot_cb = cb;
    s_remaining  = total;
    s_chunk      = (total > STK_MAX_TICKS) ? STK_MAX_TICKS : (uint32_t)total;
    s_mode       = MODE_ONESHOT;
    stk_start(s_chunk, 1);
}

/* ---- 3. Polling periodic ---------------------------------------------- */
void systick_poll_start(uint32_t period_ms)
{
    uint32_t max_ms = STK_MAX_TICKS / TICKS_PER_MS;   /* 1048 ms @ 16 MHz */
    uint32_t d;

    systick_stop();

    if (period_ms == 0) {
        return;
    }

    /* Split the period into equal wraps that fit in 24 bits: use the
     * largest divisor of period_ms that is <= max_ms, so timing is exact. */
    d = (period_ms < max_ms) ? period_ms : max_ms;
    while (period_ms % d != 0) {
        d--;
    }

    s_ms_per_wrap      = d;
    s_wraps_per_period = period_ms / d;
    s_wraps            = 0;
    s_millis           = 0;
    s_mode             = MODE_POLL;
    stk_start(d * TICKS_PER_MS, 0);
}

int systick_poll_expired(void)
{
    if (s_mode != MODE_POLL) {
        return 0;
    }
    if ((STK_CTRL & CTRL_COUNTFLAG) == 0) {   /* reading clears the flag */
        return 0;
    }

    s_millis += s_ms_per_wrap;
    if (++s_wraps >= s_wraps_per_period) {
        s_wraps = 0;
        return 1;
    }
    return 0;
}

/* ---- 4. Interrupt periodic -------------------------------------------- */
void systick_tick_start(uint32_t period_ms, void (*cb)(void))
{
    systick_stop();

    if (period_ms == 0) {
        return;
    }

    /* Interrupt every 1 ms so systick_millis() has 1 ms resolution and
     * any period length works. */
    s_tick_cb   = cb;
    s_period_ms = period_ms;
    s_ms_count  = 0;
    s_millis    = 0;
    s_mode      = MODE_TICK;
    stk_start(TICKS_PER_MS, 1);
}

uint32_t systick_millis(void)
{
    return s_millis;                      /* 32-bit read is atomic */
}

/* ---- Interrupt handler (overrides the weak one in the startup file) --- */
void SysTick_Handler(void)
{
    void (*cb)(void);

    if (s_mode == MODE_TICK) {
        s_millis++;
        if (++s_ms_count >= s_period_ms) {
            s_ms_count = 0;
            cb = s_tick_cb;
            if (cb) cb();
        }
    } else if (s_mode == MODE_ONESHOT) {
        s_remaining -= s_chunk;
        if (s_remaining == 0) {
            cb = s_oneshot_cb;
            systick_stop();
            if (cb) cb();                 /* may start a new mode */
        } else {
            /* Load the next chunk. Restarting adds a few cycles of
             * interrupt latency per chunk (only for waits > ~1.05 s). */
            s_chunk = (s_remaining > STK_MAX_TICKS) ? STK_MAX_TICKS
                                                    : (uint32_t)s_remaining;
            stk_start(s_chunk, 1);
        }
    } else {
        systick_stop();                   /* stray interrupt */
    }
}
