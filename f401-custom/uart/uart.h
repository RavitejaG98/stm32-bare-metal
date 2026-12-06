#ifndef UART_H
#define UART_H
void UART2_init(void);
void UART2_send_char(char c);
void UART2_send_string(const char *s);
char UART2_get_char(void);
int  UART2_available(void);

/* ---- UART6: ESP8266 (PC6 TX, PC7 RX) ---- */
void UART6_init(void);
void UART6_send_char(char c);
void UART6_send_string(const char *s);
char UART6_get_char(void);
int  UART6_available(void);

#endif