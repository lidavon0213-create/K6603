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
	while(1)
	{
		CLR_WDT;
//STEP 1 tmr3
		P0 = 0x10;
		P12_PD_EN;
		TMR3_GE_H_DIS;
		TMR3_GE_L_DIS;

		TMR3_CYH = 0X7F;		 //周期设置为0X7FFF
		TMR3_CYL = 0XFF;
		TMR3_DIV8_DIS; 	     //八分频关闭
		TMR3_PST_1;	         //后分频为1
		TMR3_EN;             //tmr使能
		TMR3_INT_EN;         //中断使能
		INT2_EN;	           //所属中断使能
		GIE_EN;              //总中断使能
		P01_FUN_T3O;         //P01输出中断溢出翻转
		P2_OE = 0XFF;
		P0_OE = 0XFF;
		key_bit();
//step1 end

//STEP 2
		P0 = 0x20;
		TMR3_DIV8_EN; 	     //八分频使能
		TMR3_CYH = 0XFF;	   //周期设置为0XFF
		TMR3_CYL = 0XFF;
		key_bit();
//step 2 end

//step 3
		P0 = 0x30;
		TMR3_DIV8_EN;
		TMR3_PST_8;         //后分频设置为8
		key_bit();
//step 3 end

//step 4
		P0 = 0x40;
		TMR3_CYH = 0X01;
		TMR3_CYL = 0XFF;
		TMR3_DIV8_DIS;
		P01_FUN_IO;
		P13_FUN_T3IN;         //T3IN输入计数
		TMR3_PST_1;
		TMR3_T3IN;            //使能对应计数功能
		TMR3_EN;
		key_bit();
//step 4 end

//step 5
		P01_FUN_T3O;
		P0 = 0x50;
		TMR3_XOSC;          //使能TMR3外部振荡器计数
		TMR3_EN;
		key_bit();
//step 5 end

//step 6
		P0 = 0x60;
		TMR3_HRC;          //使能TMR3 hrc28m计数
		TMR3_EN;
		key_bit();
//step 6 end

//step 7 门控测试
		P0 = 0x90;
		P0_OE = 0XFE;
		TMR3_GE_L_EN;      //门控使能，当对应管脚输入低时计数
		P00_FUN_T3G;		   //P00为门控管脚
		key_bit();

//step 8 门控测试
		P0 = 0x80;
		P0_OE = 0XFE;
		TMR3_GE_H_EN;      //门控使能，当对应管脚输入高时计数
		P00_FUN_T3G;		   //P00为门控管脚
		key_bit();
	}
}


