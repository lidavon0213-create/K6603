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
	if(STP1_IF)
	{
		STP1_IF = 0;
		P21 = ~P21;
		PWM1_MD_EN;
	}
}