#include "data.h"



u8 data_adc_num1 = 0;
u8 data_adc_num2 = 0;


extern u8 send_data_len;


void send_data(u8* data_buff)
{
	u8 i = 0x00;
	//u8 j = 0x00;
	for(i = 0; i < send_data_len; i++)
	{
		UART0_TX_DAT(data_buff[i]);
		//j++;j++;
	}
}
