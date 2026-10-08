/*********************************************************
*Copyright (C)
*文件名:	lib_tk.h
*作  者:
*版  本:	V1.00
*日  期:
*描  述:	F06
*备  注:    
**********************************************************/
#ifndef   __LIBTK_H__
#define   __LIBTK_H__
#include "Inc_mcu.h"

#define AllSensorNums 4          //总按键数
//按键顺序配置,请教使用到的按键设置为[0 ~ (AllSensorNums-1)]
#define P10_TK_NUM	  0			//p10
#define P07_TK_NUM	  1			//p07
#define P06_TK_NUM	  2			//p06
#define P05_TK_NUM	  3			//p05
//#define P11_TK_NUM	  4			//p11
//#define P03_TK_NUM	  5			//p03

//#define P00_TK_NUM	  0			//p00
//#define P01_TK_NUM	  1			//p01
//#define P02_TK_NUM	  2			//p02



//#define P12_TK_NUM	  0			//p12
//#define P13_TK_NUM	  0			//p13
//#define P14_TK_NUM	  1			//p14
//#define P15_TK_NUM	  12		//p15
//#define P16_TK_NUM	  13		//p16
//#define P17_TK_NUM	  14		//p17
//#define P21_TK_NUM	  15		//p21

/* TK判别值手指按键变化量设置,越大越不灵敏，越小越灵敏，设置值范围8~255*/
#define TK_P00_ini  30
#define TK_P01_ini  30
#define TK_P02_ini  30
#define TK_P03_ini  30
#define TK_P05_ini  30
#define TK_P06_ini  30
#define TK_P07_ini  30
#define TK_P10_ini  30
#define TK_P11_ini  30
#define TK_P12_ini  30
#define TK_P13_ini  30
#define TK_P14_ini  30
#define TK_P15_ini  30
#define TK_P16_ini  30
#define TK_P17_ini  30
#define TK_P21_ini  30

/* TK寄存器值设定，以及模式定义*/
#define HP_MOOD     0x00    //高功耗模式
#define LP_MOOD     0x01    //低功耗模式
#define TK_ini_t    0x07    //初始化扫描次数，需大于6次
#define REG_TK_C0   0xc0    //参见规格书TK_C1,无特殊情况无需修改
#define REG_TK_C1   0x43    //参见规格书TK_C1,无特殊情况无需修改，目前使用内部滤波5次滤波，比较电压值为1.5V
#define REG_TK_C2   0x08    //参见规格书TK_C2,充放电时钟设置，目前为系统时钟4分频，如果设置为0x08，为系统时钟6分频，如果设置为0x0c，为系统时钟8分频

/* TouchKey参数 固定设置*/
#define REG_VREF_C  0xe8
#define tk1_sel     0x01
#define tk2_sel     0x02
#define tk3_sel     0x04
#define tk4_sel     0x08
#define tk5_sel     0x10
#define tk6_sel     0x20
#define tk7_sel     0x40
#define tk8_sel     0x80
#define tk9_sel     0x01
#define tk10_sel    0x02
#define tk11_sel    0x04
#define tk12_sel    0x08
#define tk13_sel    0x10
#define tk14_sel    0x20
#define tk15_sel    0x40
#define tk16_sel    0x80

#define  tk1_p10_oe  0xfe   /*0b1111_1110*/ 
#define  tk2_p07_oe  0x7f   /*0b0111_1111*/
#define  tk3_p06_oe  0xbf   /*0b1011_1111*/
#define  tk4_p05_oe  0xdf   /*0b1101_1111*/
#define  tk5_p03_oe  0xf7   /*0b1111_0111*/
#define  tk6_p02_oe  0xfb   /*0b1111_1011*/
#define  tk7_p01_oe  0xfd   /*0b1111_1101*/
#define  tk8_p00_oe  0xfe   /*0b1111_1110*/
#define  tk9_p21_oe  0xfd   /*0b1111_1101*/
#define tk10_p17_oe  0x7f   /*0b0111_1111*/
#define tk11_p16_oe  0xbf   /*0b1011_1111*/
#define tk12_p15_oe  0xdf   /*0b1101_1111*/
#define tk13_p14_oe  0xef   /*0b1110_1111*/
#define tk14_p13_oe  0xf7   /*0b1111_0111*/
#define tk15_p12_oe  0xfb   /*0b1111_1011*/
#define tk16_p11_oe  0xfd   /*0b1111_1101*/

void TK_bk_scan(unsigned char mode, unsigned char ini_time);
void TK_scan(void);
void TK_data_store(void);
uint TK_key_out(unsigned char AllNums, unsigned char Debounce, unsigned char lp_mode);
void TK_hm_tg(void);
#endif
