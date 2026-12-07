#include "timebase.h"
#include "systick.h"          /* the reference module in this folder */

void timebase_init(void)
{
    systick_init();           /* 1 ms tick; delay_ms() and millis()
                                 come from systick.c                  */
}