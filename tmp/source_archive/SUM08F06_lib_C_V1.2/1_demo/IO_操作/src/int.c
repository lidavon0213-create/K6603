#include "Inc_mcu.h"
#include "user_com.h"

void INT0Interrupt() interrupt 0
{
	if(IOINT00_IF==1)
	{
		P07_P04_DIS(0X05);         //进中断后P07~P04显示0X5闪烁5次
		IOINT00_IF_CLR;            //清除分标志位
	}
	INT0_IF = 0;                 //INT0中断标志位清除
}