#define LP_TK_NUM_0  0
#include "LP_lib_tk.h"
idata uchar  LP_SensorCounted;
idata uchar  LP_ScanTimes;
idata  uchar fast_track[LP_AllSensorNums];
idata  uint  LP_BaseLine[LP_AllSensorNums];
idata  uchar LP_TKThreshold[LP_AllSensorNums];
extern idata uint  SFRDATA[];
void LP_TK_scan(){
uint ov_cnt;
TK_IF = 0;
if ((LP_SensorCounted < LP_AllSensorNums) && (TK_C0&0x01)==0x00) {
  P2_OE |= 0x01;
  P2_0 = 0;
  switch (LP_SensorCounted){
#ifdef LP_TK_NUM_0
    case LP_TK_NUM_0:
      P0_OE &= ~(0x0);  //p0
      P1_OE &= ~(0xf);  //p1
      P2_OE &= ~(0x0);  //p2
      TK_CHEL = 0x1;
      TK_CHEH = 0xe0;
      LP_TKThreshold[LP_TK_NUM_0] = LP_TK0_ini;
      break;
#endif
#ifdef LP_TK_NUM_1
    case LP_TK_NUM_1:
      P0_OE &= ~(0x0);  //p0
      P1_OE &= ~(0x0);  //p1
      P2_OE &= ~(0x0);  //p2
      TK_CHEL = 0x0;
      TK_CHEH = 0x0;
      LP_TKThreshold[LP_TK_NUM_1] = LP_TK1_ini;
      break;
#endif
#ifdef LP_TK_NUM_2
    case LP_TK_NUM_2:
      P0_OE &= ~(0x0);  //p0
      P1_OE &= ~(0x0);  //p1
      P2_OE &= ~(0x0);  //p2
      TK_CHEL = 0x0;
      TK_CHEH = 0x0;
      LP_TKThreshold[LP_TK_NUM_2] = LP_TK2_ini;
      break;
#endif
#ifdef LP_TK_NUM_3
    case LP_TK_NUM_3:
      P0_OE &= ~(0x0);  //p0
      P1_OE &= ~(0x0);  //p1
      P2_OE &= ~(0x0);  //p2
      TK_CHEL = 0x0;
      TK_CHEH = 0x0;
      LP_TKThreshold[LP_TK_NUM_3] = LP_TK3_ini;
      break;
#endif
#ifdef LP_TK_NUM_4
    case LP_TK_NUM_4:
      P0_OE &= ~(0x0);  //p0
      P1_OE &= ~(0x0);  //p1
      P2_OE &= ~(0x0);  //p2
      TK_CHEL = 0x0;
      TK_CHEH = 0x0;
      LP_TKThreshold[LP_TK_NUM_4] = LP_TK4_ini;
      break;
#endif
#ifdef LP_TK_NUM_5
    case LP_TK_NUM_5:
      P0_OE &= ~(0x0);  //p0
      P1_OE &= ~(0x0);  //p1
      P2_OE &= ~(0x0);  //p2
      TK_CHEL = 0x0;
      TK_CHEH = 0x0;
      LP_TKThreshold[LP_TK_NUM_5] = LP_TK5_ini;
      break;
#endif
    }
    WDT_OP=0x5a;   //clr wdt
    TK_IF = 0;
    if((TK_C0&0x01)==0x00){
      if(TK_IF==0x00) {
        P2_OE &= 0xfe;
        TK_C0 |= 0x01;
        TK_INT_EN;
        IDLE_MD;
        ov_cnt  =0;
        while(TK_IF==0) {
          ov_cnt = ov_cnt + 1;
          CLR_WDT;
          if(ov_cnt>0xff00) {
            TK_C0 &= 0x7f;
            TK_C0 |= 0x80;
            break;
          }
        }
        P2_OE |= 0x01;
        P2_0 = 0;
      }
    }
  }
}
void LP_tk_data_store(){
if(TK_IF){
  P2_OE |= 0x01;
  P2_0 = 0;
  if((TK_C0 & 0x0C) == 0) {
    SFRDATA[LP_SensorCounted] = TK_CNTH;
    SFRDATA[LP_SensorCounted] = SFRDATA[LP_SensorCounted]<<8;
    SFRDATA[LP_SensorCounted] = SFRDATA[LP_SensorCounted] + TK_CNTL;
    switch (LP_SensorCounted){
#ifdef LP_TK_NUM_0
      case LP_TK_NUM_0:
        P0_OE |=0x0;  //p0
        P1_OE |=0xf;  //p1
        P2_OE |=0x0;  //p2
        break;
#endif
#ifdef LP_TK_NUM_1
      case LP_TK_NUM_1:
        P0_OE |=0x0;  //p0
        P1_OE |=0x0;  //p1
        P2_OE |=0x0;  //p2
        break;
#endif
#ifdef LP_TK_NUM_2
      case LP_TK_NUM_2:
        P0_OE |=0x0;  //p0
        P1_OE |=0x0;  //p1
        P2_OE |=0x0;  //p2
        break;
#endif
#ifdef LP_TK_NUM_3
      case LP_TK_NUM_3:
        P0_OE |=0x0;  //p0
        P1_OE |=0x0;  //p1
        P2_OE |=0x0;  //p2
        break;
#endif
#ifdef LP_TK_NUM_4
      case LP_TK_NUM_4:
        P0_OE |=0x0;  //p0
        P1_OE |=0x0;  //p1
        P2_OE |=0x0;  //p2
        break;
#endif
#ifdef LP_TK_NUM_5
      case LP_TK_NUM_5:
        P0_OE |=0x0;  //p0
        P1_OE |=0x0;  //p1
        P2_OE |=0x0;  //p2
        break;
#endif
      default:
        TK_CHEH = 0X00;
        TK_CHEL = 0X00;
        break;
      }
      LP_SensorCounted ++;
    }
    else{
      TK_C0 &= 0x7f;
      TK_C0 |= 0x80;
    }
    TK_IF = 0;
    TK_CHEH = 0X00;
    TK_CHEL = 0X00;
  }
}
