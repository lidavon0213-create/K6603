#include "main.h"
#include "user_com.h"
#include "lib_iic.h"
extern unsigned int add_data;
unsigned int dec_data;
extern unsigned char num_cnt;
extern unsigned char iic_wr_md;
extern unsigned char addr_send_en;
extern unsigned char addr_data;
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
		if(iic_wr_md ==1)   //写操作
		{
			if(num_cnt<SEND_NUM)
			{
				IIC_DATA_WR(iic_send_data[num_cnt]);
				num_cnt = num_cnt + 1;
			}
			else
			{
				IIC_STOP_TG();
			}
		}
		else                //读操作
		{
			if(addr_data==0x00)       //地址进中断，读出为地址，应该丢去，同时IIC需要发完地址后，一次读启动数据接收，故必须需要此操作
			{
				addr_data = IIC0_DATA;
				addr_data = 0x55;
				num_cnt = 0;
			}
			else
			{
				iic_rece_data[num_cnt] = IIC_DATA_RD();
				num_cnt = num_cnt + 1;
			}
			if(num_cnt==(RECE_NUM-1))    //准备准备好NACK
			{
				IIC0_C1 = 0X01;
			}
			if(num_cnt>=RECE_NUM)
			{
				addr_data = 0x00;
				IIC_STOP_TG();          //stop
				iic_wr_md =1;           //传输完数据后，切换模式
				addr_send_en = 0x01;    //为下一步发送地址使能标准位
			}
		}
		IIC_INT_IF_CLR;
	}
}