#include "double_hit.h"

u8 double_data[10] = {0x00};	//按键连击状态

u8 double_data_flag[10] = {0x00};

bit double_flag = 0;
bit c = 0;
bit double_cnt = 0;

extern u8 key[16];	//按键触发标志

void or_double_hit(void)
{
	if(key[4] && double_data_flag[4] == 0x00)	//左摇杆按键
	{
		double_data[4] ^= 1;
		double_data_flag[4] = 1;
	}
	if(key[6] && double_data_flag[6] == 0x00)	//右摇杆按键
	{
		double_data[6] ^= 1;
		double_data_flag[6] = 1;
	}

	if(key[1] && double_data_flag[1] == 0x00)	//B
	{
		double_data[1] ^= 1;
		double_data_flag[1] = 1;
	}
	if(key[5] && double_data_flag[5] == 0x00)	//Y
	{
		double_data[5] ^= 1;
		double_data_flag[5] = 1;
	}
	if(key[7] && double_data_flag[7] == 0x00)	//X
	{
		double_data[7] ^= 1;
		double_data_flag[7] = 1;
	}
	if(key[3] && double_data_flag[3] == 0x00)	//A
	{
		double_data[3] ^= 1;
		double_data_flag[3] = 1;
	}

	if(key[0] && double_data_flag[0] == 0x00)	//L1
	{
		double_data[0] ^= 1;
		double_data_flag[0] = 1;
	}
	if(key[2] && double_data_flag[2] == 0x00)	//R1
	{
		double_data[2] ^= 1;
		double_data_flag[2] = 1;
	}
}

void clr_double_hit(void)
{
	if(key[4])	//左摇杆按键
	{
		double_data[4] = 0;
	}
	if(key[6])	//右摇杆按键
	{
		double_data[6] = 0;
	}

	if(key[1])	//B
	{
		double_data[1] = 0;
	}
	if(key[5])	//Y
	{
		double_data[5] = 0;
	}
	if(key[7])	//X
	{
		double_data[7] = 0;
	}
	if(key[3])	//A
	{
		double_data[3] = 0;
	}

	if(key[0])	//L1
	{
		double_data[0] = 0;
	}
	if(key[2])	//R1
	{
		double_data[2] = 0;
	}
}

/*
	连击功能设置和取消
*/
void  check_double_set_or_clr(void)
{
	u8 i = 0;
	u8 check_data = 0;
	if(key[15])	//连击按键 + 对应按键 = 对应按键设置连击
	{
		or_double_hit();	//first touch
		double_flag = 1;
	}
	else if(double_flag)
	{
		double_flag = 0;
		for(i = 0; i < 10; i++)
		{
			double_data_flag[i] = 0;
		}
	}

	if(key[14])	//清除按键 + 对应按键 = 取消对应按键的连击标志
	{
		clr_double_hit();
		//double_flag = 0;
	}

}

void send_double_data(void)
{
	if(double_data[4])	//左摇杆按键
	{
		key[4] = 0x00;
	}
	if(double_data[6])	//右摇杆按键
	{
		key[6] = 0x00;
	}

	if(double_data[1])	//B
	{
		key[1] = 0x00;
	}
	if(double_data[5])	//Y
	{
		key[5] = 0x00;
	}
	if(double_data[7])	//X
	{
		key[7] = 0x00;
	}
	if(double_data[3])	//A
	{
		key[3] = 0x00;
	}

	if(double_data[0])	//L1
	{
		key[0] = 0x00;
	}
	if(double_data[2])	//R1
	{
		key[2] = 0x00;
	}
}

/*
		检测设置连击按键是否按下
*/
u8 check_double_touch(void)
{
	u8 i = 0;
	for(i = 0; i < 10; i++)
	{
		if(key[i] && double_data[i])
		{
			return 1;
		}
	}
	return 0;
}
