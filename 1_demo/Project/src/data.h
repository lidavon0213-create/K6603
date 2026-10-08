#ifndef __DATA_H__
#define __DATA_H__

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

typedef union {
	 struct flag_bits {
		unsigned char flag_0:1;
		unsigned char flag_1:1;
		unsigned char flag_2:1;
		unsigned char flag_3:1;	
		unsigned char flag_4:1;
		unsigned char flag_5:1;
		unsigned char flag_6:1;
		unsigned char flag_7:1;		
	} bits;
}FLAG_bit_t;

void send_data(u8* data_buff);

#endif
