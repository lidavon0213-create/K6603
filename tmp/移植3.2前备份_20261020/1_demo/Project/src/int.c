#include "main.h"
#include "lib_uart0.h"
#include "uart_rx.h"
#include "stdio.h"
unsigned char R_TxData[10] = {0,1,2,3,4,5,6,7,8,9};
unsigned char R_SendTxCode;
unsigned char R_RxData;

extern u16 sleep_cnt;
extern u16 time_min;

extern u8 commonct;


void INT5Interrupt() interrupt 10
{
	/* 应用在主循环轮询接收，关闭串口接收中断以免重复进入。 */
	UART0_RX0_INT_DIS;
#if 0
	//unsigned char tmp_data;
	if(RX0_IF)
	{
			commonct = UART0_RX8_DAT();  //8位数据接收发送
			UART0_TX_DAT(0xDD);
	}
#endif
}


void INT1Interrupt() interrupt 2
{
/*
	if(TMR1_IF)
	{
		sleep_cnt++;
		TMR1_IF = 0;
		if(sleep_cnt > 500)
		{
			//P15 = ~P15;
			time_min++;
			sleep_cnt = 0;
		}
	
	}
*/	
}


void INT2Interrupt() interrupt 7
{
	if(TMR3_IF)
	{
		TMR3_IF = 0;
		P14 ^= 1;
		P15 ^= 1;
	}
	INT2_IF = 0x00;
}

void INT3Interrupt() interrupt 8
{
	if(TMR2_IF)
	{
		TMR2_IF = 0;		
	}
	
	INT3_IF = 0x00;
}

void INT0Interrupt() interrupt 0
{
	if(IOINT07_IF)
	{
		//P15 = ~P15;
		P17_INT_IF_CLR;
	}
	if(IOINT06_IF)
	{
		//P15 = ~P15;
		P06_INT_IF_CLR;
		P16_INT_IF_CLR;
	}
	if(IOINT00_IF)
	{
		//P15 = ~P15;
		P10_INT_IF_CLR;
		P20_INT_IF_CLR;
	}
	if(IOINT02_IF)
	{
		//P15 = ~P15;
		P02_INT_IF_CLR;
	}
	
	INT0_IF = 0;
}

