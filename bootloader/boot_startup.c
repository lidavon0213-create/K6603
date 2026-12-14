#include "boot_startup.h"

static unsigned char pin_hold;

void Boot_StartupInit(void)
{
    pin_hold = 0U;
}

/* TURBO 的 P14 高电平经约 20 ms 复查后，锁存硬件请求，不修改 EEPROM。 */
void Boot_StartupSample(unsigned char request_active)
{
    if (request_active != 0U)
    {
        pin_hold = 1U;
    }
}

unsigned char Boot_StartupCanJump(unsigned char app_valid,
                                  unsigned char handshake)
{
    return (unsigned char)(app_valid != 0U && handshake == 0U);
}

unsigned char Boot_StartupCanJump_by_pin(unsigned char app_valid)
{
    /* 未确认硬件请求且应用有效才允许启动。 */
    return (unsigned char)(pin_hold == 0U && app_valid != 0U);
}
