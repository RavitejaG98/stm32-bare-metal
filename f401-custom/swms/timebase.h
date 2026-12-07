#ifndef TIMEBASE_H
#define TIMEBASE_H

/* Small adapter on top of your own SysTick module (..\systick):
 * starts the 1 ms interrupt tick and gives the SWMS code the three
 * functions it uses. Only systick_tick_start() is used, so the tick
 * keeps running all the time (no one-shot calls that would stop it).
 */

#include <stdint.h>

void     timebase_init(void);       /* start the 1 ms tick (call first)  */
uint32_t millis(void);              /* ms since timebase_init()          */
void     delay_ms(uint32_t ms);     /* blocking delay, tick keeps going  */

#endif