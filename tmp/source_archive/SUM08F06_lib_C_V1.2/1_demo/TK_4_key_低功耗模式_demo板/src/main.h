/*********************************************************
*Copyright (C
*文件名:	main.h
*作  者:	
*版  本:	V1.00
*日  期:	
*描  述:	主程序头文件
*备  注:    
**********************************************************/
#include "Inc_mcu.h"

/* 函数声明 */
void delay_1ms(uint q);
void TKInit(void);
void Delayus(uint q);
void TK_hm_tg (void);
void TMR2Init(void);
void WDT_init(void);
void SLEEP_mode(void);
void Sys_ini(void);
void Port_ini(void);
void Uart_ini(void);
void Uart_Printf(void);
void LP_wakeup_flt(void);