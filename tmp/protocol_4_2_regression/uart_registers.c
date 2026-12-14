
#include <stdint.h>
#include <stdio.h>
#define u8 uint8_t
#define u16 uint16_t
#define pdata
#define xdata
#define DEF_SET_BIT0 1
#define DEF_SET_BIT1 2
#define DEF_SET_BIT2 4
#define DEF_SET_BIT3 8
#define DEF_SET_BIT4 16
#define DEF_SET_BIT5 32
#define DEF_SET_BIT6 64
#define DEF_SET_BIT7 128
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


#undef CLK_SHIFT_D
#define CLK_SHIFT_D (test_regs[0xff].byte)
void delay_1ms(u16 delay) { (void)delay; }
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

	P00_SET;
	P00_IN_DIS;
	P00_OUT_EN;	 // TX
	P00_FUN_TX0; // uart FUN

	P01_IN_EN;
	P01_OUT_DIS;
	P01_PU_EN;
	P01_PD_DIS;

	P01_FUN_RX0; // RX
}void UART_Init()
{
	UART0_RX8;	  // 八位数据接收
	UART0_TX8_1S; // 发送为发送一个stop位
	// UART0_BRR_WR(832);  //8M/(832+1)=9600	8M为系统时钟
	// UART0_BRR_WR(140);		//115200
	// UART0_BRR_WR(139);
	UART0_BRR_WR(69); // 与 4.2 的串口速率配置一致，串口引脚保留 P00/P01
	// UART0_BRR_WR(17);
	// UART0_BRR_WR(35);		//115200
	UART0_RX0_INT_EN; // 接收中断使能
	INT5_EN;		  // UART所属中断使能
	GIE_EN;			  // 总中断开启，接收到数据后进中断，数据加1后发送出来
}void key_init()
{

//输入检测
	P11_OUT_DIS;
	P11_IN_EN;
	P11_PU_EN;
	P11_PD_DIS;
	
	P02_OUT_DIS;
	P02_IN_EN;
	P02_PU_EN;
	P02_PD_DIS;

	P10_OUT_DIS;
	P10_IN_EN;
	P10_PU_EN;
	P10_PD_DIS;
	
	P12_OUT_DIS;
	P12_IN_EN;
	P12_PU_EN;
	P12_PD_DIS;

//方向
	P16_OUT_EN;
	P16_IN_DIS;
	P16_SET;

	P20_OUT_DIS;
	P20_IN_EN;
	P20_PU_DIS;
	P20_PD_DIS;
		
	P17_OUT_DIS;
	P17_IN_EN;
	P17_PU_DIS;
	P17_PD_DIS;

	

//摇杆
	P14_OUT_DIS;
	P14_IN_DIS;
	P14_PD_DIS;
	P14_PU_DIS;
	
	P15_OUT_DIS;
	P15_IN_DIS;
	P15_PD_DIS;
	P15_PU_DIS;

	P03_OUT_DIS;
	P03_IN_DIS;
	P03_PD_DIS;
	P03_PU_DIS;
	
	P21_OUT_DIS;
	P21_IN_DIS;
	P21_PD_DIS;
	P21_PU_DIS;

//板机键
	
	P13_OUT_DIS;
	P13_IN_DIS;
	P13_PD_DIS;
	P13_PU_DIS;

	P04_OUT_DIS;
	P04_IN_DIS;
	P04_PD_DIS;
	P04_PU_DIS;

//check_Touch
	P05_IN_EN;
	P05_OUT_DIS;
	P05_PU_EN;
	P05_PD_DIS;

//light
	P06_IN_EN;
	P06_OUT_DIS;
	P06_PU_DIS;
	P06_PD_DIS;
	
	P07_IN_EN;
	P07_OUT_DIS;
	P07_PU_DIS;
	P07_PD_DIS;
}
int main(void)
{
    system_init(); PORT_Init(); UART_Init(); key_init();
    assert((CLK_C0 & 0x0FU)==1U);
    assert(P0_FUNC0==0x22U);
    assert((P0_OE & 1U)!=0U && (P0_IE & 1U)==0U);
    assert((P0_IE & 2U)!=0U && (P0_OE & 2U)==0U);
    assert(UART0_BRL==69U && UART0_BRH==0U);
    assert(UART0_RXC==1U && UART0_TXC==2U);
    assert(GIE && INT5_IE && (UART_IE & 1U));
    return 0;
}
