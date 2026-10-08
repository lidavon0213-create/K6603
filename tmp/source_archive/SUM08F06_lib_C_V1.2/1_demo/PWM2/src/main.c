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
#include "lib_pwm2.h"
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
	SYSCK_DIV2;             //时钟2分频
	while(1)
	{
		CLR_WDT;
//STEP 1
		P0 = 0x10;  //step 1
		P12_PD_EN;
		P2_OE = 0XFF;
		P1_OE = 0XF0;
		P0_OE = 0XFF;

		P12_FUN_PWM20;       //P12输出PWM20,注意P12要设置为输出
		P13_FUN_PWM21;       //P13输出PWM21,注意P13要设置为输出
		P04_FUN_PWM20;       //P04输出PWM04,注意P04要设置为输出
		P05_FUN_PWM21;       //P05输出PWM05,注意P05要设置为输出

		PWM2_EDGE_MD;        //pwm边沿模式
		PWM2_CH0_H_L;        //pwm20正向输出
		PWM2_CH1_H_L;        //pwm21正向输出
		PWM2_TMR3_S;         //PWM时基选择为TMR3

		TMR3_CYH = 0X0F;     //PWM最大周期为0XFFF
		TMR3_CYL = 0XFF;
		PWM2_R0_WR(0x0800);  //PWM00输出占空比为1/2
		PWM2_R1_WR(0x0800);  //PWM00输出占空比为1/2

		TMR3_HRC;            //选择HRC 最快28m
		TMR3_EN;             //TMR3使能
		PWM2_MD_EN;          //pwm使能
		key_bit();
//step1 end

//STEP 2
		P0 = 0x20;  //step 2
		PWM2_CH0_H_L;        //pwm00正向输出
		PWM2_CH1_L_H;        //pwm01反向输出
		PWM2_TMR3_S;
		PWM2_R0_WR(0x0400);  //占空比修改成1/4
		PWM2_R1_WR(0x0400);  //占空比修改成1/4
		key_bit();
//step 2 end

//step 3
		P0 = 0x30;  //step 3
		PWM2_CH0_L_H;        //pwm20反向输出
		PWM2_CH1_H_L;        //pwm21正向输出
		PWM2_TMR3_S;
		PWM2_R0_WR(0x0C00);  //占空比修改成3/4
		PWM2_R1_WR(0x0C00);  //占空比修改成3/4
		key_bit();
//step 3 end

//step 4
		P0 = 0x40;  //step 4
		PWM2_CH0_H_L;        //pwm20正向输出
		PWM2_CH1_H_L;        //pwm21正向输出
		TMR3_CYH = 0X0F;
		TMR3_CYL = 0XFE;
		PWM2_R0_WR(0x0000);  //pwm20输出全0
		PWM2_R1_WR(0x0FFF);	 //pwm21输出全1 需满足R1>TMR_cy
		key_bit();
//step 4 end

//step 5
		P0 = 0x50;  //step 5
		PWM2_CH0_H_L;
		PWM2_CH1_H_L;
		TMR3_CYH = 0X0F;
		TMR3_CYL = 0XFE;
		PWM2_R0_WR(0x0FFF);  //pwm20输出全1 需满足R1>TMR_cy
		PWM2_R1_WR(0x0000);	 //pwm21输出全0
		key_bit();
//step 5 end

//step 6
		P0 = 0x60;  //step 6
		PWM2_CH0_H_L;        //pwm00正向输出
		PWM2_CH1_L_H;        //pwm01反向输出
		TMR3_CYH = 0X0F;
		TMR3_CYL = 0XFF;
		PWM2_R0_WR(0x0800);  //1/2占空比
		PWM2_R1_WR(0x0800);
		PWM2_DT_WR(0XFF);    //死区设置
		key_bit();
//step 6 end

//step 7
		P0 = 0x70;  //step 7
		PWM2_CH0_H_L;
		PWM2_CH1_H_L;
		PWM2_DT_WR(0X00);
		PWM2_SINE_MD;       //中心对齐模式
		TMR3_CYH = 0X0F;
		TMR3_CYL = 0XFE;
		PWM2_R0_WR(0x0800);
		PWM2_R1_WR(0x0800);
		key_bit();

//step 8
		P0 = 0x80;  //step 8
		PWM2_CH0_H_L;
		PWM2_CH1_L_H;
		PWM2_R0_WR(0x0700);
		PWM2_R1_WR(0x0700);
		P20_FUN_PWM20;
		P21_FUN_PWM21;
		P04_FUN_PWM20;
		P05_FUN_PWM21;
		PWM2_TMR0_S;
		TMR3_DIS;
		TMR0_EN;
		TMR1_LINK_EN;		     //tmr0 tmr1级联做时基
		TMR1_EN;
		key_bit();

//step 9
		P0 = 0x90;  //step 9
		STP2_INT_EN;      //P14输入PWM  stp 信号，低刹车
		INT3_EN;
		GIE_EN;
		P20_FUN_IO;
		P21_FUN_IO;
		P14_PU_EN;
		P21 = 0;
		PWM2_STP_LV;
		P14_FUN_STP;
		P14_OUT_DIS;
		key_bit();

		//step 10
		P0 = 0xa0;  //step 10
		P14_PU_EN;
		P21 = 0;
		PWM2_MD_EN;
		PWM2_STP_SOFT;  //软件刹车。刹车后进中断
		key_bit();

	}
}


