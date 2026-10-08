/*********************************************************
*Copyright (C),  2016-2027,  Shanghai  IC Co., Ltd. 
*文件名:sensor.c
*作  者: 
*版  本:V1.0
*日  期:2017/08/15
*描  述:Touchkey Bottom Driver File
*备  注:
**********************************************************/
#include "common.h"
#include "lib_tk.h"

/* 宏定义 */
#define BaseCalLine	  100
#define BaselineUpdateThreshold 50
extern xdata uchar ScanTimes;	
extern idata uint  SFRDATA[AllSensorNums];
extern idata uchar TKThreshold[AllSensorNums];
extern xdata uint  BaseLine[AllSensorNums];
extern xdata uchar SensorDiff[AllSensorNums];
extern idata uint  RawData[AllSensorNums];

idata uint  int_tk_key_sum;
idata uchar tmp_SensorSeqNum;

xdata uchar GetFinger[AllSensorNums];	    
xdata uchar MovingHold[AllSensorNums];	        
xdata uchar ConfirmMoveingFlag[AllSensorNums];	
//xdata uchar JumppingUpdata[AllSensorNums];	    
xdata uint  BaseLineFollowSpeed[AllSensorNums]; 
xdata uint  IIR_Filter[AllSensorNums];
xdata uchar mut_key;
xdata uchar mut_sendiff;
/*********************************************************
void TK_key_out(uchar AllNums, uchar Debounce)
描  述:	高功耗TouchKey判别按键
输入值: 无
输出值: 无
返回值: 无 
**********************************************************/	   
uint TK_key_out(uchar AllNums, uchar Debounce,uchar lp_mode){
  uchar i,k;
  uint  tmp_delta;
  if (ScanTimes < 20)  {
    WDT_OP=0x5a;
    tmp_SensorSeqNum = 0;	
    int_tk_key_sum = 0;
    for (i = 0; i < AllNums; i ++) {
      if(ScanTimes==0){
        BaseLineFollowSpeed[i] =BaseCalLine;
        BaseLine[i] = 0;
        ConfirmMoveingFlag[i] = 0;
        MovingHold[i] = 0;
        IIR_Filter[i] = 0;
        RawData[i] = 0;
      }
			if(IIR_Filter[i] <50)  {
				IIR_Filter[i] = SFRDATA[i];
				RawData[i] = IIR_Filter[i];
			}
			else {
				IIR_Filter[i] = IIR_Filter[i] - (IIR_Filter[i]>>2) + SFRDATA[i]; 
				RawData[i] = IIR_Filter[i]>>2;
			}
			BaseLine[i] = RawData[i];
    }
    ScanTimes = ScanTimes+1;
    return int_tk_key_sum;	
  }
  else {
    for (i = 0; i < AllNums; i ++){
      WDT_OP=0x5a;
      tmp_SensorSeqNum = 0;
      if(lp_mode==0x01) {
      	RawData[i]     = SFRDATA[i];

      	IIR_Filter[i]  = SFRDATA[i];
      }
      else {
        if(IIR_Filter[i] <50)  {
          IIR_Filter[i] = SFRDATA[i];
          RawData[i] = IIR_Filter[i]>>2;
        }
        else {
          IIR_Filter[i] = IIR_Filter[i] - (IIR_Filter[i]>>2) + SFRDATA[i]; 
          RawData[i] = IIR_Filter[i]>>2;                                   
        }
      }
			
      SensorDiff[i] = 0;      
      GetFinger[i] = 0;	
      tmp_delta	= 0;
      if (RawData[i] < BaseLine[i]){
        tmp_delta = BaseLine[i] - RawData[i];	
      }

			if(tmp_delta>0xff) {
				tmp_delta = 0xFF;
			}
      SensorDiff[i] = (uchar)tmp_delta;
      if (SensorDiff[i] > TKThreshold[i]) {
        GetFinger[i] = SensorDiff[i] - TKThreshold[i];	  
      }

      if (GetFinger[i] > 0) {
        BaseLineFollowSpeed[i] = BaseCalLine;	
//        JumppingUpdata[i] = 0;
        MovingHold[i] += 1;	                      
        if (MovingHold[i] >= Debounce) {
          ConfirmMoveingFlag[i] = 1;	          
          tmp_SensorSeqNum = i + 1;
          MovingHold[i] = Debounce;
        }
      }
      else{
        if (MovingHold[i] < 1)  {
          ConfirmMoveingFlag[i] = 0;
          switch (i+1) {
          case 1:
            int_tk_key_sum &= 0xfffe;
            break;
          case 2: 
            int_tk_key_sum &= 0xfffd;
            break;
          case 3: 
            int_tk_key_sum &= 0xfffb;
            break;
          case 4: 
            int_tk_key_sum &= 0xfff7;
            break;
          case 5: 
            int_tk_key_sum &= 0xffef;
            break;
          case 6: 
            int_tk_key_sum &= 0xffdf;
            break;
          case 7: 
            int_tk_key_sum &= 0xffbf;
            break;
          case 8: 
            int_tk_key_sum &= 0xff7f;
            break;
          case 9: 
            int_tk_key_sum &= 0xfeff;
            break;
          case 10: 
            int_tk_key_sum &= 0xfdff;
            break;
          case 11:
            int_tk_key_sum &= 0xfbff;
            break;
          case 12: 
            int_tk_key_sum &= 0xf7ff;
            break;
          case 13: 
            int_tk_key_sum &= 0xefff;
            break;
          case 14: 
            int_tk_key_sum &= 0xdfff;
            break;
          case 15: 
            int_tk_key_sum &= 0xbfff;
            break;
          default:
            break;
          }
        }
        else {
          MovingHold[i] -= 1;
        }
      }


//#if(AllSensorNums>2)
      if(i==AllSensorNums) {
				mut_sendiff   = 0;
				mut_key       = 0;
				for (k = 0; k < AllNums; k ++){
					if(GetFinger[k]>0)  {
						mut_key = mut_key + 1;
					}
					if(SensorDiff[k]>(TKThreshold[k]/4)){
						mut_sendiff = mut_sendiff + 1;
					}
				}
				if(mut_key>1 || mut_sendiff>1) {
				  for (k = 0; k < AllNums; k ++){
						MovingHold[k] = 0;
//						JumppingUpdata[k] = 0;
						BaseLineFollowSpeed[k] = 0;
				  }
				}
			}
//#endif
      if (ConfirmMoveingFlag[i] > 0){ //有按键情况下把跟踪值清零，否则进行跟踪
//        JumppingUpdata[i] = 0;
        BaseLineFollowSpeed[i] = BaseCalLine;	
      }
      else {
        if (SensorDiff[i] > 0) {
          BaseLineFollowSpeed[i] --;   
          if (SensorDiff[i] > 5)	{
            BaseLineFollowSpeed[i] = BaseLineFollowSpeed[i] - 1; 
						if(lp_mode==0x01) {
              BaseLineFollowSpeed[i] = BaseLineFollowSpeed[i] - 2; 
						}
          }
        }
        else{
          BaseLineFollowSpeed[i] ++;
          if((RawData[i] - BaseLine[i])>5) {
            BaseLineFollowSpeed[i] = BaseLineFollowSpeed[i] + 1; 
						if(lp_mode==0x01) {
              BaseLineFollowSpeed[i] = BaseLineFollowSpeed[i] - 2; 
						}
          }
        }
        
        if (BaseLineFollowSpeed[i] > (BaseCalLine + BaselineUpdateThreshold))	{
          BaseLine[i] += 1;
          BaseLineFollowSpeed[i] = BaseCalLine;	                                   
        }
        else if (BaseLineFollowSpeed[i] < (BaseCalLine - BaselineUpdateThreshold)){
          if (BaseLine[i] > RawData[i]){
            BaseLine[i] -= 1;
          }
          BaseLineFollowSpeed[i] = BaseCalLine;
        }
      }

//			if(RawData[i] > BaseLine[i]) {
//         tmp_delta = RawData[i] - BaseLine[i];
//			}
//      if (tmp_delta>12){      //出现持续扫描值大于背景值16，可进行阶梯式变化
//        JumppingUpdata[i] ++;
//				if(lp_mode==1) {
//          JumppingUpdata[i] = JumppingUpdata[i] + 6;
//				}
//        if (JumppingUpdata[i] > 50) {
//          JumppingUpdata[i] = 0;
//          BaseLineFollowSpeed[i] = BaseCalLine;
//          BaseLine[i] =BaseLine[i]+12;
//        }
//      }
//      else{
//      	JumppingUpdata[i] = 0;
//      }
			
      switch (tmp_SensorSeqNum) {
      	case 1:
          int_tk_key_sum |= 0x01;
          break;
      	case 2: 
          int_tk_key_sum |= 0x02;
          break;
      	case 3: 
      	  int_tk_key_sum |= 0x04;
      	  break;
      	case 4: 
      	  int_tk_key_sum |= 0x08;
      	  break;
      	case 5: 
      	  int_tk_key_sum |= 0x10;
      	  break;
      	case 6: 
      	  int_tk_key_sum |= 0x20;
      	  break;
      	case 7: 
      	  int_tk_key_sum |= 0x40;
      	  break;
      	case 8: 
      	  int_tk_key_sum |= 0x80;
      	  break;
      	case 9: 
      	  int_tk_key_sum |= 0x100;
      	  break;
      	case 10: 
      	  int_tk_key_sum |= 0x200;
      	  break;
      	case 11:
      	  int_tk_key_sum |= 0x400;
      	  break;
      	case 12: 
      	  int_tk_key_sum |= 0x800;
      	  break;
      	case 13: 
      	  int_tk_key_sum |= 0x1000;
      	  break;
      	case 14: 
      	  int_tk_key_sum |= 0x2000;
      	  break;
      	case 15: 
      	  int_tk_key_sum |= 0x4000;
      	  break;
      	default:
      	  break;
      }
    }
	}
  return int_tk_key_sum;
}

