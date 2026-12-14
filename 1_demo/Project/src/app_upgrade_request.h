#ifndef APP_UPGRADE_REQUEST_H
#define APP_UPGRADE_REQUEST_H

void App_UpgradeRxByte(unsigned char value);
unsigned char App_UpgradeProcess(void);
/* EEPROM 0x8205 已为或成功写为 0xC1 返回 1，否则返回 0。 */
unsigned char App_UpgradeWriteMarker(void);

#endif
