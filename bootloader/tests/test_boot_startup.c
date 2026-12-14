#include <assert.h>
#include <stdio.h>
#include "../boot_startup.h"

int main(void)
{
    /* 上电未确认 TURBO 请求且应用有效时直接启动。 */
    Boot_StartupInit();
    Boot_StartupSample(0U);
    assert(Boot_StartupCanJump_by_pin(1U) != 0U);
    assert(Boot_StartupCanJump(1U, 0U) != 0U);

    /* 消抖复查时 TURBO 已松开，不确认硬件升级请求。 */
    Boot_StartupInit();
    Boot_StartupSample(0U);
    assert(Boot_StartupCanJump_by_pin(1U) != 0U);

    /* 消抖后 P14 仍为高时，初次启动判断必须阻止进入应用。 */
    Boot_StartupInit();
    Boot_StartupSample(1U);
    assert(Boot_StartupCanJump_by_pin(1U) == 0U);

    /* 松开不清除锁存；主循环使用已置位的共享驻留标志禁止跳转。 */
    Boot_StartupSample(0U);
    assert(Boot_StartupCanJump_by_pin(1U) == 0U);
    assert(Boot_StartupCanJump(1U, 1U) == 0U);

    /* 无效应用或已置位驻留标志，不允许跳转。 */
    Boot_StartupInit();
    assert(Boot_StartupCanJump_by_pin(0U) == 0U);
    assert(Boot_StartupCanJump(0U, 0U) == 0U);
    assert(Boot_StartupCanJump(0U, 1U) == 0U);
    assert(Boot_StartupCanJump(1U, 1U) == 0U);
    assert(Boot_StartupCanJump(1U, 0U) != 0U);

    /* 再次复位清除硬件锁存，可重新进行上电判断。 */
    Boot_StartupSample(1U);
    assert(Boot_StartupCanJump_by_pin(1U) == 0U);
    Boot_StartupInit();
    assert(Boot_StartupCanJump_by_pin(1U) != 0U);
    assert(Boot_StartupCanJump(1U, 0U) != 0U);

    puts("Boot TURBO请求锁存、驻留标志与直接启动判断测试通过");
    return 0;
}
