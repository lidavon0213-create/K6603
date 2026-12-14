#ifndef __YG_ADC_NUM_H__
#define __YG_ADC_NUM_H__

/*************************other_name************************************/
#define u8 unsigned char
#define u16 unsigned int
#define u32 unsigned long int
#define uint8_t  unsigned char
#define uint16_t unsigned int
#define uint32_t unsigned long int

#define DEF_SET_BIT0                0x01
#define DEF_SET_BIT1                0x02
#define DEF_SET_BIT2                0x04
#define DEF_SET_BIT3                0x08
#define DEF_SET_BIT4                0x10
#define DEF_SET_BIT5                0x20
#define DEF_SET_BIT6                0x40
#define DEF_SET_BIT7                0x80

#define DEF_CLR_BIT0                0xFE
#define DEF_CLR_BIT1                0xFD
#define DEF_CLR_BIT2                0xFB
#define DEF_CLR_BIT3                0xF7
#define DEF_CLR_BIT4                0xEF
#define DEF_CLR_BIT5                0xDF
#define DEF_CLR_BIT6                0xBF
#define DEF_CLR_BIT7                0x7F
/*********************************************************************/

#include "lib_uart0.h"
#include "common.h"
#include "Init.h"
#include "user_com.h"
#include "lib_adc.h"

#define tim_adc 0

extern pdata u16 LFB_first_data;
extern pdata u16 LLR_first_data;
extern pdata u16 RFB_first_data;
extern pdata u16 RLR_first_data;
extern pdata u16 R_Trigger;
extern pdata u16 L_Trigger;
extern u8 key_adc_cnt;
extern u8 adc_before_flag;

u8 count_adc_percent(u8 channe,u8 way);
uint16_t key_Joystick(u8 channe);
void choose_first_data(void);
void Trigger_Frist_Value(void);
u8 Trigger_Percent_L2(u8 channe,u16 first_value);
u8 Trigger_Percent_R2(u8 channe,u16 first_value);


u16 Text_P05_AD(void);
u8 Check_P05_AD(void);
	

#endif
