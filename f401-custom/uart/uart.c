#include "stm32f401_regs.h"

void UART2_init (void){ // for USB TTL
RCC_AHB1ENR |= (1UL << 0); //GPIOA clock
GPIOA_MODER &= ~((3UL << 4)  | (3UL << 6));     /* UART2: PA2, PA3 */
GPIOA_MODER |= (2UL << 4) | (2UL << 6); // alternative function
GPIOA_AFRL &= ~((0xFUL << 8)  | (0xFUL << 12)); /* UART2 */
GPIOA_AFRL  |= (7UL << 8) | (7UL << 12); 
RCC_APB1ENR |= (1UL<<17);
USART2_BRR = (8UL << 4) | (0xB << 0); //Div_mantissa, Div_fraction
USART2_CR1 = (1UL << 13) | (1UL << 3) | (1UL << 2);
}

void UART6_init (void){  //for wifi
RCC_AHB1ENR |= (1UL << 2); //GPIOC clock enable
GPIOC_MODER &= ~((3UL << 12) | (3UL << 14));    /* UART6: PC6, PC7 */
GPIOC_MODER |= (2UL << 12) | (2UL << 14); // alternate function mode 	
GPIOC_AFRL &= ~((0xFUL << 24) | (0xFUL << 28)); /* UART6 */
GPIOC_AFRL  |= (8UL << 24) | (8UL << 28); 
RCC_APB2ENR |= (1UL << 5); //USART6 EN
USART6_BRR = (8UL << 4) | (0xB << 0); //Div_mantissa, Div_fraction
USART6_CR1 = (1UL << 13) | (1UL << 3) | (1UL << 2); //enabling the usart
}

void UART2_send_char(char c) {
while(!(USART2_SR & (1UL<<7))){

};
		USART2_DR = c;
}

void UART2_send_string(const char *s){
int i =0;
   for (i = 0; s[i] != '\0'; i++) {
        UART2_send_char(s[i]);
    }

}

char UART2_get_char(void){

while(!(USART2_SR & (1UL<<5))){

};

return (char)USART2_DR;
}

int UART2_available(void){

if(USART2_SR & (1UL<<5)) 
	return 1;
else 
	return 0;
}



void UART6_send_char(char c) {
while(!(USART6_SR & (1UL<<7))){

};
		USART6_DR = c;
}

void UART6_send_string(const char *s){
int i =0;
   for (i = 0; s[i] != '\0'; i++) {
        UART6_send_char(s[i]);
    }

}

char UART6_get_char(void){

while(!(USART6_SR & (1UL<<5))){

};

return (char)USART6_DR;
}

int UART6_available(void){

if(USART6_SR & (1UL<<5)) 
	return 1;
else 
	return 0;
}