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
unsigned char addr_data;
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
	SYSCK_DIV2;
	P01_FUN_SDA;	   //IIC FUN
	P00_FUN_SCL;	   //IIC FUN
	P00_PU_EN;       //上拉
	P01_PU_EN;       //上拉
	P00_OD_EN;       //SCL
	P01_OD_EN;       //SDA

	delay_1ms(1000);
	IIC_M_MD;        //iic主控模式
	IIC_SSINT_DIS;   //start stop 中断禁止
	IIC_FLT_3;       //3个滤波
	IIC_BRR_WR(0X20);//100K
	//IIC_WAIT_EN;     //iic 等待使能
	IIC_EN;

	GIE_EN;
	INT5_EN;
	IIC_INT_EN;
	num_cnt = 0;


	iic_wr_md =1;         //"1" 主控写
	num_cnt=0x00;
	addr_send_en = 0x01;  //识别是否需要发送起始位和地址的标志位

	while(1)
	{
		CLR_WDT;
		if(iic_wr_md)
		{
			if(addr_send_en==0x01)
			{
				IIC0_C1 = 0X10;  //主机地址发送完成后产生中断
				num_cnt = 0;
				iic_send_data[0] = 0x55;
				iic_send_data[1] = 0x66;
				iic_send_data[2] = 0x77;
				iic_send_data[3] = 0x88;
				iic_send_data[4] = 0x99;
				iic_send_data[5] = 0xaa;
				iic_send_data[6] = 0xbb;
				iic_send_data[7] = 0xcc;
				IIC_START_TG();            //START
				IIC_M_ADDR_WR(0X28, 0);    //未开启start触发中断，故发送完地址后会产生中断
				addr_send_en = 0x00;
			}
			if(num_cnt>=SEND_NUM)
			{
				IIC_STOP_TG();          //stop
				iic_wr_md =0;           //传输6个数据后，iic写入完成
				addr_send_en = 0x01;    //为下一步发送地址使能标准位
			}
		}
		else
		{
//主机读///////////////////////////////////////////////////////////////
			if(addr_send_en==0x01&&iic_wr_md==0)
			{
				P2_1=0;
				P2_1=1;
				P2_1=0;
				addr_data = 0;
				IIC0_C1 = 0X10;          //主机发送地址产生中断，数据接收完成后产生中断
				IIC_START_TG();          //START
				IIC_M_ADDR_WR(0X28, 1);  //
				num_cnt = 0;
				addr_send_en = 0x00;
			}
		}
	}
}


