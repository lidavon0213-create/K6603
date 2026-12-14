#include "Motor_Pwm.h"
#include "lib_pwm2.h"
#include "lib_pwm0.h"

u16 LMotor_number = 0x00;
u16 RMotor_number = 0x00;

void Pwm0_init(void)
{
	P01_IN_DIS;
	P01_PD_DIS;
	P01_PU_DIS;
	P01_OUT_EN;
	
	P01_FUN_PWM01;       //P01输出PWM01,注意P01要设置为输出

	PWM0_EDGE_MD;        //pwm0边沿模式
	PWM0_CH1_H_L;        //pwm01正向输出

	PWM0_TMR3_S;         //PWM时基选择为TMR3
	TMR3_CYH = 0X0F;     //PWM最大周期为0XFFF
	TMR3_CYL = 0XFF;
	PWM0_R1_WR(0);  //PWM00输出占空比为1/2
	TMR3_HRC;            //选择HRC 最快28m
	TMR3_EN;             //TMR3使能
	
	PWM0_MD_EN;          //pwm使能
}

void Pwm2_init(void)
{
	P21_IN_DIS;
	P21_OUT_EN;
	
	P21_FUN_PWM21;       //P21输出PWM21,注意P21要设置为输出

	PWM2_EDGE_MD;        //pwm2边沿模式
	PWM2_CH1_H_L;        //pwm21正向输出

	PWM2_TMR3_S;         //PWM时基选择为TMR3
	TMR3_CYH = 0X0F;     //PWM最大周期为0XFFF
	TMR3_CYL = 0XFF;
	PWM0_R1_WR(0);  //PWM00输出占空比为1/2
	TMR3_HRC;            //选择HRC 最快28m
	TMR3_EN;             //TMR3使能
	
	PWM2_MD_EN;          //pwm使能
}

void LMotorControl_Pwm2(u8 Value)
{
	u16 pwm_value = Value * 41;
	
	PWM2_MD_DIS;

	if(pwm_value > 0xFFF)
	{
		P21_FUN_IO;
		P21_SET;
		return;
	}
	P21_FUN_PWM21;
	PWM2_R1_WR(pwm_value);
	PWM2_MD_EN;
	
}

void RMotorControl_Pwm0(u8 Value)
{
	u16 pwm_value = Value * 41;
	
	PWM0_MD_DIS;
	if(pwm_value > 0xFFF)
	{
		P01_FUN_IO;
		P01_SET;
		return;
	}
	P01_FUN_PWM01;
	PWM0_R1_WR(pwm_value);
	PWM0_MD_EN;
}

void pwm_text()
{
		P01_IN_DIS;
		P01_PD_DIS;
		P01_PU_DIS;
		P01_OUT_EN;

		P01_FUN_PWM01;       //P01输出PWM01,注意P01要设置为输出

		PWM0_EDGE_MD;        //pwm0边沿模式
		PWM0_CH1_H_L;        //pwm01正向输出
		PWM0_TMR3_S;         //PWM时基选择为TMR3
		TMR3_CYH = 0X0F;     //PWM最大周期为0XFFF
		TMR3_CYL = 0XFF;
		PWM0_R1_WR(0x0500);  //PWM00输出占空比为1/2
		TMR3_HRC;            //选择HRC 最快28m
		TMR3_EN;             //TMR3使能
		PWM0_MD_EN;          //pwm使能
}
