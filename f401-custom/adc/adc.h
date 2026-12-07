#ifndef ADC_H
#define ADC_H

/* ADC1 channel 10 (PC0) = on-board LM35 temperature sensor */

void         adc_init(void);
unsigned int adc_read(void);          /* raw 0..4095                      */
int          lm35_read_x10(void);     /* temperature in tenths of a degree
                                         C, e.g. 285 = 28.5 C (16-sample
                                         average)                         */

#endif