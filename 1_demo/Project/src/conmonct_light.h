#ifndef __CONMONCT_LIGHT_H__
#define __CONMONCT_LIGHT_H__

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
#include "Mcu_sfr.h"
#include "lib_adc.h"

extern u8 wait_light_type;


uint16_t AD_judge(void);

u8 conmonct_light_init(void);

void conmonct_wait_light_disable(void);

void conmonct_wait_light_enable(u8 light_type);


/*
void conmonct_light_init(void);

void conmonct_light_0();
void conmonct_light_1();
void conmonct_light_2();
*/

#endif
