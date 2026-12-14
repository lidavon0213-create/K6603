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


#define u8 unsigned char
#define u16 unsigned int
#define uint16_t unsigned int
#define delay_time 5
#define abc_big_data 2000
#define abc_small_data 1900
#undef CLK_SHIFT_D
#define CLK_SHIFT_D (test_regs[0xff].byte)
static u8 key[16],LF,LB,LL,LR,RF,RB,RL,RR,L2,R2,continuous_flag,mode_touch_flag;
static volatile u8 light_p15_mux;
static u8 Rx_flag,tm1_cnt,tm1_max_cnt,wait_light_type;
static u16 LFB_first_data,LLR_first_data,RFB_first_data,RLR_first_data;
static unsigned int pressed,bounce,delays,adc_reads;
static unsigned int adc_values[32];
/* 按键编号：上下右左、Y/A/X/B、左右摇杆按下、R1、MODE、TURBO。 */
static unsigned char down(unsigned int bit) { return (pressed & (1U<<bit))!=0U; }
static void sample_inputs(void)
{
    P1_7=down(1) ? 0U : down(0) ? 1U : ((P1_PUE & 0x80U)!=0U);
    P1_6=down(3) ? 0U : down(2) ? 1U : ((P1_PUE & 0x40U)!=0U);
    P1_0=!down(4); P0_5=!down(5); P0_6=!down(6); P0_7=!down(7);
    P0_4=!down(8); P0_2=!down(9); P1_1=!down(10);
    P1_4=down(11) ? 0U : down(12) ? 1U : ((P1_PUE & 0x10U)!=0U);
    ADC_IF=1U;
}
#undef CLR_WDT
#define CLR_WDT sample_inputs()
void delay_1ms(unsigned int milliseconds)
{
    (void)milliseconds; delays++;
    if (bounce) { pressed=0U; }
    sample_inputs();
}
unsigned int ADC_DATA_RD(void) { adc_reads++; return adc_values[ADC_C0 & 31U]; }
u8 count_adc_percent(u8 channel,u8 way) { return channel*10U+way; }
void UART0_BRR_WR(unsigned int brr)
{
	unsigned int tmp_data;
	tmp_data =brr>>8;
	UART0_BRL =  (unsigned char)brr;
	UART0_BRH =  (unsigned char)tmp_data;
}void system_init()
{
	delay_1ms(1);
	// SYSCK_DIV8;
	SYSCK_DIV2; // 16M/2 = 8M
	// SYSCK_DIV1;
	delay_1ms(1);
	WKUP_T_8US;
	delay_1ms(1);
	WDT_LRC_500MS;
}void PORT_Init()
{

	/* 原理图：F062 P12 TX 接 SUM7876 IO0，P13 RX 接 IO1。 */
	P12_SET;
	P12_IN_DIS;
	P12_PU_DIS;
	P12_PD_DIS;
	P12_OUT_EN;
	P12_FUN_TX0;

	P13_OUT_DIS;
	P13_IN_EN;
	P13_PU_EN;
	P13_PD_DIS;

	P13_FUN_RX0;
}void UART_Init()
{
	UART0_RX8;	  // 八位数据接收
	UART0_TX8_1S; // 发送为发送一个stop位
	// UART0_BRR_WR(832);  //8M/(832+1)=9600	8M为系统时钟
	// UART0_BRR_WR(140);		//115200
	// UART0_BRR_WR(139);
	UART0_BRR_WR(69); // 8 MHz、115200 标称档、P12/P13
	// UART0_BRR_WR(17);
	// UART0_BRR_WR(35);		//115200
	UART0_RX0_INT_EN; // 接收中断使能
	INT5_EN;		  // UART所属中断使能
	GIE_EN;			  // 总中断开启，接收到数据后进中断，数据加1后发送出来
}void ADC_Init()
{
	ADC_EN;
	VREF_EN; // ADC参考使用配置
	ADC_RVDD_AVG2;
	ADC_C2 &= 0xf8;
	ADC_C2 |= 0x02; // 采用时间
	delay_1ms(1);
}void control_light(u8 light_type)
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
}void INT1Interrupt()
{

	if(TMR1_IF)
	{
		/* 定时器3闪灯时暂停分时驱动，避免两路灯效互相覆盖。 */
		if (light_p15_mux && ((TMR3_C0 & 0x80) == 0))
		{
			P15 ^= 1;
		}
		
		if(tm1_cnt == tm1_max_cnt)
		{
			wait_light_type++;
			tm1_cnt = 0;
		}

		tm1_cnt++;
		TMR1_IF = 0;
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
}void conmonct_wait_light_disable()
{
	light_p15_mux = 0;
	TMR1_DIS;

	P15_OUT_DIS;
	P15_IN_DIS;
	
	P20_OUT_DIS;
	P20_IN_DIS;
}void key_init(void)
{
	/* 撤销旧 GPIO/ADC 复用，P12/P13 的 UART 复用由 PORT_Init 保留。 */
	P0_FUNC0 = 0;
	P0_FUNC1 = 0;
	P0_FUNC2 = 0;
	P0_FUNC3 = 0;
	P1_FUNC0 = 0;
	P1_FUNC2 = 0;
	P1_FUNC3 = 0;
	P2_FUNC0 = 0;

	/* P05=A、P06=X、P07=B、P10=Y，均为上拉低电平按键。 */
	P05_OUT_DIS;
	P05_IN_EN;
	P05_PD_DIS;
	P05_PU_EN;

	P06_OUT_DIS;
	P06_IN_EN;
	P06_PD_DIS;
	P06_PU_EN;

	P07_OUT_DIS;
	P07_IN_EN;
	P07_PD_DIS;
	P07_PU_EN;

	P10_OUT_DIS;
	P10_IN_EN;
	P10_PD_DIS;
	P10_PU_EN;

	/* 实板 P11 是 R1，P04/P02 分别是左右摇杆按下。 */
	P11_OUT_DIS;
	P11_IN_EN;
	P11_PD_DIS;
	P11_PU_EN;

	P04_OUT_DIS;
	P04_IN_EN;
	P04_PD_DIS;
	P04_PU_EN;

	P02_OUT_DIS;
	P02_IN_EN;
	P02_PD_DIS;
	P02_PU_EN;

	/* P17 上下、P16 左右，扫描时切换弱上下拉。 */
	P17_OUT_DIS;
	P17_IN_EN;
	P17_PU_DIS;
	P17_PD_DIS;

	P16_OUT_DIS;
	P16_IN_EN;
	P16_PU_DIS;
	P16_PD_DIS;

	/* 四轴模拟输入：左纵 P00、左横 P21、右纵 P03、右横 P01。 */
	P00_OUT_DIS;
	P00_IN_DIS;
	P00_PU_DIS;
	P00_PD_DIS;

	P21_OUT_DIS;
	P21_IN_DIS;
	P21_PU_DIS;
	P21_PD_DIS;

	P03_OUT_DIS;
	P03_IN_DIS;
	P03_PU_DIS;
	P03_PD_DIS;

	P01_OUT_DIS;
	P01_IN_DIS;
	P01_PU_DIS;
	P01_PD_DIS;

	/* P14 共用 MODE/TURBO，默认上拉，MODE 按下接地。 */
	P14_OUT_DIS;
	P14_IN_EN;
	P14_PD_DIS;
	P14_PU_EN;

	/* P15/P20 各控制两颗灯；默认高阻关闭，点亮时使用推挽。 */
	P15_OUT_DIS;
	P15_IN_DIS;
	P15_PU_DIS;
	P15_PD_DIS;
	P15_OD_DIS;

	P20_OUT_DIS;
	P20_IN_DIS;
	P20_PU_DIS;
	P20_PD_DIS;
	P20_OD_DIS;
}void clear_key(void)
{
	u8 i;
	for (i = 0; i < 16; i++)
	{
		key[i] = 0;
	}
	L2 = 0;
	R2 = 0;
	continuous_flag = 0;
}void key_Joystick_choose(void)
{
	LF = count_adc_percent(0x01, 2);
	LB = count_adc_percent(0x01, 1);
	LL = count_adc_percent(0x02, 3);
	LR = count_adc_percent(0x02, 4);
	RF = count_adc_percent(0x04, 6);
	RB = count_adc_percent(0x04, 5);
	RL = count_adc_percent(0x03, 7);
	RR = count_adc_percent(0x03, 8);

}void check_function_shoulder(void)
{
	if (P1_1 == 0) // R1，按实板功能修正原理图标记
	{
		delay_1ms(delay_time);
		if (P1_1 == 0)
		{
			key[2] = 1;
		}
	}

	if (P0_2 == 0) // 右摇杆按下
	{
		delay_1ms(delay_time);
		if (P0_2 == 0)
		{
			key[6] = 1;
		}
	}
	if (P0_4 == 0) // 左摇杆按下
	{
		delay_1ms(delay_time);
		if (P0_4 == 0)
		{
			key[4] = 1;
		}
	}

	P14_PU_DIS;
	P14_PD_EN;
	CLR_WDT;
	CLR_WDT;
	CLR_WDT;
	if (P1_4) // TURBO 经 10K 电阻接电源
	{
		delay_1ms(delay_time);
		if (P1_4)
		{
			continuous_flag = 0xBB;
		}
	}

	P14_PD_DIS;
	P14_PU_EN;
	CLR_WDT;
	CLR_WDT;
	CLR_WDT;
	if (P1_4 == 0) // MODE 直接接地
	{
		delay_1ms(delay_time);
		if (P1_4 == 0)
		{
			key[12] = 1;
			mode_touch_flag = 1;
		}
	}

	if (P1_0 == 0) // Y
	{
		delay_1ms(delay_time);
		if (P1_0 == 0)
		{
			key[15] = 1;
		}
	}
	if (P0_5 == 0) // A
	{
		delay_1ms(delay_time);
		if (P0_5 == 0)
		{
			key[3] = 1;
		}
	}
	if (P0_7 == 0) // B
	{
		delay_1ms(delay_time);
		if (P0_7 == 0)
		{
			key[14] = 1;
		}
	}
	if (P0_6 == 0) // X
	{
		delay_1ms(delay_time);
		if (P0_6 == 0)
		{
			key[7] = 1;
		}
	}
}void check_direction_mode(void)
{
	P17_PU_DIS;
	P17_PD_EN;
	CLR_WDT;
	CLR_WDT;
	CLR_WDT;
	if (P1_7) // 上
	{
		delay_1ms(delay_time);
		if (P1_7)
		{
			key[8] = 1;
		}
	}
	P17_PD_DIS;
	P17_PU_EN;
	CLR_WDT;
	CLR_WDT;
	CLR_WDT;
	if (P1_7 == 0) // 下
	{
		delay_1ms(delay_time);
		if (P1_7 == 0)
		{
			key[9] = 1;
		}
	}

	P16_PU_DIS;
	P16_PD_EN;
	CLR_WDT;
	CLR_WDT;
	CLR_WDT;
	if (P1_6) // 右
	{
		delay_1ms(delay_time);
		if (P1_6)
		{
			key[10] = 1;
		}
	}
	P16_PD_DIS;
	P16_PU_EN;
	CLR_WDT;
	CLR_WDT;
	CLR_WDT;
	if (P1_6 == 0) // 左
	{
		delay_1ms(delay_time);
		if (P1_6 == 0)
		{
			key[11] = 1;
		}
	}
}
#define tim_adc 0
uint16_t key_Joystick(u8 channe)
{
	uint16_t data1 = 0x00;
	ADC_RVDD_AVG2;		// 配置参考源	电源电压
	if (channe == 0x02) // L左右
	{
		ADC_P21_AN8;
	}
	else if (channe == 0x01) // L上下
	{
		ADC_P00_AN7;
	}
	else if (channe == 0x04) // R上下
	{
		ADC_P03_AN5;
	}
	else if (channe == 0x03) // R左右
	{
		ADC_P01_AN6;
	}
	else
	{
		/* P13 为串口、P04 为按键，拒绝旧版模拟扳机通道。 */
		return 0;
	}

	delay_1ms(tim_adc);
	ADC_SOFT_TG; // 开启ADC转换
	ADC_WAIT;
	ADC_INT_IF_CLR; // 清中断标志位

	ADC_SOFT_TG; // 开启ADC转换
	ADC_WAIT;
	data1 = ADC_DATA_RD(); // 获取第二次转换的值
	ADC_INT_IF_CLR;		   // 清中断标志位

	// printf("%d\n",data1);
	return data1;
}static u16 initial_axis(u8 channel)
{
	if (key_Joystick(channel) > 1950)
	{
		return abc_big_data;
	}
	return abc_small_data;
}void choose_first_data(void)
{
	LFB_first_data = initial_axis(1);
	LLR_first_data = initial_axis(2);
	RFB_first_data = initial_axis(4);
	RLR_first_data = initial_axis(3);
}
static void assert_keys(unsigned int mask)
{
    unsigned int i;
    unsigned char expected[16]={0};
    expected[8]=((mask&1U)!=0U && (mask&2U)==0U);
    expected[9]=((mask&2U)!=0U);
    expected[10]=((mask&4U)!=0U && (mask&8U)==0U);
    expected[11]=((mask&8U)!=0U);
    expected[15]=(mask>>4)&1U; expected[3]=(mask>>5)&1U;
    expected[7]=(mask>>6)&1U; expected[14]=(mask>>7)&1U;
    expected[4]=(mask>>8)&1U; expected[6]=(mask>>9)&1U;
    expected[2]=(mask>>10)&1U;
    expected[12]=(mask>>11)&1U;
    for(i=0;i<16;i++) { assert(key[i]==expected[i]); }
    assert(R2==0U);
    assert(L2==0U);
    assert(continuous_flag==((mask&(1U<<12)) && !(mask&(1U<<11)) ? 0xBBU : 0U));
    assert(mode_touch_flag==expected[12]);
}
int main(void)
{
    unsigned int mask,i;
    memset(test_regs,0,sizeof(test_regs));
    /* 模拟旧复用残留，确认只保留 P12/P13 串口。 */
    P0_FUNC0=P0_FUNC1=P0_FUNC2=P0_FUNC3=0xFFU;
    P1_FUNC0=P1_FUNC1=P1_FUNC2=P1_FUNC3=P2_FUNC0=0xFFU;
    system_init(); PORT_Init(); UART_Init(); key_init(); ADC_Init();
    assert((CLK_C0&15U)==1U && UART0_BRL==69U && UART0_BRH==0U);
    assert(UART0_TXC==2U && UART0_RXC==1U && GIE && INT5_IE && (UART_IE&1U));
    assert(P1_FUNC1==0x22U);
    assert(P0_FUNC0==0U && P0_FUNC1==0U && P0_FUNC2==0U && P0_FUNC3==0U);
    assert(P1_FUNC0==0U && P1_FUNC2==0U && P1_FUNC3==0U && P2_FUNC0==0U);
    assert(P0_OE==0U && P1_OE==4U && (P2_OE&3U)==0U);
    assert(P0_IE==0xF4U && P1_IE==0xDBU && (P2_IE&3U)==0U);
    assert(P0_PUE==0xF4U && P1_PUE==0x1BU && (P2_PUE&3U)==0U);
    assert(P0_PDE==0U && P1_PDE==0U && (P2_PDE&3U)==0U);
    for(mask=0;mask<8192U;mask++)
    {
        pressed=mask; bounce=0U; mode_touch_flag=0U; clear_key(); sample_inputs();
        check_direction_mode(); check_function_shoulder();
        assert_keys(mask);
        /* 全部扫描不得驱动按钮或摇杆引脚。 */
        assert(P0_OE==0U && P1_OE==4U && (P2_OE&3U)==0U);
        key_Joystick_choose();
        assert(LF==12U && LB==11U && LL==23U && LR==24U);
        assert(RF==46U && RB==45U && RL==37U && RR==38U);
        assert(R2==0U && key[2]==((mask>>10)&1U));
    }
    /* 每个单键在消抖等待时松开，不应保留其按下标志。 */
    for(i=0;i<13;i++)
    {
        pressed=1U<<i; bounce=1U; mode_touch_flag=0U; clear_key(); sample_inputs();
        check_direction_mode(); check_function_shoulder(); assert_keys(0U);
    }
    bounce=0U; pressed=0U;
    adc_values[7]=2010U; adc_values[8]=1800U; adc_values[5]=1800U; adc_values[6]=2010U;
    assert(key_Joystick(1)==2010U && (ADC_C0&31U)==7U);
    assert(key_Joystick(2)==1800U && (ADC_C0&31U)==8U);
    assert(key_Joystick(3)==2010U && (ADC_C0&31U)==6U);
    assert(key_Joystick(4)==1800U && (ADC_C0&31U)==5U);
    i=adc_reads;
    assert(key_Joystick(5)==0U && key_Joystick(6)==0U && adc_reads==i);
    choose_first_data();
    assert(LFB_first_data==2000U && LLR_first_data==1900U);
    assert(RFB_first_data==1900U && RLR_first_data==2000U);
    /* H3.5 新灯组合；XInput 两灯共用 P15，通过中断分时点亮。 */
    for(i=0;i<=5;i++)
    {
        control_light(i);
        assert(P0_OE==0U && (P1_OE&~0x20U)==4U);
        assert((P1_IE&0x20U)==0U && (P2_IE&1U)==0U);
        assert((P1_OE&0x20U)==(i ? 0x20U : 0U));
        assert((P2_OE&1U)==((i==2U || i==3U || i==4U) ? 1U : 0U));
        assert(light_p15_mux==(i==1U));
        if(i==2U) { assert(P15==0U && P20==0U); }
        if(i==1U)
        {
            unsigned int tick;
            unsigned char previous;
            assert(TMR1_C0&0x80U);
            for(tick=0U;tick<1000U;tick++)
            {
                previous=P15;
                control_light(1U);
                assert(P15==previous);
                TMR1_IF=0U; INT1Interrupt(); assert(P15==previous);
                TMR1_IF=1U; INT1Interrupt(); assert(P15!=previous);
                assert((P2_OE&1U)==0U && (P1_OE&~0x20U)==4U);
            }
            previous=P15; TMR3_EN;
            TMR1_IF=1U; INT1Interrupt(); assert(P15==previous);
            TMR3_DIS;
        }
        if(i==3U) { assert(P15==0U && P20==1U); }
        if(i==4U) { assert(P15==1U && P20==1U); }
        if(i==5U) { assert(P15==0U); }
    }
    /* 已进入模式时退出模式1关闭定时器；等待连接时保留等待灯计时。 */
    for(i=0U;i<2U;i++)
    {
        Rx_flag=!i;
        if(i) { TMR1_EN; } else { TMR1_DIS; }
        control_light(1U); control_light(1U); control_light(5U);
        assert(((TMR1_C0&0x80U)!=0U)==i && !light_p15_mux);
        TMR1_IF=1U; INT1Interrupt(); assert(P15==0U);
    }
    Rx_flag=1U;
    control_light(1U); control_light(0U);
    assert(!light_p15_mux && !(P1_OE&0x20U) && !(P2_OE&1U));
    /* 等待灯只亮单颗 LED，定时器继续计时但不得翻转 P15。 */
    Rx_flag=0U; TMR1_EN;
    for(i=1U;i<=4U;i++)
    {
        unsigned char previous;
        control_light(1U);
        conmonct_wait_light_enable(i);
        assert(!light_p15_mux && (TMR1_C0&0x80U));
        assert((P1_OE&0x20U)==((i==1U || i==4U) ? 0x20U : 0U));
        assert((P2_OE&1U)==((i==2U || i==3U) ? 1U : 0U));
        assert((P1_OE&~0x20U)==4U && P0_OE==0U);
        if(i==1U) { assert(P15==0U); }
        if(i==2U) { assert(P20==0U); }
        if(i==3U) { assert(P20==1U); }
        if(i==4U) { assert(P15==1U); }
        previous=P15; TMR1_IF=1U; INT1Interrupt(); assert(P15==previous);
    }
    tm1_max_cnt=50U; wait_light_type=5U;
    conmonct_wait_light_enable(5U);
    assert(tm1_max_cnt==60U && wait_light_type==1U);
    assert(!(P1_OE&0x20U) && !(P2_OE&1U) && (TMR1_C0&0x80U));
    conmonct_wait_light_enable(1U); conmonct_wait_light_disable();
    assert(!light_p15_mux && !(TMR1_C0&0x80U));
    assert(!(P1_OE&0x20U) && !(P2_OE&1U));
    puts("H3.4 原理图：18个IO配置、8192组按键组合、13组消抖、ADC通道与校准、灯极性检查通过。");
    return 0;
}
