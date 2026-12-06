#include "stm32f401_regs.h"
void adc_init(void){
	
RCC_AHB1ENR |= (1UL << 2); //enabling clock fr GPIOC
GPIOC_MODER |= (3UL << 2); //setting analog mode for pot PC1
RCC_APB2ENR |= (1UL << 8); //enabling clck for ADC1 (only ADC on stm32f401rbtx)
ADC1_SMPR1 |= (7UL << 3); //SMPR11 5:3
ADC1_SQR1 &= ~(0xFUL << 20); // L = 0 ? 1 conversion
ADC1_SQR3 &= ~(0x1FUL); //clear SQ1 (5 bits)
ADC1_SQR3 |=  11UL; //SQ1 has 11 now which is channel 11 for pot
ADC1_CR2 |= (1UL << 0); //CR2 register for ADON
	
}

unsigned int adc_read(void){
 ADC1_CR2 |= (1UL << 30); //start conversion
while (!(ADC1_SR & (1UL << 1)))      /* wait while EOC is 0        */
    {
		
    }
return 	ADC1_DR & (0xFFF);
}