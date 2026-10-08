/*********************************************************
*Copyright (C)
*文件名:
*作  者:
*版  本:	V1.00
*日  期:
*描  述:	TouchKey DEMO
*备  注:    
**********************************************************/
#include "main.h"

#define LED1  P0_1
#define LED2  P0_3
#define LED3  P0_5
#define LED4  P0_7
#define LED5  P1_2
#define LED6  P1_4



#define KEY   P1_7


#define LIGHT    0
#define UNLIGHT  1
//#define DEBUG

unsigned int  tk_key_bk;
unsigned char adder_flt;

unsigned char key_push;

unsigned char TMR_1S;
unsigned int  TMR_500us;
unsigned char lp_loop_cnt;


unsigned int  tk_key;                //按键输出值
unsigned char hm_tg;                 //人为启动标志位
unsigned char lp_mode;               //重要数据连接寄存器，控制内部运行模式
idata unsigned char SensorCounted;   //重要数据连接寄存器，扫描重0x00开始

unsigned char cmd; 
unsigned char duty; 



void led_blink0(unsigned char duty_t)
{
	LED6 = 0;   LED1 =1;
	Delayms(20-duty_t);
	LED1 = 0;		LED2 = 1;	
	Delayms(20-duty_t);
	LED2 = 0;		LED3 = 1;	
	Delayms(20-duty_t);
	LED3 = 0;		LED4 = 1;	
	Delayms(20-duty_t);
	LED4 = 0;		LED5 = 1;	
	Delayms(20-duty_t);
	LED5 = 0;		LED6 = 1;	
	Delayms(20-duty_t);
}

void led_blink1(unsigned char duty_t1)
{

	LED1 = 1;		LED2 = 1; LED3 = 1;
	LED4 = 0;		LED5 = 0; LED6 = 0;	
	Delayms(20-duty_t1);	
	LED1 = 0;		LED2 = 0; LED3 = 0;
	LED4 = 1;		LED5 = 1; LED6 = 1;
	Delayms(20-duty_t1);			
}

void led_blink2(unsigned char duty_t2)
{

	LED1 = 1;		LED2 = 1; LED3 = 0;
	LED4 = 0;		LED5 = 0; LED6 = 0;	
	Delayms(20-duty_t2);	
	LED1 = 0;		LED2 = 1; LED3 = 1;
	LED4 = 0;		LED5 = 0; LED6 = 0;
	Delayms(20-duty_t2);	
	LED1 = 0;		LED2 = 0; LED3 = 1;
	LED4 = 1;		LED5 = 0; LED6 = 0;
	Delayms(20-duty_t2);
	LED1 = 0;		LED2 = 0; LED3 = 0;
	LED4 = 1;		LED5 = 1; LED6 = 0;
	Delayms(20-duty_t2);	
	LED1 = 0;		LED2 = 0; LED3 = 0;
	LED4 = 0;		LED5 = 1; LED6 = 1;
	Delayms(20-duty_t2);	
	LED1 = 1;		LED2 = 0; LED3 = 0;
	LED4 = 0;		LED5 = 0; LED6 = 1;
	Delayms(20-duty_t2);	
}


/*********************************************************
函数名:	void main()
描  述:	主函数
输入值: 无
输出值: 无
返回值: 无 
**********************************************************/

void main()
{
//上电初始化
	
  SYSCK_DIV2;	
  VREF_C = 0x80; //开启VREF
	Delayus(200);
  VREF_C = REG_VREF_C; //开启VREF
	Delayus(200);
//  WKUP_T_8US;		// 4us 唤醒cpu
//  WDT_init();	   //WDT初始化
//	WDT_DIS;
   cmd = 0;
	duty = 0;
//IO初始化为输出“0”
  P0_CLR;
  P1_CLR;
  P2_CLR;

  P01_OUT_EN;     //P04输出使能，做LED
	P03_OUT_EN;
	P05_OUT_EN;
	P07_OUT_EN;	
	P12_OUT_EN;
	P14_OUT_EN;	
	P10_OUT_EN;
	P17_OUT_DIS;
	P17_PU_EN;
	
	P21_OUT_EN;		
	LED1 = LIGHT;  //led
	LED2 = LIGHT;  //led	
	LED3 = LIGHT;  //led	
	LED4 = LIGHT;  //led
	LED5 = LIGHT;  //led	
	LED6 = LIGHT;  //led	
	
	BUZ = 0;
	Delayus(2000);
	BUZ = 1;
	Delayus(2000);	
	BUZ = 0;
	Delayus(2000);
	BUZ = 1;
	Delayus(2000);		
	BUZ = 0;
	Delayus(2000);
	BUZ = 1;
	Delayus(2000);		
	BUZ = 0;
	Delayus(2000);
	BUZ = 1;
	Delayus(2000);		

	LED1 = UNLIGHT;  //led
	LED2 = UNLIGHT;  //led	
	LED3 = UNLIGHT;  //led	
	LED4 = UNLIGHT;  //led
	LED5 = UNLIGHT;  //led	
	LED6 = UNLIGHT;  //led	
	
  key_push = 0;   //1:有按键， 0：无按键或者按键释放
  TMR_500us = 0;
  TMR_1S = 0;
	lp_mode = 0;
  TKInit();       //tk 初始化，扫描背景值，包括TK中断使能
	SensorCounted = 0;
  TMRInit();      //TMR初始化
  GIE_EN;         //总中断使能请放在TKInit之后
	tk_key = 0;
	
  P17_NEG_INT_EN;
	INT0_EN;
	INT0_IF_CLR;
	P17_INT_IF_CLR;
	GIE_EN;	
	
 // TK_hm_tg();     //人为触发TK中断，仅需一次，后续中断自己进行循环扫描
  while (1) {     //无操作时，10s后自动进入低功耗模式，程序处理在中断里，查看lp_mode设置为1
    CLR_WDT;     //清WDT
		GIE_EN;
		INT3_EN;
		INT4_EN;
		TMR2_INT_EN;
			switch(cmd)
			{
				case 0: led_blink0(duty);break;
				case 1: led_blink1(duty);break;	
				case 2: led_blink2(duty);break;		
        default:break;				
			}
  }
}



void WDT_init(void)
{
  WDT_C = 0x12;    //LRC * Timer *2
  CLR_WDT;
}

void TMRInit(void)
{
  TMR3_SYSCLK;
  TMR3_CY_WR(8000);  //125ns * 100*5*8=500us
	TMR3_EN;
	TMR3_INT_EN;
	INT2_EN;
}

void TKInit(void)	{
  TK_bk_scan(HP_MOOD,TK_ini_t);      //上电扫描基值
	SensorCounted = 0;                 //重要数据连接寄存器，扫描重0x00开始
  TK_IF = 0;
	INT4_EN;
	TK_INT_EN;
}

void TK_hm_tg (void)	{
	hm_tg = 1;      //人为启动中断标志
	TK_IF = 1;      //人为置气TK中断
}

void Delayus(uint q)
{
  uint i,j;
  for(i=0;i<q;i++)
    for(j=0;j<10;j++){
      WDT_OP=0x5a;                //清WDT计数器
  };
}

void Delayms(uint q)
{
  uint i,j;
  for(i=0;i<q;i++)
    for(j=0;j<10000;j++){
      WDT_OP=0x5a;                //清WDT计数器
  };
}


