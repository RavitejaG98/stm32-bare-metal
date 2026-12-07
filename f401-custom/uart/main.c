/* PC <-> ESP8266 line bridge (your logic, tidied)
 *
 * Type a command in RealTerm/Tera Term, press Enter -> it goes to the ESP.
 * Every line the ESP sends back is printed with "ESP: " in front.
 */

#include "uart.h"

int main(void)
{
    char x;
    char str[100];           /* line typed on the PC   */
    char esp_str[200];       /* line received from ESP */
    int  k = 0;
    int  j = 0;

    UART2_init();
    UART6_init();

    UART2_send_string("\r\nHello ravi speaking\r\n");
    UART2_send_string("Type an AT command and press Enter\r\n> ");

    while (1)
    {
        /* ---------- PC -> ESP: collect a line, send it on Enter ---------- */
        if (UART2_available())
        {
            x = UART2_get_char();

            if (x == '\r')                              /* Enter */
            {
                str[k] = '\0';
                UART2_send_string("\r\n");
                UART6_send_string(str);                 /* command to ESP */
                UART6_send_string("\r\n");
                k = 0;
            }
            else if ((x != '\n') && (k < 99))           /* normal key */
            {
                str[k] = x;
                k++;
                UART2_send_char(x);                     /* echo */
            }
        }

        /* ---------- ESP -> PC: collect a line, print it on '\r' ---------- */
        if (UART6_available())
        {
            x = UART6_get_char();

            if (x == '\r')                              /* end of ESP line */
            {
                esp_str[j] = '\0';
                if (j > 0)                              /* skip blank lines */
                {
                    UART2_send_string("ESP: ");
                    UART2_send_string(esp_str);
                    UART2_send_string("\r\n");
                }
                j = 0;
            }
            else if ((x != '\n') && (j < 199))
            {
                esp_str[j] = x;
                j++;
            }
        }
    }
}