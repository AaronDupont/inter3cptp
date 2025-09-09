/*****************************************************************************************************
****公司名称：■无锡中仪智能科技有限公司
****文件名称：■rtc.c
****摘    要：■rtc时钟模块
******************************************************************************************************/
#include "main.h"
uint8_t combineLastFourBits(uint8_t num1, uint8_t num2);

uint8_t combineLastFourBits(uint8_t num1, uint8_t num2)
{
    // 取出num1和num2的后四位
    uint8_t lastFourBits_num1 = num1 & 0xF;
    uint8_t lastFourBits_num2 = num2 & 0xF;

    // 将两个数的后四位合并
    uint8_t combined = (lastFourBits_num1 << 4) | lastFourBits_num2;

    return combined;
}
#include "rtc.h"
RTC_TimeTypeDef rTime = {0};
void rtc_init(void)
{
    RTC_TimeTypeDef Time_Struct;
    IRQn_Type	interrupt_IRQn;
    RTC->DIV = 0x3ffffff;
    /* Enable IOA3 special function PLLDIV output */
//  GPIOA_AFConfig(PMUIO3_AF_PLLDIV, ENABLE);
    /* PLLDIV output frequency 1 Hz */
    RTC_PLLDIVConfig(1);
    /* Enable RTC PLLDIV output */
//  RTC_PLLDIVOutputCmd(ENABLE);
//	RTC_INTConfig(RTC_INT_WKUSEC,ENABLE);
//	interrupt_IRQn = RTC_IRQn;
//	CORTEX_SetPriority_ClearPending_EnableIRQ(interrupt_IRQn, 2);

//		Time_Struct.Year    = 0x25;
//		Time_Struct.Month   = 0x01;
//		Time_Struct.Date    = 0x01;
//		Time_Struct.Hours   = 0x00;
//		Time_Struct.Minutes = 0x00;
//		Time_Struct.Seconds = 0x00;
//		Time_Struct.WeekDay = 0x03;
    Time_Struct.Year    = (uint8_t)MainData.mytmstruct.tm_year;
    Time_Struct.Month   = (uint8_t)MainData.mytmstruct.tm_mon;
    Time_Struct.Date    = (uint8_t)MainData.mytmstruct.tm_mday;
    Time_Struct.Hours   = (uint8_t)MainData.mytmstruct.tm_hour;
    Time_Struct.Minutes = (uint8_t)MainData.mytmstruct.tm_min;
    Time_Struct.Seconds = (uint8_t)MainData.mytmstruct.tm_sec;
    Time_Struct.WeekDay = 0x03;
    RTC_SetTime(&Time_Struct);


}


void rtc_write_chage(void)
{
    RTC_TimeTypeDef Time_Struct;
    IRQn_Type	interrupt_IRQn;
    RTC->DIV = 0x3ffffff;
    /* Enable IOA3 special function PLLDIV output */
//  GPIOA_AFConfig(PMUIO3_AF_PLLDIV, ENABLE);
    /* PLLDIV output frequency 1 Hz */
    RTC_PLLDIVConfig(1);
    /* Enable RTC PLLDIV output */
//  RTC_PLLDIVOutputCmd(ENABLE);
//	RTC_INTConfig(RTC_INT_WKUSEC,ENABLE);
//	interrupt_IRQn = RTC_IRQn;
//	CORTEX_SetPriority_ClearPending_EnableIRQ(interrupt_IRQn, 2);

    /* Set time */
    //Year
    uint8_t Year1 = MainData.time_clock.clock_data[2];
    uint8_t Year2 = MainData.time_clock.clock_data[3];
    uint8_t Year = combineLastFourBits(Year1, Year2);
    uart2_sendbuf(&Year, 1);


    //Month
    uint8_t Month1 = MainData.time_clock.clock_data[4];
    uint8_t Month2 = MainData.time_clock.clock_data[5];
    uint8_t Month = combineLastFourBits(Month1, Month2);
    //uart0_SendBuf(&Month,1);

    //Date
    uint8_t Date1 = MainData.time_clock.clock_data[6];
    uint8_t Date2 = MainData.time_clock.clock_data[7];
    uint8_t Date = combineLastFourBits(Date1, Date2);

    //Week
    uint8_t Week1 = MainData.time_clock.clock_data[8];
    uint8_t Week2 = MainData.time_clock.clock_data[9];
    uint8_t Week = combineLastFourBits(Week1, Week2);

    //Hours
    uint8_t Hours1 = MainData.time_clock.clock_data[10];
    uint8_t Hours2 = MainData.time_clock.clock_data[11];
    uint8_t Hours = combineLastFourBits(Hours1, Hours2);

    //Minutes
    uint8_t Minutes1 = MainData.time_clock.clock_data[12];
    uint8_t Minutes2 = MainData.time_clock.clock_data[13];
    uint8_t Minutes = combineLastFourBits(Minutes1, Minutes2);

    //Seconds
    uint8_t Seconds1 = MainData.time_clock.clock_data[14];
    uint8_t Seconds2 = MainData.time_clock.clock_data[15];
    uint8_t Seconds = combineLastFourBits(Seconds1, Seconds2);


    /* 2017-10-10 10:10:10 Tuesday */
    Time_Struct.Year    = Year;
    Time_Struct.Month   = Month;
    Time_Struct.Date    = Date;
    Time_Struct.Hours   = Hours;
    Time_Struct.Minutes = Minutes;
    Time_Struct.Seconds = Seconds;
    Time_Struct.WeekDay = Week;
    RTC_SetTime(&Time_Struct);




}


void RTC_IRQHandler(void)
{
    if(RTC_GetINTStatus(RTC_INTSTS_WKUMIN))
    {
        RTC_ClearINTStatus(RTC_INTSTS_WKUMIN);

        if(ANA_GetStatus(ANA_STATUS_VDCINDROP))  //停电
        {
            RTC_WakeUpFlg = 0x55AA;
        }
        else   //有电
        {

        }

    }

    RTC_ClearINTStatus((~RTC_INTSTS_WKUMIN) & 0x1FE); //清除其他中断标志位

}
/**********************************************************************
**函数原型:	void rtc_time_update(void)
**函数作用:	rtc时间加载
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void rtc_time_update(void)
{
    if(uw_Delay_rtc_1ms == 0)
    {
        uw_Delay_rtc_1ms = 1000;
        RTC_GetTime(&rTime);
        MainData.mytmstruct.tm_sec  = rTime.Seconds;
        MainData.mytmstruct.tm_min  = rTime.Minutes;
        MainData.mytmstruct.tm_hour = rTime.Hours;
        MainData.mytmstruct.tm_mday = rTime.Date;
        MainData.mytmstruct.tm_mon  = rTime.Month;
        MainData.mytmstruct.tm_year = rTime.Year;
        MainData.mytmstruct.tm_wday = rTime.WeekDay;


    }
}

void rtc_time_transfer(void)
{
    RTC_GetTime(&rTime);
    MainData.mytmstruct.tm_sec  = rTime.Seconds;
    MainData.mytmstruct.tm_min  = rTime.Minutes;
    MainData.mytmstruct.tm_hour = rTime.Hours;
    MainData.mytmstruct.tm_mday = rTime.Date;
    MainData.mytmstruct.tm_mon  = rTime.Month;
    MainData.mytmstruct.tm_year = rTime.Year;
    MainData.mytmstruct.tm_wday = rTime.WeekDay;

}



