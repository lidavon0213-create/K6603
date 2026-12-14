#include "sleep_game.h"
#include "key.h"
u16 time_min = 0x00;
//u8 wark_up_flag = 0x00;
u16 sleep_number = 0x00;

extern u8 commonct;
u8 sleep_flag = 0;
u8 no_commonct_type = 0;
u8 commonct_type_cnt = 0;

u8 sleep_type = 0;


void goto_sleep_game(void)
{
		WDT_C = 0X20;
		WDT_C |= 0x80;	//关闭wdt

		P03_IN_DIS;P03_OD_EN;P03_PU_DIS;P03_PD_EN;P03_CLR;

		P15_IN_DIS;P15_OD_EN;P15_PU_DIS;P15_PD_EN;P15_CLR;
		P14_IN_DIS;P14_OD_EN;P14_PU_DIS;P14_PD_EN;P14_CLR;

		P13_IN_DIS;P13_OD_EN;P13_PU_DIS;P13_PD_DIS;P13_CLR;
		P07_IN_DIS;P07_OD_EN;P07_PU_DIS;P07_PD_DIS;P07_CLR;
		//P05_IN_DIS;P05_OD_DIS;P05_PU_DIS;P05_PD_DIS;P05_CLR;
		P05_IN_DIS;P05_OUT_EN;P05_PU_DIS;P05_PD_DIS;P05_SET;

		P12_IN_DIS;P12_OD_EN;P12_PU_DIS;P12_PD_EN;P12_CLR;
		P11_IN_DIS;P11_OD_EN;P11_PU_DIS;P11_PD_EN;P11_CLR;
		
		P16_IN_EN;P16_OUT_DIS;P16_PD_DIS;P16_PU_EN;P16_CLR;
		P17_IN_EN;P17_OUT_DIS;P17_PD_EN;P17_PU_DIS;P17_CLR;
		P20_IN_EN;P20_OUT_DIS;P20_PD_EN;P20_PU_DIS;P20_CLR;
		P10_IN_EN;P10_OUT_DIS;P10_PD_EN;P10_PU_DIS;P10_CLR;
		P06_IN_EN;P06_OUT_DIS;P06_PD_EN;P06_PU_DIS;P06_CLR;
		P02_IN_EN;P02_OUT_DIS;P02_PD_DIS;P02_PU_EN;P02_CLR;

		//P21_IN_EN;P21_OUT_DIS;P21_PU_EN;P21_PD_DIS;P21_CLR;
		//P04_IN_EN;P04_OUT_DIS;P04_PU_EN;P04_PD_DIS;P04_CLR;

		//P21_IN_EN;P21_OUT_DIS;P21_PU_DIS;P21_PD_EN;P21_CLR;
		//P04_IN_EN;P04_OUT_DIS;P04_PU_DIS;P04_PD_EN;P04_CLR;

		//P21_IN_DIS;P21_OUT_EN;P21_PU_DIS;P21_PD_DIS;P21_CLR;
		//P04_IN_DIS;P04_OUT_EN;P04_PU_DIS;P04_PD_DIS;P04_CLR;

		//WDT_DIS;
		CLR_WDT;

		P16_OUT_DIS;P16_IN_EN;P16_PU_EN;P16_PD_DIS;
	
		P17_OUT_DIS;P17_IN_EN;P17_PU_EN;P17_PD_DIS;

		P02_OUT_DIS;P02_IN_EN;P02_PU_EN;P02_PD_DIS;
	
		P10_OUT_DIS;P10_IN_EN;P10_PU_EN;P10_PD_DIS;

		P20_OUT_DIS;P20_IN_EN;P20_PU_EN;P20_PD_DIS;
		INT0_EN;
	
		P12_FUN_TX0; P12_CLR;
		time_min = 0;
		ADC_DIS;
		VREF_DIS;
		TMR2_DIS;
		TMR3_DIS;
		TMR1_DIS;
		
		CLR_WDT;
		SLEEP_MD;

		P11_IN_DIS;	//与2.4G芯片进行沟通
		P11_PU_DIS;
		P11_OUT_EN;
		P11_SET;
		CLR_WDT;
		WDT_LRC_200MS;
 		P12_CLR;
		delay_1ms(1);
		while(1)
		{
			//P14_SET;
			//P14_IN_DIS;
			//UART0_TX_DAT(0xff);
		}

}

void wark_up(void)
{
	INT0_EN;

	//P16_INT_IF_CLR;
	//P16_POS_INT_DIS;
	//P16_NEG_INT_EN;
	
	//P17_INT_IF_CLR;
	//P17_POS_INT_DIS;
	//P17_NEG_INT_EN;

	//P10_INT_IF_CLR;
	//P10_POS_INT_DIS;
	//P10_NEG_INT_EN;

	P20_INT_IF_CLR;
	P20_POS_INT_DIS;
	P20_NEG_INT_EN;
		
	//P06_INT_IF_CLR;
	//P06_POS_INT_DIS;
	//P06_NEG_INT_EN;
	 
	P02_INT_IF_CLR;
	P02_POS_INT_DIS;
	P02_NEG_INT_EN;	
}

void wark_up_recover()
{
	INT0_DIS;
	P16_POS_INT_DIS;
	P16_NEG_INT_DIS;
	
	P17_POS_INT_DIS;
	P17_NEG_INT_DIS;
	
	//P20_POS_INT_DIS;
	//P20_NEG_INT_DIS;
	
	P10_POS_INT_DIS;
	P10_NEG_INT_DIS;

	//P06_POS_INT_DIS;
	//P06_NEG_INT_DIS;
	
	P02_POS_INT_DIS;
	P02_NEG_INT_DIS;
}
void sleep_init(void)
{
	P13_IN_DIS;
	P13_PU_DIS;
	P13_OUT_EN;
	P13_CLR;

	P07_IN_DIS;
	P07_PU_DIS;
	P07_OUT_EN;
	P07_CLR;

	P05_IN_DIS;
	P05_PU_DIS;
	P05_OUT_EN;
	P05_CLR;
}
void goto_sleep_text(void)
{
	u8 i = 0;
	//sleep_init();
	sleep_number = 45;
	
	if(commonct == 0 && sleep_flag == 0)
	{
		//no_commonct_type = 1;
		sleep_flag = 1;
		time_min = 0;
		commonct_type_cnt = 0;
	}
	
	if(commonct && sleep_flag)
	{
		//sleep_number = 45;
		//no_commonct_type = 0;
		sleep_flag = 0;
		time_min = 0;
		commonct_type_cnt = 0;
	}


	if((commonct == 0) && (time_min > sleep_number))	//未对码
	{
		sleep_type = 1;
		time_min = 0;
	}
	
	if(commonct && (time_min > sleep_number))	//对码
	{
		//sleep_type = 1;
		time_min = 0;
		commonct_type_cnt++;
	}
	if(commonct_type_cnt >= 10)
	{
		sleep_type = 1;
	}
	
	if(sleep_type)	
	{
		time_min = 0x00;
		wark_up();
		P12_OUT_EN;
		P12_IN_DIS;
		P12_FUN_TX0;
		delay_1ms(1);
		P11_IN_DIS;	//与2.4G芯片进行沟通
		P11_PU_DIS;
		P11_OUT_EN;
		P11_CLR;
		for(i = 0; i < 30;i++)
		{
			UART0_TX_DAT(0xCC);
			//UART0_TX_DAT(0xBB);
			UART0_TX_DAT(0xCC); 
			//UART0_TX_DAT(0xBB);
			UART0_TX_DAT(0xCC);
			//UART0_TX_DAT(0xBB);
		}
		//SLEEP_MD;
		goto_sleep_game();

	}
}

void goto_sleep_work(void)
{
	u8 i = 0;
	goto_sleep_game_work();

}
void goto_sleep_game_work(void)
{
		WDT_C = 0X20;
		WDT_C |= 0x80;	//关闭wdt
	
		//TMR2_DIS;
		//TMR3_DIS;
		
		CLR_WDT;
		SLEEP_MD;
		
}

