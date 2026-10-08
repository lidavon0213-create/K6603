#include "time.h"


void time_init()
{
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
}
