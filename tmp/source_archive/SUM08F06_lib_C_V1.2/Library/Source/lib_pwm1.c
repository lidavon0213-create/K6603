/*********************************************************
*Copyright (C)
*文件名:
*作  者:
*版  本:	V1.00
*日  期:
**********************************************************/

#include "lib_pwm1.h"

/*********************************************************
函数名:	PWM1_R0_WR
描  述:	PWM10占空比设定
输入值: 16位值
输出值: 无
返回值: 无
**********************************************************/
void PWM1_R0_WR(unsigned int pwm_r0)
{
	unsigned int tmp_data;
	tmp_data = pwm_r0>>8;
	PWM1_R0L = (unsigned char)pwm_r0;
	PWM1_R0H = (unsigned char)tmp_data;
}

/*********************************************************
函数名:	PWM1_R1_WR
描  述:	PWM11占空比设定
输入值: 16位值
输出值: 无
返回值: 无
**********************************************************/
void PWM1_R1_WR(unsigned int pwm_r1)
{
	unsigned int tmp_data;
	tmp_data = pwm_r1>>8;
	PWM1_R1L = (unsigned char)pwm_r1;
	PWM1_R1H = (unsigned char)tmp_data;
}

/*********************************************************
函数名:	PWM1_R0_RD
描  述:	读取PWM1_R0
输入值: 无
输出值: 16位值
返回值: 无
**********************************************************/
unsigned int PWM1_R0_RD(void)
{
	unsigned int tmp_data;
	tmp_data = PWM1_R0H;
	tmp_data = tmp_data<<8;
	tmp_data = tmp_data + PWM1_R0L;
	return  tmp_data;
}

/*********************************************************
函数名:	PWM1_R1_RD
描  述:	读取PWM1_R1
输入值: 无
输出值: 16位值
返回值: 无
**********************************************************/
unsigned int PWM1_R1_RD(void)
{
	unsigned int tmp_data;
	tmp_data = PWM1_R1H;
	tmp_data = tmp_data<<8;
	tmp_data = tmp_data + PWM1_R1L;
	return  tmp_data;
}

/*********************************************************
函数名:	PWM1_DT_WR
描  述:	PWM11占空比设定
输入值: 16位值
输出值: 无
返回值: 无
**********************************************************/
void PWM1_DT_WR(unsigned char pwm_dt)
{
	PWM1_DT = pwm_dt;
}

/*********************************************************
函数名:	PWM1_DT_RD
描  述:	读取PWM1_DT
输入值: 无
输出值: 8位值
返回值: 无
**********************************************************/
unsigned char PWM1_DT_RD(void)
{
	unsigned char tmp_data;
	tmp_data = PWM1_DT;
	return  tmp_data;
}


