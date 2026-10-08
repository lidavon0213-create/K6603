#include "Inc_mcu.h"
#include "user_com.h"
extern unsigned int add_data;
unsigned int dec_data;

void INT0Interrupt() interrupt 0
{
	if(IOINT00_IF==1)
	{
		P07_P04_DIS(0X01);   //ªΩ–—Ω¯÷–∂œœ‘ æ0X01…¡À∏
		IOINT00_IF_CLR;
	}
}

void INT1Interrupt() interrupt 2
{
	if(TMR1_IF)
	{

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