/*****************************************************************************************************
****公司名称：■无锡中仪智能科技有限公司
****文件名称：■sleep.c
****摘    要：■睡眠模块
******************************************************************************************************/
#include "main.h"
uint8_t sleep_flag = 0;
uint8_t vdcin_weekup_flag = 0, upcall_weekup_flag = 0, lcd_weekup_flag = 0;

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
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_FORBIDDEN;
    GPIO_InitStruct.GPIO_Pin  = GPIO_Pin_All;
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
    PMU_LowPWRTypeDef LowPower_InitStruct;
    /* Disable WDT */
    WDT_Disable();
    ANA->REG4 |= 0x01;// 必须设置为0x01
    ANA->REGA |= (0x06);//VDD3在睡眠时候不要掉电，否则会发生浅睡眠唤醒后会复位的问题
    PMU->CONTROL = 0; //选择32K XTAL

    PMU->STS = 0xFFFFFFFF;
    PMU->IOAWKUEN = 0;
    PMU->IOAINTSTS = 0xFFFFFFFF;
    CLOSE_ALL_GPIO();
    /*********************中断源开启****************************/
    PMU_SleepWKUSRC_Config_IOA(KEY1_PIN, IOA_EDGEBOTH, 1);
    PMU_SleepWKUSRC_Config_IOA(COVER1_UP_PIN, IOA_EDGEBOTH, 1);
    PMU_SleepWKUSRC_Config_IOA(COVER2_DOWN_PIN, IOA_EDGEBOTH, 1);
    /*********************中断源标志位清除****************************/
    PMU_ClearIOAINTStatus(COVER2_DOWN_PIN);
    PMU_ClearIOAINTStatus(COVER1_UP_PIN);
    PMU_ClearIOAINTStatus(KEY1_PIN);
    CORTEX_NVIC_EnableIRQ(PMU_IRQn);//打开按键唤醒中断

    ANA_INTConfig(ANA_INT_VDCINDROP, ENABLE); //使能vdcin中断
    PMU_PWRDropDEBConfig(PMU_PWRDROP_DEB_3);//使能vdcin4个周期消抖
    PMU_VDCINDetector_Cmd(ENABLE);//开启vdcin
    ANA_ClearINTStatus(ANA_INT_VDCINDROP);//清除上电唤醒中断标志位
    CORTEX_NVIC_EnableIRQ(ANA_IRQn);//打开上电唤醒中断
    METER_IIC_INIT_FLAG = 0;//初始化状态置0

    //RTC 周期补偿中断
    CalRTC_Wakeup(6553600, 0);
    RTC_WKUMinutesConfig(60);//设置60分钟
    RTC->INTEN = 0x00000008; //使能 WKUMIN 中断或唤醒
    RTC->INTSTS = 0x000001FE;
    CORTEX_SetPriority_ClearPending_EnableIRQ(RTC_IRQn, 2);

    /*------------------ Low power configuration ------------------*/
    LowPower_InitStruct.AHBPeriphralDisable = PMU_AHB_ALL;
    LowPower_InitStruct.APBPeriphralDisable = PMU_APB_ALL;
    LowPower_InitStruct.BGPPower 						= PMU_BGPPWR_OFF;
    LowPower_InitStruct.COMP1Power          = PMU_COMP1PWR_OFF;
    LowPower_InitStruct.COMP2Power          = PMU_COMP2PWR_OFF;
    LowPower_InitStruct.LCDPower            = PMU_LCDPWER_OFF;
    LowPower_InitStruct.TADCPower           = PMU_TADCPWR_OFF;
    LowPower_InitStruct.VDCINDetector       = PMU_VDCINDET_ENABLE;
    LowPower_InitStruct.VDDDetector         = PMU_VDDDET_DISABLE;
    PMU_EnterSleep_LowPower(&LowPower_InitStruct);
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
    if (upcall_weekup_flag != 0)
    {
        upcall_weekup_flag = 0;
        mcu_init(1);
        SLEEP_STATUS = 0;
        METER_TEMP_WAKE_UP_FLAG = 1;
        uw_Delay_sleep_1ms = 20000;
    }

    if (lcd_weekup_flag)
    {
        lcd_weekup_flag = 0;
        mcu_init(1);
        SLEEP_STATUS = 0;
        METER_TEMP_WAKE_UP_FLAG = 1;
        uw_Delay_sleep_1ms = 20000;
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
    //DataLayer_operation(MAINDATA_WRITE,DATALAYER_OPERATION_TIME);//写入epprom
    static int32_t drop_count;

    if(ANA_GetStatus(ANA_STATUS_VDCINDROP) == 1)
    {
//			if(drop_count==3){
//				DataLayer_operation(MAINDATA_WRITE,DATALAYER_OPERATION_TIME);//写入epprom
//			}
        drop_count++;
    }
    else
    {
        drop_count = 0;
    }


    // 到了低功耗允许进入时间点, 并且处于低电压状态, 进入低功耗
    if (drop_count > 500  && (SLEEP_STATUS == 0)
            && uw_Delay_sleep_1ms == 0)   // 低功耗唤醒之后的进入低功耗条件
    {
        drop_count = 0;

        if (METER_TEMP_WAKE_UP_FLAG == 0)   // 只有当处于非临时唤醒状态,才需要保存电能数据和事件
        {
            save_emData();
						DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_EM_SAVEAREA_INDEX); //存入电能存储块索引
					
            DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_TIME); //写入epprom
            standard_evevt_down();//下电事件
            three_pha_energy(1);//立即存储一次计量数据

        }

        LCD_BL(0);//关闭背光
        lcd_page_flag = 1; // 屏幕菜单更新标志
        isFirs_t_pow_down_KEY_DOWN = true; //低功耗未按键前状态
        Menu_Index = 0;
        SLEEP_STATUS = 1;  // 变更低功耗状态
        METER_TEMP_WAKE_UP_FLAG = 0;//变更低功耗状态
        //uncap_scan();
        //three_pha_energy(1);
        //立即存储一次计量数据
        clear_measurement_data();//清除临时计量数


        screen_display_lowpower_icon(1);//低功耗屏幕图标刷新

        ENTER_LOW_POWER(); // 进入低功耗

    }
    else  if (uw_Delay_sleep_1ms > 0  && (SLEEP_STATUS == 0))
    {
        screen_display_lowpower_icon(0);//低功耗屏幕图标刷新
    }
    else if (drop_count == 0  && (SLEEP_STATUS == 1 || METER_TEMP_WAKE_UP_FLAG == 1))  //通电状态
    {
        mcu_init(0); // 上电初始化
        SLEEP_STATUS = 0; // 睡眠状态清除
        METER_TEMP_WAKE_UP_FLAG = 0; // 临时唤醒状态取消
        METER_RECOVER_FROM_SLEEP_FLAG = 1; // 上电恢复标记, 方便事件写入
        lcd_page_flag = 1; // 刷新菜单
        METER_FULL_DISP_STAT = 1;
        //更新当前时间参数
        rtc_time_transfer();

//			log_print2(0X05,"power on:%d,%d",SLEEP_STATUS, METER_TEMP_WAKE_UP_FLAG);
    }
    else if(drop_count > 500 && SLEEP_STATUS == 1)
    {
        drop_count = 4;
    }



}


/**********************************************************************
**函数原型:	void ACDIN_INIT(void)
**函数作用:	掉电检测初始化
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void ACDIN_INIT(void)
{
    GPIO_InitType GPIO_InitStruct;
    /* Forbidden Comparator2 N input pin, IOA5 */
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_FORBIDDEN;
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_5;
    GPIOBToF_Init(GPIOE, &GPIO_InitStruct);

    PMU_VDCINDetector_Cmd(ENABLE);//使能vdcin
    ANA_INTConfig(ANA_INT_VDCINDROP, ENABLE);//使能vdcin上升或者下降沿唤醒
    PMU_PWRDropDEBConfig(PMU_PWRDROP_DEB_3);//使能vdcin 4个周期消抖
    ANA_ClearINTStatus(ANA_INT_VDCINDROP);//清除上下电唤醒中断标志位
    CORTEX_NVIC_EnableIRQ(ANA_IRQn);//打开上下电唤醒中断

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
    wdt_init();
    CORTEX_NVIC_DisableIRQ(ANA_IRQn);
    CORTEX_NVIC_DisableIRQ(PMU_IRQn);
    MISC2->PCLKEN = 0xFFFFFFFF;  //APB 时钟使能控制寄存器
    //			MISC2->HCLKEN = 0x1FF;
    PMU->IOAWKUEN = 0;  //IOA 唤醒使能寄存器
    PMU->IOAINTSTS = 0xFFFFFFFF;  //唤醒后关闭所有唤醒源
    CLOSE_ALL_GPIO();
    clock_Init(num);//时钟初始化
    systick_init(num);//滴答初始化
    ACDIN_INIT();

    if (num == 0)
    {

        MISC2->HCLKEN = 0x1FF;  //控制每个 AHB 模块的时钟使能
//					GPIOB->DAT |= BIT0;    //LED灯有功 高电平灭
//					GPIOB->DAT |= BIT6;    //LED灯无功 低电平亮

        //设置IOB_DAT的BIT0为1
        *IOB_DAT_BIT0 = 1;
        //设置IOB_DAT的BIT6为1
        *IOB_DAT_BIT6 = 1;

        ANA->REGA &= (0xFB);  //模拟寄存器 10
        WDT_Clear();
        DataLayer_storage_init();//存储初始化
				emData_init_fromEeprom();	 // 根据存储索引最新的位置， 读取最新的计量数据， 刷新到全局变量
			
        WDT_Clear();
        usart_init();
        WDT_Clear();
        key_init();
        WDT_Clear();
        timers_init(num);
        WDT_Clear();
        KH25V16_Init();
        WDT_Clear();
        product_test_init();
        lcd_init();
        WDT_Clear();
		
		relay_init();// 阀门初始化
		led_init(); 
        three_pha_em_init_state = 0;//电表初始化状态
        uw_Delay_em_pulse_1ms = 0;  //脉冲中断
        uw_Delay_billing_1ms = 0;   //billing中断
        uw_Delay_tariff_setting_wait_1ms = 0;//流量结算中断
        METER_EEPROM_OTHER_DATA_INIT_FLAG = 0;
        three_phase_correct_flag = 1;
        uw_Delay_sleep_1ms = 5000;//上电五秒后允许进入低功耗
        lcd_page_flag = 1;

        product_process(3, 1002, 1); //变更MCU检测状态成功
        log_print2(LL_ALL , "mcu 0 init ok");

    }
    else if (num == 1)
    {

        MISC2->HCLKEN = 0x06F;

        key_init(); // 按键初始化
        myiic_init();	// iic 初始化
        timers_init(num); // 定时器, 处理
        lcd_init_temp_wakeup();	//LCD唤醒

        product_process(3, 1002, 0); //变更MCU检测状态为失败
        //log_print2(LL_ALL , "mcu 1 init ok");
    }
    else if (num == 2)
    {
        MISC2->HCLKEN = 0x06F;



        //log_print2(LL_ALL , "mcu 2 init ok");
    }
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
    if (PMU_GetIOAINTStatus(COVER2_DOWN_PIN))
    {
        PMU_ClearIOAINTStatus(COVER2_DOWN_PIN);
        opendowmcap_err = 1;
        upcall_weekup_flag = 1;
    }

    if (PMU_GetIOAINTStatus(COVER1_UP_PIN))
    {
        openupcap_err = 1;
        PMU_ClearIOAINTStatus(COVER1_UP_PIN);
        upcall_weekup_flag = 1;
    }

    if (PMU_GetIOAINTStatus(KEY1_PIN))
    {
        PMU_ClearIOAINTStatus(GPIO_Pin_4);
        lcd_weekup_flag = 1;
    }
}

/**********************************************************************
**函数原型:	void ANA_IRQHandler(void)
**函数作用:	上电唤醒中断
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void ANA_IRQHandler(void)
{
    if (ANA_GetINTStatus(ANA_INT_VDCINDROP))
    {
        ANA_ClearINTStatus(ANA_INT_VDCINDROP); // 清除中断标记位

        //  恢复上电场景
        if ( PMU_GetVDCINDropStatus() == 0 &&  (SLEEP_STATUS == 1 || METER_TEMP_WAKE_UP_FLAG == 1 ) )
        {

            mcu_init(0); // 上电初始化
            SLEEP_STATUS = 0; // 睡眠状态清除
            METER_TEMP_WAKE_UP_FLAG = 0; // 临时唤醒状态取消
            METER_RECOVER_FROM_SLEEP_FLAG = 1; // 上电恢复标记, 方便事件写入
            lcd_page_flag = 1; // 刷新菜单
            METER_LCD_FULL_FLAG = 1;
            //更新当前时间参数
            rtc_time_transfer();
            //log_print2(0X05,"hpower on:%d,%d",SLEEP_STATUS, METER_TEMP_WAKE_UP_FLAG);

        }
    }
}

/*=========================================================================================\n
* @function_name: Judge_VDCIN
* @描述: 判断是否掉电
*
* @参数:
* @返回:
* @作者:   Jay
* @备注:
*-------------------------------------------------------------------------------------------
* @修改人:
* @修改内容:
===========================================================================================*/
uint8_t Judge_VDCIN(uint8_t Cnt)
{
    uint8_t temp;

    if( Cnt == 0)
    {
        Cnt = 1;
    }

    for( temp = 0; temp < Cnt; temp++)
    {

        WDT_Clear();

        if(!(ANA_GetStatus(ANA_STATUS_VDCINDROP)))
        {
            return  true;  //Cnt次中一次有电，判断为有电
        }

    }

    return false; // 掉电
}


