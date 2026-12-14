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
	key_Joystick_choose(); // 摇杆控制
	key_choose_data();
	clear_key();
}
void Key_New_init(void)
{
	// 复用按键先设为上拉输入；扫描时切换上下拉，始终关闭输出。
	// P02：L2 / START
	P02_FUN_IO;
	P02_OUT_DIS;
	P02_IN_EN;
	P02_PD_DIS;
	P02_PU_EN;

	// P03：L1 / SELECT
	P03_FUN_IO;
	P03_OUT_DIS;
	P03_IN_EN;
	P03_PD_DIS;
	P03_PU_EN;

	// P14：左 / 右
	P14_FUN_IO;
	P14_OUT_DIS;
	P14_IN_EN;
	P14_PD_DIS;
	P14_PU_EN;

	// P04：上 / 下
	P04_FUN_IO;
	P04_OUT_DIS;
	P04_IN_EN;
	P04_PD_DIS;
	P04_PU_EN;

	// P17：Y
	P17_FUN_IO;
	P17_OUT_DIS;
	P17_IN_EN;
	P17_PD_DIS;
	P17_PU_EN;

	// P00：A
	P00_FUN_IO;
	P00_OUT_DIS;
	P00_IN_EN;
	P00_PD_DIS;
	P00_PU_EN;

	// P01：X
	P01_FUN_IO;
	P01_OUT_DIS;
	P01_IN_EN;
	P01_PD_DIS;
	P01_PU_EN;

	// P20：B
	P20_FUN_IO;
	P20_OUT_DIS;
	P20_IN_EN;
	P20_PD_DIS;
	P20_PU_EN;

	// P15：MODE
	P15_FUN_IO;
	P15_OUT_DIS;
	P15_IN_EN;
	P15_PD_DIS;
	P15_PU_EN;

	// P07：摇左
	P07_FUN_IO;
	P07_OUT_DIS;
	P07_IN_EN;
	P07_PD_DIS;
	P07_PU_EN;

	// P12：摇右
	P12_FUN_IO;
	P12_OUT_DIS;
	P12_IN_EN;
	P12_PD_DIS;
	P12_PU_EN;
}

void Key_New_check_PullTouch()
{
	// 公共 R7 的高电平键逐脚扫描，避免多个内部下拉并联拖低信号。
	// 其余复用口保持上拉；当前口采样结束后也立即恢复上拉。
	P02_PD_DIS;
	P02_PU_EN;
	P03_PD_DIS;
	P03_PU_EN;
	P14_PD_DIS;
	P14_PU_EN;
	P04_PD_DIS;
	P04_PU_EN;
	CLR_WDT;
	CLR_WDT;

	// L2：仅本口使用下拉检测高电平。
	P02_PU_DIS;
	P02_PD_EN;
	P02_CLR;
	CLR_WDT;
	CLR_WDT;
	if (P0_2)
	{
		delay_1ms(delay_time);
		if (P0_2)
		{
			key[0][4] = 1;
		}
	}
	P02_PD_DIS;
	P02_PU_EN;
	P02_SET;
	CLR_WDT;
	CLR_WDT;

	// L1：仅本口使用下拉检测高电平。
	P03_PU_DIS;
	P03_PD_EN;
	P03_CLR;
	CLR_WDT;
	CLR_WDT;
	if (P0_3)
	{
		delay_1ms(delay_time);
		if (P0_3)
		{
			key[0][3] = 1;
		}
	}
	P03_PD_DIS;
	P03_PU_EN;
	P03_SET;
	CLR_WDT;
	CLR_WDT;

	// 左：仅本口使用下拉检测高电平。
	P14_PU_DIS;
	P14_PD_EN;
	P14_CLR;
	CLR_WDT;
	CLR_WDT;
	if (P1_4)
	{
		delay_1ms(delay_time);
		if (P1_4)
		{
			key[0][1] = 1;
		}
	}
	P14_PD_DIS;
	P14_PU_EN;
	P14_SET;
	CLR_WDT;
	CLR_WDT;

	// 上：仅本口使用下拉检测高电平。
	P04_PU_DIS;
	P04_PD_EN;
	P04_CLR;
	CLR_WDT;
	CLR_WDT;
	if (P0_4)
	{
		delay_1ms(delay_time);
		if (P0_4)
		{
			key[0][0] = 1;
		}
	}
	P04_PD_DIS;
	P04_PU_EN;
	P04_SET;
	CLR_WDT;
	CLR_WDT;
}

void Key_New_check_DownTouch()
{
	// 接 GND 的按键：使用内部上拉，按下检测低电平。
	P02_PD_DIS;
	P02_PU_EN;
	P02_SET;
	CLR_WDT;
	CLR_WDT;

	P03_PD_DIS;
	P03_PU_EN;
	P03_SET;
	CLR_WDT;
	CLR_WDT;

	P14_PD_DIS;
	P14_PU_EN;
	P14_SET;
	CLR_WDT;
	CLR_WDT;

	P04_PD_DIS;
	P04_PU_EN;
	P04_SET;
	CLR_WDT;
	CLR_WDT;

	// START
	if (P0_2 == 0)
	{
		delay_1ms(delay_time);
		if (P0_2 == 0)
		{
			key[1][5] = 1;
		}
	}

	// SELECT
	if (P0_3 == 0)
	{
		delay_1ms(delay_time);
		if (P0_3 == 0)
		{
			key[0][2] = 1;
		}
	}

	// 右
	if (P1_4 == 0)
	{
		delay_1ms(delay_time);
		if (P1_4 == 0)
		{
			key[1][1] = 1;
		}
	}

	// 下
	if (P0_4 == 0)
	{
		delay_1ms(delay_time);
		if (P0_4 == 0)
		{
			key[1][0] = 1;
		}
	}

	// Y
	if (P1_7 == 0)
	{
		delay_1ms(delay_time);
		if (P1_7 == 0)
		{
			key[2][3] = 1;
		}
	}

	// A
	if (P0_0 == 0)
	{
		delay_1ms(delay_time);
		if (P0_0 == 0)
		{
			key[2][5] = 1;
		}
	}

	// X
	if (P0_1 == 0)
	{
		delay_1ms(delay_time);
		if (P0_1 == 0)
		{
			key[2][4] = 1;
		}
	}

	// B
	if (P2_0 == 0)
	{
		delay_1ms(delay_time);
		if (P2_0 == 0)
		{
			key[2][2] = 1;
		}
	}

	// MODE
	if (P1_5 == 0)
	{
		delay_1ms(delay_time);
		if (P1_5 == 0)
		{
			key[0][5] = 1;
		}
	}

	// 摇左
	if (P0_7 == 0)
	{
		delay_1ms(delay_time);
		if (P0_7 == 0)
		{
			key[2][0] = 1;
		}
	}

	// 摇右
	if (P1_2 == 0)
	{
		delay_1ms(delay_time);
		if (P1_2 == 0)
		{
			key[2][1] = 1;
		}
	}
}

void Key_New_check_Key_Touch()
{
	char i = 0;
	char j = 0;
	for (i = 0; i < 3; i++)
	{
		for (j = 0; j < 6; j++)
		{
			if (key[i][j])
			{
				touch_key = 1;
				return; // 检测到按键后直接结束函数，退出两重循环
			}
		}
	}
}
