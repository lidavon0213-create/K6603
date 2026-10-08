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
//STEP 1 tmr1
		P0 = 0x10;  //step 1
		P12_PD_EN;
		TMR1_CY = 0X7F;		   //周期设置为0X7F
		TMR1_DIV8_DIS; 	     //八分频关闭
		TMR1_PST_1;	         //后分频为1
		TMR1_EN;             //tmr使能
		TMR1_INT_EN;         //中断使能
		INT1_EN;	           //所属中断使能
		GIE_EN;              //总中断使能
		P03_FUN_T1O;         //P03输出中断溢出翻转
		P2_OE = 0XFF;
		P0_OE = 0XFF;
		key_bit();
//step1 end

//step 2
		P0 = 0x20;
		TMR1_CY = 0XFF;		   //周期设置为0XFF
		TMR1_DIV8_EN; 	     //八分频使能
		key_bit();
//step 2 end

//step 3
		P0 = 0x30;
		TMR1_DIV8_EN;
		TMR1_PST_8;         //后分频设置为8
		key_bit();
//step 3 end

//step 4
		P0 = 0x40;
		TMR0_DIV8_EN;
		TMR1_DIV8_EN;
		TMR1_PST_2;
		TMR1_DIS;
		TMR1_LINK_EN;      //tmr1和tmr0级联，并使能八分频
		TMR1_CY = 0X07;		 //周期0X7FF
		TMR0_CY = 0Xff;
		TMR1_EN;
		TMR0_EN;
		key_bit();
//step 4 end

	}
}


