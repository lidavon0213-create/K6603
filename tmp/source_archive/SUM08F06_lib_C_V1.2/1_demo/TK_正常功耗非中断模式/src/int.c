/*********************************************************
*Copyright (C),
*文件名:	int.c
*作  者:
*版  本:	V1.00
*日  期:
*描  述:
*备  注:
**********************************************************/
#include "main.h"
#include "lib_tk_v10.h"
extern idata uchar  SensorCounted;
extern xdata uint  tk_key;
/*********************************************************
函数名:	void isr(void) interrupt
描  述:	中断服务子程序
输入值: 无
输出值: 无
返回值: 无
**********************************************************/
void INT4Interrupt() interrupt 9
{
	if(TK_IF==1)
	{
		TK_IF =0;
	}
}