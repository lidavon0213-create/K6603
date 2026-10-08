#ifndef __UART_RX_H__
#define __UART_RX_H__

#include "uart_rx_buffer.h"

void UART_Rx_Init(void);
void UART_Rx_InterruptHandler(void);
unsigned char UART_Rx_Read(unsigned char *rx_data);
unsigned int UART_Rx_Count(void);

#endif
