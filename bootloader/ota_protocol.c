#include "ota_protocol.h"

#define OTA_BASE 0x0800U
#define OTA_MAX 0x1800U
#define OTA_DATA_MAX 96U
#define OTA_FRAME_MAX (9U + OTA_DATA_MAX)

#ifdef __C51__
#define OTA_FRAME_MEM idata
#else
#define OTA_FRAME_MEM
#endif

static unsigned char OTA_FRAME_MEM frame[OTA_FRAME_MAX]; /* 当前串口帧缓冲区，最多 105 字节。 */
static unsigned char frame_used;                         /* 当前帧已经收到的字节数。 */
static unsigned char frame_total;                        /* 由 LEN 算出的完整帧长度；未确定前为 0。 */
static unsigned char state;                              /* 当前镜像状态：无效、升级中或有效。 */
static unsigned int image_length;                        /* BEGIN 声明的应用镜像总长度，单位为字节。 */
static unsigned char image_sum[2];                       /* 镜像预期 16 位累加和，按低字节在前保存。 */
static unsigned int next_offset;                         /* 下一帧 DATA 应发送的偏移；只保存在 RAM，复位后归零。 */
static unsigned char activate;                           /* 收到有效 ACTIVATE 后置位，通知主循环跳转应用。 */
static unsigned char handshake_seen;                     /* 收到有效 HELLO 后置位，阻止本次上电自动跳转。 */
static unsigned int previous_seq;                        /* 最近一次成功接收的 BEGIN 或 DATA 序号。 */
static unsigned int previous_offset;                     /* 最近一次成功接收的 DATA 偏移，用于识别重传。 */
static unsigned char previous_length;                    /* 最近一次成功接收的 DATA 数据长度。 */
static unsigned char previous_sum;                       /* 最近一次成功接收的 BEGIN 或 DATA 帧 8 位累加和。 */

/* 按协议的小端字节序从接收帧取出 16 位字段。 */
static unsigned int get16(unsigned char index)
{
    return (unsigned int)frame[index] | ((unsigned int)frame[index + 1U] << 8);
}

/* 帧 8 位累加和：逐字节相加，只保留结果低 8 位。 */
static unsigned char frame_sum_step(unsigned char sum, unsigned char value)
{
    return (unsigned char)(sum + value);
}

/* 逐字节累加应用区数据，结果按 16 位回绕；只用于验证，不改写 Flash。 */
static unsigned char sum16_flash_matches(unsigned int length)
{
    unsigned int index;
    unsigned int sum = 0U;
    for (index = 0U; index < length; ++index)
    {
        sum = (unsigned int)(sum + Ota_HwRead((unsigned int)(OTA_BASE + index)));
    }
    return (unsigned char)((unsigned char)sum == image_sum[0] &&
                           (unsigned char)(sum >> 8) == image_sum[1]);
}

/* 发送一个应答字节，并同步更新帧的 8 位累加和。 */
static void send_byte(unsigned char value, unsigned char OTA_DATA *sum)
{
    Ota_HwSend(value);
    *sum = frame_sum_step(*sum, value);
}

/* 组装应答：回显命令和序号；HELLO 附带镜像状态，BEGIN/DATA/END 附带下一期望偏移。 */
static void respond(unsigned char status)
{
    unsigned char cmd = frame[2];
    unsigned char extra[2];
    unsigned char count = 0U;
    unsigned char i;
    unsigned char sum = 0U;

    // BEGIN/DATA/END 的应答附加字节是下一期望偏移，按小端字节序发送。
    if (cmd >= 2U && cmd <= 4U)
    {
        extra[0] = (unsigned char)next_offset;
        extra[1] = (unsigned char)(next_offset >> 8);
        count = 2U;
    }

    // HELLO 成功应答只附加镜像状态，不再发送产品 ID 和应用区信息。
    if (status == 0U && cmd == 1U)
    {
        extra[0] = state;
        count = 1U;
    }

    Ota_HwSend(0x55U); /* 应答帧头第 1 字节，提示上位机开始识别新帧。 */
    Ota_HwSend(0xAAU); /* 应答帧头第 2 字节，与 0x55 组成固定帧头。 */

    send_byte((unsigned char)(cmd | 0x80U), &sum); // 应答命令 = 原命令 | 0x80

    // 应答序号 = 原序号，按小端字节序发送
    send_byte(frame[3], &sum);
    send_byte(frame[4], &sum);

    send_byte((unsigned char)(count + 1U), &sum); // 应答长度 = 附加字节数 + 1（状态码）

    send_byte(status, &sum); // 应答状态码

    for (i = 0U; i < count; ++i)
    {
        send_byte(extra[i], &sum); // 发送附加字节
    }

    Ota_HwSend(sum); // 应答帧最后一个字节是累加和，供上位机验证。
}

/* 上电初始化：出厂空记录只检查应用入口；OTA 镜像仍须核对 EEPROM 与整包累加和。 */
void Ota_Init(void)
{
    frame_used = 0U;
    frame_total = 0U;
    next_offset = 0U;
    activate = 0U;
    handshake_seen = 0U;
    state = OTA_STATE_INVALID;

    /* 烧录器只写主 Flash 时，EEPROM 保持 FF；至少确认应用入口为 LJMP。 */
    /* 这一分支不验证完整镜像，出厂烧录后仍须读回校验主 Flash。 */
    if (Ota_HwRead(0x8200U) == 0xFFU && Ota_HwRead(OTA_BASE) == 0x02U)
    {
        state = OTA_STATE_VALID;
        return;
    }

    /* 读取 EEPROM 中的镜像状态、长度和累加和；若无效则保持无效状态。 */
    if (Ota_HwLoad(&state, &image_length, image_sum) == 0U ||
        state > OTA_STATE_VALID || image_length > OTA_MAX)
    {
        state = OTA_STATE_INVALID;
        return;
    }

    if (state == OTA_STATE_VALID &&
        (image_length == 0U || sum16_flash_matches(image_length) == 0U))
    {
        state = OTA_STATE_INVALID;
    }
}

/* 清空当前接收帧；不清除升级状态，也不清除已经接受的 HELLO。 */
void Ota_Timeout(void)
{
    frame_used = 0U;
    frame_total = 0U;
}

/* 返回应用可启动标志；Bootloader 用它决定是否自动跳转。 */
unsigned char Ota_AppValid(void)
{
    return (unsigned char)(state == OTA_STATE_VALID);
}

/* 返回 ACTIVATE 请求标志；主循环等待串口应答发完后再跳转。 */
unsigned char Ota_ActivateRequested(void)
{
    return activate;
}

/* 返回 HELLO 握手标志；置位后本次上电不再按 1 秒规则自动启动。 */
unsigned char Ota_HandshakeSeen(void)
{
    return handshake_seen;
}

/* 处理帧累加和已通过的完整请求，并按命令返回状态码。 */
static void handle_frame(unsigned char packet_sum)
{
    unsigned char cmd = frame[2];
    unsigned char len = frame[5];
    unsigned int offset;
    unsigned int seq = get16(3U);
    unsigned char count;
    unsigned char i;
    unsigned int address;

    // HELLO 负载为空时应答成功并置位握手标记。
    if (cmd == 1U)
    {
        if (len != 0U)
        {
            respond(2U);
            return;
        }
        /* 有效 HELLO 锁定本次升级窗口；仅收到帧头或错误帧不会置位。 */
        handshake_seen = 1U;
        respond(0U); // 应答成功
        return;
    }

    if (cmd == 2U)
    {
        /* BEGIN 只携带镜像长度和整包累加和，先持久化“升级中”再允许 DATA 写入。 */
        if (len != 4U)
        {
            respond(2U);
            return;
        }

        offset = get16(6U); // 镜像长度

        if (offset == 0U || offset > OTA_MAX)
        {
            respond(5U);
            return;
        } // 镜像长度不合法

        // BEGIN 重传时，若序号、累加和、偏移和长度都与上次相同，则直接应答成功。
        if (state == OTA_STATE_UPDATING && seq == previous_seq &&
            packet_sum == previous_sum && offset == image_length &&
            frame[8U] == image_sum[0] && frame[9U] == image_sum[1])
        {
            respond(0U);
            return;
        }

        image_sum[0] = frame[8U];
        image_sum[1] = frame[9U];

        // 先把 EEPROM 标记置为“升级中”，再允许 DATA 写入；若写入失败则返回错误。
        if (Ota_HwSave(OTA_STATE_UPDATING, offset, image_sum) == 0U)
        {
            respond(11U);
            return;
        }

        state = OTA_STATE_UPDATING;
        image_length = offset;
        next_offset = 0U;
        previous_seq = seq;
        previous_sum = packet_sum;
        respond(0U);
        return;
    }

    if (cmd == 3U)
    {
        /* DATA 负载为偏移 2 字节加数据 1～96 字节；LEN 至少为 3。 */
        /* 只接受连续偏移；最近一帧重传不会重复写入 Flash。 */
        if (len < 3U)
        {
            respond(2U);
            return;
        }

        if (state != OTA_STATE_UPDATING)
        {
            respond(3U);
            return;
        }

        offset = get16(6U); // frame[6..7] 是应用区内的相对偏移。

        count = (unsigned char)(len - 2U); // 扣除偏移字段后才是固件数据字节数。

        if (seq == previous_seq &&
            packet_sum == previous_sum && offset == previous_offset &&
            count == previous_length)
        {
            /* 相同序号、偏移、长度与帧累加和按重传处理，不再读取 Flash 比对。 */
            respond(0U);
            return;
        }

        if (offset != next_offset)
        {
            respond(6U);
            return;
        } // DATA 偏移不连续

        if (offset > image_length || count > image_length - offset ||
            offset > OTA_MAX || count > OTA_MAX - offset) // DATA 偏移或长度超出镜像范围
        {
            respond(5U);
            return;
        }

        for (i = 0U; i < count; ++i)
        {
            address = (unsigned int)(OTA_BASE + offset + i);

            /* frame[8] 起才是固件数据；实际 Flash 地址为 0x0800 + 偏移。 */
            if (Ota_HwWrite(address, frame[8U + i]) == 0U ||
                Ota_HwRead(address) != frame[8U + i])
            {

                // state = OTA_STATE_INVALID;
                respond(7U);
                return;
            }
        }

        next_offset += count;
        previous_seq = seq;
        previous_offset = offset;
        previous_length = count;
        previous_sum = packet_sum;
        /* DATA 应答由 respond() 生成：状态码 1 字节 + 下一偏移 2 字节，故应答 LEN=3。 */
        respond(0U);
        return;
    }

    // END 校验整包累加和，成功后才把 EEPROM 状态提交为有效。
    if (cmd == 4U)
    {
        /* END 校验整包 16 位累加和，成功后才把 EEPROM 状态提交为有效。 */
        if (len != 0U)
        {
            respond(2U);
            return;
        }

        if (state == OTA_STATE_VALID)
        {
            respond(0U);
            return;
        }

        if (state != OTA_STATE_UPDATING || next_offset != image_length) // DATA 未写完
        {
            respond(3U);
            return;
        }

        if (sum16_flash_matches(image_length) == 0U) // 整包累加和不匹配
        {
            state = OTA_STATE_INVALID;
            respond(8U);
            return;
        }

        if (Ota_HwSave(OTA_STATE_VALID, image_length, image_sum) == 0U) // EEPROM 写入失败
        {
            respond(11U);
            return;
        }

        state = OTA_STATE_VALID;
        respond(0U);
        return;
    }

    if (cmd == 5U)
    {
        /* ACTIVATE 仅对有效应用应答成功，实际跳转由主循环执行。 */
        if (len != 0U)
        {
            respond(2U);
            return;
        }

        if (state != OTA_STATE_VALID)
        {
            respond(3U);
            return;
        }

        respond(0U);
        activate = 1U;
        return;
    }

    respond(2U);
}

/* 逐字节收帧；帧长或累加和错误时静默丢帧，完整正确的帧交给命令处理。 */
void Ota_Input(unsigned char value)
{
    unsigned char i;
    unsigned char sum = 0U;

    // 帧头0x55 0xAA
    if (frame_used == 0U)
    {
        if (value != 0x55U)
        {
            return;
        }
        frame[frame_used++] = value;
        return;
    }
    if (frame_used == 1U)
    {
        if (value != 0xAAU)
        {
            frame_used = (value == 0x55U) ? 1U : 0U;
            return;
        }
        frame[frame_used++] = value;
        return;
    }

    frame[frame_used++] = value;
    /* LEN 字段在第 6 个字节；总帧长 = 帧头 2 + CMD 1 + SEQ 2 + LEN 1 + 负载 LEN + 累加和 1。 */
    if (frame_used == 6U)
    {
        if (frame[5] > (unsigned char)(OTA_DATA_MAX + 2U))
        {
            Ota_Timeout();
            return;
        }
        frame_total = (unsigned char)(7U + frame[5]);
    }

    // 首包未完成，不对其进行校验
    if (frame_total == 0U || frame_used < frame_total)
    {
        return;
    }

    // 帧已收完，计算累加和并处理
    for (i = 2U; i < (unsigned char)(frame_total - 1U); ++i)
    {
        sum = frame_sum_step(sum, frame[i]);
    }

    // 累加和错误时静默丢帧
    if (sum == frame[frame_total - 1U])
    {
        handle_frame(sum);
    }

    Ota_Timeout();
}
