/*********************************************************
*Copyright (C),
*作  者:
*版  本:	V1.00
*备  注:    
**********************************************************/
#ifndef __UART0_H__
#define __UART0_H__

#include "Inc_mcu.h"
#include "stdio.h"
#include "string.h"
#include "intrins.h"

void  UART0_BRR_WR(unsigned int brr);
void  UART0_TX_DAT(unsigned char tx_data);
unsigned int  UART0_BRR_RD(void);
unsigned char UART0_RX8_DAT(void);
unsigned char UART0_RX9_DAT(void);

#endif
