#ifndef __INIT_H__
#define __INIT_H__

#include "lib_uart0.h"
#include "common.h"
#include "Init.h"
#include "user_com.h"
#include "Inc_mcu.h"

extern unsigned char check_port_cnt;
extern unsigned char Ps3_Xinput_type;
extern volatile unsigned char light_mux_mode;


void PORT_Init(void);
void UART_Init(void);
void ADC_Init(void);
void system_init(void);
void tim3_init(void);
void tim2_init(void);
void tim1_init(void);
void clr_port(void);
void check_Ps3OrXinput(void);
void control_light(unsigned char light_type);
void light_water(void);



#endif
