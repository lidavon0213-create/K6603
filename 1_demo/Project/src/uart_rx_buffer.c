#include "uart_rx_buffer.h"

#define UART_RX_BUFFER_SIZE 256U

#ifdef __C51__
#define UART_RX_BUFFER_MEMORY xdata
#else
#define UART_RX_BUFFER_MEMORY
#endif

/* 环形缓冲区由串口中断写入，由主循环读取。 */
static volatile unsigned char UART_RX_BUFFER_MEMORY UART_RxBuffer_Data[UART_RX_BUFFER_SIZE];
static volatile unsigned char UART_RxBuffer_WriteIndex;
static volatile unsigned char UART_RxBuffer_ReadIndex;
static volatile unsigned char UART_RxBuffer_Full;
static volatile unsigned char UART_RxBuffer_Overflow;

void UART_RxBuffer_Reset(void)
{
    UART_RxBuffer_WriteIndex = 0U;
    UART_RxBuffer_ReadIndex = 0U;
    UART_RxBuffer_Full = 0U;
    UART_RxBuffer_Overflow = 0U;
}

void UART_RxBuffer_Push(unsigned char rx_data)
{
    if (UART_RxBuffer_Full != 0U)
    {
        UART_RxBuffer_Overflow = 1U;
        return;
    }

    UART_RxBuffer_Data[UART_RxBuffer_WriteIndex] = rx_data;
    ++UART_RxBuffer_WriteIndex;

    if (UART_RxBuffer_WriteIndex == UART_RxBuffer_ReadIndex)
    {
        UART_RxBuffer_Full = 1U;
    }
}

unsigned char UART_RxBuffer_Read(unsigned char *rx_data)
{
    if ((UART_RxBuffer_WriteIndex == UART_RxBuffer_ReadIndex) &&
        (UART_RxBuffer_Full == 0U))
    {
        return 0U;
    }

    *rx_data = UART_RxBuffer_Data[UART_RxBuffer_ReadIndex];
    ++UART_RxBuffer_ReadIndex;
    UART_RxBuffer_Full = 0U;
    return 1U;
}

unsigned int UART_RxBuffer_Count(void)
{
    if (UART_RxBuffer_Full != 0U)
    {
        return UART_RX_BUFFER_SIZE;
    }

    if (UART_RxBuffer_WriteIndex >= UART_RxBuffer_ReadIndex)
    {
        return (unsigned int)(UART_RxBuffer_WriteIndex - UART_RxBuffer_ReadIndex);
    }

    return UART_RX_BUFFER_SIZE - (unsigned int)UART_RxBuffer_ReadIndex +
           (unsigned int)UART_RxBuffer_WriteIndex;
}

unsigned char UART_RxBuffer_Overflowed(void)
{
    return UART_RxBuffer_Overflow;
}
