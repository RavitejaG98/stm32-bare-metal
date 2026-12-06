/*
 * UART demo: line echo on USART2 (PA2 TX, PA3 RX), 115200 8N1.
 *
 * Open a serial terminal on the ST-Link virtual COM port (or a USB-TTL
 * adapter on PA2/PA3), type a line and press Enter. The board echoes
 * each key as you type and then sends the whole line back.
 */
#include "uart.h"

#define CONSOLE  UART_2

int main(void)
{
    char     line[100];
    uint32_t len;

    uart_init(CONSOLE, 115200UL);
    uart_puts(CONSOLE, "\r\nUART ready. Type a line and press Enter.\r\n");

    while (1)
    {
        uart_puts(CONSOLE, "> ");
        len = uart_readline(CONSOLE, line, sizeof(line), 1);

        if (len > 0U)
        {
            uart_puts(CONSOLE, "You typed: ");
            uart_puts(CONSOLE, line);
            uart_puts(CONSOLE, "\r\n");
        }
    }
}
