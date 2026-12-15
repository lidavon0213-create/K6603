#include "Inc_mcu.h"
#include "ota_protocol.h"
#include "ota_request.h"

/* Timer2 每约 10 ms 计一次，相邻字节空闲约 30 ms 后丢弃残帧。 */
#define BOOT_FRAME_GAP_TICKS 3U
#define BOOT_SEND_TICKS 50U
/* 独立 LRC 每约 10 ms 计一次，600 次约为 6 秒。 */
#define BOOT_START_WAIT_TICKS 600U
/* UART0 中断只负责收字节；256 字节 XDATA 环形缓冲由主循环读取。 */
volatile unsigned char data Boot_RxHead;
volatile unsigned char data Boot_RxTail;
volatile unsigned char data Boot_RxFault;
volatile unsigned char xdata Boot_RxBuffer[256];

/**
 * 功能：等待 UART0 可发送后写入一个字节。
 * 参数：value 为待发送字节。
 * 返回值：无。
 */
void Ota_HwSend(unsigned char value)
{
    while ((UART0_TXC & 0x40U) != 0U)
    {
        CLR_WDT;
    }
    UART0_TXB = value;
}

/**
 * 功能：为 C5 成功应答预留完整的发送时间，再通过看门狗复位启动新应用。
 * 参数：无。
 * 返回值：不返回。
 */
static void reset_after_upgrade(void)
{
    unsigned char ticks;

    GIE_DIS;
    /* 首个节拍可能马上到达。等到第二个节拍，至少留出一个完整的约 10 ms 周期。 */
    for (ticks = 0U; ticks < 2U; ++ticks)
    {
        TMR2_INT_IF_CLR;
        while (TMR2_IF == 0U)
        {
            /* 保持串口发送使能，定时器异常时由原看门狗复位。 */
        }
    }

    WDT_SYSCLK_1MS;
    CLR_WDT;
    for (;;)
    {
        /* 停止喂狗，复位后由 Boot 重新校验应用。 */
    }
}

/**
 * 功能：关闭 Boot 串口、中断和定时器后跳入 0x0800 应用入口。
 * 参数：无。
 * 返回值：正常情况下不返回。
 */
static void jump_application(void)
{
    GIE_DIS;
    UART0_RX0_INT_DIS;
    INT5_DIS;
    TMR2_DIS;
    UART0_RXC = 0U;
    UART0_TXC = 0U;
    /* 跳转前撤销 Boot 串口复用，由应用重新配置 P12/P13。 */
    P12_OUT_DIS;
    P13_OUT_DIS;
    P12_FUN_IO;
    P13_FUN_IO;
    ((void(code *)(void))0x0800U)();
}

/**
 * 功能：处理升级请求，未握手超时后启动有效应用，升级成功后自动复位。
 * 参数：无。
 * 返回值：不返回。
 */
void main(void)
{
    unsigned char send_ticks = 0U;
    unsigned char frame_idle_ticks = 0U;
    unsigned char value;
    unsigned int wait_ticks = BOOT_START_WAIT_TICKS;

    GIE_DIS;
    Boot_RxHead = 0U;
    Boot_RxTail = 0U;
    Boot_RxFault = 0U;
    /* 内部 HRC 为 16 MHz，二分频后 Boot 主频为 8 MHz。 */
    SYSCK_DIV2;
    WDT_LRC_2560MS;
    /* OTA 串口与应用共用 P12 TX/P13 RX，连接 SUM7876 IO0/IO1。 */
    P13_OUT_DIS;
    P13_IN_EN;
    P13_PU_EN; // 接收脚与应用一致，开启上拉、关闭下拉
    P13_PD_DIS;
    P13_FUN_RX0;
    P12_SET;
    P12_IN_DIS;
    P12_PU_DIS;
    P12_PD_DIS;
    P12_OUT_EN;
    P12_FUN_TX0;
    /* 与应用一致，8 MHz 下使用 BRR=69 配置 115200 标称档。 */
    UART0_BRL = 69U;
    UART0_BRH = 0U;
    UART0_TX8_1S;
    UART0_RX8;
    UART0_RX0_IF_CLR;

    /* 约 10 ms 的独立 LRC 节拍，用于就绪通知和残帧超时。 */
    TMR2_DIS;
    TMR2_CY = 0U;
    TMR2_LRC10MS;
    TMR2_DIV8_DIS;
    TMR2_PST_1;
    TMR2_CLR;
    TMR2_IF = 0U;

    /* 从 EEPROM 读取记录，并以应用 Flash 的 16 位累加和决定是否允许启动。 */
    Ota_Init();
    TMR2_CLR;
    TMR2_IF = 0U;
    TMR2_EN;
    UART0_RX0_INT_EN;
    INT5_EN;
    GIE_EN;

    /* 有效应用且没有软件升级请求时直接启动；无效应用保留恢复入口。 */
    if (Ota_AppValid() != 0U &&
        Ota_HwRead(OTA_REQUEST_ADDRESS) != OTA_REQUEST_PENDING)
    {
        jump_application();
    }

    for (;;)
    {
        CLR_WDT;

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
            /* C3 握手后，只有 C5 提交镜像并清除请求成功才会恢复有效状态。 */
            if (Ota_HandshakeSeen() != 0U && Ota_AppValid() != 0U)
            {
                reset_after_upgrade();
            }
            /* 收到字节后重新计算约 30 ms 的残帧空闲超时。 */
            frame_idle_ticks = 0U;
        }

        /* 轮询定时标志，不使用定时器中断。 */
        if (TMR2_IF != 0U)
        {
            TMR2_IF = 0U;

            /* 仅完整合法 C3 取消倒计时，噪声和残帧不延长等待。 */
            if (Ota_HandshakeSeen() == 0U && wait_ticks != 0U)
            {
                --wait_ticks;
                if (wait_ticks == 0U && Ota_AppValid() != 0U &&
                    Ota_HwClearRequest() != 0U)
                {
                    jump_application();
                }
            }

            /* 按原间隔发送就绪通知，接收合法 C3 后停止通知。 */
            if (send_ticks < BOOT_SEND_TICKS)
            {
                ++send_ticks;
            }
            else
            {
                Ota_NotifyReady();
                send_ticks = 0U;
            }

            if (frame_idle_ticks < BOOT_FRAME_GAP_TICKS)
            {
                ++frame_idle_ticks;

                if (frame_idle_ticks == BOOT_FRAME_GAP_TICKS)
                {
                    Ota_Timeout();
                }
            }
        }

        /* 应用无效、升级已开始或清除请求失败时继续驻留。 */
    }
}
