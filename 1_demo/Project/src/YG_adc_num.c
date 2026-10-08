 #include "YG_adc_num.h"
#include "stdio.h"
#include "lib_uart0.h"
#include "lib_adc.h"
/*
	way:
		LF->1	LB->2	LL->3	LR->4
		RF->5	RB->6	RL->7	RR->8
*/
/* 为 256 字节 UART 接收缓冲区完整预留 XRAM。 */
u16 LFB_first_data = 0x00;
u16 LLR_first_data = 0x00;
u16 RFB_first_data = 0x00;
u16 RLR_first_data = 0x00;

#define abc_small_data 1900 
#define abc_big_data 2000

#define percent_big_data 3900



void choose_first_data(void)
{
	LFB_first_data = key_Joystick(1);
	LLR_first_data = key_Joystick(2);
	RFB_first_data = key_Joystick(3);
	RLR_first_data = key_Joystick(4);

	if(LFB_first_data > 1950)
	{
		LFB_first_data = abc_big_data;
	}
	else
	{
		LFB_first_data = abc_small_data;
	}

	if(LLR_first_data > 1950)
	{
		LLR_first_data = abc_big_data;
	}
	else
	{
		LLR_first_data = abc_small_data;
	}

	if(RFB_first_data > 1950)
	{
		RFB_first_data = abc_big_data;
	}
	else
	{
		RFB_first_data = abc_small_data;
	}

	if(RLR_first_data > 1950)
	{
		RLR_first_data = abc_big_data;
	}
	else
	{
		RLR_first_data = abc_small_data;
	}
}

u8 count_adc_percent(u8 channe,u8 way)
{	
	u8 percent_num = 0x00;
	int data_num = 0x00;
	int one_percent = 0x00;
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

	if(first_data > data_num)
	{
		data_num = first_data - data_num;
		one_percent = (first_data - last_data) / 128;
	}
	else
	{
		data_num  -= first_data;
		one_percent = (last_data - first_data) / 128;
	}
	percent_num = (data_num / one_percent);

	//printf("%d\n",data_num);
	//printf("%d\n",one_percent);
	//printf("%c",percent_num);
	if(percent_num > 128)
	{
		percent_num = 128;
	}
	if(percent_num < 20)
	{
		percent_num = 0;
	}
	return percent_num;
}

uint16_t key_Joystick(u8 channe)
{
	uint16_t data1 = 0x00;
	ADC_RVDD_AVG2; //配置参考源	电源电压
	if(channe == 0x02)	//L左右
	{
		ADC_P06_AN2;
	}
	else if(channe == 0x01)//L上下
	{
		ADC_P05_AN3;
	}
	else if(channe == 0x04)//R上下
	{
		ADC_P11_AN16;
	}
	else if(channe == 0x03)//R左右
	{
		ADC_P13_AN13;
	}
	delay_1ms(tim_adc);
	ADC_SOFT_TG; 	//开启ADC转换
	ADC_WAIT;
	ADC_INT_IF_CLR; //清中断标志位

	ADC_SOFT_TG; 	//开启ADC转换
	ADC_WAIT;
	data1 = ADC_DATA_RD();	// 获取第二次转换的值
	ADC_INT_IF_CLR; //清中断标志位

	//printf("%d \n",data1);
	return data1;
}
