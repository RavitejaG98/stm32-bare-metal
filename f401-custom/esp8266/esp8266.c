/*
 * esp8266.c - ESP8266 AT-command driver (see esp8266.h)
 */
#include <stdio.h>
#include <string.h>
#include "esp8266.h"
#include "uart.h"
#include "systick.h"

/* Everything the ESP sends after a command is collected here, so it can
 * be searched for "OK", ">", "SEND OK", ... */
#define REPLY_SIZE  256U
#define REPLY_KEEP  64U          /* bytes kept when the buffer fills up */

static uint8_t  s_port  = 0U;
static uint8_t  s_debug = ESP_NO_DEBUG;
static char     s_reply[REPLY_SIZE];
static uint32_t s_reply_len = 0U;

static void reply_clear(void)
{
    s_reply_len = 0U;
    s_reply[0]  = '\0';
}

/* Throw away old bytes before a new command, so an old "OK" can't match */
static void reply_flush(void)
{
    uart_rx_clear(s_port);
    reply_clear();
}

/* Move received bytes from the UART ring buffer into s_reply */
static void reply_collect(void)
{
    char c;

    while (uart_available(s_port))
    {
        c = uart_getc(s_port);

        if (s_debug != ESP_NO_DEBUG)
        {
            uart_putc(s_debug, c);               /* mirror to the PC       */
        }
        if (s_reply_len >= REPLY_SIZE - 1U)      /* full: keep the end     */
        {
            memmove(s_reply, &s_reply[s_reply_len - REPLY_KEEP], REPLY_KEEP);
            s_reply_len = REPLY_KEEP;
        }
        s_reply[s_reply_len++] = c;
        s_reply[s_reply_len]   = '\0';
    }
}

void esp_init(uint8_t port, uint32_t baud, uint8_t debug_port)
{
    s_port  = port;
    s_debug = debug_port;
    uart_init(port, baud);
    reply_clear();
}

int esp_wait(const char *expected, uint32_t timeout_ms)
{
    uint32_t start = systick_millis();

    while ((systick_millis() - start) < timeout_ms)
    {
        reply_collect();

        if (strstr(s_reply, expected)) return ESP_OK;   /* checked first, so */
        if (strstr(s_reply, "ERROR"))  break;           /* "ALREADY CONNECTED"*/
        if (strstr(s_reply, "FAIL"))   break;           /* still counts as OK */
    }
    return ESP_ERR_TIMEOUT;
}

int esp_cmd(const char *cmd, const char *expected, uint32_t timeout_ms)
{
    reply_flush();
    uart_puts(s_port, cmd);
    return esp_wait(expected, timeout_ms);
}

const char *esp_reply(void)
{
    return s_reply;
}

int esp_start(void)
{
    int tries;
    int ok = 0;

    for (tries = 0; tries < 3 && !ok; tries++)          /* ESP may still boot */
    {
        ok = (esp_cmd("AT\r\n", "OK", 1000U) == ESP_OK);
    }
    if (!ok)
    {
        return ESP_ERR_NO_ESP;
    }

    (void)esp_cmd("ATE0\r\n", "OK", 1000U);             /* echo off           */
    (void)esp_cmd("AT+CWMODE=1\r\n", "OK", 2000U);      /* station mode       */
    (void)esp_cmd("AT+CIPMUX=0\r\n", "OK", 1000U);      /* one connection     */
    return ESP_OK;
}

int esp_join(const char *ssid, const char *pass)
{
    char cmd[100];

    sprintf(cmd, "AT+CWJAP=\"%s\",\"%s\"\r\n", ssid, pass);
    if (esp_cmd(cmd, "OK", 20000U) != ESP_OK)           /* joining is slow    */
    {
        return ESP_ERR_JOIN;
    }
    return ESP_OK;
}

int esp_tcp_send(const char *host, uint16_t port, const char *data, uint32_t len)
{
    char cmd[80];

    /* 1. open the TCP connection */
    sprintf(cmd, "AT+CIPSTART=\"TCP\",\"%s\",%u\r\n", host, (unsigned)port);
    if (esp_cmd(cmd, "CONNECT", 5000U) != ESP_OK)
    {
        return ESP_ERR_CONNECT;
    }

    /* 2. announce the length, wait for the '>' prompt */
    sprintf(cmd, "AT+CIPSEND=%lu\r\n", (unsigned long)len);
    if (esp_cmd(cmd, ">", 2000U) != ESP_OK)
    {
        (void)esp_cmd("AT+CIPCLOSE\r\n", "OK", 1000U);
        return ESP_ERR_SEND;
    }

    /* 3. send exactly len bytes */
    reply_clear();
    uart_write(s_port, (const uint8_t *)data, len);
    if (esp_wait("SEND OK", 5000U) != ESP_OK)
    {
        (void)esp_cmd("AT+CIPCLOSE\r\n", "OK", 1000U);
        return ESP_ERR_SEND;
    }

    /* 4. close (the server may already have closed it: that's fine) */
    (void)esp_cmd("AT+CIPCLOSE\r\n", "OK", 1000U);
    return ESP_OK;
}
