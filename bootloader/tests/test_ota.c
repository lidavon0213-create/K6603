#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../ota_protocol.h"

static unsigned char flash_area[6144];
static unsigned char reply[8];
static unsigned char reply_count;
static unsigned char saved_marker;
static unsigned char saved_state;
static unsigned int saved_length;
static unsigned char saved_sum[2];
static unsigned int flash_writes;
static unsigned char fail_save;
static unsigned char fail_write;

/* 主机替身模拟 F06 的字节改写、EEPROM 状态和串口发送。 */
unsigned char Test_Ota_HwRead(unsigned int address)
{
    if (address == 0x8200U)
    {
        return saved_marker;
    }
    assert(address >= 0x0800U && address < 0x2000U);
    return flash_area[address - 0x0800U];
}

unsigned char Test_Ota_HwWrite(unsigned int address, unsigned char value)
{
    assert(address >= 0x0800U && address < 0x2000U);
    if (fail_write != 0U)
    {
        return 0U;
    }
    if (flash_area[address - 0x0800U] != value)
    {
        flash_area[address - 0x0800U] = value;
        ++flash_writes;
    }
    return 1U;
}

unsigned char Test_Ota_HwLoad(unsigned char *state, unsigned int *length,
                               unsigned char *sum)
{
    if (saved_marker != 0x5BU && saved_marker != 0xA6U)
    {
        return 0U;
    }
    *state = saved_state;
    *length = saved_length;
    memcpy(sum, saved_sum, 2U);
    return 1U;
}

unsigned char Test_Ota_HwSave(unsigned char state, unsigned int length,
                               const unsigned char *sum)
{
    if (fail_save != 0U)
    {
        return 0U;
    }
    saved_state = state;
    saved_marker = (state == OTA_STATE_VALID) ? 0xA6U : 0x5BU;
    saved_length = length;
    memcpy(saved_sum, sum, 2U);
    return 1U;
}

void Test_Ota_HwSend(unsigned char value)
{
    assert(reply_count < sizeof(reply));
    reply[reply_count++] = value;
}

/**
 * 功能：为已有协议测试提供升级请求清除成功的硬件替身。
 * 参数：无。
 * 返回值：一。
 */
unsigned char Test_Ota_HwClearRequest(void)
{
    return 1U;
}

static void fresh(void)
{
    memset(flash_area, 0xFF, sizeof(flash_area));
    saved_marker = 0xFFU;
    saved_state = 0U;
    saved_length = 0U;
    memset(saved_sum, 0, sizeof(saved_sum));
    flash_writes = 0U;
    fail_save = 0U;
    fail_write = 0U;
    reply_count = 0U;
    Ota_Init();
}

static void send_frame(unsigned char cmd, const unsigned char *data,
                       unsigned char length)
{
    unsigned char i;
    reply_count = 0U;
    Ota_Input(0x55U);
    Ota_Input(0x55U);
    Ota_Input(cmd);
    Ota_Input((unsigned char)(0x80U | length));
    for (i = 0U; i < length; ++i)
    {
        Ota_Input(data[i]);
    }
}

static void expect_reply(unsigned char cmd, unsigned char type,
                         unsigned char result)
{
    assert(reply_count == 5U);
    assert(reply[0] == 0x55U && reply[1] == 0x55U);
    if (reply[2] != cmd || reply[3] != type || reply[4] != result)
    {
        fprintf(stderr, "应答不符：期望 %02X %02X %02X，实际 %02X %02X %02X\n",
                cmd, type, result, reply[2], reply[3], reply[4]);
    }
    assert(reply[2] == cmd && reply[3] == type && reply[4] == result);
}

/* C3：包数和大小小端，固件校验与前八字节校验均为大端。 */
static void begin(unsigned int packets, unsigned int length, unsigned int sum)
{
    unsigned char body[10];
    unsigned int header_sum = 0U;
    unsigned char i;
    body[0] = (unsigned char)packets;
    body[1] = (unsigned char)(packets >> 8);
    body[2] = (unsigned char)length;
    body[3] = (unsigned char)(length >> 8);
    body[4] = 0U;
    body[5] = 0U;
    body[6] = (unsigned char)(sum >> 8);
    body[7] = (unsigned char)sum;
    for (i = 0U; i < 8U; ++i)
    {
        header_sum = (unsigned int)(header_sum + body[i]);
    }
    body[8] = (unsigned char)(header_sum >> 8);
    body[9] = (unsigned char)header_sum;
    send_frame(0xC3U, body, 10U);
}

/* C4：包序号大端，校验覆盖序号两个字节及固件数据，校验值大端。 */
static void data(unsigned int seq, const unsigned char *bytes,
                 unsigned char count, unsigned char damage_checksum)
{
    unsigned char body[68];
    unsigned int sum;
    unsigned char i;
    assert(count >= 1U && count <= 64U);
    body[0] = (unsigned char)(seq >> 8);
    body[1] = (unsigned char)seq;
    sum = (unsigned int)(body[0] + body[1]);
    for (i = 0U; i < count; ++i)
    {
        body[2U + i] = bytes[i];
        sum = (unsigned int)(sum + bytes[i]);
    }
    body[2U + count] = (unsigned char)(sum >> 8);
    body[3U + count] = (unsigned char)(sum + damage_checksum);
    send_frame(0xC4U, body, (unsigned char)(count + 4U));
}

static void expect_ready_notification(void)
{
    reply_count = 0U;
    Ota_NotifyReady();
    expect_reply(0xC1U, 1U, 1U);
}

static void expect_ready_stopped(void)
{
    reply_count = 0U;
    Ota_NotifyReady();
    assert(reply_count == 0U);
}

static void test_ready_notifications(void)
{
    static const unsigned char bad_header[10] =
        {1U, 0U, 1U, 0U, 0U, 0U, 0U, 1U, 0U, 4U};
    static const unsigned char c3_frame[14] =
        {0x55U, 0x55U, 0xC3U, 0x8AU, 1U, 0U, 1U, 0U, 0U, 0U,
         0U, 1U, 0U, 3U};
    unsigned char i;

    /* 硬件入口已经置位驻留标志，也必须逐次发出完整的 C1 通知。 */
    fresh();
    handshake_seen = 1U;
    expect_ready_notification();
    expect_ready_notification();
    assert(saved_marker == 0xFFU && saved_length == 0U && flash_writes == 0U);

    /* C3 校验失败不能停止通知，也不能改写 EEPROM。 */
    send_frame(0xC3U, bad_header, 10U);
    expect_reply(0xC3U, 1U, 0U);
    expect_ready_notification();
    assert(saved_marker == 0xFFU && flash_writes == 0U);

    /* 残帧期间继续通知，且通知内容不能破坏尚未解析完的 C3。 */
    for (i = 0U; i < sizeof(c3_frame) - 1U; ++i)
    {
        Ota_Input(c3_frame[i]);
    }
    expect_ready_notification();
    reply_count = 0U;
    Ota_Input(c3_frame[sizeof(c3_frame) - 1U]);
    expect_reply(0xC3U, 1U, 1U);
    assert(saved_marker == 0x5BU);
    expect_ready_stopped();
    Ota_Timeout();
    expect_ready_stopped();

    /* 重新上电后即使 EEPROM 记录为升级中，也重新通知上位机发 C3。 */
    Ota_Init();
    expect_ready_notification();
    assert(saved_marker == 0x5BU);

    /* 合法 C3 已收到即停止通知；EEPROM 失败仍通过 C3 失败应答报告。 */
    fresh();
    fail_save = 1U;
    begin(1U, 1U, 1U);
    expect_reply(0xC3U, 1U, 0U);
    expect_ready_stopped();
}

int main(void)
{
    static const unsigned char one[] = {1U};
    static const unsigned char two[] = {2U, 3U};
    static const unsigned char wrong[] = {0U, 5U};
    unsigned char invalid_header[10] = {1U, 0U, 1U, 0U, 0U, 0U, 1U, 0U, 2U, 0U};
    unsigned char full[64];
    unsigned char i;

    test_ready_notifications();

    /* 出厂 FF 记录只产生启动许可；空应用或被 C1 清零的标记不可启动。 */
    fresh();
    assert(Ota_AppValid() == 0U);
    flash_area[0] = 0x02U;
    Ota_Init();
    assert(Ota_AppValid() != 0U && Ota_HandshakeSeen() == 0U);
    assert(saved_marker == 0xFFU && flash_writes == 0U);
    /* 主程序与协议模块操作同一个 RAM 驻留标志，不因此改写 EEPROM。 */
    handshake_seen = 1U;
    assert(Ota_HandshakeSeen() != 0U);
    assert(saved_marker == 0xFFU && flash_writes == 0U);
    Ota_Init();
    assert(Ota_HandshakeSeen() == 0U && saved_marker == 0xFFU);
    saved_marker = 0x00U;
    Ota_Init();
    assert(Ota_AppValid() == 0U && Ota_HandshakeSeen() == 0U);

    fresh();
    begin(2U, 3U, 6U);
    expect_reply(0xC3U, 1U, 1U);
    assert(saved_marker == 0x5BU && Ota_HandshakeSeen() != 0U);
    assert(saved_sum[0] == 6U && saved_sum[1] == 0U);
    /* 旧版小端 chk1/chk2 不应被新版 C3 接受。 */
    fresh();
    {
        static const unsigned char old_endian[10] =
            {2U, 0U, 3U, 0U, 0U, 0U, 6U, 0U, 11U, 0U};
        send_frame(0xC3U, old_endian, 10U);
        expect_reply(0xC3U, 1U, 0U);
    }
    fresh();
    begin(255U, 255U, 0x1234U);
    expect_reply(0xC3U, 1U, 1U);
    assert(saved_sum[0] == 0x34U && saved_sum[1] == 0x12U);
    fresh();
    begin(2U, 3U, 6U);
    expect_reply(0xC3U, 1U, 1U);
#ifdef OTA_TEST_C3_ONLY
    puts("OTA C3 大端校验测试通过");
    return 0;
#endif
    send_frame(0xC5U, 0, 0U);
    expect_reply(0xC5U, 1U, 0U);
    data(0U, one, 1U, 1U);
    expect_reply(0xC4U, 2U, 0U);
    data(1U, one, 1U, 0U);
    expect_reply(0xC4U, 3U, 0U);
    data(0U, one, 1U, 0U);
    expect_reply(0xC4U, 1U, 1U);
    assert(flash_area[0] == 1U);
    begin(2U, 3U, 6U);
    expect_reply(0xC3U, 1U, 1U);
    assert(flash_area[0] == 1U);
    data(0U, one, 1U, 0U);
    expect_reply(0xC4U, 1U, 1U);
    data(1U, two, 2U, 0U);
    expect_reply(0xC4U, 1U, 1U);
    data(1U, two, 2U, 0U);
    expect_reply(0xC4U, 1U, 1U);
    /* 累加和相同、包号和长度相同，但数据不同，不得误判成重传。 */
    data(1U, wrong, 2U, 0U);
    expect_reply(0xC4U, 3U, 0U);
    assert(flash_writes == 3U);
    send_frame(0xC5U, 0, 0U);
    expect_reply(0xC5U, 1U, 1U);
    assert(saved_marker == 0xA6U && Ota_AppValid() != 0U);
    begin(2U, 3U, 6U);
    expect_reply(0xC3U, 1U, 1U);
    assert(flash_area[0] == 1U && flash_area[2] == 3U);
    Ota_Init();
    assert(Ota_AppValid() != 0U);
    send_frame(0xC5U, 0, 0U);
    expect_reply(0xC5U, 1U, 0U);

    /* C3 不改写 Flash；C4 只覆盖镜像范围，旧固件尾部保持原值。 */
    fresh();
    flash_area[0] = 0x02U;
    flash_area[100] = 0x34U;
    begin(1U, 1U, 1U);
    expect_reply(0xC3U, 1U, 1U);
    assert(flash_area[0] == 0x02U && flash_area[100] == 0x34U);
    assert(flash_writes == 0U && saved_marker == 0x5BU);
    data(0U, one, 1U, 0U);
    expect_reply(0xC4U, 1U, 1U);
    assert(flash_area[0] == 1U && flash_area[100] == 0x34U);
    send_frame(0xC5U, 0, 0U);
    expect_reply(0xC5U, 1U, 1U);
    Ota_Init();
    assert(Ota_AppValid() != 0U && flash_area[100] == 0x34U);

    /* 错误大小和错误头校验不能进入升级，也不能改写 Flash。 */
    fresh();
    send_frame(0xC3U, invalid_header, 10U);
    expect_reply(0xC3U, 1U, 0U);
    invalid_header[4] = 1U;
    invalid_header[8] = 4U;
    send_frame(0xC3U, invalid_header, 10U);
    expect_reply(0xC3U, 1U, 0U);
    begin(1U, 6145U, 0U);
    expect_reply(0xC3U, 1U, 0U);
    assert(saved_marker == 0xFFU && flash_writes == 0U);
    begin(2U, 1U, 0U);
    expect_reply(0xC3U, 1U, 0U);
    fail_save = 1U;
    begin(1U, 1U, 0U);
    expect_reply(0xC3U, 1U, 0U);
    assert(flash_writes == 0U);

    /* C3 不访问应用 Flash；C4 写入失败按约定返回 03。 */
    fresh();
    flash_area[0] = 0U;
    fail_write = 1U;
    begin(1U, 1U, 1U);
    expect_reply(0xC3U, 1U, 1U);
    assert(flash_area[0] == 0U && flash_writes == 0U);
    fail_write = 0U;
    begin(1U, 1U, 1U);
    expect_reply(0xC3U, 1U, 1U);
    fail_write = 1U;
    data(0U, one, 1U, 0U);
    expect_reply(0xC4U, 3U, 0U);

    /* 64 字节最大负载及 C5 整包校验。 */
    fresh();
    for (i = 0U; i < 64U; ++i)
    {
        full[i] = i;
    }
    begin(1U, 64U, 2016U);
    expect_reply(0xC3U, 1U, 1U);
    assert(saved_sum[0] == 0xE0U && saved_sum[1] == 0x07U);
    data(0U, full, 64U, 0U);
    expect_reply(0xC4U, 1U, 1U);
    send_frame(0xC5U, 0, 0U);
    expect_reply(0xC5U, 1U, 1U);

    fresh();
    begin(1U, 1U, 2U);
    data(0U, one, 1U, 0U);
    send_frame(0xC5U, 0, 0U);
    expect_reply(0xC5U, 1U, 0U);
    assert(Ota_AppValid() == 0U);
    puts("OTA C3/C4/C5 主机测试通过");
    return 0;
}
