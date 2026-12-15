#include "ota_protocol.h"

#define OTA_BASE 0x0800U
#define OTA_MAX 0x1800U
#define OTA_DATA_MAX 64U
#define OTA_FRAME_MAX (8U + OTA_DATA_MAX)

#ifdef __C51__
#define OTA_FRAME_MEM idata
#else
#define OTA_FRAME_MEM
#endif

#define Debug_Order 0

/* 请求帧：55 55、命令、0x80|负载长度、负载。 */
static unsigned char OTA_FRAME_MEM frame[OTA_FRAME_MAX]; /* 当前请求帧缓冲区，最多 72 字节。 */
static unsigned char frame_used;                         /* 当前请求帧已接收的字节数。 */
static unsigned char frame_total;                        /* 按长度字段计算的完整帧字节数；0 表示尚未确定。 */
static unsigned char state;                              /* 应用镜像状态：无效、升级中或有效。 */
static unsigned int image_length;                        /* C3 声明的固件总字节数，最多 6144 字节。 */
static unsigned char image_sum[2];                       /* 固件 SUM16 的内部和 EEPROM 格式：低字节在前，高字节在后。 */
static unsigned int total_packets;                       /* C3 声明的固件数据包总数。 */
static unsigned int received_packets;                    /* 已成功写入的 C4 包数，也就是下一包应使用的包号。 */
static unsigned int next_offset;                         /* 下一包写入应用区的相对偏移，等于已成功写入的字节数。 */
static unsigned char previous_length;                    /* 最近一包成功写入的固件数据长度，用于识别重传。 */
static unsigned char begin_received;                     /* 已收到参数和校验正确的完整 C3，停止通知。 */

unsigned char handshake_seen; /* 完整合法 C3 置位，取消约 6 秒的启动等待。 */

/**
 * 功能：计算应用区的 16 位累加和，按低字节在前的内部格式核对整包校验值。
 * 参数：无。
 * 返回值：校验一致返回 1，否则返回 0。
 */
static unsigned char sum16_flash_matches(void)
{
    unsigned int index;
    unsigned int sum = 0U;
    for (index = 0U; index < image_length; ++index)
    {
        sum = (unsigned int)(sum + Ota_HwRead((unsigned int)(OTA_BASE + index)));
    }
    return (unsigned char)((unsigned char)sum == image_sum[0] &&
                           (unsigned char)(sum >> 8) == image_sum[1]);
}

/* 应答固定为 55 55、命令、类型、结果；C3/C5 的类型为 01。 */
static void respond(unsigned char type, unsigned char result)
{
    Ota_HwSend(0x55U);
    Ota_HwSend(0x55U);
    Ota_HwSend(frame[2]);
    Ota_HwSend(type);
    Ota_HwSend(result);
}

/* 上电检查 EEPROM 镜像记录；出厂空记录只检查应用入口。 */
void Ota_Init(void)
{
    frame_used = 0U;
    frame_total = 0U;
    total_packets = 0U;
    received_packets = 0U;
    next_offset = 0U;
    handshake_seen = 0U;
    begin_received = 0U;
    state = OTA_STATE_INVALID;

    if (Ota_HwRead(0x8200U) == 0xFFU && Ota_HwRead(OTA_BASE) == 0x02U)
    {
        /* 首次烧录只标记应用有效，实际是否启动由 EEPROM 升级请求决定。 */
        state = OTA_STATE_VALID;
        return;
    }
    if (Ota_HwLoad(&state, &image_length, image_sum) == 0U ||
        state > OTA_STATE_VALID || image_length > OTA_MAX)
    {
        state = OTA_STATE_INVALID;
        return;
    }
    if (state == OTA_STATE_VALID &&
        (image_length == 0U || sum16_flash_matches() == 0U))
    {
        state = OTA_STATE_INVALID;
    }
}

/* 相邻字节超时或接收溢出时丢弃未完成的帧。 */
void Ota_Timeout(void)
{
    frame_used = 0U;
    frame_total = 0U;
}

unsigned char Ota_AppValid(void)
{
    return (unsigned char)(state == OTA_STATE_VALID);
}

unsigned char Ota_HandshakeSeen(void)
{
    return handshake_seen;
}

/* 每个 OTA 等待主循环发送一次；不使用已由硬件入口置位的驻留标志判断 C3。 */
void Ota_NotifyReady(void)
{
    if (begin_received != 0U)
    {
        return;
    }
    Ota_HwSend(0x55U);
    Ota_HwSend(0x55U);
    Ota_HwSend(0xC1U);
    Ota_HwSend(0x01U);
    Ota_HwSend(0x01U);
}

/* C3：核对升级参数并先标记 EEPROM，不预先清空应用区。 */
static void handle_begin(void)
{
    unsigned int packets;
    unsigned int length;
    unsigned int header_sum = 0U;
    unsigned char i;

    for (i = 4U; i < 12U; ++i)
    {
        header_sum = (unsigned int)(header_sum + frame[i]);
    }

    packets = (unsigned int)frame[4] | ((unsigned int)frame[5] << 8);
    length = (unsigned int)frame[6] | ((unsigned int)frame[7] << 8);

    // 改芯片最大固件长度:0x1800U 所以固件长度高两字节必须为0
    if (frame[8] != 0U || frame[9] != 0U ||
        length == 0U || length > OTA_MAX ||
        packets == 0U || packets > length ||
        frame[12] != (unsigned char)(header_sum >> 8) ||
        frame[13] != (unsigned char)header_sum)
    {
        respond(1U, 0U);
        return;
    }

    begin_received = 1U;
    handshake_seen = 1U;

    if (total_packets != 0U && state != OTA_STATE_INVALID &&
        total_packets == packets &&
        image_length == length && image_sum[1] == frame[10] &&
        image_sum[0] == frame[11])
    {
        /* 同一会话重复 C3 只重发应答，不重置已接收数据。 */
        respond(1U, 1U);
        return;
    }

    state = OTA_STATE_INVALID;
    /* C3 的 chk1 按大端接收，存入 EEPROM 前转换为内部小端格式。 */
    image_sum[0] = frame[11];
    image_sum[1] = frame[10];
    if (Ota_HwSave(OTA_STATE_UPDATING, length, image_sum) == 0U)
    {
        respond(1U, 0U);
        return;
    }

    /* F06 的 IAP 支持字节改写；由 C4 直接覆盖镜像范围内的旧数据。 */
    image_length = length;
    total_packets = packets;
    received_packets = 0U;
    next_offset = 0U;
    previous_length = 0U;
    state = OTA_STATE_UPDATING;
    respond(1U, 1U);
}

/* C4：校验大端包号和数据的累加和，只接受连续包或完全相同的最近重传。 */
static void handle_data(void)
{
    unsigned char count = (unsigned char)((frame[3] & 0x7FU) - 4U);
    unsigned int seq = ((unsigned int)frame[4] << 8) | frame[5];
    unsigned int packet_sum = 0U;
    unsigned int address;
    unsigned char i;

    // 计算负载的累加和，若不匹配则丢弃整帧。
    for (i = 4U; i < (unsigned char)(6U + count); ++i)
    {
        packet_sum = (unsigned int)(packet_sum + frame[i]);
    }
    if (frame[6U + count] != (unsigned char)(packet_sum >> 8) ||
        frame[7U + count] != (unsigned char)packet_sum)
    {
        respond(1U, 2U);
        return;
    }

    if (state != OTA_STATE_UPDATING)
    {
        respond(1U, 0U);
        return;
    }

    // 允许连续包或完全相同的最近重传，其他情况丢弃整帧。
    if (received_packets != 0U && seq == (unsigned int)(received_packets - 1U) &&
        count == previous_length)
    {
        respond(1U, 1U);
        return;
    }

    // 代码边界检查：包号、总包数、偏移量和长度都必须在合法范围内。
    if (seq != received_packets || received_packets >= total_packets ||
        next_offset > image_length || count > image_length - next_offset)
    {
        respond(1U, 0U);
        return;
    }

    // 写入应用区：若写入失败则丢弃整帧并返回错误。
    for (i = 0U; i < count; ++i)
    {
        address = (unsigned int)(OTA_BASE + next_offset + i);
        if (Ota_HwWrite(address, frame[6U + i]) == 0U)
        {
            respond(1U, 2U);
            return;
        }
    }

    next_offset = (unsigned int)(next_offset + count);
    ++received_packets;
    previous_length = count;
    respond(1U, 1U);
}

/**
 * 功能：核对 C5 的包数、长度和整包校验和，提交有效镜像并发送应答。
 * 参数：无。
 * 返回值：升级成功或整包校验和不匹配返回 1，请求复位。其他情况返回 0，允许重试。
 */
static unsigned char handle_end(void)
{
    if (state == OTA_STATE_VALID && total_packets != 0U)
    {
        unsigned char cleared = Ota_HwClearRequest();
        respond(1U, cleared);
        return cleared;
    }

#if Debug_Order
    if (state != OTA_STATE_UPDATING || received_packets != total_packets)
    {
        respond(1U, 2U);
        return 0U;
    }
    if (next_offset != image_length)
    {
        respond(1U, 4U);
        return 0U;
    }
#else
    if (state != OTA_STATE_UPDATING || received_packets != total_packets ||
        next_offset != image_length)
    {
        respond(1U, 0U);
        return 0U;
    }
#endif

    if (sum16_flash_matches() == 0U)
    {
        /* 保留升级中记录和原请求，复位后重新发送 C1，允许同一镜像从第 0 包重传。 */
#if Debug_Order
        respond(1U, 5U);
#else
        respond(1U, 0U);
#endif
        return 1U;
    }
    if (Ota_HwSave(OTA_STATE_VALID, image_length, image_sum) == 0U)
    {
#if Debug_Order
        respond(1U, 6U);
#else
        respond(1U, 0U);
#endif
        return 0U;
    }
    if (Ota_HwClearRequest() == 0U)
    {
        respond(1U, 0U);
        return 0U;
    }
    state = OTA_STATE_VALID;
    respond(1U, 1U);
    return 1U;
}

/**
 * 功能：逐字节解析并处理 C3、C4、C5 帧，将 C5 的复位请求交给主循环。
 * 参数：value 为接收到的串口字节。
 * 返回值：应答后需要复位返回 1，继续接收返回 0。
 */
unsigned char Ota_Input(unsigned char value)
{
    unsigned char length;
    unsigned char reset_requested = 0U;
    if (frame_used == 0U)
    {
        if (value != 0x55U)
        {
            return 0U;
        }
        frame[frame_used++] = value;
        return 0U;
    }
    if (frame_used == 1U)
    {
        if (value != 0x55U)
        {
            Ota_Timeout();
            return 0U;
        }
        frame[frame_used++] = value;
        return 0U;
    }
    frame[frame_used++] = value;
    if (frame_used == 4U)
    {
        length = (unsigned char)(frame[3] & 0x7FU);
        if ((frame[3] & 0x80U) == 0U ||
            (frame[2] == 0xC3U && length != 10U) ||
            (frame[2] == 0xC4U && (length < 5U || length > 68U)) ||
            (frame[2] == 0xC5U && length != 0U) ||
            (frame[2] != 0xC3U && frame[2] != 0xC4U && frame[2] != 0xC5U))
        {
            Ota_Timeout();
            return 0U;
        }
        frame_total = (unsigned char)(4U + length);
    }
    if (frame_total == 0U || frame_used < frame_total)
    {
        return 0U;
    }
    if (frame[2] == 0xC3U)
    {
        handle_begin();
    }
    else if (frame[2] == 0xC4U)
    {
        handle_data();
    }
    else
    {
        reset_requested = handle_end();
    }
    Ota_Timeout();
    return reset_requested;
}
