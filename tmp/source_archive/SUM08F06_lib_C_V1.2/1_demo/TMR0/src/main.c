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
	SYSCK_DIV2;
	while(1)
	{
		CLR_WDT;

//STEP 1 tmr0
		P0 = 0x10;        //step 1
		P12_PD_EN;
		TMR0_CY = 0XFF;	  //周期设置
		TMR0_DIV8_DIS; 	  //八分频禁止
		TMR0_PST_1;	      //后分频为1
		TMR0_EN;          //tmr使能
		TMR0_INT_EN;      //中断使能
		INT1_EN;	        //使能对应中断
		//GIE_EN;           //总中断使能
		P02_FUN_T0O;      //P02输出TMR溢出翻转
		P2_OE = 0XFF;
		P0_OE = 0XFF;
		key_bit();
//step1 end

//step 2
		P0 = 0x20;   //step 2
		TMR0_DIV8_EN;     //八分频使能
		key_bit();

//step 3
		P0 = 0x30;  //step 3
		TMR0_DIV8_EN;
		TMR0_PST_4;       //后分频为4
		key_bit();
	}
}


