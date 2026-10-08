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
		WDT_C = 0X20;
		WKUP_T_4US;
		CLR_WDT;

//STEP 1 10MS
		//P0 = 0x10;  //step 1
		P0_OE = 0xfe;
		P1_OE = 0xfF;
		P2_OE = 0xff;
		P0 = 0X00;
		IOINT0_IF = 0;
		P00_PD_EN;
		P00_INT_IF_CLR;

		P00_POS_INT_EN;

		INT0_EN;
		GIE_EN;
		while (1)
		{

			CLR_WDT;
			SLEEP_MD;   //p00唤醒，或者WDT唤醒
		}
	}
}


