/*********************************************************
*Copyright (C)
*作  者:
*版  本:	V1.00
*备  注:    
**********************************************************/

#ifndef __TMR3_H__
#define __TMR3_H__

#include "Inc_mcu.h"

void TMR3_WR(unsigned int tmrn);
void TMR3_CY_WR(unsigned int tmrn_cyc);
unsigned int TMR3_RD(void);
unsigned int TMR3_CY_RD(void);

#endif
