#include "Inc_mcu.h"
#include "user_com.h"
extern unsigned int add_data; 
unsigned int dec_data; 
extern unsigned char  key_num; 
extern unsigned char  md_num; 

/***********************P12°´¼ü*****************************/
void keyp17_bit(void)
{
	unsigned char i,j;
	
	key_num = 0;
	for (i=0; i <20; i = 1+1) {
		if (P1_7==1) {
			j = j +1;
		}
		delay_1ms(10);
	}
  if(j>14) {
		key_num = 0x55;
	}
	else {
		key_num = 0x00;
	}
}

void INT0Interrupt() interrupt 0
{

	if(IOINT07_IF==1) {
    keyp17_bit();
		if(key_num==0x55) {
			md_num = md_num + 1;
			if(md_num>3) {
				md_num = 0;
			}
		}
		P17_INT_IF_CLR;
		IOINT07_IF = 0;
	}
}

void INT1Interrupt() interrupt 2
{
	if(TMR1_IF) {

	}
}

void INT3Interrupt() interrupt 8
{

}

void INT4Interrupt() interrupt 9
{
}

void INT6Interrupt() interrupt 11
{

}