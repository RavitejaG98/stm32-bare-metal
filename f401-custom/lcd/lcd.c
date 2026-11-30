#include "lcd.h"
#include "systick.h"

#define RCC_AHB1ENR   (*(volatile unsigned int *) 0x40023830)
#define GPIOB_MODER   (*(volatile unsigned int *) 0x40020400)
#define GPIOB_BSRR    (*(volatile unsigned int *) 0x40020418)

#define LCD_RS   4
#define LCD_RW   5
#define LCD_EN   8

/* Wait at least 'ms' milliseconds using systick_millis().
 * Needs systick_tick_start() running (see main.c). The +1 makes sure a
 * full 1 ms passes even if a tick lands right after 'start' is read. */
static void delay_ms(uint32_t ms)
{
    uint32_t start = systick_millis();
    while ((systick_millis() - start) < ms + 1U) {
        /* unsigned subtraction stays correct across wraparound */
    }
}

/* ---------- GPIO setup ---------- */
void lcd_gpio_init(void)
{
    RCC_AHB1ENR |= (1 << 1);                       /* GPIOB clock on        */

    /* PB0-PB5 and PB8 as outputs (01) */
    GPIOB_MODER &= ~(0xFFF | (0x3 << 16));
    GPIOB_MODER |=  (0x555 | (0x1 << 16));

    /* all LCD lines low; RW stays low forever (write only) */
    GPIOB_BSRR = ((0x0F | (1 << LCD_RS) | (1 << LCD_RW) | (1 << LCD_EN)) << 16);
}

/* ---------- low level ---------- */
static void lcd_nibble(unsigned char n)
{
    GPIOB_BSRR = ((~n & 0x0F) << 16) | (n & 0x0F); /* data on PB0-PB3       */
    GPIOB_BSRR = (1 << LCD_EN);                    /* EN high               */
    delay_ms(1);
    GPIOB_BSRR = (1 << (LCD_EN + 16));             /* EN low -> LCD latches */
}

static void lcd_byte(unsigned char b)
{
    lcd_nibble(b >> 4);                            /* high nibble first     */
    lcd_nibble(b & 0x0F);                          /* then low nibble       */
    delay_ms(2);                                   /* let LCD execute       */
}

void lcd_cmd(unsigned char c)
{
    GPIOB_BSRR = (1 << (LCD_RS + 16));             /* RS = 0 -> command     */
    lcd_byte(c);
}

void lcd_data(unsigned char d)
{
    GPIOB_BSRR = (1 << LCD_RS);                    /* RS = 1 -> character   */
    lcd_byte(d);
}

/* ---------- init ---------- */
void lcd_init(void)
{
    delay_ms(50);                                  /* LCD power-up time     */

    GPIOB_BSRR = (1 << (LCD_RS + 16));             /* RS = 0 for wake-up    */
    lcd_nibble(0x3); delay_ms(5);                  /* 8-bit wake-up x3      */
    lcd_nibble(0x3); delay_ms(1);
    lcd_nibble(0x3); delay_ms(1);
    lcd_nibble(0x2); delay_ms(1);                  /* switch to 4-bit       */

    lcd_cmd(0x28);                                 /* 4-bit, 2 lines, 5x8   */
    lcd_cmd(0x0C);                                 /* display on, no cursor */
    lcd_cmd(0x06);                                 /* cursor moves right    */
    lcd_cmd(0x01);                                 /* clear                 */
    delay_ms(2);                                   /* clear is slow         */
}

/* ---------- helpers ---------- */
void lcd_print(const char *s)
{
    while (*s)
        lcd_data(*s++);
}

void lcd_goto(unsigned char line, unsigned char pos)
{
    lcd_cmd((line ? 0xC0 : 0x80) + pos);
}

void lcd_clear(void)
{
    lcd_cmd(0x01);
    delay_ms(2);
}
