#ifndef F06_BOOT_STARTUP_H
#define F06_BOOT_STARTUP_H

/* 上电 P14 下拉输入为高时，等待两个约 10 ms 的节拍后复查 TURBO。 */
#define BOOT_PIN_DEBOUNCE_TICKS 2U

void Boot_StartupInit(void);
void Boot_StartupSample(unsigned char request_active);
unsigned char Boot_StartupCanJump(unsigned char app_valid, unsigned char handshake);

unsigned char Boot_StartupCanJump_by_pin(unsigned char app_valid);

#endif
