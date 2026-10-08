#include "Inc_mcu.h"
#include "user_com.h"

void INT0Interrupt() interrupt 0
{
}

void INT1Interrupt() interrupt 2
{
	if(TMR1_IF)
	{
		TMR1_IF = 0;
		P21 = ~P21;
	}
}

void INT3Interrupt() interrupt 8
{
	if(TMR2_IF)
	{
		TMR2_IF = 0;
		P21 = ~P21;
	}
}