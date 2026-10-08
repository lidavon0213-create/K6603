/*********************************************************
*Copyright (C)
*文件名:
*作  者:
*版  本:	V1.00
*日  期:
*描  述:
*备  注:
**********************************************************/
#include "main.h"
#include "lib_iap.h"
unsigned char  step_cnt;
unsigned char  err_flag;
unsigned int   cnt;
unsigned int   tmp_data;
unsigned char  data1;
unsigned char  data2;

unsigned long USER_ID;
unsigned long SN_ID;
/*********************************************************
函数名:	void main(void)
描  述:
输入值: 无
输出值: 无
返回值: 无
**********************************************************/

void main()
{

	step_cnt = 0x00;
	err_flag = 0;
    
    USER_ID = ReadUID();            // 读用户识别码
    SN_ID = ReadSN();               // 读序列号
	SYSCK_DIV2;
	while(1)
	{
		tmp_data = 0;
		CLR_WDT;
//STEP 1
		P0 = 0x10;  //step 1
		P0_OE = 0xf0;

		IAP_UNLOCK();    //解锁
		for(cnt=0x1f00; cnt<0x1fff; cnt=cnt+1)
		{
			IAP_PROG_PAGE15(cnt,0x55);                    //0X1F00~0X1FFF写0X55
		}
		IAP_LOCK();      //锁定

		for(cnt=0x1f00; cnt<0x1fff; cnt=cnt+1)
		{
			data1 = IAP_DATA_RD(cnt);
			if(data1 != 0x55)                      //读出确认是否正确
			{
				err_flag = 1;
			}
		}

		IAP_UNLOCK();    //解锁
		for(cnt=0x1f00; cnt<0x1fff; cnt=cnt+1)
		{
			data1 = cnt;
			IAP_PROG_PAGE15(cnt,data1);                  //0X1F00~0X1FFF写0x00~0xff
		}
		IAP_LOCK();     //锁定

		for(cnt=0x1f00; cnt<0x1fff; cnt=cnt+1)
		{
			data1 = IAP_DATA_RD(cnt);
			data2 = cnt;
			if(data1 != data2)                   //读出判断
			{
				err_flag = 1;
			}
		}
		if(err_flag)            //p12按键
		{
			key_and_dis(0x0f);    //错误显示
		}
		else
		{
			key_and_dis(0x01);    //正确显示
		}

//step1 end

//STEP2  eeprom
		P0 = 0x20;  //step 1
		P0_OE = 0xf0;
		err_flag = 0;
		IAP_UNLOCK();       //解锁
		for(cnt=0x8200; cnt<0x8280; cnt=cnt+1)     //eeprom 128byte写0X55
		{
			IAP_PROG_EE(cnt,0x55);
		}
		IAP_LOCK();       //锁定

		for(cnt=0x8200; cnt<0x8280; cnt=cnt+1)
		{
			data1 = IAP_DATA_RD(cnt);               //读出验证
			if(data1 != 0x55)
			{
				err_flag = 1;
			}
		}

		IAP_UNLOCK();       //解锁
		for(cnt=0x8200; cnt<0x8280; cnt=cnt+1)   //eeprom 128byte写0X00~0x7f
		{
			data1 = cnt;
			IAP_PROG_EE(cnt,data1);
		}
		IAP_LOCK();     //锁定

		for(cnt=0x8200; cnt<0x8280; cnt=cnt+1)
		{
			data1 = IAP_DATA_RD(cnt);        //读出验证
			data2 = cnt;
			if(data1 != data2)
			{
				err_flag = 1;
			}
		}
		if(err_flag)            //p12按键
		{
			key_and_dis(0x0f);    //错误显示
		}
		else
		{
			key_and_dis(0x02);    //正确显示
		}
	}
}


