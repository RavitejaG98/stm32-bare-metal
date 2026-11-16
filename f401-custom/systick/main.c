#define STK_CTRL (*(volatile int *) 0xE000E010)
#define STK_LOAD (*(volatile int *) 0xE000E014)
#define STK_VAL (*(volatile int *) 0xE000E018)

#define RCC_AHB1ENR (*(volatile int *) 0x40023830)
	//0x40023800
#define GPIOB_MODER (* (volatile int *) 0x40020400)     
#define GPIOB_ODR (* (volatile int *) 0x40020414)
void red_LED_init (){
	RCC_AHB1ENR |= (0x1 << 1);
GPIOB_MODER &= ~(0x3 << 26);   // clear bits 27:26 ? 00
 GPIOB_MODER |=  (0x1 << 26); 
	
}
void  init_systick(){
 STK_LOAD = 0xFFFFFF;  
	STK_VAL = 0x0;
	STK_CTRL = 0x5;
	
}


int main(){
	red_LED_init();
init_systick();
	while(1){
if (STK_CTRL & (1 << 16))
    GPIOB_ODR ^= (1 << 13);
	}

}
