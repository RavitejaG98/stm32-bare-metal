/* Smart Weather Monitoring System (SWMS) - Version 1, bare-metal
 * Board : Raayan Mini 4.x (STM32F401RBT6), 16 MHz HSI
 *
 *   1. setup ADC      (LM35 on PC0, ADC1 channel 10)
 *   2. setup LCD      (16x2, PB0-PB5, PB8)
 *   3. setup WiFi     (ESP8266 on UART6: PC6/PC7)
 *   every 5 s:
 *   4. read the sensor
 *   5. update the LCD
 *   6. push the data to the server
 *
 * UART2 (PA2/PA3 -> USB-TTL -> PC) prints debug messages at 115200.
 */

#include <stdio.h>
#include "timebase.h"
#include "lcd.h"
#include "adc.h"
#include "uart.h"
#include "wifi.h"

#define READ_INTERVAL_MS  5000U

int main(void)
{
    char         line[24];
    int          temp_x10;
    int          wifi_status;
    int          send_status;
    unsigned int last_read;

    /* ---- basic hardware ---- */
    timebase_init();                     /* 1 ms tick: delays + millis()   */
    UART2_init();                        /* debug to PC                    */
    UART6_init();                        /* ESP8266                        */
    UART2_send_string("\r\n=== SWMS V1 starting ===\r\n");

    /* ---- 1. ADC ---- */
    adc_init();

    /* ---- 2. LCD ---- */
    lcd_port_init();
    lcd_init();
    lcd_line(0, "Smart Weather");
    lcd_line(1, "WiFi: joining...");

    /* ---- 3. WiFi ---- */
    delay_ms(2000);                      /* let the ESP finish booting     */
    wifi_status = wifi_init();

    if (wifi_status == WIFI_OK)
    {
        lcd_line(1, "WiFi: connected");
        UART2_send_string("\r\n[WiFi connected]\r\n");
    }
    else
    {
        sprintf(line, "WiFi err %d", wifi_status);
        lcd_line(1, line);
        UART2_send_string("\r\n[WiFi init failed]\r\n");
    }

    last_read = millis() - READ_INTERVAL_MS;   /* first reading right away */

    /* ---- super-loop ---- */
    while (1)
    {
        if ((millis() - last_read) >= READ_INTERVAL_MS)
        {
            last_read = millis();

            /* 4. read the sensor */
            temp_x10 = lm35_read_x10();

            /* 5. update the LCD (0xDF = degree symbol on HD44780) */
            sprintf(line, "Temp: %d.%d%cC", temp_x10 / 10, temp_x10 % 10, 0xDF);
            lcd_line(0, line);

            sprintf(line, "\r\nTemp = %d.%d C\r\n", temp_x10 / 10, temp_x10 % 10);
            UART2_send_string(line);

            /* 6. push the data to the server */
            if (wifi_status == WIFI_OK)
            {
                send_status = wifi_send_temperature(temp_x10);

                if (send_status == WIFI_OK)
                {
                    lcd_line(1, "Server: sent");
                }
                else
                {
                    sprintf(line, "Server err %d", send_status);
                    lcd_line(1, line);
                }
            }
            else
            {
                wifi_status = wifi_init();       /* retry joining WiFi     */
                lcd_line(1, (wifi_status == WIFI_OK) ? "WiFi: connected"
                                                     : "WiFi: offline");
            }
        }

        /* free time: nothing else to do in V1 */
    }
}