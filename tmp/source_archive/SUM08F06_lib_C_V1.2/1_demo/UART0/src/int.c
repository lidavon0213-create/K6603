#include "Inc_mcu.h"
#include "user_com.h"
#include "lib_uart0.h"
extern unsigned int add_data;
unsigned int dec_data;

void INT0Interrupt() interrupt 0
{
}

void INT1Interrupt() interrupt 2
{
}

void INT3Interrupt() interrupt 8
{
}

void INT5Interrupt() interrupt 10
{
	unsigned char tmp_data;
	if(RX0_IF)
	{
		if((P00&0XF0)==0X10)         //为了判别是step1
		{
			tmp_data=UART0_RX8_DAT();  //8位数据接收发送
			UART0_TX_DAT(tmp_data+1);
		}
		else
		{
			tmp_data=UART0_RX9_DAT();
			UART0_TX_DAT(tmp_data+1);
		}
	}
}