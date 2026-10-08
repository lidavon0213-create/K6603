/*********************************************************
*Copyright (C)
*文件名:
*作  者:
*版  本:	V1.00
*日  期:
**********************************************************/

#include "lib_uart0.h"

/*********************************************************
函数名:	UART_BRR_WR
描  述:	UART波特率设置
输入值: 16位值
输出值: 无
返回值: 无
**********************************************************/
void UART0_BRR_WR(unsigned int brr)
{
	unsigned int tmp_data;
	tmp_data =brr>>8;
	UART0_BRL =  (unsigned char)brr;
	UART0_BRH =  (unsigned char)tmp_data;
}


/*********************************************************
函数名:	UART_BRR_RD
描  述:	读取BRR值
输入值: 无
输出值: 16位值
返回值: 无
**********************************************************/
unsigned int UART0_BRR_RD(void)
{
	unsigned int tmp_data;
	tmp_data = UART0_BRH;
	tmp_data = tmp_data<<8;
	tmp_data = tmp_data + UART0_BRL;
	return  tmp_data;
}

/*********************************************************
函数名:	UART_TX_DAT
描  述: UART发送数据
输入值: 8位值
输出值: 无
返回值: 无
**********************************************************/
void UART0_TX_DAT(unsigned char tx_data)
{
	while (TX0_IF==0) {};
	UART0_TXB = tx_data;
}


/*********************************************************
函数名:	UART_RX8_DAT
描  述:	读取接收数据
输入值: 无
输出值: 8位值
返回值: 无
**********************************************************/
unsigned char UART0_RX8_DAT(void)
{
	unsigned char tmp_data;
	while (RX0_IF==0) {};
	if((UART0_RXC & 0xc0)==0x00)
	{
		tmp_data = UART0_RXB;
	}
	else
	{
		tmp_data = 0xff;
		UART0_RXC &=0xfc;
		UART0_RXC |=0x01;
	}
	return  tmp_data;
}

/*********************************************************
函数名:	UART_RX9_DAT
描  述:	读取接收数据
输入值: 无
输出值: 8位值
返回值: 无
**********************************************************/
unsigned char UART0_RX9_DAT(void)
{
	unsigned char tmp_data;
	tmp_data = UART0_RXC & 0xe0;
	if(tmp_data==0x00)
	{
		tmp_data = UART0_RXB;
	}
	else
	{
		tmp_data = 0xff;
		UART0_RXC &=0xfc;
		UART0_RXC |=0x02;
	}
	return  tmp_data;
}
/*********************************************************
函数名:	putchar
描  述:
输入值: 8位值
输出值: 8位值
返回值: 无
**********************************************************/
char putchar(char c)
{
	UART0_TX_DAT(c);
	return c;
}
