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
extern       unsigned char TMR_1S;
extern idata unsigned char SensorCounted; 
extern       unsigned int  tk_key;
extern       unsigned int  TMR_500us;
extern       unsigned char lp_mode;
extern       unsigned char key_push;
extern       unsigned char cmd; 
extern       unsigned char duty; 

unsigned char  key_num; 
unsigned char  add_flt; 

/*********************************************************
/*********************************************************
函数名:	void isr(void) interrupt
描  述:	中断服务子程序
输入值: 无
输出值: 无
返回值: 无 
**********************************************************/

void buz(void)
{
	P2_1 = 0;
  Delayus(2000);
	P2_1 = 1;	
}


void keyp17_bit(void)
{
	  key_num = 0;
	  add_flt = 0;
	while(P1_7 ==0)
	{
		CLR_WDT;
		add_flt=add_flt+1;
		if(add_flt>100)
		{ 
			buz();
			key_num = 0x55;
			break;
		}
	}
}



void INT0Interrupt() interrupt 0
{
	if(IOINT07_IF==1) {
		P17_INT_IF_CLR;
    keyp17_bit();
		if(key_num==0x55) {
			cmd = cmd + 1;
			if(cmd>2) {
				cmd = 0;
			}
		}
	}
	INT0_IF =0;
}

void TIMER2Interrupt() interrupt 7
{
	if(TMR3_IF==1) {   //每500us 产生一次扫描
	  TMR3_IF=0;
	
		if(lp_mode==0) {   //低功耗模式下，tmr3用作唤醒
			TMR_500us = TMR_500us +1;
			if(TMR_500us>1)
			{	P1_0 =1;
				TMR_500us = 0;
				TK_scan(); 
			}
		}
	}
	INT2_IF =0;
}

void INT4Interrupt() interrupt 9
{
	if(TK_IF==1) {

		if(lp_mode==0) {     //低功耗下，扫描程序放在主循环处理
			TK_data_store();   //SensorCounted = SensorCounted + 1;
			if(SensorCounted >=AllSensorNums){
				tk_key = TK_key_out(AllSensorNums,20,HP_MOOD);
				SensorCounted = 0;
			}
					P1_0 = 0;
		if(tk_key!=0 && key_push==0){    //有按键,且按键被释放后再次产生按键					
				  BUZ = 0;
					Delayus(2000);
					BUZ = 1;
				switch(tk_key)
				{
					case 1:
						cmd = cmd +1;
					if(cmd>2)
					{
						cmd = 0;
					}
					   break;
					case 2:
						duty = duty+1;
					if(duty>15)
					{
						duty = 0;						
					}
					break;
					default:break;
					
				}
				key_push = 1;
				TMR_1S = 0;
			}
			else {
				if(tk_key == 0x00) {
					key_push = 0;
				}
			}						
		}

		TK_IF =0;
	}
}

