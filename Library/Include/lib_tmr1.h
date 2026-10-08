#ifndef __TMR1_H__
#define __TMR1_H__

#include "Inc_mcu.h"

void TMR1_WR(unsigned char tmrn);
void TMR1_CY_WR(unsigned char tmrn_cyc);
unsigned char TMR1_RD(void);
unsigned char TMR1_CY_RD(void);

#endif
