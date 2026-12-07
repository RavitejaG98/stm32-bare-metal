#ifndef SYSTICK_H
#define SYSTICK_H

#include <stdint.h>

/* ---- SysTick registers (Cortex-M4 core, System Control Space) ---- */
#define SYST_CSR    (*(volatile uint32_t *)0xE000E010)  /* Control & Status  */
#define SYST_RVR    (*(volatile uint32_t *)0xE000E014)  /* Reload value      */
#define SYST_CVR    (*(volatile uint32_t *)0xE000E018)  /* Current value     */

/* CSR bits */
#define SYST_CSR_ENABLE     (1U << 0)
#define SYST_CSR_TICKINT    (1U << 1)
#define SYST_CSR_CLKSOURCE  (1U << 2)    /* 1 = CPU clock, 0 = CPU/8 */
#define SYST_CSR_COUNTFLAG  (1U << 16)

#define CPU_CLOCK_HZ        16000000UL   /* default HSI, no PLL */

void     systick_init(void);             /* 1 ms tick, interrupt mode     */
void     delay_ms(uint32_t ms);          /* blocking delay                */
uint32_t millis(void);                   /* ms since systick_init()       */

#endif