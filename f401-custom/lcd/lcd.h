#ifndef LCD_H
#define LCD_H

/* 16x2 HD44780 LCD, 4-bit mode (Raayan Mini)
 *   PB0-PB3 -> D4-D7, PB4 RS, PB5 RW, PB8 EN
 * Needs systick_init() to have run first (uses delay_ms).
 */

void lcd_port_init(void);
void lcd_init(void);
void lcd_cmd(unsigned char c);
void lcd_data(unsigned char d);
void lcd_printer(const char *s);
void lcd_line(unsigned char line, const char *s);   /* line 0/1, padded to 16 */

#endif