#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
/* 避免 Windows 的断言对话框阻塞自动校验。 */
#undef assert
#define assert(expression) \
    do \
    { \
        if (!(expression)) \
        { \
            fprintf(stderr, "校验失败，第 %d 行：%s\n", __LINE__, #expression); \
            exit(1); \
        } \
    } while (0)
typedef union { unsigned char byte; struct { unsigned char b0:1,b1:1,b2:1,b3:1,b4:1,b5:1,b6:1,b7:1; } bits; } test_reg;
static test_reg test_regs[65536];
#define ACC (test_regs[0xE0].byte)
#define B (test_regs[0xF0].byte)
#define SP (test_regs[0x81].byte)
#define DPL (test_regs[0x82].byte)
#define DPH (test_regs[0x83].byte)
#define PSW (test_regs[0xD0].byte)
#define PCON (test_regs[0x87].byte)
#define INTn_IE (test_regs[0xE8].byte)
#define INTn_IF (test_regs[0x88].byte)
#define INTn_IP (test_regs[0xF8].byte)
#define INT_IE (test_regs[0xE8].byte)
#define INT_IF (test_regs[0x88].byte)
#define INT_IP (test_regs[0xF8].byte)
#define WDT_C (test_regs[0x84].byte)
#define WDT_OP (test_regs[0x85].byte)
#define HRC_TRML (test_regs[0x89].byte)
#define HRC_TRMH (test_regs[0x8A].byte)
#define UART_TXM (test_regs[0x86].byte)
#define PORT_C0 (test_regs[0x86].byte)
#define P0_OE (test_regs[0x8B].byte)
#define P1_OE (test_regs[0x8C].byte)
#define P2_OE (test_regs[0x8D].byte)
#define P0_DAT (test_regs[0x80].byte)
#define P1_DAT (test_regs[0x90].byte)
#define P2_DAT (test_regs[0xA0].byte)
#define P0 (test_regs[0x80].byte)
#define P1 (test_regs[0x90].byte)
#define P2 (test_regs[0xA0].byte)
#define P0_PUE (test_regs[0x8E].byte)
#define P1_PUE (test_regs[0x8F].byte)
#define P2_PUE (test_regs[0x91].byte)
#define P0_PDE (test_regs[0x92].byte)
#define P1_PDE (test_regs[0x93].byte)
#define P2_PDE (test_regs[0x94].byte)
#define P1_SMITE (test_regs[0xFB].byte)
#define P0_ODE (test_regs[0x95].byte)
#define P1_ODE (test_regs[0x96].byte)
#define P2_ODE (test_regs[0x97].byte)
#define IOINT0_IF (test_regs[0x98].byte)
#define IOINT1_IF (test_regs[0xD8].byte)
#define TMR_IF (test_regs[0xA8].byte)
#define TMR_IE (test_regs[0x9D].byte)
#define TMRn_IF (test_regs[0xA8].byte)
#define TMRn_IE (test_regs[0x9D].byte)
#define PWM_IF (test_regs[0xC8].byte)
#define PWM_IE (test_regs[0x9E].byte)
#define PWMn_IF (test_regs[0xC8].byte)
#define PWMn_IE (test_regs[0x9E].byte)
#define CAP_IF (test_regs[0xC8].byte)
#define CAP_IE (test_regs[0x9E].byte)
#define CAPn_IF (test_regs[0xC8].byte)
#define CAPn_IE (test_regs[0x9E].byte)
#define UART_IF (test_regs[0xB8].byte)
#define UART_IE (test_regs[0x9F].byte)
#define SERC_IF (test_regs[0xB8].byte)
#define SERC_IE (test_regs[0x9F].byte)
#define IIC_IF (test_regs[0xB8].byte)
#define IIC_IE (test_regs[0x9F].byte)
#define SPIn_IF (test_regs[0xB8].byte)
#define SPIn_IE (test_regs[0x9F].byte)
#define ANA_IF (test_regs[0xC0].byte)
#define ANA_IE (test_regs[0xA1].byte)
#define AN_IF (test_regs[0xC0].byte)
#define AN_IE (test_regs[0xA1].byte)
#define TMR0_C0 (test_regs[0xA2].byte)
#define TMR0 (test_regs[0xA4].byte)
#define TMR0_CY (test_regs[0xA6].byte)
#define TMR0_C1 (test_regs[0xA3].byte)
#define TMR0H (test_regs[0xA5].byte)
#define TMR0_CYH (test_regs[0xA7].byte)
#define TMR1_C0 (test_regs[0xA9].byte)
#define TMR1 (test_regs[0xAA].byte)
#define TMR1_CY (test_regs[0xAD].byte)
#define TMR1_C1 (test_regs[0xA3].byte)
#define TMR1H (test_regs[0xAB].byte)
#define TMR1_CYH (test_regs[0xAD].byte)
#define TMR2_C0 (test_regs[0xA5].byte)
#define TMR2 (test_regs[0xA7].byte)
#define TMR2_CY (test_regs[0xAB].byte)
#define TMR2_C1 (test_regs[0xA3].byte)
#define TMR2H (test_regs[0xB2].byte)
#define TMR2_CYH (test_regs[0xB4].byte)
#define TMR3_C0 (test_regs[0xAE].byte)
#define TMR3_C1 (test_regs[0xA3].byte)
#define TMR3L (test_regs[0xB1].byte)
#define TMR3H (test_regs[0xB2].byte)
#define TMR3_CYL (test_regs[0xB3].byte)
#define TMR3_CYH (test_regs[0xB4].byte)
#define PWM0_C0 (test_regs[0xBB].byte)
#define PWM0_C1 (test_regs[0xBC].byte)
#define PWM0_R0L (test_regs[0xBD].byte)
#define PWM0_R0H (test_regs[0xBE].byte)
#define PWM0_R1L (test_regs[0xC1].byte)
#define PWM0_R1H (test_regs[0xC2].byte)
#define PWM0_DT (test_regs[0xBF].byte)
#define CAP0_C (test_regs[0xBB].byte)
#define CAP0_DL (test_regs[0xBD].byte)
#define CAP0_DH (test_regs[0xBE].byte)
#define PWM1_C0 (test_regs[0xC3].byte)
#define PWM1_C1 (test_regs[0xC4].byte)
#define PWM1_R0L (test_regs[0xC5].byte)
#define PWM1_R0H (test_regs[0xC6].byte)
#define PWM1_R1L (test_regs[0xC9].byte)
#define PWM1_R1H (test_regs[0xCA].byte)
#define PWM1_DT (test_regs[0xC7].byte)
#define CAP1_C (test_regs[0xC3].byte)
#define CAP1_DL (test_regs[0xC4].byte)
#define CAP1_DH (test_regs[0xC6].byte)
#define PWM2_C0 (test_regs[0xCB].byte)
#define PWM2_C1 (test_regs[0xCC].byte)
#define PWM2_R0L (test_regs[0xCD].byte)
#define PWM2_R0H (test_regs[0xCE].byte)
#define PWM2_R1L (test_regs[0xD1].byte)
#define PWM2_R1H (test_regs[0xD2].byte)
#define PWM2_DT (test_regs[0xCF].byte)
#define CAP2_C (test_regs[0xCB].byte)
#define CAP2_DL (test_regs[0xCD].byte)
#define CAP2_DH (test_regs[0xCE].byte)
#define UART0_BRL (test_regs[0xD3].byte)
#define UART0_BRH (test_regs[0xD4].byte)
#define UART0_RXC (test_regs[0xD5].byte)
#define UART0_RXB (test_regs[0xD6].byte)
#define UART0_TXC (test_regs[0xD7].byte)
#define UART0_TXB (test_regs[0xD9].byte)
#define IIC0_C0 (test_regs[0xDA].byte)
#define IIC0_C1 (test_regs[0xDB].byte)
#define IIC0_STA (test_regs[0xDC].byte)
#define IIC0_ADDR (test_regs[0xDD].byte)
#define IIC0_BRR (test_regs[0xDD].byte)
#define IIC0_DATA (test_regs[0xDE].byte)
#define IIC_C0 (test_regs[0xDA].byte)
#define IIC_C1 (test_regs[0xDB].byte)
#define IIC_STA (test_regs[0xDC].byte)
#define IIC_ADDR (test_regs[0xDD].byte)
#define IIC_BRR (test_regs[0xDD].byte)
#define IIC_DATA (test_regs[0xDE].byte)
#define IIC0_TOC (test_regs[0xDF].byte)
#define ADC_C0 (test_regs[0xE1].byte)
#define ADC_C1 (test_regs[0xE2].byte)
#define ADC_C2 (test_regs[0xE3].byte)
#define ADC_DL (test_regs[0xE4].byte)
#define ADC_DH (test_regs[0xE5].byte)
#define ADC_CMP_C0 (test_regs[0xE6].byte)
#define ADC_TG_R0L (test_regs[0x99].byte)
#define ADC_TG_R0H (test_regs[0x9A].byte)
#define VREF_C (test_regs[0xEF].byte)
#define ACP_C0 (test_regs[0xE7].byte)
#define ACP_C1 (test_regs[0xE9].byte)
#define ACP_C2 (test_regs[0xEB].byte)
#define TK_C0 (test_regs[0xEA].byte)
#define TK_C1 (test_regs[0xE9].byte)
#define TK_C2 (test_regs[0xEB].byte)
#define TK_CHEL (test_regs[0xEC].byte)
#define TK_CHEM (test_regs[0xED].byte)
#define TK_CHEH (test_regs[0xEE].byte)
#define TK_CNTL (test_regs[0xF1].byte)
#define TK_CNTH (test_regs[0xF2].byte)
#define KEYS_C (test_regs[0xFE].byte)
#define KEYS_D (test_regs[0xFF].byte)
#define LVD_C0 (test_regs[0xF3].byte)
#define RST_FLAG (test_regs[0xB7].byte)
#define AMP_C0 (test_regs[0xF4].byte)
#define AMP_C1 (test_regs[0xF5].byte)
#define SPI0_C0 (test_regs[0xF6].byte)
#define SPI0_C1 (test_regs[0xF7].byte)
#define SPI0_DATA (test_regs[0xF9].byte)
#define UART1_BRL (test_regs[0xFA].byte)
#define UART1_BRH (test_regs[0xFB].byte)
#define UART1_RXC (test_regs[0xFC].byte)
#define UART1_RXB (test_regs[0xFD].byte)
#define UART1_TXC (test_regs[0xFE].byte)
#define UART1_TXB (test_regs[0xFF].byte)
#define P0_FUNC0 (test_regs[0x9130].byte)
#define P0_FUNC1 (test_regs[0x9131].byte)
#define P0_FUNC2 (test_regs[0x9132].byte)
#define P0_FUNC3 (test_regs[0x9133].byte)
#define P1_FUNC0 (test_regs[0x9134].byte)
#define P1_FUNC1 (test_regs[0x9135].byte)
#define P1_FUNC2 (test_regs[0x9136].byte)
#define P1_FUNC3 (test_regs[0x9137].byte)
#define P2_FUNC0 (test_regs[0x9138].byte)
#define P2_FUNC1 (test_regs[0x9139].byte)
#define P2_FUNC2 (test_regs[0x913A].byte)
#define P2_FUNC3 (test_regs[0x913B].byte)
#define P3_FUNC0 (test_regs[0x913C].byte)
#define P3_FUNC1 (test_regs[0x913D].byte)
#define P3_FUNC2 (test_regs[0x913E].byte)
#define P3_FUNC3 (test_regs[0x913F].byte)
#define P0_IE (test_regs[0x9100].byte)
#define P1_IE (test_regs[0x9101].byte)
#define P2_IE (test_regs[0x9102].byte)
#define P3_IE (test_regs[0x9103].byte)
#define P0_IOL_CL (test_regs[0x9150].byte)
#define P0_IOL_CH (test_regs[0x9151].byte)
#define P1_IOL_CL (test_regs[0x9152].byte)
#define P1_IOL_CH (test_regs[0x9153].byte)
#define P2_IOL_CL (test_regs[0x9154].byte)
#define P2_IOL_CH (test_regs[0x9155].byte)
#define P3_IOL_CL (test_regs[0x9156].byte)
#define P3_IOL_CH (test_regs[0x9157].byte)
#define P0_IOH_CL (test_regs[0x9160].byte)
#define P0_IOH_CH (test_regs[0x9161].byte)
#define P1_IOH_CL (test_regs[0x9162].byte)
#define P1_IOH_CH (test_regs[0x9163].byte)
#define P2_IOH_CL (test_regs[0x9164].byte)
#define P2_IOH_CH (test_regs[0x9165].byte)
#define P3_IOH_CL (test_regs[0x9166].byte)
#define P3_IOH_CH (test_regs[0x9167].byte)
#define IOINT0_IE (test_regs[0x9180].byte)
#define IOINT0_MD (test_regs[0x9182].byte)
#define IOINT0_S0 (test_regs[0x9184].byte)
#define IOINT0_S1 (test_regs[0x9185].byte)
#define IOINT1_IE (test_regs[0x9181].byte)
#define IOINT1_MD (test_regs[0x9183].byte)
#define CLK_PR (test_regs[0x9020].byte)
#define CLK_C0 (test_regs[0x9021].byte)
#define CLK_C1 (test_regs[0x9022].byte)
#define PCK_GTC0 (test_regs[0x9023].byte)
#define PCK_GTC1 (test_regs[0x9024].byte)
#define CLK_LP (test_regs[0x9026].byte)
#define WKUP_T (test_regs[0x9027].byte)
#define TMR_HRC_C (test_regs[0x9028].byte)
#define IAP_PR (test_regs[0x9000].byte)
#define IAP_AS (test_regs[0x9001].byte)
#define IAP_AL (test_regs[0x9002].byte)
#define IAP_AH (test_regs[0x9003].byte)
#define IAP_D (test_regs[0x9004].byte)
#define IAP_C0 (test_regs[0x9005].byte)
#define IAP_C1 (test_regs[0x9006].byte)
#define CAL_PR (test_regs[0x9080].byte)
#define IB_CAL (test_regs[0x9081].byte)
#define VBG_CAL (test_regs[0x9082].byte)
#define VR_CAL (test_regs[0x9083].byte)
#define VREFCAL (test_regs[0x9088].byte)
#define OPA_COS (test_regs[0x908a].byte)
#define ACP_COS (test_regs[0x908b].byte)
#define INTOSC_CS (test_regs[0x908c].byte)
#define WDTCAL (test_regs[0x908d].byte)
#define TK_CH0_EN (test_regs[0x908e].byte)
#define TEST_PR (test_regs[0x9090].byte)
#define TEST_MODE1 (test_regs[0x9092].byte)
#define CLK_CAL (test_regs[0x9094].byte)
#define WDT_CYCL (test_regs[0x9095].byte)
#define WDT_CYCH (test_regs[0x9096].byte)
#define LRC_CAL (test_regs[0x9097].byte)
#define SYS_RST_FALG (test_regs[0x90F0].byte)
#define SOFT_BOR (test_regs[0x90F1].byte)
#define BOR_OPT (test_regs[0x90F2].byte)
#define SOFT_RST (test_regs[0x90FF].byte)
#define P0_0 (test_regs[0x80].bits.b0)
#define P0_1 (test_regs[0x80].bits.b1)
#define P0_2 (test_regs[0x80].bits.b2)
#define P0_3 (test_regs[0x80].bits.b3)
#define P0_4 (test_regs[0x80].bits.b4)
#define P0_5 (test_regs[0x80].bits.b5)
#define P0_6 (test_regs[0x80].bits.b6)
#define P0_7 (test_regs[0x80].bits.b7)
#define P00 (test_regs[0x80].bits.b0)
#define P01 (test_regs[0x80].bits.b1)
#define P02 (test_regs[0x80].bits.b2)
#define P03 (test_regs[0x80].bits.b3)
#define P04 (test_regs[0x80].bits.b4)
#define P05 (test_regs[0x80].bits.b5)
#define P06 (test_regs[0x80].bits.b6)
#define P07 (test_regs[0x80].bits.b7)
#define P1_0 (test_regs[0x90].bits.b0)
#define P1_1 (test_regs[0x90].bits.b1)
#define P1_2 (test_regs[0x90].bits.b2)
#define P1_3 (test_regs[0x90].bits.b3)
#define P1_4 (test_regs[0x90].bits.b4)
#define P1_5 (test_regs[0x90].bits.b5)
#define P1_6 (test_regs[0x90].bits.b6)
#define P1_7 (test_regs[0x90].bits.b7)
#define P10 (test_regs[0x90].bits.b0)
#define P11 (test_regs[0x90].bits.b1)
#define P12 (test_regs[0x90].bits.b2)
#define P13 (test_regs[0x90].bits.b3)
#define P14 (test_regs[0x90].bits.b4)
#define P15 (test_regs[0x90].bits.b5)
#define P16 (test_regs[0x90].bits.b6)
#define P17 (test_regs[0x90].bits.b7)
#define P2_0 (test_regs[0xA0].bits.b0)
#define P2_1 (test_regs[0xA0].bits.b1)
#define P20 (test_regs[0xA0].bits.b0)
#define P21 (test_regs[0xA0].bits.b1)
#define P2_2 (test_regs[0xA0].bits.b2)
#define P2_3 (test_regs[0xA0].bits.b3)
#define P2_4 (test_regs[0xA0].bits.b4)
#define P2_5 (test_regs[0xA0].bits.b5)
#define P2_6 (test_regs[0xA0].bits.b6)
#define P2_7 (test_regs[0xA0].bits.b7)
#define INT6_IF (test_regs[0x88].bits.b6)
#define INT5_IF (test_regs[0x88].bits.b5)
#define INT4_IF (test_regs[0x88].bits.b4)
#define INT3_IF (test_regs[0x88].bits.b3)
#define INT2_IF (test_regs[0x88].bits.b2)
#define INT1_IF (test_regs[0x88].bits.b1)
#define INT0_IF (test_regs[0x88].bits.b0)
#define TMR0_IF (test_regs[0xA8].bits.b0)
#define TMR1_IF (test_regs[0xA8].bits.b1)
#define TMR2_IF (test_regs[0xA8].bits.b2)
#define TMR3_IF (test_regs[0xA8].bits.b3)
#define PWM0_IF (test_regs[0xC8].bits.b0)
#define PWM1_IF (test_regs[0xC8].bits.b1)
#define PWM2_IF (test_regs[0xC8].bits.b2)
#define STP0_IF (test_regs[0xC8].bits.b4)
#define STP1_IF (test_regs[0xC8].bits.b5)
#define STP2_IF (test_regs[0xC8].bits.b6)
#define CAP0_IF (test_regs[0xC8].bits.b0)
#define CAP1_IF (test_regs[0xC8].bits.b1)
#define CAP2_IF (test_regs[0xC8].bits.b2)
#define TX1_IF (test_regs[0xB8].bits.b3)
#define RX1_IF (test_regs[0xB8].bits.b2)
#define TX0_IF (test_regs[0xB8].bits.b1)
#define RX0_IF (test_regs[0xB8].bits.b0)
#define IIC0_IF (test_regs[0xB8].bits.b4)
#define SPI_IF (test_regs[0xB8].bits.b6)
#define KEY_IF (test_regs[0xC0].bits.b7)
#define COM_IF (test_regs[0xC0].bits.b5)
#define LED_IF (test_regs[0xC0].bits.b4)
#define LVD_IF (test_regs[0xC0].bits.b2)
#define ACP_IF (test_regs[0xC0].bits.b1)
#define TK_IF (test_regs[0xC0].bits.b1)
#define ADC_IF (test_regs[0xC0].bits.b0)
#define CY (test_regs[0xD0].bits.b7)
#define AC (test_regs[0xD0].bits.b6)
#define F0 (test_regs[0xD0].bits.b5)
#define RS1 (test_regs[0xD0].bits.b4)
#define RS0 (test_regs[0xD0].bits.b3)
#define OV (test_regs[0xD0].bits.b2)
#define P (test_regs[0xD0].bits.b0)
#define GIE (test_regs[0xE8].bits.b7)
#define INT6_IE (test_regs[0xE8].bits.b6)
#define INT5_IE (test_regs[0xE8].bits.b5)
#define INT4_IE (test_regs[0xE8].bits.b4)
#define INT3_IE (test_regs[0xE8].bits.b3)
#define INT2_IE (test_regs[0xE8].bits.b2)
#define INT1_IE (test_regs[0xE8].bits.b1)
#define INT0_IE (test_regs[0xE8].bits.b0)
#define INT6_IP (test_regs[0xF8].bits.b6)
#define INT5_IP (test_regs[0xF8].bits.b5)
#define INT4_IP (test_regs[0xF8].bits.b4)
#define INT3_IP (test_regs[0xF8].bits.b3)
#define INT2_IP (test_regs[0xF8].bits.b2)
#define INT1_IP (test_regs[0xF8].bits.b1)
#define INT0_IP (test_regs[0xF8].bits.b0)
#define IOINT00_IF (test_regs[0x98].bits.b0)
#define IOINT01_IF (test_regs[0x98].bits.b1)
#define IOINT02_IF (test_regs[0x98].bits.b2)
#define IOINT03_IF (test_regs[0x98].bits.b3)
#define IOINT04_IF (test_regs[0x98].bits.b4)
#define IOINT05_IF (test_regs[0x98].bits.b5)
#define IOINT06_IF (test_regs[0x98].bits.b6)
#define IOINT07_IF (test_regs[0x98].bits.b7)
#define IOINT10_IF (test_regs[0xD8].bits.b0)
#define IOINT11_IF (test_regs[0xD8].bits.b1)
#define IOINT12_IF (test_regs[0xD8].bits.b2)
#define IOINT13_IF (test_regs[0xD8].bits.b3)
#define IOINT14_IF (test_regs[0xD8].bits.b4)
#define IOINT15_IF (test_regs[0xD8].bits.b5)
#define IOINT16_IF (test_regs[0xD8].bits.b6)
#define IOINT17_IF (test_regs[0xD8].bits.b7)
#include "common.h"


typedef unsigned char u8;
static volatile u8 light_p15_mux;
static u8 conmonct_frist,wait_light_type,tm1_max_cnt,Rx_flag,mode,reports,mode_changes;
static u8 receive_calls;
static u8 pin_pressed,pin_bounces,delay_calls,watchdog_calls;
static void sample_pin(void)
{
    watchdog_calls++;
    P1_4 = !pin_pressed;
}
#undef CLR_WDT
#define CLR_WDT sample_pin()
void delay_1ms(unsigned int milliseconds)
{
    assert(milliseconds==5U);
    delay_calls++;
    if (pin_bounces)
    {
        P1_4=1U;
    }
}
extern unsigned char power_on_mode_flag;
/**
 * 功能：模拟统一命令处理函数在上电 MODE 锁存时忽略业务命令。
 * 参数：无。
 * 返回值：无。
 */
void Reason_Rx_Data_Choose_Funtion(void)
{
    if (power_on_mode_flag == 0U)
    {
        receive_calls++;
    }
}
void choose_mode_value(void) { mode_changes++; }
void key_control_choose(void) { reports++; }
u8 power_on_mode_flag = 0;
void control_light(u8 light_type)
{
	/* 仅离开模式1时停止交替驱动，持续模式1时保持定时器运行。 */
	if (light_p15_mux && light_type != 1)
	{
		light_p15_mux = 0;
		/* 等待连接时定时器1还负责切换等待灯，需继续运行。 */
		if (Rx_flag)
		{
			TMR1_DIS;
		}
	}

	/* 高阻关灯；P15 高亮 LED2、低亮 LED1，P20 高亮 LED3、低亮 LED4。 */
	P15_OUT_DIS;
	P15_IN_DIS;
	P20_OUT_DIS;
	P20_IN_DIS;

	switch (light_type)
	{
	case 1: // XInput：LED1、LED2，快速交替 P15 电平
		/* 保留当前电平，避免主循环重复调用造成某颗灯常灭。 */
		P15_OUT_EN;
		light_p15_mux = 1;
		TMR1_EN;
		break;

	case 2: // DInput1：LED1、LED4
		P15_CLR;
		P15_OUT_EN;
		P20_CLR;
		P20_OUT_EN;
		break;

	case 3: // DInput2：LED1、LED3
		P15_CLR;
		P15_OUT_EN;
		P20_SET;
		P20_OUT_EN;
		break;
	case 4: // Android：LED2、LED3
		P15_SET;
		P15_OUT_EN;
		P20_SET;
		P20_OUT_EN;
		break;
	case 5: // PS3：LED1
		P15_CLR;
		P15_OUT_EN;
		break;
	default:
		break;
	}
}void conmonct_wait_light_enable(u8 light_type)
{
	/* 等待灯独立控制单颗 LED，停止协议灯的 P15 分时驱动。 */
	light_p15_mux = 0;
	P15_OUT_DIS;
	P15_IN_DIS;
	P20_OUT_DIS;
	P20_IN_DIS;

	switch (light_type)
	{
	case 1: // 只亮 LED1
		P15_CLR;
		P15_OUT_EN;
		break;
	case 2: // 只亮 LED4
		P20_CLR;
		P20_OUT_EN;
		break;
	case 3: // 只亮 LED3
		P20_SET;
		P20_OUT_EN;
		break;
	case 4: // 只亮 LED2
		P15_SET;
		P15_OUT_EN;
		break;
	default:
		tm1_max_cnt += 10;
		wait_light_type = 1;
		break;
	}
}static void check_power_on_mode(void)
{
	u8 mode_pressed = 0;

	P14_PD_DIS;
	P14_PU_EN;
	CLR_WDT;
	CLR_WDT;
	CLR_WDT;
	if (P1_4 == 0)
	{
		delay_1ms(5);
		if (P1_4 == 0)
		{
			mode_pressed = 1;
		}
	}

	/* 保持默认上拉，后续日常扫描会分时检测 MODE/TURBO。 */
	P14_PU_EN;
	P14_PD_DIS;
	CLR_WDT;
	CLR_WDT;
	CLR_WDT;

	if (mode_pressed)
	{
		Rx_flag = 1;
		mode = 1;
		power_on_mode_flag = 1;
		conmonct_frist = 1;
		conmonct_wait_light_enable(wait_light_type);
		light_p15_mux = 0;

		P15_IN_DIS;
		P15_SET;
		P15_OUT_EN;

		P20_IN_DIS;
		P20_SET;
		P20_OUT_EN;

		TMR3_EN;
	}
}void INT2Interrupt()
{
	if (TMR3_IF)
	{
		TMR3_IF = 0;
		P15 ^= 1;
		P20 ^= 1;
	}
	INT2_IF = 0x00;
}
static void one_iteration(void)
{
		CLR_WDT;
		Reason_Rx_Data_Choose_Funtion();

		/* 与 4.2 一致：收到模式命令后直接允许上报。 */
		if (Rx_flag)
		{
			CLR_WDT;

			if (Rx_flag == 2)
			{
				choose_mode_value();
			}

			key_control_choose();
		}
		else
		{
			/* 上电 MODE 已触发时，由定时器3维持双灯闪烁。 */
			if (conmonct_frist == 0)
			{
				conmonct_wait_light_enable(wait_light_type);
			}
		}
		CLR_WDT;

		// RF_temp = Check_P05_AD();
		// printf("Data = %d \n",RF_temp);
		// Text_P05_AD();
		// L2 = Trigger_Percent_L2(0x05,L_Trigger);
		// R2 = Trigger_Percent_R2(0x06,R_Trigger);
		// delay_1ms(100);
		// delay_1ms(500);
	}

int main(void)
{
    unsigned int scenario;
    for(scenario=0;scenario<4;scenario++)
    {
        memset(test_regs,0,sizeof(test_regs));
        conmonct_frist=Rx_flag=mode=reports=mode_changes=0U;
        power_on_mode_flag=receive_calls=0U;
        wait_light_type=1U; tm1_max_cnt=50U;
        delay_calls=watchdog_calls=0U;
        pin_pressed=(scenario==2U || scenario==3U);
        pin_bounces=(scenario==3U);
        P14_IN_EN; P14_OUT_DIS; P14_PU_EN; P14_PD_DIS;
        P15_OUT_DIS; P15_IN_DIS; P20_OUT_DIS; P20_IN_DIS;
        TMR1_EN; TMR3_DIS;
        /* 场景1按住 P05 的 A 键，不能误触发 P14 的 MODE。 */
        P0_5=(scenario!=1U);
        check_power_on_mode();
        assert((P1_PUE & 0x10U)!=0U && (P1_PDE & 0x10U)==0U);
        assert((P1_IE & 0x10U)!=0U && (P1_OE & 0x10U)==0U);
        assert(watchdog_calls>=6U);
        assert(delay_calls==(pin_pressed ? 1U : 0U));
        assert(Rx_flag==(scenario==2U ? 1U : 0U));
        assert(mode==(scenario==2U ? 1U : 0U));
        if(scenario==2U)
        {
            assert(conmonct_frist==1U);
            assert(power_on_mode_flag==1U);
            assert((P1_OE & 0x20U)!=0U && (P2_OE & 1U)!=0U);
            assert(P15==1U && P20==1U && (TMR3_C0 & 0x80U)!=0U);
            one_iteration();
            assert(P15==1U && P20==1U && (P1_OE & 0x20U)!=0U && (P2_OE & 1U)!=0U);
            TMR3_IF=1U; INT2Interrupt();
            assert(P15==0U && P20==0U);
            one_iteration();
            assert(P15==0U && P20==0U && (P1_OE & 0x20U)!=0U && (P2_OE & 1U)!=0U);
            TMR3_IF=1U; INT2Interrupt();
            assert(P15==1U && P20==1U);
            /* 松开按键或修改连接标志，都不解除本次上电锁存。 */
            pin_pressed=0U; conmonct_frist=0U; one_iteration();
            assert(power_on_mode_flag==1U && receive_calls==0U);
        }
        else
        {
            assert(conmonct_frist==0U && (TMR3_C0 & 0x80U)==0U);
            assert(power_on_mode_flag==0U);
            one_iteration();
            assert((P1_OE & 0x20U)!=0U && (P2_OE & 1U)==0U);
            /* 后续按 MODE 不会重复执行上电检测。 */
            pin_pressed=1U; one_iteration();
            assert(conmonct_frist==0U && (TMR3_C0 & 0x80U)==0U);
            assert(receive_calls==2U);
        }
        assert(reports==(scenario==2U ? 3U : 0U));
        Rx_flag=2U; one_iteration();
        assert(reports==(scenario==2U ? 4U : 1U) && mode_changes==1U);
        assert(receive_calls==(scenario==2U ? 0U : 3U));
    }
    puts("上电 MODE：按键消抖、双灯闪烁、触发后跳过接收解析及复位清除锁存检查通过。");
    return 0;
}
