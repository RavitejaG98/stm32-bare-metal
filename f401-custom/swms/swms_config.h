#ifndef SWMS_CONFIG_H
#define SWMS_CONFIG_H

/* ===================== FILL THESE IN ===================== */
/* Don't commit your real Wi-Fi name and password.            */
#define WIFI_SSID          "wifi name"     /* 2.4 GHz network only     */
#define WIFI_PASS          "password"

/* Kernel Masters web server. Request sent after CIPSEND:
 *   GET /page.php?temp=<t>&hum=<h>&dev=<kmid>                         */
#define SERVER_HOST        "142.93.218.33"
#define SERVER_PORT        80U
#define KM_ID              "11"            /* your Kernel Masters ID   */
#define HUMIDITY           0               /* board has no humidity sensor */
/* ========================================================= */

#define READ_INTERVAL_MS   5000U           /* read + upload period     */
#define ESP_BOOT_MS        2000U           /* ESP start-up time        */
#define WIFI_DEBUG         1               /* 1 = mirror ESP replies to UART2 */

#endif /* SWMS_CONFIG_H */
