/* LCD study: write the 16x2 HD44780 LCD driver here (custom STM32F401 board)
 *
 *   PB0-PB3 -> D4-D7, PB4 RS, PB5 RW, PB8 EN
 *
 * The shared SysTick driver (..\systick) is already linked in, e.g.
 *   systick_tick_start(1000U, 0);  then use systick_millis() for delays.
 */

#include "systick.h"

int main(void)
{
    while (1)
    {
    }
}
