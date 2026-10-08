#include "Sleep_New.h"
#include "lib_adc.h"

#define wait_adc 1

#define adc_high 3000
#define adc_low	250 

void Sleep_New_init()
{
	char i = 0;
	
	Sleep_New_Deinit();
	wark_up_New_init();
	CLR_WDT;
	WDT_C = 0x20;

	for(i = 0; i < 100;i++)
	{
		UART0_TX_DAT(0xCC);
	}
	
	SLEEP_MD;

	P21_FUN_IO;
	P21_IN_DIS;	//与2.4G芯片进行沟通
	P21_PU_DIS;
	P21_OUT_EN;
	P21_SET;
	
	CLR_WDT;
	WDT_LRC_200MS;
	delay_1ms(1);
	while(1)
	{

	}
}


/*
	check link yes or no 

	return:	1；link is ok	0：link is bad
*/
u8 Check_Light_OnOff(void)
{
	uint16_t data1 = 0x00;
	ADC_RVDD_AVG2; //配置参考源	电源电压

	ADC_P00_AN7;

	delay_1ms(wait_adc);
	ADC_SOFT_TG; 	//开启ADC转换
	ADC_WAIT;
	ADC_INT_IF_CLR; //清中断标志位

	ADC_SOFT_TG; 	//开启ADC转换
	ADC_WAIT;
	data1 = ADC_DATA_RD();	// 获取第二次转换的值
	ADC_INT_IF_CLR; //清中断标志位

	//printf("ADC:%d\n",data1);

	if((data1 < adc_low) || (data1 > adc_high))
	{
		return 1;
	}

	return 0;
			
}


/*
		只支持Mode唤醒
*/
void wark_up_New_init()
{
	//输入检测

	P20_IN_EN;
	P20_OUT_DIS;
	
	P20_PU_EN;
	P20_PD_DIS;
	P20_SET;

		
	P04_IN_EN;
	P04_OUT_DIS;
	
	P04_PU_EN;
	P04_PD_DIS;
	P04_SET;



	P16_IN_EN;
	P16_OUT_DIS;
	
	P16_PU_EN;
	P16_PD_DIS;
	P16_SET;



//	对应按键中断
/*
	P20_INT_IF_CLR;

	P20_POS_INT_DIS;
	P20_NEG_INT_EN;
*/	

	P04_INT_IF_CLR;
	
	P04_POS_INT_DIS;
	P04_NEG_INT_EN;
	
/*		
	P16_INT_IF_CLR;
	
	P16_POS_INT_DIS;
	P16_NEG_INT_EN;	
*/

	INT0_EN;
	
}

void Sleep_New_Deinit()
{
	ADC_DIS;VREF_DIS;
	TMR2_DIS;TMR0_DIS;TMR1_DIS;TMR3_DIS;

	P0_OE = 0xFF;P1_OE = 0xFF;P2_OE = 0xFF;
	P0_DAT = 0x00;P1_DAT = 0x00;P2_DAT = 0x00;

	P0_IE = 0x00;P1_IE = 0x00;P2_IE = 0x00;
	P0_PDE = 0xFF;P1_PDE = 0xFF;P2_PDE = 0xFF;
	P0_PUE = 0X00;P1_PUE = 0X00;P2_PUE = 0x00;

	P00_OUT_DIS;P00_IN_DIS;P00_PD_DIS;P00_PU_DIS;
	P10_OUT_DIS;P10_IN_DIS;P10_PD_DIS;P10_PU_DIS;
}
