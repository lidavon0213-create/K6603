/*********************************************************
*Copyright (C)
*文件名:
*作  者:
*版  本:	V1.00
*日  期:
*描  述:
*备  注:
**********************************************************/
#include "main.h"
#include "lib_iic.h"

unsigned char step_cnt;
unsigned char err_flag;
unsigned char num_cnt;
unsigned char iic_wr_md;
unsigned char addr_send_en;
unsigned char iic_send_data[20];
unsigned char iic_rece_data[20];
unsigned int  add_data;
unsigned char send_begin_flag;
/*********************************************************
函数名:	void main(void)
描  述:
输入值: 无
输出值: 无
返回值: 无
**********************************************************/

void main()
{
	step_cnt = 0x00;
	err_flag = 0x00;
	send_begin_flag = 0x55;
	SYSCK_DIV2;
	P01_FUN_SDA;	   //IIC FUN
	P00_FUN_SCL;	   //IIC FUN
	P00_PU_EN;       //上拉
	P01_PU_EN;       //上拉
	P00_OD_EN;       //SCL
	P01_OD_EN;       //SDA

	IIC_S_MD;        //iic主控模式
	IIC_SSINT_DIS;   //start stop 不产生中断
	IIC_FLT_3;       //3个滤波
	IIC_ACK_TG;
	IIC_S_ADDR_WR(0X28);//100K
	//IIC_WAIT_EN;     //iic 等待使能
	IIC0_C1 = 0x00;    //接受地址不产生中断
	IIC_EN;

	GIE_EN;
	INT5_EN;          //进中断处理数据
	IIC_INT_EN;
	num_cnt = 0;

	while(1)
	{
		CLR_WDT;
	}
}


