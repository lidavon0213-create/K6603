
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

#define CLR_WDT ((void)0)
u8 Rx_flag,conmonct_frist,text_mode,before_light,wait_light_type;
u8 samples,changes,waiting,disabled;
void Reason_Rx_Data_Choose_Funtion(void) {}
void choose_mode_value(void) { changes++; }
void key_control_choose(void) { samples++; }
void conmonct_wait_light_enable(u8 value) { (void)value; waiting++; }
void conmonct_wait_light_disable(void) { disabled++; }
int main(void)
{
    unsigned int flag,connected;
    for(flag=0;flag<3;flag++)
    {
        for(connected=0;connected<2;connected++)
        {
            Rx_flag=flag; conmonct_frist=connected; text_mode=0;
            before_light=wait_light_type=1; samples=changes=waiting=disabled=0;
{
		CLR_WDT;
		Reason_Rx_Data_Choose_Funtion();
		
		/* 与 4.2 一致：收到模式命令后直接允许上报。 */
		if(Rx_flag)
		{
			CLR_WDT;
			
			if(Rx_flag == 2)	
			{
				choose_mode_value();
			} 

			key_control_choose();
		
		}
		else
		{
			conmonct_wait_light_enable(wait_light_type);
			
		}
		CLR_WDT;

		//RF_temp = Check_P05_AD();
		//printf("Data = %d \n",RF_temp);
		//Text_P05_AD();
		//L2 = Trigger_Percent_L2(0x05,L_Trigger);
		//R2 = Trigger_Percent_R2(0x06,R_Trigger);
		//delay_1ms(100);
		//delay_1ms(500);
	}
            printf("%u,%u,%u,%u,%u\n",samples,changes,waiting,disabled,conmonct_frist);
        }
    }
    return 0;
}
