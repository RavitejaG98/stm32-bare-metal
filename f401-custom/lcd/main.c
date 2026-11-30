/* LCD test: show a name on the 16x2 LCD (custom STM32F401 board) */

#include "systick.h"
#include "lcd.h"

int main(void)
{
    /* FIRST: LCD delays need the 1 ms tick running (no callback needed) */
    systick_tick_start(1000U, 0);
    lcd_gpio_init();
    lcd_init();

    lcd_goto(0, 0);
    lcd_print("Hello,");     /* line 1 */

    lcd_goto(1, 0);
    lcd_print("Your Name");  /* line 2: put your name here (max 16 chars) */

    while (1)
    {
    }
}
