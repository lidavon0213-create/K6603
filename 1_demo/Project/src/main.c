
#include "main.h"
#include "key.h"
#include "lib_adc.h"
#include "YG_adc_num.h"
#include "stdio.h"
#include "sleep_game.h"
#include "conmonct_light.h"
#include "data.h"
#include "Rx_Choose.h"
#include "Motor_Pwm.h"

pdata u16 min_cnt = 0x00;
extern u8 Rx_flag;
// u8 pwm_status = 1;
u8 conmonct_frist = 0;
/**
 * 功能：运行手柄业务，软件升级请求保存成功后通过看门狗复位进入 Boot。
 * 参数：无。
 * 返回值：不返回。
 */
void main()
{
	u16 RF_temp = 0;
	u16 data_adc = 0x00;
	Rx_flag = 0;
	system_init();
	PORT_Init();
	UART_Init();
	key_init();
	ADC_Init();
	tim1_init();
	tim2_init();
	tim3_init();

	choose_first_data();
	/* 此板只有四轴 ADC，P11 的 R1 使用数字按键检测。 */

	GIE_EN;
	//check github mode vs code
	while (1)
	{
		CLR_WDT;
		Reason_Rx_Data_Choose_Funtion();

		/* 与 4.2 一致：收到模式命令后直接允许上报。 */
		//check github mode
		//check github mode two
		//check github mode vs code text
		//check github mode vs code text two
		if(Rx_flag == 1)
		//if (Rx_flag)
		{
			CLR_WDT;

			if (Rx_flag == 2)
			{
				choose_mode_value();
			}

			key_control_choose();
		}
		else
		{
			/* 未进入上报模式时显示普通等待灯。 */
			if (conmonct_frist == 0)
			{
				conmonct_wait_light_enable(wait_light_type);
			}
		}
		CLR_WDT;

		// RF_temp = Check_P05_AD();
		// printf("Data = %d \n",RF_temp);
		// Text_P05_AD();
		// L2 = Trigger_Percent_L2(0x05,L_Trigger);
		// R2 = Trigger_Percent_R2(0x06,R_Trigger);
		// delay_1ms(100);
		// delay_1ms(500);
	}
}
