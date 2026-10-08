/*********************************************************
*Copyright (C)
*文件名:	lib_tk_v5.c
*作  者:
*版  本:	V1.00
*日  期:	2017/08/08
 **********************************************************/
#include "lib_tk_v10.h"

extern xdata unsigned char ScanTimes;

extern idata unsigned char  SensorCounted;
xdata unsigned char flag;

idata unsigned int  SFRDATA[AllSensorNums];
idata unsigned int  BaseLine[AllSensorNums];

xdata unsigned int  IIR_Filter[AllSensorNums];
idata unsigned char TKThreshold[AllSensorNums];
idata unsigned int  RawData[AllSensorNums];
idata unsigned char GetFinger[AllSensorNums];
idata unsigned char MovingHold[AllSensorNums];
idata unsigned char ConfirmMoveingFlag[AllSensorNums];
idata unsigned int  BaseLineFollowSpeed[AllSensorNums];
idata unsigned char SensorDiff[AllSensorNums];
idata unsigned char hp_fast_ch[AllSensorNums];

/*********************************************************
函数名:	void TKThreshold_ini(void)
描  述:	TouchKey按键阈值设置
输入值: 无
输出值: 无
返回值: 无
**********************************************************/
void TKThreshold_ini(void)
{
	idata unsigned char i;
	for (i = 0; i < AllSensorNums; i ++)
	{
		switch (i)
		{
#ifdef P00_TK_NUM
		case P00_TK_NUM:
			TKThreshold[i] = TK_P00_ini;
			break;
#endif
#ifdef P01_TK_NUM
		case P01_TK_NUM:
			TKThreshold[i] = TK_P01_ini;
			break;
#endif
#ifdef P02_TK_NUM
		case P02_TK_NUM:
			TKThreshold[i] = TK_P02_ini;
			break;
#endif
#ifdef P03_TK_NUM
		case P03_TK_NUM:
			TKThreshold[i] = TK_P03_ini;
			break;
#endif
#ifdef P05_TK_NUM
		case P05_TK_NUM:
			TKThreshold[i] = TK_P05_ini;
			break;
#endif
#ifdef P06_TK_NUM
		case P06_TK_NUM:
			TKThreshold[i] = TK_P06_ini;
			break;
#endif
#ifdef P07_TK_NUM
		case P07_TK_NUM:
			TKThreshold[i] = TK_P07_ini;
			break;
#endif
#ifdef P10_TK_NUM
		case P10_TK_NUM:
			TKThreshold[i] = TK_P10_ini;
			break;
#endif
#ifdef P11_TK_NUM
		case P11_TK_NUM:
			TKThreshold[i] = TK_P11_ini;
			break;
#endif
#ifdef P12_TK_NUM
		case P12_TK_NUM:
			TKThreshold[i] = TK_P12_ini;
			break;
#endif
#ifdef P13_TK_NUM
		case P13_TK_NUM:
			TKThreshold[i] = TK_P13_ini;
			break;
#endif
#ifdef P14_TK_NUM
		case P14_TK_NUM:
			TKThreshold[i] = TK_P14_ini;
			break;
#endif
#ifdef P15_TK_NUM
		case P15_TK_NUM:
			TKThreshold[i] = TK_P15_ini;
			break;
#endif
#ifdef P16_TK_NUM
		case P16_TK_NUM:
			TKThreshold[i] = TK_P16_ini;
			break;
#endif
#ifdef P17_TK_NUM
		case P17_TK_NUM:
			TKThreshold[i] = TK_P17_ini;
			break;
#endif
#ifdef P21_TK_NUM
		case P21_TK_NUM:
			TKThreshold[i] = TK_P21_ini;
			break;
#endif
		default:
			break;
		}
	}
}

/*********************************************************
函数名:	void Baseline_scan(void)
描  述:	TouchKey背景值扫描功能
输入值: 无
输出值: 无
返回值: 无
**********************************************************/
void Baseline_scan(unsigned char scan_time)
{
	idata unsigned char int_cnt;
	xdata unsigned int ov_cnt;
	SensorCounted = 0;
	int_cnt =0;
	while (int_cnt < scan_time)
	{
		WDT_OP=0x5a;
		SensorCounted = 0;
		while(SensorCounted<AllSensorNums)
		{
			TK_scan();
			ov_cnt  =0;
			while(TK_IF==0)
			{
				ov_cnt = ov_cnt + 1;
				CLR_WDT;
				if(ov_cnt>0xfff0)
				{
					TK_C0 &= 0x7f;
					TK_C0 |= 0x80;
					break;
				}
			};
			tk_data_store();
		}
		TK_key_out(AllSensorNums,5,FLOW_MODE,MAX_KEY_MUL,MKEY_LIMIT_CNT);
		TK_key_out(AllSensorNums,5,FLOW_MODE,MAX_KEY_MUL,MKEY_LIMIT_CNT);
		int_cnt = int_cnt + 1;
	}
	SensorCounted = 0;
}


/*********************************************************
函数名:	void Sensor_ini(void)
描  述:	TouchKey背景值扫描功能
输入值: 无
输出值: 无
返回值: 无
**********************************************************/
void Sensor_ini(unsigned char scan_time, unsigned char reg_tk_c0,unsigned char reg_tk_c1,unsigned char reg_tk_c2)
{
	P2_OE |= 0x01;
	P2_0 = 0;
	VREF_C = REG_VREF_C;
	TK_C0 = reg_tk_c0;
	TK_C1 = reg_tk_c1;
	TK_C2 = reg_tk_c2;
	P2_OE &= 0xFE;

	if(scan_time != 0 )
	{
		ScanTimes = 0;
	}
	TKThreshold_ini();
	Baseline_scan(scan_time);
}


/*********************************************************
void TK_scan()
描  述:	TouchKey按键扫描
输入值: 无
输出值: 无
返回值: 无
**********************************************************/
void TK_scan()
{
	TK_IF = 0;
	if ((SensorCounted < AllSensorNums) && (TK_C0&0x01)==0x00)
	{
		P2_OE |= 0x01;
		P2_0 = 0;
		switch (SensorCounted)
		{
#ifdef P00_TK_NUM
		case P00_TK_NUM:
			P0_OE &= tk8_p00_oe;  //p00
			TK_CHEL = tk8_sel;
			TK_CHEH = 0X00;
			break;
#endif
#ifdef P01_TK_NUM
		case P01_TK_NUM:
			P0_OE &= tk7_p01_oe;  //p01
			TK_CHEL = tk7_sel;
			TK_CHEH = 0X00;
			break;
#endif
#ifdef P02_TK_NUM
		case P02_TK_NUM:
			P0_OE &= tk6_p02_oe;  //p02
			TK_CHEL = tk6_sel;
			TK_CHEH = 0X00;
			break;
#endif
#ifdef P03_TK_NUM
		case P03_TK_NUM:
			P0_OE &= tk5_p03_oe;  //p02
			TK_CHEL = tk5_sel;
			TK_CHEH = 0X00;
			break;
#endif
#ifdef P05_TK_NUM
		case P05_TK_NUM:
			P0_OE &= tk4_p05_oe;  //p05
			TK_CHEL = tk4_sel;
			TK_CHEH = 0X00;
			break;
#endif
#ifdef P06_TK_NUM
		case P06_TK_NUM:
			P0_OE &= tk3_p06_oe;  //p06
			TK_CHEL = tk3_sel;
			TK_CHEH = 0X00;
			break;
#endif
#ifdef P07_TK_NUM
		case P07_TK_NUM:
			P0_OE &= tk2_p07_oe;  //p07
			TK_CHEL = tk2_sel;
			TK_CHEH = 0X00;
			break;
#endif
#ifdef P10_TK_NUM
		case P10_TK_NUM:
			P1_OE &= tk1_p10_oe;  //p10
			TK_CHEL = tk1_sel;
			TK_CHEH = 0X00;
			break;
#endif
#ifdef P11_TK_NUM
		case P11_TK_NUM:
			P1_OE &= tk16_p11_oe;  //p11
			TK_CHEH = tk16_sel;
			TK_CHEL = 0x00;
			break;
#endif
#ifdef P12_TK_NUM
		case P12_TK_NUM:
			P1_OE &= tk15_p12_oe;  //p12
			TK_CHEH = tk15_sel;
			TK_CHEL = 0X00;
			break;
#endif
#ifdef P13_TK_NUM
		case P13_TK_NUM:
			P1_OE &= tk14_p13_oe; //p13
			TK_CHEH = tk14_sel;
			TK_CHEL = 0X00;
			break;
#endif
#ifdef P14_TK_NUM
		case P14_TK_NUM:
			P1_OE &= tk13_p14_oe; //p14
			TK_CHEH = tk13_sel;
			TK_CHEL = 0X00;
			break;
#endif
#ifdef P15_TK_NUM
		case P15_TK_NUM:
			P1_OE &= tk12_p15_oe; //p15
			TK_CHEH = tk12_sel;
			TK_CHEL = 0X00;
			break;
#endif
#ifdef P16_TK_NUM
		case P16_TK_NUM:
			P1_OE &= tk11_p16_oe; //p16
			TK_CHEH = tk11_sel;
			TK_CHEL = 0X00;
			break;
#endif
#ifdef P17_TK_NUM
		case P17_TK_NUM:
			P1_OE &= tk10_p17_oe; //p17
			TK_CHEH = tk10_sel;
			TK_CHEL = 0X00;
			break;
#endif
#ifdef P21_TK_NUM
		case P21_TK_NUM:
			P2_OE &= tk9_p21_oe; //p21
			TK_CHEH = tk9_sel;
			TK_CHEL = 0X00;
			break;
#endif
		default:
			TK_CHEH = 0X00;
			TK_CHEL = 0X00;
			break;
		}
		WDT_OP=0x5a;   //clr wdt
		TK_IF = 0;
		if((TK_C0&0x01)==0x00)
		{
			if(TK_IF==0x00)
			{
				P2_OE &= 0xfe;
				TK_C0 |= 0x01;
			}
		}
	}
}
/*********************************************************
void tk_data_store(void)
描  述:	TouchKey按键扫描
输入值: 无
输出值: 无
返回值: 无
**********************************************************/
void tk_data_store(void)
{
	if(SensorCounted==0)
	{
		flag = 0;
	}
	if(TK_IF)
	{
		P2_OE |= 0x01;
		P2_0 = 0;
		if((TK_C0 & 0x0C) == 0)
		{
			SFRDATA[SensorCounted] = TK_CNTH;
			SFRDATA[SensorCounted] = SFRDATA[SensorCounted]<<8;
			SFRDATA[SensorCounted] = SFRDATA[SensorCounted] + TK_CNTL;
			switch (SensorCounted)
			{
#ifdef P00_TK_NUM
			case P00_TK_NUM:
				P0_OE |= (~tk8_p00_oe);  //p00
				break;
#endif
#ifdef P01_TK_NUM
			case P01_TK_NUM:
				P0_OE |= (~tk7_p01_oe);  //p01
				break;
#endif
#ifdef P02_TK_NUM
			case P02_TK_NUM:
				P0_OE |= (~tk6_p02_oe);  //p02
				break;
#endif
#ifdef P03_TK_NUM
			case P03_TK_NUM:
				P0_OE |= (~tk5_p03_oe);  //p03
				break;
#endif
#ifdef P05_TK_NUM
			case P05_TK_NUM:
				P0_OE |= (~tk4_p05_oe);  //p05
				break;
#endif
#ifdef P06_TK_NUM
			case P06_TK_NUM:
				P0_OE |= (~tk3_p06_oe);  //p06
				break;
#endif
#ifdef P07_TK_NUM
			case P07_TK_NUM:
				P0_OE |= (~tk2_p07_oe);  //p07
				break;
#endif
#ifdef P10_TK_NUM
			case P10_TK_NUM:
				P1_OE |= (~tk1_p10_oe);  //p10
				break;
#endif
#ifdef P11_TK_NUM
			case P11_TK_NUM:
				P1_OE |= (~tk16_p11_oe);  //p11
				break;
#endif
#ifdef P12_TK_NUM
			case P12_TK_NUM:
				P1_OE |= (~tk15_p12_oe);  //p12
				break;
#endif
#ifdef P13_TK_NUM
			case P13_TK_NUM:
				P1_OE |= (~tk14_p13_oe); //p13
				break;
#endif
#ifdef P14_TK_NUM
			case P14_TK_NUM:
				P1_OE |= (~tk13_p14_oe); //p14
				break;
#endif
#ifdef P15_TK_NUM
			case P15_TK_NUM:
				P1_OE |= (~tk12_p15_oe); //p15
				break;
#endif
#ifdef P16_TK_NUM
			case P16_TK_NUM:
				P1_OE |= (~tk11_p16_oe); //p16
				break;
#endif
#ifdef P17_TK_NUM
			case P17_TK_NUM:
				P1_OE |= (~tk10_p17_oe); //p17
				break;
#endif
#ifdef P21_TK_NUM
			case P21_TK_NUM:
				P2_OE |= (~tk9_p21_oe); //p21
				break;
#endif
			default:
				TK_CHEH = 0X00;
				TK_CHEL = 0X00;
				break;
			}
			if(flag<0)
			{
				flag = flag + 1;
			}
			else
			{
				SensorCounted ++;
			}
		}
		else
		{
			TK_C0 = 0x00;
			TK_C0 = REG_TK_C0;
		}
		TK_IF = 0;
		TK_CHEH = 0X00;
		TK_CHEL = 0X00;
	}
}
