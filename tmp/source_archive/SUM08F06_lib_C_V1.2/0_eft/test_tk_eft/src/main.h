/*********************************************************
*Copyright (C)
*文件名:	main.h
*作  者:
*版  本:	V1.00
*日  期:
*描  述:	Main File
*备  注:    
**********************************************************/
#ifndef   __MAIN_H__
#define   __MAIN_H__
#include "Inc_mcu.h"
#include "lib_tk.h"
//#include "lib_tmr2.h"
#include "lib_tmr3.h"


/* 编译开关 */
#define	clr_WDT		    WDT_OP=0x5a;
#define BUZ   P2_1
//=========================================================================================================
/* 通讯函数 */
void UARTInit(void);		//UART串口初始化

/* 函数声明 */
void TMRInit(void);		//TMR初始化
void TKInit(void);		//TK初始化
void Delayus(uint time);	//延时
void Delayms(uint q);
void WDT_init(void);
void SLEEP_mode(void);
void IICInit(void);
#endif
