#include "Sleep_New.h"
#include "lib_adc.h"

#define wait_adc 1

#define adc_high 3000
#define adc_low 450

void Sleep_New_init()
{
	char i = 0;

	Sleep_New_Deinit();
	wark_up_New_init();
	CLR_WDT;
	WDT_C = 0x20; // 关闭 LRC 看门狗时钟；系统时钟在 SLEEP 下停止，避免 WDT 定时唤醒

	for (i = 0; i < 100; i++)
	{
		UART0_TX_DAT(0xCC);
	}

	SLEEP_MD;

	P15_INT_IF_CLR;
	INT0_IF = 0;
	// 沿用原唤醒后拉高通信脚、等待 WDT 复位的流程，通信脚迁移到 P16。
	P16_FUN_IO;
	P16_IN_DIS;
	P16_PU_DIS;
	P16_PD_DIS;
	P16_OUT_EN;
	P16_SET;

	CLR_WDT;
	WDT_LRC_200MS;
	delay_1ms(1);
	while (1)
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
	ADC_RVDD_AVG2; // 配置参考源	电源电压

	ADC_P21_AN8; // 新板延迟电平检测脚，保持原有判定阈值和流程

	delay_1ms(wait_adc);
	ADC_SOFT_TG; // 开启ADC转换
	ADC_WAIT;
	ADC_INT_IF_CLR; // 清中断标志位

	ADC_SOFT_TG; // 开启ADC转换
	ADC_WAIT;
	data1 = ADC_DATA_RD(); // 获取第二次转换的值
	ADC_INT_IF_CLR;		   // 清中断标志位

	// printf("ADC:%d\n", data1);

	if ((data1 < adc_low) || (data1 > adc_high))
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
	// 先关闭所有向量及端口中断，防止其他按键或外设唤醒。
	INT_IE = 0x00;
	IOINT0_IE = 0x00;

	// MODE 接 P15，松开为上拉高电平，按下接地产生下降沿。
	P15_FUN_IO;
	P15_OUT_DIS;
	P15_IN_EN;
	P15_PD_DIS;
	P15_PU_EN;
	P15_SET;

	// IOINT05 选择 P15，只开放此端口的下降沿唤醒。
	P15_NEG_INT_EN;
	IOINT0_IF = 0x00;
	INT_IF = 0x00;

	// GIE 保持关闭，源和向量使能仍可唤醒，避免入睡前 ISR 清掉按键事件。
	INT0_EN;
}

void Sleep_New_Deinit()
{
	INT_IE = 0x00;
	IOINT0_IE = 0x00;
	ADC_DIS;
	VREF_DIS;
	TMR2_DIS;
	TMR0_DIS;
	TMR1_DIS;
	TMR3_DIS;

	P0_OE = 0xFF;
	P1_OE = 0xFF;
	P2_OE = 0xFF;
	P0_DAT = 0x00;
	P1_DAT = 0x00;
	P2_DAT = 0x00;

	P0_IE = 0x00;
	P1_IE = 0x00;
	P2_IE = 0x00;
	P0_PDE = 0xFF;
	P1_PDE = 0xFF;
	P2_PDE = 0xFF;
	P0_PUE = 0X00;
	P1_PUE = 0X00;
	P2_PUE = 0x00;

	// 延迟电平检测脚保持高阻，避免主控驱动外部状态信号。
	P21_FUN_IO;
	P21_OUT_DIS;
	P21_IN_DIS;
	P21_PD_DIS;
	P21_PU_DIS;
	P10_OUT_DIS;
	P10_IN_DIS;
	P10_PD_DIS;
	P10_PU_DIS;

	// 保持串口发送脚可用，供原流程发送休眠通知；关闭该脚的上下拉。
	P16_PU_DIS;
	P16_PD_DIS;
	P16_SET;
}
