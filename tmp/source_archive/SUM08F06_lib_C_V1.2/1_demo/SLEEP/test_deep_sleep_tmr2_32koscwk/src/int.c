#include "Inc_mcu.h"
#include "user_com.h"
extern unsigned int add_data;
unsigned int dec_data;

void INT0Interrupt() interrupt 0
{

}

void INT1Interrupt() interrupt 2
{
	if(TMR1_IF)
	{

	}
}

void INT2Interrupt() interrupt 7
{

}

void INT3Interrupt() interrupt 8
{
	if(TMR2_IF)
	{
		P2_1 = ~P2_1;
		TMR2_IF = 0;
	}
}

void INT4Interrupt() interrupt 9
{
}

void INT6Interrupt() interrupt 11
{

}