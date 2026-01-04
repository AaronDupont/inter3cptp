/*****************************************************************************************************
****公司名称：■无锡中仪智能科技有限公司
****文件名称：■sleep.c
****摘    要：■睡眠模块
******************************************************************************************************/
#include "main.h"
uint8_t vdcin_weekup_flag = 0, upcall_weekup_flag = 0, lcd_weekup_flag = 0;

uint32_t  last_power_down_ts; // 保存上次掉电的时间


/**********************************************************************
**函数原型:	void CLOSE_ALL_GPIO(void)
**函数作用:	关闭所有io口
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void CLOSE_ALL_GPIO(void)
{
    GPIO_InitType GPIO_InitStruct;
    /*------------------ Forbidden all GPIOs ------------------*/
    GPIO_InitStruct.GPIO_Mode = GPIO_MODE_FORBIDDEN;
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_All;
    GPIOA_Init(GPIOA, &GPIO_InitStruct);
    GPIOBToF_Init(GPIOB, &GPIO_InitStruct);
    GPIOBToF_Init(GPIOC, &GPIO_InitStruct);
    GPIOBToF_Init(GPIOD, &GPIO_InitStruct);
    GPIOBToF_Init(GPIOE, &GPIO_InitStruct);
    GPIOBToF_Init(GPIOF, &GPIO_InitStruct);
}

/**********************************************************************
**函数原型:	void ENTER_LOW_POWER(void)
**函数作用:	进入低功耗
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void ENTER_LOW_POWER(void)
{
    //    clock_PLLL_800K(); // 设置低频时钟
    //    systick_init(1); // 设置systick
    //
    PMU_LowPWRTypeDef LowPower_InitStruct;
    /* Disable WDT */
    WDT_Disable();
    ANA->REG4 |= 0x01;   // 必须设置为0x01
    ANA->REGA |= (0x06); // VDD3在睡眠时候不要掉电，否则会发生浅睡眠唤醒后会复位的问题
    PMU->CONTROL = 0;    // 选择32K XTAL
    PMU->STS = 0xFFFFFFFF;
    GPIOA->IOAWKUEN = 0;
    GPIOA->IOAINTSTS = 0xFFFFFFFF;
    CLOSE_ALL_GPIO();
    /*********************PMU A口中断源开启****************************/
    PMU_SleepWKUSRCConfig_IOA(KEY1_PAGE_UP_PIN, IOA_EDGEBOTH, 1);
    PMU_SleepWKUSRCConfig_IOA(COVER1_COMM_PIN, IOA_EDGEBOTH, 1);
    PMU_SleepWKUSRCConfig_IOA(COVER2_UP_PIN, IOA_EDGEBOTH, 1);
    PMU_SleepWKUSRCConfig_IOA(COVER3_DOWN_PIN, IOA_EDGEBOTH, 1);
    // 中断源标志位清除
    PMU_ClearIOAINTStatus(KEY1_PAGE_UP_PIN);
    PMU_ClearIOAINTStatus(COVER1_COMM_PIN);
    PMU_ClearIOAINTStatus(COVER2_UP_PIN);
    PMU_ClearIOAINTStatus(COVER3_DOWN_PIN);
    CORTEX_NVIC_EnableIRQ(PMU_IRQn); // 打开按键唤醒中断
    /***********************  VDCIN中断  **************************/
    ANA_INTConfig(ANA_INT_VDCINDROP, ENABLE); // 使能vdcin中断
    PMU_PWRDEBSel(3);                         // 使能vdcin4个周期消抖
    VCDIN_INIT();
    ANA_ClearINTStatus(ANA_INT_VDCINDROP); // 清除上电唤醒中断标志位
    CORTEX_NVIC_EnableIRQ(ANA_IRQn);       // 打开上电唤醒中断
    RTC_WKUHoursConfig(2); //  设置2小时的rtc中断, 用于rtc校时
    PMU_SleepWKUSRCConfig_RTC(PMU_RTCEVT_WKUHOUR, 0);
    /*------------------ Low power configuration ------------------*/
    LowPower_InitStruct.AHBPeriphralDisable = PMU_AHB_ALL;
    LowPower_InitStruct.APBPeriphralDisable = PMU_APB_ALL;
    LowPower_InitStruct.BGPPower = PMU_BGPPWR_OFF;
    LowPower_InitStruct.CMP1Power = PMU_CMP1PWR_OFF;
    LowPower_InitStruct.CMP2Power = PMU_CMP2PWR_OFF;
    LowPower_InitStruct.LCDPower = PMU_LCDPWER_ON;
    LowPower_InitStruct.AVCCPower = PMU_AVCCPWR_OFF;
    LowPower_InitStruct.TADCPower = PMU_TADCPWR_OFF;
    LowPower_InitStruct.VDCINDetector = PMU_VDCINDET_ENABLE;
    LowPower_InitStruct.VDDDetector = PMU_VDDDET_OFF;
    PMU_EnterSleep_LowPower(&LowPower_InitStruct);
    METER_IIC_INIT_FLAG = 0; 		 // iic初始化状态置0
    METER_EM_NORMAL_FLAG = 0;	   // 计量状态置位0
    METER_SLEEP_STATUS = 1;      // 变更低功耗状态为睡眠
    METER_TEMP_WAKE_UP_FLAG = 0; // 临时唤醒状态取消
	METER_RUNNING_STATUS = 1;
}

/**********************************************************************
**函数原型:	void QUIT_LOW_POWER_PROCESS(void)
**函数作用:	低功耗唤醒处理
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void QUIT_LOW_POWER_PROCESS(void)
{
	// 开盖唤醒
    if (upcall_weekup_flag)
    {
        upcall_weekup_flag = 0;
        mcu_init(1);
        METER_SLEEP_STATUS = 0;
        METER_TEMP_WAKE_UP_FLAG = 1;
		LCD_Clean();
		Down_Character_Reload_down("-sleep-");
		LCD_DISPLAY();
        uw_sleep_wait_1ms = 5000;
    }
	
	// 屏幕唤醒
    if (lcd_weekup_flag)
    {
		uw_sleep_wait_1ms = 5000;
        lcd_weekup_flag = 0;
        mcu_init(1);
        METER_SLEEP_STATUS = 0;
        METER_TEMP_WAKE_UP_FLAG = 1;
		lowpower_menu_display->index = 0;
    }

    if ((METER_SLEEP_STATUS == 1 || METER_TEMP_WAKE_UP_FLAG == 1) && (PMU_GetVDCINDropStatus() == 0))
    {
        // 低功耗 或者 临时唤醒状态
        if(  (gui_system_Event & FLAG_ET_POWERUP ) == 0 )
        {
            gui_system_Event |= FLAG_ET_POWERUP;
        }
    }
}

/**********************************************************************
**函数原型:	void power_down_detection(void)
**函数作用:	掉电检测
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void power_down_detection(void)
{
    static int32_t drop_count = 0;

    if (PMU_GetVDCINDropStatus() && (uw_sleep_wait_1ms == 0) && (METER_SLEEP_STATUS == 0))
    {

        if (METER_BAT_INIT_FLAG)  //电池上电之后直接低功耗
        {
            ENTER_LOW_POWER();
            return;
        }

        // 当处于掉电情况 且 到达睡眠时间 且 睡眠状态位0
        drop_count++; // 开始计数
    }
    else
    {
        drop_count = 0;
    }

    if (drop_count > 1 &&  (gui_system_Event & FLAG_ET_POWERDOWN) == 0  )
    {
        gui_system_Event |= FLAG_ET_POWERDOWN; // 掉电事件
        drop_count = 0;
    }
}

/**********************************************************************
**函数原型:	void  enter_LOW_POWER_PROC(void)
**函数作用:	低功耗入口函数
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/

void enter_low_power_proc(void)
{
	//	log_print(LL_ALL, "goto sleep");
	
    // 到了低功耗允许进入时间  且 处于低电压状态, 进入低功耗
	if (!Judge_VDCIN(10) && (uw_sleep_wait_1ms == 0) && (METER_SLEEP_STATUS == 0)) 
	{
		if (METER_SLEEP_STATUS == 0)
		{
			LCD_BL(0);					// 关闭背光
			LED_DYZS(0);				// 关闭电源指示灯
			LCD_Clean();
			Down_Character_Reload_down("-sleep-");
			LCD_DISPLAY();

			// 保存当前时间戳, 等待下次上电存储时间
			gxtime tmp_gt = clock1.time;
			time_addMinutes(&tmp_gt, clock1.timeZone);
			last_power_down_ts = time_toUnixTime2(&tmp_gt);
			gui_write_ee_flash_Event |=  FLAG_WRITE_EE_POWER_DOWN_EVENT; // 掉电事件
			
			ENTER_LOW_POWER();			// 进入低功耗
		}
	}
}

/**********************************************************************
**函数原型:	void VCDIN_INIT(void)
**函数作用:	VCDIN检测初始化
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void VCDIN_INIT(void)
{
    /* Selects VDCIN hysteresis */
    PMU_VDCINHYSConfig(PMU_VDCINHYSSEL_200MV);
    /* Enable VDCIN detector */
    PMU_VDCINDetectorCmd(ENABLE);
}

/**********************************************************************
**函数原型:	void ANA_Config(void)
**函数作用:	模拟寄存器设置
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void ANA_Config(void)
{
    ANA->REGF |= BIT2; // 关闭TADC；打开 AVCC_OUT 引脚输出
}

/**********************************************************************
**函数原型:	void mcu_init(void)
**函数作用:	mcu初始化
**入口参数:	uint8_t num
**出口参数:	无
**备    注:   0      最高级初始化
              1      仅开启屏幕
              2      仅开启iic
************************************************************************/
void mcu_init(uint8_t num)
{
    uint8_t Prescaler; // 外灌时钟分频
    wdt_init();                    	     // 看门狗初始化
    CORTEX_NVIC_DisableIRQ(ANA_IRQn);    // 初始化时, 禁用ANA中断
    CORTEX_NVIC_DisableIRQ(PMU_IRQn);    // 初始化时, 禁用PMU中断
    MISC2->PCLKEN = 0xFFFFFFFF;          // pclk 时钟使能控制寄存器全部使能 (默认值)
    GPIOA->IOAWKUEN = 0;                 // A口所有唤醒使能关闭
    GPIOA->IOAINTSTS = 0xFFFFFFFF;       // 清除中断标记
    CLOSE_ALL_GPIO();                    // 关闭所有的gpio

    if ((num == 0) &&  !Judge_VDCIN(20)) // 处理电池上电
    {
        num = 2;
        METER_BAT_INIT_FLAG = 1;
		METER_RUNNING_STATUS = 1;
    }
    else
    {
        METER_BAT_INIT_FLAG = 0;
    }

    clock_Init(num);    // 时钟初始化
    systick_init(num); // 滴答定时器初始化
    VCDIN_INIT();     // vdcin检测功能打开

    if (num == 0)
    {
        // 正常上电的处理流程
        MISC2->HCLKEN = 0x1FF; // 控制每个 AHB 模块的时钟使能
	
		/************存储初始化************/
		// 电表完全重新220V上电读取e2和flash中的数据
		if (METER_INIT_STATUS == 0)
		{
			DataLayer_storage_init();	// eeprom存储初始化
			flash_datalayer_init();   	// flash初始化
			
			memcpy(&THREE_PHASE_ACCUMULATE_ENERGY.Energy_Active, &EM_Read_Module.Energy_Active, sizeof(THREE_PHASE_ACCUMULATE_ENERGY.Energy_Active));
			memcpy(&THREE_PHASE_ACCUMULATE_ENERGY.Energy_Reactive, &EM_Read_Module.Energy_Reactive, sizeof(THREE_PHASE_ACCUMULATE_ENERGY.Energy_Reactive));
		}
		// 因为进入低功耗前不存储数据
		// 从低功耗切换到220v时不需要重新读e2和flash中的数据  不然数据会被刷成之前保存的数据
		else
		{
			myiic_init();
			eeprom_check();
			KH25V16_Init();
		}
			
		/************硬件外设初始化************/
        usart_init();			 // 串口初始化
        beep_init();			 // 蜂鸣器初始化
        key_init();				 // 按键初始化
		lcd_init();				 // 屏幕初始化
        relay_init();       	 // 继电器初始化
		
        led_init();         	 // led灯初始化
        timers_init(0);			 // 定时器初始化
        adc_init();				 // adc 初始化
//		S50IC_Init();			 // IC卡初始化
		mag_detection_init();	 // 磁检测初始化
		Key_Bord_Init();		 // 键盘初始化
		
		/************协议初始化************/
        at_server_init();		 // at初始化
		my_dlms_init();			 // DLMS初始化
		Init_Var();				 // 初始化参数
		Meter_STS_Server_Init(); // STS初始化
		log_print(LL_ALL, "***************Version:%s***************", SOFT_VERSION);
        log_print(LL_ALL, "MCU 0 init suc");
        Delay_ms(10);
        uw_sleep_wait_1ms = 5000; // 上电五秒后允许进入低功耗
    }
    else if (num == 1)
    {
        MISC2->HCLKEN = 0x06F;
        timers_init(1);          	// 定时器, 处理
        key_init();             	// 按键初始化
        lcd_init_temp_wakeup(); 	// LCD唤醒
    }
    else if (num == 2)
    {
        MISC2->HCLKEN = 0x1FF; // 控制每个 AHB 模块的时钟使能
        lcd_init_temp_wakeup();	// 屏幕初始化
//		led_init();				// led初始化
        timers_init(1);          // 定时器, 处理
        key_init();             // 按键初始化
        adc_init();          // adc 初始化
		LCD_Clean();
		Down_Character_Reload_down("-sleep-");
		LCD_DISPLAY();
        uw_sleep_wait_1ms = 2000; // 2s
    }
}

/**********************************************************************
**函数原型:	void power_up_handler(void)
**函数作用:	mcu初始化
**入口参数:	uint8_t num
**出口参数:	无
**备    注:   0      最高级初始化
              1      仅开启屏幕
              2      仅开启iic
************************************************************************/
void power_up_handler(void)
{
	METER_RUNNING_STATUS = 0;
    mcu_init(0);                       // 上电初始化
    METER_SLEEP_STATUS = 0;            // 睡眠状态清除
    METER_TEMP_WAKE_UP_FLAG = 0;       // 临时唤醒状态取消
    gui_write_ee_flash_Event |= FLAG_WRITE_EE_POWER_UP_EVENT; // 置位写上电事件标记
}

/*=========================================================================================\n
* @function_name: Judge_VDCIN
* @描述:
*
* @参数: cnt : 检测次数
* @返回: 0: 掉电  1: 有电
* @作者:
* @备注:
*-------------------------------------------------------------------------------------------
* @修改人:
* @修改内容:
===========================================================================================*/
uint8_t Judge_VDCIN(uint8_t Cnt)
{
	uint8_t status = 0;
    uint8_t temp;

    if (Cnt == 0)
    {
        Cnt = 1;
    }

    for (temp = 0; temp < Cnt; temp++)
    {
        if (! PMU_GetVDCINDropStatus())
        {
			status ++;
			if (status == 3)
			{
				return  true;  //Cnt次中一次有电，判断为有电
			}
            
        }
    }

    return false; // 掉电
}



/**********************************************************************
**函数原型:	void PMU_IRQHandler(void)
**函数作用:	按键唤醒中断
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void PMU_IRQHandler(void)
{	
	// 上按键
	if (PMU_GetIOAINTStatus(KEY1_PAGE_UP_PIN))
	{
		PMU_ClearIOAINTStatus(KEY1_PAGE_UP_PIN);
		lcd_weekup_flag = 1;
	}
	
	// 通讯盖
	if (PMU_GetIOAINTStatus(COVER1_COMM_PIN))
	{
		PMU_ClearIOAINTStatus(COVER1_COMM_PIN);
		upcall_weekup_flag = 1;
	}
	
	// 上盖
	if (PMU_GetIOAINTStatus(COVER2_UP_PIN))
	{
		PMU_ClearIOAINTStatus(COVER2_UP_PIN);
		upcall_weekup_flag = 1;
	}

	// 下盖
	if (PMU_GetIOAINTStatus(COVER3_DOWN_PIN))
	{
		PMU_ClearIOAINTStatus(COVER3_DOWN_PIN);
		upcall_weekup_flag = 1;
	}
	
	// 矩阵键盘 列gpio触发中断判断哪一列
	if(PMU_GetIOAINTStatus(GPIO_Pin_4) )
	{
			PMU_ClearIOAINTStatus(GPIO_Pin_4);
		
//					if(SLEEP_STATUS == 0)
//					{
					if(MATRIX_BUTTON_PUSH_FLAG == 0)
					{
							MATRIX_BUTTON_PUSH_FLAG = 1;
							Get_KeyNum(GPIO_Pin_4);
					}			
//					}
			
	}
	else  if(PMU_GetIOAINTStatus(GPIO_Pin_5) )
	{
			PMU_ClearIOAINTStatus(GPIO_Pin_5);
//					
//					if(SLEEP_STATUS == 0)
//					{
					if(MATRIX_BUTTON_PUSH_FLAG == 0)
					{
							MATRIX_BUTTON_PUSH_FLAG = 1;
							Get_KeyNum(GPIO_Pin_5);						
					}			
//					}
			
	}
	else if(PMU_GetIOAINTStatus(GPIO_Pin_12) )
	{
			PMU_ClearIOAINTStatus(GPIO_Pin_12);
		

//					if(SLEEP_STATUS == 0)
//					{
				if(MATRIX_BUTTON_PUSH_FLAG == 0)
				{
						MATRIX_BUTTON_PUSH_FLAG = 1;
						Get_KeyNum(GPIO_Pin_12);	
				}	
//					}
			
			
	}

	
	
	
	
	
	
	
	
	
}

/**********************************************************************
**函数原型:	void ANA_IRQHandler(void)
**函数作用:	上电唤醒中断
**入口参数:	无
**出口参数:	无
**备    注:
***********************************************************************/
void ANA_IRQHandler(void)
{
    if (ANA_GetINTStatus(ANA_INT_VDCINDROP))
    {
        ANA_ClearINTStatus(ANA_INT_VDCINDROP); // 清除中断标记位
    }
}
