#include "main.h"
#include "lib_uart0.h"
#include "stdio.h"
#include "conmonct_light.h"

unsigned char R_SendTxCode;
unsigned char R_RxData;

unsigned char commonct;

u8 tm2_cnt = 0x00;
u8 tm1_cnt = 0x00;
u8 tm1_max_cnt = 50;

extern pdata u16 min_cnt;
extern u8 mode;
u8 Rx_flag = 0;

volatile u8 Rx_data_buff[5] = {0x00};
volatile u8 Rx_cnt = 0;
/**
 * 功能：按帧头接收五字节数据，交由统一命令处理函数判断命令。
 * 参数：无。
 * 返回值：无。
 */
void INT5Interrupt() interrupt 10
{
	// unsigned char tmp_data;
	if (RX0_IF)
	{
		if (Rx_cnt == 0U)
		{
			/* 新帧开始先清除旧帧尾，避免旧帧尾与新帧头拼成完整帧。 */
			Rx_data_buff[4] = 0U;
		}
		Rx_data_buff[Rx_cnt] = UART0_RX8_DAT(); // 8位数据接收发送
		// UART0_TX_DAT(Rx_data_buff[Rx_cnt]);
		// UART0_TX_DAT(Rx_cnt);
		if (Rx_data_buff[0] == 0x55)
		{
			Rx_cnt++;
		}

		if (Rx_cnt > 4)
		{
			Rx_cnt = 0;
		}

		RX0_IF = 0;
	}
	INT5_IF_CLR;
}

/**
 * 功能：分时点亮协议指示灯，并维护等待灯计时。
 * 参数：无。
 * 返回值：无。
 */
void INT1Interrupt() interrupt 2
{
	if (TMR1_IF)
	{
		/* 定时器3闪灯时暂停分时驱动，避免两路灯效互相覆盖。 */
		if ((TMR3_C0 & 0x80U) == 0U)
		{
			if (light_mux_mode == 1U)
			{
				P15_REVS;
			}
			else if (light_mux_mode == 4U)
			{
				P20_REVS;
			}
		}

		if (tm1_cnt == tm1_max_cnt)
		{
			wait_light_type++;
			tm1_cnt = 0;
		}

		tm1_cnt++;
		TMR1_INT_IF_CLR;
	}
}

void INT2Interrupt() interrupt 7
{
	if (TMR3_IF)
	{
		TMR3_IF = 0;
		P15 ^= 1;
		P20 ^= 1;
	}
	INT2_IF = 0x00;
}

void INT3Interrupt() interrupt 8
{
	if (TMR2_IF)
	{
		TMR2_IF = 0;
		// wait_light_type++;

		tm2_cnt++;
		if (tm2_cnt > 5)
		{
			min_cnt++;
			tm2_cnt = 0;
		}
	}

	INT3_IF = 0x00;
}

void INT0Interrupt() interrupt 0
{
}
