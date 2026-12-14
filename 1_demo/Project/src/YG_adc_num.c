#include "YG_adc_num.h"
#include "stdio.h"
#include "lib_uart0.h"
#include "lib_adc.h"
// #include ""
/*
	way:
		LF->1	LB->2	LL->3	LR->4
		RF->5	RB->6	RL->7	RR->8
*/
pdata u16 LFB_first_data = 0x00;
pdata u16 LLR_first_data = 0x00;
pdata u16 RFB_first_data = 0x00;
pdata u16 RLR_first_data = 0x00;
pdata u16 R_Trigger = 0x00;
pdata u16 L_Trigger = 0x00;

u8 key_adc_cnt = 0;
u8 adc_before_flag = 0;

#define abc_small_data 1900
#define abc_big_data 2000
#define percent_big_data 4000
#define die_adc 10

#define check_adc_max_cnt 10

#define R2_percent_big_data 3900

#define die_adc_L2 700
#define die_high 250

/* 四轴中心值按各自的实际 ADC 通道采样。 */
static u16 initial_axis(u8 channel)
{
	if (key_Joystick(channel) > 1950)
	{
		return abc_big_data;
	}
	return abc_small_data;
}

void choose_first_data(void)
{
	LFB_first_data = initial_axis(1);
	LLR_first_data = initial_axis(2);
	RFB_first_data = initial_axis(4);
	RLR_first_data = initial_axis(3);
}

u8 count_adc_percent(u8 channe, u8 way)
{
	u16 percent_num = 0x00;
	u16 data_num = 0x00;
	u16 one_percent = 0;
	u16 first_data = 0;
	u16 last_data = 0;
	switch (way)
	{
	case 1:
		first_data = LFB_first_data;
		last_data = 0;
		break;
	case 2:
		first_data = LFB_first_data;
		last_data = percent_big_data;
		break;
	case 3:
		first_data = LLR_first_data;
		last_data = percent_big_data;
		break;
	case 4:
		first_data = LLR_first_data;
		last_data = 0;
		break;

	case 5:
		first_data = RFB_first_data;
		last_data = 0;
		break;
	case 6:
		first_data = RFB_first_data;
		last_data = percent_big_data;
		break;
	case 7:
		first_data = RLR_first_data;
		last_data = percent_big_data;
		break;
	case 8:
		first_data = RLR_first_data;
		last_data = 0;
		break;
	default:
		return -1;
	}
	data_num = key_Joystick(channe);

	// printf("data_num = %d\n",data_num);

	if (first_data > data_num)
	{
		data_num = first_data - data_num;
		one_percent = (first_data - last_data) / 128;
	}
	else
	{
		data_num -= first_data;
		one_percent = (last_data - first_data) / 128;
	}
	percent_num = (data_num / one_percent);

	// printf("one_percent = %d\n",one_percent);
	// printf("first_data = %d\n",first_data);
	// printf("percent_num = %d\n",percent_num);

	if (percent_num > 128)
	{
		percent_num = 128;
	}
	if (percent_num < die_adc)
	{
		percent_num = 0;
	}
	return percent_num;
}

uint16_t key_Joystick(u8 channe)
{
	uint16_t data1 = 0x00;
	ADC_RVDD_AVG2;		// 配置参考源	电源电压
	if (channe == 0x02) // L左右
	{
		ADC_P21_AN8;
	}
	else if (channe == 0x01) // L上下
	{
		ADC_P00_AN7;
	}
	else if (channe == 0x04) // R上下
	{
		ADC_P03_AN5;
	}
	else if (channe == 0x03) // R左右
	{
		ADC_P01_AN6;
	}
	else
	{
		/* P13 为串口、P04 为按键，拒绝旧版模拟扳机通道。 */
		return 0;
	}

	delay_1ms(tim_adc);
	ADC_SOFT_TG; // 开启ADC转换
	ADC_WAIT;
	ADC_INT_IF_CLR; // 清中断标志位

	ADC_SOFT_TG; // 开启ADC转换
	ADC_WAIT;
	data1 = ADC_DATA_RD(); // 获取第二次转换的值
	ADC_INT_IF_CLR;		   // 清中断标志位

	// printf("%d\n",data1);
	return data1;
}

void Trigger_Frist_Value(void)
{
	u32 L_Value = 0x00;
	u32 R_Value = 0x00;

	u8 i = 0;

	for (i = 0; i < 20; i++)
	{
		L_Value += key_Joystick(5);
		R_Value += key_Joystick(6);
	}
	L_Value = L_Value / 20;
	R_Value = R_Value / 20;

	L_Trigger = L_Value;
	R_Trigger = R_Value;
}

u8 Trigger_Percent_L2(u8 channe, u16 first_value)
{
	u16 percent_num = 0x00;
	u16 data_num = 0x00;
	u16 one_percent = 0x00;
	u8 i = 0;

	for (i = 0; i < 5; i++)
	{
		data_num += key_Joystick(channe);
	}
	data_num /= 5;

	if (first_value < data_num)
	{
		return 0;
	}

	one_percent = (first_value - die_adc_L2) / 255;

	percent_num = (first_value - data_num) / one_percent;

	if (percent_num > die_high)
	{
		percent_num = 255;
	}

	if (percent_num < die_adc)
	{
		percent_num = 0;
	}

	// printf("data_num = %d\n",data_num);
	// printf("one_percent = %d\n",one_percent);
	// printf("percent_num = %d\n",percent_num);

	return percent_num;
}

u8 Trigger_Percent_R2(u8 channe, u16 first_value)
{
	u16 percent_num = 0x00;
	u16 data_num = 0x00;
	u16 one_percent = R2_percent_big_data / 255;
	u8 i = 0;

	for (i = 0; i < 5; i++)
	{
		data_num += key_Joystick(channe);
	}
	data_num /= 5;

	percent_num = (data_num - first_value) / one_percent;

	if (percent_num > 240)
	{
		percent_num = 255;
	}

	if (percent_num < die_adc)
	{
		percent_num = 0;
	}

	// printf("data_num = %d\n",data_num);
	// printf("one_percent = %d\n",one_percent);
	// printf("percent_num = %d\n",percent_num);

	return percent_num;
}

u16 Text_P05_AD(void)
{
	u16 adc_number = 0x00;

	ADC_RVDD_AVG2; // 配置参考源	电源电压
	ADC_P05_AN3;

	delay_1ms(tim_adc);
	ADC_SOFT_TG; // 开启ADC转换
	ADC_WAIT;
	ADC_INT_IF_CLR; // 清中断标志位

	ADC_SOFT_TG; // 开启ADC转换
	ADC_WAIT;
	adc_number = ADC_DATA_RD(); // 获取第二次转换的值
	ADC_INT_IF_CLR;				// 清中断标志位

	printf("%d\n", adc_number);
	return adc_number;
}

u8 Check_P05_AD_before(void)
{
	u16 adc_number = 0x00;
	u8 adc_num_flag = 0;
	ADC_RVDD_AVG2; // 配置参考源	电源电压
	ADC_P05_AN3;

	ADC_SOFT_TG; // 开启ADC转换
	ADC_WAIT;
	ADC_INT_IF_CLR; // 清中断标志位

	ADC_SOFT_TG; // 开启ADC转换
	ADC_WAIT;
	adc_number = ADC_DATA_RD(); // 获取第二次转换的值
	ADC_INT_IF_CLR;				// 清中断标志位

	// printf("adc_number = %d\n",adc_number);
	if (adc_number > 3800)
	{
		key_adc_cnt++;
		adc_num_flag = 0;
	}
	else if (adc_number > 2600)
	{
		key_adc_cnt++;
		adc_num_flag = 1;
	}

	else if (adc_number > 1900)
	{
		key_adc_cnt++;
		adc_num_flag = 2;
	}
	else if (adc_number > 1300)
	{
		key_adc_cnt++;
		adc_num_flag = 3;
	}

	if (adc_num_flag != adc_before_flag)
	{
		key_adc_cnt = 0;
		adc_before_flag = adc_num_flag;
	}

	if (key_adc_cnt > check_adc_max_cnt)
	{
		key_adc_cnt = check_adc_max_cnt;
		return adc_before_flag;
	}
	return 0;
}

u8 Check_P05_AD(void)
{
	u16 adc_number = 0x00;
	u8 adc_num_flag = 0;
	ADC_RVDD_AVG2; // 配置参考源	电源电压
	ADC_P05_AN3;

	ADC_SOFT_TG; // 开启ADC转换
	ADC_WAIT;
	ADC_INT_IF_CLR; // 清中断标志位

	ADC_SOFT_TG; // 开启ADC转换
	ADC_WAIT;
	adc_number = ADC_DATA_RD(); // 获取第二次转换的值
	ADC_INT_IF_CLR;				// 清中断标志位

	// printf("adc_number = %d\n",adc_number);
	if (adc_number > 3800)
	{
		adc_num_flag = 0;
	}
	else if (adc_number > 2600)
	{
		adc_num_flag += 1;
	}

	ADC_CH_DIS;

	P05_IN_EN;

	if (P0_5 == 0)
	{
		delay_1ms(5);
		if (P0_5 == 0)
		{
			adc_num_flag += 2;
		}
	}

	P05_IN_DIS;

	return adc_num_flag;
}
