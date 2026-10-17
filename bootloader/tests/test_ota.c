#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../ota_protocol.h"

static unsigned char flash_area[6144];
static unsigned char reply[96];
static unsigned int reply_count;
static unsigned char saved_state;
static unsigned char saved_marker;
static unsigned int saved_length;
static unsigned char saved_sum[2];
static unsigned int flash_writes;
static unsigned char fail_save;
static unsigned char fail_write;

/* 测试替身使用独立名称，避免编辑器误跳到测试函数。 */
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
    flash_area[address - 0x0800U] = value;
    ++flash_writes;
    return 1U;
}

unsigned char Test_Ota_HwLoad(unsigned char *state, unsigned int *length, unsigned char *sum)
{
    *state = saved_state;
    *length = saved_length;
    memcpy(sum, saved_sum, 2U);
    return 1U;
}

unsigned char Test_Ota_HwSave(unsigned char state, unsigned int length, const unsigned char *sum)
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

static unsigned char frame_sum(const unsigned char *bytes, unsigned char count)
{
    unsigned char i;
    unsigned char sum = 0U;
    for (i = 0U; i < count; ++i)
    {
        sum = (unsigned char)(sum + bytes[i]);
    }
    return sum;
}

static void request(unsigned char cmd, unsigned int seq, const unsigned char *body, unsigned char length)
{
    unsigned char bytes[105];
    unsigned char i;
    unsigned char sum;
    assert(length <= 98U);
    bytes[0] = 0x55U; bytes[1] = 0xAAU; bytes[2] = cmd;
    bytes[3] = (unsigned char)seq; bytes[4] = (unsigned char)(seq >> 8); bytes[5] = length;
    for (i = 0U; i < length; ++i)
    {
        bytes[6U + i] = body[i];
    }
    sum = frame_sum(bytes + 2, (unsigned char)(4U + length));
    bytes[6U + length] = sum;
    reply_count = 0U;
    for (i = 0U; i < (unsigned char)(7U + length); ++i)
    {
        Ota_Input(bytes[i]);
    }
}

static void fresh(void)
{
    memset(flash_area, 0xFF, sizeof(flash_area));
    saved_state = 0U;
    saved_marker = 0U;
    saved_length = 0U;
    memset(saved_sum, 0, sizeof(saved_sum));
    flash_writes = 0U;
    fail_save = 0U;
    fail_write = 0U;
    reply_count = 0U;
    Ota_Init();
}

int main(void)
{
    static const unsigned char sum8_vector[9] = {'1', '2', '3', '4', '5', '6', '7', '8', '9'};
    unsigned char bad_sum_frame[7] = {0x55U, 0xAAU, 1U, 0U, 0U, 0U, 0U};
    static const unsigned char old_hello[8] = {0x55U, 0xAAU, 4U, 1U, 0U, 0U, 0U, 5U};
    unsigned char byte_index;
    static const unsigned char begin[4] = {
        0x03, 0x00, 0x06, 0x00
    }; /* 三字节 01 02 03 的 16 位累加和为 0x0006。 */
    static const unsigned char legacy_begin[6] = {
        0x06, 0xF0, 0x03, 0x00, 0x06, 0x00
    }; /* 旧版 BEGIN 还携带产品 ID，应按非法长度拒绝。 */
    static const unsigned char old_begin[10] = {
        0x06, 0xF0, 0x03, 0x00, 0x06, 0x00,
        0x01, 0x00, 0x00, 0x00
    }; /* 历史协议末尾还携带 4 字节固件版本。 */
    static const unsigned char data[5] = {0x00, 0x00, 0x01, 0x02, 0x03};
    static const unsigned char colliding_data[5] = {0x00, 0x00, 0x00, 0x03, 0x03};
    static const unsigned char original_sum_input[9] = {3U, 2U, 0U, 5U, 0U, 0U, 1U, 2U, 3U};
    static const unsigned char collision_sum_input[9] = {3U, 2U, 0U, 5U, 0U, 0U, 0U, 3U, 3U};
    static const unsigned char overflow[4] = {0xFF, 0x17, 0x01, 0x02};
    static const unsigned char too_long[6] = {0x00, 0x00, 1U, 2U, 3U, 4U};
    static const unsigned char bad_begin[4] = {
        0x03, 0x00, 0x00, 0x00
    };
    static const unsigned char begin_sum_vector[4] = {
        0x09, 0x00, 0xDD, 0x01
    }; /* 测试串“123456789”的 16 位累加和为 0x01DD。 */
    static const unsigned char data_sum_vector[11] = {
        0x00, 0x00, '1', '2', '3', '4', '5', '6', '7', '8', '9'
    };
    static const unsigned char large_begin[4] = {
        0x60U, 0x00U, 0xD0U, 0x11U
    }; /* 00～5F 共 96 字节，16 位累加和为 0x11D0。 */
    static const unsigned char oversized_header[6] = {
        0x55U, 0xAAU, 0x03U, 0x02U, 0x00U, 0x63U
    }; /* LEN=99：比当前允许的最大负载多 1 字节。 */
    unsigned char large_data[98];

    assert(frame_sum(sum8_vector, 9U) == 0xDDU);
    fresh();
    request(0x01, 0U, 0, 0U);
    assert(reply_count == 9U && reply[2] == 0x81U && reply[5] == 2U &&
           reply[6] == 0U && reply[7] == OTA_STATE_INVALID && reply[8] == 0x83U);
    assert(frame_sum(reply + 2, (unsigned char)(reply_count - 3U)) == reply[reply_count - 1U]);

    request(0x02, 1U, begin, 4U);
    assert(reply[2] == 0x82U && reply[6] == 0U && saved_state == 1U);
    request(0x02, 1U, begin, 4U);
    assert(reply[6] == 0U && reply[7] == 0U);
    request(0x03, 2U, data, 5U);
    assert(reply_count == 10U && reply[2] == 0x83U && reply[5] == 3U &&
           reply[6] == 0U && reply[7] == 3U && reply[8] == 0U &&
           reply[9] == 0x8BU && flash_writes == 3U);
    request(0x03, 2U, data, 5U);
    assert(reply[6] == 0U && flash_writes == 3U);
    /* 8 位累加和碰撞时，当前精简判重会把不同内容误认为重传。 */
    assert(frame_sum(original_sum_input, 9U) == frame_sum(collision_sum_input, 9U));
    request(0x03, 2U, colliding_data, 5U);
    assert(reply[6] == 0U && flash_writes == 3U &&
           flash_area[0] == 1U && flash_area[1] == 2U && flash_area[2] == 3U);
    request(0x03, 3U, overflow, 4U);
    assert(reply[6] == 6U && flash_writes == 3U);
    request(0x04, 4U, 0, 0U);
    assert(reply[6] == 0U && saved_state == 2U);
    request(0x04, 4U, 0, 0U);
    assert(reply[6] == 0U);
    request(0x05, 5U, 0, 0U);
    assert(reply[6] == 0U && Ota_ActivateRequested());

    fresh();
    request(0x03, 8U, data, 5U);
    assert(reply[6] == 3U && flash_writes == 0U);
    request(0x02, 9U, begin, 4U);
    Ota_Init(); /* 模拟写入过程中复位。 */
    assert(!Ota_AppValid());
    request(0x01, 10U, 0, 0U);
    assert(reply_count == 9U && reply[6] == 0U &&
           reply[7] == OTA_STATE_UPDATING && reply[8] == 0x8EU);

    fresh();
    request(0x02, 1U, begin, 4U);
    request(0x03, 2U, too_long, 6U);
    assert(reply[6] == 5U && flash_writes == 0U);
    request(0x03, 2U, data, 5U);
    request(0x04, 3U, 0, 0U);
    assert(reply[6] == 0U);
    flash_area[0] ^= 1U;
    Ota_Init();
    assert(!Ota_AppValid());

    fresh();
    fail_save = 1U;
    request(0x02, 1U, begin, 4U);
    assert(reply[6] == 11U && flash_writes == 0U);

    fresh();
    request(0x02, 1U, bad_begin, 4U);
    request(0x03, 2U, data, 5U);
    request(0x04, 3U, 0, 0U);
    assert(reply[6] == 8U && !Ota_AppValid());
    Ota_Init();
    assert(!Ota_AppValid());

    fresh();
    request(0x02, 1U, begin, 4U);
    fail_write = 1U;
    request(0x03, 2U, data, 5U);
    assert(reply[6] == 7U && !Ota_AppValid());
    Ota_Init();
    assert(!Ota_AppValid());

    fresh();
    Ota_Input(0x55U);
    Ota_Timeout();
    Ota_Input(0xAAU);
    assert(reply_count == 0U);
    request(0x06, 1U, 0, 0U);
    assert(reply[6] == 2U); /* 精简版不支持 STATUS。 */

    fresh();
    request(0x02, 1U, begin_sum_vector, 4U);
    request(0x03, 2U, data_sum_vector, 11U);
    request(0x04, 3U, 0, 0U);
    assert(reply[6] == 0U && Ota_AppValid());
    Ota_Init();
    assert(Ota_AppValid()); /* 复位后再次从 Flash 计算累加和。 */

    fresh();
    saved_state = OTA_STATE_VALID;
    saved_length = 300U;
    saved_sum[0] = 0xD4U;
    saved_sum[1] = 0x2AU; /* 300 个 FF 累加后按 16 位回绕为 0x2AD4。 */
    Ota_Init();
    assert(Ota_AppValid());
    flash_area[0] = 0U;
    Ota_Init();
    assert(!Ota_AppValid());

    fresh();
    for (byte_index = 0U; byte_index < sizeof(old_hello); ++byte_index)
    {
        Ota_Input(old_hello[byte_index]);
    }
    assert(reply_count == 0U && !Ota_HandshakeSeen()); /* 旧版含 VER 的帧不可直接使用。 */

    fresh();
    request(0x02, 1U, legacy_begin, 6U);
    assert(reply[6] == 2U && saved_state == 0U); /* 含产品 ID 的旧版 BEGIN 被拒绝。 */

    fresh();
    request(0x02, 1U, old_begin, 10U);
    assert(reply[6] == 2U && saved_state == 0U); /* 旧版 BEGIN 的 10 字节负载被拒绝。 */

    fresh();
    bad_sum_frame[6] = (unsigned char)(frame_sum(bad_sum_frame + 2, 4U) ^ 1U);
    for (byte_index = 0U; byte_index < 7U; ++byte_index)
    {
        Ota_Input(bad_sum_frame[byte_index]);
    }
    assert(reply_count == 0U && !Ota_HandshakeSeen()); /* 累加和错误的帧静默丢弃。 */

    fresh();
    large_data[0] = 0U;
    large_data[1] = 0U;
    for (byte_index = 0U; byte_index < 96U; ++byte_index)
    {
        large_data[2U + byte_index] = byte_index;
    }
    request(0x02U, 1U, large_begin, 4U);
    request(0x03U, 2U, large_data, 98U);
    assert(reply_count == 10U && reply[6] == 0U &&
           reply[7] == 96U && reply[8] == 0U && flash_writes == 96U);
    assert(frame_sum(reply + 2, (unsigned char)(reply_count - 3U)) == reply[reply_count - 1U]);
    request(0x04U, 3U, 0, 0U);
    assert(reply[6] == 0U && Ota_AppValid());
    Ota_Init();
    assert(Ota_AppValid());

    fresh();
    for (byte_index = 0U; byte_index < sizeof(oversized_header); ++byte_index)
    {
        Ota_Input(oversized_header[byte_index]);
    }
    assert(reply_count == 0U);
    request(0x01U, 0U, 0, 0U);
    assert(reply_count == 9U && reply[6] == 0U); /* 超长帧后可继续正常收帧。 */

    fresh();
    saved_marker = 0xFFU;
    Ota_Init();
    assert(!Ota_AppValid()); /* 出厂 EEPROM 为空，但应用入口也为空。 */
    flash_area[0] = 0x02U;
    Ota_Init();
    assert(Ota_AppValid()); /* 出厂镜像有 LJMP 入口时允许启动。 */
    request(0x01U, 0U, 0, 0U);
    assert(reply[7] == OTA_STATE_VALID);
    request(0x05U, 1U, 0, 0U);
    assert(reply[6] == 0U && Ota_ActivateRequested()); /* 出厂镜像可由 ACTIVATE 跳转。 */
    Ota_Init();
    request(0x02U, 2U, begin, 4U);
    assert(reply[6] == 0U && saved_marker == 0x5BU);
    Ota_Init();
    assert(!Ota_AppValid()); /* 开始 OTA 后即退出出厂空记录分支。 */

    saved_marker = 0x5BU;
    saved_state = OTA_STATE_UPDATING;
    Ota_Init();
    assert(!Ota_AppValid()); /* OTA 升级中绝不使用出厂启动分支。 */

    saved_marker = 0xA6U;
    saved_state = OTA_STATE_VALID;
    saved_length = 1U;
    saved_sum[0] = 0U;
    saved_sum[1] = 0U;
    Ota_Init();
    assert(!Ota_AppValid()); /* OTA 有效标记仍须通过整包累加和校验。 */

    puts("OTA 协议测试通过");
    return 0;
}
