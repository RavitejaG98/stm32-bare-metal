#include "lcd.h"
#include "timebase.h"
#include "stm32f401_regs.h"

#define LCD_RS  4
#define LCD_RW  5
#define LCD_EN  8

void lcd_port_init(void)
{
    RCC_AHB1ENR |= (1UL << 1);                               /* GPIOB clock */

    GPIOB_MODER &= ~((3UL << 0) | (3UL << 2) | (3UL << 4) | (3UL << 6) |
                     (3UL << 8) | (3UL << 10) | (3UL << 16));
    GPIOB_MODER |=  ((1UL << 0) | (1UL << 2) | (1UL << 4) | (1UL << 6) |
                     (1UL << 8) | (1UL << 10) | (1UL << 16)); /* outputs    */

    /* all LCD lines low, RW low forever (write only) */
    GPIOB_BSRR = (0x3FUL | (1UL << LCD_EN)) << 16;
}

static void lcd_nibble(unsigned char n)
{
    GPIOB_BSRR = ((~n & 0x0FUL) << 16) | (n & 0x0FUL);       /* data PB0-3 */
    GPIOB_BSRR = (1UL << LCD_EN);                            /* EN high     */
    delay_ms(1);
    GPIOB_BSRR = (1UL << (LCD_EN + 16));                     /* EN low      */
}

static void lcd_byte(unsigned char b)
{
    lcd_nibble(b >> 4);
    lcd_nibble(b & 0x0F);
    delay_ms(2);
}

void lcd_cmd(unsigned char c)
{
    GPIOB_BSRR = (1UL << (LCD_RS + 16));                     /* RS = 0      */
    lcd_byte(c);
}

void lcd_data(unsigned char d)
{
    GPIOB_BSRR = (1UL << LCD_RS);                            /* RS = 1      */
    lcd_byte(d);
}

void lcd_init(void)
{
    delay_ms(50);
    GPIOB_BSRR = (1UL << (LCD_RS + 16));
    lcd_nibble(0x3); delay_ms(5);
    lcd_nibble(0x3); delay_ms(1);
    lcd_nibble(0x3); delay_ms(1);
    lcd_nibble(0x2); delay_ms(1);                            /* 4-bit mode  */

    lcd_cmd(0x28);                                           /* 2 lines     */
    lcd_cmd(0x0C);                                           /* display on  */
    lcd_cmd(0x06);                                           /* entry mode  */
    lcd_cmd(0x01);                                           /* clear       */
    delay_ms(2);
}

void lcd_printer(const char *s)
{
    while (*s)
    {
        lcd_data((unsigned char)*s++);
    }
}

/* Write a whole line and pad with spaces, so old text never stays behind */
void lcd_line(unsigned char line, const char *s)
{
    unsigned char n = 0;

    lcd_cmd(line ? 0xC0 : 0x80);
    while (*s && n < 16)
    {
        lcd_data((unsigned char)*s++);
        n++;
    }
    while (n < 16)
    {
        lcd_data(' ');
        n++;
    }
}