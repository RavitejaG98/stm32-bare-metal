#include "timebase.h"
#include "systick.h"

void timebase_init(void)
{
    systick_tick_start(1U, 0);              /* 1 ms interrupt, no callback */
}

uint32_t millis(void)
{
    return systick_millis();
}

void delay_ms(uint32_t ms)
{
    uint32_t start = systick_millis();

    while ((systick_millis() - start) < ms) /* unsigned subtraction: safe */
    {                                       /* across 32-bit wraparound   */
    }
}
