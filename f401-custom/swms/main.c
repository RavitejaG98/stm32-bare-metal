/*
 * Smart Weather Monitoring System (SWMS) - bare metal, standard drivers
 * Board: STM32F401RBT6, 16 MHz HSI
 *
 *   LM35    -> PC0 (ADC1 channel 10)                 ..\adc
 *   LCD     -> PB0-PB3 D4-D7, PB4 RS, PB5 RW, PB8 EN ..\lcd
 *   ESP8266 -> USART6 (PC6 TX, PC7 RX)               ..\esp8266 + ..\uart
 *   Debug   -> USART2 (PA2 TX, PA3 RX) 115200 to PC  ..\uart
 *   Timing  -> 1 ms SysTick tick                     ..\systick
 *
 * Every READ_INTERVAL_MS: read the temperature, show it on the LCD and
 * send it to the Kernel Masters server. Settings are in swms_config.h.
 */
#include <stdio.h>
#include <stdint.h>
#include "systick.h"
#include "lcd.h"
#include "adc.h"
#include "uart.h"
#include "esp8266.h"
#include "swms_config.h"

#define DEBUG_PORT  UART_2
#define ESP_PORT    UART_6

/* blocking wait, the tick keeps running */
static void wait_ms(uint32_t ms)
{
    uint32_t start = systick_millis();
    while ((systick_millis() - start) < ms)
    {
    }
}

/* write a whole LCD line, padded with spaces so old text never stays */
static void lcd_line(unsigned char line, const char *s)
{
    char buf[17];

    sprintf(buf, "%-16.16s", s);
    lcd_goto(line, 0);
    lcd_print(buf);
}

/* LM35: 10 mV per deg C, so millivolts = tenths of a degree */
static int32_t read_temp_x10(void)
{
    uint16_t raw = adc_read_avg(ADC_CH10_PC0, 16U);
    return (int32_t)adc_to_mv(raw);
}

static int wifi_connect(void)
{
    int status = esp_start();

    if (status == ESP_OK)
    {
        status = esp_join(WIFI_SSID, WIFI_PASS);
    }
    return status;
}

static int send_temperature(int32_t temp_x10)
{
    char    req[100];
    int32_t whole = (temp_x10 + 5) / 10;          /* server takes whole deg, rounded */
    int     len;

    len = sprintf(req, "GET /page.php?temp=%ld&hum=%d&dev=%s\r\n",
                  (long)whole, HUMIDITY, KM_ID);
    return esp_tcp_send(SERVER_HOST, SERVER_PORT, req, (uint32_t)len);
}

int main(void)
{
    char     line[40];
    int32_t  temp_x10;
    int      wifi_status;
    int      send_status;
    uint32_t last_read;

    /* ---- basic hardware ---- */
    systick_tick_start(1000U, 0);                  /* 1 ms tick: LCD + timeouts */
    uart_init(DEBUG_PORT, 115200UL);
    uart_puts(DEBUG_PORT, "\r\n=== SWMS starting ===\r\n");
    esp_init(ESP_PORT, 115200UL, WIFI_DEBUG ? DEBUG_PORT : ESP_NO_DEBUG);

    /* ---- 1. ADC ---- */
    adc_init();
    adc_channel_init(ADC_CH10_PC0, ADC_SMP_480);   /* LM35 is slow: max sample time */

    /* ---- 2. LCD ---- */
    lcd_gpio_init();
    lcd_init();
    lcd_line(0, "Smart Weather");
    lcd_line(1, "WiFi: joining...");

    /* ---- 3. Wi-Fi ---- */
    wait_ms(ESP_BOOT_MS);                          /* let the ESP finish booting */
    wifi_status = wifi_connect();

    if (wifi_status == ESP_OK)
    {
        lcd_line(1, "WiFi: connected");
        uart_puts(DEBUG_PORT, "\r\n[WiFi connected]\r\n");
    }
    else
    {
        sprintf(line, "WiFi err %d", wifi_status);
        lcd_line(1, line);
        uart_puts(DEBUG_PORT, "\r\n[WiFi init failed]\r\n");
    }

    last_read = systick_millis() - READ_INTERVAL_MS;   /* first reading right away */

    /* ---- super-loop ---- */
    while (1)
    {
        if ((systick_millis() - last_read) >= READ_INTERVAL_MS)
        {
            last_read = systick_millis();

            /* 4. read the sensor */
            temp_x10 = read_temp_x10();

            /* 5. update the LCD (0xDF = degree symbol on the HD44780) */
            sprintf(line, "Temp: %ld.%ld%cC", (long)(temp_x10 / 10),
                    (long)(temp_x10 % 10), 0xDF);
            lcd_line(0, line);

            sprintf(line, "\r\nTemp = %ld.%ld C\r\n", (long)(temp_x10 / 10),
                    (long)(temp_x10 % 10));
            uart_puts(DEBUG_PORT, line);

            /* 6. push the data to the server */
            if (wifi_status == ESP_OK)
            {
                send_status = send_temperature(temp_x10);

                if (send_status == ESP_OK)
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
                wifi_status = wifi_connect();      /* retry joining Wi-Fi */
                lcd_line(1, (wifi_status == ESP_OK) ? "WiFi: connected"
                                                    : "WiFi: offline");
            }
        }
    }
}
