/* LCD study: write the 16x2 HD44780 LCD driver here (custom STM32F401 board)
 *
 *   PB0-PB3 -> D4-D7, PB4 RS, PB5 RW, PB8 EN
 *
 * The shared SysTick driver (..\systick) is already linked in, e.g.
 *   systick_tick_start(1000U, 0);  then use systick_millis() for delays.
 */

#include "systick.h"
#define RCC_AHB1ENR (*(volatile int *) 0x40023830)
#define GPIOB_MODER (*(volatile int *) 0x40020400)
#define GPIOB_ODR   (*(volatile int *) 0x40020414)
#define GPIOB_BSRR 	(*(volatile int *) 0x40020418)
	

void lcd_delay(unsigned int ms){
	
	systick_delay_us(ms * 1000);

}
void lcd_port_init(){
	
    RCC_AHB1ENR |= (1UL << 1);
	GPIOB_MODER &= ~((3UL << 0 ) | (3UL << 2 )|(3UL << 4)|(3UL << 6)|(3UL << 8)|(3UL << 10) | (3UL << 16)); //clearing the bits 
		GPIOB_MODER |= (1UL << 0) |(1UL << 2 ) | (1UL << 4) |(1UL << 6) | (1UL << 8) | (1UL << 10) | (1UL << 16); //setting them output
	GPIOB_BSRR = (1UL << (0+16)) | (1UL << (1+16)) | (1UL << (2+16)) | (1UL << (3+16)) | (1UL << (4+16)) | (1UL << (5+16)) | (1UL << (8+16));
	
}

void lcd_lower_nibble(unsigned char n){

	GPIOB_BSRR = ((1UL << (0+16)) | (1UL << (1+16)) | (1UL << (2+16)) | (1UL << (3+16))) | (n & 0x0F) | (1UL << (8)); //clearing and setting bits of nibble 
	lcd_delay(10);
	GPIOB_BSRR =  (1UL << (8+16));

}

void lcd_higher_nibble(unsigned char n){
	GPIOB_BSRR = ((1UL << (0+16)) | (1UL << (1+16)) | (1UL << (2+16)) | (1UL << (3+16))) | (n >> 4) | (1UL << (8)); //clearing and setting bits of nibble 
lcd_delay(10);
GPIOB_BSRR = (1UL << (8+16));

}

void lcd_cmd(unsigned char c ){
	GPIOB_BSRR = (1UL << (4+16)); // RS Low
	lcd_higher_nibble(c);
	lcd_lower_nibble(c);
	lcd_delay(2);
}

void lcd_data (unsigned char c){
	GPIOB_BSRR = (1UL << (4)); // RS High
		lcd_higher_nibble(c);
	lcd_lower_nibble(c);
	lcd_delay(2);
}

void lcd_init(){
	systick_delay_us(50000);
	GPIOB_BSRR = (1UL << (4+16));
	lcd_lower_nibble(0x03); 
	lcd_delay(5);
	lcd_lower_nibble(0x03); 
	lcd_delay(1);
	lcd_lower_nibble(0x03); 
	lcd_delay(1);
	lcd_lower_nibble(0x02); 
	lcd_delay(1);
	lcd_cmd(0x28);
	lcd_cmd(0x0C);
	lcd_cmd(0x06);
	lcd_cmd(0x01);
}

void lcd_printer(char* s){
	int i =0;
 for (i = 0; s[i] != '\0'; i++) {
   lcd_data(s[i]);     
	 
    }
}
int main(void)
{
	lcd_port_init();
	lcd_init();
	lcd_cmd(0x80);//which is line 1, position 0
	lcd_printer("Ravi Teja");
    while (1)
    {
    }
}
