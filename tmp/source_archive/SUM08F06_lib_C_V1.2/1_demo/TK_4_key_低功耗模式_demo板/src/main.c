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
#include "LP_lib_tk.h"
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
#ifdef UART_DEBUG
uint  prt_cnt;
#endif

xdata uchar TMR_5ms;
xdata uchar	TMR_1S;

//tk lp mode
xdata uchar	lp_mode;      //lp_mode 为1时运行低功耗，为0是运行高功耗模式
xdata uchar	lp_mode_tg;   //为1是启动触发低功耗
idata uchar lp_loop_cnt;
idata uchar lp_adder_flt;
extern idata uchar LP_SensorCounted;   //低功耗寄存器数据连接寄存器，扫描重0x00开始
extern idata uchar LP_ScanTimes;      //将次数设置为0，可认为重启低功耗下背景值扫描
extern idata uint  LP_BaseLine[LP_AllSensorNums];
idata  hp_scan_cnt;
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
	lp_mode_tg = 0;
	lp_mode = 0;         //上电为高功耗模式
	TKInit();            //tk 初始化，扫描背景值，包括TK中断使能
	TMR2Init();          //5毫秒一次中断
	SensorCounted = 0;   //高功耗连接参数，从第一通道开始扫描
	GIE_EN;              //总中断使能请放在TKInit之后
	TMR_5ms = 0;
	TMR_1S = 0;
	key_push = 0;        //1:有按键， 0：无按键或者按键释放
	tk_key = 0;
	TK_hm_tg();           //人为触发TK中断，仅需一次，后续中断自己进行循环扫描

	while (1)             //无操作时，10s后自动进入低功耗模式，程序处理在中断里，查看lp_mode设置为1
	{
		if(lp_mode==1)      //低功耗模式
		{
			LED = 0;
			SLEEP_mode();
			hp_scan_cnt = hp_scan_cnt +1;
			while (LP_SensorCounted<LP_AllSensorNums) //扫描全部用到的TK通道
			{
				LP_TK_scan();
				LP_tk_data_store();    //LP_SensorCounted在函数内部累加
			}
			tk_key = LP_tk_key(LP_AllSensorNums);    //查询是否有低功耗唤醒
			if(tk_key!=0)            //唤醒后进行滤波处理
			{
				LP_wakeup_flt();       //滤波程序
				tk_key = 0;
			}
			else
			{
				if(hp_scan_cnt > 120)     //30s 扫描一次高功耗
				{
					TK_C1 = REG_TK_C1;
					TK_C2 = REG_TK_C2;
					SensorCounted = 0;
					hp_scan_cnt = 0;
					while (SensorCounted <AllSensorNums)
					{
						TK_scan();
						while(TK_IF==0) {};
						tk_data_store();
					}
					TK_C1 = LP_REG_TK_C1;
					TK_C2 = LP_REG_TK_C2;
					TK_key_out(AllSensorNums,5,HP_MOOD,MAX_KEY_MUL,MKEY_LIMIT_CNT); //计算按键值或跟踪背景
				}
			}
		}
		else
		{
			CLR_WDT;            //清WDT
			if((TK_C0&0X04)==0X04)    //如果出错无法产生中断，增加出错保护机制
			{
				TK_C0 &= 0x7f;
				TK_C0 |= 0x80;
				TK_hm_tg();       //人为触发TK中断，仅需一次，后续中断自己进行循环扫描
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
			if(lp_mode_tg==1)     //启动进入低功耗模式
			{
				lp_mode_tg = 0;
				P04 = 0;
				P05 = 0;
				P06 = 0;
				P07 = 0;
				lp_mode = 1;
				LP_TKInit();        //低功耗初始化
			}
		}
#ifdef 	UART_DEBUG
		prt_cnt = prt_cnt+1;
		if(lp_mode==1)
		{
			prt_cnt = prt_cnt+20000;
		}
		if(prt_cnt>40000)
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
	INT4_EN;           //开启TK中断
	TK_INT_EN;
}

void LP_TKInit(void)
{
	TK_INT_DIS;
	LP_ScanTimes = 0;
	TMR2_DIS;
	TMR2_CLR;
	TMR2_CY=1;   //20ms,低功耗初始化SLEEP时间设置短一些
	TMR2_LRC10MS;           //在低功耗下tmr2低功耗唤醒
#ifdef DEBUG
#else
	TMR2_EN;
#endif
	while(LP_ScanTimes<12)
	{
		SLEEP_mode();
		Delayus(20);
		LP_SensorCounted = 0; //重要数据连接寄存器，扫描重0x00开始
		while (LP_SensorCounted<LP_AllSensorNums)
		{
			LP_TK_scan();
			LP_tk_data_store();
		}
		LP_tk_key(LP_AllSensorNums);
	}
	TMR2_CY = 24;   //250ms
	LP_SensorCounted = 0; //重要数据连接寄存器，扫描重0x00开始
	TK_IF = 0;
}


void SLEEP_mode(void)
{
	VREF_C =  0;
	TK_C1  =  0;
	TK_C2  =  0;
	TK_C0  =  0;
	P2_OE |= 0x01;
	P20_CLR;
	TMRn_IF = 0;
	GIE = 0;
#ifdef DEBUG
	Delayus(50000);
#else
	SLEEP_MD;
#endif
	VREF_C = REG_VREF_C;
	TMR2_IF = 0;
	INT2_IF = 0;
	SYSCK_DIV32;
	LP_SensorCounted = 0;
	TMR2_IF = 0;
	INT3_IF = 0;      //为了tmr2唤醒不进中断
	SYSCK_DIV2;
	GIE = 1;
	TK_C0 = LP_REG_TK_C0;
	TK_C1 = LP_REG_TK_C1;
	TK_C2 = LP_REG_TK_C2;
	TK_IF = 0;
	P20_CLR;
}

void LP_wakeup_flt()
{
	lp_loop_cnt = 0;
	lp_adder_flt = 0;
	while (lp_loop_cnt<13)
	{
		LP_SensorCounted = 0;
		lp_loop_cnt = lp_loop_cnt + 1;
		delay_1ms(3);
		while (LP_SensorCounted<LP_AllSensorNums)
		{
			LP_TK_scan();
			LP_tk_data_store();    //SensorCounted在函数内部累加
		}
		tk_key = LP_tk_key(LP_AllSensorNums);
		if(tk_key!=0 )
		{
			lp_adder_flt = lp_adder_flt + 1;           //低功耗按键滤波
			if(lp_adder_flt>6)
			{
				LED = 1;
				lp_mode = 0;      //切换成高功耗模式
				TK_C0 = REG_TK_C0;
				TK_C1 = REG_TK_C1;
				TK_C2 = REG_TK_C2;
				//TK_ini;
				TKThreshold_ini();
				TMR2Init();
				TMR_1S = 0;

				TK_hm_tg();     //人为触发TK中断，仅需一次，后续中断自己进行循环扫描
				TK_INT_EN;      //修正使能位置@20200624 by zhangw
				break;
			}
		}
		else
		{
			lp_adder_flt = 0;
			break;
		}
	}
}

void TK_hm_tg (void)
{
	SensorCounted  = 0;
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
	Delayus(200);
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


void TMR2Init(void)
{
	TMR2_CY=249;       //8M下为125ns * 250*8*16=4000us
	TMR2_C0 = 0xcf;    //tmr2使能，8分频,后分频为16
	TMR2_INT_EN;
	INT3_EN;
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
	printf("\r\n");
	printf("lpk:0		%d	%d\r\n",LP_BaseLine[0],SFRDATA[0]);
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