#ifndef F06_OTA_REQUEST_H
#define F06_OTA_REQUEST_H

/* Boot 与应用共用的 EEPROM 升级请求，与 0x8200～0x8204 镜像记录分离。 */
#define OTA_REQUEST_ADDRESS 0x8205U
#define OTA_REQUEST_PENDING 0xC1U
#define OTA_REQUEST_CLEAR   0x00U

#endif
