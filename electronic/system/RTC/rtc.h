#ifndef __RTC_H
#define __RTC_H
#include "v_stdio.h"



void rtc_init(void);
void rtc_time_update(void);
void rtc_write_chage(void);
void rtime_to_gxclock(void);
void time_update_storage(void);


extern RTC_TimeTypeDef rTime;


#endif
