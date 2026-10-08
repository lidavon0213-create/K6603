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

unsigned char  step_cnt;
unsigned char  err_flag;
unsigned int   cnt;
unsigned int   tmp_data;
unsigned char  data1;
unsigned char  data2;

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
	err_flag = 0;
	while(1)
	{
		tmp_data = 0;
		CLR_WDT;
//STEP 1 10MS
		P0 = 0x10;  //step 1
		P0_OE = 0xff;
		P1_OE = 0xf0;
		P2_OE = 0xff;
		P0 = 0x10;
		LVD_INT_EN;     //LVD 中断使能
		INT6_EN;        //LVD 所属INT6使能,产生中断后P21翻转
		GIE_EN;         //总中断使能
		LVD_VDD_4P2;    //LVD 检测 VDD4.2V
		LVD_CLK_SYS;    //滤波时钟系统时钟
		LVD_FLT_EN;     //滤波使能
		LVD_EN;         //使能LVD
		key_bit();

//STEP 2
		P0 = 0x20;  //step 2
		P0_OE = 0xff;
		P1_OE = 0xf0;
		P2_OE = 0xff;
		P0 = 0x10;
		LVD_INT_EN;
		INT6_EN;
		GIE_EN;
		LVD_VDD_3P8;    //检测3.8V
		LVD_CLK_SYS;
		LVD_FLT_EN;
		LVD_EN;
		key_bit();

//STEP 3
		P0 = 0x30;
		P0_OE = 0xff;
		P1_OE = 0xf0;
		P2_OE = 0xff;
		P0 = 0x10;
		LVD_INT_EN;
		INT6_EN;
		GIE_EN;
		LVD_VDD_2P6;   //检测2.6V
		LVD_CLK_SYS;
		LVD_FLT_EN;
		LVD_EN;
		key_bit();


//STEP 5
		P0 = 0x50;
		P0_OE = 0xff;
		P1_OE = 0x00;
		P2_OE = 0xff;
		P0 = 0x10;
		LVD_INT_EN;
		INT6_EN;
		GIE_EN;
		LVD_LVD_IN_0P5;   //P15管脚0.5V检测
		LVD_CLK_SYS;
		LVD_FLT_EN;
		LVD_EN;
		key_bit();
	}
}


