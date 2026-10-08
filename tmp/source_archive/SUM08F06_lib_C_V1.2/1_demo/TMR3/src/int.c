#include "Inc_mcu.h"
#include "user_com.h"

void INT0Interrupt() interrupt 0
{
}

void INT1Interrupt() interrupt 2
{
}

void INT2Interrupt() interrupt 7
{
	if(TMR3_IF)
	{
		TMR3_IF = 0;
		P21 = ~P21;
	}
}

void INT3Interrupt() interrupt 8
{

}