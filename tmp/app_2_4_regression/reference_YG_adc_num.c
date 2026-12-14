
#include <stdint.h>
#include <stdio.h>
#define u8 uint8_t
#define u16 uint16_t
#define abc_big_data 2000
#define abc_small_data 1900
u16 LFB_first_data,LLR_first_data,RFB_first_data,RLR_first_data,inputs[5];
u16 key_Joystick(u8 ch) { return inputs[ch]; }
void choose_first_data(void)
{
	LFB_first_data = key_Joystick(2);
	LLR_first_data = key_Joystick(1);
	RFB_first_data = key_Joystick(4);
	RLR_first_data = key_Joystick(3);

	if(LFB_first_data > 1950)
	{
		LFB_first_data = abc_big_data;
	}
	else
	{
		LFB_first_data = abc_small_data;
	}

	if(LLR_first_data > 1950)
	{
		LLR_first_data = abc_big_data;
	}
	else
	{
		LLR_first_data = abc_small_data;
	}

	if(RFB_first_data > 1950)
	{
		RFB_first_data = abc_big_data;
	}
	else
	{
		RFB_first_data = abc_small_data;
	}

	if(RLR_first_data > 1950)
	{
		RLR_first_data = abc_big_data;
	}
	else
	{
		RLR_first_data = abc_small_data;
	}
}


int main(void)
{
    unsigned int i,j;
    for(i=0;i<4096;i++)
    {
        for(j=1;j<=4;j++) { inputs[j]=(i+j-1)%4096; }
        choose_first_data();
        printf("%u,%u,%u,%u\n",LFB_first_data,LLR_first_data,RFB_first_data,RLR_first_data);
    }
    return 0;
}
