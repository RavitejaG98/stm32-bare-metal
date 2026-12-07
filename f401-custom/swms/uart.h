#ifndef UART_H
#define UART_H

/* Raayan Mini UART driver, interrupt-driven receive
 *   UART2: PA2 TX, PA3 RX (AF7) -> PC via USB-TTL
 *   UART6: PC6 TX, PC7 RX (AF8) -> on-board ESP8266
 *   115200 baud, 8N1, 16 MHz bus clock
 *
 * Received bytes are stored by an interrupt into a ring buffer, so nothing
 * is lost while main() is busy sending. get_char/available read from that
 * buffer, so the function names and behaviour are the same as before.
 */

/* ---- UART2: PC ---- */
void UART2_init(void);
void UART2_send_char(char c);
void UART2_send_string(const char *s);
char UART2_get_char(void);       /* waits until a byte is in the buffer */
int  UART2_available(void);      /* 1 if the buffer holds a byte        */

/* ---- UART6: ESP8266 ---- */
void UART6_init(void);
void UART6_send_char(char c);
void UART6_send_string(const char *s);
char UART6_get_char(void);
int  UART6_available(void);

#endif