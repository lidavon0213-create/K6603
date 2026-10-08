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
		tk_data_store();   //SensorCounted = SensorCounted + 1;由于第一次进中断为手动置气标准位，故该值被去除
		if(SensorCounted >=AllSensorNums)    //所有按键均完成一轮扫描
		{
			TKThreshold_ini();                 //再次确认阈值是否正确
			tk_key = TK_key_out(AllSensorNums,5,HP_MOOD,MAX_KEY_MUL,MKEY_LIMIT_CNT); //计算按键值
			SensorCounted = 0;
		}
		TK_IF =0;
		TK_scan();     //启动下一次扫描
	}
}