#include "Inc_mcu.h"
#include "user_com.h"
#include "lib_cap2.h"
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

void INT3Interrupt() interrupt 8
{

}

void INT4Interrupt() interrupt 9
{
}

void INT6Interrupt() interrupt 11
{
	if(LVD_IF)
	{
		LVD_IF = 0;
		P21 = ~P21;
	}
}