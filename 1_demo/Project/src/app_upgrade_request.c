#include "app_upgrade_request.h"
#include "lib_iap.h"
#include "ota_request.h"

static unsigned char matched;
static volatile unsigned char pending;

/**
 * 功能：在串口接收路径独立识别完整升级请求并锁存，接收时不写 EEPROM。
 * 参数：value 为新收到的字节。
 * 返回值：无。
 */
void App_UpgradeRxByte(unsigned char value)
{
    unsigned char expected;

    switch (matched)
    {
        case 0:
            expected = 0x55U;
            break;
        case 1:
            expected = OTA_REQUEST_PENDING;
            break;
        case 4:
            expected = 0xAAU;
            break;
        default:
            expected = 0x01U;
            break;
    }
    if (value == expected)
    {
        ++matched;
        if (matched == 5U)
        {
            pending = 1U;
            matched = 0U;
        }
    }
    else
    {
        matched = (value == 0x55U) ? 1U : 0U;
    }
}

/**
 * 功能：将 EEPROM 升级请求写为 0xC1，有限重试、读回并恢复原中断状态。
 * 参数：无。
 * 返回值：请求已有效且 IAP 锁定成功返回一，写入失败返回零。
 */
unsigned char App_UpgradeWriteMarker(void)
{
    unsigned char interrupt_enabled = GIE;
    unsigned char attempts = 3U;
    unsigned char written = 0U;

    GIE_DIS;
    if (IAP_DATA_RD(OTA_REQUEST_ADDRESS) == OTA_REQUEST_PENDING)
    {
        GIE = interrupt_enabled;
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
            written = (unsigned char)(IAP_DATA_RD(OTA_REQUEST_ADDRESS) == OTA_REQUEST_PENDING);
            --attempts;
        } while (written == 0U && attempts != 0U);
    }

    if (IAP_LOCK() == 0U)
    {
        written = 0U;
    }
    GIE = interrupt_enabled;
    return written;
}

/**
 * 功能：由主循环取走已确认的请求并写入 EEPROM，失败时允许后续请求重试。
 * 参数：无。
 * 返回值：升级请求已成功保存返回一，无请求或保存失败返回零。
 */
unsigned char App_UpgradeProcess(void)
{
    if (pending != 0U)
    {
        pending = 0U;
        return App_UpgradeWriteMarker();
    }
    return 0U;
}
