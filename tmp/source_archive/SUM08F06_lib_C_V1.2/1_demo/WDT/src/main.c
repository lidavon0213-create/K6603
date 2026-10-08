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
#include "lib_iap.h"
unsigned char  step_cnt;
unsigned char  err_flag;
unsigned int   cnt;
unsigned int   tmp_data;
unsigned char  data1;
unsigned char  data2;

/***********************P12按键*****************************/
void wdt_key_bit(unsigned char q)
{
	unsigned char i,j;

	j = 0;
	q = q<<4;
	P1 = 0;
	while (j < 7)
	{
		SLEEP_MD;
		P2_1 = ~P2_1;
		j = 0;
		P1 = P1^q;
		for (i=0; i <10; i = i+1)
		{
			if (P1_2==1)
			{
				j = j +1;
			}
			delay_1ms(10);
		}
	}
	j = 0;
	while (j < 7)
	{
		j = 0;
		for (i=0; i <10; i = i+1)
		{
			if (P1_2==0)
			{
				j = j +1;
			}
			delay_1ms(50) ;
		}
	}
}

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
		WDT_LRC_100MS;  //200MS唤醒sleep。使用LRC时钟
		wdt_key_bit(0X01);

//STEP 2 500ms
		P0 = 0x20;  //step 2
		WDT_LRC_500MS;  //1s唤醒，使用LRC时钟
		wdt_key_bit(0X02);

//STEP 3 2560ms
		P0 = 0x30;  //step 3
		WDT_LRC_2560MS;   //5s唤醒sleep，使用LRC时钟，也可使用SYSCLK，如果使用SYSCLK则不会唤醒sleep
		wdt_key_bit(0X03);
	}
}


