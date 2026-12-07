/*
 * esp8266.h - ESP8266 AT-command driver (station mode, one TCP connection)
 *
 * Built on the shared drivers:
 *   ..\uart\uart.c        interrupt-driven receive, so no reply is lost
 *   ..\systick\systick.c  systick_millis() for the timeouts
 *
 * Usage in another project:
 *   - add ..\esp8266\esp8266.c, ..\uart\uart.c and ..\systick\systick.c
 *   - add ..\esp8266;..\uart;..\systick to the include path
 *   - call systick_tick_start() before any esp_ function (timeouts need it)
 *
 * Every function that talks to the ESP has a timeout and returns one of
 * the ESP_ codes below, so a missing module or a wrong password never
 * hangs the program.
 *
 * Typical sequence:
 *   esp_init(UART_6, 115200, UART_2);          ESP on USART6, debug on USART2
 *   esp_start();                               AT, ATE0, CWMODE=1
 *   esp_join("ssid", "password");              AT+CWJAP
 *   esp_tcp_send("1.2.3.4", 80, req, len);     CIPSTART, CIPSEND, data, CIPCLOSE
 */
#ifndef ESP8266_H
#define ESP8266_H

#include <stdint.h>

/* return codes */
#define ESP_OK            0
#define ESP_ERR_NO_ESP    1   /* no answer to "AT"                         */
#define ESP_ERR_JOIN      2   /* could not join the Wi-Fi network          */
#define ESP_ERR_CONNECT   3   /* could not open the TCP connection         */
#define ESP_ERR_SEND      4   /* CIPSEND or the data send failed           */
#define ESP_ERR_TIMEOUT   5   /* esp_cmd(): no expected reply in time      */

#define ESP_NO_DEBUG      0U  /* pass as debug_port to turn the mirror off */

/* Set up the UART for the ESP. If debug_port is a UART_x port, every byte
 * the ESP sends is copied to it (initialise that port yourself first). */
void        esp_init(uint8_t port, uint32_t baud, uint8_t debug_port);

/* Low level: send cmd, wait until 'expected' appears in the reply.
 * Stops early on "ERROR" or "FAIL". Returns ESP_OK or ESP_ERR_TIMEOUT. */
int         esp_cmd(const char *cmd, const char *expected, uint32_t timeout_ms);
int         esp_wait(const char *expected, uint32_t timeout_ms);
const char *esp_reply(void);                    /* text received so far     */

/* High level */
int         esp_start(void);                    /* AT (3 tries), ATE0, CWMODE=1 */
int         esp_join(const char *ssid, const char *pass);
int         esp_tcp_send(const char *host, uint16_t port,
                         const char *data, uint32_t len);

#endif /* ESP8266_H */
