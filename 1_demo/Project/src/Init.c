#include "Init.h"
#include "sleep_game.h"
#include "data.h"

u8 check_port_cnt = 0;
u8 Ps3_Xinput_type = 0;
/* 定时器1分时驱动：0 关闭，1 对应 XInput 的 P15，4 对应安卓的 P20。 */
volatile unsigned char light_mux_mode = 0;
extern u8 Rx_flag;

void system_init()
{
	delay_1ms(1);
	// SYSCK_DIV8;
	SYSCK_DIV2; // 16M/2 = 8M
	// SYSCK_DIV1;
	delay_1ms(1);
	WKUP_T_8US;
	delay_1ms(1);
	WDT_LRC_500MS;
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

void PORT_Init()
{

	/* 原理图：F062 P12 TX 接 SUM7876 IO0，P13 RX 接 IO1。 */
	P12_SET;
	P12_IN_DIS;
	P12_PU_DIS;
	P12_PD_DIS;
	P12_OUT_EN;
	P12_FUN_TX0;

	P13_OUT_DIS;
	P13_IN_EN;
	P13_PU_EN;
	P13_PD_DIS;

	P13_FUN_RX0;
}

void UART_Init()
{
	UART0_RX8;	  // 八位数据接收
	UART0_TX8_1S; // 发送为发送一个stop位
	// UART0_BRR_WR(832);  //8M/(832+1)=9600	8M为系统时钟
	// UART0_BRR_WR(140);		//115200
	// UART0_BRR_WR(139);
	UART0_BRR_WR(69); // 8 MHz、115200 标称档、P12/P13
	// UART0_BRR_WR(17);
	// UART0_BRR_WR(35);		//115200
	UART0_RX0_INT_EN; // 接收中断使能
	INT5_EN;		  // UART所属中断使能
	GIE_EN;			  // 总中断开启，接收到数据后进中断，数据加1后发送出来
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
	TMR3_DIS;	  // tmr使能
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

/*
	P01默认上拉输入，检测到拉低10ms,Ps3_Xinput_type置1
*/
void check_Ps3OrXinput(void)
{
	if (P01 == 0)
	{
		check_port_cnt++;
		delay_1ms(1);
	}

	if (check_port_cnt > 10)
	{
		Ps3_Xinput_type = 1;
		mode = 5;
	}
}

/**
 * 功能：按协议选择指示灯，共用同一引脚的两颗灯由定时器1交替点亮。
 * 参数：light_type 为当前协议模式，0 表示关灯。
 * 返回值：无。
 */
void control_light(u8 light_type)
{
	if (light_mux_mode != 0U)
	{
		/* 重复刷新同一模式时保留当前灯脚电平。 */
		if (light_mux_mode == light_type)
		{
			return;
		}
		light_mux_mode = 0U;
		/* 等待连接时定时器1还负责切换等待灯，需继续运行。 */
		if (Rx_flag)
		{
			TMR1_DIS;
		}
	}

	/* 高阻关灯；P15 高亮 LED2、低亮 LED1，P20 高亮 LED3、低亮 LED4。 */
	P15_OUT_DIS;
	P15_IN_DIS;
	P20_OUT_DIS;
	P20_IN_DIS;

	switch (light_type)
	{
	case 1: // XInput：LED1、LED2，快速交替 P15 电平
		P15_OUT_EN;
		light_mux_mode = 1U;
		TMR1_EN;
		break;

	case 2: // DInput1：LED1、LED4
		P15_CLR;
		P15_OUT_EN;
		P20_CLR;
		P20_OUT_EN;
		break;

	case 3: // DInput2：LED1、LED3
		P15_CLR;
		P15_OUT_EN;
		P20_SET;
		P20_OUT_EN;
		break;
	case 4: // 安卓：P15 保持高阻，P20 高亮 LED3、低亮 LED4
		P20_OUT_EN;
		light_mux_mode = 4U;
		TMR1_EN;
		break;
	case 5: // PS3：LED1
		P15_CLR;
		P15_OUT_EN;
		break;
	default:
		break;
	}
}

void light_water()
{
}
