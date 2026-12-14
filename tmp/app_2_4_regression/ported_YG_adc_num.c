
#include <stdint.h>
#include <stdio.h>
#define u8 uint8_t
#define u16 uint16_t
#define abc_big_data 2000
#define abc_small_data 1900
u16 LFB_first_data,LLR_first_data,RFB_first_data,RLR_first_data,inputs[5];
u16 key_Joystick(u8 ch) { return inputs[ch]; }
static u16 initial_axis(u8 channel)
{
    if (key_Joystick(channel) > 1950)
    {
        return abc_big_data;
    }
    return abc_small_data;
}

void choose_first_data(void)
{
    LFB_first_data = initial_axis(2);
    LLR_first_data = initial_axis(1);
    RFB_first_data = initial_axis(4);
    RLR_first_data = initial_axis(3);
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
