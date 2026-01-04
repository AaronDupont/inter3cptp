#include "main.h"





int day_name;
int MAX_TIME_RANGES=0;
int week_number=1;

MAX_RATE_PERIODS  CURRENT_MAX_RATE_PERIODS={0};



// 判断当前时间是否在给定的时间范围内
int is_within_range(int current_time, int start_time, int end_time) {
    
    return current_time >= start_time && current_time <= end_time;
}

int get_rate_for_day(RatePeriod rate_periods[], int num_periods, int current_hour, int current_minute) {
    for (int i = 0; i < num_periods; i++) {
        if ((current_hour > rate_periods[i].hour || 
             (current_hour == rate_periods[i].hour && current_minute >= rate_periods[i].minute))) {
            if (i + 1 < num_periods) {
                RatePeriod next_period = rate_periods[i + 1];
                if (current_hour < next_period.hour || 
                    (current_hour == next_period.hour && current_minute < next_period.minute)) {
                    return rate_periods[i].rate;
                }
            } else {
                // 处理最后一个时间段，跨天的情况
                // 检查是否在下一个周期的第一个时间段之前
                RatePeriod first_period = rate_periods[0];
                if (!(current_hour < first_period.hour || 
                      (current_hour == first_period.hour && current_minute < first_period.minute))) {
                    return rate_periods[i].rate;
                }
            }
        }
    }
		if(num_periods==0)
		{
			return rate_periods[0].rate;
		}
		else
		{
					// 如果没有匹配的时间段，默认返回第一个时间段的费率
					return rate_periods[num_periods - 1].rate;
		}
}


int convertAndGetDecimal(uint8_t hex1, uint8_t hex2) {
    // 将 hex1 和 hex2 的最高位置为 0
    hex1 &= 0x0F; // 只保留低四位
    hex2 &= 0x0F; // 只保留低四位

    // 组合低四位
    uint8_t result = (hex1 << 4) | hex2; // 将 hex1 的低四位左移 4 位并与 hex2 组合
    return (int)result; // 返回结果
}

//int hex_to_decimal(unsigned char hex1, unsigned char hex2) {
//		//判断非法值
//		if(hex1 < 0x30 || hex2 < 0x30){
//			
//		
//		}
//	
//    // Step 1: Clear the highest bit (bit 7) of each byte
//    hex1 &= 0x7F;
//    hex2 &= 0x7F;

//    // Step 2: Convert hex values to characters
//    char char1 = (char)hex1;
//    char char2 = (char)hex2;

//    // Step 3: Concatenate characters into a string "XX"
//    char str[3];
//    snprintf(str, sizeof(str), "%c%c", char1, char2);

//    // Step 4: Convert the string "XX" to hexadecimal value
//    unsigned int hex_value;
//    sscanf(str, "%X", &hex_value);

//    // Step 5: Convert the hexadecimal value to decimal value
//    int decimal_value = (int)hex_value;

//    return decimal_value;
//}

int hex_to_decimal(unsigned char hex1, unsigned char hex2) {
    // Step 1: Clear the highest bit (bit 7) of each byte
    hex1 &= 0x7F;
    hex2 &= 0x7F;

    // Step 2: Convert hex values to characters
    char char1 = (char)hex1;
    char char2 = (char)hex2;
    uint8_t  iserr = 0;
    uint8_t  iserr2 = 0;

    //printf("char: %d,%d\n", char1,char2);
    if((char1 >= 48 && char1 <= 57) || (char1 >= 65 && char1 <= 90) || (char1 >= 97 && char1 <= 122)){
        //printf("check1 ok\n");
        iserr = 0;
    }else{
        //printf("check1 err\n");  
        iserr = 1; 

    }

    if((char2 >= 48 && char2 <= 57) || (char2 >= 65 && char2 <= 90) || (char2 >= 97 && char2 <= 122)){
        //printf("check2 ok\n");
        iserr2 = 0;
    }else{
        //printf("check2 err\n");   
        iserr2 = 1;
    }


    if(iserr == 1 || iserr2 == 1){
        return 0;//TODO 异常数据返回
    }

    // Step 3: Concatenate characters into a string "XX"
    char str[3];
    snprintf(str, sizeof(str), "%c%c", char1, char2);

    // Step 4: Convert the string "XX" to hexadecimal value
    unsigned int hex_value;
    sscanf(str, "%X", &hex_value);

    // Step 5: Convert the hexadecimal value to decimal value
    int decimal_value = (int)hex_value;

    return decimal_value;
}



    

void Tariff_Setting(int start_date1, int end_date1,  int end_date2, 
	                   int end_date3,int week_number1,int week_number2, int week_number3, int week_number4,
	                  int day11,int day12,int day13,int day14,int day15,int day16,int day17,
	                  int day21,int day22,int day23,int day24,int day25,int day26,int day27,
										int day31,int day32,int day33,int day34,int day35,int day36,int day37,
										int day41,int day42,int day43,int day44,int day45,int day46,int day47,
										int hour11, int minute11, int rate11,int hour12, int minute12, int rate12,
										int hour13, int minute13, int rate13,int hour14, int minute14, int rate14,
										int hour21, int minute21, int rate21,int hour22, int minute22, int rate22,
										int hour23, int minute23, int rate23,int hour24, int minute24, int rate24,
										int hour31, int minute31, int rate31,int hour32, int minute32, int rate32,
										int hour33, int minute33, int rate33,int hour34, int minute34, int rate34,
										int hour41, int minute41, int rate41,int hour42, int minute42, int rate42,
										int hour43, int minute43, int rate43,int hour44, int minute44, int rate44,
										int hour51, int minute51, int rate51,int hour52, int minute52, int rate52,
										int hour53, int minute53, int rate53,int hour54, int minute54, int rate54,
										int hour61, int minute61, int rate61,int hour62, int minute62, int rate62,
										int hour63, int minute63, int rate63,int hour64, int minute64, int rate64,
										int hour71, int minute71, int rate71,int hour72, int minute72, int rate72,
										int hour73, int minute73, int rate73,int hour74, int minute74, int rate74,
										int hour81, int minute81, int rate81,int hour82, int minute82, int rate82,
										int hour83, int minute83, int rate83,int hour84, int minute84, int rate84)
{
	     if(uw_Delay_tariff_setting_wait_1ms==0)
			 {
				  uw_Delay_tariff_setting_wait_1ms=60000;
	         //.............................month......................
						uint8_t dec_month = MainData.mytmstruct.tm_mon;  
						char hex_str10[3]; // 存储转换后的字符串14
						sprintf(hex_str10, "%02X", dec_month); // 将16进制数14转换为字符串'14'	
						// 将字符串转换为整数
						int8_t current_month = atoi(hex_str10);	
						
						 //......................day..........................................
						uint8_t dec_day = MainData.mytmstruct.tm_mday;  
						char hex_str30[3]; // 存储转换后的字符串14
						sprintf(hex_str30, "%02X", dec_day); // 将16进制数14转换为字符串'14'	
						int8_t current_day = atoi(hex_str30);// 将字符串转换为整数
						int current_month_day = current_month*100+current_day;
	          //log_print(0X05,"current_month_day: %d,%d",current_month_day,current_month_day);	
					  //......................week................................
            uint8_t day_of_week = MainData.mytmstruct.tm_wday;//获取当前是星期几（0=Sunday, 1=Monday, ..., 6=Saturday）
	          //log_print(0X05,"wwwww: %d",day_of_week);	
					 //..............................hour............................................
						uint8_t dec_hour = MainData.mytmstruct.tm_hour;  
						char hex_str50[3]; // 存储转换后的字符串14
						sprintf(hex_str50, "%02X", dec_hour); // 将16进制数14转换为字符串'14'	
						int8_t current_hour = atoi(hex_str50);	// 将字符串转换为整数
						
						//.........................minute....................................................
						uint8_t dec_minute = MainData.mytmstruct.tm_min;  
						char hex_str70[3]; // 存储转换后的字符串14
						sprintf(hex_str70, "%02X", dec_minute); // 将16进制数14转换为字符串'14'	
						int8_t current_minute = atoi(hex_str70);	
						
						TimeRange timeRange_to_week[] = {
																															{start_date1, end_date1, week_number1},
																															{end_date1, end_date2, week_number2 },
                                                              {end_date2, end_date3, week_number3},	
						                                                  {end_date3, start_date1, week_number4},};
							
						int found = 0;																																															
						for (int i = 0; i < MAX_TIME_RANGES; i++) {
								int start_time = timeRange_to_week[i].start_date;
								int end_time = timeRange_to_week[i].end_date;
								if (is_within_range(current_month_day, start_time, end_time)) {
										week_number = timeRange_to_week[i].week_number;
										found = 1;
										//log_print(0X05,"q: %d,%d",week_number,week_number);	
										break;
								}
						}
						// 如果没有找到匹配的时间段
						if (!found) {
								// 检查是否超过最后一个时间段的结束日期或小于第一个时间段的开始日期
								if (current_month_day > timeRange_to_week[MAX_TIME_RANGES - 1].end_date ||
										current_month_day < timeRange_to_week[0].start_date) {
										week_number = timeRange_to_week[MAX_TIME_RANGES - 1].week_number;
										//log_print(0X05,"ww: %d,%d",week_number,week_number);	
										found = 1;
								}
								else {
													// 默认返回第一个时间段的周编号
													week_number = timeRange_to_week[0].week_number;
											}		
						   }

   
								if (found) {
									
															     int weekly_schedule[][7] = {
																												{day17,day11,day12,day13,day14,day15,day16},  // 第一周
																												{day27,day21,day22,day23,day24,day25,day26},  // 第二周
																												{day37,day31,day32,day33,day34,day35,day36},   // 第三周
																												{day47,day41,day42,day43,day44,day45,day46},   // 第四周                        
																																																									};//如任意一个day可以是1-8，即8天
																	 day_name = weekly_schedule[week_number-1][day_of_week];//得到对应的第几天 day_name=1到8任意数
															     
																	
																			
																			RatePeriod *rate_periods;
																			if (day_name ==1) {
																				  	CURRENT_MAX_RATE_PERIODS.CURRENT_RATE_PERIODS=CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS1;
																					        	// 每个Day的费率时间段
																										RatePeriod rate_periods_day1[] = {
																												{hour11, minute11, rate11},
																												{hour12, minute12, rate12},
																												{hour13, minute13, rate13},
																												{hour14, minute14, rate14}
																										};	
																					rate_periods = rate_periods_day1;
																										
																										
																			} else if (day_name ==2) {
																				    CURRENT_MAX_RATE_PERIODS.CURRENT_RATE_PERIODS=CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS2;
																										RatePeriod rate_periods_day2[] = {
																															{hour21, minute21, rate21},
																															{hour22, minute22, rate22},
																															{hour23, minute23, rate23},
																															{hour24, minute24, rate24}
																													};		
																					rate_periods = rate_periods_day2;
																													
																			} else if (day_name ==3) {
																				    CURRENT_MAX_RATE_PERIODS.CURRENT_RATE_PERIODS=CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS3;
																										 RatePeriod rate_periods_day3[] = {
																																		{hour31, minute31, rate31},
																																		{hour32, minute32, rate32},
																																		{hour33, minute33, rate33},
																																		{hour34, minute34, rate34}
																																};
																					rate_periods = rate_periods_day3;
																																
																																
																			}else if (day_name ==4) {
																				    CURRENT_MAX_RATE_PERIODS.CURRENT_RATE_PERIODS=CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS4;
																										RatePeriod rate_periods_day4[] = {
																																					{hour41, minute41, rate41},
																																					{hour42, minute42, rate42},
																																					{hour43, minute43, rate43},
																																					{hour44, minute44, rate44}
																																			};
																					rate_periods = rate_periods_day4;
																			}else if (day_name ==5) {
																				    CURRENT_MAX_RATE_PERIODS.CURRENT_RATE_PERIODS=CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS5;
																										RatePeriod rate_periods_day5[] = {
																																					{hour51, minute51, rate51},
																																					{hour52, minute52, rate52},
																																					{hour53, minute53, rate53},
																																					{hour54, minute54, rate54}
																																			};
																					rate_periods = rate_periods_day5;
																			}	else if (day_name ==6) {
																				    CURRENT_MAX_RATE_PERIODS.CURRENT_RATE_PERIODS=CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS6;
																										 RatePeriod rate_periods_day6[] = {
																																			{hour61, minute61, rate61},
																																			{hour62, minute62, rate62},
																																			{hour63, minute63, rate63},
																																			{hour64, minute64, rate64}
																																	};
																					rate_periods = rate_periods_day6;
																			}	else if (day_name ==7) {
																				    CURRENT_MAX_RATE_PERIODS.CURRENT_RATE_PERIODS=CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS7;
																										 RatePeriod rate_periods_day7[] = {
																																							{hour71, minute71, rate71},
																																							{hour72, minute72, rate72},
																																							{hour73, minute73, rate73},
																																							{hour74, minute74, rate74}
																																					};
																					rate_periods = rate_periods_day7;
																			}	else if (day_name ==8) {
																			   CURRENT_MAX_RATE_PERIODS.CURRENT_RATE_PERIODS=CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS8;
																									RatePeriod rate_periods_day8[] = {
																																		{hour81, minute81, rate81},
																																		{hour82, minute82, rate82},
																																		{hour83, minute83, rate83},
																																		{hour84, minute84, rate84}
																																};	
																					rate_periods = rate_periods_day8;
																			}else {
																					rate_periods = NULL;
																			}

																			if (rate_periods != NULL) {
																				  
																					Tariff = get_rate_for_day(rate_periods, CURRENT_MAX_RATE_PERIODS.CURRENT_RATE_PERIODS, current_hour, current_minute);
																				 // log_print(0X05,"Tariff: %d,%d",Tariff);	
																				 
																			} else {
																				  Tariff  = 1;
																				 
																			}
																	} 
						}
	
}



void three_pha_rate_set(void)
{
	    WDT_Clear();
	      
				static Days days = {0}; 
				static 	TimeRates time_rates = {0}; 
				static	MONTH_DATE month_date = {0};
				static	WEEK week = {0};
	     if(setting_day_flag)
		   {
				    
						//...............................month..........................
						uint8_t dec_month = MainData.mytmstruct.tm_mon;  
						char hex_str10[3]; // 存储转换后的字符串14
						sprintf(hex_str10, "%02X", dec_month); // 将16进制数14转换为字符串'14'	
						// 将字符串转换为整数
						int8_t current_month = atoi(hex_str10);	
						
						 //......................day..........................................
						uint8_t dec_day = MainData.mytmstruct.tm_mday;  
						char hex_str30[3]; // 存储转换后的字符串14
						sprintf(hex_str30, "%02X", dec_day); // 将16进制数14转换为字符串'14'	
						int8_t current_day = atoi(hex_str30);// 将字符串转换为整数
						int current_month_day = current_month*100+current_day;
	          //log_print(0X05,"current_month_day: %d,%d",current_month_day,current_month_day);	
					  //......................week................................
            uint8_t day_of_week = MainData.mytmstruct.tm_wday;//获取当前是星期几（0=Sunday, 1=Monday, ..., 6=Saturday）
//				    Delay_ms(5);
//	          log_print(0X05,"wwwww: %d",day_of_week);	
					 //..............................hour............................................
						uint8_t dec_hour = MainData.mytmstruct.tm_hour;  
						char hex_str50[3]; // 存储转换后的字符串14
						sprintf(hex_str50, "%02X", dec_hour); // 将16进制数14转换为字符串'14'	
						int8_t current_hour = atoi(hex_str50);	// 将字符串转换为整数
						
						//.........................minute....................................................
						uint8_t dec_minute = MainData.mytmstruct.tm_min;  
						char hex_str70[3]; // 存储转换后的字符串14
						sprintf(hex_str70, "%02X", dec_minute); // 将16进制数14转换为字符串'14'	
						int8_t current_minute = atoi(hex_str70);	
						
						
						int nonzerocount_season = countNonZeroElements(MainData.calendar_setting.calendar_setting_season, 128, 0x00);//数组中非零元素个数
						if(0<nonzerocount_season&&nonzerocount_season<33)
						{
							        WDT_Clear();
							        MAX_TIME_RANGES = 1;
							       month_date.start_month1 = hex_to_decimal(MainData.calendar_setting.calendar_setting_season[8],MainData.calendar_setting.calendar_setting_season[9]);
										 month_date.start_day1 = hex_to_decimal(MainData.calendar_setting.calendar_setting_season[10],MainData.calendar_setting.calendar_setting_season[11]);
										 month_date.start_date1 = month_date.start_month1*100+month_date.start_day1;  //起始日期
							       week.week_number1 = hex_to_decimal(MainData.calendar_setting.calendar_setting_season[29], MainData.calendar_setting.calendar_setting_season[31]);  //周
							       WDT_Clear();			 
							      
						}
						else if(32<nonzerocount_season&&nonzerocount_season<65)
						{
							        WDT_Clear();
							        MAX_TIME_RANGES = 2;
											month_date.start_month1 = hex_to_decimal(MainData.calendar_setting.calendar_setting_season[8],MainData.calendar_setting.calendar_setting_season[9]);
											month_date.start_day1 = hex_to_decimal(MainData.calendar_setting.calendar_setting_season[10],MainData.calendar_setting.calendar_setting_season[11]);
											month_date.start_date1 = month_date.start_month1*100+month_date.start_day1;  //起始日期
											week.week_number1 = hex_to_decimal(MainData.calendar_setting.calendar_setting_season[29], MainData.calendar_setting.calendar_setting_season[31]);
											
											month_date.end_month1 = hex_to_decimal(MainData.calendar_setting.calendar_setting_season[40],MainData.calendar_setting.calendar_setting_season[41]);
											month_date.end_day1 = hex_to_decimal(MainData.calendar_setting.calendar_setting_season[42],MainData.calendar_setting.calendar_setting_season[43]);
											month_date.end_date1 = month_date.end_month1*100+month_date.end_day1;   //结束日期
										  week.week_number2 = hex_to_decimal(MainData.calendar_setting.calendar_setting_season[61], MainData.calendar_setting.calendar_setting_season[63]);
							        WDT_Clear();
						}
						else if(64<nonzerocount_season&&nonzerocount_season<97)
						{
							      WDT_Clear();
							      MAX_TIME_RANGES = 3;
							      month_date.start_month1 = hex_to_decimal(MainData.calendar_setting.calendar_setting_season[8],MainData.calendar_setting.calendar_setting_season[9]);
										month_date.start_day1 = hex_to_decimal(MainData.calendar_setting.calendar_setting_season[10],MainData.calendar_setting.calendar_setting_season[11]);
										month_date.start_date1 = month_date.start_month1*100+month_date.start_day1;  //起始日期
										week.week_number1 = hex_to_decimal(MainData.calendar_setting.calendar_setting_season[29], MainData.calendar_setting.calendar_setting_season[31]);
										
										month_date.end_month1 = hex_to_decimal(MainData.calendar_setting.calendar_setting_season[40],MainData.calendar_setting.calendar_setting_season[41]);
										month_date.end_day1 = hex_to_decimal(MainData.calendar_setting.calendar_setting_season[42],MainData.calendar_setting.calendar_setting_season[43]);
										month_date.end_date1 = month_date.end_month1*100+month_date.end_day1;   //结束日期
										week.week_number2 = hex_to_decimal(MainData.calendar_setting.calendar_setting_season[61], MainData.calendar_setting.calendar_setting_season[63]);	
										 
							       month_date.end_month2 = hex_to_decimal(MainData.calendar_setting.calendar_setting_season[72],MainData.calendar_setting.calendar_setting_season[73]);
										 month_date.end_day2 = hex_to_decimal(MainData.calendar_setting.calendar_setting_season[74], MainData.calendar_setting.calendar_setting_season[75]);
											month_date.end_date2 = month_date.end_month2*100+month_date.end_day2;
										 week.week_number3 = hex_to_decimal(MainData.calendar_setting.calendar_setting_season[93], MainData.calendar_setting.calendar_setting_season[95]);
							       WDT_Clear();			 
						}
						else if(96<nonzerocount_season&&nonzerocount_season<129)
						{
							      WDT_Clear();
							      MAX_TIME_RANGES = 4;
							      month_date.start_month1 = hex_to_decimal(MainData.calendar_setting.calendar_setting_season[8],MainData.calendar_setting.calendar_setting_season[9]);
										month_date.start_day1 = hex_to_decimal(MainData.calendar_setting.calendar_setting_season[10],MainData.calendar_setting.calendar_setting_season[11]);
										month_date.start_date1 = month_date.start_month1*100+month_date.start_day1;  //起始日期
										week.week_number1 = hex_to_decimal(MainData.calendar_setting.calendar_setting_season[29], MainData.calendar_setting.calendar_setting_season[31]);
										
										month_date.end_month1 = hex_to_decimal(MainData.calendar_setting.calendar_setting_season[40],MainData.calendar_setting.calendar_setting_season[41]);
										month_date.end_day1 = hex_to_decimal(MainData.calendar_setting.calendar_setting_season[42],MainData.calendar_setting.calendar_setting_season[43]);
										month_date.end_date1 = month_date.end_month1*100+month_date.end_day1;   //结束日期
										week.week_number2 = hex_to_decimal(MainData.calendar_setting.calendar_setting_season[61], MainData.calendar_setting.calendar_setting_season[63]);	
										 
							       month_date.end_month2 = hex_to_decimal(MainData.calendar_setting.calendar_setting_season[72],MainData.calendar_setting.calendar_setting_season[73]);
										 month_date.end_day2 = hex_to_decimal(MainData.calendar_setting.calendar_setting_season[74], MainData.calendar_setting.calendar_setting_season[75]);
											month_date.end_date2 = month_date.end_month2*100+month_date.end_day2;
										 week.week_number3 = hex_to_decimal(MainData.calendar_setting.calendar_setting_season[93], MainData.calendar_setting.calendar_setting_season[95]);
										 
							       month_date.end_month3 = hex_to_decimal(MainData.calendar_setting.calendar_setting_season[104],MainData.calendar_setting.calendar_setting_season[105]);
						         month_date.end_day3 = hex_to_decimal(MainData.calendar_setting.calendar_setting_season[106], MainData.calendar_setting.calendar_setting_season[107]);
						         month_date.end_date3 = month_date.end_month3*100+month_date.end_day3;
							       week.week_number4 = hex_to_decimal(MainData.calendar_setting.calendar_setting_season[125], MainData.calendar_setting.calendar_setting_season[127]);
							       WDT_Clear();				 
						}
					
						
						TimeRange timeRange_to_week[] = {
																															{month_date.start_date1, month_date.end_date1, week.week_number1 },
																															{month_date.end_date1, month_date.end_date2, week.week_number2 },
                                                              {month_date.end_date2, month_date.end_date3, week.week_number3},	
						                                                  {month_date.end_date3, month_date.start_date1, week.week_number4},};
							
						int found = 0;																																															
						for (int i = 0; i < MAX_TIME_RANGES; i++) {
							   WDT_Clear();
								int start_time = timeRange_to_week[i].start_date;
								int end_time = timeRange_to_week[i].end_date;
								if (is_within_range(current_month_day, start_time, end_time)) {
										week_number = timeRange_to_week[i].week_number;
										found = 1;
										//log_print(0X05,"q: %d,%d",week_number,week_number);	
										break;
								}
						}
						// 如果没有找到匹配的时间段
						if (!found) {
								// 检查是否超过最后一个时间段的结束日期或小于第一个时间段的开始日期
								if (current_month_day > timeRange_to_week[MAX_TIME_RANGES - 1].end_date ||
										current_month_day < timeRange_to_week[0].start_date) {
										week_number = timeRange_to_week[MAX_TIME_RANGES - 1].week_number;
										//log_print(0X05,"ww: %d,%d",week_number,week_number);	
										found = 1;
								}
								else {
													// 默认返回第一个时间段的周编号
													week_number = timeRange_to_week[0].week_number;
											}		
						   }
               														       //Delay_ms(5);
																			//log_print(0X05,"week_number: %d",week_number);
								if (found) {
//									          WDT_Clear();
//									           Delay_ms(5);
//														 log_print(0X05,"week_number: %d",week_number);	
									          int nonzerocount_week = countNonZeroElements(MainData.calendar_setting.calendar_setting_week, 72, 0x00);//数组中非零元素个数
														if(0<nonzerocount_week&&nonzerocount_week<19)
														{
															        WDT_Clear();
																				 // 每周的Day安排
																			 days.day11 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[4], MainData.calendar_setting.calendar_setting_week[5]);
																			 days.day12 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[6], MainData.calendar_setting.calendar_setting_week[7]);
																			 days.day13 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[8], MainData.calendar_setting.calendar_setting_week[9]);
																			 days.day14 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[10], MainData.calendar_setting.calendar_setting_week[11]);
																			 days.day15 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[12], MainData.calendar_setting.calendar_setting_week[13]);
																			 days.day16 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[14], MainData.calendar_setting.calendar_setting_week[15]);
																			 days.day17 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[16], MainData.calendar_setting.calendar_setting_week[17]);
															         
																						 int weekly_schedule[][7] = {
																																	{days.day17,days.day11,days.day12,days.day13,days.day14,days.day15,days.day16},  // 第一周
																																	{days.day27,days.day21,days.day22,days.day23,days.day24,days.day25,days.day26},  // 第二周
																																	{days.day37,days.day31,days.day32,days.day33,days.day34,days.day35,days.day36},   // 第三周
																																	{days.day47,days.day41,days.day42,days.day43,days.day44,days.day45,days.day46},   // 第四周                        
																																																														};//如任意一个day可以是1-8，即8天
																		if(days.day11<8&&days.day12<8&&days.day13<8&days.day14<8&&days.day15<8&&days.day16<8&&days.day17<8
																	 &&days.day21<8&&days.day22<8&&days.day23<8&days.day24<8&&days.day25<8&&days.day26<8&&days.day27<8
																	 &&days.day31<8&&days.day32<8&&days.day33<8&days.day34<8&&days.day35<8&&days.day36<8&&days.day37<8
																	 &&days.day41<8&&days.day42<8&&days.day43<8&days.day44<8&&days.day45<8&&days.day46<8&&days.day47<8)
																	 {  
																						 day_name = weekly_schedule[week_number-1][day_of_week];//得到对应的第几天 day_name=1到8任意数
																			}	
                                      else
                                      {
																				    day_name=1;
																			}																				
																																																									            
															     
														}
														else if(18<nonzerocount_week&&nonzerocount_week<37)
														{
															         WDT_Clear();
																			 days.day11 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[4], MainData.calendar_setting.calendar_setting_week[5]);
																			 days.day12 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[6], MainData.calendar_setting.calendar_setting_week[7]);
																			 days.day13 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[8], MainData.calendar_setting.calendar_setting_week[9]);
																			 days.day14 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[10], MainData.calendar_setting.calendar_setting_week[11]);
																			 days.day15 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[12], MainData.calendar_setting.calendar_setting_week[13]);
																			 days.day16 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[14], MainData.calendar_setting.calendar_setting_week[15]);
																			 days.day17 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[16], MainData.calendar_setting.calendar_setting_week[17]);
																			 days.day21 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[22], MainData.calendar_setting.calendar_setting_week[23]);
																			 days.day22 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[24], MainData.calendar_setting.calendar_setting_week[25]);
																			 days.day23 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[26], MainData.calendar_setting.calendar_setting_week[27]);
																			 days.day24 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[28], MainData.calendar_setting.calendar_setting_week[29]);
																			 days.day25 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[30], MainData.calendar_setting.calendar_setting_week[31]);
																			 days.day26 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[32], MainData.calendar_setting.calendar_setting_week[33]);
																			 days.day27 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[34], MainData.calendar_setting.calendar_setting_week[35]);
																			 
																			 int weekly_schedule[][7] = {
																																{days.day17,days.day11,days.day12,days.day13,days.day14,days.day15,days.day16},  // 第一周
																																{days.day27,days.day21,days.day22,days.day23,days.day24,days.day25,days.day26},  // 第二周
																																{days.day37,days.day31,days.day32,days.day33,days.day34,days.day35,days.day36},   // 第三周
																																{days.day47,days.day41,days.day42,days.day43,days.day44,days.day45,days.day46},   // 第四周                        
																					                                                                                                   };//如任意一个day可以是1-8，即8天
																		if(days.day11<8&&days.day12<8&&days.day13<8&days.day14<8&&days.day15<8&&days.day16<8&&days.day17<8
																	 &&days.day21<8&&days.day22<8&&days.day23<8&days.day24<8&&days.day25<8&&days.day26<8&&days.day27<8
																	 &&days.day31<8&&days.day32<8&&days.day33<8&days.day34<8&&days.day35<8&&days.day36<8&&days.day37<8
																	 &&days.day41<8&&days.day42<8&&days.day43<8&days.day44<8&&days.day45<8&&days.day46<8&&days.day47<8)
																	 {  
																			day_name = weekly_schedule[week_number-1][day_of_week];//得到对应的第几天 day_name=1到8任意数
																			
																	}			
                                  else
                                  {
																		  day_name=1;
																	}																		
														}
														else if(36<nonzerocount_week&&nonzerocount_week<55)
														{
															        
															         WDT_Clear();
																			 days.day11 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[4], MainData.calendar_setting.calendar_setting_week[5]);
																			 days.day12 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[6], MainData.calendar_setting.calendar_setting_week[7]);
																			 days.day13 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[8], MainData.calendar_setting.calendar_setting_week[9]);
																			 days.day14 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[10], MainData.calendar_setting.calendar_setting_week[11]);
																			 days.day15 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[12], MainData.calendar_setting.calendar_setting_week[13]);
																			 days.day16 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[14], MainData.calendar_setting.calendar_setting_week[15]);
																			 days.day17 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[16], MainData.calendar_setting.calendar_setting_week[17]);
															         WDT_Clear();	
																			 days.day21 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[22], MainData.calendar_setting.calendar_setting_week[23]);
																			 days.day22 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[24], MainData.calendar_setting.calendar_setting_week[25]);
																			 days.day23 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[26], MainData.calendar_setting.calendar_setting_week[27]);
																			 days.day24 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[28], MainData.calendar_setting.calendar_setting_week[29]);
																			 days.day25 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[30], MainData.calendar_setting.calendar_setting_week[31]);
																			 days.day26 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[32], MainData.calendar_setting.calendar_setting_week[33]);
																			 days.day27 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[34], MainData.calendar_setting.calendar_setting_week[35]);
																			 days.day31 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[40], MainData.calendar_setting.calendar_setting_week[41]);
																			 days.day32 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[42], MainData.calendar_setting.calendar_setting_week[43]);
																			 days.day33 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[44], MainData.calendar_setting.calendar_setting_week[45]);
																			 days.day34 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[46], MainData.calendar_setting.calendar_setting_week[47]);
																			 days.day35 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[48], MainData.calendar_setting.calendar_setting_week[49]);
																			 days.day36 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[50], MainData.calendar_setting.calendar_setting_week[51]);
																			 days.day37 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[52], MainData.calendar_setting.calendar_setting_week[53]);
									                     
																			 
																	 if(days.day11<8&&days.day12<8&&days.day13<8&days.day14<8&&days.day15<8&&days.day16<8&&days.day17<8
																	 &&days.day21<8&&days.day22<8&&days.day23<8&days.day24<8&&days.day25<8&&days.day26<8&&days.day27<8
																	 &&days.day31<8&&days.day32<8&&days.day33<8&days.day34<8&&days.day35<8&&days.day36<8&&days.day37<8
																	 &&days.day41<8&&days.day42<8&&days.day43<8&days.day44<8&&days.day45<8&&days.day46<8&&days.day47<8)
																	 {  
																			 int weekly_schedule[][7] = {
																																{days.day17,days.day11,days.day12,days.day13,days.day14,days.day15,days.day16},  // 第一周
																																{days.day27,days.day21,days.day22,days.day23,days.day24,days.day25,days.day26},  // 第二周
																																{days.day37,days.day31,days.day32,days.day33,days.day34,days.day35,days.day36},   // 第三周
																																{days.day47,days.day41,days.day42,days.day43,days.day44,days.day45,days.day46},   // 第四周                        
																																																													};//如任意一个day可以是1-8，即8天

																			day_name = weekly_schedule[week_number-1][day_of_week];//得到对应的第几天 day_name=1到8任意数
																			WDT_Clear();
																	}			
                                  else
                                  { 
																		 day_name=1;
																	}																		
														}
														else if(54<nonzerocount_week&&nonzerocount_week<73)
														{
															   
															         WDT_Clear();
																			 days.day11 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[4], MainData.calendar_setting.calendar_setting_week[5]);
																			 days.day12 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[6], MainData.calendar_setting.calendar_setting_week[7]);
																			 days.day13 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[8], MainData.calendar_setting.calendar_setting_week[9]);
																			 days.day14 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[10], MainData.calendar_setting.calendar_setting_week[11]);
																			 days.day15 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[12], MainData.calendar_setting.calendar_setting_week[13]);
																			 days.day16 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[14], MainData.calendar_setting.calendar_setting_week[15]);
																			 days.day17 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[16], MainData.calendar_setting.calendar_setting_week[17]);
																			 days.day21 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[22], MainData.calendar_setting.calendar_setting_week[23]);
																			 days.day22 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[24], MainData.calendar_setting.calendar_setting_week[25]);
																			 days.day23 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[26], MainData.calendar_setting.calendar_setting_week[27]);
																			 days.day24 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[28], MainData.calendar_setting.calendar_setting_week[29]);
																			 days.day25 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[30], MainData.calendar_setting.calendar_setting_week[31]);
																			 days.day26 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[32], MainData.calendar_setting.calendar_setting_week[33]);
															         WDT_Clear();	
																			 days.day27 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[34], MainData.calendar_setting.calendar_setting_week[35]);
																			 days.day31 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[40], MainData.calendar_setting.calendar_setting_week[41]);
																			 days.day32 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[42], MainData.calendar_setting.calendar_setting_week[43]);
																			 days.day33 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[44], MainData.calendar_setting.calendar_setting_week[45]);
																			 days.day34 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[46], MainData.calendar_setting.calendar_setting_week[47]);
																			 days.day35 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[48], MainData.calendar_setting.calendar_setting_week[49]);
																			 days.day36 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[50], MainData.calendar_setting.calendar_setting_week[51]);
																			 days.day37 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[52], MainData.calendar_setting.calendar_setting_week[53]);
																			 
																			 days.day41 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[58], MainData.calendar_setting.calendar_setting_week[59]);
																			 days.day42 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[60], MainData.calendar_setting.calendar_setting_week[61]);
																			 days.day43 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[62], MainData.calendar_setting.calendar_setting_week[63]);
																			 days.day44 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[64], MainData.calendar_setting.calendar_setting_week[65]);
																			 days.day45 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[66], MainData.calendar_setting.calendar_setting_week[67]);
																			 days.day46 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[68], MainData.calendar_setting.calendar_setting_week[69]);
																			 days.day47 = hex_to_decimal(MainData.calendar_setting.calendar_setting_week[70], MainData.calendar_setting.calendar_setting_week[71]);
																			 int weekly_schedule[][7] = {
																																{days.day17,days.day11,days.day12,days.day13,days.day14,days.day15,days.day16},  // 第一周
																																{days.day27,days.day21,days.day22,days.day23,days.day24,days.day25,days.day26},  // 第二周
																																{days.day37,days.day31,days.day32,days.day33,days.day34,days.day35,days.day36},   // 第三周
																																{days.day47,days.day41,days.day42,days.day43,days.day44,days.day45,days.day46},   // 第四周                        
																																																													};//如任意一个day可以是1-8，即8天
																	 if(days.day11<8&&days.day12<8&&days.day13<8&days.day14<8&&days.day15<8&&days.day16<8&&days.day17<8
																	 &&days.day21<8&&days.day22<8&&days.day23<8&days.day24<8&&days.day25<8&&days.day26<8&&days.day27<8
																	 &&days.day31<8&&days.day32<8&&days.day33<8&days.day34<8&&days.day35<8&&days.day36<8&&days.day37<8
																	 &&days.day41<8&&days.day42<8&&days.day43<8&days.day44<8&&days.day45<8&&days.day46<8&&days.day47<8)
																	 {  
																			  day_name = weekly_schedule[week_number-1][day_of_week];//得到对应的第几天 day_name=1到8任意数
																			  WDT_Clear();	
																	 }		
																		else
																		{
																				day_name=1;
																		}																		
													
																}
																								
//															       Delay_ms(5);
//																			log_print(0X05,"day_name: %d",day_name);	
																
																            int nonzerocount_day1 = countNonZeroElements(MainData.calendar_setting.calendar_setting_day1, 50, 0x00);//数组中非零元素个数
																						if(0<nonzerocount_day1&&nonzerocount_day1<15)
																						{
																						
																							      WDT_Clear();
																										CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS1 = 1;
																							      time_rates.hour11 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day1[2], MainData.calendar_setting.calendar_setting_day1[3]);
															                      time_rates.minute11 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day1[4], MainData.calendar_setting.calendar_setting_day1[5]);
															                      time_rates.rate11 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day1[12], MainData.calendar_setting.calendar_setting_day1[13]);
																							     WDT_Clear(); 
																							      
																						}
																						else if(14<nonzerocount_day1&&nonzerocount_day1<27)
																						{
																						
																							      WDT_Clear();
																							     	CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS1 = 2;
																							      time_rates.hour11 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day1[2], MainData.calendar_setting.calendar_setting_day1[3]);
																										time_rates.minute11 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day1[4], MainData.calendar_setting.calendar_setting_day1[5]);
																										time_rates.rate11 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day1[12], MainData.calendar_setting.calendar_setting_day1[13]);
																									
																										time_rates.hour12 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day1[14], MainData.calendar_setting.calendar_setting_day1[15]);
																										time_rates.minute12 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day1[16], MainData.calendar_setting.calendar_setting_day1[17]);
																										time_rates.rate12 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day1[24], MainData.calendar_setting.calendar_setting_day1[25]);
																							      WDT_Clear();
																						}
																						else if(26<nonzerocount_day1&&nonzerocount_day1<39)
																						{
																								
																							       WDT_Clear();
																								     CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS1 = 3;
																							       //每天的tarrif安排																																													
																											time_rates.hour11 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day1[2], MainData.calendar_setting.calendar_setting_day1[3]);
																											time_rates.minute11 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day1[4], MainData.calendar_setting.calendar_setting_day1[5]);
																											time_rates.rate11 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day1[12], MainData.calendar_setting.calendar_setting_day1[13]);
																										
																											time_rates.hour12 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day1[14], MainData.calendar_setting.calendar_setting_day1[15]);
																											time_rates.minute12 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day1[16], MainData.calendar_setting.calendar_setting_day1[17]);
																											time_rates.rate12 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day1[24], MainData.calendar_setting.calendar_setting_day1[25]);
																										
																											time_rates.hour13 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day1[26], MainData.calendar_setting.calendar_setting_day1[27]);
																											time_rates.minute13 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day1[28], MainData.calendar_setting.calendar_setting_day1[29]);
																											time_rates.rate13 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day1[36], MainData.calendar_setting.calendar_setting_day1[37]);
																										
																						          WDT_Clear();
																						}
																						else if(38<nonzerocount_day1&&nonzerocount_day1<51)
																						{
																							        WDT_Clear();
																								      CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS1 = 4;
																							        //每天的tarrif安排																																													
																											time_rates.hour11 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day1[2], MainData.calendar_setting.calendar_setting_day1[3]);
																											time_rates.minute11 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day1[4], MainData.calendar_setting.calendar_setting_day1[5]);
																											time_rates.rate11 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day1[12], MainData.calendar_setting.calendar_setting_day1[13]);
																										
																											time_rates.hour12 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day1[14], MainData.calendar_setting.calendar_setting_day1[15]);
																											time_rates.minute12 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day1[16], MainData.calendar_setting.calendar_setting_day1[17]);
																											time_rates.rate12 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day1[24], MainData.calendar_setting.calendar_setting_day1[25]);
																										
																											time_rates.hour13 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day1[26], MainData.calendar_setting.calendar_setting_day1[27]);
																											time_rates.minute13 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day1[28], MainData.calendar_setting.calendar_setting_day1[29]);
																											time_rates.rate13 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day1[36], MainData.calendar_setting.calendar_setting_day1[37]);
																										
																											time_rates.hour14 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day1[38], MainData.calendar_setting.calendar_setting_day1[39]);
																											time_rates.minute14 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day1[40], MainData.calendar_setting.calendar_setting_day1[41]);
																											time_rates.rate14 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day1[48], MainData.calendar_setting.calendar_setting_day1[49]);																																										
																		
																						          WDT_Clear();
																						}
																
																
																            int nonzerocount_day2 = countNonZeroElements(MainData.calendar_setting.calendar_setting_day2, 50, 0x00);//数组中非零元素个数
																						if(0<nonzerocount_day2&&nonzerocount_day2<15)
																						{
																							      WDT_Clear();
																										CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS2 = 1;
																							      time_rates.hour21 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day2[2], MainData.calendar_setting.calendar_setting_day2[3]);
																										time_rates.minute21 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day2[4], MainData.calendar_setting.calendar_setting_day2[5]);
																										time_rates.rate21 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day2[12], MainData.calendar_setting.calendar_setting_day2[13]);
																							      WDT_Clear();
																							      
																						}
																						else if(14<nonzerocount_day2&&nonzerocount_day2<27)
																						{
																							       WDT_Clear();
																							     	CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS2 = 2;
																							      time_rates.hour21 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day2[2], MainData.calendar_setting.calendar_setting_day2[3]);
																											time_rates.minute21 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day2[4], MainData.calendar_setting.calendar_setting_day2[5]);
																											time_rates.rate21 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day2[12], MainData.calendar_setting.calendar_setting_day2[13]);
																										
																											time_rates.hour22 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day2[14], MainData.calendar_setting.calendar_setting_day2[15]);
																											time_rates.minute22 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day2[16], MainData.calendar_setting.calendar_setting_day2[17]);
																											time_rates.rate22 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day2[24], MainData.calendar_setting.calendar_setting_day2[25]);;
																						          WDT_Clear();
																						}
																						else if(26<nonzerocount_day2&&nonzerocount_day2<39)
																						{
																							       WDT_Clear();
																								     CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS2 = 3;
																							       //每天的tarrif安排																																													
																											time_rates.hour21 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day2[2], MainData.calendar_setting.calendar_setting_day2[3]);
																											time_rates.minute21 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day2[4], MainData.calendar_setting.calendar_setting_day2[5]);
																											time_rates.rate21 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day2[12], MainData.calendar_setting.calendar_setting_day2[13]);
																										
																											time_rates.hour22 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day2[14], MainData.calendar_setting.calendar_setting_day2[15]);
																											time_rates.minute22 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day2[16], MainData.calendar_setting.calendar_setting_day2[17]);
																											time_rates.rate22 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day2[24], MainData.calendar_setting.calendar_setting_day2[25]);
																										
																											time_rates.hour23 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day2[26], MainData.calendar_setting.calendar_setting_day2[27]);
																											time_rates.minute23 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day2[28], MainData.calendar_setting.calendar_setting_day2[29]);
																											time_rates.rate23 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day2[36], MainData.calendar_setting.calendar_setting_day2[37]);
																							      	WDT_Clear();		
																										
																						}
																						else if(38<nonzerocount_day2&&nonzerocount_day2<51)
																						{
																							        WDT_Clear();
																								      CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS2 = 4;
																							        //每天的tarrif安排																																													
																											time_rates.hour21 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day2[2], MainData.calendar_setting.calendar_setting_day2[3]);
																											time_rates.minute21 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day2[4], MainData.calendar_setting.calendar_setting_day2[5]);
																											time_rates.rate21 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day2[12], MainData.calendar_setting.calendar_setting_day2[13]);
																										
																											time_rates.hour22 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day2[14], MainData.calendar_setting.calendar_setting_day2[15]);
																											time_rates.minute22 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day2[16], MainData.calendar_setting.calendar_setting_day2[17]);
																											time_rates.rate22 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day2[24], MainData.calendar_setting.calendar_setting_day2[25]);
																										
																											time_rates.hour23 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day2[26], MainData.calendar_setting.calendar_setting_day2[27]);
																											time_rates.minute23 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day2[28], MainData.calendar_setting.calendar_setting_day2[29]);
																											time_rates.rate23 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day2[36], MainData.calendar_setting.calendar_setting_day2[37]);
																										
																											time_rates.hour24 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day2[38], MainData.calendar_setting.calendar_setting_day2[39]);
																											time_rates.minute24 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day2[40], MainData.calendar_setting.calendar_setting_day2[41]);
																											time_rates.rate24 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day2[48], MainData.calendar_setting.calendar_setting_day2[49]);																																											
																														
																						         WDT_Clear();
																						}
																						
																						
																						int nonzerocount_day3 = countNonZeroElements(MainData.calendar_setting.calendar_setting_day3, 50, 0x00);//数组中非零元素个数
																						if(0<nonzerocount_day3&&nonzerocount_day3<15)
																						{
																							      WDT_Clear();
																										CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS3 = 1;
																							      time_rates.hour31 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day3[2], MainData.calendar_setting.calendar_setting_day3[3]);
																									  time_rates.minute31 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day3[4], MainData.calendar_setting.calendar_setting_day3[5]);
																										time_rates.rate31 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day3[12], MainData.calendar_setting.calendar_setting_day3[13]);
																							      
																							      
																						}
																						else if(14<nonzerocount_day3&&nonzerocount_day3<27)
																						{
																							        WDT_Clear();
																							      	CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS3 = 2;
																							        time_rates.hour31 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day3[2], MainData.calendar_setting.calendar_setting_day3[3]);
																											time_rates.minute31 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day3[4], MainData.calendar_setting.calendar_setting_day3[5]);
																											time_rates.rate31 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day3[12], MainData.calendar_setting.calendar_setting_day3[13]);
																										
																											time_rates.hour32 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day3[14], MainData.calendar_setting.calendar_setting_day3[15]);
																											time_rates.minute32 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day3[16], MainData.calendar_setting.calendar_setting_day3[17]);
																											time_rates.rate32 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day3[24], MainData.calendar_setting.calendar_setting_day3[25]);
																										
																						}
																						else if(26<nonzerocount_day3&&nonzerocount_day3<39)
																						{
																							       WDT_Clear();
																								     CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS3 = 3;
																							       //每天的tarrif安排																																													
																											time_rates.hour31 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day3[2], MainData.calendar_setting.calendar_setting_day3[3]);
																											time_rates.minute31 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day3[4], MainData.calendar_setting.calendar_setting_day3[5]);
																											time_rates.rate31 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day3[12], MainData.calendar_setting.calendar_setting_day3[13]);
																										
																											time_rates.hour32 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day3[14], MainData.calendar_setting.calendar_setting_day3[15]);
																											time_rates.minute32 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day3[16], MainData.calendar_setting.calendar_setting_day3[17]);
																											time_rates.rate32 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day3[24], MainData.calendar_setting.calendar_setting_day3[25]);
																										
																											time_rates.hour33 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day3[26], MainData.calendar_setting.calendar_setting_day3[27]);
																											time_rates.minute33 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day3[28], MainData.calendar_setting.calendar_setting_day3[29]);
																											time_rates.rate33 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day3[36], MainData.calendar_setting.calendar_setting_day3[37]);
																										
																						}
																						else if(38<nonzerocount_day3&&nonzerocount_day3<51)
																						{
																							        WDT_Clear();
																								      CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS3 = 4;
																							        //每天的tarrif安排																																													
																											time_rates.hour31 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day3[2], MainData.calendar_setting.calendar_setting_day3[3]);
																											time_rates.minute31 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day3[4], MainData.calendar_setting.calendar_setting_day3[5]);
																											time_rates.rate31 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day3[12], MainData.calendar_setting.calendar_setting_day3[13]);
																										
																											time_rates.hour32 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day3[14], MainData.calendar_setting.calendar_setting_day3[15]);
																											time_rates.minute32 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day3[16], MainData.calendar_setting.calendar_setting_day3[17]);
																											time_rates.rate32 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day3[24], MainData.calendar_setting.calendar_setting_day3[25]);
																										
																											time_rates.hour33 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day3[26], MainData.calendar_setting.calendar_setting_day3[27]);
																											time_rates.minute33 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day3[28], MainData.calendar_setting.calendar_setting_day3[29]);
																											time_rates.rate33 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day3[36], MainData.calendar_setting.calendar_setting_day3[37]);
																										
																											time_rates.hour34 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day3[38], MainData.calendar_setting.calendar_setting_day3[39]);
																											time_rates.minute34 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day3[40], MainData.calendar_setting.calendar_setting_day3[41]);
																											time_rates.rate34 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day3[48], MainData.calendar_setting.calendar_setting_day3[49]);																																									
																														
																						}
																						
																					int nonzerocount_day4 = countNonZeroElements(MainData.calendar_setting.calendar_setting_day4, 50, 0x00);//数组中非零元素个数
																						//log_print(0X05,"nonzerocount_day: %d",nonzerocount_day);
																				    if(0<nonzerocount_day4&&nonzerocount_day4<15)
																						{
																							         WDT_Clear();
																										  CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS4 = 1;
																							        time_rates.hour41 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day4[2], MainData.calendar_setting.calendar_setting_day4[3]);
																											time_rates.minute41 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day4[4], MainData.calendar_setting.calendar_setting_day4[5]);
																											time_rates.rate41 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day4[12], MainData.calendar_setting.calendar_setting_day4[13]);
																										
																							      
																						}
																						else if(14<nonzerocount_day4&&nonzerocount_day4<27)
																						{
																							        WDT_Clear();
																							      	CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS4 = 2;
																							        time_rates.hour41 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day4[2], MainData.calendar_setting.calendar_setting_day4[3]);
																											time_rates.minute41 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day4[4], MainData.calendar_setting.calendar_setting_day4[5]);
																											time_rates.rate41 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day4[12], MainData.calendar_setting.calendar_setting_day4[13]);
																										
																											time_rates.hour42 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day4[14], MainData.calendar_setting.calendar_setting_day4[15]);
																											time_rates.minute42 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day4[16], MainData.calendar_setting.calendar_setting_day4[17]);
																											time_rates.rate42 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day4[24], MainData.calendar_setting.calendar_setting_day4[25]);
																										
																						}
																						else if(26<nonzerocount_day4&&nonzerocount_day4<39)
																						{
																							       WDT_Clear();
																								     CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS4 = 3;
																							       //每天的tarrif安排																																													
																											time_rates.hour41 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day4[2], MainData.calendar_setting.calendar_setting_day4[3]);
																											time_rates.minute41 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day4[4], MainData.calendar_setting.calendar_setting_day4[5]);
																											time_rates.rate41 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day4[12], MainData.calendar_setting.calendar_setting_day4[13]);
																										
																											time_rates.hour42 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day4[14], MainData.calendar_setting.calendar_setting_day4[15]);
																											time_rates.minute42 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day4[16], MainData.calendar_setting.calendar_setting_day4[17]);
																											time_rates.rate42 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day4[24], MainData.calendar_setting.calendar_setting_day4[25]);
																										
																											time_rates.hour43 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day4[26], MainData.calendar_setting.calendar_setting_day4[27]);
																											time_rates.minute43 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day4[28], MainData.calendar_setting.calendar_setting_day4[29]);
																											time_rates.rate43 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day4[36], MainData.calendar_setting.calendar_setting_day4[37]);
																										
																						}
																						else if(38<nonzerocount_day4&&nonzerocount_day4<51)
																						{
																							        WDT_Clear();
																								      CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS4 = 4;
																							        //每天的tarrif安排																																													
																											time_rates.hour41 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day4[2], MainData.calendar_setting.calendar_setting_day4[3]);
																											time_rates.minute41 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day4[4], MainData.calendar_setting.calendar_setting_day4[5]);
																											time_rates.rate41 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day4[12], MainData.calendar_setting.calendar_setting_day4[13]);
																										
																											time_rates.hour42 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day4[14], MainData.calendar_setting.calendar_setting_day4[15]);
																											time_rates.minute42 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day4[16], MainData.calendar_setting.calendar_setting_day4[17]);
																											time_rates.rate42 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day4[24], MainData.calendar_setting.calendar_setting_day4[25]);
																										
																											time_rates.hour43 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day4[26], MainData.calendar_setting.calendar_setting_day4[27]);
																											time_rates.minute43 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day4[28], MainData.calendar_setting.calendar_setting_day4[29]);
																											time_rates.rate43 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day4[36], MainData.calendar_setting.calendar_setting_day4[37]);
																										
																											time_rates.hour44 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day4[38], MainData.calendar_setting.calendar_setting_day4[39]);
																											time_rates.minute44 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day4[40], MainData.calendar_setting.calendar_setting_day4[41]);
																											time_rates.rate44 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day4[48], MainData.calendar_setting.calendar_setting_day4[49]);																																									
																																										
																						}
																						
																					  int nonzerocount_day5 = countNonZeroElements(MainData.calendar_setting.calendar_setting_day5, 50, 0x00);//数组中非零元素个数
																						if(0<nonzerocount_day5&&nonzerocount_day5<15)
																						{
																							      WDT_Clear();
																										CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS5 = 1;
																							      time_rates.hour51 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day5[2], MainData.calendar_setting.calendar_setting_day5[3]);
																											time_rates.minute51 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day5[4], MainData.calendar_setting.calendar_setting_day5[5]);
																											time_rates.rate51 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day5[12], MainData.calendar_setting.calendar_setting_day5[13]);
																										
																							      
																						}
																						else if(14<nonzerocount_day5&&nonzerocount_day5<27)
																						{
																							      WDT_Clear();
																							     	CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS5 = 2;
																							      time_rates.hour51 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day5[2], MainData.calendar_setting.calendar_setting_day5[3]);
																											time_rates.minute51 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day5[4], MainData.calendar_setting.calendar_setting_day5[5]);
																											time_rates.rate51 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day5[12], MainData.calendar_setting.calendar_setting_day5[13]);
																										
																											time_rates.hour52 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day5[14], MainData.calendar_setting.calendar_setting_day5[15]);
																											time_rates.minute52 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day5[16], MainData.calendar_setting.calendar_setting_day5[17]);
																											time_rates.rate52 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day5[24], MainData.calendar_setting.calendar_setting_day5[25]);
																										
																						}
																						else if(26<nonzerocount_day5&&nonzerocount_day5<39)
																						{
																							       WDT_Clear();
																								     CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS5 = 3;
																							       //每天的tarrif安排																																													
																											time_rates.hour51 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day5[2], MainData.calendar_setting.calendar_setting_day5[3]);
																											time_rates.minute51 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day5[4], MainData.calendar_setting.calendar_setting_day5[5]);
																											time_rates.rate51 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day5[12], MainData.calendar_setting.calendar_setting_day5[13]);
																										
																											time_rates.hour52 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day5[14], MainData.calendar_setting.calendar_setting_day5[15]);
																											time_rates.minute52 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day5[16], MainData.calendar_setting.calendar_setting_day5[17]);
																											time_rates.rate52 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day5[24], MainData.calendar_setting.calendar_setting_day5[25]);
																										
																											time_rates.hour53 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day5[26], MainData.calendar_setting.calendar_setting_day5[27]);
																											time_rates.minute53 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day5[28], MainData.calendar_setting.calendar_setting_day5[29]);
																											time_rates.rate53 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day5[36], MainData.calendar_setting.calendar_setting_day5[37]);
																										
																						}
																						else if(38<nonzerocount_day5&&nonzerocount_day5<51)
																						{
																							        WDT_Clear();
																								      CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS5 = 4;
																							        //每天的tarrif安排																																													
																											time_rates.hour51 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day5[2], MainData.calendar_setting.calendar_setting_day5[3]);
																											time_rates.minute51 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day5[4], MainData.calendar_setting.calendar_setting_day5[5]);
																											time_rates.rate51 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day5[12], MainData.calendar_setting.calendar_setting_day5[13]);
																										
																											time_rates.hour52 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day5[14], MainData.calendar_setting.calendar_setting_day5[15]);
																											time_rates.minute52 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day5[16], MainData.calendar_setting.calendar_setting_day5[17]);
																											time_rates.rate52 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day5[24], MainData.calendar_setting.calendar_setting_day5[25]);
																										
																											time_rates.hour53 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day5[26], MainData.calendar_setting.calendar_setting_day5[27]);
																											time_rates.minute53 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day5[28], MainData.calendar_setting.calendar_setting_day5[29]);
																											time_rates.rate53 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day5[36], MainData.calendar_setting.calendar_setting_day5[37]);
																										
																											time_rates.hour54 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day5[38], MainData.calendar_setting.calendar_setting_day5[39]);
																											time_rates.minute54 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day5[40], MainData.calendar_setting.calendar_setting_day5[41]);
																											time_rates.rate54 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day5[48], MainData.calendar_setting.calendar_setting_day5[49]);																		
																																							
																						}
																						
																						int nonzerocount_day6 = countNonZeroElements(MainData.calendar_setting.calendar_setting_day6, 50, 0x00);//数组中非零元素个数
																						if(0<nonzerocount_day6&&nonzerocount_day6<15)
																						{
																							       WDT_Clear();
																										CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS6 = 1;
																							      time_rates.hour61 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day6[2], MainData.calendar_setting.calendar_setting_day6[3]);
																											time_rates.minute61 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day6[4], MainData.calendar_setting.calendar_setting_day6[5]);
																											time_rates.rate61 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day6[12], MainData.calendar_setting.calendar_setting_day6[13]);
																										
																							      
																						}
																						else if(14<nonzerocount_day6&&nonzerocount_day6<27)
																						{
																							      WDT_Clear();
																							     	CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS6 = 2;
																							      time_rates.hour61 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day6[2], MainData.calendar_setting.calendar_setting_day6[3]);
																											time_rates.minute61 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day6[4], MainData.calendar_setting.calendar_setting_day6[5]);
																											time_rates.rate61 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day6[12], MainData.calendar_setting.calendar_setting_day6[13]);
																										
																											time_rates.hour62 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day6[14], MainData.calendar_setting.calendar_setting_day6[15]);
																											time_rates.minute62 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day6[16], MainData.calendar_setting.calendar_setting_day6[17]);
																											time_rates.rate62 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day6[24], MainData.calendar_setting.calendar_setting_day6[25]);
																										
																						}
																						else if(26<nonzerocount_day6&&nonzerocount_day6<39)
																						{
																							       WDT_Clear();
																								     CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS6 = 3;
																							       //每天的tarrif安排																																													
																											 time_rates.hour61 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day6[2], MainData.calendar_setting.calendar_setting_day6[3]);
																											time_rates.minute61 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day6[4], MainData.calendar_setting.calendar_setting_day6[5]);
																											time_rates.rate61 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day6[12], MainData.calendar_setting.calendar_setting_day6[13]);
																										
																											time_rates.hour62 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day6[14], MainData.calendar_setting.calendar_setting_day6[15]);
																											time_rates.minute62 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day6[16], MainData.calendar_setting.calendar_setting_day6[17]);
																											time_rates.rate62 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day6[24], MainData.calendar_setting.calendar_setting_day6[25]);
																										
																											time_rates.hour63 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day6[26], MainData.calendar_setting.calendar_setting_day6[27]);
																											time_rates.minute63 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day6[28], MainData.calendar_setting.calendar_setting_day6[29]);
																											time_rates.rate63 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day6[36], MainData.calendar_setting.calendar_setting_day6[37]);
																										
																						}
																						else if(38<nonzerocount_day6&&nonzerocount_day6<51)
																						{
																							        WDT_Clear();
																								      CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS6 = 4;
																							        //每天的tarrif安排																																													
																										  time_rates.hour61 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day6[2], MainData.calendar_setting.calendar_setting_day6[3]);
																											time_rates.minute61 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day6[4], MainData.calendar_setting.calendar_setting_day6[5]);
																											time_rates.rate61 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day6[12], MainData.calendar_setting.calendar_setting_day6[13]);
																										
																											time_rates.hour62 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day6[14], MainData.calendar_setting.calendar_setting_day6[15]);
																											time_rates.minute62 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day6[16], MainData.calendar_setting.calendar_setting_day6[17]);
																											time_rates.rate62 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day6[24], MainData.calendar_setting.calendar_setting_day6[25]);
																										
																											time_rates.hour63 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day6[26], MainData.calendar_setting.calendar_setting_day6[27]);
																											time_rates.minute63 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day6[28], MainData.calendar_setting.calendar_setting_day6[29]);
																											time_rates.rate63 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day6[36], MainData.calendar_setting.calendar_setting_day6[37]);
																										
																											time_rates.hour64 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day6[38], MainData.calendar_setting.calendar_setting_day6[39]);
																											time_rates.minute64 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day6[40], MainData.calendar_setting.calendar_setting_day6[41]);
																											time_rates.rate64 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day6[48], MainData.calendar_setting.calendar_setting_day6[49]);																		
																																			
																						}
																						
																						int nonzerocount_day7 = countNonZeroElements(MainData.calendar_setting.calendar_setting_day7, 50, 0x00);//数组中非零元素个数
																						if(0<nonzerocount_day7&&nonzerocount_day7<15)
																						{
																							      WDT_Clear();
																										CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS7 = 1;
																							      time_rates.hour71 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day7[2], MainData.calendar_setting.calendar_setting_day7[3]);
																											time_rates.minute71 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day7[4], MainData.calendar_setting.calendar_setting_day7[5]);
																											time_rates.rate71 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day7[12], MainData.calendar_setting.calendar_setting_day7[13]);
																										
																							      
																						}
																						else if(14<nonzerocount_day7&&nonzerocount_day7<27)
																						{
																							      WDT_Clear();
																							     	CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS7 = 2;
																							      time_rates.hour71 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day7[2], MainData.calendar_setting.calendar_setting_day7[3]);
																											time_rates.minute71 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day7[4], MainData.calendar_setting.calendar_setting_day7[5]);
																											time_rates.rate71 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day7[12], MainData.calendar_setting.calendar_setting_day7[13]);
																										
																											time_rates.hour72 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day7[14], MainData.calendar_setting.calendar_setting_day7[15]);
																											time_rates.minute72 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day7[16], MainData.calendar_setting.calendar_setting_day7[17]);
																											time_rates.rate72 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day7[24], MainData.calendar_setting.calendar_setting_day7[25]);
																										
																						}
																						else if(26<nonzerocount_day7&&nonzerocount_day7<39)
																						{
																							      WDT_Clear();
																								     CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS7 = 3;
																							       //每天的tarrif安排																																													
																											 time_rates.hour71 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day7[2], MainData.calendar_setting.calendar_setting_day7[3]);
																											time_rates.minute71 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day7[4], MainData.calendar_setting.calendar_setting_day7[5]);
																											time_rates.rate71 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day7[12], MainData.calendar_setting.calendar_setting_day7[13]);
																										
																											time_rates.hour72 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day7[14], MainData.calendar_setting.calendar_setting_day7[15]);
																											time_rates.minute72 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day7[16], MainData.calendar_setting.calendar_setting_day7[17]);
																											time_rates.rate72 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day7[24], MainData.calendar_setting.calendar_setting_day7[25]);
																										
																											time_rates.hour73 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day7[26], MainData.calendar_setting.calendar_setting_day7[27]);
																											time_rates.minute73 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day7[28], MainData.calendar_setting.calendar_setting_day7[29]);
																											time_rates.rate73 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day7[36], MainData.calendar_setting.calendar_setting_day7[37]);
																										
																						}
																						else if(38<nonzerocount_day7&&nonzerocount_day7<51)
																						{
																							        WDT_Clear();
																								      CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS7 = 4;
																							        //每天的tarrif安排																																													
																										  time_rates.hour71 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day7[2], MainData.calendar_setting.calendar_setting_day7[3]);
																											time_rates.minute71 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day7[4], MainData.calendar_setting.calendar_setting_day7[5]);
																											time_rates.rate71 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day7[12], MainData.calendar_setting.calendar_setting_day7[13]);
																										
																											time_rates.hour72 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day7[14], MainData.calendar_setting.calendar_setting_day7[15]);
																											time_rates.minute72 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day7[16], MainData.calendar_setting.calendar_setting_day7[17]);
																											time_rates.rate72 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day7[24], MainData.calendar_setting.calendar_setting_day7[25]);
																										
																											time_rates.hour73 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day7[26], MainData.calendar_setting.calendar_setting_day7[27]);
																											time_rates.minute73 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day7[28], MainData.calendar_setting.calendar_setting_day7[29]);
																											time_rates.rate73 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day7[36], MainData.calendar_setting.calendar_setting_day7[37]);
																										
																											time_rates.hour74 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day7[38], MainData.calendar_setting.calendar_setting_day7[39]);
																											time_rates.minute74 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day7[40], MainData.calendar_setting.calendar_setting_day7[41]);
																											time_rates.rate74 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day7[48], MainData.calendar_setting.calendar_setting_day7[49]);																		
																															
																						}
																						
																						
																						
																						 int nonzerocount_day8 = countNonZeroElements(MainData.calendar_setting.calendar_setting_day8, 50, 0x00);//数组中非零元素个数
																						if(0<nonzerocount_day8&&nonzerocount_day8<15)
																						{
																							      WDT_Clear();
																										CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS8 = 1;
																							      time_rates.hour81 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day8[2], MainData.calendar_setting.calendar_setting_day8[3]);
																											time_rates.minute81 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day8[4], MainData.calendar_setting.calendar_setting_day8[5]);
																											time_rates.rate81 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day8[12], MainData.calendar_setting.calendar_setting_day8[13]);
																										
																							      
																						}
																						else if(14<nonzerocount_day8&&nonzerocount_day8<27)
																						{
																							      WDT_Clear();
																							     	CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS8 = 2;
																							      time_rates.hour81 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day8[2], MainData.calendar_setting.calendar_setting_day8[3]);
																											time_rates.minute81 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day8[4], MainData.calendar_setting.calendar_setting_day8[5]);
																											time_rates.rate81 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day8[12], MainData.calendar_setting.calendar_setting_day8[13]);
																										
																											time_rates.hour82 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day8[14], MainData.calendar_setting.calendar_setting_day8[15]);
																											time_rates.minute82 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day8[16], MainData.calendar_setting.calendar_setting_day8[17]);
																											time_rates.rate82 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day8[24], MainData.calendar_setting.calendar_setting_day8[25]);
																										
																						}
																						else if(26<nonzerocount_day8&&nonzerocount_day8<39)
																						{
																							       WDT_Clear();
																								     CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS8 = 3;
																							       //每天的tarrif安排																																													
																											 time_rates.hour81 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day8[2], MainData.calendar_setting.calendar_setting_day8[3]);
																											time_rates.minute81 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day8[4], MainData.calendar_setting.calendar_setting_day8[5]);
																											time_rates.rate81 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day8[12], MainData.calendar_setting.calendar_setting_day8[13]);
																										
																											time_rates.hour82 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day8[14], MainData.calendar_setting.calendar_setting_day8[15]);
																											time_rates.minute82 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day8[16], MainData.calendar_setting.calendar_setting_day8[17]);
																											time_rates.rate82 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day8[24], MainData.calendar_setting.calendar_setting_day8[25]);
																										
																											time_rates.hour83 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day8[26], MainData.calendar_setting.calendar_setting_day8[27]);
																											time_rates.minute83 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day8[28], MainData.calendar_setting.calendar_setting_day8[29]);
																											time_rates.rate83 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day8[36], MainData.calendar_setting.calendar_setting_day8[37]);
																										
																						}
																						else if(38<nonzerocount_day8&&nonzerocount_day8<51)
																						{
																							        WDT_Clear();
																								      CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS8 = 4;
																							        //每天的tarrif安排																																													
																										  time_rates.hour81 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day8[2], MainData.calendar_setting.calendar_setting_day8[3]);
																											time_rates.minute81 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day8[4], MainData.calendar_setting.calendar_setting_day8[5]);
																											time_rates.rate81 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day8[12], MainData.calendar_setting.calendar_setting_day8[13]);
																										
																											time_rates.hour82 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day8[14], MainData.calendar_setting.calendar_setting_day8[15]);
																											time_rates.minute82 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day8[16], MainData.calendar_setting.calendar_setting_day8[17]);
																											time_rates.rate82 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day8[24], MainData.calendar_setting.calendar_setting_day8[25]);
																										
																											time_rates.hour83 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day8[26], MainData.calendar_setting.calendar_setting_day8[27]);
																											time_rates.minute83 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day8[28], MainData.calendar_setting.calendar_setting_day8[29]);
																											time_rates.rate83 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day8[36], MainData.calendar_setting.calendar_setting_day8[37]);
																										
																											time_rates.hour84 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day8[38], MainData.calendar_setting.calendar_setting_day8[39]);
																											time_rates.minute84 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day8[40], MainData.calendar_setting.calendar_setting_day8[41]);
																											time_rates.rate84 = hex_to_decimal(MainData.calendar_setting.calendar_setting_day8[48], MainData.calendar_setting.calendar_setting_day8[49]);																		
															
																						}
																						
																			RatePeriod *rate_periods;
																			if (day_name ==1) {
																				  	CURRENT_MAX_RATE_PERIODS.CURRENT_RATE_PERIODS=CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS1;
																						// 每个Day的费率时间段
																										RatePeriod rate_periods_day1[] = {
																												{time_rates.hour11, time_rates.minute11, time_rates.rate11},
																												{time_rates.hour12, time_rates.minute12, time_rates.rate12},
																												{time_rates.hour13, time_rates.minute13, time_rates.rate13},
																												{time_rates.hour14, time_rates.minute14, time_rates.rate14}
																										};	
																					rate_periods = rate_periods_day1;
																										
																			} else if (day_name ==2) {
																				   
																				   CURRENT_MAX_RATE_PERIODS.CURRENT_RATE_PERIODS=CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS2;
																						      // 每个Day的费率时间段
																										RatePeriod rate_periods_day2[] = {
																															{time_rates.hour21, time_rates.minute21, time_rates.rate21},
																															{time_rates.hour22, time_rates.minute22, time_rates.rate22},
																															{time_rates.hour23, time_rates.minute23, time_rates.rate23},
																															{time_rates.hour24, time_rates.minute24, time_rates.rate24}
																													};		
																					rate_periods = rate_periods_day2;
																													
																			} else if (day_name ==3) {
																				    CURRENT_MAX_RATE_PERIODS.CURRENT_RATE_PERIODS=CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS3;
																						      // 每个Day的费率时间段
																										 RatePeriod rate_periods_day3[] = {
																																		{time_rates.hour31, time_rates.minute31, time_rates.rate31},
																																		{time_rates.hour32, time_rates.minute32, time_rates.rate32},
																																		{time_rates.hour33, time_rates.minute33, time_rates.rate33},
																																		{time_rates.hour34, time_rates.minute34, time_rates.rate34}
																																};
																					rate_periods = rate_periods_day3;
																																
																																
																			}else if (day_name ==4) {
																				    CURRENT_MAX_RATE_PERIODS.CURRENT_RATE_PERIODS=CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS4;
																						      // 每个Day的费率时间段
																										 RatePeriod rate_periods_day4[] = {
																																	{time_rates.hour41, time_rates.minute41, time_rates.rate41},
																																	{time_rates.hour42, time_rates.minute42, time_rates.rate42},
																																	{time_rates.hour43, time_rates.minute43, time_rates.rate43},
																																	{time_rates.hour44, time_rates.minute44, time_rates.rate44}
																															};	
																					rate_periods = rate_periods_day4;
																			}	else if (day_name ==5) {
																				    CURRENT_MAX_RATE_PERIODS.CURRENT_RATE_PERIODS=CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS5;
																						      // 每个Day的费率时间段
																										RatePeriod rate_periods_day5[] = {
																																					{time_rates.hour51, time_rates.minute51, time_rates.rate51},
																																					{time_rates.hour52, time_rates.minute52, time_rates.rate52},
																																					{time_rates.hour53, time_rates.minute53, time_rates.rate53},
																																					{time_rates.hour54, time_rates.minute54, time_rates.rate54}
																																			};
																					rate_periods = rate_periods_day5;
																			}	else if (day_name ==6) {
																				    CURRENT_MAX_RATE_PERIODS.CURRENT_RATE_PERIODS=CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS6;
																						      // 每个Day的费率时间段
																										 RatePeriod rate_periods_day6[] = {
																																			{time_rates.hour61, time_rates.minute61, time_rates.rate61},
																																			{time_rates.hour62, time_rates.minute62, time_rates.rate62},
																																			{time_rates.hour63, time_rates.minute63, time_rates.rate63},
																																			{time_rates.hour64, time_rates.minute64, time_rates.rate64}
																																	};
																					rate_periods = rate_periods_day6;
																			}	else if (day_name ==7) {
																				    CURRENT_MAX_RATE_PERIODS.CURRENT_RATE_PERIODS=CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS7;
																						      // 每个Day的费率时间段
																										 RatePeriod rate_periods_day7[] = {
																																							{time_rates.hour71, time_rates.minute71, time_rates.rate71},
																																							{time_rates.hour72, time_rates.minute72, time_rates.rate72},
																																							{time_rates.hour73, time_rates.minute73, time_rates.rate73},
																																							{time_rates.hour74, time_rates.minute74, time_rates.rate74}
																																					};
																					rate_periods = rate_periods_day7;
																			}	else if (day_name ==8) {
																				 CURRENT_MAX_RATE_PERIODS.CURRENT_RATE_PERIODS=CURRENT_MAX_RATE_PERIODS.MAX_RATE_PERIODS8;
																						      // 每个Day的费率时间段
																									RatePeriod rate_periods_day8[] = {
																																		{time_rates.hour81, time_rates.minute81, time_rates.rate81},
																																		{time_rates.hour82, time_rates.minute82, time_rates.rate82},
																																		{time_rates.hour83, time_rates.minute83, time_rates.rate83},
																																		{time_rates.hour84, time_rates.minute84, time_rates.rate84}
																																};	
																					rate_periods = rate_periods_day8;
																			}else {
																					rate_periods = NULL;
																			}

																			if (rate_periods != NULL) {
																				  
																					Tariff = get_rate_for_day(rate_periods, CURRENT_MAX_RATE_PERIODS.CURRENT_RATE_PERIODS, current_hour, current_minute);
																				  //Delay_ms(5);
																				  //log_print(0X05,"Tariff: %d",Tariff);	
																				 
																			} else {
																				  Tariff = 1;
																				 
																			}
																	} 

       
			  setting_day_flag=0;
		}

		
		
		
	
		Tariff_Setting(month_date.start_date1,month_date.end_date1,month_date.end_date2,month_date.end_date3,
								   week.week_number1,week.week_number2,week.week_number3,week.week_number4,
									 days.day11,days.day12,days.day13,days.day14,days.day15,days.day16,days.day17,
		               days.day21,days.day22,days.day23,days.day24,days.day25,days.day26,days.day27,
		               days.day31,days.day32,days.day33,days.day34,days.day35,days.day36,days.day37,
		               days.day41,days.day42,days.day43,days.day44,days.day45,days.day46,days.day47,
		               time_rates.hour11,time_rates.minute11,time_rates.rate11,time_rates.hour12,time_rates.minute12,time_rates.rate12,
		               time_rates.hour13,time_rates.minute13,time_rates.rate13,time_rates.hour14,time_rates.minute14,time_rates.rate14,
		               time_rates.hour21,time_rates.minute21,time_rates.rate21,time_rates.hour22,time_rates.minute22,time_rates.rate22,
		               time_rates.hour23,time_rates.minute23,time_rates.rate23,time_rates.hour24,time_rates.minute24,time_rates.rate24,
		               time_rates.hour31,time_rates.minute31,time_rates.rate31,time_rates.hour32,time_rates.minute32,time_rates.rate32,
		               time_rates.hour33,time_rates.minute33,time_rates.rate33,time_rates.hour34,time_rates.minute34,time_rates.rate34,
		               time_rates.hour41,time_rates.minute41,time_rates.rate41,time_rates.hour42,time_rates.minute42,time_rates.rate42,
		               time_rates.hour43,time_rates.minute43,time_rates.rate43,time_rates.hour44,time_rates.minute44,time_rates.rate44,
		               time_rates.hour51,time_rates.minute51,time_rates.rate51,time_rates.hour52,time_rates.minute52,time_rates.rate52,
		               time_rates.hour53,time_rates.minute53,time_rates.rate53,time_rates.hour54,time_rates.minute54,time_rates.rate54,
		               time_rates.hour61,time_rates.minute61,time_rates.rate61,time_rates.hour62,time_rates.minute62,time_rates.rate62,
		               time_rates.hour63,time_rates.minute63,time_rates.rate63,time_rates.hour64,time_rates.minute64,time_rates.rate64,
		               time_rates.hour71,time_rates.minute71,time_rates.rate71,time_rates.hour72,time_rates.minute72,time_rates.rate72,
		               time_rates.hour73,time_rates.minute73,time_rates.rate73,time_rates.hour74,time_rates.minute74,time_rates.rate74,
		               time_rates.hour81,time_rates.minute81,time_rates.rate81,time_rates.hour82,time_rates.minute82,time_rates.rate82,
		               time_rates.hour83,time_rates.minute83,time_rates.rate83,time_rates.hour84,time_rates.minute84,time_rates.rate84);
				
}			
				                      

                              
	
