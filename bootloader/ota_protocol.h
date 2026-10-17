#ifndef F06_OTA_PROTOCOL_H
#define F06_OTA_PROTOCOL_H

/* 2 KB 精简协议的镜像状态；HELLO 应答也使用这些数值。 */
#define OTA_STATE_INVALID  0U /* 未确认应用有效，不允许跳转应用。 */
#define OTA_STATE_UPDATING 1U /* 已开始升级，应用可能尚未写完，不允许跳转。 */
#define OTA_STATE_VALID    2U /* OTA 校验通过，或出厂空记录且应用入口有效；允许跳转。 */

#ifdef __C51__
#define OTA_DATA data
#else
#define OTA_DATA
#endif

void Ota_Init(void);
void Ota_Input(unsigned char value);
void Ota_Timeout(void);
unsigned char Ota_AppValid(void);
unsigned char Ota_ActivateRequested(void);
unsigned char Ota_HandshakeSeen(void);

/* 由芯片适配层实现；写入函数必须再次限制绝对地址。 */
unsigned char Ota_HwRead(unsigned int address);
unsigned char Ota_HwWrite(unsigned int address, unsigned char value);
unsigned char Ota_HwLoad(unsigned char OTA_DATA *state, unsigned int OTA_DATA *length,
                         unsigned char OTA_DATA *sum);
unsigned char Ota_HwSave(unsigned char state, unsigned int length,
                         const unsigned char OTA_DATA *sum);
void Ota_HwSend(unsigned char value);

#endif
