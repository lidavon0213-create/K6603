#include "main.h"
#include "user_com.h"
#include "lib_iic.h"
extern unsigned int add_data;
unsigned int dec_data;
extern unsigned char num_cnt;
extern unsigned char iic_wr_md;
extern unsigned char iic_send_data[20];
extern unsigned char iic_rece_data[20];
void INT0Interrupt() interrupt 0
{
}

void INT1Interrupt() interrupt 2
{
}

void INT3Interrupt() interrupt 8
{
}

void INT5Interrupt() interrupt 10
{
	if(IIC0_IF)
	{
		if((IIC0_STA&0X40)==0X00)    //写从机
		{
			IIC0_C1 |= 0X02;
			if((IIC0_STA&0x80)==0x00)
			{
				num_cnt = 0x00;
			}
			else
			{
				iic_rece_data[num_cnt] = IIC_DATA_RD();
				num_cnt = num_cnt + 1;
				if(num_cnt>(RECE_NUM-1))
				{
					num_cnt = 0;
				}
			}
		}
		else                         //读从机
		{
			IIC0_DATA = iic_rece_data[num_cnt]+1;  //数据加1回传
			IIC0_C1 |= 0X02;
			num_cnt = num_cnt + 1;
			if(num_cnt>(SEND_NUM))
			{
				num_cnt = 0;
			}
		}
		IIC_INT_IF_CLR;
	}
}