#include "Inc_mcu.h"
#include "ota_protocol.h"

/* UART0 中断只负责收字节；256 字节 XDATA 环形缓冲由主循环读取。 */
volatile unsigned char data Boot_RxHead;
volatile unsigned char data Boot_RxTail;
volatile unsigned char data Boot_RxFault;
volatile unsigned char xdata Boot_RxBuffer[256];

/* 串口发送适配函数：等待 UART0 可发送后写入一个字节。 */
void Ota_HwSend(unsigned char value)
{
    while ((UART0_TXC & 0x40U) != 0U)
    {
        CLR_WDT;
    }
    UART0_TXB = value;
}

/* 跳入 0x0800 的应用启动入口；先关闭中断、定时器和 Bootloader 串口。 */
static void jump_application(void)
{
    GIE_DIS;
    UART0_RX0_INT_DIS;
    INT5_DIS;
    TMR2_DIS;
    UART0_RXC = 0U;
    UART0_TXC = 0U;
    /* 应用把 P16/P17 用作按键输入，跳转前撤销 Bootloader 的 UART 复用。 */
    P16_OUT_DIS;
    P17_OUT_DIS;
    P16_FUN_IO;
    P17_FUN_IO;
    ((void(code *)(void))0x0800U)();
}

/* 复位先运行 Bootloader：应用有效且约 1 秒无 HELLO 才启动应用。 */
void main(void)
{
    unsigned char wait_ticks = 0U;
    unsigned char value;

    GIE_DIS;
    Boot_RxHead = 0U;
    Boot_RxTail = 0U;
    Boot_RxFault = 0U;
    /* 按官方 F06 UART 示例使用 8 MHz 系统时钟，满足 115200 bps 接收处理速度。 */
    SYSCK_DIV2;
    WDT_LRC_2560MS;
    /* OTA 串口使用 UART0：P16 发送、P17 接收，115200 bps。 */
    P17_OUT_DIS;
    P17_IN_EN;
    P17_PU_DIS;
    P17_PD_DIS;
    P17_FUN_RX0;
    P16_SET;
    P16_OUT_EN;
    P16_FUN_TX0;
    /* 官方 SDK 在 8 MHz 系统时钟下使用 BRR=69 配置 115200 档。 */
    UART0_BRL = 69U;
    UART0_BRH = 0U;
    UART0_TX8_1S;
    UART0_RX8;
    UART0_RX0_IF_CLR;

    /* LRC10ms 经 10 次计数后置位，每次约 100ms。 */
    TMR2_DIS;
    TMR2_CY = 9U;
    TMR2_LRC10MS;
    TMR2_DIV8_DIS;
    TMR2_PST_1;
    TMR2_CLR;
    TMR2_IF = 0U;
    TMR2_EN;

    /* 从 EEPROM 读取记录，并以应用 Flash 的 16 位累加和决定是否允许启动。 */
    Ota_Init();
    UART0_RX0_INT_EN;
    INT5_EN;
    GIE_EN;
    for (;;)
    {
        CLR_WDT;
        jump_application();
        if (Boot_RxFault != 0U)
        {
            /* 接收错误或队列溢出后丢弃残帧，并安全地清空队列。 */
            UART0_RX0_INT_DIS;
            Boot_RxTail = Boot_RxHead;
            Boot_RxFault = 0U;
            UART0_RX0_IF_CLR;
            UART0_RX0_INT_EN;
            Ota_Timeout();
        }
        if (Boot_RxTail != Boot_RxHead)
        {
            value = Boot_RxBuffer[Boot_RxTail];
            ++Boot_RxTail;
            Ota_Input(value);
            /* 每消费一个已接收字节，就重新计算帧超时与启动等待时间。 */
            wait_ticks = 0U;
            TMR2_CLR;
            TMR2_IF = 0U;
        }

        /*
             约 100 ms 定时器中断：若超过 1 秒未收到 HELLO，则启动应用。
        */
        if (TMR2_IF != 0U)
        {
            TMR2_IF = 0U;
            /* 相邻字节间隔约 100 ms 时丢弃未收完的帧。 */
            Ota_Timeout();
            if (wait_ticks < 10U)
            {
                ++wait_ticks;
            }
        }

        /* ACTIVATE 的应答发完后才跳转，避免上位机收不到最后一个应答。*/
        if (Ota_ActivateRequested() != 0U)
        {
            while ((UART0_TXC & 0x80U) != 0U)
            {
                CLR_WDT;
            }
            jump_application();
        }

        /* HELLO 被正确接收后握手标记一直保持，本次上电不再自动跳转。 */
        if (wait_ticks >= 10U && Ota_AppValid() != 0U &&
            Ota_HandshakeSeen() == 0U)
        {
            jump_application();
        }
    }
}
