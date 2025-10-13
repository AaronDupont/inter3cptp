#ifndef __ACTIVITY_CALENDAR_H
#define __ACTIVITY_CALENDAR_H
#include "v_stdio.h"



extern int MAX_TIME_RANGES;
extern int day_name;
extern int week_number;

typedef struct {
    int MAX_RATE_PERIODS1,MAX_RATE_PERIODS2,MAX_RATE_PERIODS3,MAX_RATE_PERIODS4;
		int	MAX_RATE_PERIODS5,MAX_RATE_PERIODS6,MAX_RATE_PERIODS7,MAX_RATE_PERIODS8;
		int	CURRENT_RATE_PERIODS;
    
} MAX_RATE_PERIODS;



typedef struct {
    int start_month1,start_day1,start_date1;
		int	end_month1,end_day1,end_date1;
		int	end_month2,end_day2,end_date2;
    int end_month3,end_day3,end_date3;
    
} MONTH_DATE;


typedef struct {
    int week_number1, week_number2, week_number3, week_number4;
    
} WEEK;


typedef struct {
    int day11, day12, day13, day14, day15, day16, day17, day18;
    int day21, day22, day23, day24, day25, day26, day27, day28;
    int day31, day32, day33, day34, day35, day36, day37, day38;
    int day41, day42, day43, day44, day45, day46, day47, day48;
} Days;




typedef struct {
    int hour11, hour12, hour13, hour14,minute11, minute12, minute13, minute14,rate11, rate12, rate13, rate14;
    int hour21, hour22, hour23, hour24,minute21, minute22, minute23, minute24,rate21, rate22, rate23, rate24;
    int hour31, hour32, hour33, hour34,minute31, minute32, minute33, minute34,rate31, rate32, rate33, rate34;
    int hour41, hour42, hour43, hour44,minute41, minute42, minute43, minute44,rate41, rate42, rate43, rate44;
    int hour51, hour52, hour53, hour54,minute51, minute52, minute53, minute54,rate51, rate52, rate53, rate54;
    int hour61, hour62, hour63, hour64,minute61, minute62, minute63, minute64,rate61, rate62, rate63, rate64;
    int hour71, hour72, hour73, hour74,minute71, minute72, minute73, minute74,rate71, rate72, rate73, rate74;
    int hour81, hour82, hour83, hour84,minute81, minute82, minute83, minute84,rate81, rate82, rate83, rate84;
} TimeRates;




typedef struct {
    int start_date;
    int end_date;
    int week_number;
} TimeRange;

typedef struct {
    int hour;
    int minute;
    int rate;
} RatePeriod;






void three_pha_rate_set(void);
int hex_to_decimal(unsigned char hex1, unsigned char hex2);



#endif

