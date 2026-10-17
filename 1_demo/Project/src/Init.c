#include "Init.h"
#include "sleep_game.h"
void system_init()
{
	delay_1ms(1);
	SYSCK_DIV8;
	// SYSCK_DIV2;                 // 16M/2 = 8M
	// SYSCK_DIV1;
	WKUP_T_8US;
	WDT_LRC_2560MS;
	// WDT_LRC_500MS;
}

void clr_port(void)
{

	P13_IN_DIS;
	P13_OUT_EN;
	P13_CLR;
	P07_IN_DIS;
	P07_OUT_EN;
	P07_CLR;
	P05_IN_DIS;
	P05_OUT_EN;
	P05_CLR;

	P16_IN_DIS;
	P16_OUT_EN;
	P16_CLR;
	P17_IN_DIS;
	P17_OUT_EN;
	P17_CLR;
	P20_IN_DIS;
	P20_OUT_EN;
	P20_CLR;
	P10_IN_DIS;
	P10_OUT_EN;
	P10_CLR;
	P06_IN_DIS;
	P06_OUT_EN;
	P06_CLR;
	P02_IN_DIS;
	P02_OUT_EN;
	P02_CLR;

	P03_CLR;
}

void Uart_Pin_Init()
{
	P21_SET;
	P21_OUT_DIS;
	P21_IN_EN;
	P21_PD_DIS;
	P21_PU_EN;
	CLR_WDT;
	CLR_WDT;
}

void PORT_Init()
{
	// Check_Light_pin

	P00_OUT_DIS;
	P00_IN_DIS;
	P00_PD_DIS;
	P00_PU_DIS;

	// 摇杆
	P05_OUT_DIS;
	P05_IN_DIS;
	P05_PD_DIS;
	P05_PU_DIS;

	P06_OUT_DIS;
	P06_IN_DIS;
	P06_PD_DIS;
	P06_PU_DIS;

	P11_OUT_DIS;
	P11_IN_DIS;
	P11_PD_DIS;
	P11_PU_DIS;

	P13_OUT_DIS;
	P13_IN_DIS;
	P13_PD_DIS;
	P13_PU_DIS;

	P10_OUT_EN;
	P10_IN_DIS;
	P10_SET;
}
void PORT_init_new()
{
	// Check_Light_pin

	P13_FUN_IO;
	P13_IN_DIS;
	P13_OUT_EN;
	P13_CLR;

	P14_FUN_IO;
	P14_IN_DIS;
	P14_OUT_EN;
	P14_SET;

	P15_FUN_IO;
	P15_IN_DIS;
	P15_OUT_EN;
	P15_SET;

	P20_FUN_IO;
	P20_IN_DIS;
	P20_OUT_EN;
	P20_SET;
}

void UART_Init()
{
	P21_SET;
	P21_OUT_EN;	 // TX
	P21_FUN_TX0; // uart FUN

	UART0_RX8;	  // 八位数据接收
	UART0_TX8_1S; // 发送为发送一个stop位
	// UART0_BRR_WR(138);		//115200
	// UART0_BRR_WR(69);		//115200
	UART0_BRR_WR(17);
	UART_Rx_Init();
	// UART0_BRR_WR(35);		//115200
	// UART0_RX0_INT_EN;    //接收中断使能
	// INT5_EN;             //UART所属中断使能
	GIE_EN; // 总中断开启，接收到数据后进中断，数据加1后发送出来
}

void ADC_Init()
{
	ADC_EN;
	VREF_EN; // ADC参考使用配置
	ADC_RVDD_AVG2;
	ADC_C2 &= 0xf8;
	ADC_C2 |= 0x02; // 采用时间
	delay_1ms(1);
}

void tim3_init() // 对码灯
{
	TMR3_GE_H_DIS;
	TMR3_GE_L_DIS;

	TMR3_CYH = 0X7F; // 周期设置为0X7FFF
	TMR3_CYL = 0XFF;
	TMR3_DIV8_EN; // 八分频关闭
	TMR3_PST_4;	  // 后分频为1
	TMR3_EN;	  // tmr使能
	TMR3_INT_EN;  // 中断使能
	INT2_EN;	  // 所属中断使能
	GIE_EN;		  // 总中断使能
}

void tim2_init(void) // 工作状态下，休眠唤醒
{

	TMR2_CY = 0x14; // 周期设置为0X7F
	TMR2_DIV8_DIS;	// 八分频关闭
	TMR2_LRC10MS;
	TMR2_PST_1; // 后分频为16

	TMR2_DIS;	 // tmr使能
	TMR2_INT_EN; // 中断使能
	INT3_EN;	 // 所属中断使能
	GIE_EN;		 // 总中断使能
}

void tim1_init(void) // 休眠计数
{
	TMR1_CY = 0X7F; // 周期设置为0X7F
	TMR1_DIV8_EN;	// 八分频关闭
	TMR1_PST_16;	// 后分频为1
	TMR1_EN;		// tmr使能
	TMR1_INT_EN;	// 中断使能
	INT1_EN;		// 所属中断使能
	GIE_EN;			// 总中断使能
}
