#include "uart.h"

int main(){
	char x;
	char str[100];
	int k = 0;
UART2_init();	
UART2_send_string("Hello ravi speaking\r\n");
while(1){
if(UART2_available()){
x = (char)UART2_get_char();	
if((x != '\r') && k < 99){
 str[k] = x;
        k++;
	 UART2_send_char(x); 
}

if (x == '\r')  {
str[k] = '\0';
	UART2_send_string("\r\n");
UART2_send_string(str);
UART2_send_string("\r\n");
	k =0;
}


}



}

}