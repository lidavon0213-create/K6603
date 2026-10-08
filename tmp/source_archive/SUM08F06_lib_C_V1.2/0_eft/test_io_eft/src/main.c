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

unsigned char  step_cnt;
unsigned char  err_flag;
unsigned int   cnt;
unsigned char  key_num; 
unsigned char  md_num; 
#define LED1 P01
#define LED2 P03
#define LED3 P05
#define LED4 P07
#define LED5 P12
#define LED6 P14
#define LED7 P16


/*********************************************************
函数名:	void main(void) 
描  述:	
输入值: 无
输出值: 无
返回值: 无 
**********************************************************/

void main()
{
	SYS_RST_FALG = 0x80;
  step_cnt = 0x00;
	err_flag = 0;
	WDT_LRC_2560MS;
	//WDT_C = 0XFF;
	CLR_WDT;
	SYSCK_DIV4;
	P17_PU_EN;
	//P0 = 0xff;  //step 1
	//P1 = 0xff;  //step 1
	
	P0_OE = 0xff;
	P1_OE = 0xff;
	P2_OE = 0xff;
	P2 = 0xff;  //step 1

	P2 = 0x00;  //step 1
  delay_1ms(500);
  P2 = 0xff; 
  delay_1ms(500);
	P2 = 0x00;  //step 1
  delay_1ms(500);
  P2 = 0xff; 
  delay_1ms(500);
	P2 = 0x00;  //step 1
  delay_1ms(500);
  P2 = 0xff; 
  delay_1ms(500);
	P2 = 0x00;  //step 1
  delay_1ms(500);
  P2 = 0xff; 
  delay_1ms(500);


  P17_NEG_INT_EN;
	INT0_EN;
	GIE_EN;
	key_num = 0;
	md_num = 0;
	while(1)
	{
		CLR_WDT;
    switch (md_num){
			case 0:
				LED1 = 1; delay_1ms(500);LED1 = 0;
			  LED2 = 1; delay_1ms(500);LED2 = 0; 
				LED3 = 1; delay_1ms(500);LED3 = 0; 
				LED4 = 1; delay_1ms(500);LED4 = 0; 
				LED5 = 1; delay_1ms(500);LED5 = 0; 
				LED6 = 1; delay_1ms(500);LED6 = 0; 
				LED7 = 1; delay_1ms(500);LED7 = 0; 
				break;
			case 1:
				LED1 = 1;LED2 = 1; LED3 = 1;           delay_1ms(500); LED1 = 0;LED2 = 0; LED3 = 0;
				LED4 = 1;LED5 = 1; LED6 = 1; LED7 = 1; delay_1ms(500); LED4 = 0;LED5 = 0; LED6 = 0; LED7 = 0;
				break;
			case 2:
				LED1 = 1;LED3 = 1; LED5 = 1; LED7 = 1; delay_1ms(500); LED1 = 0;LED3 = 0; LED5 = 0; LED7 = 0;
				LED2 = 1;LED4 = 1; LED6 = 1;           delay_1ms(500); LED2 = 0;LED4 = 0; LED6 = 0;
				break;
			case 3:
				LED1 = ~LED1;LED2 = ~LED2;LED3 = ~LED3;LED4 = ~LED4;LED5 = ~LED5;LED6 = ~LED6;LED7 = ~LED7;
			  delay_1ms(500); 
				break;
      default: 
        break;			
		}
  }
}
	

