#ifndef F06_OTA_PROTOCOL_H
#define F06_OTA_PROTOCOL_H

/* 镜像状态仅用于 Boot 内部和 EEPROM，不直接包含在串口应答中。 */
#define OTA_STATE_INVALID  0U /* 未确认应用有效，不允许跳转应用。 */
#define OTA_STATE_UPDATING 1U /* 已开始升级，应用可能尚未写完，不允许跳转。 */
#define OTA_STATE_VALID    2U /* OTA 校验通过，或出厂空记录且应用入口有效；允许跳转。 */

#ifdef __C51__
#define OTA_DATA data
#else
#define OTA_DATA
#endif

/* 完整合法 C3 置位，取消本次启动等待；不直接修改 EEPROM。 */
extern unsigned char handshake_seen;

void Ota_Init(void);
/* 返回 1 表示 C5 已应答，主循环应等待串口发送完毕后复位。 */
unsigned char Ota_Input(unsigned char value);
void Ota_Timeout(void);
unsigned char Ota_AppValid(void);
unsigned char Ota_HandshakeSeen(void);
/* 主循环调用：收到合法 C3 前，每次发送 55 55 C1 01 01；之后不再发送。 */
void Ota_NotifyReady(void);

/* 由芯片适配层实现；写入函数必须再次限制绝对地址。 */
unsigned char Ota_HwRead(unsigned int address);
unsigned char Ota_HwWrite(unsigned int address, unsigned char value);
unsigned char Ota_HwLoad(unsigned char OTA_DATA *state, unsigned int OTA_DATA *length,
                         unsigned char OTA_DATA *sum);
unsigned char Ota_HwSave(unsigned char state, unsigned int length,
                         const unsigned char OTA_DATA *sum);
unsigned char Ota_HwClearRequest(void);
void Ota_HwSend(unsigned char value);

#endif
