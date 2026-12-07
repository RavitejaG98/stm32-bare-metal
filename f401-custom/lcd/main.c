/* LCD study: 16x2 HD44780 LCD demo (custom STM32F401 board)
 *
 *   PB0-PB3 -> D4-D7, PB4 RS, PB5 RW, PB8 EN
 *
 * The LCD driver is in lcd.c / lcd.h. It uses the shared timebase
 * (..\systick\timebase.c) for its delays.
 */

#include "timebase.h"
#include "lcd.h"

int main(void)
{
    timebase_init();             /* 1 ms tick first: the LCD delays need it */
    lcd_port_init();
    lcd_init();
    lcd_cmd(0x80);               //which is line 1, position 0
    lcd_printer("Ravi Teja is odysseus");
    while (1)
    {
    }
}
