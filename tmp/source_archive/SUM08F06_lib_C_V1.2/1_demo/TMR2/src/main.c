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
U8   step_cnt;
U8   err_flag;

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
	err_flag = 0x00;
	P04_IOH_4MA;
	P05_IOH_4MA;
	P06_IOH_4MA;
	P07_IOH_4MA;
	while(1)
	{
		CLR_WDT;
//STEP 1 tmr2
		P0 = 0x10;  //step 1
		P12_PD_EN;
		TMR2_CY = 0X7F;			 //周期设置为0X7F
		TMR2_DIV8_DIS;  	   //八分频关闭
		TMR2_PST_1;	         //后分频为1
		TMR2_EN;             //tmr使能
		TMR2_INT_EN;         //中断使能
		INT3_EN;	           //所属中断使能
		GIE_EN;              //总中断使能
		P00_FUN_T2O;         //P00输出中断溢出翻转
		P2_OE = 0XFF;
		P0_OE = 0XFF;
		key_bit();
//step1 end

//step 2
		P0 = 0x20;
		TMR2_DIV8_EN;		     //周期设置为0XFF
		TMR2_CY = 0XFF; 	   //八分频使能
		key_bit();
//step 2 end


//step 3
		P0 = 0x30;
		TMR2_DIV8_EN;
		TMR2_PST_8;         //后分频设置为8
		key_bit();
//step 3 end

//step 4
		P0 = 0x40;
		TMR2_DIV8_DIS;
		TMR2_PST_1;
		TMR2_T2IN;         //T2IN输入计数
		P11_FUN_T2IN;      //使能对应计数功能
		P00_FUN_IO;
		TMR2_DIS;
		TMR2_EN;
		key_bit();
//step 4 end

//step 5
		P0 = 0x50;
		P00_FUN_T2O;
		TMR2_XOSC;         //使能TMR2外部振荡器计数
		TMR2_DIS;
		TMR2_EN;
		key_bit();
//step 5 end

//step 6
		P0 = 0x60;
		TMR2_LRC10MS;      //使能LRC计数，一个计数为10ms
		TMR2_DIS;
		TMR2_EN;
		key_bit();
//step 6 end
	}
}


