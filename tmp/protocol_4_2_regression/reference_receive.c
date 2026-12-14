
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

#define Headle_Value 0x55
#define End_Value 0xAA
u8 conmonct_frist,Rx_data_buff[5],Rx_cnt,Rx_flag,pwm_status,mode,wait_light_type;
u8 timer1,timer3,enable_calls,disable_calls;
void conmonct_wait_light_enable(u8 value) { (void)value; enable_calls++; }
void conmonct_wait_light_disable(void) { disable_calls++; }
#define P15_IN_DIS ((void)0)
#define P15_OUT_EN ((void)0)
#define P15_SET ((void)0)
#define P20_IN_DIS ((void)0)
#define P20_OUT_EN ((void)0)
#define P20_SET ((void)0)
#define TMR1_EN (timer1=1)
#define TMR3_DIS (timer3=0)
#define TMR3_EN (timer3=1)








extern u8 conmonct_frist;
extern u8 Rx_data_buff[5];
extern u8 Rx_cnt;
extern u8 Rx_flag;
extern u8 pwm_status;


u8 text_mode = 0x00;

u8 L_motor_num = 0x00;
u8 R_motor_num = 0x00;

u8 before_light = 0;

void Reason_Rx_Data_Choose_Funtion(void)
{
	if (Rx_data_buff[0] == Headle_Value && Rx_data_buff[4] == End_Value)
	{
		// conmonct_wait_light_disable();

		if (Rx_data_buff[1] == 0x78) // AN
		{
			Rx_flag = 2;
			mode = 0x04;
			// UART0_TX_DAT(0xDD);
			// UART0_TX_DAT(0xDD);
			conmonct_wait_light_disable();
		}
		else if (Rx_data_buff[1] == 0x56) // PS
		{
			Rx_flag = 1;
			mode = 0x05;
			// UART0_TX_DAT(0xDD);
			// UART0_TX_DAT(0xDD);
			conmonct_wait_light_disable();
		}
		else if (Rx_data_buff[1] == 0x12) // X
		{
			Rx_flag = 2;
			mode = 0x01;
			// UART0_TX_DAT(0xDD);
			// UART0_TX_DAT(0xDD);
			conmonct_wait_light_disable();
		}
		else if (Rx_data_buff[1] == 0xCC) // disable
		{
			Rx_flag = 0;
			mode = 0x00;
			conmonct_frist = 0;
			TMR3_DIS;
			TMR1_EN;
			conmonct_wait_light_enable(wait_light_type);
			// UART0_TX_DAT(0xDD);
			// UART0_TX_DAT(0xDD);
		}
		else if (Rx_data_buff[1] == 0x34) // D1
		{

			Rx_flag = 2;
			mode = 0x02;
			// UART0_TX_DAT(mode);
			// UART0_TX_DAT(0xDD);
			conmonct_wait_light_disable();
		}
		else if (Rx_data_buff[1] == 0x9A) // D2
		{
			Rx_flag = 2;
			mode = 0x03;
			// UART0_TX_DAT(mode);
			// UART0_TX_DAT(0xDD);
			conmonct_wait_light_disable();
		}
		/*
				if(Rx_data_buff[2] == 0x01)
				{
					conmonct_frist = 1;
					mode = 0x11;
					//conmonct_wait_light_enable(wait_light_type);
					//P15_OUT_EN;P15_IN_DIS;P15_SET;

					//P20_OUT_EN;P20_IN_DIS;P20_SET;

					//TMR3_EN;
				}
		*/
		// UART0_TX_DAT(0xDD);
		// UART0_TX_DAT(0xDD);

		Rx_data_buff[4] = 0x00;
	}
}

int main(void)
{
    unsigned int command,param,invalid,initial;
    for(initial=0;initial<2;initial++)
    {
        for(command=0;command<256;command++)
        {
            for(param=0;param<3;param++)
            {
                for(invalid=0;invalid<3;invalid++)
                {
                    Rx_flag=initial ? 2 : 0; mode=3; conmonct_frist=initial;
                    timer1=1; timer3=initial; enable_calls=disable_calls=0;
                    Rx_data_buff[0]=invalid==1 ? 0 : 0x55;
                    Rx_data_buff[1]=command;
                    Rx_data_buff[2]=param==2 ? 0xFF : param;
                    Rx_data_buff[3]=0xA5;
                    Rx_data_buff[4]=invalid==2 ? 0 : 0xAA;
                    Reason_Rx_Data_Choose_Funtion();
                    printf("%u,%u,%u,%u,%u,%u,%u,%u\n",Rx_flag,mode,conmonct_frist,
                           Rx_data_buff[4],timer1,timer3,enable_calls,disable_calls);
                }
            }
        }
    }
    return 0;
}
