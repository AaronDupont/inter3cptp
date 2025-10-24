#ifndef __RTCLIB_H__
    #define __RTCLIB_H__

#ifndef RTCLIBEXT
    #define RTCLIBEXT extern
#endif
		
#include "v_stdio.h"
		

#define RTC_CAL_TIMEOUT	300000		

extern uint16_t RTC_WakeUpFlg;


uint8_t CalRTC_REG(uint32_t PCLK,int8_t mode,float tmpval);
uint8_t Read_Temperature_Normal(float* result);
uint8_t Read_Temperature_Wakeup(uint8_t ADC_CLKSRC,float* result);
uint8_t CalRTC_Wakeup(uint32_t PCLK,uint8_t ADC_CLKSRC);
uint8_t CalRTC_Normal(uint32_t PCLK);
void Delayms_Normal(void);
void Delayms_Wakeup(void);
void rtc_cal(uint8_t type);

#endif
