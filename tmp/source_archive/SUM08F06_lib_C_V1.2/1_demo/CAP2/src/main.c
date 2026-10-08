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
#include "lib_cap2.h"
U8   step_cnt;
U8   err_flag;
unsigned int add_data;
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
	err_flag = 0x00;
	SYSCK_DIV2;        //系统时钟2分频工作模式
	while(1)
	{
		add_data = 0;
		CLR_WDT;
//STEP 1 P00一次捕捉输入，计数时钟为TMR3,一次上升沿产生中断，
//示例中输入1KHZ的频率，主时钟为14MHz，捕捉值在一定正确范围内则产生P21翻转
		P0 = 0x10;
		TMR3_DIV8_EN;    //tmr3 8分频使能
		TMR3_EN;         //tmr3使能
		CAP2_INT_EN;     //捕捉中断使能
		INT3_EN;	       //捕捉中断所属INT3中断使能
		GIE_EN;          //总中断使能
		CAP2_CAP_POS;    //上升沿中断使能
		CAP2_CLR_MD;     //捕捉中断，数据保存后清除TMR
		CAP2_CAP_1;		   //一次捕捉事情产生中断

		P00_FUN_CAP2;    //p00捕捉管脚使能
		P2_OE = 0XFF;
		P1_OE = 0XF0;
		P0_OE = 0XF0;
		key_bit();       //p12按键
//step1 end

//STEP 2  P03
		P0 = 0x20;  //step 2
		P00_FUN_IO;
		P03_FUN_CAP2;		//切换到P03
		CAP2_CAP_4;		  //4次捕捉事件产生中断
		key_bit();
//step 2 end

//step 3 P07
		P0 = 0x30;  //step 3
		P00_FUN_IO;
		P03_FUN_IO;
		P07_FUN_CAP2;  //切换到P07管脚
		P07_OUT_DIS;
		CAP2_CAP_8;	   //8次捕捉事件产生中断
		key_bit();
//step 3 end

//step 4
		P0 = 0x40;  //step 4
		P00_FUN_IO;
		P03_FUN_IO;
		P07_FUN_IO;
		P07_OUT_EN;
		P10_FUN_CAP2;		//切换到P10管脚
		CAP2_CAP_16;	 	//16次捕捉事件产生中断
		key_bit();
//step 4 end

//step 5
		P0 = 0x50;  //step 5
		P00_FUN_IO;
		P03_FUN_IO;
		P07_FUN_IO;
		P10_FUN_IO;
		P11_FUN_CAP2;		//切换到P11管脚
		CAP2_CAP_NEG;	  //下降沿捕捉中断
		CAP2_CAP_16;		//16次捕捉事件产生中断
		key_bit();
//step 5 end

//step 6
		P0 = 0x60;  //step 6
		P00_FUN_IO;
		P03_FUN_IO;
		P07_FUN_IO;
		P10_FUN_IO;
		P11_FUN_IO;
		P12_FUN_CAP2;  //切换到P12管脚
		CAP2_CAP_EDGE; //边沿捕捉中断
		key2_bit();
//step 6 end

//step 7
		P0 = 0x70;  //step 7
		CAP2_CAP_1;
		P00_FUN_IO;
		P03_FUN_IO;
		P07_FUN_IO;
		P10_FUN_IO;
		P11_FUN_IO;
		P12_FUN_IO;
		P13_FUN_CAP2;  //切换到P13管脚
		CAP2_ADD_MD;   //产生捕捉事件后，记录数据，TMR计数继续
		CAP2_CAP_1;    //一次捕捉事件产生中断
		CAP2_CAP_EDGE; //边沿捕捉
		key2_bit();
//step 7 end
	}
}


