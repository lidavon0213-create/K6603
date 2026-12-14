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


#include <setjmp.h>
#include "ota_protocol.h"
#define data
#define xdata
#undef CLK_SHIFT_D
#define CLK_SHIFT_D (test_regs[0xff].byte)
static jmp_buf done;
static unsigned char marker, valid_app, clear_ok, send_c3, running, jumped;
static unsigned int steps, cleared;
static void tick(void);
#undef CLR_WDT
#define CLR_WDT tick()

#include "ota_protocol.h"
#include "boot_startup.h"

/* Timer2 每约 10 ms 计一次，相邻字节空闲约 30 ms 后丢弃残帧。 */
#define BOOT_FRAME_GAP_TICKS 3U
#define BOOT_SEND_TICKS 50U
/* UART0 中断只负责收字节；256 字节 XDATA 环形缓冲由主循环读取。 */
volatile unsigned char data Boot_RxHead;
volatile unsigned char data Boot_RxTail;
volatile unsigned char data Boot_RxFault;
volatile unsigned char xdata Boot_RxBuffer[256];

/* 串口发送适配函数：等待 UART0 可发送后写入一个字节。 */
void Ota_HwSend(unsigned char value)
{
    while ((UART0_TXC & 0x40U) != 0U)
    {
        CLR_WDT;
    }
    UART0_TXB = value;
}

/* 跳入 0x0800 的应用启动入口；先关闭中断、定时器和 Bootloader 串口。 */
static void jump_application(void)
{
    GIE_DIS;
    UART0_RX0_INT_DIS;
    INT5_DIS;
    TMR2_DIS;
    UART0_RXC = 0U;
    UART0_TXC = 0U;
    /* 跳转前撤销 Boot 串口复用，由应用重新配置 P12/P13。 */
    P12_OUT_DIS;
    P13_OUT_DIS;
    P12_FUN_IO;
    P13_FUN_IO;
    jumped = 1; longjmp(done, 1);
}

/* 上电 TURBO 使 P14 下拉输入读高，约 20 ms 后仍高才确认请求。 */
static void sample_boot_pin(void)
{
    unsigned char debounce_ticks = 0U;

    if (P14 == 0U)
    {
        return;
    }
    TMR2_CLR;
    TMR2_IF = 0U;
    while (debounce_ticks < BOOT_PIN_DEBOUNCE_TICKS)
    {
        CLR_WDT;
        if (TMR2_IF != 0U)
        {
            TMR2_IF = 0U;
            ++debounce_ticks;
        }
    }
    Boot_StartupSample((unsigned char)(P14 != 0U));
}

/* 上电 TURBO 经消抖确认或应用无效则驻留；其余情况直接启动应用。 */
static void run_boot(void)
{
    unsigned char send_ticks = 0U;
    unsigned char frame_idle_ticks = 0U;
    unsigned char value;
    unsigned char led_ticks = 0U;

    GIE_DIS;
    Boot_RxHead = 0U;
    Boot_RxTail = 0U;
    Boot_RxFault = 0U;
    /* 内部 HRC 为 16 MHz，二分频后 Boot 主频为 8 MHz。 */
    SYSCK_DIV2;
    WDT_LRC_2560MS;
    /* 原理图 P15/P20 为灯脚，推挽同相输出；P06/P07 是按键输入。 */
    P15_FUN_IO;
    P20_FUN_IO;
    P15_CLR;
    P20_CLR;
    P15_OD_DIS;
    P20_OD_DIS;
    P15_IN_DIS;
    P20_IN_DIS;
    P15_PU_DIS;
    P20_PU_DIS;
    P15_PD_DIS;
    P20_PD_DIS;
    P15_OUT_EN;
    P20_OUT_EN;
    /* 原理图 TURBO 经 10K 接电源：P14 下拉输入，高有效，不开端口中断。 */
    P14_OUT_DIS;
    P14_FUN_IO;
    P14_IN_EN;
    P14_PU_DIS;
    P14_PD_EN;
    P14_POS_INT_DIS;
    P14_NEG_INT_DIS;
    P14_INT_IF_CLR;
    Boot_StartupInit();
    /* OTA 串口与应用共用 P12 TX/P13 RX，连接 SUM7876 IO0/IO1。 */
    P13_OUT_DIS;
    P13_IN_EN;
    P13_PU_EN; // 接收脚与应用一致，开启上拉、关闭下拉
    P13_PD_DIS;
    P13_FUN_RX0;
    P12_SET;
    P12_IN_DIS;
    P12_PU_DIS;
    P12_PD_DIS;
    P12_OUT_EN;
    P12_FUN_TX0;
    /* 与应用一致，8 MHz 下使用 BRR=69 配置 115200 标称档。 */
    UART0_BRL = 69U;
    UART0_BRH = 0U;
    UART0_TX8_1S;
    UART0_RX8;
    UART0_RX0_IF_CLR;

    /* 约 10 ms 的独立 LRC 节拍，不受主频分频影响；消抖和残帧超时保持不变。 */
    TMR2_DIS;
    TMR2_CY = 0U;
    TMR2_LRC10MS;
    TMR2_DIV8_DIS;
    TMR2_PST_1;
    TMR2_CLR;
    TMR2_IF = 0U;

    /* 从 EEPROM 读取记录，并以应用 Flash 的 16 位累加和决定是否允许启动。 */
    Ota_Init();
    TMR2_CLR;
    TMR2_IF = 0U;
    TMR2_EN;
    UART0_RX0_INT_EN;
    INT5_EN;
    GIE_EN;

    sample_boot_pin();
    running = 1;
    /* 未确认 TURBO 请求且应用有效时直接跳转。 */
    if (Boot_StartupCanJump_by_pin(Ota_AppValid()) != 0U)
    {
        jump_application();
    }
    else
    {
        /* 与协议模块共用同一个全局 RAM 标志，仅阻止跳转，不写 EEPROM。 */
        handshake_seen = 1U;
    }

    for (steps = 0; steps < 400; ++steps)
    {
        CLR_WDT;

        if (Boot_RxFault != 0U)
        {
            /* 接收错误或队列溢出后丢弃残帧，并安全地清空队列。 */
            UART0_RX0_INT_DIS;
            Boot_RxTail = Boot_RxHead;
            Boot_RxFault = 0U;
            UART0_RX0_IF_CLR;
            UART0_RX0_INT_EN;
            Ota_Timeout();
        }
        if (Boot_RxTail != Boot_RxHead)
        {
            value = Boot_RxBuffer[Boot_RxTail];
            ++Boot_RxTail;
            Ota_Input(value);
            /* 收到字节后重新计算约 30 ms 的残帧空闲超时。 */
            frame_idle_ticks = 0U;
        }

        /* 轮询定时标志，不使用定时器中断。 */
        if (TMR2_IF != 0U)
        {
            TMR2_IF = 0U;

            /* 复用约 10 ms 节拍，每十次同时翻转 P15、P20。 */
            if (++led_ticks == 10U)
            {
                led_ticks = 0U;
                P15 ^= 1U;
                P20 ^= 1U;
            }

            // 每轮通知上位机已进入 OTA；接收合法 C3 后，协议层自动停止通知。 */
            if (send_ticks < BOOT_SEND_TICKS)
            {
                ++send_ticks;
            }
            else
            {
                Ota_NotifyReady();
                send_ticks = 0U;
            }

            if (frame_idle_ticks < BOOT_FRAME_GAP_TICKS)
            {
                ++frame_idle_ticks;

                if (frame_idle_ticks == BOOT_FRAME_GAP_TICKS)
                {
                    Ota_Timeout();
                }
            }
        }

        /* 进入本循环前已锁存驻留，本次上电保持等待升级。 */
    }
}

static const unsigned char c3[] = {0x55,0x55,0xC3,0x8A,1,0,1,0,0,0,0,0,0,2};
static void tick(void)
{
    if (!running) { TMR2_IF=1; return; }
    /* 每轮模拟一个 10 ms 节拍；读取的是前面已完成节拍的输出。 */
    assert(P15 == ((steps / 10U) % 2U) && P20 == P15);
    assert((P1_OE & 0x20U) != 0U && (P1_IE & 0x20U) == 0U);
    assert((P2_OE & 1U) != 0U && (P2_IE & 1U) == 0U);
    assert((P1_FUNC2 & 0xF0U) == 0U && (P2_FUNC0 & 15U) == 0U);
    assert((P1_ODE & 0x20U) == 0U && (P2_ODE & 1U) == 0U);
    assert((P1_PUE & 0x20U) == 0U && (P1_PDE & 0x20U) == 0U);
    assert((P2_PUE & 1U) == 0U && (P2_PDE & 1U) == 0U);
    assert((P0_OE & 0xC3U) == 0U);
    TMR2_IF=1;
    if (send_c3 && steps>=100 && steps<114)
    {
        unsigned char v=c3[steps-100];
        if (send_c3==2 && steps==113) { v=3; }
        if (send_c3==3 && steps>=110) { return; }
        Boot_RxBuffer[Boot_RxHead++]=v;
    }
}
unsigned char Ota_HwRead(unsigned int address)
{
    assert(address!=0x8205); /* 任意标记值都不应影响启动。 */
    if(address==0x8200) { return 0xFF; }
    if(address==0x800 && valid_app) { return 2; }
    return 0;
}
unsigned char Ota_HwLoad(unsigned char *s,unsigned int *l,unsigned char *sum)
{ (void)s;(void)l;(void)sum;return 0; }
unsigned char Ota_HwSave(unsigned char s,unsigned int l,const unsigned char *sum)
{ (void)s;(void)l;(void)sum;return 1; }
unsigned char Ota_HwWrite(unsigned int a,unsigned char v) { (void)a;(void)v;return 1; }
static void scenario(unsigned char m,unsigned char pin,unsigned char valid,unsigned char c3kind,unsigned char clear)
{
    marker=m; P05=(pin & 1U) ? 0U : 1U; P10=(pin & 2U) ? 0U : 1U;
    P14=(pin & 4U) ? 1U : 0U; valid_app=valid; send_c3=c3kind; clear_ok=clear;
    P1_FUNC2=P2_FUNC0=0xFFU; P1_ODE=P1_PUE=P1_PDE=0x20U;
    P2_ODE=P2_PUE=P2_PDE=1U; P15=P20=1U;
    running=0; jumped=0; cleared=0;steps=0;
    if(setjmp(done)==0) { run_boot(); }
}
int main(void)
{
    scenario(0xC1,0,1,0,1);
    assert(jumped && steps==0 && marker==0xC1);
    scenario(0xC1,0,1,1,1);
    assert(jumped && steps==0);
    scenario(0xC1,0,1,2,1);
    assert(jumped && steps==0);
    scenario(0xC1,0,1,3,1);
    assert(jumped && steps==0);
    scenario(0xFF,0,1,0,1);
    assert(jumped && steps==0 && cleared==0);
    scenario(0xC1,1,1,0,1);
    assert(jumped && steps==0);
    scenario(0xC1,2,1,0,1);
    assert(jumped && steps==0);
    scenario(0xC1,3,1,0,1);
    assert(jumped && steps==0); /* 原来的 Y+A 不再触发。 */
    scenario(0xC1,4,1,0,1);
    assert(!jumped && steps==400 && marker==0xC1);
    scenario(0xC1,0,0,0,1);
    assert(!jumped && steps==400 && marker==0xC1);
    scenario(0xC1,0,1,0,0);
    assert(jumped && steps==0 && marker==0xC1);
    scenario(0xC1,4,1,1,1);
    assert(!jumped && steps==400 && marker==0xC1);
    scenario(0xFF,4,1,0,1);
    assert(!jumped && steps==400 && marker==0xFF);
    scenario(0xFF,7,1,0,1);
    assert(!jumped && steps==400); /* TURBO 不依赖 Y/A 电平。 */
    puts("Boot TURBO入口、旧Y+A不触发、忽略软件标记、应用有效性及同相闪灯检查通过");
    return 0;
}
