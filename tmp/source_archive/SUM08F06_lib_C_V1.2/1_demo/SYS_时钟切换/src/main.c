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
		CLR_WDT;
//STEP 1 10MS
		SYSCK_DIV2;	         //内部时钟二分频
		P0 = 0x10;  //step 1
		P0_OE = 0xff;
		P1_OE = 0xf0;
		P2_OE = 0xff;
		P0 = 0x10;
		delay_1ms(1000);
		P0 = 0x20;
		delay_1ms(1000);
		P0 = 0x30;
		delay_1ms(1000);
		P0 = 0x40;
		delay_1ms(1000);
		P0 = 0x50;
		delay_1ms(1000);
		P07_P04_DIS(0x01);

//STEP 2 500ms
		P0 = 0x20;  //step 2
		LRC_SEL;          //选择LRC
		P0 = 0x10;
		delay_1ms(10);
		P0 = 0x20;
		delay_1ms(10);
		P0 = 0x30;
		delay_1ms(10);
		P0 = 0x40;
		delay_1ms(10);
		P0 = 0x50;
		delay_1ms(10);
		P07_P04_DIS(0x02);

//STEP 3 700ms
		P0 = 0x30;  //step 3
		HRC_SEL;      //选择HRC
		P0 = 0x10;
		delay_1ms(1000);
		P0 = 0x20;
		delay_1ms(1000);
		P0 = 0x30;
		delay_1ms(1000);
		P0 = 0x40;
		delay_1ms(1000);
		P0 = 0x50;
		delay_1ms(1000);
		P07_P04_DIS(0x03);

//STEP 4 900ms
		P0 = 0x40;     //step 4
		XOSC_EN;       //XOSC 时钟
		XOSC_SEL;
		P0 = 0x10;
		delay_1ms(1000);
		P0 = 0x20;
		delay_1ms(1000);
		P0 = 0x30;
		delay_1ms(1000);
		P0 = 0x40;
		delay_1ms(1000);
		P0 = 0x50;
		delay_1ms(1000);
		P07_P04_DIS(0x04);


//STEP 5 1500ms
		P0 = 0x50;  //step 5
		SYSCK_DIV2;     //xosc 二分频
		P0 = 0x10;
		delay_1ms(1000);
		P0 = 0x20;
		delay_1ms(1000);
		P0 = 0x30;
		delay_1ms(1000);
		P0 = 0x40;
		delay_1ms(1000);
		P0 = 0x50;
		delay_1ms(1000);
		P07_P04_DIS(0x05);


//STEP 6 2560ms
		P0 = 0x60;  //step 6
		HRC_SEL;
		SYSCK_DIV4;     //HRC 4分频
		P0 = 0x10;
		delay_1ms(1000);
		P0 = 0x20;
		delay_1ms(1000);
		P0 = 0x30;
		delay_1ms(1000);
		P0 = 0x40;
		delay_1ms(1000);
		P0 = 0x50;
		delay_1ms(1000);
		P07_P04_DIS(0x06);

//step7
		SYSCK_DIV8;     //HRC 8分频
		P0 = 0x10;
		delay_1ms(500);
		P0 = 0x20;
		delay_1ms(500);
		P0 = 0x30;
		delay_1ms(500);
		P0 = 0x40;
		delay_1ms(500);
		P0 = 0x50;
		delay_1ms(500);
		P07_P04_DIS(0x07);

//step8
		SYSCK_DIV16;     //HRC 16分频
		P0 = 0x10;
		delay_1ms(200);
		P0 = 0x20;
		delay_1ms(200);
		P0 = 0x30;
		delay_1ms(200);
		P0 = 0x40;
		delay_1ms(200);
		P0 = 0x50;
		delay_1ms(200);
		P07_P04_DIS(0x08);

//step9
		SYSCK_DIV32;	     //HRC 32分频
		P0 = 0x10;
		delay_1ms(100);
		P0 = 0x20;
		delay_1ms(100);
		P0 = 0x30;
		delay_1ms(100);
		P0 = 0x40;
		delay_1ms(100);
		P0 = 0x50;
		delay_1ms(100);
		P07_P04_DIS(0x09);

//step10
		SYSCK_DIV64;	     //HRC 64分频
		XOSC_SEL;
		P0 = 0x10;
		delay_1ms(50);
		P0 = 0x20;
		delay_1ms(50);
		P0 = 0x30;
		delay_1ms(50);
		P0 = 0x40;
		delay_1ms(50);
		P0 = 0x50;
		delay_1ms(50);
		P07_P04_DIS(0x0a);

//step11
		SYSCK_DIV2;	     //HRC 2分频
		HRC_SEL;
		P0 = 0x10;
		delay_1ms(1000);
		P0 = 0x20;
		delay_1ms(1000);
		P0 = 0x30;
		delay_1ms(1000);
		P0 = 0x40;
		delay_1ms(1000);
		P0 = 0x50;
		delay_1ms(1000);
		P07_P04_DIS(0x0B);
	}
}


