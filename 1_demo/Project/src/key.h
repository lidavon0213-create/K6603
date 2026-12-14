#ifndef __KEY_H__
#define __KEY_H__


#include "lib_uart0.h"
#include "common.h"
#include "Init.h"
#include "user_com.h"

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


extern xdata u8 key[16];	//按键触发标志

extern xdata u8 LF;
extern xdata u8 LB;
extern xdata u8 LL;
extern xdata u8 LR;
extern xdata u8 RF;
extern xdata u8 RB;
extern xdata u8 RL;
extern xdata u8 RR;
extern xdata u8 L2;
extern xdata u8 R2;

extern xdata u8 touch_key;
extern xdata u8 continuous_flag;


void key_init(void);
void key_control_choose(void);
void key_choose_data(void);
void clear_key(void);
void key_Joystick_choose(void);
uint16_t key_Joystick(u8 channe);

void check_function_shoulder(void);
void check_direction_mode(void);



#endif
