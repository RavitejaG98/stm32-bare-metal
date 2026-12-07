/*
 * uart.h - USART driver for STM32F401 (raw registers, no HAL)
 *
 * Transmit is polled (blocking). Receive is interrupt-driven: each port
 * has a UART_RX_SIZE ring buffer filled by its USARTx_IRQHandler, so
 * bytes are not lost while main() is busy. uart.c defines
 * USART1/2/6_IRQHandler, so the project must not define its own.
 *
 * Supported ports and pins (8N1, 16x oversampling):
 *
 *   UART_1   USART1   TX PA9   RX PA10   AF7   APB2
 *   UART_2   USART2   TX PA2   RX PA3    AF7   APB1   (ST-Link VCP on Nucleo)
 *   UART_6   USART6   TX PC6   RX PC7    AF8   APB2   (e.g. ESP8266)
 *
 * Usage in another project:
 *   - Add ..\uart\uart.c to the project (don't copy it).
 *   - Add ..\uart to Options for Target -> C/C++ -> Include Paths.
 *   - #include "uart.h"
 *
 * Clock: the baud rate is worked out from UART_APB1_HZ / UART_APB2_HZ.
 * Both default to the 16 MHz HSI reset clock. If you set up the PLL,
 * define them under Options for Target -> C/C++ -> Define, e.g.
 *   UART_APB1_HZ=42000000 UART_APB2_HZ=84000000
 */
#ifndef UART_H
#define UART_H

#include <stdint.h>

#ifndef UART_APB1_HZ
#define UART_APB1_HZ  16000000UL   /* USART2 clock */
#endif
#ifndef UART_APB2_HZ
#define UART_APB2_HZ  16000000UL   /* USART1 / USART6 clock */
#endif

#ifndef UART_RX_SIZE
#define UART_RX_SIZE  256U         /* per port; must be a power of 2 */
#endif

/* port numbers */
#define UART_1  1U
#define UART_2  2U
#define UART_6  6U

/* setup */
void     uart_init(uint8_t port, uint32_t baud);    /* pins, clock, baud, TX+RX on */
void     uart_deinit(uint8_t port);                 /* turn the USART off          */

/* transmit (blocking) */
void     uart_putc(uint8_t port, char c);
void     uart_puts(uint8_t port, const char *s);
void     uart_write(uint8_t port, const uint8_t *buf, uint32_t len);
void     uart_flush(uint8_t port);                  /* wait until the last bit is out */

/* receive (from the interrupt ring buffer) */
int      uart_available(uint8_t port);              /* 1 if a byte is waiting      */
char     uart_getc(uint8_t port);                   /* blocks until a byte arrives */
void     uart_rx_clear(uint8_t port);               /* throw away buffered bytes   */
int      uart_rx_overflow(uint8_t port);            /* 1 if bytes were dropped since
                                                       the last call (buffer full) */
uint32_t uart_readline(uint8_t port, char *buf, uint32_t size, int echo);
                                                    /* reads until '\r' or '\n'; returns length */

#endif /* UART_H */
