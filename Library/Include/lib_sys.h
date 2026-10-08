/*********************************************************
*Copyright (C), 2016-2027, SUMSEMI
*作  者:	
*版  本:	V1.00
*备  注:    
**********************************************************/

#ifndef __SYSCLK_H__
#define __SYSCLK_H__

#include "user.h"


#define  HRC_16M_SEL    HRC_16M_OP()
#define  HRC_XOSC_SEL   HRC_XOSC_OP()
#define  LRC_16K_SEL    LRC_16K_OP()


void HRC_16M_OP(void);
void HRC_XOSC_OP(void);
void LRC_16K_OP(void);

#endif
