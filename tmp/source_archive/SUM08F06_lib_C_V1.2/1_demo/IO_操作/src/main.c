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

void main()
{
	delay_1ms(100);

	SYSCK_DIV2;         //二分频

	P04_OUT_EN;         //P04输出使能
	P05_OUT_EN;         //P05输出使能
	P06_OUT_EN;         //P06输出使能
	P07_OUT_EN;         //P07输出使能

	P04_IOH_2MA;        //P04 2MA电流输出
	P05_IOH_2MA;        //P05 2MA电流输出
	P06_IOH_2MA;        //P06 2MA电流输出
	P07_IOH_2MA;        //P07 2MA电流输出

	P04_SET;            //P04输出1
	P05_SET;            //P05输出1
	P06_SET;            //P06输出1
	P07_SET;            //P07输出1

	P04_CLR;            //P04输出0
	P05_CLR;            //P05输出0
	P06_CLR;            //P06输出0
	P07_CLR;            //P07输出0

	P10_PD_EN;          //P10下拉使能
	P10_INT_IF_CLR;     //使能前清除一下中断，避免误触发
	P10_POS_INT_EN;     //P10中断使能，P10上升沿将触发INT0中断
	INT0_EN;            //中断使能,可唤醒sleep
	GIE_EN;             //开启总中断，配合中断程序
	while(1)
	{
		CLR_WDT;
	}
}


