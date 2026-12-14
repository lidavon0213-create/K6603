#include <assert.h>
#include <stdio.h>
#include "app_upgrade_request.h"

static unsigned int writes;

unsigned char App_UpgradeWriteMarker(void)
{
    ++writes;
    return 1U;
}

static void feed(const unsigned char *bytes, unsigned char count)
{
    unsigned char i;
    for (i = 0; i < count; ++i)
    {
        App_UpgradeRxByte(bytes[i]);
    }
}

int main(void)
{
    static const unsigned char command[] = {0x55, 0xC1, 1, 1, 0xAA};
    static const unsigned char bad[] = {0x55, 0xC1, 1, 2, 0xAA};
    static const unsigned char normal[] = {0x55, 0x12, 1, 1, 0xAA};
    static const unsigned char overlap[] = {0x55, 0xC1, 0x55, 0xC1, 1, 1, 0xAA};
    unsigned char i;

    assert(App_UpgradeProcess() == 0U);
    assert(writes == 0);
    feed(command, 4);
    App_UpgradeProcess();
    assert(writes == 0);
    feed(command + 4, 1);
    assert(writes == 0); /* 接收路径不执行 EEPROM 写入。 */
    assert(App_UpgradeProcess() == 1U);
    assert(writes == 1);
    App_UpgradeProcess();
    assert(writes == 1);
    feed(bad, 5);
    feed(normal, 5);
    App_UpgradeProcess();
    assert(writes == 1);
    feed(overlap, sizeof(overlap));
    feed(normal, 5); /* 后续业务帧不能覆盖已确认的升级请求。 */
    App_UpgradeProcess();
    assert(writes == 2);
    for (i = 0; i < 5; ++i)
    {
        unsigned char j;
        for (j = 0; j < 5; ++j)
        {
            App_UpgradeRxByte(j == i ? (unsigned char)(command[j] ^ 1) : command[j]);
        }
        App_UpgradeProcess();
        assert(writes == 2);
    }
    feed(command, 5);
    App_UpgradeProcess();
    assert(writes == 3);
    puts("应用升级请求完整帧、残帧、错误帧、业务帧及主循环处理检查通过");
    return 0;
}
