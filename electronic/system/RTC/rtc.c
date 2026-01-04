/*****************************************************************************************************
****公司名称：■无锡中仪智能科技有限公司
****文件名称：■rtc.c
****摘    要：■rtc时钟模块
******************************************************************************************************/
#include "main.h"




RTC_TimeTypeDef rTime = {0};


// 时间保存
void time_update_storage(void)
{
    // 时间保存
    MainData.em_special.meter_save_rtime.e2_rtime.Year = rTime.Year;
    MainData.em_special.meter_save_rtime.e2_rtime.Month = rTime.Month;
    MainData.em_special.meter_save_rtime.e2_rtime.Date = rTime.Date;
    MainData.em_special.meter_save_rtime.e2_rtime.Hours = rTime.Hours;
    MainData.em_special.meter_save_rtime.e2_rtime.Minutes = rTime.Minutes;
    MainData.em_special.meter_save_rtime.e2_rtime.Seconds = rTime.Seconds;
    MainData.em_special.meter_save_rtime.e2_rtime.WeekDay = rTime.WeekDay;
	// 时区也保存
    MainData.em_special.meter_save_rtime.time_zone = clock1.timeZone; 
	// 保存rtc时间到e2
	eeprom_stroage_process(Operation_Write, Running_Status, (uint8_t*)&MainData.em_special, sizeof(MainData.em_special));
}



void rtc_init(void)
{
    /* Initializes FLASH 1USCYCLE. */
    FLASH_CycleInit();

    if(MainData.em_special.rct_init_flag == 0)
    {

        rTime.Year    = 0x17;
        rTime.Month   = 0x10;
        rTime.Date    = 0x10;
        rTime.Hours   = 0x10;
        rTime.Minutes = 0x10;
        rTime.Seconds = 0x10;
        rTime.WeekDay = 0x02;
        RTC_SetTime(&rTime, RTC_ACCURATE);

        rtc_cal_init();			 // rtc校时初始化
        Delay_ms(10);
        MainData.em_special.rct_init_flag = 1 ;
		eeprom_stroage_process(Operation_Write, Running_Status, (uint8_t*)&MainData.em_special, sizeof(MainData.em_special));

        log_print(LL_ALL, "first init rtc");
        Delay_ms(10);

    }
    else
    {
        rTime.Year    = MainData.em_special.meter_save_rtime.e2_rtime.Year;
        rTime.Month   = MainData.em_special.meter_save_rtime.e2_rtime.Month;
        rTime.Date    = MainData.em_special.meter_save_rtime.e2_rtime.Date;
        rTime.Hours   = MainData.em_special.meter_save_rtime.e2_rtime.Hours;
        rTime.Minutes = MainData.em_special.meter_save_rtime.e2_rtime.Minutes;
        rTime.Seconds = MainData.em_special.meter_save_rtime.e2_rtime.Seconds;
        rTime.WeekDay = MainData.em_special.meter_save_rtime.e2_rtime.WeekDay;
        RTC_SetTime(&rTime, RTC_ACCURATE);

        clock1.timeZone = MainData.em_special.meter_save_rtime.time_zone; // 时区恢复
        rtc_cal_init();			 // rtc校时初始化

        rtime_to_gxclock(); // rtime 初始化clock1


        ALARM_CLK_LOSS_FLAG = 1; //时钟丢失标记
        gui_err_Event |= FLAG_ERR_RTC_LOSS; // 写一条时钟丢失事件
//        gui_write_ee_flash_Event |= FLAG_WRITE_EE_RTC_LOSS_EVENT;
    }
}





void RTC_IRQHandler(void)
{
    if (RTC_GetINTStatus(RTC_INTSTS_WKUHOUR))   //睡眠模式下, 校时结束就睡眠
    {
        RTC_ClearINTStatus(RTC_INTSTS_WKUHOUR);

        if (PMU_GetVDCINDropStatus() == 1 && METER_SLEEP_STATUS == 1)
        {
            //掉电且当前为低功耗模式
            gui_system_Event |= FLAG_ET_LP_RTCCAL; // 低功耗哦rtc唤醒校时事件标志
        }
    }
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
    RTC_GetTime(&rTime, RTC_INACCURATE);
    rtime_to_gxclock();
}

// 将rtc的时间,转化成具体的rtime时间
void rtime_to_gxclock(void)
{
    time_init(&clock1.time, 2000 + ByteBCD2HEX(rTime.Year),
              ByteBCD2HEX(rTime.Month),
              ByteBCD2HEX(rTime.Date),
              ByteBCD2HEX(rTime.Hours),
              ByteBCD2HEX(rTime.Minutes),
              ByteBCD2HEX(rTime.Seconds),
              0, 0);

    time_now(&(clock1.time), 1);
}




