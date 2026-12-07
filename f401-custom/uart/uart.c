#include "uart.h"
#include "stm32f401_regs.h"

/* ---------------------------------------------------------------------
 *  Bits used
 * --------------------------------------------------------------------- */
#define SR_ORE     (1UL << 3)     /* overrun: byte lost                  */
#define SR_RXNE    (1UL << 5)     /* byte received                       */
#define SR_TXE     (1UL << 7)     /* ready for next byte to send         */

#define CR1_RE     (1UL << 2)
#define CR1_TE     (1UL << 3)
#define CR1_RXNEIE (1UL << 5)     /* NEW: interrupt when a byte arrives  */
#define CR1_UE     (1UL << 13)

/* NVIC: USART2 = IRQ 38 -> ISER1 bit 6, USART6 = IRQ 71 -> ISER2 bit 7 */
#ifndef NVIC_ISER1
#define NVIC_ISER1 (*(volatile unsigned int *)0xE000E104)
#endif
#ifndef NVIC_ISER2
#define NVIC_ISER2 (*(volatile unsigned int *)0xE000E108)
#endif

/* ---------------------------------------------------------------------
 *  Ring buffers (size must be a power of 2 so "& MASK" wraps the index)
 *
 *  The interrupt writes at head, main() reads at tail.
 *  head == tail  -> buffer empty
 * --------------------------------------------------------------------- */
#define RX_SIZE  256U
#define RX_MASK  (RX_SIZE - 1U)

static volatile char         rx2_buf[RX_SIZE];
static volatile unsigned int rx2_head = 0;
static volatile unsigned int rx2_tail = 0;

static volatile char         rx6_buf[RX_SIZE];
static volatile unsigned int rx6_head = 0;
static volatile unsigned int rx6_tail = 0;

/* =====================================================================
 *  UART2: PC
 * ===================================================================== */
void UART2_init(void)
{
    RCC_AHB1ENR |= (1UL << 0);                         /* GPIOA clock        */
    GPIOA_MODER &= ~((3UL << 4)  | (3UL << 6));        /* PA2, PA3 clear     */
    GPIOA_MODER |=  ((2UL << 4)  | (2UL << 6));        /* alternate function */
    GPIOA_AFRL  &= ~((0xFUL << 8) | (0xFUL << 12));
    GPIOA_AFRL  |=  ((7UL   << 8) | (7UL   << 12));    /* AF7 = USART2       */

    RCC_APB1ENR |= (1UL << 17);                        /* USART2 clock       */
    USART2_BRR   = (8UL << 4) | 0xBUL;                 /* 115200 @ 16 MHz    */
    USART2_CR1   = CR1_UE | CR1_TE | CR1_RE | CR1_RXNEIE;

    NVIC_ISER1   = (1UL << 6);                         /* enable IRQ 38      */
}

/* Runs automatically every time UART2 receives a byte */
void USART2_IRQHandler(void)
{
    unsigned int sr = USART2_SR;
    char c;

    if (sr & (SR_RXNE | SR_ORE))
    {
        c = (char)USART2_DR;           /* reading DR clears RXNE and ORE */

        if (((rx2_head + 1U) & RX_MASK) != rx2_tail)   /* room left?    */
        {
            rx2_buf[rx2_head] = c;
            rx2_head = (rx2_head + 1U) & RX_MASK;
        }
        /* buffer full: byte dropped (256 bytes is plenty here) */
    }
}

void UART2_send_char(char c)
{
    while (!(USART2_SR & SR_TXE))
    {
    }
    USART2_DR = (unsigned char)c;
}

void UART2_send_string(const char *s)
{
    while (*s)
    {
        UART2_send_char(*s++);
    }
}

int UART2_available(void)
{
    return (rx2_head != rx2_tail) ? 1 : 0;
}

char UART2_get_char(void)
{
    char c;

    while (rx2_head == rx2_tail)       /* wait for the interrupt to add one */
    {
    }
    c = rx2_buf[rx2_tail];
    rx2_tail = (rx2_tail + 1U) & RX_MASK;
    return c;
}

/* =====================================================================
 *  UART6: ESP8266
 * ===================================================================== */
void UART6_init(void)
{
    RCC_AHB1ENR |= (1UL << 2);                         /* GPIOC clock        */
    GPIOC_MODER &= ~((3UL << 12) | (3UL << 14));       /* PC6, PC7 clear     */
    GPIOC_MODER |=  ((2UL << 12) | (2UL << 14));       /* alternate function */
    GPIOC_AFRL  &= ~((0xFUL << 24) | (0xFUL << 28));
    GPIOC_AFRL  |=  ((8UL   << 24) | (8UL   << 28));   /* AF8 = USART6       */

    RCC_APB2ENR |= (1UL << 5);                         /* USART6 clock       */
    USART6_BRR   = (8UL << 4) | 0xBUL;                 /* 115200 @ 16 MHz    */
    USART6_CR1   = CR1_UE | CR1_TE | CR1_RE | CR1_RXNEIE;

    NVIC_ISER2   = (1UL << 7);                         /* enable IRQ 71      */
}

/* Runs automatically every time UART6 receives a byte from the ESP */
void USART6_IRQHandler(void)
{
    unsigned int sr = USART6_SR;
    char c;

    if (sr & (SR_RXNE | SR_ORE))
    {
        c = (char)USART6_DR;

        if (((rx6_head + 1U) & RX_MASK) != rx6_tail)
        {
            rx6_buf[rx6_head] = c;
            rx6_head = (rx6_head + 1U) & RX_MASK;
        }
    }
}

void UART6_send_char(char c)
{
    while (!(USART6_SR & SR_TXE))
    {
    }
    USART6_DR = (unsigned char)c;
}

void UART6_send_string(const char *s)
{
    while (*s)
    {
        UART6_send_char(*s++);
    }
}

int UART6_available(void)
{
    return (rx6_head != rx6_tail) ? 1 : 0;
}

char UART6_get_char(void)
{
    char c;

    while (rx6_head == rx6_tail)
    {
    }
    c = rx6_buf[rx6_tail];
    rx6_tail = (rx6_tail + 1U) & RX_MASK;
    return c;
}