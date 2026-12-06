/*
 * uart.c - polled USART driver for STM32F401 (see uart.h)
 *
 * Registers are taken from RM0368. USART1, USART2 and USART6 have the
 * same register layout, so each function works out the base address
 * for the port and then uses the same offsets.
 */
#include "uart.h"

#define REG(addr)        (*(volatile uint32_t *)(addr))

/* ---- RCC ---- */
#define RCC_AHB1ENR      REG(0x40023830UL)   /* bit 0 GPIOA, bit 2 GPIOC        */
#define RCC_APB1ENR      REG(0x40023840UL)   /* bit 17 USART2                   */
#define RCC_APB2ENR      REG(0x40023844UL)   /* bit 4 USART1, bit 5 USART6      */

/* ---- GPIO ---- */
#define GPIOA_BASE       0x40020000UL
#define GPIOC_BASE       0x40020800UL
#define GPIO_MODER(b)    REG((b) + 0x00UL)
#define GPIO_PUPDR(b)    REG((b) + 0x0CUL)
#define GPIO_AFRL(b)     REG((b) + 0x20UL)
#define GPIO_AFRH(b)     REG((b) + 0x24UL)

/* ---- USART ---- */
#define USART1_BASE      0x40011000UL
#define USART2_BASE      0x40004400UL
#define USART6_BASE      0x40011400UL
#define USART_SR(b)      REG((b) + 0x00UL)
#define USART_DR(b)      REG((b) + 0x04UL)
#define USART_BRR(b)     REG((b) + 0x08UL)
#define USART_CR1(b)     REG((b) + 0x0CUL)
#define USART_CR2(b)     REG((b) + 0x10UL)
#define USART_CR3(b)     REG((b) + 0x14UL)

#define SR_RXNE          (1UL << 5)
#define SR_TC            (1UL << 6)
#define SR_TXE           (1UL << 7)
#define CR1_RE           (1UL << 2)
#define CR1_TE           (1UL << 3)
#define CR1_UE           (1UL << 13)

/* base address of a port, 0 if the port number is not supported */
static uint32_t uart_base(uint8_t port)
{
    switch (port)
    {
        case UART_1: return USART1_BASE;
        case UART_2: return USART2_BASE;
        case UART_6: return USART6_BASE;
        default:     return 0UL;
    }
}

/* set one pin to alternate function af, with a pull-up (keeps RX idle high) */
static void gpio_set_af(uint32_t gpio, uint32_t pin, uint32_t af)
{
    GPIO_MODER(gpio) &= ~(3UL << (pin * 2U));
    GPIO_MODER(gpio) |=  (2UL << (pin * 2U));          /* 10 = alternate function */
    GPIO_PUPDR(gpio) &= ~(3UL << (pin * 2U));
    GPIO_PUPDR(gpio) |=  (1UL << (pin * 2U));          /* 01 = pull-up            */

    if (pin < 8U)
    {
        GPIO_AFRL(gpio) &= ~(0xFUL << (pin * 4U));
        GPIO_AFRL(gpio) |=  (af    << (pin * 4U));
    }
    else
    {
        GPIO_AFRH(gpio) &= ~(0xFUL << ((pin - 8U) * 4U));
        GPIO_AFRH(gpio) |=  (af    << ((pin - 8U) * 4U));
    }
}

void uart_init(uint8_t port, uint32_t baud)
{
    uint32_t base = uart_base(port);
    uint32_t pclk;

    if (base == 0UL || baud == 0UL)
    {
        return;
    }

    /* 1. clocks + pins */
    if (port == UART_1)
    {
        RCC_AHB1ENR |= (1UL << 0);                     /* GPIOA  */
        RCC_APB2ENR |= (1UL << 4);                     /* USART1 */
        gpio_set_af(GPIOA_BASE, 9U,  7UL);             /* PA9  TX */
        gpio_set_af(GPIOA_BASE, 10U, 7UL);             /* PA10 RX */
        pclk = UART_APB2_HZ;
    }
    else if (port == UART_2)
    {
        RCC_AHB1ENR |= (1UL << 0);                     /* GPIOA  */
        RCC_APB1ENR |= (1UL << 17);                    /* USART2 */
        gpio_set_af(GPIOA_BASE, 2U, 7UL);              /* PA2 TX */
        gpio_set_af(GPIOA_BASE, 3U, 7UL);              /* PA3 RX */
        pclk = UART_APB1_HZ;
    }
    else
    {
        RCC_AHB1ENR |= (1UL << 2);                     /* GPIOC  */
        RCC_APB2ENR |= (1UL << 5);                     /* USART6 */
        gpio_set_af(GPIOC_BASE, 6U, 8UL);              /* PC6 TX */
        gpio_set_af(GPIOC_BASE, 7U, 8UL);              /* PC7 RX */
        pclk = UART_APB2_HZ;
    }

    /* 2. frame format: 8 data bits, no parity, 1 stop bit, no flow control */
    USART_CR1(base) = 0UL;                             /* UE off while setting up */
    USART_CR2(base) = 0UL;
    USART_CR3(base) = 0UL;

    /* 3. baud rate. With 16x oversampling BRR = pclk / baud, where the low
     *    4 bits are the fraction (in 1/16ths) and the rest the mantissa.
     *    Adding baud/2 rounds to the nearest value.
     *    16 MHz / 115200 = 138.9 -> 139 = 0x8B (mantissa 8, fraction 11). */
    USART_BRR(base) = (pclk + (baud / 2UL)) / baud;

    /* 4. enable transmitter, receiver and the USART */
    USART_CR1(base) = CR1_UE | CR1_TE | CR1_RE;
}

void uart_deinit(uint8_t port)
{
    uint32_t base = uart_base(port);

    if (base == 0UL)
    {
        return;
    }
    uart_flush(port);
    USART_CR1(base) = 0UL;
}

void uart_putc(uint8_t port, char c)
{
    uint32_t base = uart_base(port);

    if (base == 0UL)
    {
        return;
    }
    while (!(USART_SR(base) & SR_TXE))                 /* wait for empty TX register */
    {
    }
    USART_DR(base) = (uint8_t)c;
}

void uart_puts(uint8_t port, const char *s)
{
    while (*s != '\0')
    {
        uart_putc(port, *s);
        s++;
    }
}

void uart_write(uint8_t port, const uint8_t *buf, uint32_t len)
{
    uint32_t i;

    for (i = 0U; i < len; i++)
    {
        uart_putc(port, (char)buf[i]);
    }
}

void uart_flush(uint8_t port)
{
    uint32_t base = uart_base(port);

    if (base == 0UL)
    {
        return;
    }
    while (!(USART_SR(base) & SR_TC))                  /* wait for transmission complete */
    {
    }
}

int uart_available(uint8_t port)
{
    uint32_t base = uart_base(port);

    if (base == 0UL)
    {
        return 0;
    }
    return (USART_SR(base) & SR_RXNE) ? 1 : 0;
}

char uart_getc(uint8_t port)
{
    uint32_t base = uart_base(port);

    if (base == 0UL)
    {
        return '\0';
    }
    while (!(USART_SR(base) & SR_RXNE))                /* wait for a byte */
    {
    }
    /* reading SR then DR also clears an overrun error (ORE) */
    return (char)(USART_DR(base) & 0xFFUL);
}

uint32_t uart_readline(uint8_t port, char *buf, uint32_t size, int echo)
{
    uint32_t len = 0U;
    char c;

    if (buf == 0 || size == 0U)
    {
        return 0U;
    }

    while (1)
    {
        c = uart_getc(port);

        if (c == '\r' || c == '\n')
        {
            if (len == 0U && c == '\n')
            {
                continue;                              /* skip the '\n' of a "\r\n" pair */
            }
            break;
        }

        if (c == '\b' || c == 0x7F)                    /* backspace / delete */
        {
            if (len > 0U)
            {
                len--;
                if (echo)
                {
                    uart_puts(port, "\b \b");
                }
            }
            continue;
        }

        if (len < size - 1U)                           /* keep room for '\0' */
        {
            buf[len] = c;
            len++;
            if (echo)
            {
                uart_putc(port, c);
            }
        }
    }

    buf[len] = '\0';
    if (echo)
    {
        uart_puts(port, "\r\n");
    }
    return len;
}
