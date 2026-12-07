#include <stdio.h>
#include <string.h>
#include "wifi.h"
#include "uart.h"
#include "timebase.h"

/* ---------------------------------------------------------------------
 *  Reply buffer: everything the ESP sends is collected here so we can
 *  search it for "OK", ">", "SEND OK" etc.
 * --------------------------------------------------------------------- */
#define REPLY_SIZE  256U

static char         reply[REPLY_SIZE];
static unsigned int reply_len = 0;

static void reply_clear(void)
{
    reply_len = 0;
    reply[0]  = '\0';
}

/* Throw away old bytes before a new command, so an old "OK" can't match */
static void reply_flush(void)
{
    while (UART6_available())
    {
        (void)UART6_get_char();
    }
    reply_clear();
}

/* Move any received bytes from the UART6 ring buffer into reply[] */
static void reply_collect(void)
{
    char c;

    while (UART6_available())
    {
        c = UART6_get_char();

#if WIFI_DEBUG
        UART2_send_char(c);                     /* mirror to the PC       */
#endif
        if (reply_len >= REPLY_SIZE - 1U)       /* full: keep last 64     */
        {
            memmove(reply, &reply[reply_len - 64U], 64U);
            reply_len = 64U;
        }
        reply[reply_len++] = c;
        reply[reply_len]   = '\0';
    }
}

/* Wait until `expected` appears in the reply, or ERROR/FAIL, or timeout.
 * Returns 1 = got expected, 0 = error or timeout.                       */
static int esp_wait(const char *expected, unsigned int timeout_ms)
{
    unsigned int start = millis();

    while ((millis() - start) < timeout_ms)
    {
        reply_collect();

        if (strstr(reply, expected))   return 1;   /* checked first, so   */
        if (strstr(reply, "ERROR"))    return 0;   /* "ALREADY CONNECTED" */
        if (strstr(reply, "FAIL"))     return 0;   /* still counts as OK  */
    }
    return 0;                                       /* timeout             */
}

/* Send one command and wait for the expected answer */
int esp_cmd(const char *cmd, const char *expected, unsigned int timeout_ms)
{
    reply_flush();
    UART6_send_string(cmd);
    return esp_wait(expected, timeout_ms);
}

/* ---------------------------------------------------------------------
 *  Setup: check ESP, echo off, station mode, join WiFi, single connection
 * --------------------------------------------------------------------- */
int wifi_init(void)
{
    char cmd[100];
    int  tries;
    int  ok = 0;

    for (tries = 0; tries < 3 && !ok; tries++)      /* ESP may still boot  */
    {
        ok = esp_cmd("AT\r\n", "OK", 1000);
    }
    if (!ok)
    {
        return WIFI_ERR_NO_ESP;
    }

    esp_cmd("ATE0\r\n", "OK", 1000);                /* echo off            */
    esp_cmd("AT+CWMODE=1\r\n", "OK", 2000);         /* station mode        */

    sprintf(cmd, "AT+CWJAP=\"%s\",\"%s\"\r\n", WIFI_SSID, WIFI_PASS);
    if (!esp_cmd(cmd, "OK", 20000))                 /* joining is slow     */
    {
        return WIFI_ERR_JOIN;
    }

    esp_cmd("AT+CIPMUX=0\r\n", "OK", 1000);         /* one connection      */
    return WIFI_OK;
}

/* ---------------------------------------------------------------------
 *  Push one temperature reading:
 *    CIPSTART (open TCP) -> CIPSEND=len -> '>' -> data -> SEND OK -> close
 * --------------------------------------------------------------------- */
int wifi_send_temperature(int temp_x10)
{
    char req[200];
    char cmd[80];
    int  len;

    if (temp_x10 < 0)
    {
        temp_x10 = 0;                    /* basic LM35 setup reads >= 0 C  */
    }

    /* Institute format, whole degrees (rounded): 285 -> 29
     *   GET /page.php?temp=29&hum=0&dev=<kmid>\r\n                        */
    len = sprintf(req,
                  "GET /page.php?temp=%d&hum=%d&dev=%s\r\n",
                  (temp_x10 + 5) / 10, HUMIDITY, KM_ID);

    /* 1. open TCP connection */
    sprintf(cmd, "AT+CIPSTART=\"TCP\",\"%s\",%d\r\n", SERVER_HOST, SERVER_PORT);
    if (!esp_cmd(cmd, "CONNECT", 5000))
    {
        return WIFI_ERR_CONNECT;
    }

    /* 2. announce the length, wait for the '>' prompt */
    sprintf(cmd, "AT+CIPSEND=%d\r\n", len);
    if (!esp_cmd(cmd, ">", 2000))
    {
        esp_cmd("AT+CIPCLOSE\r\n", "OK", 1000);
        return WIFI_ERR_SEND;
    }

    /* 3. send exactly `len` bytes */
    reply_clear();
    UART6_send_string(req);
    if (!esp_wait("SEND OK", 5000))
    {
        esp_cmd("AT+CIPCLOSE\r\n", "OK", 1000);
        return WIFI_ERR_SEND;
    }

    /* 4. close (the server may already have closed it: that's fine) */
    esp_cmd("AT+CIPCLOSE\r\n", "OK", 1000);
    return WIFI_OK;
}