/*********************************************************
*Copyright (C) 
*文件名:	Mcu_sfr.h
*作  者:	
*版  本:	V1.00
*日  期:	2020/01/06
*描  述:        寄存器定义
*备  注:	
**********************************************************/
#ifndef   __Custom_H__
#define   __Custom_H__

#define  MCU_20PIN_F06
//
/*  BYTE Registers  */
//Core Register
sfr      ACC        = 0xE0;
sfr      B          = 0xF0;
sfr      SP         = 0x81;
sfr      DPL        = 0x82;
sfr      DPH        = 0x83;
sfr      PSW        = 0xD0;
//Peripheral Register
sfr      PCON       = 0x87;

sfr      INTn_IE    = 0xE8;
sfr      INTn_IF    = 0x88;
sfr      INTn_IP    = 0xF8;
sfr      INT_IE     = 0xE8;
sfr      INT_IF     = 0x88;
sfr      INT_IP     = 0xF8;
sfr      WDT_C      = 0x84;
sfr      WDT_OP     = 0x85;
sfr      HRC_TRML   = 0x89;
sfr      HRC_TRMH   = 0x8A;
sfr      UART_TXM   = 0x86;

sfr      PORT_C0    = 0x86;


sfr      P0_OE      = 0x8B;
sfr      P1_OE      = 0x8C;
sfr      P2_OE      = 0x8D;

sfr      P0_DAT     = 0x80;
sfr      P1_DAT     = 0x90;
sfr      P2_DAT     = 0xA0;
sfr      P0         = 0x80;
sfr      P1         = 0x90;
sfr      P2         = 0xA0;

sfr      P0_PUE     = 0x8E;
sfr      P1_PUE     = 0x8F;
sfr      P2_PUE     = 0x91;

sfr      P0_PDE     = 0x92;
sfr      P1_PDE     = 0x93;
sfr      P2_PDE     = 0x94;

sfr      P1_SMITE   = 0xFB;

sfr      P0_ODE     = 0x95;
sfr      P1_ODE     = 0x96;
sfr      P2_ODE     = 0x97;

#define P0_FUNC0     *((unsigned char xdata *)(0x9130))
#define P0_FUNC1     *((unsigned char xdata *)(0x9131))
#define P0_FUNC2     *((unsigned char xdata *)(0x9132))
#define P0_FUNC3     *((unsigned char xdata *)(0x9133))

#define P1_FUNC0     *((unsigned char xdata *)(0x9134))
#define P1_FUNC1     *((unsigned char xdata *)(0x9135))
#define P1_FUNC2     *((unsigned char xdata *)(0x9136))
#define P1_FUNC3     *((unsigned char xdata *)(0x9137))

#define P2_FUNC0     *((unsigned char xdata *)(0x9138))
#ifndef  MCU_20PIN_F06
#define P2_FUNC1     *((unsigned char xdata *)(0x9139))
#define P2_FUNC2     *((unsigned char xdata *)(0x913A))
#define P2_FUNC3     *((unsigned char xdata *)(0x913B))
#endif

#ifndef  MCU_20PIN_F06
#define P3_FUNC0     *((unsigned char xdata *)(0x913C))
#define P3_FUNC1     *((unsigned char xdata *)(0x913D))
#define P3_FUNC2     *((unsigned char xdata *)(0x913E))
#define P3_FUNC3     *((unsigned char xdata *)(0x913F))
#endif

#define P0_IE        *((unsigned char xdata *)(0x9100))
#define P1_IE        *((unsigned char xdata *)(0x9101))
#define P2_IE        *((unsigned char xdata *)(0x9102))
#ifndef  MCU_20PIN_F06
#define P3_IE        *((unsigned char xdata *)(0x9103))
#endif

#ifndef  MCU_20PIN_F06
#define P0_IOL_CL    *((unsigned char xdata *)(0x9150))
#define P0_IOL_CH    *((unsigned char xdata *)(0x9151))
#endif
#define P1_IOL_CL    *((unsigned char xdata *)(0x9152))
#define P1_IOL_CH    *((unsigned char xdata *)(0x9153))
#ifndef  MCU_20PIN_F06
#define P2_IOL_CL    *((unsigned char xdata *)(0x9154))
#define P2_IOL_CH    *((unsigned char xdata *)(0x9155))
#define P3_IOL_CL    *((unsigned char xdata *)(0x9156))
#define P3_IOL_CH    *((unsigned char xdata *)(0x9157))
#endif

#define P0_IOH_CL    *((unsigned char xdata *)(0x9160))
#define P0_IOH_CH    *((unsigned char xdata *)(0x9161))
#ifndef  MCU_20PIN_F06
#define P1_IOH_CL    *((unsigned char xdata *)(0x9162))
#define P1_IOH_CH    *((unsigned char xdata *)(0x9163))
#define P2_IOH_CL    *((unsigned char xdata *)(0x9164))
#define P2_IOH_CH    *((unsigned char xdata *)(0x9165))
#define P3_IOH_CL    *((unsigned char xdata *)(0x9166))
#define P3_IOH_CH    *((unsigned char xdata *)(0x9167))
#endif

#define IOINT0_IE    *((unsigned char xdata *)(0x9180))
#define IOINT0_MD    *((unsigned char xdata *)(0x9182))
#define IOINT0_S0    *((unsigned char xdata *)(0x9184))
#define IOINT0_S1    *((unsigned char xdata *)(0x9185))
#ifndef  MCU_20PIN_F06
#define IOINT1_IE    *((unsigned char xdata *)(0x9181))
#define IOINT1_MD    *((unsigned char xdata *)(0x9183))
#endif

sfr      IOINT0_IF = 0x98;
#ifndef  MCU_20PIN_F06
sfr      IOINT1_IF = 0xD8;
#endif

sfr      TMR_IF    = 0xA8;
sfr      TMR_IE    = 0x9D;
sfr      TMRn_IF   = 0xA8;
sfr      TMRn_IE   = 0x9D;

sfr      PWM_IF    = 0xC8;
sfr      PWM_IE    = 0x9E;
sfr      PWMn_IF   = 0xC8;
sfr      PWMn_IE   = 0x9E;

sfr      CAP_IF    = 0xC8;
sfr      CAP_IE    = 0x9E;
sfr      CAPn_IF   = 0xC8;
sfr      CAPn_IE   = 0x9E;

sfr      UART_IF   = 0xB8;
sfr      UART_IE   = 0x9F;

sfr      SERC_IF   = 0xB8;
sfr      SERC_IE   = 0x9F;

sfr      IIC_IF    = 0xB8;
sfr      IIC_IE    = 0x9F;
#ifndef  MCU_20PIN_F06
sfr      SPIn_IF   = 0xB8;
sfr      SPIn_IE   = 0x9F;
#endif

sfr      ANA_IF    = 0xC0;
sfr      ANA_IE    = 0xA1;
sfr      AN_IF     = 0xC0;
sfr      AN_IE     = 0xA1;


sfr      TMR0_C0   = 0xA2;
sfr      TMR0      = 0xA4;
sfr      TMR0_CY   = 0xA6;
#ifndef  MCU_20PIN_F06
sfr      TMR0_C1   = 0xA3;
sfr      TMR0H     = 0xA5;
sfr      TMR0_CYH  = 0xA7;
#endif

sfr      TMR1_C0   = 0xA9;
sfr      TMR1      = 0xAA;
sfr      TMR1_CY   = 0xAD;

#ifndef  MCU_20PIN_F06
sfr      TMR1_C1   = 0xA3;
sfr      TMR1H     = 0xAB;
sfr      TMR1_CYH  = 0xAD;
#endif

sfr      TMR2_C0   = 0xA5;
sfr      TMR2      = 0xA7;
sfr      TMR2_CY   = 0xAB;

#ifndef  MCU_20PIN_F06
sfr      TMR2_C1   = 0xA3;
sfr      TMR2H     = 0xB2;
sfr      TMR2_CYH  = 0xB4;
#endif

sfr      TMR3_C0   = 0xAE;
sfr      TMR3_C1   = 0xA3;
sfr      TMR3L     = 0xB1;
sfr      TMR3H     = 0xB2;
sfr      TMR3_CYL  = 0xB3;
sfr      TMR3_CYH  = 0xB4;

sfr      PWM0_C0   = 0xBB;
sfr      PWM0_C1   = 0xBC;
sfr      PWM0_R0L  = 0xBD;
sfr      PWM0_R0H  = 0xBE;
sfr      PWM0_R1L  = 0xC1;
sfr      PWM0_R1H  = 0xC2;
sfr      PWM0_DT   = 0xBF;

#ifndef  MCU_20PIN_F06
sfr      CAP0_C    = 0xBB;
sfr      CAP0_DL   = 0xBD;
sfr      CAP0_DH   = 0xBE;
#endif

sfr      PWM1_C0   = 0xC3;
sfr      PWM1_C1   = 0xC4;
sfr      PWM1_R0L  = 0xC5;
sfr      PWM1_R0H  = 0xC6;
sfr      PWM1_R1L  = 0xC9;
sfr      PWM1_R1H  = 0xCA;
sfr      PWM1_DT   = 0xC7;

#ifndef  MCU_20PIN_F06
sfr      CAP1_C    = 0xC3;
sfr      CAP1_DL   = 0xC4;
sfr      CAP1_DH   = 0xC6;
#endif

sfr      PWM2_C0   = 0xCB;
sfr      PWM2_C1   = 0xCC;
sfr      PWM2_R0L  = 0xCD;
sfr      PWM2_R0H  = 0xCE;
sfr      PWM2_R1L  = 0xD1;
sfr      PWM2_R1H  = 0xD2;
sfr      PWM2_DT   = 0xCF;

sfr      CAP2_C    = 0xCB;
sfr      CAP2_DL   = 0xCD;
sfr      CAP2_DH   = 0xCE;

sfr      UART0_BRL = 0xD3;
sfr      UART0_BRH = 0xD4;
sfr      UART0_RXC = 0xD5;
sfr      UART0_RXB = 0xD6;
sfr      UART0_TXC = 0xD7;
sfr      UART0_TXB = 0xD9;

sfr      IIC0_C0   = 0xDA;
sfr      IIC0_C1   = 0xDB;
sfr      IIC0_STA  = 0xDC;
sfr      IIC0_ADDR = 0xDD;
sfr      IIC0_BRR  = 0xDD;
sfr      IIC0_DATA = 0xDE;
sfr      IIC_C0    = 0xDA;
sfr      IIC_C1    = 0xDB;
sfr      IIC_STA   = 0xDC;
sfr      IIC_ADDR  = 0xDD;
sfr      IIC_BRR   = 0xDD;
sfr      IIC_DATA  = 0xDE;
#ifndef  MCU_20PIN_F06
sfr      IIC0_TOC  = 0xDF;
#endif

sfr      ADC_C0    = 0xE1;
sfr      ADC_C1    = 0xE2;
sfr      ADC_C2    = 0xE3;
sfr      ADC_DL    = 0xE4;
sfr      ADC_DH    = 0xE5;
#ifndef  MCU_20PIN_F06
sfr      ADC_CMP_C0= 0xE6;
sfr      ADC_TG_R0L= 0x99;
sfr      ADC_TG_R0H= 0x9A;
#endif

sfr      VREF_C    = 0xEF;

sfr      ACP_C0    = 0xE7;
sfr      ACP_C1    = 0xE9;
sfr      ACP_C2    = 0xEB;
sfr      TK_C0     = 0xEA;
sfr      TK_C1     = 0xE9;
sfr      TK_C2     = 0xEB;
sfr      TK_CHEL   = 0xEC;
sfr      TK_CHEM   = 0xED;
sfr      TK_CHEH   = 0xED;
#ifndef  MCU_20PIN_F06
sfr      TK_CHEH   = 0xEE;
#endif
sfr      TK_CNTL   = 0xF1;
sfr      TK_CNTH   = 0xF2;

sfr      KEYS_C    = 0xFE;
sfr      KEYS_D    = 0xFF;

sfr      LVD_C0    = 0xF3;

sfr      RST_FLAG  = 0xB7;
#ifndef  MCU_20PIN_F06
sfr      AMP_C0    = 0xF4;
sfr      AMP_C1    = 0xF5;
#endif

#ifndef  MCU_20PIN_F06
sfr      SPI0_C0   = 0xF6;
sfr      SPI0_C1   = 0xF7;
sfr      SPI0_DATA = 0xF9;
#endif

#ifndef  MCU_20PIN_F06
sfr      UART1_BRL = 0xFA;
sfr      UART1_BRH = 0xFB;
sfr      UART1_RXC  = 0xFC;
sfr      UART1_RXB  = 0xFD;
sfr      UART1_TXC  = 0xFE;
sfr      UART1_TXB  = 0xFF;
#endif

////System Register
#define CLK_PR       *((unsigned char xdata *)(0x9020))
#define CLK_C0       *((unsigned char xdata *)(0x9021))
#define CLK_C1       *((unsigned char xdata *)(0x9022))
#define PCK_GTC0     *((unsigned char xdata *)(0x9023))
#ifndef  MCU_20PIN_F06
#define PCK_GTC1     *((unsigned char xdata *)(0x9024))
#define CLK_LP       *((unsigned char xdata *)(0x9026))
#endif
#define WKUP_T       *((unsigned char xdata *)(0x9027))
#define TMR_HRC_C    *((unsigned char xdata *)(0x9028))

#define IAP_PR       *((unsigned char xdata *)(0x9000))
#define IAP_AS       *((unsigned char xdata *)(0x9001))
#define IAP_AL       *((unsigned char xdata *)(0x9002))
#define IAP_AH       *((unsigned char xdata *)(0x9003))
#define IAP_D        *((unsigned char xdata *)(0x9004))
#define IAP_C0       *((unsigned char xdata *)(0x9005))
#define IAP_C1       *((unsigned char xdata *)(0x9006))

#define CAL_PR       *((unsigned char xdata *)(0x9080))
#define IB_CAL       *((unsigned char xdata *)(0x9081))
#define VBG_CAL      *((unsigned char xdata *)(0x9082))
#define VR_CAL       *((unsigned char xdata *)(0x9083))
#ifndef  MCU_20PIN_F06
#define VREFCAL      *((unsigned char xdata *)(0x9088))
#define OPA_COS      *((unsigned char xdata *)(0x908a))
#define ACP_COS      *((unsigned char xdata *)(0x908b))
#endif
#define INTOSC_CS    *((unsigned char xdata *)(0x908c))
#define WDTCAL       *((unsigned char xdata *)(0x908d))
#define TK_CH0_EN    *((unsigned char xdata *)(0x908e))

#define TEST_PR      *((unsigned char xdata *)(0x9090))
#define TEST_MODE1   *((unsigned char xdata *)(0x9092))
#define CLK_CAL      *((unsigned char xdata *)(0x9094))
#define WDT_CYCL     *((unsigned char xdata *)(0x9095))
#define WDT_CYCH     *((unsigned char xdata *)(0x9096))
#define LRC_CAL      *((unsigned char xdata *)(0x9097))

#define SYS_RST_FALG *((unsigned char xdata *)(0x90F0))
#define SOFT_BOR     *((unsigned char xdata *)(0x90F1))
#define BOR_OPT      *((unsigned char xdata *)(0x90F2))
#define SOFT_RST     *((unsigned char xdata *)(0x90FF))

////Bit Opteration Mapped
//IO
sbit  P0_0           =     P0_DAT^0;
sbit  P0_1           =     P0_DAT^1;
sbit  P0_2           =     P0_DAT^2;
sbit  P0_3           =     P0_DAT^3;
sbit  P0_4           =     P0_DAT^4;
sbit  P0_5           =     P0_DAT^5;
sbit  P0_6           =     P0_DAT^6;
sbit  P0_7           =     P0_DAT^7;

sbit  P00            =     P0_DAT^0;
sbit  P01            =     P0_DAT^1;
sbit  P02            =     P0_DAT^2;
sbit  P03            =     P0_DAT^3;
sbit  P04            =     P0_DAT^4;
sbit  P05            =     P0_DAT^5;
sbit  P06            =     P0_DAT^6;
sbit  P07            =     P0_DAT^7;

sbit  P1_0           =     P1_DAT^0;
sbit  P1_1           =     P1_DAT^1;
sbit  P1_2           =     P1_DAT^2;
sbit  P1_3           =     P1_DAT^3;
sbit  P1_4           =     P1_DAT^4;
sbit  P1_5           =     P1_DAT^5;
sbit  P1_6           =     P1_DAT^6;
sbit  P1_7           =     P1_DAT^7;

sbit  P10            =     P1_DAT^0;
sbit  P11            =     P1_DAT^1;
sbit  P12            =     P1_DAT^2;
sbit  P13            =     P1_DAT^3;
sbit  P14            =     P1_DAT^4;
sbit  P15            =     P1_DAT^5;
sbit  P16            =     P1_DAT^6;
sbit  P17            =     P1_DAT^7;

sbit  P2_0           =     P2_DAT^0;
sbit  P2_1           =     P2_DAT^1;

sbit  P20            =     P2_DAT^0;
sbit  P21            =     P2_DAT^1;
#ifndef  MCU_20PIN_F06
sbit  P2_2           =     P2_DAT^2;
sbit  P2_3           =     P2_DAT^3;
sbit  P2_4           =     P2_DAT^4;
sbit  P2_5           =     P2_DAT^5;
sbit  P2_6           =     P2_DAT^6;
sbit  P2_7           =     P2_DAT^7;

sbit  P3_0           =     P3_DAT^0;
sbit  P3_1           =     P3_DAT^1;
sbit  P3_2           =     P3_DAT^2;
sbit  P3_3           =     P3_DAT^3;
sbit  P3_4           =     P3_DAT^4;
sbit  P3_5           =     P3_DAT^5;
sbit  P3_6           =     P3_DAT^6;
sbit  P3_7           =     P3_DAT^7;
#endif

//INT_IF
sbit  INT6_IF        =     INT_IF^6;
sbit  INT5_IF        =     INT_IF^5;
sbit  INT4_IF        =     INT_IF^4;
sbit  INT3_IF        =     INT_IF^3;
sbit  INT2_IF        =     INT_IF^2;
sbit  INT1_IF        =     INT_IF^1;
sbit  INT0_IF        =     INT_IF^0;

//TMR_IF
sbit  TMR0_IF        =     TMR_IF^0;
sbit  TMR1_IF        =     TMR_IF^1;
sbit  TMR2_IF        =     TMR_IF^2;
sbit  TMR3_IF        =     TMR_IF^3;

//PWM_IF
sbit  PWM0_IF        =     PWM_IF^0;
sbit  PWM1_IF        =     PWM_IF^1;
sbit  PWM2_IF        =     PWM_IF^2;
sbit  STP0_IF        =     PWM_IF^4;
sbit  STP1_IF        =     PWM_IF^5;
sbit  STP2_IF        =     PWM_IF^6;

//CAP_IF
#ifndef  MCU_20PIN_F06
sbit  CAP0_IF        =     CAPn_IF^0;
sbit  CAP1_IF        =     CAPn_IF^1;
#endif
sbit  CAP2_IF        =     CAPn_IF^2;
//UART_IF
#ifndef  MCU_20PIN_F06
sbit  TX1_IF         =     UART_IF^3;
sbit  RX1_IF         =     UART_IF^2;
#endif
sbit  TX0_IF         =     UART_IF^1;
sbit  RX0_IF         =     UART_IF^0;

//IIC_IF
sbit  IIC0_IF        =     IIC_IF^4;
//SPI_IF
#ifndef  MCU_20PIN_F06
sbit  SPI_IF         =     SPIn_IF^6;
#endif
//AN_IF
sbit  KEY_IF         =     AN_IF^7;
#ifndef  MCU_20PIN_F06
sbit  COM_IF         =     AN_IF^5;
sbit  LED_IF         =     AN_IF^4;
#endif
sbit  LVD_IF         =     AN_IF^2;
sbit  ACP_IF         =     AN_IF^1;
sbit  TK_IF          =     AN_IF^1;
sbit  ADC_IF         =     AN_IF^0;

//PSW
sbit  CY             =     PSW^7;
sbit  AC             =     PSW^6;
sbit  F0             =     PSW^5;
sbit  RS1            =     PSW^4;
sbit  RS0            =     PSW^3;
sbit  OV             =     PSW^2;
sbit  P              =     PSW^0;
//ACC
//INT_IE
sbit  GIE            =     INT_IE^7;
sbit  INT6_IE        =     INT_IE^6;
sbit  INT5_IE        =     INT_IE^5;
sbit  INT4_IE        =     INT_IE^4;
sbit  INT3_IE        =     INT_IE^3;
sbit  INT2_IE        =     INT_IE^2;
sbit  INT1_IE        =     INT_IE^1;
sbit  INT0_IE        =     INT_IE^0;
//B
//INT_IP
sbit  INT6_IP        =     INT_IP^6;
sbit  INT5_IP        =     INT_IP^5;
sbit  INT4_IP        =     INT_IP^4;
sbit  INT3_IP        =     INT_IP^3;
sbit  INT2_IP        =     INT_IP^2;
sbit  INT1_IP        =     INT_IP^1;
sbit  INT0_IP        =     INT_IP^0;
//
sbit  IOINT00_IF     =     IOINT0_IF^0;
sbit  IOINT01_IF     =     IOINT0_IF^1;
sbit  IOINT02_IF     =     IOINT0_IF^2;
sbit  IOINT03_IF     =     IOINT0_IF^3;
sbit  IOINT04_IF     =     IOINT0_IF^4;
sbit  IOINT05_IF     =     IOINT0_IF^5;
sbit  IOINT06_IF     =     IOINT0_IF^6;
sbit  IOINT07_IF     =     IOINT0_IF^7;

#ifndef  MCU_20PIN_F06
sbit  IOINT10_IF     =     IOINT1_IF^0;
sbit  IOINT11_IF     =     IOINT1_IF^1;
sbit  IOINT12_IF     =     IOINT1_IF^2;
sbit  IOINT13_IF     =     IOINT1_IF^3;
sbit  IOINT14_IF     =     IOINT1_IF^4;
sbit  IOINT15_IF     =     IOINT1_IF^5;
sbit  IOINT16_IF     =     IOINT1_IF^6;
sbit  IOINT17_IF     =     IOINT1_IF^7;
#endif
//
#endif

