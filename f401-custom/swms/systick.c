#include "systick.h"

/* volatile: changed inside the interrupt, read in main code */
static volatile uint32_t ms_ticks = 0;

/* Name must match the vector table in Keil's startup_stm32f401xx.s */
void SysTick_Handler(void)
{
    ms_ticks++;
}

void systick_init(void)
{
    SYST_CSR = 0;                               /* 1. stop while configuring   */
    SYST_RVR = (CPU_CLOCK_HZ / 1000U) - 1U;     /* 2. 16000 - 1 -> 1 ms        */
    SYST_CVR = 0;                               /* 3. clear count + COUNTFLAG  */
    SYST_CSR = SYST_CSR_CLKSOURCE               /* 4. CPU clock                */
             | SYST_CSR_TICKINT                 /*    interrupt at 0           */
             | SYST_CSR_ENABLE;                 /*    start  (= 7)             */
}

uint32_t millis(void)
{
    return ms_ticks;
}

void delay_ms(uint32_t ms)
{
    uint32_t start = ms_ticks;
    while ((ms_ticks - start) < ms)             /* unsigned subtraction: safe  */
    {                                           /* across 32-bit wraparound    */
    }
}