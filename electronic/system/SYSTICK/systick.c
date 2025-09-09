/*****************************************************************************************************
****公司名称：■无锡中仪智能科技有限公司
****文件名称：■systick.c
****摘    要：■滴答定时器模块包含了1ms级别的软件延时
******************************************************************************************************/
#include "systick.h"
#include "ele62056_21.h"

INT8UBIT	un8_DL_BitVar = {0};
uint32_t	 uw_Delay1ms[MAX_TIMER_32_COUNT] = {0};
/**********************************************************************
**函数原型:	void systick_init(void)
**函数作用:	滴答定时器初始化
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void systick_init(uint8_t type)
{
    if(type == 0 )
    {
        /* Enable SysTick timer and its interrupt to generate interrupt(1ms) */
        CORTEX_SystemTick_Config(systick_TicksNumb);
    }
    else if(type == 1)  //低功耗
    {
        /* Enable SysTick timer and its interrupt to generate interrupt(1ms) */
        CORTEX_SystemTick_Config(systick_RCH_TicksNumb);

    }

}
/**********************************************************************
**函数原型:	void SysTick_Handler(void)
**函数作用:	滴答定时器1ms中断
**入口参数:	无
**出口参数:	无
**备    注: systick interrupt(1ms)
************************************************************************/
void SysTick_Handler(void)
{
    static unsigned char uc_5ms_Counts = 0;
    static unsigned char uc_10ms_Counts = 0;
    static unsigned char uc_20ms_Counts = 0;
    static unsigned char uc_50ms_Counts = 0;


    bit_1msOn = 1;

    uc_5ms_Counts++;

    if (uc_5ms_Counts >= 5)
    {
        bit_5msOn = 1;
        uc_5ms_Counts = 0;
    }

    uc_10ms_Counts++;

    if (uc_10ms_Counts >= 10)
    {
        bit_10msOn = 1;
        uc_10ms_Counts = 0;
    }

    uc_20ms_Counts++;
    if (uc_20ms_Counts >= 20)
    {
        bit_20msOn = 1;
        uc_20ms_Counts = 0;
    }

    uc_50ms_Counts++;

    if (uc_50ms_Counts >= 50)
    {
        uc_50ms_Counts = 0;
        bit_50msOn = 1;
    }

    timeout_counter++;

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
