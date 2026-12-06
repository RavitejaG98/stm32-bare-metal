/*
 * main.c - ADC driver demo: LM35 temperature on the 16x2 LCD
 *
 *   LM35 Vout -> PC0 (ADC1 channel 10), 10 mV per deg C
 *   LCD       -> PB0-PB3 D4-D7, PB4 RS, PB5 RW, PB8 EN
 *
 * Uses the shared drivers in ..\adc, ..\lcd and ..\systick.
 */
#include <stdio.h>
#include <stdint.h>
#include "systick.h"
#include "lcd.h"
#include "adc.h"

#define READ_PERIOD_MS  500U

int main(void)
{
    char     buf[17];                     /* 16 characters + '\0'     */
    uint16_t raw;
    uint32_t mv;
    uint32_t last;

    /* FIRST: the LCD delays need the 1 ms tick running */
    systick_tick_start(1000U, 0);
    lcd_gpio_init();
    lcd_init();

    adc_init();
    adc_channel_init(ADC_CH10_PC0, ADC_SMP_480);   /* LM35 is slow: max sample time */

    lcd_goto(0, 0);
    lcd_print("LM35 on PC0:");

    last = systick_millis();
    while (1)
    {
        if ((systick_millis() - last) >= READ_PERIOD_MS) {
            last += READ_PERIOD_MS;

            raw = adc_read_avg(ADC_CH10_PC0, 16);  /* average out noise */
            mv  = adc_to_mv(raw);                  /* 10 mV = 1 deg C    */

            sprintf(buf, "Temp: %lu.%lu C   ",
                    (unsigned long)(mv / 10U), (unsigned long)(mv % 10U));
            lcd_goto(1, 0);
            lcd_print(buf);
        }
    }
}
