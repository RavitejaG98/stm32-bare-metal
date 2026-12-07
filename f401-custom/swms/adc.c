#include "adc.h"
#include "stm32f401_regs.h"

void adc_init(void)
{
    RCC_AHB1ENR |= (1UL << 2);          /* GPIOC clock                     */
    GPIOC_MODER |= (3UL << 0);          /* PC0 analog (11)                 */
    RCC_APB2ENR |= (1UL << 8);          /* ADC1 clock                      */

    ADC1_SMPR1  |= (7UL << 0);          /* ch10: 480 cycles (bits 2:0)     */
    ADC1_SQR1   &= ~(0xFUL << 20);      /* L = 0 -> 1 conversion           */
    ADC1_SQR3   &= ~(0x1FUL);           /* clear SQ1                       */
    ADC1_SQR3   |=  10UL;               /* SQ1 = channel 10 (LM35)         */

    ADC1_CR2    |= (1UL << 0);          /* ADON                            */
}

unsigned int adc_read(void)
{
    ADC1_CR2 |= (1UL << 30);                     /* SWSTART                */
    while (!(ADC1_SR & (1UL << 1)))              /* wait for EOC           */
    {
    }
    return ADC1_DR & 0xFFF;                      /* also clears EOC        */
}

int lm35_read_x10(void)
{
    unsigned int sum = 0;
    unsigned int i;
    unsigned int avg;

    for (i = 0; i < 16; i++)                     /* average 16 readings    */
    {
        sum += adc_read();
    }
    avg = sum / 16;

    /* mV = avg * 3300 / 4095.  LM35 = 10 mV per C, so mV = tenths of C   */
    return (int)(avg * 3300UL / 4095UL);
}