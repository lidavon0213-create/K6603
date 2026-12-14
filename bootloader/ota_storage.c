#include "ota_protocol.h"
#include "Inc_mcu.h"
#include "ota_request.h"

/* EEPROM 镜像记录首地址：0x8200 为状态标记，后续存放长度和 SUM16。 */
#define RECORD_BASE 0x8200U
/* 升级中标记：C3 开始升级后写入，表示应用尚不可启动。 */
#define MARK_UPDATING 0x5BU
/* 有效镜像标记：C5 校验并提交成功后写入，允许启动应用。 */
#define MARK_VALID 0xA6U

/* 用 MOVC 读取 Flash 或 EEPROM 映射到程序空间的字节。 */
static unsigned char code_read(unsigned int address)
{
    return *((unsigned char code *)address);
}

/* 参照官方 IAP Demo 写入并读回核对；有限次重试避免 EEPROM 异常时死循环。 */
static unsigned char write_byte(unsigned int address, unsigned char value, unsigned char area)
{
    unsigned char attempts = (area == 0x5AU) ? 3U : 2U;
    unsigned char written = 0U;

    if (code_read(address) == value)
    {
        return 1U;
    }

    IAP_PR = 0xACU;
    CLR_WDT;
    if (IAP_PR != 1U)
    {
        return 0U;
    }

    IAP_AS = area;
    do
    {
        IAP_AL = (unsigned char)address;
        IAP_AH = (unsigned char)(address >> 8);
        IAP_D = value;
        IAP_C0 = 1U;
        IAP_C1 = 0x34U;
        IAP_C0 = 0U;
        written = (unsigned char)(code_read(address) == value);
        if (written != 0U)
        {
            break;
        }
        --attempts;
    } while (attempts != 0U);

    /* 官方 SDK 使用 0x53 锁定；锁定读回为 0，写入数据也必须已读回一致。*/
    IAP_PR = 0x53U;
    CLR_WDT;
    return (unsigned char)(IAP_PR == 0U && written != 0U);
}

/* 读取映射到代码空间的 Flash 或 EEPROM，读取期间持续喂看门狗。 */
unsigned char Ota_HwRead(unsigned int address)
{
    /* 整包累加和校验需要读取整个应用，每读取一字节喂狗。 */
    CLR_WDT;
    return code_read(address);
}

/* 写应用区前再次限制绝对地址，软件层禁止覆盖 2 KB Bootloader。 */
unsigned char Ota_HwWrite(unsigned int address, unsigned char value)
{
    /* 协议层之外再次检查绝对地址，禁止写入 Bootloader。 */
    if (address < 0x0800U || address >= 0x2000U)
    {
        return 0U;
    }
    return write_byte(address, value, 0xA5U);
}

/**
 * 功能：清除 EEPROM 升级请求，写入后读回确认并恢复原中断状态。
 * 参数：无。
 * 返回值：清除成功返回一，失败返回零。
 */
unsigned char Ota_HwClearRequest(void)
{
    unsigned char interrupt_enabled = GIE;
    unsigned char cleared;

    GIE_DIS;
    cleared = write_byte(OTA_REQUEST_ADDRESS, OTA_REQUEST_CLEAR, 0x5AU);
    GIE = interrupt_enabled;
    return cleared;
}

/*
 * 从 EEPROM 单记录读取上次保存的镜像信息。

 * state：输出镜像状态，1 为升级中，2 为应用有效。
 * length：输出镜像长度，单位为字节。
 * sum：输出预期 16 位累加和的 2 个字节，低字节在前。
 *
 * 返回 1：状态标记可识别，已读取上述字段；返回 0：状态标记无效。
 *
 * 注意：本函数不计算应用 Flash 的累加和；Ota_Init() 会另行校验。
 */
unsigned char Ota_HwLoad(unsigned char OTA_DATA *state, unsigned int OTA_DATA *length,
                         unsigned char OTA_DATA *sum)
{
    unsigned char marker = code_read(RECORD_BASE);
    if (marker != MARK_VALID && marker != MARK_UPDATING)
    {
        return 0U; // 其他值无效
    }

    *state = (marker == MARK_VALID) ? OTA_STATE_VALID : OTA_STATE_UPDATING; // 获取当前的状态

    *length = (unsigned int)code_read(RECORD_BASE + 1U) |
              ((unsigned int)code_read(RECORD_BASE + 2U) << 8); // 8201和8202两个字节存储了长度信息

    sum[0] = code_read(RECORD_BASE + 3U);
    sum[1] = code_read(RECORD_BASE + 4U);

    return 1U;
}

/* 两阶段提交状态：先使标记失效，再写字段，最后写入升级中/有效标记。 */
unsigned char Ota_HwSave(unsigned char state, unsigned int length,
                         const unsigned char OTA_DATA *sum)
{
    unsigned char marker;
    unsigned char i;
    unsigned char fields[4];

    marker = (state == OTA_STATE_VALID) ? MARK_VALID : MARK_UPDATING;
    fields[0] = (unsigned char)length;
    fields[1] = (unsigned char)(length >> 8);
    fields[2] = sum[0];
    fields[3] = sum[1];

    /* 先使旧有效标记失效，掉电时不得误启动已擦写的应用。 */
    if (write_byte(RECORD_BASE, 0x00U, 0x5AU) == 0U)
    {
        return 0U;
    }
    for (i = 0U; i < 4U; ++i)
    {
        if (write_byte((unsigned int)(RECORD_BASE + 1U + i), fields[i], 0x5AU) == 0U)
        {
            return 0U;
        }
    }

    if (write_byte(RECORD_BASE, marker, 0x5AU) == 0U)
    {
        return 0U;
    }
    return 1U;
}
