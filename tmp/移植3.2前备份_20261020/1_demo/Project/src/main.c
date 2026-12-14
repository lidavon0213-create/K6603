#include "main.h"
#include "key.h"
#include "Key_New.h"
#include "lib_adc.h"
#include "YG_adc_num.h"
#include "stdio.h"
#include "sleep_game.h"
#include "conmonct_light.h"
#include "Sleep_New.h"
#include "app_ota.h"

extern unsigned char R_TxData[10];
// extern u8 wark_up_flag;
u8 commonct = 0x00;
extern u16 sleep_number;
extern u8 touch_key;
extern u8 commonct_flag_dis;

#define s_cnt 300
#define s_cnt_timeout 500
#define light_max_cnt 300

void main(void)
{
	u16 work_time = 0;
	u16 light_cnt = 0;
	u8 delay_cnt = 0;
	u8 sleep_work_status = 0;
	u8 sleep_work_status_1 = 0;
	u8 check_light_status = 1;
	system_init();

	// PORT_Init();
	UART_Init();
	// Key_New_init();
	ADC_Init();
	tim2_init(); // ������ʱ��
	choose_first_data();

	PORT_init_new();
	GIE_EN; // ȫж
	while (1)
	{
		CLR_WDT;
		// if (check_light_status)
		// {
		// 	if (Check_Light_OnOff() == 0) // ��⵱ǰ������Ƿ�ر�
		// 	{
		// 		light_cnt++;
		// 	}
		// 	else
		// 	{
		// 		light_cnt = 0;
		// 	}
		// }

		// if (light_cnt > light_max_cnt)
		// {
		// 	Sleep_New_init();
		// }

		// Key_New_Control();
		// touch_key = 0;

		// printf("ccc");
		// key_control_choose();
		// P11_SET;
		// P11_CLR;

		// delay_1ms(500);
	}
}
