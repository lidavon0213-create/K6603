/*********************************************************
*Copyright (C), 2016-2027
*文件名:	main.c
*作  者:
*版  本:	V1.00
*日  期:	2020/07/01
*描  述:
*备  注:
**********************************************************/
//#define DEBUG
//#define UART_DEBUG    //可通过该选件，打开UART输出，打印出背景值和感应当前的值

#include "main.h"
#include "lib_tk_V10.h"
#include "lib_uart0.h"
#define LED  P2_1

#define LIGHT    1
#define UNLIGHT  0

xdata uint   tk_key;                //按键输出
xdata uchar  key_push;
xdata uchar  ScanTimes;	            //将次数设置为0，可认为重启背景值扫描
idata uchar  SensorCounted;         //重要数据连接寄存器，扫描重0x00开始

extern idata uint  SFRDATA[AllSensorNums];
extern idata uint  BaseLine[AllSensorNums];
uchar tk_flag;
#ifdef UART_DEBUG
uint  prt_cnt;
#endif
/*********************************************************
函数名:	void main()
描  述:	主函数
输入值: 无
输出值: 无
返回值: 无
**********************************************************/
void main()
{
	Sys_ini();   //上电初始化
	Port_ini();  //IO初始化为输出“0”
#ifdef 	UART_DEBUG
	Uart_ini();  //uart发送管脚为P02
	printf("\r\n mcu start\r\n");  //打印调试信息
#endif
	TKInit();            //tk 初始化，扫描背景值，包括TK中断使能
	SensorCounted = 0;   //高功耗连接参数，从第一通道开始扫描
	GIE_EN;              //总中断使能请放在TKInit之后
	key_push = 0;        //1:有按键， 0：无按键或者按键释放
	tk_key = 0;
	tk_flag = 0;
	while (1)             //
	{
		CLR_WDT;            //清WDT
		if((TK_C0&0X04)==0X04)    //如果出错无法产生中断，增加出错保护机制
		{
			TK_C0 &= 0x7f;
			TK_C0 |= 0x80;
		}
		if(tk_flag == 0)
		{
			TK_scan();
			tk_flag = 1;
		}
		if((TK_IF == 1) && (tk_flag == 1))
		{
			tk_flag = 0;
			tk_data_store();
			if(SensorCounted >=AllSensorNums)
			{
				tk_key = TK_key_out  (AllSensorNums,5,HP_MOOD,MAX_KEY_MUL,MKEY_LIMIT_CNT);
				SensorCounted = 0;
			}
		}
		if(tk_key!=0 && key_push==0)  //高功耗下产生按键
		{
			//有按键,且按键被释放后再次产生按键
			switch (tk_key)
			{
			case 1:
				P04 = ~P04;
				break;
			case 2:
				P05 = ~P05;
				break;
			case 4:
				P06 = ~P06;
				break;
			case 8:
				P07 = ~P07;
				break;
			default:
				break;
			}
			key_push = 1;               //即使是长按键也只进入一次，如果需要检测到常按键，进行重新扫描背景值，只需将ScanTimes设置为0，就重新扫描背景值
		}
		else
		{
			if(tk_key == 0x00)
			{
				key_push = 0;
			}
		}
#ifdef 	UART_DEBUG
		prt_cnt = prt_cnt+1;
		if(prt_cnt>2500)
		{
			prt_cnt = 0;
			Uart_Printf();
		}
#endif
	}
}

void TKInit(void)
{
	TK_INT_DIS;
	TK_ini;            //上电扫描基值
	SensorCounted = 0; //重要数据连接寄存器，扫描重0x00开始
	TK_IF = 0;
}

void TK_hm_tg (void)
{
	SensorCounted = 0; //重要数据连接寄存器，扫描重0x00开始
	TK_scan();     //启动下一次扫描
}

void WDT_init(void)
{
	WDT_C = 0x13;    //LRC * Timer *2 =4000ms
	CLR_WDT;
}

#ifdef UART_DEBUG
void Uart_ini(void)
{
	P0_2 = 1;
	P02_OUT_EN;             //P02 TX
	P02_FUN_TX0;		 	      //uart FUN
	UART0_BRR_WR(69);     	//8MHZ系统时钟,115200(69.4) 57600(138.88)  9600(833.3)
	UART0_TX8_1S;           //uart 8bit 发送
}
#endif

void Delayus(uint q)
{
	uint i,j;
	for(i=0; i<q; i++)
		for(j=0; j<10; j++)
		{
			WDT_OP=0x5a;                //清WDT计数器
		};
}

void delay_1ms(uint q)
{
	uint i,j;
	for(i=0; i<q; i++)
	{
		for(j=0; j<1230; j++);
	}
}


void port_ini()
{
	P04_IOH_2MA;
	P05_IOH_2MA;
	P06_IOH_2MA;
	P07_IOH_2MA;
	P0_OUT_EN;
	P1_OUT_EN;
	P2_OUT_EN;
	P0_CLR;
	P1_CLR;
	P2_CLR;
}

void Sys_ini()
{
	CLK_PR=0XA5;
	CLK_C0=0x01;    //二分频
	CLK_PR=0X5a;
	WKUP_T_8US;		  //8us 唤醒cpu
	VREF_C = 0xeb;  //开启VREF
	WDT_init();	    //WDT初始化
}

#ifdef UART_DEBUG
void Uart_Printf()
{
	printf("key:0		%d	%d\r\n",BaseLine[0],SFRDATA[0]);
	printf("key:1		%d	%d\r\n",BaseLine[1],SFRDATA[1]);
	printf("key:2		%d	%d\r\n",BaseLine[2],SFRDATA[2]);
	printf("key:3		%d	%d\r\n",BaseLine[3],SFRDATA[3]);
//	printf("key:4		%d	%d\r\n",BaseLine[4],SFRDATA[4]);
//	printf("key:5		%d	%d\r\n",BaseLine[5],SFRDATA[5]);
//	printf("key:6		%d	%d\r\n",BaseLine[6],SFRDATA[6]);
//	printf("key:7		%d	%d\r\n",BaseLine[7],SFRDATA[7]);
//	printf("key:8		%d	%d\r\n",BaseLine[8],SFRDATA[8]);
//	printf("key:9		%d	%d\r\n",BaseLine[9],SFRDATA[9]);
//	printf("key:*		%d	%d\r\n",BaseLine[10],SFRDATA[10]);
//	printf("key:#		%d	%d\r\n",BaseLine[11],SFRDATA[11]);
}
#endif