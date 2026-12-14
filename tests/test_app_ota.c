#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "app_ota.h"

static const unsigned char command[5] = {0x55U, 0x55U, 0xC1U, 0x01U, 0x01U};
static unsigned char reply[32];
static unsigned int reply_count;
static unsigned int write_attempts;
static unsigned char marker;
static unsigned char write_ok;

/* 模拟 EEPROM 写入；发送成功应答前必须已经清除状态标记。 */
unsigned char App_Ota_HwInvalidate(void)
{
    ++write_attempts;
    if (write_ok != 0U)
    {
        marker = 0U;
    }
    return write_ok;
}

void App_Ota_HwSend(unsigned char value)
{
    assert(marker == 0U);
    assert(reply_count < sizeof(reply));
    reply[reply_count++] = value;
}

static void fresh(void)
{
    App_Ota_Reset();
    reply_count = 0U;
    write_attempts = 0U;
    marker = 0xA6U;
    write_ok = 1U;
}

static void input(const unsigned char *bytes, unsigned int count)
{
    unsigned int i;
    for (i = 0U; i < count; ++i)
    {
        App_Ota_Input(bytes[i]);
    }
}

int main(void)
{
    static const unsigned char noise[] =
        {0U, 0x55U, 0xC1U, 1U, 1U, 0x55U, 0x55U, 0xC2U, 1U, 1U,
         0x55U, 0x55U, 0xC1U, 1U, 0U};
    static const unsigned char overlap[] =
        {0x55U, 0x55U, 0xC1U, 0x55U, 0x55U, 0x55U, 0xC1U, 1U, 1U};

    fresh();
    input(command, 4U);
    assert(write_attempts == 0U && reply_count == 0U && marker == 0xA6U);
    input(command + 4U, 1U);
    assert(write_attempts == 1U && reply_count == 5U);
    assert(memcmp(reply, command, 5U) == 0);
    input(command, 5U);
    assert(write_attempts == 2U && reply_count == 10U);
    assert(memcmp(reply + 5U, command, 5U) == 0);

    fresh();
    input(noise, sizeof(noise));
    assert(write_attempts == 0U && reply_count == 0U && marker == 0xA6U);
    input(overlap, sizeof(overlap));
    assert(write_attempts == 1U && reply_count == 5U);
    assert(memcmp(reply, command, 5U) == 0);

    fresh();
    input(command, 4U);
    App_Ota_Reset();
    input(command + 4U, 1U);
    assert(write_attempts == 0U && reply_count == 0U);

    fresh();
    write_ok = 0U;
    input(command, 5U);
    assert(write_attempts == 1U && reply_count == 0U && marker == 0xA6U);
    write_ok = 1U;
    input(command, 5U);
    assert(write_attempts == 2U && reply_count == 5U && marker == 0U);
    assert(memcmp(reply, command, 5U) == 0);

    puts("应用 C1 命令测试通过");
    return 0;
}
