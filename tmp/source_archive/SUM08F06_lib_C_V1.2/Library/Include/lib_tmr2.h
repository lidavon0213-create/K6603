/*********************************************************
*Copyright (C)
*作  者:
*版  本:	V1.00
*备  注:    
**********************************************************/

#ifndef __TMR2_H__
#define __TMR2_H__

#include "Inc_mcu.h"

void TMR2_WR(unsigned char tmrn);
void TMR2_CY_WR(unsigned char tmrn_cyc);
unsigned char TMR2_RD(void);
unsigned char TMR2_CY_RD(void);

#endif
