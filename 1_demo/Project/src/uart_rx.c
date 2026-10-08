#include "uart_rx.h"
#include "common.h"
#include "lib_uart0.h"

void UART_Rx_Init(void)
{
    /* P01 是 UART0 的 RX0 复用脚，升级模式下不再参与按键扫描。 */
    P01_OUT_DIS;
    P01_IN_EN;
    P01_PU_DIS;
    P01_PD_DIS;
    P01_FUN_RX0;

    UART_RxBuffer_Reset();
    UART0_RX8;
    UART0_RX0_IF_CLR;
    UART0_RX0_INT_EN;
    INT5_EN;
}

void UART_Rx_InterruptHandler(void)
{
    unsigned char rx_data;

    if (RX0_IF)
    {
        rx_data = UART0_RX8_DAT();
        UART_RxBuffer_Push(rx_data);
    }
}

unsigned char UART_Rx_Read(unsigned char *rx_data)
{
    unsigned char previous_rx_interrupt;
    unsigned char result;

    previous_rx_interrupt = UART_IE & 0x01U;
    UART0_RX0_INT_DIS;
    result = UART_RxBuffer_Read(rx_data);
    if (previous_rx_interrupt != 0U)
    {
        UART0_RX0_INT_EN;
    }

    return result;
}

unsigned int UART_Rx_Count(void)
{
    unsigned char previous_rx_interrupt;
    unsigned int count;

    previous_rx_interrupt = UART_IE & 0x01U;
    UART0_RX0_INT_DIS;
    count = UART_RxBuffer_Count();
    if (previous_rx_interrupt != 0U)
    {
        UART0_RX0_INT_EN;
    }

    return count;
}
