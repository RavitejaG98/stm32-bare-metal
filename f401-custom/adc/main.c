#include "stm32f401_regs.h"
#include <stdio.h>         /* for sprintf: tick "Use MicroLIB" in Keil */
#include "systick.h"
#include "lcd.h"
#include "adc.h"

int main(void)
{
    char buf[17];          /* 16 characters + '\0' */
    unsigned int value;
    unsigned int mv;       /* LM35 output in millivolts (10 mV per deg C) */

    /* 1. Start the 1 ms tick FIRST: the LCD delays need it */
    systick_delay_us(1000);

    /* 2. LCD: port setup, then init */
	lcd_port_init();
    lcd_init();

    /* 3. ADC */
	
    adc_init();
	

    lcd_cmd(0x80);
    lcd_printer("LM35 on PC0:");

    while (1)
    {		 
        value = adc_read();                        /* read the ADC          */

        mv = value * 3300 / 4095;              /* ADC -> millivolts      */
        sprintf(buf, "Temp: %u.%u C   ", mv / 10, mv % 10);
        lcd_cmd(0xC0);                         /* go to line 2, pos 0   */
        lcd_printer(buf);

        systick_delay_us(200*1000);
    }
}