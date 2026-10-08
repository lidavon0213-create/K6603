/*********************************************************
*Copyright (C)
*文件名:
*作  者:
*版  本:	V1.00
*日  期:
**********************************************************/

#include "lib_iap.h"

#define IAP_DATA
/*********************************************************
函数名:	IAP_UNLOCK
描  述:	flash 操作解锁
输入值:
输出值: 无
返回值: 8位值，输出1表示成功，输出0表示失败
**********************************************************/
unsigned char IAP_UNLOCK(void)
{
	unsigned char  pass;
	pass = 0;
	IAP_PR = 0xac;
	if(IAP_PR == 0X1)
	{
		pass = 1;
	}
	else
	{
		pass = 0;
	}
	return  pass;
}

/*********************************************************
函数名:	IAP_LOCK
描  述:	flash 操作锁定
输入值:
输出值: 无
返回值: 8位值，输出1表示成功，输出0表示失败
**********************************************************/
unsigned char IAP_LOCK(void)
{
	unsigned char  pass;
	pass = 0;
	IAP_PR = 0x53;
	if(IAP_PR == 0X0)
	{
		pass = 1;
	}
	else
	{
		pass = 0;
	}
	return  pass;
}

/*********************************************************
函数名:	IAP_PROG_PAGE0
描  述:	flash 编程 0x0000~0x01ff
输入值: 编程地址16位，编程数据8位
输出值: 无
返回值: 8位值，输出1表示成功，输出0表示失败
**********************************************************/
unsigned char IAP_PROG_PAGE0(unsigned int addr, unsigned char din)
{
	unsigned char  PROG_tmp_data;
	unsigned char pass;
	pass = 0;

	IAP_AS = 0XA5;

	IAP_AL = addr;
	IAP_AH = addr>>8;
	IAP_D = din;
	if((IAP_AH&0xfe) != 0x00)
	{
		return  0;
	}
	IAP_C0 = 0X01;
	IAP_C1 = 0X34;
	IAP_C0 = 0X00;

	IAP_AL = addr;
	IAP_AH = addr>>8;
	IAP_D = din;
	if((IAP_AH&0xfe) != 0x00)
	{
		return  0;
	}
	IAP_C0 = 0X01;
	IAP_C1 = 0X34;
	IAP_C0 = 0X00;
	PROG_tmp_data = *((unsigned char code *)(addr));
	if(PROG_tmp_data == din)
	{
		return  1;
	}
	else
	{
		return  0;
	}
}

/*********************************************************
函数名:	IAP_PROG_PAGE1
描  述:	flash 编程 0x0200~0x03ff
输入值: 编程地址16位，编程数据8位
输出值: 无
返回值: 8位值，输出1表示成功，输出0表示失败
**********************************************************/
unsigned char IAP_PROG_PAGE1(unsigned int addr, unsigned char din)
{
	unsigned char  PROG_tmp_data;
	unsigned char pass;
	pass = 0;
	IAP_AS = 0XA5;
	IAP_AL = addr;
	IAP_AH = addr>>8;
	IAP_D = din;
	if((IAP_AH&0xfe) != 0x02)
	{
		return  0;
	}
	IAP_C0 = 0X01;
	IAP_C1 = 0X34;
	IAP_C0 = 0X00;

	IAP_AL = addr;
	IAP_AH = addr>>8;
	IAP_D = din;
	if((IAP_AH&0xfe) != 0x02)
	{
		return  0;
	}
	IAP_C0 = 0X01;
	IAP_C1 = 0X34;
	IAP_C0 = 0X00;
	PROG_tmp_data = *((unsigned char code *)(addr));
	if(PROG_tmp_data == din)
	{
		return  1;
	}
	else
	{
		return  0;
	}
}

/*********************************************************
函数名:	IAP_PROG_PAGE2
描  述:	flash 编程 0x0400~0x05ff
输入值: 编程地址16位，编程数据8位
输出值: 无
返回值: 8位值，输出1表示成功，输出0表示失败
**********************************************************/
unsigned char IAP_PROG_PAGE2(unsigned int addr, unsigned char din)
{
	unsigned char  PROG_tmp_data;
	unsigned char pass;
	pass = 0;

	IAP_AS = 0XA5;

	IAP_AL = addr;
	IAP_AH = addr>>8;
	IAP_D = din;
	if((IAP_AH&0xfe) != 0x04)
	{
		return  0;
	}
	IAP_C0 = 0X01;
	IAP_C1 = 0X34;
	IAP_C0 = 0X00;

	IAP_AL = addr;
	IAP_AH = addr>>8;
	IAP_D = din;
	if((IAP_AH&0xfe) != 0x04)
	{
		return  0;
	}
	IAP_C0 = 0X01;
	IAP_C1 = 0X34;
	IAP_C0 = 0X00;
	PROG_tmp_data = *((unsigned char code *)(addr));
	if(PROG_tmp_data == din)
	{
		return  1;
	}
	else
	{
		return  0;
	}
}

/*********************************************************
函数名:	IAP_PROG_PAGE3
描  述:	flash 编程 0x0600~0x07ff
输入值: 编程地址16位，编程数据8位
输出值: 无
返回值: 8位值，输出1表示成功，输出0表示失败
**********************************************************/
unsigned char IAP_PROG_PAGE3(unsigned int addr, unsigned char din)
{
	unsigned char  PROG_tmp_data;
	unsigned char pass;
	pass = 0;

	IAP_AS = 0XA5;

	IAP_AL = addr;
	IAP_AH = addr>>8;
	IAP_D = din;
	if((IAP_AH&0xfe) != 0x06)
	{
		return  0;
	}
	IAP_C0 = 0X01;
	IAP_C1 = 0X34;
	IAP_C0 = 0X00;

	IAP_AL = addr;
	IAP_AH = addr>>8;
	IAP_D = din;
	if((IAP_AH&0xfe) != 0x06)
	{
		return  0;
	}
	IAP_C0 = 0X01;
	IAP_C1 = 0X34;
	IAP_C0 = 0X00;
	PROG_tmp_data = *((unsigned char code *)(addr));
	if(PROG_tmp_data == din)
	{
		return  1;
	}
	else
	{
		return  0;
	}
}

/*********************************************************
函数名:	IAP_PROG_PAGE4
描  述:	flash 编程 0x0800~0x09ff
输入值: 编程地址16位，编程数据8位
输出值: 无
返回值: 8位值，输出1表示成功，输出0表示失败
**********************************************************/
unsigned char IAP_PROG_PAGE4(unsigned int addr, unsigned char din)
{
	unsigned char  PROG_tmp_data;
	unsigned char pass;
	pass = 0;

	IAP_AS = 0XA5;

	IAP_AL = addr;
	IAP_AH = addr>>8;
	IAP_D = din;
	if((IAP_AH&0xfe) != 0x08)
	{
		return  0;
	}
	IAP_C0 = 0X01;
	IAP_C1 = 0X34;
	IAP_C0 = 0X00;

	IAP_AL = addr;
	IAP_AH = addr>>8;
	IAP_D = din;
	if((IAP_AH&0xfe) != 0x08)
	{
		return  0;
	}
	IAP_C0 = 0X01;
	IAP_C1 = 0X34;
	IAP_C0 = 0X00;
	PROG_tmp_data = *((unsigned char code *)(addr));
	if(PROG_tmp_data == din)
	{
		return  1;
	}
	else
	{
		return  0;
	}
}

/*********************************************************
函数名:	IAP_PROG_PAGE5
描  述:	flash 编程 0x0a00~0x0bff
输入值: 编程地址16位，编程数据8位
输出值: 无
返回值: 8位值，输出1表示成功，输出0表示失败
**********************************************************/
unsigned char IAP_PROG_PAGE5(unsigned int addr, unsigned char din)
{
	unsigned char  PROG_tmp_data;
	unsigned char pass;
	pass = 0;

	IAP_AS = 0XA5;

	IAP_AL = addr;
	IAP_AH = addr>>8;
	IAP_D = din;
	if((IAP_AH&0xfe) != 0x0a)
	{
		return  0;
	}
	IAP_C0 = 0X01;
	IAP_C1 = 0X34;
	IAP_C0 = 0X00;

	IAP_AL = addr;
	IAP_AH = addr>>8;
	IAP_D = din;
	if((IAP_AH&0xfe) != 0x0a)
	{
		return  0;
	}
	IAP_C0 = 0X01;
	IAP_C1 = 0X34;
	IAP_C0 = 0X00;
	PROG_tmp_data = *((unsigned char code *)(addr));
	if(PROG_tmp_data == din)
	{
		return  1;
	}
	else
	{
		return  0;
	}
}

/*********************************************************
函数名:	IAP_PROG_PAGE6
描  述:	flash 编程 0x0c00~0x0dff
输入值: 编程地址16位，编程数据8位
输出值: 无
返回值: 8位值，输出1表示成功，输出0表示失败
**********************************************************/
unsigned char IAP_PROG_PAGE6(unsigned int addr, unsigned char din)
{
	unsigned char  PROG_tmp_data;
	unsigned char pass;
	pass = 0;

	IAP_AS = 0XA5;

	IAP_AL = addr;
	IAP_AH = addr>>8;
	IAP_D = din;
	if((IAP_AH&0xfe) != 0x0c)
	{
		return  0;
	}
	IAP_C0 = 0X01;
	IAP_C1 = 0X34;
	IAP_C0 = 0X00;

	IAP_AL = addr;
	IAP_AH = addr>>8;
	IAP_D = din;
	if((IAP_AH&0xfe) != 0x0c)
	{
		return  0;
	}
	IAP_C0 = 0X01;
	IAP_C1 = 0X34;
	IAP_C0 = 0X00;
	PROG_tmp_data = *((unsigned char code *)(addr));
	if(PROG_tmp_data == din)
	{
		return  1;
	}
	else
	{
		return  0;
	}
}
/*********************************************************
函数名:	IAP_PROG_PAGE7
描  述:	flash 编程 0x0e00~0x0fff
输入值: 编程地址16位，编程数据8位
输出值: 无
返回值: 8位值，输出1表示成功，输出0表示失败
**********************************************************/
unsigned char IAP_PROG_PAGE7(unsigned int addr, unsigned char din)
{
	unsigned char  PROG_tmp_data;
	unsigned char pass;
	pass = 0;

	IAP_AS = 0XA5;

	IAP_AL = addr;
	IAP_AH = addr>>8;
	IAP_D = din;
	if((IAP_AH&0xfe) != 0x0e)
	{
		return  0;
	}
	IAP_C0 = 0X01;
	IAP_C1 = 0X34;
	IAP_C0 = 0X00;

	IAP_AL = addr;
	IAP_AH = addr>>8;
	IAP_D = din;
	if((IAP_AH&0xfe) != 0x0e)
	{
		return  0;
	}
	IAP_C0 = 0X01;
	IAP_C1 = 0X34;
	IAP_C0 = 0X00;
	PROG_tmp_data = *((unsigned char code *)(addr));
	if(PROG_tmp_data == din)
	{
		return  1;
	}
	else
	{
		return  0;
	}
}
/*********************************************************
函数名:	IAP_PROG_PAGE8
描  述:	flash 编程 0x1000~0x11ff
输入值: 编程地址16位，编程数据8位
输出值: 无
返回值: 8位值，输出1表示成功，输出0表示失败
**********************************************************/
unsigned char IAP_PROG_PAGE8(unsigned int addr, unsigned char din)
{
	unsigned char  PROG_tmp_data;
	unsigned char pass;
	pass = 0;

	IAP_AS = 0XA5;

	IAP_AL = addr;
	IAP_AH = addr>>8;
	IAP_D = din;
	if((IAP_AH&0xfe) != 0x10)
	{
		return  0;
	}
	IAP_C0 = 0X01;
	IAP_C1 = 0X34;
	IAP_C0 = 0X00;

	IAP_AL = addr;
	IAP_AH = addr>>8;
	IAP_D = din;
	if((IAP_AH&0xfe) != 0x10)
	{
		return  0;
	}
	IAP_C0 = 0X01;
	IAP_C1 = 0X34;
	IAP_C0 = 0X00;
	PROG_tmp_data = *((unsigned char code *)(addr));
	if(PROG_tmp_data == din)
	{
		return  1;
	}
	else
	{
		return  0;
	}
}
/*********************************************************
函数名:	IAP_PROG_PAGE9
描  述:	flash 编程 0x1200~0x13ff
输入值: 编程地址16位，编程数据8位
输出值: 无
返回值: 8位值，输出1表示成功，输出0表示失败
**********************************************************/
unsigned char IAP_PROG_PAGE9(unsigned int addr, unsigned char din)
{
	unsigned char  PROG_tmp_data;
	unsigned char pass;
	pass = 0;

	IAP_AS = 0XA5;

	IAP_AL = addr;
	IAP_AH = addr>>8;
	IAP_D = din;
	if((IAP_AH&0xfe) != 0x12)
	{
		return  0;
	}
	IAP_C0 = 0X01;
	IAP_C1 = 0X34;
	IAP_C0 = 0X00;

	IAP_AL = addr;
	IAP_AH = addr>>8;
	IAP_D = din;
	if((IAP_AH&0xfe) != 0x12)
	{
		return  0;
	}
	IAP_C0 = 0X01;
	IAP_C1 = 0X34;
	IAP_C0 = 0X00;
	PROG_tmp_data = *((unsigned char code *)(addr));
	if(PROG_tmp_data == din)
	{
		return  1;
	}
	else
	{
		return  0;
	}
}
/*********************************************************
函数名:	IAP_PROG_PAGE10
描  述:	flash 编程 0x1400~0x15ff
输入值: 编程地址16位，编程数据8位
输出值: 无
返回值: 8位值，输出1表示成功，输出0表示失败
**********************************************************/
unsigned char IAP_PROG_PAGE10(unsigned int addr, unsigned char din)
{
	unsigned char  PROG_tmp_data;
	unsigned char pass;
	pass = 0;

	IAP_AS = 0XA5;

	IAP_AL = addr;
	IAP_AH = addr>>8;
	IAP_D = din;
	if((IAP_AH&0xfe) != 0x14)
	{
		return  0;
	}
	IAP_C0 = 0X01;
	IAP_C1 = 0X34;
	IAP_C0 = 0X00;

	IAP_AL = addr;
	IAP_AH = addr>>8;
	IAP_D = din;
	if((IAP_AH&0xfe) != 0x14)
	{
		return  0;
	}
	IAP_C0 = 0X01;
	IAP_C1 = 0X34;
	IAP_C0 = 0X00;
	PROG_tmp_data = *((unsigned char code *)(addr));
	if(PROG_tmp_data == din)
	{
		return  1;
	}
	else
	{
		return  0;
	}
}
/*********************************************************
函数名:	IAP_PROG_PAGE11
描  述:	flash 编程 0x1600~0x17ff
输入值: 编程地址16位，编程数据8位
输出值: 无
返回值: 8位值，输出1表示成功，输出0表示失败
**********************************************************/
unsigned char IAP_PROG_PAGE11(unsigned int addr, unsigned char din)
{
	unsigned char  PROG_tmp_data;
	unsigned char pass;
	pass = 0;

	IAP_AS = 0XA5;

	IAP_AL = addr;
	IAP_AH = addr>>8;
	IAP_D = din;
	if((IAP_AH&0xfe) != 0x16)
	{
		return  0;
	}
	IAP_C0 = 0X01;
	IAP_C1 = 0X34;
	IAP_C0 = 0X00;

	IAP_AL = addr;
	IAP_AH = addr>>8;
	IAP_D = din;
	if((IAP_AH&0xfe) != 0x16)
	{
		return  0;
	}
	IAP_C0 = 0X01;
	IAP_C1 = 0X34;
	IAP_C0 = 0X00;
	PROG_tmp_data = *((unsigned char code *)(addr));
	if(PROG_tmp_data == din)
	{
		return  1;
	}
	else
	{
		return  0;
	}
}
/*********************************************************
函数名:	IAP_PROG_PAGE12
描  述:	flash 编程 0x1800~0x19ff
输入值: 编程地址16位，编程数据8位
输出值: 无
返回值: 8位值，输出1表示成功，输出0表示失败
**********************************************************/
unsigned char IAP_PROG_PAGE12(unsigned int addr, unsigned char din)
{
	unsigned char  PROG_tmp_data;
	unsigned char pass;
	pass = 0;

	IAP_AS = 0XA5;

	IAP_AL = addr;
	IAP_AH = addr>>8;
	IAP_D = din;
	if((IAP_AH&0xfe) != 0x18)
	{
		return  0;
	}
	IAP_C0 = 0X01;
	IAP_C1 = 0X34;
	IAP_C0 = 0X00;

	IAP_AL = addr;
	IAP_AH = addr>>8;
	IAP_D = din;
	if((IAP_AH&0xfe) != 0x18)
	{
		return  0;
	}
	IAP_C0 = 0X01;
	IAP_C1 = 0X34;
	IAP_C0 = 0X00;
	PROG_tmp_data = *((unsigned char code *)(addr));
	if(PROG_tmp_data == din)
	{
		return  1;
	}
	else
	{
		return  0;
	}
}

/*********************************************************
函数名:	IAP_PROG_PAGE13
描  述:	flash 编程 0x1a00~0x1bff
输入值: 编程地址16位，编程数据8位
输出值: 无
返回值: 8位值，输出1表示成功，输出0表示失败
**********************************************************/
unsigned char IAP_PROG_PAGE13(unsigned int addr, unsigned char din)
{
	unsigned char  PROG_tmp_data;
	unsigned char pass;
	pass = 0;

	IAP_AS = 0XA5;

	IAP_AL = addr;
	IAP_AH = addr>>8;
	IAP_D = din;
	if((IAP_AH&0xfe) != 0x1a)
	{
		return  0;
	}
	IAP_C0 = 0X01;
	IAP_C1 = 0X34;
	IAP_C0 = 0X00;

	IAP_AL = addr;
	IAP_AH = addr>>8;
	IAP_D = din;
	if((IAP_AH&0xfe) != 0x1a)
	{
		return  0;
	}
	IAP_C0 = 0X01;
	IAP_C1 = 0X34;
	IAP_C0 = 0X00;
	PROG_tmp_data = *((unsigned char code *)(addr));
	if(PROG_tmp_data == din)
	{
		return  1;
	}
	else
	{
		return  0;
	}
}
/*********************************************************
函数名:	IAP_PROG_PAGE14
描  述:	flash 编程 0x1c00~0x1dff
输入值: 编程地址16位，编程数据8位
输出值: 无
返回值: 8位值，输出1表示成功，输出0表示失败
**********************************************************/
unsigned char IAP_PROG_PAGE14(unsigned int addr, unsigned char din)
{
	unsigned char  PROG_tmp_data;
	unsigned char pass;
	pass = 0;

	IAP_AS = 0XA5;

	IAP_AL = addr;
	IAP_AH = addr>>8;
	IAP_D = din;
	if((IAP_AH&0xfe) != 0x1c)
	{
		return  0;
	}
	IAP_C0 = 0X01;
	IAP_C1 = 0X34;
	IAP_C0 = 0X00;

	IAP_AL = addr;
	IAP_AH = addr>>8;
	IAP_D = din;
	if((IAP_AH&0xfe) != 0x1c)
	{
		return  0;
	}
	IAP_C0 = 0X01;
	IAP_C1 = 0X34;
	IAP_C0 = 0X00;
	PROG_tmp_data = *((unsigned char code *)(addr));
	if(PROG_tmp_data == din)
	{
		return  1;
	}
	else
	{
		return  0;
	}
}
/*********************************************************
函数名:	IAP_PROG_PAGE15
描  述:	flash 编程 0x1e00~0x1fff
输入值: 编程地址16位，编程数据8位
输出值: 无
返回值: 8位值，输出1表示成功，输出0表示失败
**********************************************************/
unsigned char IAP_PROG_PAGE15(unsigned int addr, unsigned char din)
{
	unsigned char  PROG_tmp_data;
	unsigned char pass;
	pass = 0;

	IAP_AS = 0XA5;

	IAP_AL = addr;
	IAP_AH = addr>>8;
	IAP_D = din;
	if((IAP_AH&0xfe) != 0x1e)
	{
		return  0;
	}
	IAP_C0 = 0X01;
	IAP_C1 = 0X34;
	IAP_C0 = 0X00;

	IAP_AL = addr;
	IAP_AH = addr>>8;
	IAP_D = din;
	if((IAP_AH&0xfe) != 0x1e)
	{
		return  0;
	}
	IAP_C0 = 0X01;
	IAP_C1 = 0X34;
	IAP_C0 = 0X00;
	PROG_tmp_data = *((unsigned char code *)(addr));
	if(PROG_tmp_data == din)
	{
		return  1;
	}
	else
	{
		return  0;
	}
}
/*********************************************************
函数名:	IAP_PROG_EE
描  述:	flash 编程
输入值: 编程地址16位，编程数据8位
输出值: 无
返回值: 8位值，输出1表示成功，输出0表示失败
**********************************************************/
unsigned char IAP_PROG_EE(unsigned int addr, unsigned char din)
{
	unsigned char  PROG_tmp_data;
	PROG_tmp_data = *((unsigned char code *)(addr));
	IAP_AS = 0X5A;     //data flash
	while (PROG_tmp_data != din)
	{
		IAP_AL = addr;
		IAP_AH = addr>>8;
		IAP_D  = din;
		if(IAP_AH!=0x02)
		{
			return  0;
		}
		IAP_C0 = 0X01;
		IAP_C1 = 0X34;
		IAP_C0 = 0X00;
		PROG_tmp_data = *((unsigned char code *)(addr));
	}
	return  1;
}
/*********************************************************
函数名:	IAP_DATA_RD
描  述:	flash 读出
输入值: 地址16位
输出值: flash 8位数据
返回值:
**********************************************************/
unsigned char IAP_DATA_RD(unsigned int addr)
{
	unsigned char RD_tmp_data;
	RD_tmp_data = *((unsigned char code *)(addr));
	return  RD_tmp_data;
}
/*********************************************************
函数名:	ReadUID
描  述:	flash 读出
输入值: 地址16位
输出值: flash 32位数据
返回值:
**********************************************************/
unsigned long ReadUID(void)
{
	unsigned long RD_tmp_data;
	RD_tmp_data = *((unsigned char code *)(D_UIDH));
    RD_tmp_data <<= 8;
	RD_tmp_data += *((unsigned char code *)(D_UIDD));
    RD_tmp_data <<= 8;
	RD_tmp_data += *((unsigned char code *)(D_UIDM));
    RD_tmp_data <<= 8;
	RD_tmp_data += *((unsigned char code *)(D_UIDL));
	return  RD_tmp_data;
}
/*********************************************************
函数名:	ReadSN
描  述:	flash 读出
输入值: 地址16位
输出值: flash 32位数据
返回值:
**********************************************************/
unsigned long ReadSN(void)
{
	unsigned long RD_tmp_data;
	RD_tmp_data = *((unsigned char code *)(D_SNH));
    RD_tmp_data <<= 8;
	RD_tmp_data += *((unsigned char code *)(D_SND));
    RD_tmp_data <<= 8;
	RD_tmp_data += *((unsigned char code *)(D_SNM));
    RD_tmp_data <<= 8;
	RD_tmp_data += *((unsigned char code *)(D_SNL));
	return  RD_tmp_data;
}
