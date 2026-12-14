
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

u8 key[16],LF,LB,LL,LR,RF,RB,RL,RR,L2,R2,continuous_flag;
u8 L_Trigger,R_Trigger,trigger_calls;
u8 count_adc_percent(u8 channel,u8 direction) { return channel*10+direction; }
u8 Trigger_Percent_L2(u8 channel,u8 trigger) { trigger_calls++; return 111; }
u8 Trigger_Percent_R2(u8 channel,u8 trigger) { trigger_calls++; return 222; }
void key_Joystick_choose(void)
{
	u8 i = 0x00;

	LF = count_adc_percent(0x01, 2);
	LB = count_adc_percent(0x01, 1);
	LL = count_adc_percent(0x02, 3);
	LR = count_adc_percent(0x02, 4);

	RF = count_adc_percent(0x04, 6);
	RB = count_adc_percent(0x04, 5);
	RL = count_adc_percent(0x03, 7);
	RR = count_adc_percent(0x03, 8);

	// L2 = Trigger_Percent_L2(0x05,L_Trigger);
	// R2 = Trigger_Percent_R2(0x06,R_Trigger);
}void clear_key()
{
	u8 i = 0;

	for (i = 0; i < 16; i++)
	{
		key[i] = 0;
	}

	L2 = 0x00;
	R2 = 0x00;
	continuous_flag = 0x00;
}
int main(void)
{
    unsigned int j;
    L2=R2=continuous_flag=0; trigger_calls=0;
    key_Joystick_choose();
    printf("%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u\n",LF,LB,LL,LR,RF,RB,RL,RR,L2,R2,trigger_calls);
    for(j=0;j<16;j++) { key[j]=1; }
    L2=R2=255; continuous_flag=0xBB;
    clear_key();
    for(j=0;j<16;j++) { putchar(key[j]); }
    printf("%u,%u,%u\n",L2,R2,continuous_flag);
    return 0;
}
