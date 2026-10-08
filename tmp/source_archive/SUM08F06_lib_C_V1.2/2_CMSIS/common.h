/*********************************************************
*Copyright (C) 
*文件名:	common.h
*作  者:	
*版  本:	V1.00
*日  期:	2020/01/06
*描  述:	公共头文件,寄存器设置例化
*备  注:	
**********************************************************/
#ifndef   __COMMON_H__
#define   __COMMON_H__

#define  MCU_20PIN_F06
/* 定义数据类型 */
typedef unsigned char  uchar;	//无符号8位整型变量
typedef unsigned int   uint;	//无符号16位整型变量 
typedef unsigned long  ulong; //无符号32位整型变量

typedef unsigned char  U8;	    //无符号8位整型变量
typedef unsigned int   U16;	    //无符号16位整型变量 
typedef unsigned long  U32;     //无符号32位整型变量

typedef unsigned char  INT8U;   //无符号8位整型变量
typedef signed   char  INT8S;   //有符号8位整型变量
typedef unsigned int   INT16U;  //无符号16位整型变量 
typedef signed   int   INT16S;  //有符号16位整型变量
typedef unsigned long  INT32U;  //无符号32位整型变量
typedef signed   long  INT32S;	//有符号32位整型变量
typedef float          FP32;    //单精度浮点型变量 
typedef double         FP64;    //双精度浮点型变量

#define CLK_SHIFT_D    *((unsigned char xdata *)(0x00ff))

#define  WKUP_T_4US   CLK_PR=0XA5;  WKUP_T = 0X08;  CLK_PR=0X5a; 
#define  WKUP_T_8US   CLK_PR=0XA5;  WKUP_T = 0X18;  CLK_PR=0X5a; 
#define  WKUP_T_DEF   CLK_PR=0XA5;  WKUP_T = 0Xff;  CLK_PR=0X5a; 
//iap
#ifndef  MCU_20PIN_F06
#define  Page0   0x0000
#define  Page1   0x0200
#define  Page2   0x0400
#define  Page3   0x0600
#define  Page4   0x0800
#define  Page5   0x0a00
#define  Page6   0x0c00
#define  Page7   0x0e00
#define  Page8   0x1000
#define  Page9   0x1200
#define  Page10  0x1400
#define  Page11  0x1600
#define  Page12  0x1800
#define  Page13  0x1a00
#define  Page14  0x1c00
#define  Page15  0x1e00
#define  Page16  0x2000
#define  Page17  0x2200
#define  Page18  0x2400
#define  Page19  0x2600
#define  Page20  0x2800
#define  Page21  0x2a00
#define  Page22  0x2c00
#define  Page23  0x2e00
#define  Page24  0x3000
#define  Page25  0x3200
#define  Page26  0x3400
#define  Page27  0x3600
#define  Page28  0x3800
#define  Page29  0x3a00
#define  Page30  0x3c00
#define  Page31  0x3e00

#define  D_page0 0x8200
#endif
//wdt
#define  CLR_WDT           WDT_OP = 0X5A
#define  WDT_DIS           WDT_C  = 0Xff

#define  WDT_LRC_2560MS    WDT_C  = 0X10
#define  WDT_LRC_2000MS    WDT_C  = 0X11
#define  WDT_LRC_1500MS    WDT_C  = 0X12
#define  WDT_LRC_1000MS    WDT_C  = 0X13
#define  WDT_LRC_900MS     WDT_C  = 0X14
#define  WDT_LRC_800MS     WDT_C  = 0X15
#define  WDT_LRC_700MS     WDT_C  = 0X16
#define  WDT_LRC_600MS     WDT_C  = 0X17
#define  WDT_LRC_500MS     WDT_C  = 0X18
#define  WDT_LRC_400MS     WDT_C  = 0X19
#define  WDT_LRC_300MS     WDT_C  = 0X1a
#define  WDT_LRC_200MS     WDT_C  = 0X1b
#define  WDT_LRC_100MS     WDT_C  = 0X1c
#define  WDT_LRC_50MS      WDT_C  = 0X1d
#define  WDT_LRC_20MS      WDT_C  = 0X1e
#define  WDT_LRC_10MS      WDT_C  = 0X1f

#define  WDT_SYSCLK_4MS    WDT_C  = 0X00
#define  WDT_SYSCLK_3MS    WDT_C  = 0X01
#define  WDT_SYSCLK_2MS    WDT_C  = 0X02
#define  WDT_SYSCLK_1MS    WDT_C  = 0X03
//low power
#define  SLEEP_MD     PCON = 0X50;  PCON = 0X01; PCON = 0XA0  
#define  IDLE_MD      PCON = 0X50;  PCON = 0X02; PCON = 0XA0  

//CLK
#define  HRC_EN       CLK_PR=0XA5;  CLK_C1 |= 0X01; CLK_PR=0X5a;  
#define  HRC_DIS      CLK_PR=0XA5;  CLK_C1 &= 0Xfe; CLK_PR=0X5a;  
#define  XOSC_EN      CLK_PR=0XA5;  CLK_C1 |= 0X02; CLK_PR=0X5a;  
#define  XOSC_DIS     CLK_PR=0XA5;  CLK_C1 |= 0Xfd; CLK_PR=0X5a; 
#define  XOSC_SEL     CLK_PR=0XA5;  CLK_C1  = 0X03; while((CLK_C1&0x20)==0x00){CLR_WDT;};CLK_C0 &= 0XCF; CLK_C0 |= 0X10; CLK_PR=0X5a; 
#define  HRC_SEL      CLK_PR=0XA5;  CLK_C1  = 0X03; while((CLK_C1&0x10)==0x00){CLR_WDT;};CLK_C0 &= 0XCF; CLK_PR=0X5a; 
#define  LRC_SEL      CLK_PR=0XA5;  CLK_C0 &= 0XCF;CLK_C0 |= 0X20;  	CLK_PR=0X5a; 

#define  SYSCK_DIV1   CLK_PR=0XA5;  CLK_SHIFT_D = CLK_C0; CLK_SHIFT_D &=0xf0; CLK_SHIFT_D |=0x00; CLK_C0 = CLK_SHIFT_D; CLK_PR=0X5a;
#define  SYSCK_DIV2   CLK_PR=0XA5;  CLK_SHIFT_D = CLK_C0; CLK_SHIFT_D &=0xf0; CLK_SHIFT_D |=0x01; CLK_C0 = CLK_SHIFT_D; CLK_PR=0X5a;
#define  SYSCK_DIV4   CLK_PR=0XA5;  CLK_SHIFT_D = CLK_C0; CLK_SHIFT_D &=0xf0; CLK_SHIFT_D |=0x02; CLK_C0 = CLK_SHIFT_D; CLK_PR=0X5a;
#define  SYSCK_DIV8   CLK_PR=0XA5;  CLK_SHIFT_D = CLK_C0; CLK_SHIFT_D &=0xf0; CLK_SHIFT_D |=0x03; CLK_C0 = CLK_SHIFT_D; CLK_PR=0X5a;
#define  SYSCK_DIV16  CLK_PR=0XA5;  CLK_SHIFT_D = CLK_C0; CLK_SHIFT_D &=0xf0; CLK_SHIFT_D |=0x04; CLK_C0 = CLK_SHIFT_D; CLK_PR=0X5a;
#define  SYSCK_DIV32  CLK_PR=0XA5;  CLK_SHIFT_D = CLK_C0; CLK_SHIFT_D &=0xf0; CLK_SHIFT_D |=0x05; CLK_C0 = CLK_SHIFT_D; CLK_PR=0X5a;
#define  SYSCK_DIV64  CLK_PR=0XA5;  CLK_SHIFT_D = CLK_C0; CLK_SHIFT_D &=0xf0; CLK_SHIFT_D |=0x06; CLK_C0 = CLK_SHIFT_D; CLK_PR=0X5a;
#define  SYSCK_DIV128 CLK_PR=0XA5;  CLK_SHIFT_D = CLK_C0; CLK_SHIFT_D &=0xf0; CLK_SHIFT_D |=0x07; CLK_C0 = CLK_SHIFT_D; CLK_PR=0X5a;

//P0_FUN设置/////////////////////////////////////////
#define  P00_FUN_IO        P0_FUNC0 &= 0XF0;
#define  P00_FUN_PWM00     P0_FUNC0 &= 0XF0; P0_FUNC0 |= 0X01;
#define  P00_FUN_TX0       P0_FUNC0 &= 0XF0; P0_FUNC0 |= 0X02;
#define  P00_FUN_SCL       P0_FUNC0 &= 0XF0; P0_FUNC0 |= 0X03; 
#define  P00_FUN_CAP2      P0_FUNC0 &= 0XF0; P0_FUNC0 |= 0X04;
#define  P00_FUN_T2IN  	   P0_FUNC0 &= 0XF0; P0_FUNC0 |= 0X05;
#define  P00_FUN_T2O  	   P0_FUNC0 &= 0XF0; P0_FUNC0 |= 0X05;
#define  P00_FUN_T3G       P0_FUNC0 &= 0XF0; P0_FUNC0 |= 0X06;
#define  P00_FUN_CKO       P0_FUNC0 &= 0XF0; P0_FUNC0 |= 0X07;

#define  P01_FUN_IO        P0_FUNC0 &= 0X0F;                  
#define  P01_FUN_PWM01     P0_FUNC0 &= 0X0F; P0_FUNC0 |= 0X10;
#define  P01_FUN_RX0       P0_FUNC0 &= 0X0F; P0_FUNC0 |= 0X20; 
#define  P01_FUN_SDA       P0_FUNC0 &= 0X0F; P0_FUNC0 |= 0X30;
#define  P01_FUN_STP       P0_FUNC0 &= 0X0F; P0_FUNC0 |= 0X40;
#define  P01_FUN_T3IN  	   P0_FUNC0 &= 0X0F; P0_FUNC0 |= 0X50;
#define  P01_FUN_T3O  	   P0_FUNC0 &= 0X0F; P0_FUNC0 |= 0X50;
#define  P01_FUN_T3G       P0_FUNC0 &= 0X0F; P0_FUNC0 |= 0X60;
#define  P01_FUN_SCL       P0_FUNC0 &= 0X0F; P0_FUNC0 |= 0X70;

#define  P02_FUN_IO        P0_FUNC1 &= 0XF0;
#define  P02_FUN_PWM10     P0_FUNC1 &= 0XF0; P0_FUNC1 |= 0X01;
#define  P02_FUN_TX0       P0_FUNC1 &= 0XF0; P0_FUNC1 |= 0X02;
#define  P02_FUN_SCL       P0_FUNC1 &= 0XF0; P0_FUNC1 |= 0X03;
#define  P02_FUN_STP       P0_FUNC1 &= 0XF0; P0_FUNC1 |= 0X04;
#define  P02_FUN_T0O  	   P0_FUNC1 &= 0XF0; P0_FUNC1 |= 0X05;
#define  P02_FUN_CKO       P0_FUNC1 &= 0XF0; P0_FUNC1 |= 0X06;
#define  P02_FUN_SDA       P0_FUNC1 &= 0XF0; P0_FUNC1 |= 0X07;

#define  P03_FUN_IO        P0_FUNC1 &= 0X0F;                  
#define  P03_FUN_PWM11     P0_FUNC1 &= 0X0F; P0_FUNC1 |= 0X10;
#define  P03_FUN_RX0       P0_FUNC1 &= 0X0F; P0_FUNC1 |= 0X20;
#define  P03_FUN_SCL       P0_FUNC1 &= 0X0F; P0_FUNC1 |= 0X30;
#define  P03_FUN_CAP2      P0_FUNC1 &= 0X0F; P0_FUNC1 |= 0X40;
#define  P03_FUN_T3IN 	   P0_FUNC1 &= 0X0F; P0_FUNC1 |= 0X50;
#define  P03_FUN_T1O 	   P0_FUNC1 &= 0X0F; P0_FUNC1 |= 0X50;
#define  P03_FUN_T3G       P0_FUNC1 &= 0X0F; P0_FUNC1 |= 0X60;
#define  P03_FUN_S0        P0_FUNC1 &= 0X0F; P0_FUNC1 |= 0X70;

#define  P04_FUN_IO        P0_FUNC2 &= 0XF0;
#define  P04_FUN_PWM20     P0_FUNC2 &= 0XF0; P0_FUNC2 |= 0X01;
#define  P04_FUN_TX0       P0_FUNC2 &= 0XF0; P0_FUNC2 |= 0X02;
#define  P04_FUN_SDA       P0_FUNC2 &= 0XF0; P0_FUNC2 |= 0X03;
#define  P04_FUN_RX0       P0_FUNC2 &= 0XF0; P0_FUNC2 |= 0X04;
#define  P04_FUN_T2IN  	   P0_FUNC2 &= 0XF0; P0_FUNC2 |= 0X05;
#define  P04_FUN_T2O       P0_FUNC2 &= 0XF0; P0_FUNC2 |= 0X05;
#define  P04_FUN_T3G       P0_FUNC2 &= 0XF0; P0_FUNC2 |= 0X06;
#define  P04_FUN_S1        P0_FUNC2 &= 0XF0; P0_FUNC2 |= 0X07;

#define  P05_FUN_IO        P0_FUNC2 &= 0X0F;
#define  P05_FUN_PWM21     P0_FUNC2 &= 0X0F; P0_FUNC2 |= 0X10;
#define  P05_FUN_RX0       P0_FUNC2 &= 0X0F; P0_FUNC2 |= 0X20;
#define  P05_FUN_SCL       P0_FUNC2 &= 0X0F; P0_FUNC2 |= 0X30;
#define  P05_FUN_T0O       P0_FUNC2 &= 0X0F; P0_FUNC2 |= 0X40;
#define  P05_FUN_T3IN  	   P0_FUNC2 &= 0X0F; P0_FUNC2 |= 0X50;
#define  P05_FUN_T3O  	   P0_FUNC2 &= 0X0F; P0_FUNC2 |= 0X50;
#define  P05_FUN_T3G       P0_FUNC2 &= 0X0F; P0_FUNC2 |= 0X60;
#define  P05_FUN_S2        P0_FUNC2 &= 0X0F; P0_FUNC2 |= 0X70;

#define  P06_FUN_IO        P0_FUNC3 &= 0XF0;
#define  P06_FUN_PWM00     P0_FUNC3 &= 0XF0; P0_FUNC3 |= 0X01;
#define  P06_FUN_TX0       P0_FUNC3 &= 0XF0; P0_FUNC3 |= 0X02;
#define  P06_FUN_SDA       P0_FUNC3 &= 0XF0; P0_FUNC3 |= 0X03;
#define  P06_FUN_T1O       P0_FUNC3 &= 0XF0; P0_FUNC3 |= 0X04;
#define  P06_FUN_T2IN  	   P0_FUNC3 &= 0XF0; P0_FUNC3 |= 0X05;
#define  P06_FUN_T2O       P0_FUNC3 &= 0XF0; P0_FUNC3 |= 0X05;
#define  P06_FUN_T3G       P0_FUNC3 &= 0XF0; P0_FUNC3 |= 0X06;
#define  P06_FUN_ACPO      P0_FUNC3 &= 0XF0; P0_FUNC3 |= 0X06;
#define  P06_FUN_S3        P0_FUNC3 &= 0XF0; P0_FUNC3 |= 0X07;

#define  P07_FUN_IO        P0_FUNC3 &= 0X0F;
#define  P07_FUN_PWM01     P0_FUNC3 &= 0X0F; P0_FUNC3 |= 0X10;
#define  P07_FUN_RX0       P0_FUNC3 &= 0X0F; P0_FUNC3 |= 0X20;
#define  P07_FUN_SCL       P0_FUNC3 &= 0X0F; P0_FUNC3 |= 0X30;
#define  P07_FUN_CAP2      P0_FUNC3 &= 0X0F; P0_FUNC3 |= 0X40;
#define  P07_FUN_T3IN  	   P0_FUNC3 &= 0X0F; P0_FUNC3 |= 0X50;
#define  P07_FUN_T0O  	   P0_FUNC3 &= 0X0F; P0_FUNC3 |= 0X50;
#define  P07_FUN_T3G       P0_FUNC3 &= 0X0F; P0_FUNC3 |= 0X60;
#define  P07_FUN_S4        P0_FUNC3 &= 0X0F; P0_FUNC3 |= 0X70;

//P1_FUN设置/////////////////////////////////////////
#define  P10_FUN_IO        P1_FUNC0 &= 0XF0;
#define  P10_FUN_PWM10     P1_FUNC0 &= 0XF0; P1_FUNC0 |= 0X01;
#define  P10_FUN_TX0       P1_FUNC0 &= 0XF0; P1_FUNC0 |= 0X02;
#define  P10_FUN_SDA       P1_FUNC0 &= 0XF0; P1_FUNC0 |= 0X03;
#define  P10_FUN_CAP2      P1_FUNC0 &= 0XF0; P1_FUNC0 |= 0X04;
#define  P10_FUN_T3IN  	   P1_FUNC0 &= 0XF0; P1_FUNC0 |= 0X05;
#define  P10_FUN_T3O  	   P1_FUNC0 &= 0XF0; P1_FUNC0 |= 0X05;
#define  P10_FUN_T3G       P1_FUNC0 &= 0XF0; P1_FUNC0 |= 0X06;
#define  P10_FUN_S5        P1_FUNC0 &= 0XF0; P1_FUNC0 |= 0X07;

#define  P11_FUN_IO        P1_FUNC0 &= 0X0F;                  
#define  P11_FUN_PWM11     P1_FUNC0 &= 0X0F; P1_FUNC0 |= 0X10;
#define  P11_FUN_RX0       P1_FUNC0 &= 0X0F; P1_FUNC0 |= 0X20;
#define  P11_FUN_SCL       P1_FUNC0 &= 0X0F; P1_FUNC0 |= 0X30;
#define  P11_FUN_CAP2      P1_FUNC0 &= 0X0F; P1_FUNC0 |= 0X40;
#define  P11_FUN_T2IN  	   P1_FUNC0 &= 0X0F; P1_FUNC0 |= 0X50;
#define  P11_FUN_T2O  	   P1_FUNC0 &= 0X0F; P1_FUNC0 |= 0X50;
#define  P11_FUN_T3G       P1_FUNC0 &= 0X0F; P1_FUNC0 |= 0X60;
#define  P11_FUN_S6        P1_FUNC0 &= 0X0F; P1_FUNC0 |= 0X70;

#define  P12_FUN_IO        P1_FUNC1 &= 0XF0;
#define  P12_FUN_PWM20     P1_FUNC1 &= 0XF0; P1_FUNC1 |= 0X01;
#define  P12_FUN_TX0       P1_FUNC1 &= 0XF0; P1_FUNC1 |= 0X02;
#define  P12_FUN_SDA       P1_FUNC1 &= 0XF0; P1_FUNC1 |= 0X03;
#define  P12_FUN_CAP2      P1_FUNC1 &= 0XF0; P1_FUNC1 |= 0X04;
#define  P12_FUN_T3IN  	   P1_FUNC1 &= 0XF0; P1_FUNC1 |= 0X05;
#define  P12_FUN_T1O  	   P1_FUNC1 &= 0XF0; P1_FUNC1 |= 0X05;
#define  P12_FUN_T3G       P1_FUNC1 &= 0XF0; P1_FUNC1 |= 0X06;
#define  P12_FUN_S7        P1_FUNC1 &= 0XF0; P1_FUNC1 |= 0X07;

#define  P13_FUN_IO        P1_FUNC1 &= 0X0F;                  
#define  P13_FUN_PWM21     P1_FUNC1 &= 0X0F; P1_FUNC1 |= 0X10;
#define  P13_FUN_RX0       P1_FUNC1 &= 0X0F; P1_FUNC1 |= 0X20;
#define  P13_FUN_SCL       P1_FUNC1 &= 0X0F; P1_FUNC1 |= 0X30; 
#define  P13_FUN_CAP2      P1_FUNC1 &= 0X0F; P1_FUNC1 |= 0X40;
#define  P13_FUN_T3IN  	   P1_FUNC1 &= 0X0F; P1_FUNC1 |= 0X50;
#define  P13_FUN_T3O  	   P1_FUNC1 &= 0X0F; P1_FUNC1 |= 0X50;
#define  P13_FUN_T3G       P1_FUNC1 &= 0X0F; P1_FUNC1 |= 0X60;
#define  P13_FUN_S8        P1_FUNC1 &= 0X0F; P1_FUNC1 |= 0X70;

#define  P14_FUN_IO        P1_FUNC2 &= 0XF0;
#define  P14_FUN_PWM00     P1_FUNC2 &= 0XF0; P1_FUNC2 |= 0X01;
#define  P14_FUN_TX0       P1_FUNC2 &= 0XF0; P1_FUNC2 |= 0X02;
#define  P14_FUN_SDA       P1_FUNC2 &= 0XF0; P1_FUNC2 |= 0X03;
#define  P14_FUN_STP       P1_FUNC2 &= 0XF0; P1_FUNC2 |= 0X04;
#define  P14_FUN_T1O  	   P1_FUNC2 &= 0XF0; P1_FUNC2 |= 0X05;
#define  P14_FUN_ACPO  	   P1_FUNC2 &= 0XF0; P1_FUNC2 |= 0X06;
#define  P14_FUN_S9        P1_FUNC2 &= 0XF0; P1_FUNC2 |= 0X07;

#define  P15_FUN_IO        P1_FUNC2 &= 0X0F;                  
#define  P15_FUN_PWM01     P1_FUNC2 &= 0X0F; P1_FUNC2 |= 0X10;
#define  P15_FUN_RX0       P1_FUNC2 &= 0X0F; P1_FUNC2 |= 0X20;
#define  P15_FUN_SCL       P1_FUNC2 &= 0X0F; P1_FUNC2 |= 0X30;

#define  P16_FUN_IO        P1_FUNC3 &= 0XF0;                  
#define  P16_FUN_PWM10     P1_FUNC3 &= 0XF0; P1_FUNC3 |= 0X01;
#define  P16_FUN_TX0       P1_FUNC3 &= 0XF0; P1_FUNC3 |= 0X02;
#define  P16_FUN_SDA       P1_FUNC3 &= 0XF0; P1_FUNC3 |= 0X03;
                                                              
#define  P17_FUN_IO        P1_FUNC3 &= 0X0F;                  
#define  P17_FUN_PWM11     P1_FUNC3 &= 0X0F; P1_FUNC3 |= 0X10;
#define  P17_FUN_RX0       P1_FUNC3 &= 0X0F; P1_FUNC3 |= 0X20;
#define  P17_FUN_SCL       P1_FUNC3 &= 0X0F; P1_FUNC3 |= 0X30;

//P2_FUN设置/////////////////////////////////////////
#define  P20_FUN_IO        P2_FUNC0 &= 0XF0;                  
#define  P20_FUN_PWM20     P2_FUNC0 &= 0XF0; P2_FUNC0 |= 0X01;
#define  P20_FUN_RX0       P2_FUNC0 &= 0XF0; P2_FUNC0 |= 0X02;
#define  P20_FUN_SDA       P2_FUNC0 &= 0XF0; P2_FUNC0 |= 0X03;
                                                              
#define  P21_FUN_IO        P2_FUNC0 &= 0X0F;                  
#define  P21_FUN_PWM21     P2_FUNC0 &= 0X0F; P2_FUNC0 |= 0X10;
#define  P21_FUN_TX0       P2_FUNC0 &= 0X0F; P2_FUNC0 |= 0X20;
#define  P21_FUN_SCL       P2_FUNC0 &= 0X0F; P2_FUNC0 |= 0X30;
#define  P21_FUN_STP       P2_FUNC0 &= 0X0F; P2_FUNC0 |= 0X40;
#define  P21_FUN_T1O  	   P2_FUNC0 &= 0X0F; P2_FUNC0 |= 0X50;
#define  P21_FUN_ACPO  	   P2_FUNC0 &= 0X0F; P2_FUNC0 |= 0X60;
#define  P21_FUN_CKO       P2_FUNC0 &= 0X0F; P2_FUNC0 |= 0X70;

//输出控制
#define  P00_SET    P0_0 = 1
#define  P01_SET    P0_1 = 1
#define  P02_SET    P0_2 = 1
#define  P03_SET    P0_3 = 1
#define  P04_SET    P0_4 = 1
#define  P05_SET    P0_5 = 1
#define  P06_SET    P0_6 = 1
#define  P07_SET    P0_7 = 1
#define  P0_SET     P0_DAT = 0XfF

#define  P00_SET    P0_0 = 1
#define  P01_SET    P0_1 = 1
#define  P02_SET    P0_2 = 1
#define  P03_SET    P0_3 = 1
#define  P04_SET    P0_4 = 1
#define  P05_SET    P0_5 = 1
#define  P06_SET    P0_6 = 1
#define  P07_SET    P0_7 = 1
#define  P0_SET     P0_DAT = 0XfF

#define  P10_SET    P1_0 = 1
#define  P11_SET    P1_1 = 1
#define  P12_SET    P1_2 = 1
#define  P13_SET    P1_3 = 1
#define  P14_SET    P1_4 = 1
#define  P15_SET    P1_5 = 1
#define  P16_SET    P1_6 = 1
#define  P17_SET    P1_7 = 1
#define  P1_SET     P1_DAT = 0XFF

#define  P20_SET    P2_0 = 1
#define  P21_SET    P2_1 = 1
#define  P2_SET     P2_DAT = 0XFF

#define  P00_CLR    P0_0 = 0
#define  P01_CLR    P0_1 = 0
#define  P02_CLR    P0_2 = 0
#define  P03_CLR    P0_3 = 0
#define  P04_CLR    P0_4 = 0
#define  P05_CLR    P0_5 = 0
#define  P06_CLR    P0_6 = 0
#define  P07_CLR    P0_7 = 0
#define  P0_CLR     P0_DAT = 0

#define  P10_CLR    P1_0 = 0
#define  P11_CLR    P1_1 = 0
#define  P12_CLR    P1_2 = 0
#define  P13_CLR    P1_3 = 0
#define  P14_CLR    P1_4 = 0
#define  P15_CLR    P1_5 = 0
#define  P16_CLR    P1_6 = 0
#define  P17_CLR    P1_7 = 0
#define  P1_CLR     P1_DAT = 0

#define  P20_CLR    P2_0 = 0
#define  P21_CLR    P2_1 = 0
#define  P2_CLR     P2_DAT = 0

#define  P00_REVS    P0_0 = ~P0_0
#define  P01_REVS    P0_1 = ~P0_1
#define  P02_REVS    P0_2 = ~P0_2
#define  P03_REVS    P0_3 = ~P0_3
#define  P04_REVS    P0_4 = ~P0_4
#define  P05_REVS    P0_5 = ~P0_5
#define  P06_REVS    P0_6 = ~P0_6
#define  P07_REVS    P0_7 = ~P0_7
#define  P0_REVS     P0_DAT = ~P0_DAT

#define  P10_REVS    P1_0 = ~P1_0
#define  P11_REVS    P1_1 = ~P1_1
#define  P12_REVS    P1_2 = ~P1_2
#define  P13_REVS    P1_3 = ~P1_3
#define  P14_REVS    P1_4 = ~P1_4
#define  P15_REVS    P1_5 = ~P1_5
#define  P16_REVS    P1_6 = ~P1_6
#define  P17_REVS    P1_7 = ~P1_7
#define  P1_REVS     P1_DAT = ~P1_DAT

#define  P20_REVS    P2_0 = ~P2_0
#define  P21_REVS    P2_1 = ~P2_1
#define  P2_REVS     P2_DAT = ~P2_DAT

//IO输出设置
#define  P00_OUT_EN     P0_OE |= 0X01
#define  P01_OUT_EN     P0_OE |= 0X02
#define  P02_OUT_EN     P0_OE |= 0X04
#define  P03_OUT_EN     P0_OE |= 0X08
#define  P04_OUT_EN     P0_OE |= 0X10
#define  P05_OUT_EN     P0_OE |= 0X20
#define  P06_OUT_EN     P0_OE |= 0X40
#define  P07_OUT_EN     P0_OE |= 0X80
#define  P0_OUT_EN      P0_OE  = 0XFF

#define  P00_OUT_DIS    P0_OE &= 0XFE
#define  P01_OUT_DIS    P0_OE &= 0XFD
#define  P02_OUT_DIS    P0_OE &= 0XFB
#define  P03_OUT_DIS    P0_OE &= 0XF7
#define  P04_OUT_DIS    P0_OE &= 0XEF
#define  P05_OUT_DIS    P0_OE &= 0XDF
#define  P06_OUT_DIS    P0_OE &= 0XBF
#define  P07_OUT_DIS    P0_OE &= 0X7F
#define  P0_OUT_DIS     P0_OE  = 0X00

#define  P10_OUT_EN     P1_OE |= 0X01
#define  P11_OUT_EN     P1_OE |= 0X02
#define  P12_OUT_EN     P1_OE |= 0X04
#define  P13_OUT_EN     P1_OE |= 0X08
#define  P14_OUT_EN     P1_OE |= 0X10
#define  P15_OUT_EN     P1_OE |= 0X20
#define  P16_OUT_EN     P1_OE |= 0X40
#define  P17_OUT_EN     P1_OE |= 0X80
#define  P1_OUT_EN      P1_OE  = 0XFF

#define  P10_OUT_DIS    P1_OE &= 0XFE
#define  P11_OUT_DIS    P1_OE &= 0XFD
#define  P12_OUT_DIS    P1_OE &= 0XFB
#define  P13_OUT_DIS    P1_OE &= 0XF7
#define  P14_OUT_DIS    P1_OE &= 0XEF
#define  P15_OUT_DIS    P1_OE &= 0XDF
#define  P16_OUT_DIS    P1_OE &= 0XBF
#define  P17_OUT_DIS    P1_OE &= 0X7F
#define  P1_OUT_DIS     P1_OE  = 0X00

#define  P20_OUT_EN     P2_OE |= 0X01
#define  P21_OUT_EN     P2_OE |= 0X02
#define  P2_OUT_EN      P2_OE  = 0XFF

#define  P20_OUT_DIS    P2_OE &= 0XFE
#define  P21_OUT_DIS    P2_OE &= 0XFD
#define  P2_OUT_DIS     P2_OE  = 0X00

//IO输入设置
#define  P00_IN_EN      P0_IE |= 0X01;    
#define  P01_IN_EN      P0_IE |= 0X02;  
#define  P02_IN_EN      P0_IE |= 0X04;  
#define  P03_IN_EN      P0_IE |= 0X08;  
#define  P04_IN_EN      P0_IE |= 0X10;  
#define  P05_IN_EN      P0_IE |= 0X20;  
#define  P06_IN_EN      P0_IE |= 0X40;  
#define  P07_IN_EN      P0_IE |= 0X80;  
#define  P0_IN_EN       P0_IE  = 0XFF;  

#define  P00_IN_DIS     P0_IE &= 0XFE;  
#define  P01_IN_DIS     P0_IE &= 0XFD;  
#define  P02_IN_DIS     P0_IE &= 0XFB;  
#define  P03_IN_DIS     P0_IE &= 0XF7;  
#define  P04_IN_DIS     P0_IE &= 0XEF;  
#define  P05_IN_DIS     P0_IE &= 0XDF;  
#define  P06_IN_DIS     P0_IE &= 0XBF;  
#define  P07_IN_DIS     P0_IE &= 0X7F;  
#define  P0_IN_DIS      P0_IE  = 0X00;  

#define  P10_IN_EN      P1_IE |= 0X01;    
#define  P11_IN_EN      P1_IE |= 0X02;  
#define  P12_IN_EN      P1_IE |= 0X04;  
#define  P13_IN_EN      P1_IE |= 0X08;  
#define  P14_IN_EN      P1_IE |= 0X10;  
#define  P15_IN_EN      P1_IE |= 0X20; 
#define  P16_IN_EN      P1_IE |= 0X40;   
#define  P17_IN_EN      P1_IE |= 0X80;   
#define  P1_IN_EN       P1_IE  = 0XFF;  

#define  P10_IN_DIS     P1_IE &= 0XFE;  
#define  P11_IN_DIS     P1_IE &= 0XFD;  
#define  P12_IN_DIS     P1_IE &= 0XFB;  
#define  P13_IN_DIS     P1_IE &= 0XF7;  
#define  P14_IN_DIS     P1_IE &= 0XEF;  
#define  P15_IN_DIS     P1_IE &= 0XDF;  
#define  P16_IN_DIS     P1_IE &= 0XBF;  
#define  P17_IN_DIS     P1_IE &= 0X7F;  
#define  P1_IN_DIS      P1_IE  = 0X00;  

#define  P20_IN_EN      P2_IE |= 0X01;  
#define  P21_IN_EN      P2_IE |= 0X02;  
#define  P2_IN_EN       P2_IE  = 0XFF;  
                                        
#define  P20_IN_DIS     P2_IE &= 0XFE;  
#define  P21_IN_DIS     P2_IE &= 0XFD;  
#define  P2_IN_DIS      P2_IE  = 0X00;  

//上拉设置
#define  P00_PU_EN     P0_PUE |= 0X01
#define  P01_PU_EN     P0_PUE |= 0X02
#define  P02_PU_EN     P0_PUE |= 0X04
#define  P03_PU_EN     P0_PUE |= 0X08
#define  P04_PU_EN     P0_PUE |= 0X10 
#define  P05_PU_EN     P0_PUE |= 0X20 
#define  P06_PU_EN     P0_PUE |= 0X40 
#define  P07_PU_EN     P0_PUE |= 0X80 

#define  P10_PU_EN     P1_PUE |= 0X01
#define  P11_PU_EN     P1_PUE |= 0X02
#define  P12_PU_EN     P1_PUE |= 0X04
#define  P13_PU_EN     P1_PUE |= 0X08
#define  P14_PU_EN     P1_PUE |= 0X10
#define  P15_PU_EN     P1_PUE |= 0X20
#define  P16_PU_EN     P1_PUE |= 0X40
#define  P17_PU_EN     P1_PUE |= 0X80

#define  P20_PU_EN     P2_PUE |= 0X01
#define  P21_PU_EN     P2_PUE |= 0X02
 
#define  P00_PU_DIS    P0_PUE &= 0Xfe
#define  P01_PU_DIS    P0_PUE &= 0Xfd
#define  P02_PU_DIS    P0_PUE &= 0Xfb
#define  P03_PU_DIS    P0_PUE &= 0Xf7
#define  P04_PU_DIS    P0_PUE &= 0Xef
#define  P05_PU_DIS    P0_PUE &= 0Xdf
#define  P06_PU_DIS    P0_PUE &= 0Xbf
#define  P07_PU_DIS    P0_PUE &= 0X7f

#define  P10_PU_DIS    P1_PUE &= 0Xfe
#define  P11_PU_DIS    P1_PUE &= 0Xfd
#define  P12_PU_DIS    P1_PUE &= 0Xfb
#define  P13_PU_DIS    P1_PUE &= 0Xf7
#define  P14_PU_DIS    P1_PUE &= 0Xef
#define  P15_PU_DIS    P1_PUE &= 0Xdf
#define  P16_PU_DIS    P1_PUE &= 0Xbf
#define  P17_PU_DIS    P1_PUE &= 0X7f

#define  P20_PU_DIS    P2_PUE &= 0Xfe
#define  P21_PU_DIS    P2_PUE &= 0Xfd

//下拉设置
#define  P00_PD_EN     P0_PDE |= 0X01;  
#define  P01_PD_EN     P0_PDE |= 0X02; 
#define  P02_PD_EN     P0_PDE |= 0X04; 
#define  P03_PD_EN     P0_PDE |= 0X08; 
#define  P04_PD_EN     P0_PDE |= 0X10; 
#define  P05_PD_EN     P0_PDE |= 0X20; 
#define  P06_PD_EN     P0_PDE |= 0X40; 
#define  P07_PD_EN     P0_PDE |= 0X80; 

#define  P00_PD_DIS    P0_PDE &= 0Xfe; 
#define  P01_PD_DIS    P0_PDE &= 0Xfd; 
#define  P02_PD_DIS    P0_PDE &= 0Xfb; 
#define  P03_PD_DIS    P0_PDE &= 0Xf7; 
#define  P04_PD_DIS    P0_PDE &= 0Xef; 
#define  P05_PD_DIS    P0_PDE &= 0Xdf; 
#define  P06_PD_DIS    P0_PDE &= 0Xbf; 
#define  P07_PD_DIS    P0_PDE &= 0X7f; 

#define  P10_PD_EN     P1_PDE |= 0X01; 
#define  P11_PD_EN     P1_PDE |= 0X02; 
#define  P12_PD_EN     P1_PDE |= 0X04; 
#define  P13_PD_EN     P1_PDE |= 0X08; 
#define  P14_PD_EN     P1_PDE |= 0X10; 
#define  P15_PD_EN     P1_PDE |= 0X20; 
#define  P16_PD_EN     P1_PDE |= 0X40; 
#define  P17_PD_EN     P1_PDE |= 0X80; 
                                       
#define  P10_PD_DIS    P1_PDE &= 0Xfe; 
#define  P11_PD_DIS    P1_PDE &= 0Xfd; 
#define  P12_PD_DIS    P1_PDE &= 0Xfb; 
#define  P13_PD_DIS    P1_PDE &= 0Xf7; 
#define  P14_PD_DIS    P1_PDE &= 0Xef; 
#define  P15_PD_DIS    P1_PDE &= 0Xdf; 
#define  P16_PD_DIS    P1_PDE &= 0Xbf; 
#define  P17_PD_DIS    P1_PDE &= 0X7f; 

#define  P20_PD_EN     P2_PDE |= 0X01; 
#define  P21_PD_EN     P2_PDE |= 0X02; 
                                       
#define  P20_PD_DIS    P2_PDE &= 0Xfe; 
#define  P21_PD_DIS    P2_PDE &= 0Xfd; 

//P0开漏设置
#define  P00_OD_EN     P0_ODE  |= 0x01
#define  P01_OD_EN     P0_ODE  |= 0x02
#define  P02_OD_EN     P0_ODE  |= 0x04
#define  P03_OD_EN     P0_ODE  |= 0x08
#define  P04_OD_EN     P0_ODE  |= 0x10
#define  P05_OD_EN     P0_ODE  |= 0x20
#define  P06_OD_EN     P0_ODE  |= 0x40
#define  P07_OD_EN     P0_ODE  |= 0x80

#define  P00_OD_DIS    P0_ODE  &= 0xfe
#define  P01_OD_DIS    P0_ODE  &= 0xfd
#define  P02_OD_DIS    P0_ODE  &= 0xfb
#define  P03_OD_DIS    P0_ODE  &= 0xf7
#define  P04_OD_DIS    P0_ODE  &= 0xef
#define  P05_OD_DIS    P0_ODE  &= 0xdf
#define  P06_OD_DIS    P0_ODE  &= 0xbf
#define  P07_OD_DIS    P0_ODE  &= 0x7f

//P1开漏设置
#define  P10_OD_EN     P1_ODE  |= 0x01
#define  P11_OD_EN     P1_ODE  |= 0x02
#define  P12_OD_EN     P1_ODE  |= 0x04
#define  P13_OD_EN     P1_ODE  |= 0x08
#define  P14_OD_EN     P1_ODE  |= 0x10
#define  P15_OD_EN     P1_ODE  |= 0x20 
#define  P16_OD_EN     P1_ODE  |= 0x40
#define  P17_OD_EN     P1_ODE  |= 0x80 

#define  P10_OD_DIS    P1_ODE  &= 0xfe
#define  P11_OD_DIS    P1_ODE  &= 0xfd
#define  P12_OD_DIS    P1_ODE  &= 0xfb
#define  P13_OD_DIS    P1_ODE  &= 0xf7
#define  P14_OD_DIS    P1_ODE  &= 0xef
#define  P15_OD_DIS    P1_ODE  &= 0xdf
#define  P16_OD_DIS    P1_ODE  &= 0xbf
#define  P17_OD_DIS    P1_ODE  &= 0x7f

//P2开漏设置
#define  P20_OD_EN     P2_ODE  |= 0x01
#define  P21_OD_EN     P2_ODE  |= 0x02

#define  P20_OD_DIS    P2_ODE  &= 0xfe
#define  P21_OD_DIS    P2_ODE  &= 0xfd

//P0 SMITE SET
#ifndef  MCU_20PIN_F06
#define  P00_SMIT_EN     P0_SMITE  |= 0x01
#define  P01_SMIT_EN     P0_SMITE  |= 0x02
#define  P02_SMIT_EN     P0_SMITE  |= 0x04
#define  P03_SMIT_EN     P0_SMITE  |= 0x08
#define  P04_SMIT_EN     P0_SMITE  |= 0x10
#define  P05_SMIT_EN     P0_SMITE  |= 0x20 

#define  P00_SMIT_DIS    P0_SMITE  &= 0xfe
#define  P01_SMIT_DIS    P0_SMITE  &= 0xfd
#define  P02_SMIT_DIS    P0_SMITE  &= 0xfb
#define  P03_SMIT_DIS    P0_SMITE  &= 0xf7
#define  P04_SMIT_DIS    P0_SMITE  &= 0xef
#define  P05_SMIT_DIS    P0_SMITE  &= 0xdf
#endif
//P1 SMITE SET
#define  P10_SMIT_EN     P1_SMITE  |= 0x01
#define  P11_SMIT_EN     P1_SMITE  |= 0x02
#define  P12_SMIT_EN     P1_SMITE  |= 0x04
#define  P13_SMIT_EN     P1_SMITE  |= 0x08
#define  P14_SMIT_EN     P1_SMITE  |= 0x10
#define  P15_SMIT_EN     P1_SMITE  |= 0x20 
#define  P16_SMIT_EN     P1_SMITE  |= 0x40
#define  P17_SMIT_EN     P1_SMITE  |= 0x80 

#define  P10_SMIT_DIS    P1_SMITE  &= 0xfe
#define  P11_SMIT_DIS    P1_SMITE  &= 0xfd
#define  P12_SMIT_DIS    P1_SMITE  &= 0xfb
#define  P13_SMIT_DIS    P1_SMITE  &= 0xf7
#define  P14_SMIT_DIS    P1_SMITE  &= 0xef
#define  P15_SMIT_DIS    P1_SMITE  &= 0xdf
#define  P16_SMIT_DIS    P1_SMITE  &= 0xbf
#define  P17_SMIT_DIS    P1_SMITE  &= 0x7f

//P2 SMITE SET
#ifndef  MCU_20PIN_F06
#define  P20_SMIT_EN     P2_SMITE  |= 0x01
#define  P21_SMIT_EN     P2_SMITE  |= 0x02
#define  P22_SMIT_EN     P2_SMITE  |= 0x04
#define  P23_SMIT_EN     P2_SMITE  |= 0x08
#define  P24_SMIT_EN     P2_SMITE  |= 0x10
#define  P25_SMIT_EN     P2_SMITE  |= 0x20 
#define  P26_SMIT_EN     P2_SMITE  |= 0x40
#define  P27_SMIT_EN     P2_SMITE  |= 0x80 

#define  P20_SMIT_DIS    P2_SMITE  &= 0xfe
#define  P21_SMIT_DIS    P2_SMITE  &= 0xfd
#define  P22_SMIT_DIS    P2_SMITE  &= 0xfb
#define  P23_SMIT_DIS    P2_SMITE  &= 0xf7
#define  P24_SMIT_DIS    P2_SMITE  &= 0xef
#define  P25_SMIT_DIS    P2_SMITE  &= 0xdf
#define  P26_SMIT_DIS    P2_SMITE  &= 0xbf
#define  P27_SMIT_DIS    P2_SMITE  &= 0x7f
#endif
//P3 SMITE SET
#ifndef  MCU_20PIN_F06
#define  P30_SMIT_EN     P3_SMITE  |= 0x01
#define  P31_SMIT_EN     P3_SMITE  |= 0x02
#define  P32_SMIT_EN     P3_SMITE  |= 0x04
#define  P33_SMIT_EN     P3_SMITE  |= 0x08
#define  P34_SMIT_EN     P3_SMITE  |= 0x10
#define  P35_SMIT_EN     P3_SMITE  |= 0x20 
#define  P36_SMIT_EN     P3_SMITE  |= 0x40
#define  P37_SMIT_EN     P3_SMITE  |= 0x80 

#define  P30_SMIT_DIS    P3_SMITE  &= 0xfe
#define  P31_SMIT_DIS    P3_SMITE  &= 0xfd
#define  P32_SMIT_DIS    P3_SMITE  &= 0xfb
#define  P33_SMIT_DIS    P3_SMITE  &= 0xf7
#define  P34_SMIT_DIS    P3_SMITE  &= 0xef
#define  P35_SMIT_DIS    P3_SMITE  &= 0xdf
#define  P36_SMIT_DIS    P3_SMITE  &= 0xbf
#define  P37_SMIT_DIS    P3_SMITE  &= 0x7f
#endif

//P00~p07 IOH SET
#define  P00_IOH_15MA    P0_IOH_CL &= 0xFC
#define  P00_IOH_2MA     P0_IOH_CL &= 0xFC;P0_IOH_CL |= 0x01
#define  P00_IOH_4MA     P0_IOH_CL &= 0xFC;P0_IOH_CL |= 0x02
#define  P00_IOH_8MA     P0_IOH_CL &= 0xFC;P0_IOH_CL |= 0x03

#define  P01_IOH_15MA    P0_IOH_CL &= 0xF3
#define  P01_IOH_2MA     P0_IOH_CL &= 0xF3;P0_IOH_CL |= 0x04
#define  P01_IOH_4MA     P0_IOH_CL &= 0xF3;P0_IOH_CL |= 0x08
#define  P01_IOH_8MA     P0_IOH_CL &= 0xF3;P0_IOH_CL |= 0x0C

#define  P02_IOH_15MA    P0_IOH_CL &= 0xCF
#define  P02_IOH_2MA     P0_IOH_CL &= 0xCF;P0_IOH_CL |= 0x10
#define  P02_IOH_4MA     P0_IOH_CL &= 0xCF;P0_IOH_CL |= 0x20
#define  P02_IOH_8MA     P0_IOH_CL &= 0xCF;P0_IOH_CL |= 0x30

#define  P03_IOH_15MA    P0_IOH_CL &= 0x3F
#define  P03_IOH_2MA     P0_IOH_CL &= 0x3F;P0_IOH_CL |= 0x40
#define  P03_IOH_4MA     P0_IOH_CL &= 0x3F;P0_IOH_CL |= 0x80
#define  P03_IOH_8MA     P0_IOH_CL &= 0x3F;P0_IOH_CL |= 0xC0

#define  P04_IOH_15MA    P0_IOH_CH &= 0xFC
#define  P04_IOH_2MA     P0_IOH_CH &= 0xFC;P0_IOH_CH |= 0x01
#define  P04_IOH_4MA     P0_IOH_CH &= 0xFC;P0_IOH_CH |= 0x02
#define  P04_IOH_8MA     P0_IOH_CH &= 0xFC;P0_IOH_CH |= 0x03

#define  P05_IOH_15MA    P0_IOH_CH &= 0xF3
#define  P05_IOH_2MA     P0_IOH_CH &= 0xF3;P0_IOH_CH |= 0x04
#define  P05_IOH_4MA     P0_IOH_CH &= 0xF3;P0_IOH_CH |= 0x08
#define  P05_IOH_8MA     P0_IOH_CH &= 0xF3;P0_IOH_CH |= 0x0C

#define  P06_IOH_15MA    P0_IOH_CH &= 0xCF
#define  P06_IOH_2MA     P0_IOH_CH &= 0xCF;P0_IOH_CH |= 0x10
#define  P06_IOH_4MA     P0_IOH_CH &= 0xCF;P0_IOH_CH |= 0x20
#define  P06_IOH_8MA     P0_IOH_CH &= 0xCF;P0_IOH_CH |= 0x30

#define  P07_IOH_15MA    P0_IOH_CH &= 0x3F
#define  P07_IOH_2MA     P0_IOH_CH &= 0x3F;P0_IOH_CH |= 0x40
#define  P07_IOH_4MA     P0_IOH_CH &= 0x3F;P0_IOH_CH |= 0x80
#define  P07_IOH_8MA     P0_IOH_CH &= 0x3F;P0_IOH_CH |= 0xC0

#define  P10_IOL_25MA    P1_IOL_CL &= 0xFC
#define  P10_IOL_80MA    P1_IOL_CL &= 0xFC;P1_IOL_CL |= 0x01

#define  P11_IOL_25MA    P1_IOL_CL &= 0xF3
#define  P11_IOL_80MA    P1_IOL_CL &= 0xF3;P1_IOL_CL |= 0x04

#define  P12_IOL_25MA    P1_IOL_CL &= 0xCF
#define  P12_IOL_80MA    P1_IOL_CL &= 0xCF;P1_IOL_CL |= 0x10

#define  P13_IOL_25MA    P1_IOL_CL &= 0x3F
#define  P13_IOL_80MA    P1_IOL_CL &= 0x3F;P1_IOL_CL |= 0x40

#define  P14_IOL_25MA    P1_IOL_CH &= 0xFC
#define  P14_IOL_80MA    P1_IOL_CH &= 0xFC;P1_IOL_CH |= 0x01

#define  P15_IOL_25MA    P1_IOL_CH &= 0xF3
#define  P15_IOL_80MA    P1_IOL_CH &= 0xF3;P1_IOL_CH |= 0x04

//IO中断设置选择1
#define  P00_POS_INT_EN  IOINT0_S1 &=0xfe; IOINT0_S0 &=0xfe; IOINT0_MD &=0xfe;  IOINT0_IE |= 0x01
#define  P01_POS_INT_EN  IOINT0_S1 &=0xfd; IOINT0_S0 &=0xfd; IOINT0_MD &=0xfd;  IOINT0_IE |= 0x02
#define  P02_POS_INT_EN                    IOINT0_S0 &=0xfb; IOINT0_MD &=0xfb;  IOINT0_IE |= 0x04
#define  P03_POS_INT_EN                    IOINT0_S0 &=0xf7; IOINT0_MD &=0xf7;  IOINT0_IE |= 0x08
#define  P04_POS_INT_EN                    IOINT0_S0 &=0xef; IOINT0_MD &=0xef;  IOINT0_IE |= 0x10
#define  P05_POS_INT_EN                    IOINT0_S0 &=0xdf; IOINT0_MD &=0xdf;  IOINT0_IE |= 0x20
#define  P06_POS_INT_EN                    IOINT0_S0 &=0xbf; IOINT0_MD &=0xbf;  IOINT0_IE |= 0x40
#define  P07_POS_INT_EN                    IOINT0_S0 &=0x7f; IOINT0_MD &=0x7f;  IOINT0_IE |= 0x80

#define  P00_POS_INT_DIS                                                        IOINT0_IE &= 0xfe
#define  P01_POS_INT_DIS                                                        IOINT0_IE &= 0xfd
#define  P02_POS_INT_DIS                                                        IOINT0_IE &= 0xfb
#define  P03_POS_INT_DIS                                                        IOINT0_IE &= 0xf7
#define  P04_POS_INT_DIS                                                        IOINT0_IE &= 0xef
#define  P05_POS_INT_DIS                                                        IOINT0_IE &= 0xdf
#define  P06_POS_INT_DIS                                                        IOINT0_IE &= 0xbf
#define  P07_POS_INT_DIS                                                        IOINT0_IE &= 0x7f

#define  P00_NEG_INT_EN  IOINT0_S1 &=0xfe; IOINT0_S0 &=0xfe; IOINT0_MD |=0x01;  IOINT0_IE |= 0x01
#define  P01_NEG_INT_EN  IOINT0_S1 &=0xfd; IOINT0_S0 &=0xfd; IOINT0_MD |=0x02;  IOINT0_IE |= 0x02
#define  P02_NEG_INT_EN                    IOINT0_S0 &=0xfb; IOINT0_MD |=0x04;  IOINT0_IE |= 0x04
#define  P03_NEG_INT_EN                    IOINT0_S0 &=0xf7; IOINT0_MD |=0x08;  IOINT0_IE |= 0x08
#define  P04_NEG_INT_EN                    IOINT0_S0 &=0xef; IOINT0_MD |=0x10;  IOINT0_IE |= 0x10
#define  P05_NEG_INT_EN                    IOINT0_S0 &=0xdf; IOINT0_MD |=0x20;  IOINT0_IE |= 0x20
#define  P06_NEG_INT_EN                    IOINT0_S0 &=0xbf; IOINT0_MD |=0x40;  IOINT0_IE |= 0x40
#define  P07_NEG_INT_EN                    IOINT0_S0 &=0x7f; IOINT0_MD |=0x80;  IOINT0_IE |= 0x80

#define  P00_NEG_INT_DIS                                                        IOINT0_IE &= 0xfe
#define  P01_NEG_INT_DIS                                                        IOINT0_IE &= 0xfd
#define  P02_NEG_INT_DIS                                                        IOINT0_IE &= 0xfb
#define  P03_NEG_INT_DIS                                                        IOINT0_IE &= 0xf7
#define  P04_NEG_INT_DIS                                                        IOINT0_IE &= 0xef
#define  P05_NEG_INT_DIS                                                        IOINT0_IE &= 0xdf
#define  P06_NEG_INT_DIS                                                        IOINT0_IE &= 0xbf
#define  P07_NEG_INT_DIS                                                        IOINT0_IE &= 0x7f

//IO中断设置选择2
#define  P10_POS_INT_EN  IOINT0_S1 &=0xfe;  IOINT0_S0 |=0x01; IOINT0_MD &=0xfe; IOINT0_IE |= 0x01
#define  P11_POS_INT_EN  IOINT0_S1 &=0xfd;  IOINT0_S0 |=0x02; IOINT0_MD &=0xfd; IOINT0_IE |= 0x02
#define  P12_POS_INT_EN                     IOINT0_S0 |=0x04; IOINT0_MD &=0xfb; IOINT0_IE |= 0x04
#define  P13_POS_INT_EN                     IOINT0_S0 |=0x08; IOINT0_MD &=0xf7; IOINT0_IE |= 0x08
#define  P14_POS_INT_EN                     IOINT0_S0 |=0x10; IOINT0_MD &=0xef; IOINT0_IE |= 0x10
#define  P15_POS_INT_EN                     IOINT0_S0 |=0x20; IOINT0_MD &=0xdf; IOINT0_IE |= 0x20
#define  P16_POS_INT_EN                     IOINT0_S0 |=0x40; IOINT0_MD &=0xbf; IOINT0_IE |= 0x40
#define  P17_POS_INT_EN                     IOINT0_S0 |=0x80; IOINT0_MD &=0x7f; IOINT0_IE |= 0x80

#define  P10_POS_INT_DIS                                                        IOINT0_IE &= 0xfe
#define  P11_POS_INT_DIS                                                        IOINT0_IE &= 0xfd
#define  P12_POS_INT_DIS                                                        IOINT0_IE &= 0xfb
#define  P13_POS_INT_DIS                                                        IOINT0_IE &= 0xf7
#define  P14_POS_INT_DIS                                                        IOINT0_IE &= 0xef
#define  P15_POS_INT_DIS                                                        IOINT0_IE &= 0xdf
#define  P16_POS_INT_DIS                                                        IOINT0_IE &= 0xbf
#define  P17_POS_INT_DIS                                                        IOINT0_IE &= 0x7f

#define  P10_NEG_INT_EN  IOINT0_S1 &=0xfe;  IOINT0_S0 |=0x01; IOINT0_MD |=0x01; IOINT0_IE |= 0x01
#define  P11_NEG_INT_EN  IOINT0_S1 &=0xfd;  IOINT0_S0 |=0x02; IOINT0_MD |=0x02; IOINT0_IE |= 0x02
#define  P12_NEG_INT_EN                     IOINT0_S0 |=0x04; IOINT0_MD |=0x04; IOINT0_IE |= 0x04
#define  P13_NEG_INT_EN                     IOINT0_S0 |=0x08; IOINT0_MD |=0x08; IOINT0_IE |= 0x08
#define  P14_NEG_INT_EN                     IOINT0_S0 |=0x10; IOINT0_MD |=0x10; IOINT0_IE |= 0x10
#define  P15_NEG_INT_EN                     IOINT0_S0 |=0x20; IOINT0_MD |=0x20; IOINT0_IE |= 0x20
#define  P16_NEG_INT_EN                     IOINT0_S0 |=0x40; IOINT0_MD |=0x40; IOINT0_IE |= 0x40
#define  P17_NEG_INT_EN                     IOINT0_S0 |=0x80; IOINT0_MD |=0x80; IOINT0_IE |= 0x80
       
#define  P10_NEG_INT_DIS                                                        IOINT0_IE &= 0xfe
#define  P11_NEG_INT_DIS                                                        IOINT0_IE &= 0xfd
#define  P12_NEG_INT_DIS                                                        IOINT0_IE &= 0xfb
#define  P13_NEG_INT_DIS                                                        IOINT0_IE &= 0xf7
#define  P14_NEG_INT_DIS                                                        IOINT0_IE &= 0xef
#define  P15_NEG_INT_DIS                                                        IOINT0_IE &= 0xdf
#define  P16_NEG_INT_DIS                                                        IOINT0_IE &= 0xbf
#define  P17_NEG_INT_DIS                                                        IOINT0_IE &= 0x7f       
       
//P1 INI
#define  P20_POS_INT_EN   IOINT0_S1 |=0x01;  IOINT0_MD &=0xfe;  IOINT0_IE |= 0x01
#define  P21_POS_INT_EN   IOINT0_S1 |=0x02;  IOINT0_MD &=0xfd;  IOINT0_IE |= 0x02

#define  P20_POS_INT_DIS  IOINT0_S1 &=0xfe;                     IOINT0_IE &= 0xfe
#define  P21_POS_INT_DIS  IOINT0_S1 &=0xfd;                     IOINT0_IE &= 0xfd

#define  P20_NEG_INT_EN   IOINT0_S1 |=0x01;  IOINT0_MD |= 0x01; IOINT0_IE |= 0x01
#define  P21_NEG_INT_EN   IOINT0_S1 |=0x02;  IOINT0_MD |= 0x02; IOINT0_IE |= 0x02

#define  P20_NEG_INT_DIS  IOINT0_S1 &=0xfe;                     IOINT0_IE &= 0xfe
#define  P21_NEG_INT_DIS  IOINT0_S1 &=0xfd;                     IOINT0_IE &= 0xfd

#define  P00_INT_IF_CLR   IOINT00_IF = 0x00  
#define  P01_INT_IF_CLR   IOINT01_IF = 0x00
#define  P02_INT_IF_CLR   IOINT02_IF = 0x00
#define  P03_INT_IF_CLR   IOINT03_IF = 0x00
#define  P04_INT_IF_CLR   IOINT04_IF = 0x00
#define  P05_INT_IF_CLR   IOINT05_IF = 0x00
#define  P06_INT_IF_CLR   IOINT06_IF = 0x00
#define  P07_INT_IF_CLR   IOINT07_IF = 0x00

#define  P10_INT_IF_CLR   IOINT00_IF = 0x00  
#define  P11_INT_IF_CLR   IOINT01_IF = 0x00
#define  P12_INT_IF_CLR   IOINT02_IF = 0x00
#define  P13_INT_IF_CLR   IOINT03_IF = 0x00
#define  P14_INT_IF_CLR   IOINT04_IF = 0x00
#define  P15_INT_IF_CLR   IOINT05_IF = 0x00
#define  P16_INT_IF_CLR   IOINT06_IF = 0x00
#define  P17_INT_IF_CLR   IOINT07_IF = 0x00

#define  P20_INT_IF_CLR   IOINT00_IF = 0x00  
#define  P21_INT_IF_CLR   IOINT01_IF = 0x00

#define  IOINT00_IF_CLR   IOINT00_IF = 0x00  
#define  IOINT01_IF_CLR   IOINT01_IF = 0x00
#define  IOINT02_IF_CLR   IOINT02_IF = 0x00
#define  IOINT03_IF_CLR   IOINT03_IF = 0x00
#define  IOINT04_IF_CLR   IOINT04_IF = 0x00
#define  IOINT05_IF_CLR   IOINT05_IF = 0x00
#define  IOINT06_IF_CLR   IOINT06_IF = 0x00
#define  IOINT07_IF_CLR   IOINT07_IF = 0x00
//中断控制
#define  GIE_EN       GIE = 0X01
#define  INT0_EN      INT0_IE = 0X01
#define  INT1_EN      INT1_IE = 0X01
#define  INT2_EN      INT2_IE = 0X01
#define  INT3_EN      INT3_IE = 0X01
#define  INT4_EN      INT4_IE = 0X01
#define  INT5_EN      INT5_IE = 0X01
#define  INT6_EN      INT6_IE = 0X01

#define  GIE_DIS      GIE = 0x00 
#define  INT0_DIS     INT0_IE = 0X00
#define  INT1_DIS     INT1_IE = 0X00
#define  INT2_DIS     INT2_IE = 0X00
#define  INT3_DIS     INT3_IE = 0X00
#define  INT4_DIS     INT4_IE = 0X00
#define  INT5_DIS     INT5_IE = 0X00
#define  INT6_DIS     INT6_IE = 0X00

#define  INT0_PI_EN   INT0_IP = 0X01
#define  INT1_PI_EN   INT1_IP = 0X01
#define  INT2_PI_EN   INT2_IP = 0X01
#define  INT3_PI_EN   INT3_IP = 0X01
#define  INT4_PI_EN   INT4_IP = 0X01
#define  INT5_PI_EN   INT5_IP = 0X01
#define  INT6_PI_EN   INT6_IP = 0X01

#define  INT0_PI_DIS  INT0_IP = 0X00
#define  INT1_PI_DIS  INT1_IP = 0X00
#define  INT2_PI_DIS  INT2_IP = 0X00
#define  INT3_PI_DIS  INT3_IP = 0X00
#define  INT4_PI_DIS  INT4_IP = 0X00
#define  INT5_PI_DIS  INT5_IP = 0X00
#define  INT6_PI_DIS  INT6_IP = 0X00

#define  INT0_IF_CLR  INT0_IF = 0X00
#define  INT1_IF_CLR  INT1_IF = 0X00
#define  INT2_IF_CLR  INT2_IF = 0X00
#define  INT3_IF_CLR  INT3_IF = 0X00
#define  INT4_IF_CLR  INT4_IF = 0X00
#define  INT5_IF_CLR  INT5_IF = 0X00
#define  INT6_IF_CLR  INT6_IF = 0X00
#define  INT_IF_CLR   INTn_IF = 0X00

#define  INT0_IF_SET  INT0_IF = 0X01
#define  INT1_IF_SET  INT1_IF = 0X01
#define  INT2_IF_SET  INT2_IF = 0X01
#define  INT3_IF_SET  INT3_IF = 0X01
#define  INT4_IF_SET  INT4_IF = 0X01
#define  INT5_IF_SET  INT5_IF = 0X01
#define  INT6_IF_SET  INT6_IF = 0X01

//TMR 中断
#define  TMR0_INT_EN  TMRn_IE |=0X01
#define  TMR1_INT_EN  TMRn_IE |=0X02
#define  TMR2_INT_EN  TMRn_IE |=0X04
#define  TMR3_INT_EN  TMRn_IE |=0X08

#define  TMR0_INT_DIS TMRn_IE &=0Xfe
#define  TMR1_INT_DIS TMRn_IE &=0Xfd
#define  TMR2_INT_DIS TMRn_IE &=0Xfb
#define  TMR3_INT_DIS TMRn_IE &=0Xf7

#define  TMR0_INT_IF_CLR TMR0_IF =0X00
#define  TMR1_INT_IF_CLR TMR1_IF =0X00
#define  TMR2_INT_IF_CLR TMR2_IF =0X00
#define  TMR3_INT_IF_CLR TMR3_IF =0X00

//CAP 中断
#ifndef  MCU_20PIN_F06
#define  CAP0_INT_EN  CAPn_IE |=0X01
#define  CAP1_INT_EN  CAPn_IE |=0X02
#endif
#define  CAP2_INT_EN  CAPn_IE |=0X04

#ifndef  MCU_20PIN_F06
#define  CAP0_INT_DIS CAPn_IE &=0Xfe
#define  CAP1_INT_DIS CAPn_IE &=0Xfd
#endif
#define  CAP2_INT_DIS CAPn_IE &=0Xfb

#ifndef  MCU_20PIN_F06
#define  CAP0_INT_IF_CLR CAP0_IF =0X00
#define  CAP1_INT_IF_CLR CAP1_IF =0X00
#endif
#define  CAP2_INT_IF_CLR CAP2_IF =0X00

//PWM 中断
#define  PWM0_INT_EN  PWM_IE |=0X01
#define  PWM1_INT_EN  PWM_IE |=0X02
#define  PWM2_INT_EN  PWM_IE |=0X04
#define  STP0_INT_EN  PWM_IE |=0X10
#define  STP1_INT_EN  PWM_IE |=0X20
#define  STP2_INT_EN  PWM_IE |=0X40

#define  PWM0_INT_DIS PWM_IE &=0Xfe
#define  PWM1_INT_DIS PWM_IE &=0Xfd
#define  PWM2_INT_DIS PWM_IE &=0Xfb
#define  STP0_INT_DIS PWM_IE &=0Xef
#define  STP1_INT_DIS PWM_IE &=0Xdf
#define  STP2_INT_DIS PWM_IE &=0Xbf

#define  PWM0_INT_IF_CLR PWM0_IF =0X00
#define  PWM1_INT_IF_CLR PWM1_IF =0X00
#define  PWM2_INT_IF_CLR PWM2_IF =0X00
#define  STP0_INT_IF_CLR STP0_IF =0X00
#define  STP1_INT_IF_CLR STP1_IF =0X00
#define  STP2_INT_IF_CLR STP2_IF =0X00

//uart 中断
#define  UART0_RX0_INT_EN  UART_IE |=0X01
#define  UART0_TX0_INT_EN  UART_IE |=0X02

#define  UART0_RX0_INT_DIS UART_IE &=0Xfe
#define  UART0_TX0_INT_DIS UART_IE &=0Xfd

#define  UART0_TX0_IF_CLR  TX0_IF =0x00
#define  UART0_RX0_IF_CLR  RX0_IF =0x00

#ifndef  MCU_20PIN_F06
#define  UART_RX1_INT_EN  UART_IE |=0X04
#define  UART_TX1_INT_EN  UART_IE |=0X08

#define  UART_RX1_INT_DIS UART_IE &=0XfB
#define  UART_TX1_INT_DIS UART_IE &=0Xf7

#define  UART_TX1_IF_CLR  TX1_IF =0x00
#define  UART_RX1_IF_CLR  RX1_IF =0x00
#endif

//IIC 中断
#define  IIC_INT_EN  SERC_IE |=0X10
#define  IIC_INT_DIS SERC_IE &=0Xef

#define  IIC_INT_IF_CLR IIC0_IF =0X00

//SPI 中断
#ifndef  MCU_20PIN_F06
#define  SPI_INT_EN  SPIn_IE |=0X40
#define  SPI_INT_DIS SPIn_IE &=0Xbf

#define  SPI_INT_IF_CLR SPIn_IF =0X00
#endif

//模拟中断
#define  ADC_INT_EN   AN_IE |=0X01
#define  ACP_INT_EN   AN_IE |=0X02
#define  TK_INT_EN    AN_IE |=0X02
#define  LVD_INT_EN   AN_IE |=0X04
#ifndef  MCU_20PIN_F06
#define  LED_INT_EN   AN_IE |=0X10
#define  COM_INT_EN   AN_IE |=0X20
#endif
#define  KEY_INT_EN   AN_IE |=0X80

#define  ADC_INT_DIS   AN_IE &=0Xfe
#define  ACP_INT_DIS   AN_IE &=0Xfd
#define  TK_INT_DIS    AN_IE &=0Xfd
#define  LVD_INT_DIS   AN_IE &=0Xfb
#ifndef  MCU_20PIN_F06
#define  LED_INT_DIS   AN_IE &=0Xef
#define  COM_INT_DIS   AN_IE &=0Xdf
#endif
#define  KEY_INT_DIS   AN_IE &=0X7f

#define  ADC_INT_IF_CLR ADC_IF =0X00 // ; ADC_C0 &= 0x7f
#define  ACP_INT_IF_CLR ACP_IF =0X00
#define  TK_INT_IF_CLR  TK_IF =0X00
#define  LVD_INT_IF_CLR LVD_IF =0X00
#ifndef  MCU_20PIN_F06
#define  LED_INT_IF_CLR LED_IF =0X00
#define  COM_INT_IF_CLR COM_IF =0X00
#endif
#define  KEY_INT_IF_CLR KEY_IF =0X00

//TMR0
#define  TMR0_PST_1    TMR0_C0 &= 0xf0 
#define  TMR0_PST_2    TMR0_C0 &= 0xf0;  TMR0_C0 |= 0x01
#define  TMR0_PST_3    TMR0_C0 &= 0xf0;  TMR0_C0 |= 0x02
#define  TMR0_PST_4    TMR0_C0 &= 0xf0;  TMR0_C0 |= 0x03
#define  TMR0_PST_5    TMR0_C0 &= 0xf0;  TMR0_C0 |= 0x04
#define  TMR0_PST_6    TMR0_C0 &= 0xf0;  TMR0_C0 |= 0x05
#define  TMR0_PST_7    TMR0_C0 &= 0xf0;  TMR0_C0 |= 0x06
#define  TMR0_PST_8    TMR0_C0 &= 0xf0;  TMR0_C0 |= 0x07
#define  TMR0_PST_9    TMR0_C0 &= 0xf0;  TMR0_C0 |= 0x08
#define  TMR0_PST_10   TMR0_C0 &= 0xf0;  TMR0_C0 |= 0x09
#define  TMR0_PST_11   TMR0_C0 &= 0xf0;  TMR0_C0 |= 0x0a
#define  TMR0_PST_12   TMR0_C0 &= 0xf0;  TMR0_C0 |= 0x0b
#define  TMR0_PST_13   TMR0_C0 &= 0xf0;  TMR0_C0 |= 0x0c
#define  TMR0_PST_14   TMR0_C0 &= 0xf0;  TMR0_C0 |= 0x0d
#define  TMR0_PST_15   TMR0_C0 &= 0xf0;  TMR0_C0 |= 0x0e
#define  TMR0_PST_16   TMR0_C0 &= 0xf0;  TMR0_C0 |= 0x0f

#define  TMR0_SYSCLK   TMR0_C0 &= 0xcf

#define  TMR0_DIV8_EN  TMR0_C0 |= 0x40  
#define  TMR0_DIV8_DIS TMR0_C0 &= 0xbf

#define  TMR0_EN       TMR0_C0 |= 0x80
#define  TMR0_DIS      TMR0_C0 &= 0x7f
#define  TMR0_CLR      TMR0  = 0X00;

//TMR1
#define  TMR1_PST_1    TMR1_C0 &= 0xf0 
#define  TMR1_PST_2    TMR1_C0 &= 0xf0;  TMR1_C0 |= 0x01
#define  TMR1_PST_3    TMR1_C0 &= 0xf0;  TMR1_C0 |= 0x02
#define  TMR1_PST_4    TMR1_C0 &= 0xf0;  TMR1_C0 |= 0x03
#define  TMR1_PST_5    TMR1_C0 &= 0xf0;  TMR1_C0 |= 0x04
#define  TMR1_PST_6    TMR1_C0 &= 0xf0;  TMR1_C0 |= 0x05
#define  TMR1_PST_7    TMR1_C0 &= 0xf0;  TMR1_C0 |= 0x06
#define  TMR1_PST_8    TMR1_C0 &= 0xf0;  TMR1_C0 |= 0x07
#define  TMR1_PST_9    TMR1_C0 &= 0xf0;  TMR1_C0 |= 0x08
#define  TMR1_PST_10   TMR1_C0 &= 0xf0;  TMR1_C0 |= 0x09
#define  TMR1_PST_11   TMR1_C0 &= 0xf0;  TMR1_C0 |= 0x0a
#define  TMR1_PST_12   TMR1_C0 &= 0xf0;  TMR1_C0 |= 0x0b
#define  TMR1_PST_13   TMR1_C0 &= 0xf0;  TMR1_C0 |= 0x0c
#define  TMR1_PST_14   TMR1_C0 &= 0xf0;  TMR1_C0 |= 0x0d
#define  TMR1_PST_15   TMR1_C0 &= 0xf0;  TMR1_C0 |= 0x0e
#define  TMR1_PST_16   TMR1_C0 &= 0xf0;  TMR1_C0 |= 0x0f

#define  TMR1_SYSCLK   TMR1_C0 &= 0xcf

#define  TMR1_LINK_EN  TMR1_C0 |= 0x20
#define  TMR1_LINK_DIS TMR1_C0 &= 0xDf

#define  TMR1_DIV8_EN  TMR1_C0 |= 0x40  
#define  TMR1_DIV8_DIS TMR1_C0 &= 0xbf

#define  TMR1_EN       TMR1_C0 |= 0x80  
#define  TMR1_DIS      TMR1_C0 &= 0x7f
#define  TMR1_CLR      TMR1  = 0X00;

//TMR2
#define  TMR2_PST_1    TMR2_C0 &= 0xf0 
#define  TMR2_PST_2    TMR2_C0 &= 0xf0;  TMR2_C0 |= 0x01
#define  TMR2_PST_3    TMR2_C0 &= 0xf0;  TMR2_C0 |= 0x02
#define  TMR2_PST_4    TMR2_C0 &= 0xf0;  TMR2_C0 |= 0x03
#define  TMR2_PST_5    TMR2_C0 &= 0xf0;  TMR2_C0 |= 0x04
#define  TMR2_PST_6    TMR2_C0 &= 0xf0;  TMR2_C0 |= 0x05
#define  TMR2_PST_7    TMR2_C0 &= 0xf0;  TMR2_C0 |= 0x06
#define  TMR2_PST_8    TMR2_C0 &= 0xf0;  TMR2_C0 |= 0x07
#define  TMR2_PST_9    TMR2_C0 &= 0xf0;  TMR2_C0 |= 0x08
#define  TMR2_PST_10   TMR2_C0 &= 0xf0;  TMR2_C0 |= 0x09
#define  TMR2_PST_11   TMR2_C0 &= 0xf0;  TMR2_C0 |= 0x0a
#define  TMR2_PST_12   TMR2_C0 &= 0xf0;  TMR2_C0 |= 0x0b
#define  TMR2_PST_13   TMR2_C0 &= 0xf0;  TMR2_C0 |= 0x0c
#define  TMR2_PST_14   TMR2_C0 &= 0xf0;  TMR2_C0 |= 0x0d
#define  TMR2_PST_15   TMR2_C0 &= 0xf0;  TMR2_C0 |= 0x0e
#define  TMR2_PST_16   TMR2_C0 &= 0xf0;  TMR2_C0 |= 0x0f

#define  TMR2_SYSCLK   TMR2_C0 &= 0xcf
#define  TMR2_T2IN     TMR2_C0 &= 0xcf;  TMR2_C0 |= 0x10
#define  TMR2_LRC10MS  TMR2_C0 &= 0xcf;  TMR2_C0 |= 0x20
#define  TMR2_XOSC     TMR2_C0 &= 0xcf;  TMR2_C0 |= 0x30

#define  TMR2_DIV8_EN  TMR2_C0 |= 0x40  
#define  TMR2_DIV8_DIS TMR2_C0 &= 0xbf

#define  TMR2_EN       TMR2_C0 |= 0x80
#define  TMR2_DIS      TMR2_C0 &= 0x7f

#define  TMR2_CLR      TMR2 = 0X00;

//TMR3
#define  TMR3_PST_1    TMR3_C0 &= 0xf0 
#define  TMR3_PST_2    TMR3_C0 &= 0xf0;  TMR3_C0 |= 0x01
#define  TMR3_PST_3    TMR3_C0 &= 0xf0;  TMR3_C0 |= 0x02
#define  TMR3_PST_4    TMR3_C0 &= 0xf0;  TMR3_C0 |= 0x03
#define  TMR3_PST_5    TMR3_C0 &= 0xf0;  TMR3_C0 |= 0x04
#define  TMR3_PST_6    TMR3_C0 &= 0xf0;  TMR3_C0 |= 0x05
#define  TMR3_PST_7    TMR3_C0 &= 0xf0;  TMR3_C0 |= 0x06
#define  TMR3_PST_8    TMR3_C0 &= 0xf0;  TMR3_C0 |= 0x07
#define  TMR3_PST_9    TMR3_C0 &= 0xf0;  TMR3_C0 |= 0x08
#define  TMR3_PST_10   TMR3_C0 &= 0xf0;  TMR3_C0 |= 0x09
#define  TMR3_PST_11   TMR3_C0 &= 0xf0;  TMR3_C0 |= 0x0a
#define  TMR3_PST_12   TMR3_C0 &= 0xf0;  TMR3_C0 |= 0x0b
#define  TMR3_PST_13   TMR3_C0 &= 0xf0;  TMR3_C0 |= 0x0c
#define  TMR3_PST_14   TMR3_C0 &= 0xf0;  TMR3_C0 |= 0x0d
#define  TMR3_PST_15   TMR3_C0 &= 0xf0;  TMR3_C0 |= 0x0e
#define  TMR3_PST_16   TMR3_C0 &= 0xf0;  TMR3_C0 |= 0x0f

#define  TMR3_SYSCLK   TMR3_C0 &= 0xcf
#define  TMR3_T3IN     TMR3_C0 &= 0xcf;  TMR3_C0 |= 0x10
#define  TMR3_HRC      TMR3_C0 &= 0xcf;  TMR3_C0 |= 0x20
#define  TMR3_XOSC     TMR3_C0 &= 0xcf;  TMR3_C0 |= 0x30

#define  TMR3_DIV8_EN  TMR3_C0 |= 0x40  
#define  TMR3_DIV8_DIS TMR3_C0 &= 0xbf

#define  TMR3_EN       TMR3_C0 |= 0x80  
#define  TMR3_DIS      TMR3_C0 &= 0x7f

#define  TMR3_GE_L_EN  TMR3_C1 = 0X10
#define  TMR3_GE_H_EN  TMR3_C1 = 0X30

#define  TMR3_GE_H_DIS TMR3_C1 = 0X00
#define  TMR3_GE_L_DIS TMR3_C1 = 0X00

#define  TMR3_CLR      TMR3L = 0X00;     TMR3H = 0X00

//CAP0
#ifndef  MCU_20PIN_F06
#define  CAP0_MD_DIS   CAP0_C &= 0Xfc
#define  CAP0_ADD_MD   CAP0_C &= 0Xfc;    CAP0_C |= 0X02
#define  CAP0_CLR_MD   CAP0_C |= 0X03

#define  CAP0_TMR0_S   CAP0_C &= 0Xf3
#define  CAP0_TMR1_S   CAP0_C &= 0Xf3;    CAP0_C |= 0X04
#define  CAP0_TMR2_S   CAP0_C &= 0Xf3;    CAP0_C |= 0X08
#define  CAP0_TMR3_S   CAP0_C |= 0X0c

#define  CAP0_CAP_1    CAP0_C &= 0Xcf
#define  CAP0_CAP_4    CAP0_C &= 0Xcf;    CAP0_C |= 0X10 
#define  CAP0_CAP_8    CAP0_C &= 0Xcf;    CAP0_C |= 0X20
#define  CAP0_CAP_16   CAP0_C |= 0X30

#define  CAP0_CAP_NONE CAP0_C &= 0X3f
#define  CAP0_CAP_POS  CAP0_C &= 0X3f;    CAP0_C |= 0X40 
#define  CAP0_CAP_NEG  CAP0_C &= 0X3f;    CAP0_C |= 0X80
#define  CAP0_CAP_EDGE CAP0_C |= 0Xc0
#endif
//CAP1
#ifndef  MCU_20PIN_F06
#define  CAP1_MD_DIS   CAP1_C &= 0Xfc
#define  CAP1_ADD_MD   CAP1_C &= 0Xfc;    CAP1_C |= 0X02
#define  CAP1_CLR_MD   CAP1_C |= 0X03

#define  CAP1_TMR0_S   CAP1_C &= 0Xf3
#define  CAP1_TMR1_S   CAP1_C &= 0Xf3;    CAP1_C |= 0X04
#define  CAP1_TMR2_S   CAP1_C &= 0Xf3;    CAP1_C |= 0X08
#define  CAP1_TMR3_S   CAP1_C |= 0X0c

#define  CAP1_CAP_1    CAP1_C &= 0Xcf
#define  CAP1_CAP_4    CAP1_C &= 0Xcf;    CAP1_C |= 0X10 
#define  CAP1_CAP_8    CAP1_C &= 0Xcf;    CAP1_C |= 0X20
#define  CAP1_CAP_16   CAP1_C |= 0X30

#define  CAP1_CAP_NONE CAP1_C &= 0X3f
#define  CAP1_CAP_POS  CAP1_C &= 0X3f;    CAP1_C |= 0X40 
#define  CAP1_CAP_NEG  CAP1_C &= 0X3f;    CAP1_C |= 0X80
#define  CAP1_CAP_EDGE CAP1_C |= 0Xc0
#endif
//CAP2
#define  CAP2_MD_DIS   CAP2_C &= 0Xfc
#define  CAP2_ADD_MD   CAP2_C &= 0Xfc;    CAP2_C |= 0X02
#define  CAP2_CLR_MD   CAP2_C |= 0X03

#define  CAP2_TMR3_S   CAP2_C &= 0Xf3

#define  CAP2_CAP_1    CAP2_C &= 0Xcf
#define  CAP2_CAP_4    CAP2_C &= 0Xcf;    CAP2_C |= 0X10 
#define  CAP2_CAP_8    CAP2_C &= 0Xcf;    CAP2_C |= 0X20
#define  CAP2_CAP_16   CAP2_C |= 0X30

#define  CAP2_CAP_NONE CAP2_C &= 0X3f
#define  CAP2_CAP_POS  CAP2_C &= 0X3f;    CAP2_C |= 0X40 
#define  CAP2_CAP_NEG  CAP2_C &= 0X3f;    CAP2_C |= 0X80
#define  CAP2_CAP_EDGE CAP2_C |= 0Xc0

//PWM0
#define  PWM0_MD_DIS   PWM0_C0 &= 0Xfc
#define  PWM0_MD_EN    PWM0_C0 &= 0Xfc;    PWM0_C0 |= 0X01 

#define  PWM0_TMR3_S   PWM0_C0 &= 0Xf3
#define  PWM0_TMR0_S   PWM0_C0 &= 0Xf3;    PWM0_C0 |= 0X04

#define  PWM0_EDGE_MD  PWM0_C0 &= 0Xcf
#define  PWM0_SINE_MD  PWM0_C0 &= 0Xcf;    PWM0_C0 |= 0X10

#define  PWM0_STP_DIS  PWM0_C0 &= 0X3f
#define  PWM0_STP_LV   PWM0_C0 &= 0X3f;    PWM0_C0 |= 0x40
#define  PWM0_STP_CMP  PWM0_C0 &= 0X3f;    PWM0_C0 |= 0x80
#define  PWM0_STP_SOFT PWM0_C0 |= 0xc0

#define  PWM0_CH0_H_L  PWM0_C1 &= 0xfe
#define  PWM0_CH0_L_H  PWM0_C1 |= 0x01  

#define  PWM0_CH1_H_L  PWM0_C1 &= 0xfd 
#define  PWM0_CH1_L_H  PWM0_C1 |= 0x02  

#define  PWM0_CH0_T_L  PWM0_C1 &= 0Xfb  
#define  PWM0_CH0_T_H  PWM0_C1 |= 0X04    

#define  PWM0_CH1_T_L  PWM0_C1 &= 0Xf7  
#define  PWM0_CH1_T_H  PWM0_C1 |= 0X08 

//PWM1
#define  PWM1_MD_DIS   PWM1_C0 &= 0Xfc
#define  PWM1_MD_EN    PWM1_C0 &= 0Xfc;    PWM1_C0 |= 0X01 

#define  PWM1_TMR3_S   PWM1_C0 &= 0Xf3
#define  PWM1_TMR0_S   PWM1_C0 &= 0Xf3;    PWM1_C0 |= 0X04

#define  PWM1_EDGE_MD  PWM1_C0 &= 0Xcf
#define  PWM1_SINE_MD  PWM1_C0 &= 0Xcf;    PWM1_C0 |= 0X10

#define  PWM1_STP_DIS  PWM1_C0 &= 0X3f
#define  PWM1_STP_LV   PWM1_C0 &= 0X3f;    PWM1_C0 |= 0x40
#define  PWM1_STP_CMP  PWM1_C0 &= 0X3f;    PWM1_C0 |= 0x80
#define  PWM1_STP_SOFT PWM1_C0 |= 0xc0

#define  PWM1_STP_DIS     PWM1_C0 &= 0X3f
#define  PWM1_STP_LV      PWM1_C0 &= 0X3f; PWM1_C0 |= 0x40
#define  PWM1_STP_CMP_LV  PWM1_C0 &= 0X3f; PWM1_C0 |= 0x80
#define  PWM1_STP_SOFT    PWM1_C0 |= 0xc0


#define  PWM1_CH0_H_L  PWM1_C1 &= 0xfe
#define  PWM1_CH0_L_H  PWM1_C1 |= 0x01  

#define  PWM1_CH1_H_L  PWM1_C1 &= 0xfd 
#define  PWM1_CH1_L_H  PWM1_C1 |= 0x02  

#define  PWM1_CH0_T_L  PWM1_C1 &= 0Xfb  
#define  PWM1_CH0_T_H  PWM1_C1 |= 0X04    

#define  PWM1_CH1_T_L  PWM1_C1 &= 0Xf7  
#define  PWM1_CH1_T_H  PWM1_C1 |= 0X08 

//PWM2
#define  PWM2_MD_DIS   PWM2_C0 &= 0Xfc
#define  PWM2_MD_EN    PWM2_C0 &= 0Xfc;    PWM2_C0 |= 0X01 

#define  PWM2_TMR3_S   PWM2_C0 &= 0Xf3
#define  PWM2_TMR0_S   PWM2_C0 &= 0Xf3;    PWM2_C0 |= 0X04

#define  PWM2_EDGE_MD  PWM2_C0 &= 0Xcf
#define  PWM2_SINE_MD  PWM2_C0 &= 0Xcf;    PWM2_C0 |= 0X10

#define  PWM2_STP_DIS     PWM2_C0 &= 0X3f
#define  PWM2_STP_LV      PWM2_C0 &= 0X3f; PWM2_C0 |= 0x40
#define  PWM2_STP_CMP     PWM2_C0 &= 0X3f; PWM2_C0 |= 0x80
#define  PWM2_STP_SOFT    PWM2_C0 |= 0xc0

#define  PWM2_CH0_H_L  PWM2_C1 &= 0xfe
#define  PWM2_CH0_L_H  PWM2_C1 |= 0x01  

#define  PWM2_CH1_H_L  PWM2_C1 &= 0xfd 
#define  PWM2_CH1_L_H  PWM2_C1 |= 0x02  

#define  PWM2_CH0_T_L  PWM2_C1 &= 0Xfb  
#define  PWM2_CH0_T_H  PWM2_C1 |= 0X04    

#define  PWM2_CH1_T_L  PWM2_C1 &= 0Xf7  
#define  PWM2_CH1_T_H  PWM2_C1 |= 0X08 

//SPI
#ifndef  MCU_20PIN_F06
#define  SPI_CLK_DIV2         SPI0_C0 &= 0XF8
#define  SPI_CLK_DIV4         SPI0_C0 &= 0XF8;SPI0_C0 |= 0X01
#define  SPI_CLK_DIV8         SPI0_C0 &= 0XF8;SPI0_C0 |= 0X02
#define  SPI_CLK_DIV16        SPI0_C0 &= 0XF8;SPI0_C0 |= 0X03
#define  SPI_CLK_DIV32        SPI0_C0 &= 0XF8;SPI0_C0 |= 0X04
#define  SPI_CLK_DIV64        SPI0_C0 &= 0XF8;SPI0_C0 |= 0X05
#define  SPI_CLK_DIV128       SPI0_C0 &= 0XF8;SPI0_C0 |= 0X06

#define  SPI_DIR_MSB         SPI0_C0 &= 0XF7
#define  SPI_DIR_LSB         SPI0_C0 |= 0X08

#define  SPI_CHPA_F          SPI0_C0 &= 0XEF
#define  SPI_CHPA_S          SPI0_C0 |= 0X10

#define  SPI_CHOL_L          SPI0_C0 &= 0XDF
#define  SPI_CHOL_H          SPI0_C0 |= 0X20

#define  SPI_SSD_EN          SPI0_C0 &= 0XBF
#define  SPI_SSD_DIS         SPI0_C0 |= 0X40

#define  SPI_SSC_SSPAD       SPI0_C0 &= 0X7F
#define  SPI_SSC_SOFT        SPI0_C0 |= 0X80

#define  SPI_EN              SPI0_C1 |= 0X80
#define  SPI_DIS             SPI0_C1 &= 0XEF

#define  SPI_M              SPI0_C1 &= 0XBF
#define  SPI_S              SPI0_C1 |= 0X4F

#define  SPI_WOL_CLR        SPI0_C1 &= 0XFD
#define  SPI_RSSP_CLR       SPI0_C1 &= 0XFE
#endif
//iic
#define   IIC_FLT_1         IIC0_C0 &= 0X0F          
#define   IIC_FLT_2         IIC0_C0 &= 0X0F;     IIC0_C0 |= 0X10          
#define   IIC_FLT_3         IIC0_C0 &= 0X0F;     IIC0_C0 |= 0X20          
#define   IIC_FLT_4         IIC0_C0 &= 0X0F;     IIC0_C0 |= 0X30          
#define   IIC_FLT_5         IIC0_C0 &= 0X0F;     IIC0_C0 |= 0X40          
#define   IIC_FLT_6         IIC0_C0 &= 0X0F;     IIC0_C0 |= 0X50          
#define   IIC_FLT_7         IIC0_C0 &= 0X0F;     IIC0_C0 |= 0X60          
#define   IIC_FLT_8         IIC0_C0 &= 0X0F;     IIC0_C0 |= 0X70          
#define   IIC_FLT_9         IIC0_C0 &= 0X0F;     IIC0_C0 |= 0X80          
#define   IIC_FLT_10        IIC0_C0 &= 0X0F;     IIC0_C0 |= 0X90          
#define   IIC_FLT_11        IIC0_C0 &= 0X0F;     IIC0_C0 |= 0Xa0          
#define   IIC_FLT_12        IIC0_C0 &= 0X0F;     IIC0_C0 |= 0Xb0          
#define   IIC_FLT_13        IIC0_C0 &= 0X0F;     IIC0_C0 |= 0Xc0          
#define   IIC_FLT_14        IIC0_C0 &= 0X0F;     IIC0_C0 |= 0Xd0          
#define   IIC_FLT_15        IIC0_C0 &= 0X0F;     IIC0_C0 |= 0Xe0          
#define   IIC_FLT_16        IIC0_C0 &= 0X0F;     IIC0_C0 |= 0Xf0          

#define   IIC_SSINT_EN      IIC0_C0 &= 0xf7     //start stop 产生中断
#define   IIC_SSINT_DIS     IIC0_C0 |= 0x08     //start stop 不产生中断

#define   IIC_WAIT_EN       IIC0_C0 |= 0x04
#define   IIC_WAIT_DIS      IIC0_C0 &= 0xFB

#define   IIC_DIS           IIC0_C0 &= 0xfE
#define   IIC_EN            IIC0_C0 |= 0x01
#define   IIC_M_MD          IIC0_C0 &= 0xfD    
#define   IIC_S_MD          IIC0_C0 |= 0x02

#define   IIC_START         IIC_C1 |= 0X04;     while((IIC_C1&0x04)==0x04){}
#define   IIC_STOP          IIC_C1 |= 0X08;     while((IIC_C1&0x08)==0x08){}

#define   IIC_ACK_TG        IIC0_C1 &= 0XFE
#define   IIC_NACK_TG       IIC0_C1 |= 0X01

#define   IIC_WAIT_CLR      IIC0_C1 |= 0X02

//UART0 TX
#define  UART0_TX_DIS       UART0_TXC = 0X00
#define  UART0_TX8_1S       UART0_TXC = 0X02
#define  UART0_TX8_2S       UART0_TXC = 0X0a

#define  UART0_TX9_1S_ODD   UART0_TXC = 0X06
#define  UART0_TX9_2S_ODD   UART0_TXC = 0X0e

#define  UART0_TX9_1S_EVEN  UART0_TXC = 0X16
#define  UART0_TX9_2S_EVEN  UART0_TXC = 0X1e

#define  UART0_TX9_1S_D0    UART0_TXC = 0X26
#define  UART0_TX9_2S_D0    UART0_TXC = 0X2e

#define  UART0_TX9_1S_D1    UART0_TXC = 0X26
#define  UART0_TX9_2S_D1    UART0_TXC = 0X2e

//UART0 RX
#define  UART0_RX_DIS       UART0_RXC = 0X00

#define  UART0_RX8          UART0_RXC = 0X01
#define  UART0_RX9_D        UART0_RXC = 0X02
#define  UART0_RX9_ODD      UART0_RXC = 0X03
#define  UART0_RX9_EVEN     UART0_RXC = 0X0b

//UART1 TX
#ifndef  MCU_20PIN_F06
#define  UART1_TX_DIS       UART1_TXC = 0X00
#define  UART1_TX8_1S       UART1_TXC = 0X02
#define  UART1_TX8_2S       UART1_TXC = 0X0a

#define  UART1_TX9_1S_ODD   UART1_TXC = 0X06
#define  UART1_TX9_2S_ODD   UART1_TXC = 0X0e

#define  UART1_TX9_1S_EVEN  UART1_TXC = 0X16
#define  UART1_TX9_2S_EVEN  UART1_TXC = 0X1e

#define  UART1_TX9_1S_D0    UART1_TXC = 0X26
#define  UART1_TX9_2S_D0    UART1_TXC = 0X2e

#define  UART1_TX9_1S_D1    UART1_TXC = 0X26
#define  UART1_TX9_2S_D1    UART1_TXC = 0X2e
#endif
//UART RX
#ifndef  MCU_20PIN_F06
#define  UART1_RX_DIS       UART1_RXC = 0X00

#define  UART1_RX8          UART1_RXC = 0X01
#define  UART1_RX9_D        UART1_RXC = 0X02
#define  UART1_RX9_ODD      UART1_RXC = 0X03
#define  UART1_RX9_EVEN     UART1_RXC = 0X0b  
#endif

//ADC
#define  ADC_EN           ADC_C0 |= 0x80 
#define  ADC_DIS          ADC_C0 &= 0x7f  
#define  ADC_TG           ADC_C0 |= 0x40
#define  ADC_SOFT_TG      ADC_C0 |= 0x40

#define  ADC_WAIT         while(ADC_IF==0){CLR_WDT;}

#define  ADC_P10_AN0      ADC_C0 &= 0Xe0
#define  ADC_P07_AN1      ADC_C0 &= 0Xe0; ADC_C0 |= 0X01 
#define  ADC_P06_AN2      ADC_C0 &= 0Xe0; ADC_C0 |= 0X02 
#define  ADC_P05_AN3      ADC_C0 &= 0Xe0; ADC_C0 |= 0X03 
#define  ADC_P04_AN4      ADC_C0 &= 0Xe0; ADC_C0 |= 0X04 
#define  ADC_P03_AN5      ADC_C0 &= 0Xe0; ADC_C0 |= 0X05 
#define  ADC_P01_AN6      ADC_C0 &= 0Xe0; ADC_C0 |= 0X06 
#define  ADC_P00_AN7      ADC_C0 &= 0Xe0; ADC_C0 |= 0X07 
#define  ADC_P21_AN8      ADC_C0 &= 0Xe0; ADC_C0 |= 0X08 
#define  ADC_P17_AN9      ADC_C0 &= 0Xe0; ADC_C0 |= 0X09 
#define  ADC_P16_AN10     ADC_C0 &= 0Xe0; ADC_C0 |= 0X0A 
#define  ADC_P15_AN11     ADC_C0 &= 0Xe0; ADC_C0 |= 0X0B 
#define  ADC_P14_AN12     ADC_C0 &= 0Xe0; ADC_C0 |= 0X0c 
#define  ADC_P13_AN13     ADC_C0 &= 0Xe0; ADC_C0 |= 0X0d 
#define  ADC_P12_AN14     ADC_C0 &= 0Xe0; ADC_C0 |= 0X0e 
#define  ADC_P20_AN15     ADC_C0 &= 0Xe0; ADC_C0 |= 0X0f 
#define  ADC_P11_AN16     ADC_C0 &= 0Xe0; ADC_C0 |= 0X10 
#define  ADC_VDD_DIV4     ADC_C0 &= 0Xe0; ADC_C0 |= 0X11 
#define  ADC_CH_DIS       ADC_C0 |= 0X1F 
#define  ADC_VDD_DIV4_OP  ADC_C0 |= 0x03; ADC_C2 |= 0X07

#define  ADC_VREF_DIS     ADC_C1 &= 0x0F   
#define  ADC_RVDD_AVG1    ADC_C1 &= 0x0F;   ADC_C1 |= 0X20; ADC_C2 = 0X0B
#define  ADC_RVDD_AVG2    ADC_C1 &= 0x0F;   ADC_C1 |= 0X20; ADC_C2 = 0X1B
#define  ADC_RVDD_AVG4    ADC_C1 &= 0x0F;   ADC_C1 |= 0X20; ADC_C2 = 0X2B
#define  ADC_RVDD_AVG8    ADC_C1 &= 0x0F;   ADC_C1 |= 0X20; ADC_C2 = 0X3B

#define  ADC_RADVP_AVG1   ADC_C1 &= 0x0F;   ADC_C1 |= 0X10; ADC_C2 = 0X0B
#define  ADC_RADVP_AVG2   ADC_C1 &= 0x0F;   ADC_C1 |= 0X10; ADC_C2 = 0X1B
#define  ADC_RADVP_AVG4   ADC_C1 &= 0x0F;   ADC_C1 |= 0X10; ADC_C2 = 0X2B
#define  ADC_RADVP_AVG8   ADC_C1 &= 0x0F;   ADC_C1 |= 0X10; ADC_C2 = 0X3B

#define  ADC_RVREF25_AVG1 ADC_C1 &= 0x0F;   ADC_C1 |= 0X80; ADC_C2 = 0X0B; VREF_C = 0XEB
#define  ADC_RVREF25_AVG2 ADC_C1 &= 0x0F;   ADC_C1 |= 0X80; ADC_C2 = 0X1B; VREF_C = 0XEB
#define  ADC_RVREF25_AVG4 ADC_C1 &= 0x0F;   ADC_C1 |= 0X80; ADC_C2 = 0X2B; VREF_C = 0XEB
#define  ADC_RVREF25_AVG8 ADC_C1 &= 0x0F;   ADC_C1 |= 0X80; ADC_C2 = 0X3B; VREF_C = 0XEB

#define  ADC_RVREF2048_AVG1 ADC_C1 &= 0x0F;   ADC_C1 |= 0X90; ADC_C2 = 0X0B; VREF_C = 0XEB
#define  ADC_RVREF2048_AVG2 ADC_C1 &= 0x0F;   ADC_C1 |= 0X90; ADC_C2 = 0X1B; VREF_C = 0XEB
#define  ADC_RVREF2048_AVG4 ADC_C1 &= 0x0F;   ADC_C1 |= 0X90; ADC_C2 = 0X2B; VREF_C = 0XEB
#define  ADC_RVREF2048_AVG8 ADC_C1 &= 0x0F;   ADC_C1 |= 0X90; ADC_C2 = 0X3B; VREF_C = 0XEB

#define  ADC_RVREF1024_AVG1  ADC_C1 &= 0x0F;   ADC_C1 |= 0XA0; ADC_C2 = 0X0B;VREF_C = 0XEB
#define  ADC_RVREF1024_AVG2  ADC_C1 &= 0x0F;   ADC_C1 |= 0XA0; ADC_C2 = 0X1B;VREF_C = 0XEB
#define  ADC_RVREF1024_AVG4  ADC_C1 &= 0x0F;   ADC_C1 |= 0XA0; ADC_C2 = 0X2B;VREF_C = 0XEB
#define  ADC_RVREF1024_AVG8  ADC_C1 &= 0x0F;   ADC_C1 |= 0XA0; ADC_C2 = 0X3B;VREF_C = 0XEB

#define  ADC_RVREF15_AVG1  ADC_C1 &= 0x0F;   ADC_C1 |= 0XC0; ADC_C2 = 0X0B;VREF_C = 0XEB
#define  ADC_RVREF15_AVG2  ADC_C1 &= 0x0F;   ADC_C1 |= 0XC0; ADC_C2 = 0X1B;VREF_C = 0XEB
#define  ADC_RVREF15_AVG4  ADC_C1 &= 0x0F;   ADC_C1 |= 0XC0; ADC_C2 = 0X2B;VREF_C = 0XEB
#define  ADC_RVREF15_AVG8  ADC_C1 &= 0x0F;   ADC_C1 |= 0XC0; ADC_C2 = 0X3B;VREF_C = 0XEB

#define  ADC_RVREF12_AVG1  ADC_C1 &= 0x0F;   ADC_C1 |= 0XD0; ADC_C2 = 0X0B;VREF_C = 0XEB
#define  ADC_RVREF12_AVG2  ADC_C1 &= 0x0F;   ADC_C1 |= 0XD0; ADC_C2 = 0X1B;VREF_C = 0XEB
#define  ADC_RVREF12_AVG4  ADC_C1 &= 0x0F;   ADC_C1 |= 0XD0; ADC_C2 = 0X2B;VREF_C = 0XEB
#define  ADC_RVREF12_AVG8  ADC_C1 &= 0x0F;   ADC_C1 |= 0XD0; ADC_C2 = 0X3B;VREF_C = 0XEB

#define  ADC_RVREF05_AVG1  ADC_C1 &= 0x0F;   ADC_C1 |= 0XE0; ADC_C2 = 0X0B;VREF_C = 0XEB
#define  ADC_RVREF05_AVG2  ADC_C1 &= 0x0F;   ADC_C1 |= 0XE0; ADC_C2 = 0X1B;VREF_C = 0XEB
#define  ADC_RVREF05_AVG4  ADC_C1 &= 0x0F;   ADC_C1 |= 0XE0; ADC_C2 = 0X2B;VREF_C = 0XEB
#define  ADC_RVREF05_AVG8  ADC_C1 &= 0x0F;   ADC_C1 |= 0XE0; ADC_C2 = 0X3B;VREF_C = 0XEB
  
#define  ADC_RVREF02_AVG1  ADC_C1 &= 0x0F;   ADC_C1 |= 0XF0; ADC_C2 = 0X0B;VREF_C = 0XEB
#define  ADC_RVREF02_AVG2  ADC_C1 &= 0x0F;   ADC_C1 |= 0XF0; ADC_C2 = 0X1B;VREF_C = 0XEB
#define  ADC_RVREF02_AVG4  ADC_C1 &= 0x0F;   ADC_C1 |= 0XF0; ADC_C2 = 0X2B;VREF_C = 0XEB
#define  ADC_RVREF02_AVG8  ADC_C1 &= 0x0F;   ADC_C1 |= 0XF0; ADC_C2 = 0X3B;VREF_C = 0XEB
  
//VREF
#define  VREF_EN     VREF_C = 0XEB
#define  VREF_DIS    VREF_C = 0X00

#define  LVD_EN      LVD_C0 |= 0X80
#define  LVD_DIS     LVD_C0 &= 0X7f

#define  LVD_IM_H    LVD_C0 |= 0X40
#define  LVD_IM_L    LVD_C0 &= 0XBf

#define  LVD_FLT_EN  LVD_C0 |= 0X20
#define  LVD_FLT_DIS LVD_C0 &= 0Xdf

#define  LVD_CLK_LRC   LVD_C0 |= 0X10
#define  LVD_CLK_SYS   LVD_C0 &= 0Xef

#define  LVD_VDD_1P8  LVD_C0 &= 0XF0
#define  LVD_VDD_2P2  LVD_C0 &= 0XF0;LVD_C0 |= 0X01
#define  LVD_VDD_2P6  LVD_C0 &= 0XF0;LVD_C0 |= 0X02
#define  LVD_VDD_3P0  LVD_C0 &= 0XF0;LVD_C0 |= 0X03
#define  LVD_VDD_3P4  LVD_C0 &= 0XF0;LVD_C0 |= 0X04
#define  LVD_VDD_3P8  LVD_C0 &= 0XF0;LVD_C0 |= 0X05
#define  LVD_VDD_4P2  LVD_C0 &= 0XF0;LVD_C0 |= 0X06
#define  LVD_VDD_4P6  LVD_C0 &= 0XF0;LVD_C0 |= 0X07

#define  LVD_LVD_IN_0P5 LVD_C0 |= 0X08
#define  LVD_LVD_IN_VDD LVD_C0 &= 0XF7


#define  ACP_EN   	ACP_C0 |= 0xE0
#define  ACP_DIS   	ACP_C0 &= 0x1F

#define  ACP_INV_EN   ACP_C0 |= 0X10
#define  ACP_INV_DIS  ACP_C0 &= 0XEF

#define  ACP_FLT_1  ACP_C1 &= 0X0F
#define  ACP_FLT_3  ACP_C1 &= 0X0F; ACP_C1 |= 0X20
#define  ACP_FLT_5  ACP_C1 &= 0X0F; ACP_C1 |= 0X40
#define  ACP_FLT_7  ACP_C1 &= 0X0F; ACP_C1 |= 0X60
#define  ACP_FLT_9  ACP_C1 &= 0X0F; ACP_C1 |= 0X80

#define  ACP_CMP_02 ACP_C1 &= 0xf0
#define  ACP_CMP_06 ACP_C1 &= 0xf0; ACP_C1 |= 0x01
#define  ACP_CMP_14 ACP_C1 &= 0xf0; ACP_C1 |= 0x02
#define  ACP_CMP_15 ACP_C1 &= 0xf0; ACP_C1 |= 0x03
#define  ACP_CMP_20 ACP_C1 &= 0xf0; ACP_C1 |= 0x04
#define  ACP_CMP_21 ACP_C1 &= 0xf0; ACP_C1 |= 0x05
#define  ACP_CMP_22 ACP_C1 &= 0xf0; ACP_C1 |= 0x06
#define  ACP_CMP_24 ACP_C1 &= 0xf0; ACP_C1 |= 0x07

#define  ACP_CKS_HRC     ACP_C2 = 0X02
#define  ACP_CKS_lRC     ACP_C2 = 0X01
#define  ACP_CKS_SYS_CLK ACP_C2 = 0X00

#define  ACP_PS_P20      ACP_C0 &= 0XFB
#define  ACP_PS_P07      ACP_C0 |= 0X04

#define  ACP_NS_VREF     ACP_C0 &= 0XFD
#define  ACP_NS_P10      ACP_C0 |= 0X02
#endif
