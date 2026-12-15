#include "conmonct_light.h"

u8 wait_light_type = 0;

u8 commonct_flag = 0;	//连接次数
u8 commonct_flag_dis = 0;	
u8 commonct_type = 0;	//连接状态
u8 conmonct_game = 0x00;
u8 conmonct_wait = 0x00;
extern u16 sleep_number;
extern u8 commonct;
extern u8 tm1_max_cnt;


/**
 * 功能：停止协议灯分时驱动，显示单颗等待灯。
 * 参数：light_type 为等待灯序号。
 * 返回值：无。
 */
void conmonct_wait_light_enable(u8 light_type)
{
	light_mux_mode = 0;
	P15_OUT_DIS;
	P15_IN_DIS;
	P20_OUT_DIS;
	P20_IN_DIS;

	switch (light_type)
	{
	case 1: // 只亮 LED1
		P15_CLR;
		P15_OUT_EN;
		break;
	case 2: // 只亮 LED4
		P20_CLR;
		P20_OUT_EN;
		break;
	case 3: // 只亮 LED3
		P20_SET;
		P20_OUT_EN;
		break;
	case 4: // 只亮 LED2
		P15_SET;
		P15_OUT_EN;
		break;
	default:
		tm1_max_cnt += 10;
		wait_light_type = 1;
		break;
	}
}

/**
 * 功能：关闭等待灯与串口闪灯，释放灯脚以便切换到对应协议灯效。
 * 参数：无。
 * 返回值：无。
 */
void conmonct_wait_light_disable(void)
{
	TMR3_DIS;
	TMR3_INT_IF_CLR;
	light_mux_mode = 0;
	TMR1_DIS;

	P15_OUT_DIS;
	P15_IN_DIS;
	
	P20_OUT_DIS;
	P20_IN_DIS;
}
/*
void conmonct_light_init()
{
	if(commonct == 1)
	{
		conmonct_light_1();
	}
	else if(commonct == 2)
	{
		conmonct_light_2();
	}
	else if(commonct == 0)
	{
		conmonct_light_0();
	}	
}

void conmonct_light_0()
{
	CLR_WDT;
	TMR3_EN;
}

void conmonct_light_1()
{
	CLR_WDT;
	TMR3_DIS;
	P14_CLR;
	P15_SET;
}

void conmonct_light_2()
{
	CLR_WDT;
	TMR3_DIS;
	P14_SET;
	P15_CLR;
}
*/


uint16_t AD_judge()
{
	uint16_t data1 = 0x00;
	ADC_RVDD_AVG2; //配置参考源	电源电压
	ADC_P11_AN16;

	ADC_SOFT_TG; 	//开启ADC转换
	ADC_WAIT;
	ADC_INT_IF_CLR; //清中断标志位

	ADC_SOFT_TG; 	//开启ADC转换
	ADC_WAIT;
	data1 = ADC_DATA_RD();	// 获取第二次转换的值
	ADC_INT_IF_CLR; //清中断标志位
			
	return data1;
}
	
u8 conmonct_light_init()
{
	if(conmonct_wait == 0x00)
	{
		P11_PD_DIS;P11_PU_EN;	//上拉
		if(P11 == 0)
		{
			commonct_flag++;
			if(commonct_flag > 10)
			{
				commonct_flag = 0;
				conmonct_game = 1;
				conmonct_wait = 1;
				//sleep_number = 10;
			}
		}
		//sleep_number = 30;
	}
	
	if(conmonct_wait == 0x00)
	{
		P11_PD_EN;P11_PU_DIS;	//上拉
		if(P11 == 1)
		{
			commonct_flag++;
			if(commonct_flag > 10)
			{
				commonct_flag = 0;
				conmonct_game = 2;
				conmonct_wait = 1;
				//sleep_number = 10;
			}
		}
		//sleep_number = 30;
	}

			
	if(conmonct_game == 1)	//手柄类型1
	{
		if(P11 == 0)
		{
			CLR_WDT;
			commonct_flag++;
			if(commonct_flag > 20 && commonct_type == 0)
			{
				CLR_WDT;
				commonct_flag_dis = 0;
				commonct_type = 1;	//连接成功
				TMR3_DIS;
				P14_SET;
				P15_CLR;
			}
		}
		else
		{
			CLR_WDT;
			commonct_flag_dis++;
			if(commonct_flag_dis > 20)
			{
				CLR_WDT;
				TMR3_EN;
				commonct_flag = 0;
				commonct_type = 0;
				conmonct_wait = 0;
				conmonct_game = 0;
				//P11_PD_DIS;
				//P11_PU_DIS;
			}
			
		}
	}

	else if(conmonct_game == 2)	//手柄2
	{
		if(P11 == 1)
		{
			CLR_WDT;
			commonct_flag++;
			if(commonct_flag > 20 && commonct_type == 0)
			{
				CLR_WDT;
				commonct_flag_dis = 0;
				commonct_type = 1;	//连接成功
				TMR3_DIS;
				P14_CLR;
				P15_SET;
			}
		}
		else
		{
			CLR_WDT;
			commonct_flag_dis++;
			if(commonct_flag_dis > 20)
			{
				CLR_WDT;
				TMR3_EN;
				commonct_flag = 0;
				commonct_type = 0;
				conmonct_wait = 0;
				conmonct_game = 0;
				//P11_PD_DIS;
				// P11_PU_DIS;
			}
			
		}
	}

	return commonct_type;

}



/*		
		if(P11 == 0 && conmonct_wait == 0x00)	//未连接
		{
			CLR_WDT;
			commonct_flag++;	//计数，超过50次且未连接
			if(commonct_flag > 50)
			{
				CLR_WDT;				
				conmonct_wait = 1;	//待连接状态
				commonct_flag = 0x00;
				for(i = 0; i < 10; i++)
				{
					UART0_TX_DAT(0x80);UART0_TX_DAT(0x80);UART0_TX_DAT(0x80);UART0_TX_DAT(0x80);UART0_TX_DAT(0x80);
				}
				
			}
		}


		if(conmonct_wait)		//待连接
		{
			for(i = 0; i < 50; i++)
			{
				conmonct_game = P1_1;
			}
			if(conmonct_game == 0)
			{
				conmonct_game = 1;	//主手柄	//上拉
				P11_PD_DIS;
				P11_PU_EN;
			}
			else
			{
				conmonct_game = 2;	//副手柄	//下拉
				P11_PU_DIS;
				P11_PD_EN;
			}
		}
*/

