#ifndef __RTC_H
#define __RTC_H
#include "v_stdio.h"
#include "datalayer.h"


void rtc_init(void);
void rtc_time_update(void);
void rtc_time_transfer(void);
void rtc_write_chage(void);
uint8_t combineLastFourBits(uint8_t num1, uint8_t num2);

extern RTC_TimeTypeDef rTime;

#endif
