#ifndef __INIT_H__
#define __INIT_H__

#include "lib_uart0.h"
#include "uart_rx.h"
#include "common.h"
#include "Init.h"
#include "user_com.h"
#include "Inc_mcu.h"

void PORT_Init(void);
void UART_Init(void);
void UART_Rx_Init(void);
void ADC_Init(void);
void system_init(void);
void tim3_init(void);
void tim2_init(void);
void tim1_init(void);
void clr_port(void);
void PORT_init_new(void);

#endif
