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
	SYSCK_DIV2;
	while(1)
	{
		WDT_C = 0X12;
		tmp_data = 0;
		WKUP_T_4US;
		CLR_WDT;
//STEP 1 10MS
		P0 = 0x10;  //step 1
		P0_OE = 0xff;
		P1_OE = 0xff;
		P2_OE = 0xff;
		P07_P04_DIS(0x0f);
		P0 = 0X00;

		TMR2_CY = 0XFF;
		TMR2_DIV8_DIS;
		TMR2_LRC10MS;
		TMR2_PST_1;
		TMR2_EN;
		TMR2_INT_EN;
		INT3_EN;
		TMR2_CY = 20;   //LRC TMR2 200MS WAKE UP
		//GIE_EN;

		while (1)
		{
			SLEEP_MD;
			P2_1 = ~P2_1;
			TMR2_IF = 0;
			INT3_IF = 0;
		}
	}
}


