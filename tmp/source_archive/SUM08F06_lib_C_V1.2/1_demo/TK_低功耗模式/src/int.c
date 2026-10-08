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
#define SLEEP_DLY  10
extern idata uchar  SensorCounted;
extern xdata uint  tk_key;
extern idata uchar  LP_SensorCounted;
extern xdata uchar  TMR_5ms;
extern xdata uchar	TMR_1S;
extern xdata uchar	lp_mode;
extern xdata uchar	lp_mode_tg;   //为1是启动触发低功耗
/*********************************************************
函数名:	void isr(void) interrupt
描  述:	中断服务子程序
输入值: 无
输出值: 无
返回值: 无
**********************************************************/
void TIMERInterrupt() interrupt 8
{
	if(TMR2_IF==1)       //每5000us 产生一次扫描
	{
		TMR2_IF=0;
		if(lp_mode==0)     //低功耗模式下，tmr3用作唤醒
		{
			TMR_5ms = TMR_5ms + 1;
			if(TMR_5ms>=250)
			{
				TMR_1S = TMR_1S + 1;   //1s
				TMR_5ms = 0;
			}
		}
	}
}


void INT4Interrupt() interrupt 9
{
	if(TK_IF==1)
	{
		if(lp_mode==0)       //低功耗下，扫描程序放在主循环处理
		{
			tk_data_store();   //SensorCounted = SensorCounted + 1;由于第一次进中断为手动置气标准位，故该值被去除
			if(SensorCounted >=AllSensorNums)    //所有按键均完成一轮扫描
			{
				TKThreshold_ini();                 //再次确认阈值是否正确
				tk_key = TK_key_out(AllSensorNums,5,HP_MOOD,MAX_KEY_MUL,MKEY_LIMIT_CNT); //计算按键值
				SensorCounted = 0;
			}
			if(tk_key!=0)
			{
				TMR_1S = 0;
			}
			if(TMR_1S>=SLEEP_DLY)       //在整体数据处理完成后，切10s无按键输入，可进入sleep
			{
				lp_mode_tg = 1;             //在一组高功耗扫描完成后,启动低功耗扫描
				TMR2_C0 = 0X00;
			}
			else
			{
				TK_scan();     //启动下一次扫描,满足进入低功耗条件后，不再启动高功耗扫描
			}
		}
		else
		{
			TK_INT_DIS;      //低功耗下，由主程序处理数据
		}
		TK_IF =0;
	}
}