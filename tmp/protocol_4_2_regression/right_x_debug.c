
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

	if (mode_touch_flag)
	{
		TMR2_EN;
		time_status = 1; // 按下标志
						 // printf("CCC\n");
	}
	else if (time_status)
	{
		TMR2_DIS; // 定时器关闭
		min_cnt = 0x00;
		time_status = 0x00;
		input_status = 1;
		input_status_1 = 1;
		// printf("DDD\n");
	}

	if (min_cnt > 3 && input_status) // 大于5s
	{
		if (mode == 0x01)
		{
			mode = 0x03;
		}
		else if (mode == 0x02)
		{
			mode = 0x04;
		}
		else if (mode == 0x03)
		{
			mode = 0x04;
		}
		else
		{
			mode = 0x01;
		}

		mode_touch_flag = 0;
		input_status = 0;
		// printf("EEE\n");
	}

	if (mode_touch_flag && (mode != 0x01) && input_status_1)
	{
		if (mode == 0x02)
		{
			mode = 0x03;
			// printf("fff\n");
		}
		else if (mode == 0x03)
		{
			mode = 0x02;
			// printf("ggg\n");
		}
		input_status_1 = 0;
	}

	mode_touch_flag = 0;
}

void choose_mode(u8 mode_value, u8 xdata *data_buff)
{

	if (mode_value == 0x01)
	{
		Xinput_data_mode(data_buff, 14);
	}
	else if (mode_value == 0x02)
	{
		Dinput_data_mode1(data_buff, 8);
	}
	else if (mode_value == 0x03)
	{
		Dinput_data_mode2(data_buff, 8);
	}
	else if (mode_value == 0x04)
	{
		Android_data_mode(data_buff, 10);
	}
	else if (mode_value == 0x05) // PS3
	{
		// PS3_data_mode(data_buff,10);
		PS3_data_mode_27(data_buff, 27);
	}
}
void send_data(u8 xdata *data_buff, u8 send_length)
{
	u8 i = 0x00;
	u8 CRC = 0x00;
	for (i = 0; i < send_length; i++)
	{
		CRC ^= data_buff[i];
	}
	UART0_TX_DAT(0xAA);
	UART0_TX_DAT(mode);
	/* 与 4.2 一致：第三字节是 TURBO 标志，不参与数据区异或校验。 */
	UART0_TX_DAT(continuous_flag);

	for (i = 0; i < send_length; i++)
	{
		UART0_TX_DAT(data_buff[i]);
	}

	UART0_TX_DAT(CRC);
}

/* 共用方向帽编码；多方向同时按下时保留原来的覆盖顺序。 */
static u8 direction_hat(u8 value)
{
	if (key[8]) // 上
	{
		value = 0x00;
	}
	if (key[10]) // 右
	{
		value = 0x02;
	}
	if (key[9]) // 下
	{
		value = 0x04;
	}
	if (key[11]) // 左
	{
		value = 0x06;
	}

	if (key[8] && key[10]) // 上 右
	{
		value = 0x01;
	}
	if (key[8] && key[11]) // 上 左
	{
		value = 0x07;
	}
	if (key[9] && key[10]) // 下 右
	{
		value = 0x03;
	}
	if (key[9] && key[11]) // 下 左
	{
		value = 0x05;
	}

	return value;
}

/* 指针依次指向横轴和纵轴；零输入保留各模式设置的中心值。 */
static void left_axes(u8 xdata *data_buff)
{
	if (LF)
	{
		data_buff[1] = 0x80 - LF;
	}
	if (LB)
	{
		data_buff[1] = 0x7F + LB;
	}
	if (LR)
	{
		data_buff[0] = 0x7F + LR;
	}
	if (LL)
	{
		data_buff[0] = 0x80 - LL;
	}
}

/* 右摇杆与左摇杆保持各自原有的正负方向优先级。 */
static void right_axes(u8 xdata *data_buff)
{
	if (RF)
	{
		data_buff[1] = 0x80 - RF;
	}
	if (RB)
	{
		data_buff[1] = 0x7F + RB;
	}
	if (RR)
	{
		data_buff[0] = 0x7F + RR;
	}
	if (RL)
	{
		data_buff[0] = 0x80 - RL;
	}
}

/* 共用双字节轴编码，保留端点处理及负方向最后覆盖的行为。 */
static void axis16(u8 xdata *axis, u8 positive, u8 negative)
{
	if (positive)
	{
		axis[1] = positive - 1;
		if (positive == 0x80)
		{
			axis[0] = 0xFF;
		}
		else
		{
			axis[0] = 0x00;
		}
	}
	if (negative)
	{
		axis[0] = 0x00;
		axis[1] = 0xFF - negative + 1;
	}
}

/* 两种 DInput 使用 4.2 的按钮位定义，不再上报 L1。 */
static u8 dinput_buttons(void)
{
	u8 value = 0U;
	if (key[1]) // SELECT
	{
		value |= DEF_SET_BIT4;
	}
	if (key[5]) // START
	{
		value |= DEF_SET_BIT5;
	}

	if (L2)
	{
		value |= DEF_SET_BIT2;
	}

	if (R2)
	{
		value |= DEF_SET_BIT3;
	}

	if (key[0]) // L1
	{
		value |= DEF_SET_BIT0;
	}
	if (key[2]) // R1
	{
		value |= DEF_SET_BIT1;
	}

	if (key[4]) // 左摇杆按键
	{
		value |= DEF_SET_BIT6;
	}
	if (key[6]) // 右摇杆按键
	{
		value |= DEF_SET_BIT7;
	}

	return value;
}

/* 两种 DInput 共用独立 A/B/X/Y 按键编码。 */
static u8 dinput_face_buttons(void)
{
	u8 value = 0U;
	if (key[15]) // Y
	{
		value |= DEF_SET_BIT4;
	}
	if (key[3]) // A
	{
		value |= DEF_SET_BIT6;
	}
	if (key[14]) // B
	{
		value |= DEF_SET_BIT5;
	}
	if (key[7]) // X
	{
		value |= DEF_SET_BIT7;
	}
	return value;
}

void Dinput_data_mode1(u8 xdata *data_buff, u8 length)
{
	data_buff[0] = 0x80;
	data_buff[1] = 0x80;
	data_buff[2] = 0x00;
	data_buff[3] = 0x80;
	data_buff[4] = 0x80;
	data_buff[5] = 0x08; // 默认值

	// 左摇杆
	left_axes(data_buff + 0);

	// 右摇杆
	if (RF == 128) // Y
	{
		data_buff[5] |= DEF_SET_BIT4;
	}
	if (RB == 128) // A
	{
		data_buff[5] |= DEF_SET_BIT6;
	}
	if (RR == 128) // B
	{
		data_buff[5] |= DEF_SET_BIT5;
	}
	if (RL == 128) // X
	{
		data_buff[5] |= DEF_SET_BIT7;
	}

	// 方向按键
	if (key[8]) // 上
	{
		data_buff[1] = 0x00;
	}
	if (key[10]) // 右
	{
		data_buff[0] = 0xff;
	}
	if (key[9]) // 下
	{
		data_buff[1] = 0xff;
	}
	if (key[11]) // 左
	{
		data_buff[0] = 0x00;
	}

	// ABXY
	data_buff[5] |= dinput_face_buttons();

	// Other
	data_buff[6] |= dinput_buttons();

	send_data(data_buff, length);
	// CLR_data_buff(data_buff,length);
}

void Dinput_data_mode2(u8 xdata *data_buff, u8 length)
{
	data_buff[0] = 0x80;
	data_buff[1] = 0x80;
	data_buff[2] = 0x00;
	data_buff[3] = 0x80;
	data_buff[4] = 0x80;
	data_buff[5] = 0x08; // 默认值

	// 左摇杆
	left_axes(data_buff + 0);

	// 右遥控
	right_axes(data_buff + 3);

	// 方向轮盘
	data_buff[5] = direction_hat(data_buff[5]);

	// ABXY
	data_buff[5] |= dinput_face_buttons();

	//
	data_buff[6] |= dinput_buttons();

	send_data(data_buff, length);
	// CLR_data_buff(data_buff,length);
}

void Xinput_data_mode(u8 xdata *data_buff, u8 length)
{
	data_buff[0] = 0x00;
	data_buff[1] = 0x14;
	data_buff[19] = 0x00;

	if (key[8]) // 上
	{
		data_buff[2] |= DEF_SET_BIT0;
	}
	if (key[10]) // 右
	{
		data_buff[2] |= DEF_SET_BIT3;
	}
	if (key[9]) // 下
	{
		data_buff[2] |= DEF_SET_BIT1;
	}
	if (key[11]) // 左
	{
		data_buff[2] |= DEF_SET_BIT2;
	}

	if (key[4]) // 左摇杆按键
	{
		data_buff[2] |= DEF_SET_BIT6;
	}
	if (key[6]) // 右摇杆按键
	{
		data_buff[2] |= DEF_SET_BIT7;
	}

	if (key[1]) // SELECT
	{
		data_buff[2] |= DEF_SET_BIT5;
	}
	if (key[5]) // START
	{
		data_buff[2] |= DEF_SET_BIT4;
	}
	if (key[12]) // Mode
	{
		data_buff[3] |= DEF_SET_BIT2;
	}

	if (L2)
	{
		data_buff[4] = L2;
	}
	if (R2)
	{
		data_buff[5] = R2;
	}

	if (key[0]) // L1
	{
		data_buff[3] |= DEF_SET_BIT0;
	}
	if (key[2]) // R1
	{
		data_buff[3] |= DEF_SET_BIT1;
	}

	if (key[15]) // Y
	{
		data_buff[3] |= DEF_SET_BIT7;
	}
	if (key[3]) // A
	{
		data_buff[3] |= DEF_SET_BIT4;
	}
	if (key[14]) // B
	{
		data_buff[3] |= DEF_SET_BIT5;
	}
	if (key[7]) // X
	{
		data_buff[3] |= DEF_SET_BIT6;
	}

	axis16(data_buff + 8, LF, LB);
	axis16(data_buff + 6, LR, LL);
	axis16(data_buff + 12, RF, RB);
	axis16(data_buff + 10, RR, RL);
	send_data(data_buff, length);
}

void Android_data_mode(u8 xdata *data_buff, u8 length)
{
	data_buff[1] = 0x80;
	data_buff[2] = 0x80;
	data_buff[3] = 0x80;
	data_buff[4] = 0x80;

	data_buff[0] = 0x07;
	data_buff[5] = 0x0F;
	left_axes(data_buff + 1); // 左摇杆

	right_axes(data_buff + 3); /// 右摇杆

	data_buff[5] = direction_hat(data_buff[5]); // 方向键

	if (key[15]) // Y
	{
		data_buff[6] |= DEF_SET_BIT4;
	}
	if (key[3]) // A
	{
		data_buff[6] |= DEF_SET_BIT0;
	}
	if (key[14]) // B
	{
		data_buff[6] |= DEF_SET_BIT1;
	}
	if (key[7]) // X
	{
		data_buff[6] |= DEF_SET_BIT3;
	}

	if (key[0]) // L1
	{
		data_buff[6] |= DEF_SET_BIT6;
	}
	if (key[2]) // R1
	{
		data_buff[6] |= DEF_SET_BIT7;
	}

	if (L2)
	{
		data_buff[7] |= DEF_SET_BIT0;
		// data_buff[9] = 0xFF;
		data_buff[9] = L2;
	}

	if (R2)
	{
		data_buff[7] |= DEF_SET_BIT1;
		// data_buff[8] = 0XFF;
		data_buff[8] = R2;
	}

	if (key[4]) // 左摇杆按键
	{
		data_buff[7] |= DEF_SET_BIT5;
	}
	if (key[6]) // 右摇杆按键
	{
		data_buff[7] |= DEF_SET_BIT6;
	}

	if (key[12]) // mode按键
	{
		data_buff[7] |= DEF_SET_BIT4;
	}
	if (key[5]) // START
	{
		data_buff[7] |= DEF_SET_BIT3;
	}
	if (key[1]) // SELECT
	{
		data_buff[7] |= DEF_SET_BIT2;
	}

	send_data(data_buff, length);
}

void PS3_data_mode_27(u8 xdata *data_buff, u8 length)
{
	// data_buff[6] = 0x80;data_buff[7] = 0x80;data_buff[8] = 0x80;data_buff[9] = 0x80;
	data_buff[20] = 0x02;
	data_buff[22] = 0x02;
	data_buff[24] = 0x02;
	data_buff[26] = 0x02;
	data_buff[2] = 0x0F;
	data_buff[3] = 0x7F;
	data_buff[4] = 0x7F;
	data_buff[5] = 0x7F;
	data_buff[6] = 0x7F;
	if (key[4]) // 左摇杆按键
	{
		data_buff[1] |= DEF_SET_BIT2;
	}
	if (key[6]) // 右摇杆按键
	{
		data_buff[1] |= DEF_SET_BIT3;
	}

	if (key[1]) // SELECT
	{
		data_buff[1] |= DEF_SET_BIT0;
	}
	if (key[5]) // START
	{
		data_buff[1] |= DEF_SET_BIT1;
	}
	if (key[12]) // mode按键
	{
		data_buff[1] |= DEF_SET_BIT4;
	}

	if (key[0]) // L1
	{
		data_buff[0] |= DEF_SET_BIT4;
		data_buff[15] = 0xFF;
	}
	if (key[2]) // R1
	{
		data_buff[0] |= DEF_SET_BIT5;
		data_buff[16] = 0xFF;
	}

	if (L2)
	{
		data_buff[0] |= DEF_SET_BIT6;
		data_buff[17] = L2;
	}
	if (R2)
	{
		data_buff[0] |= DEF_SET_BIT7;
		data_buff[18] = R2;
	}

	// 方向按键
	data_buff[2] = direction_hat(data_buff[2]);

	if (key[15]) // Y
	{
		data_buff[0] |= DEF_SET_BIT3;
	}
	if (key[3]) // A
	{
		data_buff[0] |= DEF_SET_BIT1;
	}
	if (key[14]) // B
	{
		data_buff[0] |= DEF_SET_BIT2;
	}
	if (key[7]) // X
	{
		data_buff[0] |= DEF_SET_BIT0;
	}
	if (key[2]) // R1
	{
		data_buff[0] |= DEF_SET_BIT5;
		data_buff[16] = 0xFF;
	}

	/* L1、SELECT、START 及模拟扳机与 4.2 一样不编码。 */

	left_axes(data_buff + 3); // 左摇杆

	right_axes(data_buff + 5); // 右摇杆

	send_data(data_buff, length);
}

void CLR_data_buff(u8 xdata *data_buff, u8 length)
{
	u8 i = 0;
	for (i = 0; i < length; i++)
	{
		data_buff[i] = 0x00;
	}
}


static unsigned int axis8(u8 l,u8 r)
{
    unsigned int value=128;
    if(r) {value=127+r;}
    if(l) {value=128-l;}
    return value;
}
int main(void)
{
    unsigned int l,r,md,j,k;
    unsigned int examples[5][2]={{0,0},{64,0},{128,0},{0,64},{0,128}};
    u8 buffer[30],expected_crc;
    for(l=0;l<=128;l++)
    {
        for(r=0;r<=128;r++)
        {
            for(md=1;md<=4;md++)
            {
                for(j=0;j<30;j++){buffer[j]=0;}
                for(j=0;j<16;j++){key[j]=0;}
                LF=LB=LL=LR=RF=RB=L2=R2=continuous_flag=0;
                RL=l; RR=r; mode=md; frame_length=0;
                choose_mode(md,buffer);
                if(md==1)
                {
                    unsigned int expected=0;
                    if(r){expected=(r==128)?32767:((r-1)<<8);}
                    if(l){expected=((256-l)<<8)&65535;}
                    if((buffer[10]|(buffer[11]<<8))!=expected){return 1;}
                }
                if(md==2)
                {
                    if(buffer[3]!=128 || buffer[4]!=128){return 2;}
                    if((buffer[5]&32)!=((r==128)?32:0)){return 3;}
                    if((buffer[5]&128)!=((l==128)?128:0)){return 4;}
                }
                if(md==3 || md==4)
                {
                    if(buffer[3]!=axis8(l,r) || buffer[4]!=128){return 5;}
                    if(frame[6]!=buffer[3]){return 6;}
                }
                expected_crc=0;
                for(j=3;j<frame_length-1;j++){expected_crc^=frame[j];}
                if(expected_crc!=frame[frame_length-1]){return 7;}
            }
        }
    }
    puts("66564_FRAME_CHECKS_PASSED");
    for(k=0;k<5;k++)
    {
        for(md=1;md<=4;md++)
        {
            for(j=0;j<30;j++){buffer[j]=0;}
            for(j=0;j<16;j++){key[j]=0;}
            LF=LB=LL=LR=RF=RB=L2=R2=continuous_flag=0;
            RL=examples[k][0];RR=examples[k][1];mode=md;frame_length=0;
            choose_mode(md,buffer);
            printf("RL=%u RR=%u MODE=%u RX8=%u RX16=%u FRAME=",RL,RR,md,buffer[3],buffer[10]|(buffer[11]<<8));
            for(j=0;j<frame_length;j++){printf("%02X ",frame[j]);}
            puts("");
        }
    }
    return 0;
}
