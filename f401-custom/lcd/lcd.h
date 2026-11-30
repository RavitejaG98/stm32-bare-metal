#ifndef LCD_H
#define LCD_H

/* 16x2 HD44780 LCD, 4-bit mode, custom STM32F401 board
 *   PB0-PB3 -> D4-D7
 *   PB4 RS, PB5 RW, PB8 EN
 *
 * Timing uses systick_millis() from systick.c, so start the SysTick
 * 1 ms tick (systick_tick_start) before calling lcd_init().
 */

void lcd_gpio_init(void);
void lcd_init(void);
void lcd_cmd(unsigned char c);
void lcd_data(unsigned char d);
void lcd_print(const char *s);
void lcd_goto(unsigned char line, unsigned char pos);   /* line 0 or 1, pos 0-15 */
void lcd_clear(void);

#endif
