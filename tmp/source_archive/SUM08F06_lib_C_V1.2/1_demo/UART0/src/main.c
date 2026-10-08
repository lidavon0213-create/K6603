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
#include "lib_uart0.h"
U8   step_cnt;
U8   err_flag;
unsigned int add_data;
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
	while(1)
	{
		add_data = 0;
		CLR_WDT;
//STEP 1 P00
		P0 = 0x10;  //step 1
		P2_OE = 0XFF;
		P1_OE = 0XF0;
		P0_OE = 0XF0;

		P16_SET;
		P16_FUN_TX0;		     //P16设置为UART发送
		P16_OUT_EN;			     //该管脚设置成输出

		P17_OUT_DIS;         //UART接收管脚关闭输出，输入为上电默认使能
		P17_PU_EN;           //使能该管脚上拉
		P17_FUN_RX0;         //P17设置为UART接收

		UART0_RX8;           //八位数据接收
		UART0_TX8_1S;        //发送为发送一个stop位
		UART0_BRR_WR(832);  //8M/(832+1)=9600	8M为系统时钟
		UART0_RX0_INT_EN;    //接收中断使能
		INT5_EN;             //UART所属中断使能
		GIE_EN;              //总中断开启，接收到数据后进中断，数据加1后发送出来
		key_bit();           //按键
//step1 end

//STEP 2
		P0 = 0x20;  //step 2
		UART0_TX9_1S_ODD;    //9位奇校验发送
		UART0_RX9_ODD;       //9位接收奇校验
		UART0_BRR_WR(121);   //14M/(121+1)=115200
		key_bit();           //按键
//step 2 end

//step 3
		P0 = 0x30;  //step 3
		UART0_TX9_2S_EVEN;   //9位偶校验发送，2位stop
		UART0_RX9_EVEN;      //9位接收偶校验
		UART0_BRR_WR(121);   //14M/(121+1)=115200
		key_bit();           //按键
//step 3 end

	}
}


