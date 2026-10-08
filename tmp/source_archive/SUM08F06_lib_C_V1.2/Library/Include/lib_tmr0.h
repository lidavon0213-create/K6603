/*********************************************************
*Copyright (C)
*作  者:
*版  本:	V1.00
*备  注:    
**********************************************************/

#ifndef __TMR0_H__
#define __TMR0_H__

#include "Inc_mcu.h"

void TMR0_WR(unsigned char tmrn);
void TMR0_CY_WR(unsigned char tmrn_cyc);
unsigned char TMR0_RD(void);
unsigned char TMR0_CY_RD(void);

#endif
