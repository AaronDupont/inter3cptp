/**
 * @file    main.c
 * @author  Xiaye.
 * @version V1.0.0
 * @date    2025-04-01
 * @brief   Main program .
 ******************************************************************************/
#include "main.h"

volatile uint16_t gui_system_Event = 0;		 		// 系统事件标记变量
volatile uint16_t gui_timer_Event = 0;		 		// 时间事件标记变量
volatile uint16_t gui_op_Event = 0;			 		// 相关操作的事件变量
volatile uint16_t gui_delay_handle_Event = 0;		// 延迟等待处理的事件变量
volatile uint16_t gui_key_Event = 0;		 		// 按键事件变量
volatile uint32_t gui_lcd_Event = 0;		 		// lcd屏幕事件变量
volatile uint32_t gui_err_Event = 0;				// 内部故障事件
volatile uint32_t gui_abuse_Event = 0;				// 篡改事件

volatile uint32_t gui_read_ee_flash_Event = 0;		// 读取持久化数据事件

volatile uint32_t gui_data_save_Event = 0;			// 数据存储事件
volatile uint32_t gui_write_ee_flash_Event = 0;   	// 日志数据存储事件

mtimer_handle_t lcd_bat_icon_handler; // lcd 图标闪烁处理结构体
mtimer_handle_t key_time; // key处理结构体
mtimer_handle_t uncap_time; // key处理结构体
mtimer_handle_t matrixkey_time; // 键盘处理结构体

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
    WDT_SetPeriod(WDT_4_SECS);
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
}

/**********************************************************************
**函数原型:	void SysEventProc(void)
**函数作用:	系统事件处理
**入口参数:	无
**出口参数:	无
**备    注: 无
************************************************************************/
void SysEventProc(void)
{
    // 读取计量数据事件
    if (gui_system_Event & FLAG_ET_READRMS)
    {
        if (METER_RUNNING_STATUS == 0)
        {
            // 读完数据, 结算电能后再清除标志位
            if (Three_phase_em_data_read() == measure_completed)
            {
                // 更新计量模块数据
                Common_EM_Read();
                gui_system_Event &= ~FLAG_ET_READRMS;
            }
        }
        else
        {
            gui_system_Event &= ~FLAG_ET_READRMS;
        }
    }

    // 掉电事件
    if (gui_system_Event & FLAG_ET_POWERDOWN)
    {
        enter_low_power_proc(); // 掉电处理函数(低功耗处理)
        gui_system_Event &= ~FLAG_ET_POWERDOWN;
    }

    // 上电事件
    else if (gui_system_Event & FLAG_ET_POWERUP)
    {
        power_up_handler(); // 上电处理函数
        gui_system_Event &= ~FLAG_ET_POWERUP;
    }

    // 检测checksum
    else if (gui_system_Event & FLAG_ET_CHECKSUM)
    {

        gui_system_Event &= ~FLAG_ET_CHECKSUM;
    }

    //rtc校时
    else if (gui_system_Event & FLAG_ET_LP_RTCCAL)
    {

        gui_system_Event &= ~FLAG_ET_LP_RTCCAL;
    }

    // IAP
    else if( gui_system_Event & FLAG_ET_IAP_JUMP  )
    {
		uint32_t flag[2] = {UPGRADE_MAGIC_NUM, 0x55555555};
		FLASH_SectorErase(UPGRADE_FLAG_ADDR);  // 擦除标志扇区
		FLASH_ProgramWord(UPGRADE_FLAG_ADDR, &flag[0] , 1);
		FLASH_ProgramWord(UPGRADE_FLAG_ADDR + 4, &flag[1] , 1);
        gui_system_Event &= ~FLAG_ET_IAP_JUMP;
        NVIC_SystemReset();// 复位
    }

    // 防止出错时,整个循环下面的处理永远被挂起
    else
    {
        gui_system_Event = 0;
    }




}

/**********************************************************************
**函数原型:	void SysE2_Datasave_EventProc(void)
**函数作用:	E2 数据保存事件处理
**入口参数:	无
**出口参数:	无
**备    注: 无
************************************************************************/
void SysE2_Datasave_EventProc(void)
{
    // 220V上电的状态下才做E2存储的操作
    if (METER_IIC_INIT_FLAG == 1)
    {
        // 电池欠压事件
        if (gui_write_ee_flash_Event & FLAG_WRITE_EE_BATLOW_EVENT)
        {
            log_print(LL_ALL, "FLAG_WRITE_EE_BATLOW_EVENT");
            loadprofile_updateEventState(GURUX_EVENT_CODES_BAT_LOW, &loadpf_bat_low_event);
            gui_write_ee_flash_Event &= ~FLAG_WRITE_EE_BATLOW_EVENT;
        }
        // 掉电事件
        else if (gui_write_ee_flash_Event & FLAG_WRITE_EE_POWER_DOWN_EVENT)
        {
            log_print(LL_ALL, "FLAG_WRITE_EE_POWER_DOWN_EVENT");
            loadprofile_updateEventState(GURUX_EVENT_CODES_POWER_DOWN, &loadpf_power_down_event);
            gui_write_ee_flash_Event &= ~FLAG_WRITE_EE_POWER_DOWN_EVENT;
        }
        // 上电事件
        else if (gui_write_ee_flash_Event & FLAG_WRITE_EE_POWER_UP_EVENT)
        {
            log_print(LL_ALL, "FLAG_WRITE_EE_POWER_UP_EVENT");
            loadprofile_updateEventState(GURUX_EVENT_CODES_POWER_UP, &loadpf_power_up_event);
            gui_write_ee_flash_Event &= ~FLAG_WRITE_EE_POWER_UP_EVENT;
        }
        // 磁检测事件
        else if (gui_write_ee_flash_Event & FLAG_WRITE_EE_MAGNETIC_EVENT)
        {
            log_print(LL_ALL, "FLAG_WRITE_EE_MAGNETIC_EVENT");
            loadprofile_updateEventState(GURUX_EVENT_CODES_MAGNETIC, &loadpf_magnetic_event);
            gui_write_ee_flash_Event &= ~FLAG_WRITE_EE_MAGNETIC_EVENT;
        }
        // 上盖开盖
        else if (event_record.log_register_T.type_T.mcover_open == 1)
        {
            log_print(LL_ALL, "GURUX_EVENT_CODES_UP_COVER_OPEN");
            loadprofile_updateEventState(GURUX_EVENT_CODES_UP_COVER_OPEN, &loadpf_upcover_open_event);
        }
        // 上盖关盖
        else if (event_record.log_register_T.type_T.mcover_close == 1)
        {
            log_print(LL_ALL, "GURUX_EVENT_CODES_UP_COVER_CLOSE");
            loadprofile_updateEventState(GURUX_EVENT_CODES_UP_COVER_CLOSE, &loadpf_upcover_close_event);
        }
        // 下盖开盖
        else if (event_record.log_register_T.type_T.tcover_open == 1)
        {
            log_print(LL_ALL, "GURUX_EVENT_CODES_TERMINAL_COVER_OPEN");
            loadprofile_updateEventState(GURUX_EVENT_CODES_TERMINAL_COVER_OPEN, &loadpf_termcover_open_event);
        }
        // 下盖关盖
        else if (event_record.log_register_T.type_T.tcover_close == 1)
        {
            log_print(LL_ALL, "GURUX_EVENT_CODES_TERMINAL_COVER_CLOSE");
            loadprofile_updateEventState(GURUX_EVENT_CODES_TERMINAL_COVER_CLOSE, &loadpf_termcover_close_event);
        }
        // 通讯盖开盖
        else if (event_record.log_register_T.type_T.ccover_open == 1)
        {
            log_print(LL_ALL, "GURUX_EVENT_CODES_COMMUNICATE_COVER_OPEN");
            loadprofile_updateEventState(GURUX_EVENT_CODES_COMMUNICATE_COVER_OPEN, &loadpf_commcover_open_event);
        }
        // 通讯盖关盖
        else if (event_record.log_register_T.type_T.ccover_close == 1)
        {
            log_print(LL_ALL, "GURUX_EVENT_CODES_COMMUNICATE_COVER_CLOSE");
            loadprofile_updateEventState(GURUX_EVENT_CODES_COMMUNICATE_COVER_CLOSE, &loadpf_commcover_close_event);
        }
        // 旁路事件
        else if (gui_write_ee_flash_Event & FLAG_WRITE_EE_BYPASS_EVENT)
        {
            log_print(LL_ALL, "GURUX_EVENT_CODES_BYPASS");
            loadprofile_updateEventState(GURUX_EVENT_CODES_BYPASS, &loadpf_bypass_event);
        }
		// 刷卡事件
		else if (gui_write_ee_flash_Event & FLAG_WRITE_EE_IC_READ_EVENT)
		{ 
			log_print(LL_ALL, "GURUX_EVENT_CODES_IC");
			loadprofile_updateEventState(GURUX_EVENT_CODES_IC, &loadpf_ic_event);
			gui_write_ee_flash_Event &= ~FLAG_WRITE_EE_IC_READ_EVENT;
		}
		// 过载事件
		else if (gui_write_ee_flash_Event & FLAG_WRITE_EE_OVERPOWER_EVENT)
		{
			log_print(LL_ALL, "GURUX_EVENT_CODES_OVERPOWER");
			loadprofile_updateEventState(GURUX_EVENT_CODES_OVERPOWER, &loadpf_overpower_event);
			gui_write_ee_flash_Event &= ~FLAG_WRITE_EE_OVERPOWER_EVENT;
		}
		// 过流
		else if (gui_write_ee_flash_Event & FLAG_WRITE_EE_OVERCURRENT_EVENT)
		{
			log_print(LL_ALL, "GURUX_EVENT_CODES_OVERCURRENT");
			loadprofile_updateEventState(GURUX_EVENT_CODES_OVERCURRENT, &loadpf_overcurrent_event);
			gui_write_ee_flash_Event &= ~FLAG_WRITE_EE_OVERCURRENT_EVENT;			
		}
		// 过压
		else if (gui_write_ee_flash_Event & FLAG_WRITE_EE_OVERVOLT_EVENT)
		{
			log_print(LL_ALL, "GURUX_EVENT_CODES_OVERVOLT");
			loadprofile_updateEventState(GURUX_EVENT_CODES_OVERVOLT, &loadpf_overvolt_event);
			gui_write_ee_flash_Event &= ~FLAG_WRITE_EE_OVERVOLT_EVENT;			
		}
		// 欠压
		else if (gui_write_ee_flash_Event & FLAG_WRITE_EE_LOWVOLT_EVENT)
		{
			log_print(LL_ALL, "GURUX_EVENT_CODES_LOWVOLT");
			loadprofile_updateEventState(GURUX_EVENT_CODES_LOWVOLT, &loadpf_lowvolt_event);
			gui_write_ee_flash_Event &= ~FLAG_WRITE_EE_LOWVOLT_EVENT;			
		}
		// 反向电流
		else if (gui_write_ee_flash_Event & FLAG_WRITE_EE_REVERSE_EVENT)
		{
			log_print(LL_ALL, "GURUX_EVENT_CODES_REVERSE");
			loadprofile_updateEventState(GURUX_EVENT_CODES_REVERSE, &loadpf_reverse_event);
			gui_write_ee_flash_Event &= ~FLAG_WRITE_EE_REVERSE_EVENT;			
		}
		// 缺相
		else if (gui_write_ee_flash_Event & FLAG_WRITE_EE_MISSPHASE_EVENT)
		{
			log_print(LL_ALL, "GURUX_EVENT_CODES_MISSPHASE");
			loadprofile_updateEventState(GURUX_EVENT_CODES_MISSPHASE, &loadpf_missphase_event);
			gui_write_ee_flash_Event &= ~FLAG_WRITE_EE_MISSPHASE_EVENT;			
		}
		// 错误相位连接
		else if (gui_write_ee_flash_Event & FLAG_WRITE_EE_ERRPHASE_EVENT)
		{
			log_print(LL_ALL, "GURUX_EVENT_CODES_ERRPHASE");
			loadprofile_updateEventState(GURUX_EVENT_CODES_ERRPHASE, &loadpf_errphase_event);
			gui_write_ee_flash_Event &= ~FLAG_WRITE_EE_ERRPHASE_EVENT;			
		}
		// 高温
		else if (gui_write_ee_flash_Event & FLAG_WRITE_EE_HIGHTEMP_EVENT)
		{
			log_print(LL_ALL, "GURUX_EVENT_CODES_HIGHTEMP");
			loadprofile_updateEventState(GURUX_EVENT_CODES_HIGHTEMP, &loadpf_hightemp_event);
			gui_write_ee_flash_Event &= ~FLAG_WRITE_EE_HIGHTEMP_EVENT;			
		}
		// 低温
		else if (gui_write_ee_flash_Event & FLAG_WRITE_EE_LOWTEMP_EVENT)
		{
			log_print(LL_ALL, "GURUX_EVENT_CODES_LOWTEMP");
			loadprofile_updateEventState(GURUX_EVENT_CODES_LOWTEMP, &loadpf_lowtemp_event);
			gui_write_ee_flash_Event &= ~FLAG_WRITE_EE_LOWTEMP_EVENT;			
		}
		// 掉零线
		else if (gui_write_ee_flash_Event & FLAG_WRITE_EE_NEUTRALERR_EVENT)
		{
			log_print(LL_ALL, "GURUX_EVENT_CODES_NEUTRALERR");
			loadprofile_updateEventState(GURUX_EVENT_CODES_NEUTRALERR, &loadpf_neutralerr_event);
			gui_write_ee_flash_Event &= ~FLAG_WRITE_EE_NEUTRALERR_EVENT;			
		}
		
    }
}



/**********************************************************************
**函数原型:	void TimeEventProc(void)
**函数作用:	时间触发事件处理
**入口参数:	无
**出口参数:	无
**备    注: 无
************************************************************************/
void TimeEventProc(void)
{
    if (gui_timer_Event & FLAG_ETTIM_SEC1S)   // systick 产生的 标志  1秒一次
    {		
        rtc_cal(); // 校时
        ADC_collect(); 		// 电池采集处理
		temp_measurement();	// 温度检测
        mag_detection_process(); // 磁场检测
		rtc_time_update();   //rtc更新
        dlms_rate_str_change(); // 费率切换
        Three_phase_abnormal_check();	// 电路异常检测
        Three_phase_energy_accumulate(); // 脉冲采集和电能结算
        gui_timer_Event &= ~FLAG_ETTIM_SEC1S;
    }

    // 时间备份储存
    if (gui_timer_Event & FLAG_ETTIM_SAVERTCTIME)
    {
        time_update_storage();
        gui_timer_Event &= ~FLAG_ETTIM_SAVERTCTIME;
    }

    // 每月月度历史数据存储
    else if (gui_timer_Event & FLAG_ETTIM_HIS_DATA_SAVE)
    {
        log_print(LL_ALL, "hisloadprofiletime");
        loadprofile_hisdata_generate();
        gui_timer_Event &= ~FLAG_ETTIM_HIS_DATA_SAVE;
    }
    // 最大需量数据存储
    else if (gui_timer_Event & FLAG_ETTIM_MD_DATA_SAVE)
    {
        log_print(LL_ALL, "maxdemandtime");
        max_demand_data_record();
        gui_timer_Event &= ~FLAG_ETTIM_MD_DATA_SAVE;
        log_print(LL_ALL, "uw_max_demand_1ms:%d", uw_max_demand_1ms);
        log_print(LL_ALL, "Flag:%X", gui_timer_Event);
    }
    // 历史做功和月度做功存储
    else if (gui_timer_Event & FLAG_ETTIM_ENERGY_DATA_SAVE)
    {
        log_print(LL_ALL, "energystoragetime");
        // 有功
        eeprom_stroage_process(Operation_Write, User_Act_Energy, (uint8_t*)&EM_Read_Module.Energy_Active, sizeof(EM_Read_Module.Energy_Active));
        // 无功
        eeprom_stroage_process(Operation_Write, User_React_Energy, (uint8_t*)&EM_Read_Module.Energy_Reactive, sizeof(EM_Read_Module.Energy_Reactive));
        gui_timer_Event &= ~FLAG_ETTIM_ENERGY_DATA_SAVE;
    }
	// loadprofile 存储
    else if (gui_timer_Event &  FLAG_ETTIM_LOADPROFILE)
    {
        log_print(LL_ALL, "loadprofiletime");
        // 生成一条loadprofile 周期数据
        loadprofile_generate();
        gui_timer_Event &= ~FLAG_ETTIM_LOADPROFILE;
    }
}

/**********************************************************************
**函数原型:	void OperationEventProc(void)
**函数作用:	操作事件处理
**入口参数:	无
**出口参数:	无
**备    注: 无
************************************************************************/
void OperationEventProc(void)
{
    // 处理校表操作
    if (gui_op_Event & FLAG_OP_CHECK_METER)
    {
        dtl645checkmeter_analysis();
        gui_op_Event &= ~FLAG_OP_CHECK_METER;
    }
    //计量初始化
    else if (gui_op_Event & FLAG_OP_EM_INIT)
    {
        Three_phase_em_init();
        gui_op_Event &= ~FLAG_OP_EM_INIT; // 清除计量初始化标记
    }
    // 过载跳闸事件
    else if (gui_op_Event & FLAG_OP_OVERLOAD_TRIP)
    {
        gui_op_Event &= ~FLAG_OP_OVERLOAD_TRIP;
    }
}

/**********************************************************************
**函数原型:	void Delay_handle_Event_Proc(void)
**函数作用:	延时处理事件处理
**入口参数:	无
**出口参数:	无
**备    注: 无
************************************************************************/
void Delay_handle_Event_Proc(void)
{
    uint8_t mask  = 0;

    for (int8_t bit = 0; bit <= 15; bit++)
    {
        mask = (1 << bit);

        if (gui_delay_handle_Event & mask)
        {
            switch (gui_delay_handle_Event & mask)
            {
                // uart重新初始化
                case FLAG_DELAY_UART_REINIT:
                    Reinit_usart_Event_Proc();
                    break;

                // 蜂鸣器响
                case FLAG_DELAY_BEEP_Buzzer:
                    Buzzer_Beep_handler();
                    break;

//                // 继电器恢复
//                case FLAG_DELAY_RELAY_ON:
//                    relay_recover_handler();
//                    break;
//                    // ... 扩展其他事件
            }
        }
    }
}

/**********************************************************************
**函数原型:	void meter_err_event_handler(void)
**函数作用:	电表故障事件处理
**入口参数:	无
**出口参数:	无
**备    注: 无
************************************************************************/
void meter_err_event_proc(void)
{
    if (gui_err_Event & FLAG_ERR_FLASH)   // flash损坏
    {
        gui_err_Event &= ~FLAG_ERR_FLASH;

    }
    else if (gui_err_Event & FLAG_ERR_RAM)    // ram错误
    {
        gui_err_Event &= ~FLAG_ERR_RAM;

    }
    else if (gui_err_Event & FLAG_ERR_RTC_LOSS)     // 时钟丢失
    {
        gui_err_Event &= ~FLAG_ERR_RTC_LOSS;

    }
    else if (gui_err_Event & FLAG_ERR_BATLOW)    // 电池欠压事件
    {
        gui_err_Event &= ~FLAG_ERR_BATLOW;		// 电池欠压标记事件取消
    }
    else if (gui_err_Event & FLAG_ERR_MCU)    // mcu异常
    {
        gui_err_Event &= ~FLAG_ERR_MCU;

    }
    else if (gui_err_Event & FLAG_ERR_ADC)    // adc异常事件
    {
        gui_err_Event &= ~FLAG_ERR_ADC;

    }
    else if (gui_err_Event & FLAG_ERR_SUPERCAP)    // 超级电容异常事件
    {
        gui_err_Event &= ~FLAG_ERR_SUPERCAP;

    }
    else if (gui_err_Event & FLAG_ERR_RELAY)    // 继电器开关异常事件
    {
        gui_err_Event &= ~FLAG_ERR_RELAY;

    }
}

// 篡改事件处理
void abuse_event_proc(void)
{
    if (gui_abuse_Event & FLAG_ABUSE_MCOVER_OPEN)   // 表上盖开盖
    {
        gui_abuse_Event &= ~FLAG_ABUSE_MCOVER_OPEN;

    }
    else if (gui_abuse_Event & FLAG_ABUSE_TCOVER_OPEN_UNDER_VOLT)    // 带电开尾盖
    {
        gui_abuse_Event &= ~FLAG_ABUSE_TCOVER_OPEN_UNDER_VOLT;

    }
    else if (gui_abuse_Event & FLAG_ABUSE_TCOVER_OPEN_NO_VOLT)    // 掉电开尾盖
    {
        gui_abuse_Event &= ~FLAG_ABUSE_TCOVER_OPEN_NO_VOLT;

    }
    else if (gui_abuse_Event & FLAG_ABUSE_REVERSE_POWER)     //反向电流
    {
        gui_abuse_Event &= ~FLAG_ABUSE_REVERSE_POWER;
    }
    else if (gui_abuse_Event & FLAG_ABUSE_MAGNETIC)     //磁检测
    {
        gui_abuse_Event &= ~FLAG_ABUSE_MAGNETIC;

    }
    else if (gui_abuse_Event & FLAG_ABUSE_INSCEK)     // 两路电流差
    {
        gui_abuse_Event &= ~FLAG_ABUSE_INSCEK;
    }
    else if (gui_abuse_Event & FLAG_ABUSE_GNDCEK)     // b路反向电流差
    {
        gui_abuse_Event &= ~FLAG_ABUSE_GNDCEK;

    }
    else if (gui_abuse_Event & FLAG_ABUSE_NBTL_M6)     // b路电流超2a
    {
        gui_abuse_Event &= ~FLAG_ABUSE_NBTL_M6;
    }
}




/**********************************************************************
**函数原型:	void Read_EE_FLASH_DATA_EventProc(void)
**函数作用:	读取持久化数据事件处理
**入口参数:	无
**出口参数:	无
**备    注: 无
************************************************************************/
void Read_EE_FLASH_DATA_EventProc(void)
{
	if (gui_data_save_Event & FLAG_DATA_SAVE_PREPAY)
	{
		
		gui_data_save_Event &= ~FLAG_DATA_SAVE_PREPAY;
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

    if (METER_DLMS_SET_TIME_FLAG && METER_DLMS_SET_TIMEZONE_FLAG)
    {
        METER_DLMS_SET_TIMEZONE_FLAG = 0;
        METER_DLMS_SET_TIME_FLAG = 0;
        gui_timer_Event |= FLAG_ETTIM_SAVERTCTIME;
        gui_write_ee_flash_Event |= FLAG_WRITE_EE_RTCTIMEUPDATE_EVENT;
        ALARM_CLK_LOSS_FLAG = 0;
        //			relay_on();
    }
}

/*****************************************************************************************************
//Name: Init_Var
//Function: RAM初始化
//Input:    nothing
//Output:   nothing
//Note:
*****************************************************************************************************/
void Init_Var(void)
{
    gui_system_Event = 0;							// 系统事件
    gui_timer_Event = 0;			 				// 时间事件
    gui_op_Event |= FLAG_OP_EM_INIT; 				// 操作事件, 上电初始化计量
    gui_delay_handle_Event = 0;		 				// 按键事件
    gui_key_Event = 0; 								// 按键无操作
    gui_lcd_Event |= FLAG_LCD_FIRST_DISP;			// 第一次上电LCD处理标志
    uw_loadprofile_1ms = MainData.meter_period.loadprofile_interval_minute * 60000; // 负荷曲线更新周期时间
    uw_max_demand_1ms = em_period_data.md_interval_minute * 60 * 1000;	// 最大需量更新时间
    time_update_storage_1ms = 3600000; 				// 时间更新存储6小时一次
    METER_EM_NORMAL_FLAG = 0;						// 计量正常运行的标志位
    Menu_Index = LCD_LIST1_ACTIVE_ENERGY_TOTAL;		// 切屏页面恢复到第一页
    common_menu_display->index = 0;					// 轮显页面恢复到第一页
    METER_INIT_STATUS = 1; 							// 电表重新220V上电的标志更新
}





// 错误或者异常状态恢复时候的关闭异常灯, 关闭蜂鸣器
void err_abuse_staus_recover(void)
{
    if (uw_Delay_beep_1ms == 0)
    {
        BEEP(0);    // 防止蜂鸣器定时关闭的操作异常
    }

    LED_YCZS(0); // 熄灭异常指示灯
}



uint32_t SerialKeyPressed(uint8_t *key)
{
    if (UART2->STATE & UART_STATE_RXFULL)
    {
        *key = (uint8_t)UART2->DATA;
        return 1;
    }
    else
    {
        return 0;
    }
}

// 软件定时器任务创建
void g_mtimer_info_task_create(void)
{
    g_mtimer_info.creat(&key_time, key_scan, 10, 10);
    g_mtimer_info.creat(&uncap_time, uncap_scan, 100, 100);
	
	g_mtimer_info.creat(&matrixkey_time, MatrixKey_button_release, 20,
				20); // 处理按键松开后的状态处理, 重新进入按键中断



}

// 上电只执行一次的初始化流程
void first_init_process(void)
{
    memset(&event_record, 0, sizeof(event_record));
    rtc_init();
    g_mtimer_info_task_create(); // 软件定时器任务创建
    custom_menu_init_process();	// 自定义菜单初始化
	uw_max_demand_1ms = MainData.meter_period.maxdemand_interval_minute * 60 * 1000;	// 最大需量事件		15min
	uw_loadprofile_1ms = MainData.meter_period.loadprofile_interval_minute * 60 * 1000; // loadprofile时间	1小时
}


IapFun JumpToIap;
/**********************************************************************
**函数原型:	void main(void)
**函数作用:	主函数
**入口参数:	无
**出口参数:	无
**备    注: 大循环
************************************************************************/
int main()
{
    uint32_t val;
	Meter_STS_Info.Tamper_Config.tamper_event = 0;
    /************************  硬件初始化  *******************************/
    ANA_Config();
    WDT_Clear();

    mcu_init(0); // 正常初始化 
	
    // 初始化流程
    first_init_process();

    val = __get_MSP();
    log_print(LL_ALL, "msp 0x%x\r\n", (unsigned int)val);
    log_print(LL_ALL, "Enter App test.\r\n");
	
	
	
    while (1)
    {
        WDT_Clear();
        Loopwork();
        power_down_detection();		// 掉电电条件判断
        QUIT_LOW_POWER_PROCESS(); 	// 低功耗退出函数
        menu_poweron_process();		// 上电场景的menu显示
		
        // 正常上电
        if ((METER_BAT_INIT_FLAG != 1) && (Judge_VDCIN(3) == 1) &&  METER_SLEEP_STATUS == 0
                && METER_TEMP_WAKE_UP_FLAG == 0)
        {
            systick_time_handler();	 // systick时间处理
            my_dlms_perform();		// DLMS协议解析
            his_data_save_time_judge(); // 历史loadprofile储存判断
            at_server_parse();	// AT解析
			meter_sts_handle_work();// STS处理流程	

            // 篡改事件发生
            if (gui_abuse_Event != 0x00)
            {
            }

            // 内部错误事件发生
            if (gui_err_Event != 0x00)
            {
            }

            //读取flash或者eeprom数据处理
            if (gui_read_ee_flash_Event != 0x00)
            {
            }

            //持久化数据存储处理(日志事件存储)
            if (gui_write_ee_flash_Event != 0x00 || event_record.log_register_T.logtype != 0)
            {
                SysE2_Datasave_EventProc();
            }

        }

        /****************    事件处理    *****************/
        // 发生定时处理的事件
        // 并且在220v的运行状态下
        if (gui_timer_Event != 0x00)
        {
            TimeEventProc(); // 时间事件
        }

        // 操作事件处理
        if (gui_op_Event != 0x00)
        {
            OperationEventProc();
        }

		// 发生系统事件
        if (gui_system_Event != 0x00)
        {
            SysEventProc(); // 系统事件处理
        }

        // 日志事件的记录(主要为低功耗状态下对日志的记录缓存)
        if (gui_write_ee_flash_Event != 0x00)
        {
            // 开关盖事件的事件记录处理
            cache_event_storage();
        }

        if (gui_lcd_Event != 0x00)
        {
            // 屏幕事件处理
            lcd_event_proc();
        }

        // 按键事件处理
        if (gui_key_Event != 0x00)
        {
            key_process();
        }

        if (gui_delay_handle_Event != 0x00)
        {
            // 延时事件处理
            Delay_handle_Event_Proc();
        }


    }

}

