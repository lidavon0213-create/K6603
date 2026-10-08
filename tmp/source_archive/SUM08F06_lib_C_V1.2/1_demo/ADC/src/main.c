/*********************************************************
*Copyright (C), 2016-2027
*文件名:	main.c
*作  者:
*版  本:	V1.00
*日  期:
*描  述:
*备  注:
**********************************************************/
#include "main.h"

uchar  tmp_cnt;
/***********************1ms延时函数*****************************/
void delay_1ms(uint q)
{
	uint i,j;
	for(i=0; i<q; i++)
		for(j=0; j<950; j++)
		{
			CLR_WDT;
		};
}

/*********************************************************
函数名:	void main()
描  述:	主函数
输入值: 无
输出值: 无
返回值: 无
**********************************************************/
void main()
{
	uint adc_data;

	delay_1ms(1);

	VREF_EN;             //ADC参考使用配置
	ADC_EN;
	ADC_RVREF25_AVG1;     //ADC 内部2.5v参考

//需要时打开
	//GIE_EN; //全局中断
	//INT5_EN;//中断使能

	while(1)
	{
		ADC_P10_AN0;	      //选择通道0
		delay_1ms(1);
		ADC_SOFT_TG;        //ADC启动
		ADC_WAIT;
		adc_data = ADC_DATA_RD();
		ADC_INT_IF_CLR;    //清中断标志位

		ADC_VDD_DIV4;      //内部1/4 vdd
		ADC_VDD_DIV4_OP;  //在使用VDD 四分之一分压时候，ADC采样时间要设置为最长，时转换时钟设置为最慢
		delay_1ms(1);
		ADC_SOFT_TG;
		while(ADC_IF==0) {};
		adc_data = ADC_DATA_RD();
		ADC_INT_IF_CLR;   //清中断标志位
	}
}


