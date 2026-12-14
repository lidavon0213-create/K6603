
#include <stdint.h>
#include <stdio.h>
#define u8 uint8_t
#define u16 uint16_t
#define pdata
#define xdata
#define DEF_SET_BIT0 1
#define DEF_SET_BIT1 2
#define DEF_SET_BIT2 4
#define DEF_SET_BIT3 8
#define DEF_SET_BIT4 16
#define DEF_SET_BIT5 32
#define DEF_SET_BIT6 64
#define DEF_SET_BIT7 128

#define TMR2_EN ((void)0)
#define TMR2_DIS ((void)0)
u16 min_cnt;
u8 send_data_len, key[16], LF,LB,LL,LR,RF,RB,RL,RR,L2,R2,continuous_flag;
u8 frame[40], frame_length;
void UART0_TX_DAT(u8 value) { frame[frame_length++] = value; }
void choose_mode(u8, u8 *);
void Dinput_data_mode1(u8 *,u8);
void Dinput_data_mode2(u8 *,u8);
void Xinput_data_mode(u8 *,u8);
void Android_data_mode(u8 *,u8);
void PS3_data_mode_27(u8 *,u8);




extern pdata u16 min_cnt;
extern u8 send_data_len;



pdata u8 data_adc_num1 = 0;
pdata u8 data_adc_num2 = 0;

pdata u16 Dinput_ADC = 0x00; 

pdata u8 mode = 0x01;
pdata u8 mode_touch_flag = 0x00;

pdata u8 time_status = 0;
pdata u8 input_status = 1;
pdata u8 input_status_1 = 1;

void choose_mode_value()
{
	
	if(mode_touch_flag)
	{
		TMR2_EN;
		time_status = 1;	//按下标志
		//printf("CCC\n");
	}
	else if(time_status)
	{
		TMR2_DIS;//定时器关闭
		min_cnt = 0x00;
		time_status = 0x00;	
		input_status = 1;
		input_status_1 = 1;
		//printf("DDD\n");
	}
	
	if(min_cnt > 3 && input_status)//大于5s
	{
		if(mode == 0x01)
		{
			mode = 0x03;
		}
		else if(mode == 0x02)
		{
			mode = 0x04;
		}
		else if(mode == 0x03)
		{
			mode = 0x04;
		}
		else
		{
			mode = 0x01;
		}
		
		mode_touch_flag = 0;
		input_status = 0;
		//printf("EEE\n");
	}
	
	if(mode_touch_flag && (mode != 0x01) && input_status_1)
	{
		if(mode == 0x02)
		{
			mode = 0x03;
			//printf("fff\n");
		}
		else if(mode == 0x03)
		{
			mode = 0x02;
			//printf("ggg\n");
		}
		input_status_1 = 0;
	}

	mode_touch_flag = 0;
}
	


void choose_mode(u8 mode_value,u8* data_buff)
{

	if(mode_value == 0x01)
	{
		Xinput_data_mode(data_buff, 14);
	}
	else if(mode_value == 0x02)
	{
		Dinput_data_mode1(data_buff, 8);
	}
	else if(mode_value == 0x03)
	{
		Dinput_data_mode2(data_buff, 8);
	}
	else if(mode_value == 0x04)
	{
		Android_data_mode(data_buff,8);

	}
	else if(mode_value == 0x05)	//PS3
	{
		//PS3_data_mode(data_buff,10);
		PS3_data_mode_27(data_buff,27);//PS3_data_mode_27(data_buff,7);//
		
	}
		
}
void send_data(u8* data_buff,u8 send_length)
{
	u8 i = 0x00;
	u8 CRC = 0x00;
	for(i = 0; i < send_length; i++)
	{
		CRC ^= data_buff[i];
	}

	UART0_TX_DAT(0xAA);
	UART0_TX_DAT(mode);
	UART0_TX_DAT(continuous_flag);
	
	for(i = 0; i < send_length; i++)
	{
		UART0_TX_DAT(data_buff[i]);
	}
	
	UART0_TX_DAT(CRC);
	//UART0_TX_DAT(0xCC);
	
}

void Dinput_data_mode1(u8* data_buff,u8 length)
{
	data_buff[0] = 0x80;data_buff[1] = 0x80;data_buff[2] = 0x00;data_buff[3] = 0x80;data_buff[4] = 0x80;data_buff[5] = 0x08;	//默认值
		
	if(LF)
	{
		data_buff[1] =  0x80 - LF;
	}
	if(LB)
	{
		data_buff[1] =  0x7F + LB;
	}
	if(LR)
	{
		data_buff[0] =  0x7F + LR;
	} 
	if(LL)
	{
		data_buff[0] =  0x80 - LL;
	}

	if(RF == 128)	//Y
	{
		data_buff[5] |= DEF_SET_BIT4;
	}
	if(RB == 128)	//A
	{
		data_buff[5] |= DEF_SET_BIT6;
	}
	if(RR == 128)	//B
	{
		data_buff[5] |= DEF_SET_BIT5;
	}
	if(RL == 128)	//X
	{
		data_buff[5] |= DEF_SET_BIT7;
	}

	if(key[8])	//上
	{
		data_buff[1] = 0x00;
	}
	if(key[10])	//右
	{
		data_buff[0] = 0xff;
	}
	if(key[9])	//下
	{
		data_buff[1] = 0xff;
	}
	if(key[11])	//左
	{
		data_buff[0] = 0x00;
	}

	if(key[15])	//Y BU
	{
		data_buff[5] |= DEF_SET_BIT4;
	}
	if(key[3])	//A BD
	{
		data_buff[5] |= DEF_SET_BIT6;
	}
	if(key[14])	//B BR
	{
		data_buff[5] |= DEF_SET_BIT5;
	}
	if(key[7])	//X BL
	{
		data_buff[5] |= DEF_SET_BIT7;
	}

	if(key[1])//SELECT
	{
		data_buff[6] |= DEF_SET_BIT4;
	}

	if(key[5])//START
	{
		data_buff[6] |= DEF_SET_BIT5;
	}

	if(L2)
	{
		data_buff[6] |= DEF_SET_BIT2;
	}

	if(key[2])	//R1
	{
		data_buff[6] |= DEF_SET_BIT1;
	}
	if(R2)
	{
		data_buff[6] |= DEF_SET_BIT3;
	}

/*
	if(key[0])	//L1
	{
		data_buff[6] |= DEF_SET_BIT0;
	}
*/
	if(key[4])	//左摇杆按键
	{
		data_buff[6] |=  DEF_SET_BIT6;
	}
	if(key[6])	//右摇杆按键
	{
		data_buff[6] |=  DEF_SET_BIT7;
	}

	send_data(data_buff,length);//send_data(data_buff,length);
	//CLR_data_buff(data_buff,length);
}


void Dinput_data_mode2(u8* data_buff,u8 length)
{
	data_buff[0] = 0x80;data_buff[1] = 0x80;data_buff[2] = 0x00;data_buff[3] = 0x80;data_buff[4] = 0x80;data_buff[5] = 0x08;	//默认值

	if(LF)
	{
		data_buff[1] =  0x80 - LF;
	}
	if(LB)
	{
		data_buff[1] =  0x7F + LB;
	}
	if(LR)
	{
		data_buff[0] =  0x7F + LR;
	}
	if(LL)
	{
		data_buff[0] =  0x80 - LL;
	}


	if(RF)	
	{
		data_buff[4] =  0x80 - RF;

	}
	if(RB)	
	{
		data_buff[4] =  0x7F + RB;

	}
	if(RR)	
	{
		data_buff[3] =  0x7F + RR;

	}
	if(RL)	
	{
		data_buff[3] =  0x80 - RL;
	}

	if(key[8])	//上
	{
		data_buff[5] =  0x00;
	}
	if(key[10])	//右
	{
		data_buff[5] =  0x02;
	}
	if(key[9])	//下
	{
		data_buff[5] =  0x04;
	}
	if(key[11])	//左
	{
		data_buff[5] =  0x06;
	}

	if(key[8] && key[10])	//上 右
	{
		data_buff[5] = 0x01;
	}
	if(key[8] && key[11])	//上 左
	{
		data_buff[5] = 0x07;
	}
	if(key[9] && key[10])	//下 右
	{
		data_buff[5] = 0x03;
	}
	if(key[9] && key[11])	//下 左
	{
		data_buff[5] = 0x05;
	}

	if(key[15])	//Y BU
	{
		data_buff[5] |= DEF_SET_BIT4;
	}
	if(key[3])	//A BD
	{
		data_buff[5] |= DEF_SET_BIT6;
	}
	if(key[14])	//B BR
	{
		data_buff[5] |= DEF_SET_BIT5;
	}
	if(key[7])	//X BL
	{
		data_buff[5] |= DEF_SET_BIT7;
	}


	if(key[1])//SELECT
	{
		data_buff[6] |= DEF_SET_BIT4;
	}

	if(key[5])//START
	{
		data_buff[6] |= DEF_SET_BIT5;
	}
/*
	if(key[0])	//L1
	{
		data_buff[6] |= DEF_SET_BIT0;
	}
*/
	if(L2)
	{
		data_buff[6] |= DEF_SET_BIT2;
	}


	if(key[2])	//R1
	{
		data_buff[6] |= DEF_SET_BIT1;
	}
	if(R2)
	{
		data_buff[6] |= DEF_SET_BIT3;
	}
	


	if(key[4])	//左摇杆按键
	{
		data_buff[6] |=  DEF_SET_BIT6;
	}
	if(key[6])	//右摇杆按键
	{
		data_buff[6] |=  DEF_SET_BIT7;
	}

	send_data(data_buff,length);
	//CLR_data_buff(data_buff,length);
}


void Xinput_data_mode(u8 * data_buff, u8 length)
{
	data_buff[0] = 0x00; data_buff[1] = 0x14;data_buff[19] = 0x00;

	if(key[8])	//上
	{
		data_buff[2] |= DEF_SET_BIT0;
	}
	if(key[10])	//右
	{
		data_buff[2] |= DEF_SET_BIT3;
	}
	if(key[9])	//下
	{
		data_buff[2] |= DEF_SET_BIT1;
	}
	if(key[11])	//左
	{
		data_buff[2] |= DEF_SET_BIT2;
	}

	if(key[15])	//Y BU
	{
		data_buff[3] |= DEF_SET_BIT7;
	}
	if(key[3])	//A BD
	{
		data_buff[3] |= DEF_SET_BIT4;
	}
	if(key[14])	//B BR
	{
		data_buff[3] |= DEF_SET_BIT5;
	}
	if(key[7])	//X BL
	{
		data_buff[3] |= DEF_SET_BIT6;
	}

	if(key[4])	//左摇杆按键
	{
		data_buff[2] |=  DEF_SET_BIT6;

	}
	if(key[6])	//右摇杆按键
	{
		data_buff[2] |=  DEF_SET_BIT7;
		//printf("ccc\n");
	}
/*
	if(key[1])	//SELECT
	{
		data_buff[2] |= DEF_SET_BIT5;
	}
	if(key[5])	//START
	{
		data_buff[2] |= DEF_SET_BIT4;
	}
*/
	if(key[12])	//Mode
	{
		data_buff[3] |= DEF_SET_BIT2;
	}
/*
	if(L2)
	{
		data_buff[4] = L2;
	}

	if(R2)
	{
		data_buff[5] = R2;
	}
*/


	if(key[2])	//R1
	{
		data_buff[3] |= DEF_SET_BIT1;
	}
/*

	if(key[0])	//L1
	{
		data_buff[3] |= DEF_SET_BIT0;
	}
*/	

	if(LF)
	{
		data_buff[9] = LF - 1;
		if(LF == 0x80)
		{
			data_buff[8] = 0xFF;
		}
		else
		{
			data_buff[8] = 0x00;
		}

	}
	if(LB)
	{
		data_buff[8] = 0x00;
		data_buff[9] = 0xFF - LB + 1;
	}
	if(LR)
	{
		data_buff[7] = LR - 1;
		if(LR == 0x80)
		{
			data_buff[6] = 0xFF;
		}
		else
		{
			data_buff[6] = 0x00;
		}
	}
	if(LL)
	{
		data_buff[6] = 0x00;
		data_buff[7] = 0xFF - LL + 1;
	}

	if(RF)
	{
		data_buff[13] = RF - 1;
		if(RF == 0x80)
		{
			data_buff[12] = 0xFF;
		}
		else
		{
			data_buff[12] = 0x00;
		}

	}
	if(RB)
	{
		data_buff[12] = 0x00;
		data_buff[13] = 0xFF - RB + 1;
	}
	if(RR)
	{
		data_buff[11] = RR - 1;
		if(RR == 0x80)
		{
			data_buff[10] = 0xFF;
		}
		else
		{
			data_buff[10] = 0x00;
		}
		
	}
	if(RL)
	{
		data_buff[10] = 0x00;
		data_buff[11] = 0xFF - RL + 1;
	}
	send_data(data_buff,length);

}

void Android_data_mode(u8 * data_buff, u8 length)
{
	data_buff[1] = 0x80;data_buff[2] = 0x80;data_buff[3] = 0x80;data_buff[4] = 0x80;

	data_buff[0] = 0x07;data_buff[5] = 0x0F;
	if(LF)
	{
		data_buff[2] =  0x80 - LF;
	}
	if(LB)
	{
		data_buff[2] =  0x7F + LB;
	}
	if(LR)
	{
		data_buff[1] =  0x7F + LR;
	}
	if(LL)
	{
		data_buff[1] =  0x80 - LL;
	}

	if(RF)
	{
		data_buff[4] =  0x80 - RF;
	}
	if(RB)
	{
		data_buff[4] =  0x7F + RB;
	}
	if(RR)
	{
		data_buff[3] =  0x7F + RR;
	}
	if(RL)
	{
		data_buff[3] =  0x80 - RL;
	}

	if(key[8])	//上
	{
		data_buff[5] = 0x00;
	}
	if(key[10])	//右
	{
		data_buff[5] = 0x02;
	}
	if(key[9])	//下
	{
		data_buff[5] = 0x04;
	}
	if(key[11])	//左
	{
		data_buff[5] = 0x06;
	}

	if(key[8] && key[10])	//上 右
	{
		data_buff[5] = 0x01;
	}
	if(key[8] && key[11])	//上 左
	{
		data_buff[5] = 0x07;
	}
	if(key[9] && key[10])	//下 右
	{
		data_buff[5] = 0x03;
	}
	if(key[9] && key[11])	//下 左
	{
		data_buff[5] = 0x05;
	}

	if(key[15])	//Y BU
	{
		data_buff[6] |= DEF_SET_BIT4;
	}
	if(key[3])	//A BD
	{
		data_buff[6] |= DEF_SET_BIT0;
	}
	if(key[14])	//B BR
	{
		data_buff[6] |= DEF_SET_BIT1;
	}
	if(key[7])	//X BL
	{
		data_buff[6] |= DEF_SET_BIT3;
	}
/*
	if(L2)
	{
		data_buff[7] |= DEF_SET_BIT0;
		//data_buff[9] = 0xFF;
		data_buff[9] = L2;
	}
	
	if(R2)
	{
		data_buff[7] |= DEF_SET_BIT1;
		//data_buff[8] = 0XFF;
		data_buff[8] = R2;
	}
*/

/*
	if(key[0])	//L1
	{
		data_buff[6] |= DEF_SET_BIT6;
	}
*/	
	if(key[2])	//R1
	{
		data_buff[6] |= DEF_SET_BIT7;
	}


/*
	if(key[5])	//START
	{
		data_buff[7] |= DEF_SET_BIT3;
	}
	if(key[1])	//SELECT
	{
		data_buff[7] |= DEF_SET_BIT2;
	}
*/
	if(key[4])	//左摇杆按键
	{
		data_buff[7] |=  DEF_SET_BIT5;
	}
	if(key[6])	//右摇杆按键
	{
		data_buff[7] |=  DEF_SET_BIT6;
	}
	if(key[12])	//mode按键
	{
		data_buff[7] |= DEF_SET_BIT4;
	}
	send_data(data_buff,length);//send_data(data_buff,length); 
	
}


void PS3_data_mode_27(u8* data_buff,u8 length)
{
	//data_buff[6] = 0x80;data_buff[7] = 0x80;data_buff[8] = 0x80;data_buff[9] = 0x80;
	data_buff[20] = 0x02;data_buff[22] = 0x02;data_buff[24] = 0x02;data_buff[26] = 0x02;
	data_buff[2] = 0x0F;
	data_buff[3] = 0x7F;data_buff[4] = 0x7F;
	data_buff[5] = 0x7F;data_buff[6] = 0x7F;
	if(key[4])	//左摇杆按键
	{
		data_buff[1] |=  DEF_SET_BIT2;
	}
	if(key[6])	//右摇杆按键
	{
		data_buff[1] |=  DEF_SET_BIT3;
	}
/*
	if(key[1])	//SELECT
	{
		data_buff[1] |= DEF_SET_BIT0;
	}
	if(key[5])	//START
	{
		data_buff[1] |= DEF_SET_BIT1;
	}
*/
	if(key[12])	//mode按键
	{
		data_buff[1] |= DEF_SET_BIT4;
	}
	
	if(key[8])	//上
	{
		data_buff[2] = 0x00;
	}
	if(key[10])	//右
	{
		data_buff[2] = 0x02;
	}
	if(key[9])	//下
	{
		data_buff[2] = 0x04;
	}
	if(key[11])	//左
	{
		data_buff[2] = 0x06;
	}

	if(key[8] && key[10])	//上 右
	{
		data_buff[2] = 0x01;
	}
	if(key[8] && key[11])	//上 左
	{
		data_buff[2] = 0x07;
	}
	if(key[9] && key[10])	//下 右
	{
		data_buff[2] = 0x03;
	}
	if(key[9] && key[11])	//下 左
	{
		data_buff[2] = 0x05;
	}

	if(key[15])	//Y BU
	{
		data_buff[0] |= DEF_SET_BIT3;
	}
	if(key[3])	//A BD
	{
		data_buff[0] |= DEF_SET_BIT1;
	}
	if(key[14])	//B BR
	{
		data_buff[0] |= DEF_SET_BIT2;
	}
	if(key[7])	//X BL
	{
		data_buff[0] |= DEF_SET_BIT0;
	}
/*
	if(key[0])	//L1
	{
		data_buff[0] |= DEF_SET_BIT4;
		data_buff[15] = 0xFF;
	}
*/

	if(key[2])	//R1
	{
		data_buff[0] |= DEF_SET_BIT5;
		data_buff[16] = 0xFF;
	}

/*
	if(L2)
	{
		data_buff[0] |= DEF_SET_BIT6;
		data_buff[17] = L2;
	}

	if(R2)
	{
		data_buff[0] |= DEF_SET_BIT7;
		data_buff[18] = R2;
	}
*/


	if(LF)
	{
		data_buff[4] =  0x80 - LF;
	}
	if(LB)
	{
		data_buff[4] =  0x7F + LB;
	}
	if(LR)
	{
		data_buff[3] =  0x7F + LR;
	}
	if(LL)
	{
		data_buff[3] =  0x80 - LL;
	}

	if(RF)
	{
		data_buff[6] =  0x80 - RF;
	}
	if(RB)
	{
		data_buff[6] =  0x7F + RB;
	}
	if(RR)
	{
		data_buff[5] =  0x7F + RR;
	}
	if(RL)
	{
		data_buff[5] =  0x80 - RL;
	}
	
	send_data(data_buff,length); 
}


void CLR_data_buff(u8* data_buff,u8 length)
{
	u8 i = 0;
	for(i = 0; i < length; i++)
	{
		data_buff[i] = 0x00;
	}
}

static uint32_t seed = 17;
static u8 next(void) { seed=seed*1664525u+1013904223u; return seed>>24; }
int main(void)
{
    unsigned int i,j,m;
    u8 buffer[30];
    for (i=0;i<10028;i++)
    {
        for(j=0;j<16;j++) { key[j]=0; }
        LF=LB=LL=LR=RF=RB=RL=RR=L2=R2=continuous_flag=0;
        if(i>=1 && i<=16) { key[i-1]=1; }
        if(i==17) { L2=255; }
        if(i==18) { R2=255; }
        if(i==19) { continuous_flag=0xBB; }
        if(i==20) { LF=128; }
        if(i==21) { LB=128; }
        if(i==22) { LL=128; }
        if(i==23) { LR=128; }
        if(i==24) { RF=128; }
        if(i==25) { RB=128; }
        if(i==26) { RL=128; }
        if(i==27) { RR=128; }
        if(i>=28)
        {
            for(j=0;j<16;j++) { key[j]=next()&1; }
            LF=next()%129; LB=next()%129; LL=next()%129; LR=next()%129;
            RF=next()%129; RB=next()%129; RL=next()%129; RR=next()%129;
            L2=next(); R2=next(); continuous_flag=(next()&1) ? 0xBB : 0;
        }
        for(m=1;m<=5;m++)
        {
            for(j=0;j<30;j++) { buffer[j]=(i>=28 && (i&1)) ? next() : 0; }
            frame_length=0;
            mode=m;
            choose_mode(m,buffer);
            putchar(frame_length);
            fwrite(frame,1,frame_length,stdout);
            fwrite(buffer,1,30,stdout);
        }
    }
    return 0;
}
