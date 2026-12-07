#ifndef TIMEBASE_H
#define TIMEBASE_H

/* Simple 1 ms timebase on top of the shared SysTick driver (systick.c).
 *
 * timebase_init() starts SysTick in interrupt-periodic mode and leaves it
 * running, so millis() and delay_ms() work everywhere (LCD, Wi-Fi, ...).
 *
 * Usage in another project:
 *   - add ..\systick\systick.c and ..\systick\timebase.c to the project
 *   - add ..\systick to the include path
 *   - call timebase_init() first in main()
 *
 * Don't call the other SysTick modes (systick_delay_us, systick_oneshot_us,
 * systick_poll_start) after timebase_init(): SysTick is a single timer, so
 * starting another mode stops this tick and delay_ms() would hang.
 */

#include <stdint.h>

void     timebase_init(void);       /* start the 1 ms tick (call first)  */
uint32_t millis(void);              /* ms since timebase_init()          */
void     delay_ms(uint32_t ms);     /* blocking delay, tick keeps going  */

#endif
