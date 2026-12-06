#ifndef LCD_H
#define LCD_H

/* 16x2 HD44780 LCD driver, 4-bit mode (custom STM32F401 board)
 *
 *   PB0-PB3 -> D4-D7
 *   PB4 -> RS, PB5 -> RW (held low, write only), PB8 -> EN
 *
 * Delays use systick_delay_us() from the shared SysTick driver (..\systick).
 */

void lcd_port_init(void);              /* GPIOB clock + pins as outputs     */
void lcd_init(void);                   /* power-up wake-up + 4-bit setup    */
void lcd_cmd(unsigned char c);         /* send a command (RS = 0)           */
void lcd_data(unsigned char c);        /* send one character (RS = 1)       */
void lcd_printer(const char *s);       /* print a string at the cursor      */

/* Useful lcd_cmd() values */
#define LCD_CLEAR        0x01
#define LCD_LINE1        0x80          /* line 1, position 0 (+ pos 0-15)   */
#define LCD_LINE2        0xC0          /* line 2, position 0 (+ pos 0-15)   */

#endif /* LCD_H */
