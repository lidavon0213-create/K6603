/*********************************************************
*Copyright (C),
*作  者:
*版  本:	V1.00
*备  注:    
**********************************************************/
#ifndef __IAP_H__
#define __IAP_H__

#include "Inc_mcu.h"

#ifndef IAP_DATA
//iap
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

#define  D_page  0x8200

#define  D_CHECKSUMH  0x8016
#define  D_CHECKSUMD  0x8017
#define  D_CHECKSUMM  0x8018
#define  D_CHECKSUML  0x8019

#define  D_UIDH  0x801D
#define  D_UIDD  0x801C
#define  D_UIDM  0x801B
#define  D_UIDL  0x801A

#define  D_SNH   0x802F
#define  D_SND   0x802E
#define  D_SNM   0x802D
#define  D_SNL   0x802C
#endif

unsigned char IAP_UNLOCK(void);
unsigned char IAP_LOCK(void);

//unsigned char  IAP_ERASE(uint addr);
unsigned char  IAP_PROG_PAGE0 (unsigned int addr, unsigned char  din);
unsigned char  IAP_PROG_PAGE1 (unsigned int addr, unsigned char  din);
unsigned char  IAP_PROG_PAGE2 (unsigned int addr, unsigned char  din);
unsigned char  IAP_PROG_PAGE3 (unsigned int addr, unsigned char  din);
unsigned char  IAP_PROG_PAGE4 (unsigned int addr, unsigned char  din);
unsigned char  IAP_PROG_PAGE5 (unsigned int addr, unsigned char  din);
unsigned char  IAP_PROG_PAGE6 (unsigned int addr, unsigned char  din);
unsigned char  IAP_PROG_PAGE7 (unsigned int addr, unsigned char  din);
unsigned char  IAP_PROG_PAGE8 (unsigned int addr, unsigned char  din);
unsigned char  IAP_PROG_PAGE9 (unsigned int addr, unsigned char  din);
unsigned char  IAP_PROG_PAGE10(unsigned int addr, unsigned char  din);
unsigned char  IAP_PROG_PAGE11(unsigned int addr, unsigned char  din);
unsigned char  IAP_PROG_PAGE12(unsigned int addr, unsigned char  din);
unsigned char  IAP_PROG_PAGE13(unsigned int addr, unsigned char  din);
unsigned char  IAP_PROG_PAGE14(unsigned int addr, unsigned char  din);
unsigned char  IAP_PROG_PAGE15(unsigned int addr, unsigned char  din);
unsigned char  IAP_PROG_EE(unsigned int addr, unsigned char din);

unsigned char IAP_DATA_RD(unsigned int addr);
unsigned long ReadUID(void);
unsigned long ReadSN(void);
#endif
