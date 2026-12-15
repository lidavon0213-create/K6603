#include "Rx_Choose.h"
#include "Motor_Pwm.h"
#include "data.h"
#include "YG_adc_num.h"
#include "Init.h"
#include "conmonct_light.h"
#include "lib_iap.h"
#include "ota_request.h"

extern u8 conmonct_frist;
extern volatile u8 Rx_data_buff[5];
extern u8 Rx_flag;
extern u8 pwm_status;

u8 L_motor_num = 0x00;
u8 R_motor_num = 0x00;

u8 before_light = 0;

/**
 * 功能：将 EEPROM 升级请求写为 0xC1，有限重试、读回并恢复原中断状态。
 * 参数：无。
 * 返回值：请求已有效且 IAP 锁定成功返回一，写入失败返回零。
 */
static unsigned char App_UpgradeWriteMarker(void)
{
    unsigned char interrupt_enabled = GIE;
    unsigned char attempts = 3U;
    unsigned char written = 0U;

    GIE_DIS;
    if (IAP_DATA_RD(OTA_REQUEST_ADDRESS) == OTA_REQUEST_PENDING)
    {
        if (interrupt_enabled != 0U)
        {
            GIE_EN;
        }
        else
        {
            GIE_DIS;
        }
        return 1U;
    }

    if (IAP_UNLOCK() != 0U)
    {
        /* SDK 的 IAP_PROG_EE 地址检查不支持 0x8205，复用现有 IAP 编程时序。 */
        IAP_AS = 0x5AU;
        do
        {
            CLR_WDT;
            IAP_AL = (unsigned char)OTA_REQUEST_ADDRESS;
            IAP_AH = (unsigned char)(OTA_REQUEST_ADDRESS >> 8);
            IAP_D = OTA_REQUEST_PENDING;
            IAP_C0 = 1U;
            IAP_C1 = 0x34U;
            IAP_C0 = 0U;
            if (IAP_DATA_RD(OTA_REQUEST_ADDRESS) == OTA_REQUEST_PENDING)
            {
                written = 1U;
            }
            --attempts;
        }
        while (written == 0U && attempts != 0U);
    }

    if (IAP_LOCK() == 0U)
    {
        written = 0U;
    }
    if (interrupt_enabled != 0U)
    {
        GIE_EN;
    }
    else
    {
        GIE_DIS;
    }
    return written;
}

/**
 * 功能：解析模式、升级和在线查询命令，收到完整 C6 查询帧后连续回复五包。
 * 参数：无。
 * 返回值：无。
 */
void Reason_Rx_Data_Choose_Funtion(void)
{
    u8 command;
    u8 i;
    u8 interrupt_enabled = GIE;

    /* 在关闭中断期间判断完整帧并取走命令，防止串口中断改写接收缓冲。 */
    GIE_DIS;
    if (Rx_data_buff[0] == 0x55U &&
        Rx_data_buff[1] == 0xC1U &&
        Rx_data_buff[2] == 0x01U &&
        Rx_data_buff[3] == 0x01U &&
        Rx_data_buff[4] == 0xAAU)
    {
        Rx_data_buff[4] = 0U;
        if (interrupt_enabled != 0U)
        {
            GIE_EN;
        }
        else
        {
            GIE_DIS;
        }

        if (App_UpgradeWriteMarker() != 0U)
        {
            GIE_DIS;
            WDT_SYSCLK_1MS;
            CLR_WDT;
            for (;;)
            {
                /* 停止喂狗，等待硬件复位后由 Boot 检查升级请求。 */
            }
        }
        return;
    }

    /* C6 在线查询只响应两个参数均为零的完整帧。 */
    if (Rx_data_buff[0] == 0x55U &&
        Rx_data_buff[1] == 0xC6U &&
        Rx_data_buff[2] == 0x00U &&
        Rx_data_buff[3] == 0x00U &&
        Rx_data_buff[4] == 0xAAU)
    {
        Rx_data_buff[4] = 0U;
        if (interrupt_enabled != 0U)
        {
            GIE_EN;
        }
        else
        {
            GIE_DIS;
        }

        for (i = 0U; i < 5U; ++i)
        {
            UART0_TX_DAT(0x55U);
            UART0_TX_DAT(0xC6U);
            UART0_TX_DAT(0x01U);
            UART0_TX_DAT(0x01U);
            UART0_TX_DAT(0xAAU);
        }
        return;
    }

    if (Rx_data_buff[0] != Headle_Value || Rx_data_buff[4] != End_Value)
    {
        if (interrupt_enabled != 0U)
        {
            GIE_EN;
        }
        else
        {
            GIE_DIS;
        }
        return;
    }

    command = Rx_data_buff[1];
    Rx_data_buff[4] = 0U;
    if (interrupt_enabled != 0U)
    {
        GIE_EN;
    }
    else
    {
        GIE_DIS;
    }

    if (command == 0x78U) // Android 模式
    {
        Rx_flag = 2;
        mode = 0x04;
        conmonct_wait_light_disable();
    }
    else if (command == 0x56U) // PS3 模式
    {
        Rx_flag = 1;
        mode = 0x05;
        conmonct_wait_light_disable();
    }
    else if (command == 0x12U) // XInput 模式
    {
        Rx_flag = 2;
        mode = 0x01;
        conmonct_wait_light_disable();
    }
    else if (command == 0xCCU) // 禁用上报，恢复等待灯
    {
        Rx_flag = 0;
        mode = 0x00;
        conmonct_frist = 0;
        conmonct_wait_light_disable();
        TMR1_EN;
        conmonct_wait_light_enable(wait_light_type);
    }
    else if (command == 0x34U) // DInput 模式一
    {
        Rx_flag = 2;
        mode = 0x02;
        conmonct_wait_light_disable();
    }
    else if (command == 0x9AU) // DInput 模式二
    {
        Rx_flag = 2;
        mode = 0x03;
        conmonct_wait_light_disable();
    }
    else if (command == 0xDDU) // PS3 同步闪灯
    {
        Rx_flag = 1;
        mode = 0x05;
        conmonct_wait_light_disable();

        /* K6607 的灯脚为 P15、P20，P06、P07 保留为按键输入。 */
        P15_IN_DIS;
        P15_SET;
        P15_OUT_EN;
        P20_IN_DIS;
        P20_SET;
        P20_OUT_EN;
        TMR3_CLR;
        TMR3_EN;
    }
}
