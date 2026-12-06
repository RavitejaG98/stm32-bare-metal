/* LCD study: 16x2 HD44780 LCD demo (custom STM32F401 board)
 *
 *   PB0-PB3 -> D4-D7, PB4 RS, PB5 RW, PB8 EN
 *
 * The LCD driver is in lcd.c / lcd.h. It uses the shared SysTick
 * driver (..\systick) for its delays.
 */

#include "lcd.h"

int main(void)
{
    lcd_port_init();
    lcd_init();
    lcd_cmd(LCD_LINE1);          //which is line 1, position 0
    lcd_printer("Ravi Teja is odysseus");
    while (1)
    {
    }
}
