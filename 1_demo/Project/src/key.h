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

#define delay_time 0

extern u8 key[3][6];	//按键触发标志

extern u8 touch_key;


//摇杆左
extern bit key_18;
extern bit key_19;
extern bit key_20;
extern bit key_21;

//摇杆右
extern bit key_22;
extern bit key_23;
extern bit key_24;
extern bit key_25;

extern u8 LF;
extern u8 LB;
extern u8 LL;
extern u8 LR;

extern u8 RF;
extern u8 RB;
extern u8 RL;
extern u8 RR;



void key_init(void);
void key_control_P24(void);
void key_control_P33(void);
void key_control_P31(void);
void key_control_choose(void);
void key_choose_data(void);
void clear_key(void);
void key_Joystick_choose(void);
uint16_t key_Joystick(u8 channe);
u8 check_key_unvalid(void);
void record_valid_key(void);
void recover_key_flag(void);


#endif
