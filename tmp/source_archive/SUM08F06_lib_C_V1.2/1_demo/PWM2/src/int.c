#include "Inc_mcu.h"
#include "user_com.h"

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
	if(STP2_IF)
	{
		STP2_IF = 0;
		P17 = ~P17;
		PWM2_MD_EN;
	}
}