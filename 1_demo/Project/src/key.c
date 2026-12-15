#include "key.h"
#include "data.h"
#include "YG_adc_num.h"

xdata u8 key[16] = {0x00}; // 按键触发标志
xdata u8 LF = 0;
xdata u8 LB = 0;
xdata u8 LL = 0;
xdata u8 LR = 0;
xdata u8 RF = 0;
xdata u8 RB = 0;
xdata u8 RL = 0;
xdata u8 RR = 0;
xdata u8 L2 = 0;
xdata u8 R2 = 0;
xdata u8 touch_key;
xdata u8 continuous_flag = 0;

#define delay_time 5

/**
 * 功能：初始化按键、摇杆及指示灯引脚。
 * 参数：无。
 * 返回值：无。
 */
void key_init(void)
{
	/* 撤销旧 GPIO/ADC 复用，P12/P13 的 UART 复用由 PORT_Init 保留。 */
	P0_FUNC0 = 0;
	P0_FUNC1 = 0;
	P0_FUNC2 = 0;
	P0_FUNC3 = 0;
	P1_FUNC0 = 0;
	P1_FUNC2 = 0;
	P1_FUNC3 = 0;
	P2_FUNC0 = 0;

	/* P05=A、P06=X、P07=B、P10=Y，均为上拉低电平按键。 */
	P05_OUT_DIS;
	P05_IN_EN;
	P05_PD_DIS;
	P05_PU_EN;

	P06_OUT_DIS;
	P06_IN_EN;
	P06_PD_DIS;
	P06_PU_EN;

	P07_OUT_DIS;
	P07_IN_EN;
	P07_PD_DIS;
	P07_PU_EN;

	P10_OUT_DIS;
	P10_IN_EN;
	P10_PD_DIS;
	P10_PU_EN;

	/* 实板 P11 是 R2，P04/P02 分别是左右摇杆按下。 */
	P11_OUT_DIS;
	P11_IN_EN;
	P11_PD_DIS;
	P11_PU_EN;

	P04_OUT_DIS;
	P04_IN_EN;
	P04_PD_DIS;
	P04_PU_EN;

	P02_OUT_DIS;
	P02_IN_EN;
	P02_PD_DIS;
	P02_PU_EN;

	/* P17 上下、P16 左右，扫描时切换弱上下拉。 */
	P17_OUT_DIS;
	P17_IN_EN;
	P17_PU_DIS;
	P17_PD_DIS;

	P16_OUT_DIS;
	P16_IN_EN;
	P16_PU_DIS;
	P16_PD_DIS;

	/* 四轴模拟输入：左纵 P00、左横 P21、右纵 P03、右横 P01。 */
	P00_OUT_DIS;
	P00_IN_DIS;
	P00_PU_DIS;
	P00_PD_DIS;

	P21_OUT_DIS;
	P21_IN_DIS;
	P21_PU_DIS;
	P21_PD_DIS;

	P03_OUT_DIS;
	P03_IN_DIS;
	P03_PU_DIS;
	P03_PD_DIS;

	P01_OUT_DIS;
	P01_IN_DIS;
	P01_PU_DIS;
	P01_PD_DIS;

	/* P14 共用 MODE/TURBO，默认上拉，MODE 按下接地。 */
	P14_OUT_DIS;
	P14_IN_EN;
	P14_PD_DIS;
	P14_PU_EN;

	/* P15/P20 各控制两颗灯；默认高阻关闭，点亮时使用推挽。 */
	P15_OUT_DIS;
	P15_IN_DIS;
	P15_PU_DIS;
	P15_PD_DIS;
	P15_OD_DIS;

	P20_OUT_DIS;
	P20_IN_DIS;
	P20_PU_DIS;
	P20_PD_DIS;
	P20_OD_DIS;
}

void key_control_choose(void)
{
	xdata u8 number_data[30] = {0x00};

	CLR_WDT;
	check_direction_mode();
	CLR_WDT;
	check_function_shoulder();
	CLR_WDT;
	key_Joystick_choose();

	if ((TMR3_C0 & 0x80) == 0)
	{
		control_light(mode);
	}
	
	choose_mode(mode, number_data);
	delay_1ms(5);
	clear_key();
}

void clear_key(void)
{
	u8 i;
	for (i = 0; i < 16; i++)
	{
		key[i] = 0;
	}
	L2 = 0;
	R2 = 0;
	continuous_flag = 0;
}

void key_Joystick_choose(void)
{
	LF = count_adc_percent(0x01, 2);
	LB = count_adc_percent(0x01, 1);
	LL = count_adc_percent(0x02, 3);
	LR = count_adc_percent(0x02, 4);
	RF = count_adc_percent(0x04, 6);
	RB = count_adc_percent(0x04, 5);
	RL = count_adc_percent(0x03, 7);
	RR = count_adc_percent(0x03, 8);

}

/**
 * 功能：扫描并消抖 R2、摇杆按键及功能键，记录本轮按键状态。
 * 参数：无。
 * 返回值：无。
 */
void check_function_shoulder(void)
{
	if (P1_1 == 0) // R2 数字按键，低电平按下
	{
		delay_1ms(delay_time);
		if (P1_1 == 0)
		{
			R2 = 0xFFU;
		}
	}

	if (P0_2 == 0) // 右摇杆按下
	{
		delay_1ms(delay_time);
		if (P0_2 == 0)
		{
			key[6] = 1;
		}
	}
	if (P0_4 == 0) // 左摇杆按下
	{
		delay_1ms(delay_time);
		if (P0_4 == 0)
		{
			key[4] = 1;
		}
	}

	P14_PU_DIS;
	P14_PD_EN;
	CLR_WDT;
	CLR_WDT;
	CLR_WDT;
	if (P1_4) // TURBO 经 10K 电阻接电源
	{
		delay_1ms(delay_time);
		if (P1_4)
		{
			continuous_flag = 0xBB;
		}
	}

	P14_PD_DIS;
	P14_PU_EN;
	CLR_WDT;
	CLR_WDT;
	CLR_WDT;
	if (P1_4 == 0) // MODE 直接接地
	{
		delay_1ms(delay_time);
		if (P1_4 == 0)
		{
			key[12] = 1;
			mode_touch_flag = 1;
		}
	}

	if (P1_0 == 0) // Y
	{
		delay_1ms(delay_time);
		if (P1_0 == 0)
		{
			key[15] = 1;
		}
	}
	if (P0_5 == 0) // A
	{
		delay_1ms(delay_time);
		if (P0_5 == 0)
		{
			key[3] = 1;
		}
	}
	if (P0_7 == 0) // B
	{
		delay_1ms(delay_time);
		if (P0_7 == 0)
		{
			key[14] = 1;
		}
	}
	if (P0_6 == 0) // X
	{
		delay_1ms(delay_time);
		if (P0_6 == 0)
		{
			key[7] = 1;
		}
	}
}

void check_direction_mode(void)
{
	P17_PU_DIS;
	P17_PD_EN;
	CLR_WDT;
	CLR_WDT;
	CLR_WDT;
	if (P1_7) // 上
	{
		delay_1ms(delay_time);
		if (P1_7)
		{
			key[8] = 1;
		}
	}
	P17_PD_DIS;
	P17_PU_EN;
	CLR_WDT;
	CLR_WDT;
	CLR_WDT;
	if (P1_7 == 0) // 下
	{
		delay_1ms(delay_time);
		if (P1_7 == 0)
		{
			key[9] = 1;
		}
	}

	P16_PU_DIS;
	P16_PD_EN;
	CLR_WDT;
	CLR_WDT;
	CLR_WDT;
	if (P1_6) // 右
	{
		delay_1ms(delay_time);
		if (P1_6)
		{
			key[10] = 1;
		}
	}
	P16_PD_DIS;
	P16_PU_EN;
	CLR_WDT;
	CLR_WDT;
	CLR_WDT;
	if (P1_6 == 0) // 左
	{
		delay_1ms(delay_time);
		if (P1_6 == 0)
		{
			key[11] = 1;
		}
	}
}
