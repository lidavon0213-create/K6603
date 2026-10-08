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
	unsigned int tmp_data;
	tmp_data = CAP2_RD();	             //读取捕捉数据
	if(CAP2_IF)
	{
		CAP2_IF = 0;

		if((P0&0XF0)==0X10)                //step 1时判别读取数据是否在范围内，1Khz频率捕捉，此时为上升沿捕捉模式
		{
			if((TMR3H==0X00)&&(TMR3L<0X80))
			{
				if(tmp_data>0X5D0 && tmp_data<0X600)
				{
					P21 = ~P21;
				}
			}
		}
		else
		{
			if((P0&0XF0)==0X70)                //step 7时判别读取数据是否在范围内，1Khz频率捕捉，此时为边沿捕捉模式
			{
				if(add_data==0x00)
				{
					add_data = tmp_data;
					dec_data = 8000;
				}
				else
				{
					if(tmp_data>add_data)
					{
						dec_data = tmp_data - add_data;
						add_data = tmp_data ;
					}
					else
					{
						add_data = tmp_data ;
					}
				}
				if(dec_data>0X2e8 && dec_data<0X300)
				{
					P21 = ~P21;
				}
			}
			else
			{
				P21 = ~P21;
			}
		}
	}
}