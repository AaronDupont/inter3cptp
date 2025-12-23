/**
 * @file    main.c
 * @author  HS.
 * @version V1.0.0
 * @date    2023-7-13
 * @brief   Main program .
 ******************************************************************************/

void three_pha_check(void); //三相电表检测

#include "main.h"

volatile uint16_t gui_alert_report_Event = 0;                  // 上报事件标记变量

/**********************************************************************
**函数原型:        void SysEventProc(void)
**函数作用:        系统事件处理
**入口参数:        无
**出口参数:        无
**备    注: 无
************************************************************************/
void Alert_report_EventProc(void)
{
    if (gui_alert_report_Event & FLAG_ALERT_METER_COVER_OPEN) { // 发送上表盖开盖告警AT
        log_print1(LL_ALL, "AT+REALTIMEALERT=%02x-%02x-%02x %02x:%02x:%02x,%02x",
                   (rTime.Year),
                   (rTime.Month),
                   (rTime.Date),
                   (rTime.Hours),
                   (rTime.Minutes),
                   (rTime.Seconds), 0x01);
        gui_alert_report_Event &= ~FLAG_ALERT_METER_COVER_OPEN;
    } else if (gui_alert_report_Event & FLAG_ALERT_TERMINAL_COVER_OPEN) { // 发送尾表盖开盖告警AT
        log_print1(LL_ALL, "AT+REALTIMEALERT=%02x-%02x-%02x %02x:%02x:%02x,%02x",
                   (rTime.Year),
                   (rTime.Month),
                   (rTime.Date),
                   (rTime.Hours),
                   (rTime.Minutes),
                   (rTime.Seconds), 0x02);
        gui_alert_report_Event &= ~FLAG_ALERT_TERMINAL_COVER_OPEN;
    } else if (gui_alert_report_Event & FLAG_ALERT_REVERSE) {
        log_print1(LL_ALL, "AT+REALTIMEALERT=%02x-%02x-%02x %02x:%02x:%02x,%02x",
                   (rTime.Year),
                   (rTime.Month),
                   (rTime.Date),
                   (rTime.Hours),
                   (rTime.Minutes),
                   (rTime.Seconds), 0x04);
        gui_alert_report_Event &= ~FLAG_ALERT_REVERSE;
    } else if (gui_alert_report_Event & FLAG_ALERT_POWER_ON) {
        //METER_WAIT_SEND_UP_ALERT_FLAG = 1;
        gui_alert_report_Event &= ~FLAG_ALERT_POWER_ON;
    } else if (gui_alert_report_Event & FLAG_ALERT_TIME_SET) {
        log_print1(LL_ALL, "AT+REALTIMEALERT=%02x-%02x-%02x %02x:%02x:%02x,%02x",
                   (rTime.Year),
                   (rTime.Month),
                   (rTime.Date),
                   (rTime.Hours),
                   (rTime.Minutes),
                   (rTime.Seconds), 0x20);
        gui_alert_report_Event &= ~FLAG_ALERT_TIME_SET;
    }  else if (gui_alert_report_Event & FLAG_ALERT_BYPASS) {
        log_print1(LL_ALL, "AT+REALTIMEALERT=%02x-%02x-%02x %02x:%02x:%02x,%02x",
                   (rTime.Year),
                   (rTime.Month),
                   (rTime.Date),
                   (rTime.Hours),
                   (rTime.Minutes),
                   (rTime.Seconds), 0x40);
        gui_alert_report_Event &= ~FLAG_ALERT_BYPASS;
    } else {
        gui_alert_report_Event = 0; // 防止出错时,整个循环下面的处理永远被挂起
    }
}


//void Alert_report_EventProc(void)
//{
//    if (gui_alert_report_Event & FLAG_ALERT_METER_COVER_OPEN) { // 发送上表盖开盖告警AT
//        log_print1(LL_ALL, "AT+REALTIMEALERT=%02x-%02x-%02x %02x:%02x:%02x,%02x",
//                   (rTime.Year),
//                   (rTime.Month),
//                   (rTime.Date),
//                   (rTime.Hours),
//                   (rTime.Minutes),
//                   (rTime.Seconds), 0x01);
//        gui_alert_report_Event &= ~FLAG_ALERT_METER_COVER_OPEN;
//    } else if (gui_alert_report_Event & FLAG_ALERT_TERMINAL_COVER_OPEN) { // 发送尾表盖开盖告警AT
//        log_print1(LL_ALL, "AT+REALTIMEALERT=%02x-%02x-%02x %02x:%02x:%02x,%02x",
//                   (rTime.Year),
//                   (rTime.Month),
//                   (rTime.Date),
//                   (rTime.Hours),
//                   (rTime.Minutes),
//                   (rTime.Seconds), 0x02);
//        gui_alert_report_Event &= ~FLAG_ALERT_TERMINAL_COVER_OPEN;
//    } else if (gui_alert_report_Event & FLAG_ALERT_REVERSE) {
//        log_print1(LL_ALL, "AT+REALTIMEALERT=%02x-%02x-%02x %02x:%02x:%02x,%02x",
//                   (rTime.Year),
//                   (rTime.Month),
//                   (rTime.Date),
//                   (rTime.Hours),
//                   (rTime.Minutes),
//                   (rTime.Seconds), 0x04);
//        gui_alert_report_Event &= ~FLAG_ALERT_REVERSE;
//    } else if (gui_alert_report_Event & FLAG_ALERT_POWER_ON) {
//        //METER_WAIT_SEND_UP_ALERT_FLAG = 1;
//        gui_alert_report_Event &= ~FLAG_ALERT_POWER_ON;
//    } else if (gui_alert_report_Event & FLAG_ALERT_TIME_SET) {
//        log_print1(LL_ALL, "AT+REALTIMEALERT=%02x-%02x-%02x %02x:%02x:%02x,%02x",
//                   (rTime.Year),
//                   (rTime.Month),
//                   (rTime.Date),
//                   (rTime.Hours),
//                   (rTime.Minutes),
//                   (rTime.Seconds), 0x20);
//        gui_alert_report_Event &= ~FLAG_ALERT_TIME_SET;
//    }  else if (gui_alert_report_Event & FLAG_ALERT_BYPASS) {
//        log_print1(LL_ALL, "AT+REALTIMEALERT=%02x-%02x-%02x %02x:%02x:%02x,%02x",
//                   (rTime.Year),
//                   (rTime.Month),
//                   (rTime.Date),
//                   (rTime.Hours),
//                   (rTime.Minutes),
//                   (rTime.Seconds), 0x40);
//        gui_alert_report_Event &= ~FLAG_ALERT_BYPASS;
//    } else {
//        gui_alert_report_Event = 0; // 防止出错时,整个循环下面的处理永远被挂起
//    }
//}

/**********************************************************************
**函数原型:	void wdt_init(void)
**函数作用:	看门狗初始化
**入口参数:	无
**出口参数:	无
**备    注: 无
************************************************************************/
void wdt_init(void)
{
    WDT_Clear();
    WDT_SetPeriod(WDT_2_SECS);
    WDT_Enable();
}

/**********************************************************************
**函数原型:	void err_check(void)
**函数作用:	故障定时上报
**入口参数:	无
**出口参数:	无
**备    注: 无
************************************************************************/
void err_check(void)
{
    if (MainData.em_err.ul != MainData.energy_em_err.ERR[MainData.energy_em_err.ERR_num])
    {
        if (MainData.energy_em_err.ERR_num  >= 4)
        {
            MainData.energy_em_err.ERR_num = 0;
        }
        else
        {
            MainData.energy_em_err.ERR_num++;
        }

        MainData.energy_em_err.ERR[MainData.energy_em_err.ERR_num] = MainData.em_err.ul;
        memcpy(&MainData.energy_em_err.ERR_time[MainData.energy_em_err.ERR_num], &rTime, sizeof(rTime));
        DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_EM_ERR_REPORT); //写入epprom
    }
}

uint8_t bat3_vdd_down_flag = 0;
static mtimer_handle_t key_time;
static mtimer_handle_t uncap_time;
static mtimer_handle_t billing_time;
static mtimer_handle_t loadprofile_time;
uint8_t three_pha_em_init_state = 1;//计量初始化状态
uint32_t err_show_time = 0;

//创建定时器
void create_mtimer_init()
{

    //memset(&flash_MainData.loadprofile_number_of_items, 0, sizeof(flash_MainData.loadprofile_number_of_items));
    //FLASH_DataLayer_operation(flash_MAINDATA_WRITE,DATALAYER_OPERATION_loadprofile_number_of_items); //读出索引值
    //memset(&MainData.billing_index, 0, sizeof(MainData.billing_index));
    //DataLayer_operation(MAINDATA_WRITE,DATALAYER_OPERATION_billing_index);
    //MainData.billing_month = 0;
    //DataLayer_operation(MAINDATA_WRITE,DATALAYER_OPERATION_billing_month);
    /************************  定时器任务创建  *******************************/
    g_mtimer_info.creat(&key_time, key_scan, 10, 10);
    g_mtimer_info.creat(&uncap_time, uncap_scan, 100, 100);
    g_mtimer_info.creat(&billing_time, billing_process, 5000, 5000);//billing //30秒查询一次
}

/**********************************************************************
**函数原型:	void main(void)
**函数作用:	主函数
**入口参数:	无
**出口参数:	无
**备    注: 大循环
************************************************************************/
int main()
{
    /************************  硬件初始化  *******************************/
    uw_Delay_flash_data_storage_1ms = 3600000;
    time_update_storage_1ms = 3600000;
    flash_storage_current_index_1ms = 0;
    max_demand_screen_data_obtain_1ms = 0;
	  log_print1(LL_ALL,"SOFTWARE_VERSION : %s \r\n",SOFTWARE_VERSION);
    mcu_init(0);//正常初始化
    rtc_init();//RTC初始化
	at_server_init();// at初始化
	relay_state_init();
		
    if(Judge_VDCIN(3) == true && MainData.power_up_para_init_flag == 0x77) //有电，且EPPROM初始化值为0x00,未初始化
    {
        while(1)
        {
            dlms62056_para_power_on_init();//数据初始化
        }

    }
    else
    {
        create_mtimer_init();//创建定时器
	
        while (1)
        {
            Loopwork();

            if(MainData.power_up_para_init_flag == 0x88) //初始化成功,EPPROM值为0x88
            {
                WDT_Clear();

                QUIT_LOW_POWER_PROCESS();  //退出低功耗处理
                enter_low_power_proc();   // 进入低功耗模式
							 if (gui_alert_report_Event!=0x00){
										Alert_report_EventProc();
							 }
						
                menu_process(); //显示模块
                event_clear();  //事件清除
                WDT_Clear();
				
			
                if ( Judge_VDCIN(3) == true &&  SLEEP_STATUS == 0 && METER_TEMP_WAKE_UP_FLAG == 0)   // 有电 且 非睡眠模式 且 非临时唤醒
                {
					led_error();
                    ADC_collect(); 								  //电池采集
                    rtc_cal(1);											//RTC温度补偿
                    WDT_Clear();
                    meter_eeprom_other_data_init();	// 初始化其他eeprom数据
                    WDT_Clear();
                    menu_poweron_process();					//屏幕刷新流程-非低功耗流程
                    WDT_Clear();
                    his_energy_update();						// 历史energy流程

                    WDT_Clear();
                    datalayer_event_handler(); 			// 上电事件流程

                    WDT_Clear();
                    err_check();   									// 错误监控流程

                    WDT_Clear();
                    dtl645checkmeter_analysis();		// 645校表流程

                    WDT_Clear();
                    DLMS62056_PROCESS();						// IEC62056-21协议流程

                    WDT_Clear();
                    dlms62056_event_clear();				// 事件清除流程

                    WDT_Clear();
                    three_phase_para_init();				// 电表应用数据初始化流程

                    WDT_Clear();
                    time_update_storage();   				//时间备份流程
					
					
                    WDT_Clear();
					at_server_parse();				// 红外串口AT解析
					
					at_server_elcparse();			// 无线模组AT解析

                    if(three_pha_em_init_state == 0) // 三相电表计量初始化流程
                    {
                        WDT_Clear();
                        LCD_backlight();								//亮起背光流程
                        three_pha_em_init();  					//计量初始化流程
                        three_pha_em_init_state = 1;		//初始化完成标记
                    }

                     //loadprofile周期存储流程
                    if(EM_SPECIAL.changnei == 0)
                    {
                        //在厂外
                        if(uw_Delay_flash_data_storage_1ms == 0)
                        {
                            //到时间
                            if(flash_storage_current_index_1ms == 0)
                            {
                                //每3秒存储一条，防止卡住主流程
                                WDT_Clear();
                                loadprofile_data_storage(); //生成loadprofile
                                flash_storage_current_index_1ms = 3000; //重置3秒
                            }
                        }
                    }

                    if (three_phase_correct_flag == 1)
                    {
                        WDT_Clear();
                        three_pha_check(); //三相流程检测
                    }
                }
                else  //低功耗模式
                {
                    rtc_cal(0);						//RTC温度补偿

                    //低功耗屏幕处理
                    key_status_scan();//检测开盖按键状态

                    if(lcd_page_flag == 1) //上电直接进去
                    {
                        low_power_screen_page_init_add();//低功耗屏幕自增
                        lcd_page_flag = 0 ;
                    }
                }
            }
            else //数据未初始化成功
            {
                if(Judge_VDCIN(3) == true) //有电
                {
                    err_show_time++;
                    clear_measure_para_show(4);					//LCD显示初始化未成功

                    if(err_show_time > 100)
                    {
                        uint32_t temp = 0x00;
                        eeprom_read(EEPROM_TYPE - 3, (uint8_t *)&temp, 4);
                        if (temp == EEPROM_RESET)
                        {
                            // 参数初始化标志设置为0x77
                                MainData.power_up_para_init_flag = 0x77;
                                DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_power_up_para_init_flag);
                        }
                        NVIC_SystemReset();//重新启动
                    }

                }
                else
                {
                    QUIT_LOW_POWER_PROCESS();  //退出低功耗处理
                    enter_low_power_proc();   // 进入低功耗模式
                }
            }
        }

    }

}

/********************************************************************************************************
//Name: Loopwork
//Function:主循环while(1)中正常上电工作,有关时间的循环处理操作
//Input:    nothing
//Output:   nothing
//Note:
********************************************************************************************************/
void Loopwork(void)
{
    g_mtimer_info.loop(); // 定时任务的时间循环处理
    rtc_time_update();   //rtc更新

}

// 初始化其他eeprom的数据
void meter_eeprom_other_data_init(void)
{
    if (METER_EEPROM_OTHER_DATA_INIT_FLAG == 0 )
    {
        METER_EEPROM_OTHER_DATA_INIT_FLAG = 1;

        WDT_Clear();
        //初始化billing配置
        DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_Billing_configure);
        DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_end_of_billing);
        //初始化屏幕滚动设置
        DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_scroll_display_configure);
        WDT_Clear();
        //初始化菜单配置
        DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_manual_display_configure);
        WDT_Clear();
        //初始化loadprofile配置
        FLASH_DataLayer_operation(flash_MAINDATA_READ, DATALAYER_OPERATION_loadprofile_configure);
        WDT_Clear();
        //初始化loadprofile周期配置
        FLASH_DataLayer_operation(flash_MAINDATA_READ, DATALAYER_OPERATION_loadprofile_capture_period);
        load_profile_period = ((flash_MainData.loadprofile_capture_period.capture_period[4] & 0x7F - 0x30) * 1000)
                              + ((flash_MainData.loadprofile_capture_period.capture_period[5] & 0x7F - 0x30) * 100)
                              + ((flash_MainData.loadprofile_capture_period.capture_period[6] & 0x7F - 0x30) * 10)
                              + (flash_MainData.loadprofile_capture_period.capture_period[7] & 0x7F - 0x30);

        //load_profile_period = 5;//测试

        //验证初始化周期是否正确，不正确则恢复默认值
        if(load_profile_period != 5
                && load_profile_period != 10
                && load_profile_period != 15
                && load_profile_period != 20
                && load_profile_period != 25
                && load_profile_period != 30
                && load_profile_period != 1440)
        {
            load_profile_period = 60;
        }

        uw_Delay_flash_data_storage_1ms = 60000 * load_profile_period;//更新周期时间
        WDT_Clear();

        //读取loadprofile索引值初始化
        FLASH_DataLayer_operation(flash_MAINDATA_READ, DATALAYER_OPERATION_loadprofile_number_of_items);
        WDT_Clear();

//				if(lcd_page_flag == 1)  					// 需要刷新页面菜单
//				{
        scroll_screen_page_init_add(); //轮显屏幕自增
        WDT_Clear();
        manual_screen_page_init_add(); //（切屏）非轮显屏幕自增
        WDT_Clear();
        third_screen_page_init_add();  //固定屏幕
        WDT_Clear();
        four_screen_page_init_add();   //固定屏幕

        lcd_page_flag = 0 ;
//				}
    }
}

