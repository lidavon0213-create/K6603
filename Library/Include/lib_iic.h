/*********************************************************
*Copyright (C), 
*作  者:
*版  本:	V1.00
*备  注:    
**********************************************************/
#ifndef __IIC0_H__
#define __IIC0_H__

#include "Inc_mcu.h"

void  IIC_BRR_WR(unsigned char brr);
void  IIC_S_ADDR_WR(unsigned char addr);
void  IIC_DATA_WR(unsigned char wr_data);
void   IIC_M_ADDR_WR(unsigned char addr,unsigned char w_r);
unsigned char IIC_STA_RD(void);
unsigned char IIC_DATA_RD(void);
void  IIC_START_TG(void);
void  IIC_STOP_TG(void);

#endif
