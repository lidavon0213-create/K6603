#include "key.h"
#include "data.h"
#include "lib_uart0.h"
#include "stdio.h"
#include "lib_adc.h"
#include "YG_adc_num.h"



#define key_row1_high	{P13_OUT_DIS;P13_IN_EN;P13_PU_EN;}
#define key_row1_low	{P13_OUT_EN;P13_IN_DIS;P13_PU_DIS;P13_CLR;}

#define key_row2_high	{P07_OUT_DIS;P07_IN_EN;P07_PU_EN;}
#define key_row2_low	{P07_OUT_EN;P07_IN_DIS;P07_PU_DIS;P07_CLR;}


#define key_row3_high	{P05_OUT_DIS;P05_IN_EN;P05_PU_EN;}
#define key_row3_low	{P05_OUT_EN;P05_IN_DIS;P05_PU_DIS;P05_CLR;}


#define key_list1		(P1_DAT & 0x40)		//16
#define key_list2		(P1_DAT & 0x80)		//17
#define key_list3		(P2_DAT & 0x01)		//20
#define key_list4		(P1_DAT & 0x01)		//10
#define key_list5		(P0_DAT & 0x40)		//06
#define key_list6		(P0_DAT & 0x04)		//02

#define data_len 0x0C	//发包长度
u8 send_data_len = data_len;

u8 key_status[6] = {0xff};	//记录按键数据

u16 sleep_cnt = 0;
u8 touch_key = 0;

extern u16 time_min;
extern u8 commonct_type_cnt;


//摇杆左
bit key_18 = 0;
bit key_19 = 0;
bit key_20 = 0;
bit key_21 = 0;

//摇杆右
bit key_22 = 0;
bit key_23 = 0;
bit key_24 = 0;
bit key_25 = 0;

u8 key[3][6] =  {0x00};	//按键触发标志

/*
	发送的数据包
*/
u8 data_flag_num1 = 0;
u8 data_flag_num2 = 0;
u8 data_flag_num3 = 0;
u8 data_flag_num4 = 0;

u8 LF = 0x00;
u8 LB = 0x00;
u8 LL = 0x00;
u8 LR = 0x00;
u8 RF = 0x00;
u8 RB = 0x00;
u8 RL = 0x00;
u8 RR = 0x00;



void key_init()
{
	P15_OUT_DIS;
	P15_IN_EN;
	P15_PU_EN;
	P15_PD_DIS;
	
	P20_OUT_DIS;
	P20_IN_EN;
	P20_PU_EN;
	P20_PD_DIS;
	
	P17_OUT_DIS;
	P17_IN_EN;
	P17_PU_EN;
	P17_PD_DIS;
	
	P17_OUT_DIS;
	P14_IN_EN;
	P14_PU_EN;
	P14_PD_DIS;
	
	P16_OUT_DIS;
	P16_IN_EN;
	P16_PU_EN;
	P16_PD_DIS;

	P12_OUT_DIS;
	P12_IN_EN;
	P12_PU_EN;
	P12_PD_DIS;
	
	P07_OUT_DIS;
	P07_IN_EN;
	P07_PU_EN;
	P07_PD_DIS;
	
	P01_OUT_DIS;
	P01_IN_EN;
	P01_PU_EN;
	P01_PD_DIS;
	
	P02_OUT_DIS;
	P02_IN_EN;
	P02_PU_EN;
	P02_PD_DIS;
	

}

/*
	发送所有按键的指令
*/
void key_choose_data()
{
	u8 control_data[12] = {0x00};
	control_data[6] = 0x80;control_data[7] = 0x80;control_data[8] = 0x80;control_data[9] = 0x80;
	
	if(key[0][0])	//上
	{
		control_data[1] |= DEF_SET_BIT0;

	}
	if(key[1][0])	//下
	{
		control_data[1] |= DEF_SET_BIT1;
		
	}
	if(key[0][1])	//左
	{
		control_data[1] |= DEF_SET_BIT2;

	}
	if(key[1][1])	//右
	{
		control_data[1] |= DEF_SET_BIT3;

	}
	
	if(key[2][2])	//B
	{
		control_data[2] |= DEF_SET_BIT3;

	}
	if(key[2][3])	//Y
	{
		control_data[2] |= DEF_SET_BIT0;

	}
	if(key[2][4])	//X
	{
		control_data[2] |= DEF_SET_BIT2;
		
	}
	if(key[2][5])	//A
	{
		control_data[2] |= DEF_SET_BIT1;

	}
	
	if(key[0][4])	//L2
	{
		control_data[3] = 0x80;

	}
	
	if(key[0][3])	//L1
	{
		control_data[5] |= DEF_SET_BIT3;

	}
	
	if(key[1][5])	//START
	{
		control_data[5] |= DEF_SET_BIT1;
		
	}
	if(key[0][5])	//Mode
	{
		control_data[5] |= DEF_SET_BIT2;
	
	}	
	if(key[0][2])	//SELECT
	{
		control_data[5] |= DEF_SET_BIT0;
	
	}

	if(key_18)
	{
		control_data[7] =  0x7F + LR;
		touch_key = 1;
	}
	if(key_19)
	{
		control_data[7] =  0x80 - LL;
		touch_key = 1;
	}
	if(key_20)
	{
		control_data[6] =  0x80 - LF;
		touch_key = 1;
	}
	if(key_21)
	{
		control_data[6] =  0x7F + LB;
		touch_key = 1;
	}
	if(key[2][0])	//摇左
	{
		control_data[5] |=  DEF_SET_BIT5;
		
	}
	
	if(key_22)
	{
		control_data[9] =  0x7F + RR;
		touch_key = 1;
	}
	if(key_23)
	{
		control_data[9] =  0x80 - RL;
		touch_key = 1;
	}
	if(key_24)
	{
		control_data[8] =  0x80 - RF;
		touch_key = 1;
	}
	if(key_25)
	{
		control_data[8] =  0x7F + RB;
		touch_key = 1;
	}
	if(key[2][1])	//摇右
	{
		control_data[5] |=  DEF_SET_BIT6;
	
	}

	if(touch_key)
	{
		control_data[10] = 0x00;
	}
	else
	{
		control_data[10] = 0xBB;
	}
	
	control_data[0] = 0xaa;
	control_data[11] = 	control_data[0] ^ control_data[1] ^ control_data[2] ^ control_data[3] ^
						control_data[6] ^ control_data[7] ^control_data[8] ^ control_data[9] ^ 
						control_data[10];
	
	
	
	send_data(control_data);
}

void key_control_choose()
{
	u8 key_flag = 0x00;
	u8 i = 0x00;
	for(i = 0; i < 3; i++)
	{
		switch (i)
		{
			case 0:
					key_row1_low;
					key_row2_high;
					key_row3_high;
					key_control_P24();
					break;
			case 1:
					key_row1_high;
					key_row2_low;
					key_row3_high;
					key_control_P33();
					break;
			case 2:
					key_row1_high;
					key_row2_high;
					key_row3_low;
					key_control_P31();
					break;
		}

	}
	CLR_WDT;
	key_flag = check_key_unvalid();	//检测是否出现无效按键
	
	if(key_flag)
	{
		clear_key();		//按键无效清除按键
		recover_key_flag();	//恢复上次有效按键
	}
	else
	{
		for(i = 0; i < 6; i++)
		{
			key_status[i] = 0x00;
		}
		record_valid_key();	//记录本次有效按键
	}
	
	key_Joystick_choose();	//摇杆控制
	CLR_WDT;
	key_choose_data();		
	clear_key();
}

u8 check_key_unvalid()
{
	u8 i = 0;
	u8 j = 0;
	u8 k = 0;
	for(i = 0; i < 3; i++)
	{
		for(j = 0; j < 6; j++)
		{
			if(i == 0)
			{
				if(key[i][j] && key[i + 1][j])	
				{
					for(k = j + 1; k < 6; k++)
					if(key[i][k] || key[i + 1][k])
					{
						return 1;
					}
				}
				
				if(key[i][j] && key[i + 2][j])	
				{
					for(k = j + 1; k < 6; k++)
					if(key[i][k] || key[i + 2][k])
					{
						return 1;
					}
				}
			}
			else if(i == 1)
			{
				if(key[i][j] && key[i + 1][j])	
				{
					for(k = j + 1; k < 6; k++)
					if(key[i][k] || key[i + 1][k])
					{
						return 1;
					}
				}
			}
		}
	}	
	return 0;
}

void record_valid_key(void)
{
	u8 i = 0;
	u8 j = 0;
	u8 z = 0;
	for(i = 0; i < 3; i++)
	{
		for(j = 0; j < 6; j++)
		{
			if(z > 6)
			{
				break;
			}
			
			if(key[i][j])
			{
				key_status[z] =	(i << 4) + j;
				if(key_status[z] == 0x00)
				{
					key_status[z] = 0xf0;
				}
				z++;
			}
			
		}
	}
}

void recover_key_flag(void)
{
	u8 z = 0;
	u8 i = 0;
	u8 j = 0;
	for(z = 0; z < 6; z++)
	{
		if(key_status[z] == 0x00)
		{
			break;
		}
		if(key_status[z] == 0xf0)
		{
			key[0][0] = 1;
		}
		else
		{
			i = (key_status[z] >> 4) & 0x0f;
			j = key_status[z] & 0x0f;
			key[i][j] = 1;
		}
	}
}
void clear_key()
{
	u8 i = 0;
	u8 j = 0;
	key_18 = 0;key_19 = 0;key_20 = 0;key_21 = 0;
	
	key_22 = 0;key_23 = 0;key_24 = 0;key_25 = 0;

	for(i = 0; i < 3; i++)
	{
		for(j = 0; j < 6; j++)
		{
			key[i][j] = 0;
		}
	}

}

void key_Joystick_choose(void)
{
	u8 i = 0x00;

	LF = count_adc_percent(0x01,2);
	LB = count_adc_percent(0x01,1);
	LL = count_adc_percent(0x02,3);
	LR = count_adc_percent(0x02,4);
	//delay_1ms(2);
	
	RF = count_adc_percent(0x03,6);
	RB = count_adc_percent(0x03,5);
	RL = count_adc_percent(0x04,7);
	RR = count_adc_percent(0x04,8);
	//delay_1ms(2);
	
/*
	UART0_TX_DAT(LF);
	UART0_TX_DAT(LB);
	UART0_TX_DAT(LL);
	UART0_TX_DAT(LR);
	
	UART0_TX_DAT(RF);
	UART0_TX_DAT(RB);
	UART0_TX_DAT(RL);
	UART0_TX_DAT(RR);
	delay_1ms(200);
*/	
	if(LR)
	{
		key_18 = 1;
	}
	else if(LL)
	{
		key_19 = 1;
	}

	if(LF)
	{
		key_20 = 1;
	}
	else if(LB)
	{
		key_21 = 1;
	}

	if(RR)
	{
		key_22 = 1;
	}
	else if(RL)
	{
		key_23 = 1;
	}

	if(RF)
	{
		key_24 = 1;
	}
	else if(RB)
	{
		key_25 = 1;
	}

	CLR_WDT;
}

void key_control_P24()
{
	if(key_list1 == 0)
	{
		delay_1ms(delay_time);
		if(key_list1 == 0)
		{
			key[0][0] = 1;
			//key_1 = 1;
		}
	}
	
	if(key_list2 == 0)
	{
		delay_1ms(delay_time);
		if(key_list2 == 0)
		{
			key[0][1] = 1;
			//key_4 = 1;
		}
	}
	
	if(key_list3 == 0)
	{
		delay_1ms(delay_time);
		if(key_list3 == 0)
		{
			key[0][2] = 1;
			//key_7 = 1;
		}
	}
	
	if(key_list4 == 0)
	{
		delay_1ms(delay_time);
		if(key_list4 == 0)
		{
			key[0][3] = 1;
			//key_9 = 1;
		}
	}
	
	if(key_list5 == 0)
	{
		delay_1ms(delay_time);
		if(key_list5 == 0)
		{
			key[0][4] = 1;
			//key_12 = 1;
		}
	}
	
	if(key_list6 == 0)
	{
		delay_1ms(delay_time);
		if(key_list6 == 0)
		{
			key[0][5] = 1;
			//key_15 = 1;
		}
	}
}

void key_control_P33()
{
	if(key_list1 == 0)
	{
		delay_1ms(delay_time);
		if(key_list1 == 0)
		{
			key[1][0] = 1;
			//key_2 = 1;
		}
	}
	
	if(key_list2 == 0)
	{
		delay_1ms(delay_time);
		if(key_list2 == 0)
		{
			key[1][1] = 1;
			//key_5 = 1;
		}
	}
	
	
	if(key_list4 == 0)
	{
		delay_1ms(delay_time);
		if(key_list4 == 0)
		{
			key[1][3] = 1;
			//key_10 = 1;
		}
	}
	
	if(key_list5 == 0)
	{
		delay_1ms(delay_time);
		if(key_list5 == 0)
		{
			key[1][4] = 1;
			//key_13 = 1;
		}
	}
	
	if(key_list6 == 0)
	{
		delay_1ms(delay_time);
		if(key_list6 == 0)
		{
			key[1][5] = 1;
			//key_16 = 1;
		}
	}
}

void key_control_P31()
{
	if(key_list1 == 0)
	{
		delay_1ms(delay_time);
		if(key_list1 == 0)
		{
			key[2][0] = 1;
			//key_3 = 1;
		}
	}
	
	if(key_list2 == 0)
	{
		delay_1ms(delay_time);
		if(key_list2 == 0)
		{
			key[2][1] = 1;
			//key_6 = 1;
		}
	}
	
	if(key_list3 == 0)
	{
		delay_1ms(delay_time);
		if(key_list3 == 0)
		{
			key[2][2] = 1;
			//key_8 = 1;
		}
	}
	
	if(key_list4 == 0)
	{
		delay_1ms(delay_time);
		if(key_list4 == 0)
		{
			key[2][3] = 1;
			//key_11 = 1;
		}
	}
	
	if(key_list5 == 0)
	{
		delay_1ms(delay_time);
		if(key_list5 == 0)
		{
			key[2][4] = 1;
			//key_14 = 1;
		}
	}
	
	if(key_list6 == 0)
	{
		delay_1ms(delay_time);
		if(key_list6 == 0)
		{
			key[2][5] = 1;
			//key_17 = 1;
		}
	}
}
