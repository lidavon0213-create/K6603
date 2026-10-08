#include "Key_New.h"
#include "key.h"
#include "data.h"
#include "lib_uart0.h"
#include "stdio.h"
#include "lib_adc.h"
#include "YG_adc_num.h"


void Key_New_Control()
{
	Key_New_check_PullTouch();
	Key_New_check_DownTouch();
	Key_New_check_Key_Touch();
	key_Joystick_choose();	//摇杆控制
	key_choose_data();		
	clear_key();
}
void Key_New_init(void)
{
/*
	By High And Low Touch Pin
*/
	P15_OUT_DIS;
	P15_IN_EN;
	
	P20_OUT_DIS;
	P20_IN_EN;
	
	P17_OUT_DIS;
	P17_IN_EN;
	
	P14_OUT_DIS;
	P14_IN_EN;
	
	P16_OUT_DIS;
	P16_IN_EN;

/*
	Only By GND Touch Pin
*/
	P12_OUT_DIS;
	P12_IN_EN;
	P12_PU_EN;
	P12_PD_DIS;
	
	P07_OUT_DIS;
	P07_IN_EN;
	P07_PU_EN;
	P07_PD_DIS;
	
	P01_OUT_DIS;
	P01_IN_EN;
	P01_PU_EN;
	P01_PD_DIS;
	
	P02_OUT_DIS;
	P02_IN_EN;
	P02_PU_EN;
	P02_PD_DIS;

/*
	Pin Set Out
*/
	P03_OUT_EN;
	P03_IN_DIS;
	P03_PU_DIS;
	P03_PD_DIS;

	P04_OUT_EN;
	P04_IN_DIS;
	P04_PU_DIS;
	P04_PD_DIS;
}

void Key_New_check_PullTouch()
{
	/*
		Set_Out Pin
	*/
	P03_SET;P04_CLR;
	CLR_WDT;CLR_WDT;

	/*
		Set_In Pin
	*/
	P15_PD_EN;CLR_WDT;CLR_WDT;
	P15_PU_DIS;CLR_WDT;CLR_WDT;
	
	P20_PD_EN;CLR_WDT;CLR_WDT;
	P20_PU_DIS;CLR_WDT;CLR_WDT;

	P17_PD_EN;CLR_WDT;CLR_WDT;
	P17_PU_DIS;CLR_WDT;CLR_WDT;

	P14_PD_EN;CLR_WDT;CLR_WDT;
	P14_PU_DIS;CLR_WDT;CLR_WDT;

	P16_PD_EN;CLR_WDT;CLR_WDT;
	P16_PU_DIS;CLR_WDT;CLR_WDT;

	if(P1_4)
	{
		delay_1ms(delay_time);
		if(P1_4)
		{
			key[0][1] = 1;
			P14_CLR;
		}
	}

	if(P1_5)
	{
		delay_1ms(delay_time);
		if(P1_5)
		{
			key[1][0] = 1;
		}
	}

	if(P2_0)
	{
		delay_1ms(delay_time);
		if(P2_0)
		{
			key[0][2] = 1;
		}
	}

	if(P1_7)
	{
		delay_1ms(delay_time);
		if(P1_7)
		{
			key[1][1] = 1;
		}
	}

	if(P1_6)
	{
		delay_1ms(delay_time);
		if(P1_6)
		{
			key[0][0] = 1;
		}
	}

	/*
		Check Mode Touch
	*/	

	P04_OUT_DIS;
	P04_IN_EN;
	P04_PU_EN;
	P04_PD_DIS;
	CLR_WDT;CLR_WDT;

	P14_OUT_EN;
	P14_IN_DIS;
	P14_PD_DIS;
	P14_PU_DIS;
	P14_CLR;
	CLR_WDT;CLR_WDT;

	if(P0_4 == 0)
	{
		delay_1ms(delay_time);
		if(P0_4 == 0)
		{
			key[0][5] = 1;
		}
	}

	/*
		Remove Pin Frist Flag
	*/
	P04_OUT_EN;
	P04_IN_DIS;
	P04_PU_DIS;
	P04_PD_DIS;
	CLR_WDT;CLR_WDT;

	P14_OUT_DIS;
	P14_IN_EN;
	P14_PD_DIS;
	P14_PU_DIS;
	CLR_WDT;CLR_WDT;
}

void Key_New_check_DownTouch()
{
	P04_SET;P03_SET;
	CLR_WDT;CLR_WDT;

	P15_PD_DIS;CLR_WDT;CLR_WDT;
	P15_PU_EN;CLR_WDT;CLR_WDT;

	P20_PD_DIS;CLR_WDT;CLR_WDT;
	P20_PU_EN;CLR_WDT;CLR_WDT;

	P17_PD_DIS;CLR_WDT;CLR_WDT;
	P17_PU_EN;CLR_WDT;CLR_WDT;

	P14_PD_DIS;CLR_WDT;CLR_WDT;
	P14_PU_EN;CLR_WDT;CLR_WDT;

	P16_PD_DIS;CLR_WDT;CLR_WDT;
	P16_PU_EN;CLR_WDT;CLR_WDT;

	if(P0_2 == 0)
	{
		delay_1ms(delay_time);
		if(P0_2 == 0)
		{
			key[0][3] = 1;
		
		}
	}

	if(P0_1 == 0)
	{
		delay_1ms(delay_time);
		if(P0_1 == 0)
		{
			key[0][4] = 1;
		
		}
	}

	if(P0_7 == 0)
	{
		delay_1ms(delay_time);
		if(P0_7 == 0)
		{
			key[2][0] = 1;

		}
	}

	if(P1_2 == 0)
	{
		delay_1ms(delay_time);
		if(P1_2 == 0)
		{
			key[2][1] = 1;

		}
	}

	if(P1_5 == 0)
	{
		delay_1ms(delay_time);
		if(P1_5 == 0)
		{
			key[2][2] = 1;

		}
	}

	if(P2_0 == 0)
	{
		delay_1ms(delay_time);
		if(P2_0 == 0)
		{
			key[2][3] = 1;

		}
	}

	if(P1_7 == 0)
	{
		delay_1ms(delay_time);
		if(P1_7 == 0)
		{
			key[2][4] = 1;

		}
	}

	if(P1_4 == 0)
	{
		delay_1ms(delay_time);
		if(P1_4 == 0)
		{
			key[2][5] = 1;

		}
	}

	if(P1_6 == 0)
	{
		delay_1ms(delay_time);
		if(P1_6 == 0)
		{
			key[1][5] = 1;

		}
	}
	
	
}

void Key_New_check_Key_Touch()
{
	char i = 0;
	char j = 0;
	for(i = 0; i < 3; i++)
	{
		for(j = 0; j < 6; j++)
		{
			if(key[i][j])
			{
				touch_key = 1;
			}
		}
	}
}

