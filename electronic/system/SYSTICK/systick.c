/*****************************************************************************************************
****公司名称：■无锡中仪智能科技有限公司
****文件名称：■systick.c
****摘    要：■滴答定时器模块包含了1ms级别的软件延时
******************************************************************************************************/
#include "main.h"

INT8UBIT un8_DL_BitVar = {0};
uint32_t uw_Delay1ms[MAX_TIMER_32_COUNT] = {0};
__IO uint32_t nTick;

/**********************************************************************
**函数原型:	void systick_init(void)
**函数作用:	滴答定时器初始化
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void systick_init(uint8_t num)
{
    /* Enable SysTick timer and its interrupt to generate interrupt(1ms) */
    if(num == 0)
    {
        CORTEX_SystemTick_Config(systick_TicksNumb_0); // 滴答定时器初始化
    }
    else if(num == 1 || num == 2)
    {
        CORTEX_SystemTick_Config(systick_TicksNumb_1); // 滴答定时器初始化
    }

}

// 全局计时变量


void delay_us_new(uint32_t us)
{
        
    volatile uint32_t i;
    for (i = 0; i < us; ++i) {
        __asm("NOP");  // No operation assembly instruction
                                __asm("NOP"); 
                                __asm("NOP"); 
                                __asm("NOP"); 
                                __asm("NOP"); 
                                __asm("NOP"); 
                                __asm("NOP"); 
                                __asm("NOP"); 
                                __asm("NOP"); 
                                __asm("NOP"); 
                                __asm("NOP"); 
                                __asm("NOP"); 
                                __asm("NOP"); 
//                                __asm("NOP"); 
//                                __asm("NOP"); 
//                                __asm("NOP"); 
    }        
}
/**********************************************************************
**函数原型:	void Delay_ms(uint32_t times)
**函数作用:	定时器延时
**入口参数:	uint32_t times     ms级别
**出口参数:	无
**备    注:
************************************************************************/
void Delay_ms(uint32_t n)
{
//    uint32_t Ticks_start;

//    Ticks_start = nTick;

//    while ((nTick - Ticks_start) < n);
	
	
	delay_us_new(n * 1000);
	
	
}


// 涉及到 systick 定时处理函数
void systick_time_handler(void)
{
    if (uw_Delay_em_checksum_1ms == 0 && METER_EM_NORMAL_FLAG)   //1s检测一次计量checksum
    {
        uw_Delay_em_checksum_1ms = 1000; //重置时间
        gui_system_Event |= FLAG_ET_CHECKSUM;

    }
    if (time_update_storage_1ms == 0)  // 时间保存触发
    {
        time_update_storage_1ms = 3600000;
        gui_timer_Event |= FLAG_ETTIM_SAVERTCTIME;
    }
    if(uw_max_demand_1ms == 0)  // 最大需量处理 
    {
		uw_max_demand_1ms = MainData.meter_period.maxdemand_interval_minute * 60 * 1000;	// 15min检测
        gui_timer_Event |= FLAG_ETTIM_MD_DATA_SAVE;
    }

    if(uw_energy_1ms == 0)  // 电能用量保存处理
    {
        uw_energy_1ms = 3600000; // 一小时保存一次
        gui_timer_Event |= FLAG_ETTIM_ENERGY_DATA_SAVE;
    }
    if(uw_loadprofile_1ms == 0) // 周期性保存负荷曲线
    {
        uw_loadprofile_1ms = MainData.meter_period.loadprofile_interval_minute * 60 * 1000; // loadprofile时间
        loadprofile_status = 1; // 正常周期完成状态为1
        gui_timer_Event |= FLAG_ETTIM_LOADPROFILE;
    }
}






/**
  * @brief  SysTick interrupt service.
  * @param  None
  * @retval None
  */
void SysTick_IntService(void)
{
    nTick++;
}


/**
  * @brief  This function handles SysTick Handler.
  * @param  None
  * @retval None
  */
/**********************************************************************
**函数原型:	void SysTick_Handler(void)
**函数作用:	滴答定时器1ms中断
**入口参数:	无
**出口参数:	无
**备    注: systick interrupt(1ms)
************************************************************************/
void SysTick_Handler(void)
{
    SysTick_IntService(); // delay的时基
    bit_1msOn = 1;

    static uint16_t sec_1s_count = 0;
    sec_1s_count++;
	
	static uint16_t sec_3s_count = 0;
	sec_3s_count++;
	

    if(sec_1s_count == 1000)
    {
        sec_1s_count = 0;
        gui_timer_Event |=  FLAG_ETTIM_SEC1S; // 1s事件
    }

    if (1)
    {
        unsigned long	ul_i = 0;

        if (bit_1msOn)
        {
            bit_1msOn = 0;

            for (ul_i = 0; ul_i < MAX_TIMER_32_COUNT; ul_i++)
            {
                if (uw_Delay1ms[ul_i])
                {
                    uw_Delay1ms[ul_i]--;
                }
            }
        }
    }

}

