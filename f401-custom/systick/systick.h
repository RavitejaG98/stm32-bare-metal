/*
 * systick.h - Bare-metal SysTick driver for Cortex-M4 (STM32F401)
 *
 * Four ways to use the SysTick timer:
 *
 *   1. Polling one-shot     systick_delay_us()     blocking busy-wait delay
 *   2. Interrupt one-shot   systick_oneshot_us()   callback once after N us
 *   3. Polling periodic     systick_poll_start() + systick_poll_expired()
 *   4. Interrupt periodic   systick_tick_start()   callback every N ms
 *
 * SysTick is a single timer, so only ONE mode can be active at a time.
 * Starting any mode (including systick_delay_us) stops the previous one.
 *
 * Usage in another project:
 *   - Don't copy these files. Add ..\systick\systick.c to the Keil source
 *     group and add ..\systick to Options for Target -> C/C++ -> Include
 *     Paths (see f401-custom/lcd for an example).
 *   - If the core clock is not the 16 MHz HSI reset default, define
 *     SYSTICK_CLK_HZ (e.g. in Options for Target -> C/C++ -> Define:
 *     SYSTICK_CLK_HZ=84000000). It must be a multiple of 1 MHz.
 *   - systick.c defines SysTick_Handler(), so the project must not
 *     define its own.
 */
#ifndef SYSTICK_H
#define SYSTICK_H

#include <stdint.h>

#ifndef SYSTICK_CLK_HZ
#define SYSTICK_CLK_HZ  16000000UL   /* HSI, no PLL (reset default) */
#endif

/* 1. Polling one-shot: busy-wait for 'us' microseconds.
 *    Any length works; delays over the 24-bit limit are split into chunks. */
void     systick_delay_us(uint32_t us);

/* 2. Interrupt one-shot: call 'cb' once, from the SysTick interrupt,
 *    'us' microseconds from now. Returns immediately. */
void     systick_oneshot_us(uint32_t us, void (*cb)(void));

/* 3. Polling periodic: start a free-running period of 'period_ms'. */
void     systick_poll_start(uint32_t period_ms);

/*    Returns 1 once per elapsed period, otherwise 0. Call it more often
 *    than once per period; it cannot report more than one missed period. */
int      systick_poll_expired(void);

/* 4. Interrupt periodic: call 'cb' every 'period_ms' milliseconds from the
 *    SysTick interrupt. 'cb' may be 0 to use only systick_millis(). */
void     systick_tick_start(uint32_t period_ms, void (*cb)(void));

/* Milliseconds counted since systick_tick_start() or systick_poll_start().
 * Tick mode: advances every 1 ms in the interrupt.
 * Poll mode: advances only when systick_poll_expired() sees a wrap. */
uint32_t systick_millis(void);

/* Stop SysTick, disable its interrupt and clear any pending request. */
void     systick_stop(void);

#endif /* SYSTICK_H */
