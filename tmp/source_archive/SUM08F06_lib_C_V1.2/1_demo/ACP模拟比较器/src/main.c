/*********************************************************
*Copyright (C)
*文件名:
*作  者:
*版  本:	V1.00
*日  期:
*描  述:
*备  注:
**********************************************************/
#include "main.h"
#include "lib_iap.h"
U8   step_cnt;
U8   err_flag;
unsigned int add_data;
/*********************************************************
函数名:	void main(void)
描  述:
输入值: 无
输出值: 无
返回值: 无
**********************************************************/

void main()
{
	step_cnt = 0x00;
	err_flag = 0x00;
	while(1)
	{

		add_data = 0;
		CLR_WDT;
//STEP 1 vref 1.6v set
		P0 = 0x10;  //step 1
		P0_OE = 0xf0;
		P2_OE = 0X20;
		ACP_INT_EN;      //中断使能
		INT4_EN;         //所属中断使能
		GIE_EN;	         //总中断使能，进中断P21翻转

		ACP_CMP_15;      //N端比较来自于内部VREF，比较电压1.5V
		VREF_EN;         //vref使能
		ACP_NS_VREF;     //选择VREF为负端参考
		ACP_PS_P20;      //正端为P20
		P14_FUN_ACPO;	   //P14是比较结果输出，需将P14设置为改功能并设置为输出
		P14_OUT_EN;		   //
		ACP_EN; 		     //模拟比较器使能
		key_bit();
//step1 end

//STEP2  vref P07 VS P10
		P0 = 0x20;  //step 1
		P0_OE = 0x70;
		P2_OE = 0X20;

		ACP_NS_P10;      //负端设置为P10
		ACP_PS_P07;      //正端设置为P07
		key_bit();

	}
}


