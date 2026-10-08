#ifndef __UART_RX_BUFFER_H__
#define __UART_RX_BUFFER_H__

void UART_RxBuffer_Reset(void);
void UART_RxBuffer_Push(unsigned char rx_data);
unsigned char UART_RxBuffer_Read(unsigned char *rx_data);
unsigned int UART_RxBuffer_Count(void);
unsigned char UART_RxBuffer_Overflowed(void);

#endif
