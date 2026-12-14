#include "uart_rx.h"
#include "common.h"
#include "lib_uart0.h"

void UART_Rx_Init(void)
{
    /* 应用升级命令与 Boot 使用相同的 P17/RX0 接收脚。 */
    P17_OUT_DIS;
    P17_IN_EN;
    P17_PU_DIS;
    P17_PD_DIS;
    P17_FUN_RX0;

    UART0_RX8;
    UART0_RX0_IF_CLR;
    UART0_RX0_INT_DIS;
    INT5_DIS;
}

unsigned char UART_Rx_Read(unsigned char *rx_data)
{
    if (RX0_IF == 0U)
    {
        return 0U;
    }
    *rx_data = UART0_RX8_DAT();
    return 1U;
}

unsigned int UART_Rx_Count(void)
{
    return (unsigned int)(RX0_IF != 0U);
}
