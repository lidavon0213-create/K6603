#ifndef __UART_RX_H__
#define __UART_RX_H__

/* 应用阶段轮询接收，不申请软件环形缓冲，也不开启串口接收中断。 */
void UART_Rx_Init(void);
unsigned char UART_Rx_Read(unsigned char *rx_data);
/* 只反映硬件当前是否有一个字节可读，返回 0 或 1。 */
unsigned int UART_Rx_Count(void);

#endif
