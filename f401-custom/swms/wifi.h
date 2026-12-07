#ifndef WIFI_H
#define WIFI_H

/* ===================== FILL THESE IN ===================== */
#define WIFI_SSID     "wifi name"        /* 2.4 GHz network only       */
#define WIFI_PASS     "password"

/* Kernel Masters web server (from the institute's AT command sheet).
 * Request sent after CIPSEND, exactly as the sheet shows:
 *   GET /page.php?temp=<t>&hum=<h>&dev=<kmid>                            */
#define SERVER_HOST   "142.93.218.33"
#define SERVER_PORT   80
#define KM_ID         "11"     /* <- your Kernel Masters ID        */
#define HUMIDITY      0                /* board has no humidity sensor     */
/* ========================================================= */

#define WIFI_DEBUG    1      /* 1 = copy every ESP reply to UART2 (PC)   */

/* Return codes */
#define WIFI_OK            0
#define WIFI_ERR_NO_ESP    1   /* ESP doesn't answer "AT"                 */
#define WIFI_ERR_JOIN      2   /* couldn't join the WiFi network          */
#define WIFI_ERR_CONNECT   3   /* couldn't open TCP connection to server  */
#define WIFI_ERR_SEND      4   /* CIPSEND / data send failed              */

int wifi_init(void);                         /* AT, ATE0, mode, join      */
int wifi_send_temperature(int temp_x10);     /* push one reading          */
int esp_cmd(const char *cmd, const char *expected, unsigned int timeout_ms);

#endif