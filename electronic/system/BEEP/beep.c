/**
 ****************************************************************************************************
 * @file        beep.c
 * @author      正点原子团队(ALIENTEK)
 * @version     V1.0
 * @date        2020-04-20
 * @brief       蜂鸣器 驱动代码
 * @license     Copyright (c) 2020-2032, 广州市星翼电子科技有限公司
 ****************************************************************************************************
 * @attention
 *
 * 实验平台:正点原子 STM32F103开发板
 * 在线视频:www.yuanzige.com
 * 技术论坛:www.openedv.com
 * 公司网址:www.alientek.com
 * 购买地址:openedv.taobao.com
 *
 * 修改说明
 * V1.0 20200420
 * 第一次发布
 *
 ****************************************************************************************************
 */

#include "main.h"


/**
 * @brief       初始化BEEP相关IO口, 并使能时钟
 * @param       无
 * @retval      无
 */
void beep_init(void)
{
    GPIO_InitType gpio_init_struct;

    gpio_init_struct.GPIO_Pin = BEEP_GPIO_PIN;					/* 蜂鸣器引脚 */
    gpio_init_struct.GPIO_Mode = GPIO_MODE_OUTPUT_CMOS;			/* 推挽输出 */
    GPIOBToF_Init(BEEP_GPIO_PORT, &gpio_init_struct);

    BEEP(0);													/* 关闭蜂鸣器 */
}


// 开始蜂鸣器响的事件函数
void beep_event_start(uint32_t continue_ms)
{
    gui_delay_handle_Event |= FLAG_DELAY_BEEP_Buzzer;
    uw_Delay_beep_1ms = continue_ms;
}


/**********************************************************************
**函数原型:	void Buzzer_Beep()
**函数作用:	蜂鸣器响指定的时间
**入口参数:	duration_ms , 持续响的时间
**出口参数:	无
**备    注:
************************************************************************/
void Buzzer_Beep_handler(void)
{
    if(uw_Delay_beep_1ms > 0) // 时间有的时候响
    {
        BEEP(1);
    }
    else // 没有的时候不响, 取消事件
    {
        BEEP(0);
        gui_delay_handle_Event &= ~FLAG_DELAY_BEEP_Buzzer;
    }
}

/**********************************************************************
**函数原型:	void beep_handle_low_credit(void)
**函数作用:	低信用情况下的蜂鸣器告警
**入口参数:	无
**出口参数:	无
**备    注: 无
************************************************************************/
uint8_t METER_LOW_CREDIT_ALARM_FLAG = 0;
static mtimer_handle_t led_dxyzs_time; // 低信用led灯处理
void beep_handle_low_credit(void)
{
	float remaining_balance = 0;  // 统一存储剩余额度，避免重复判断

	// 1.根据计费类型，获取对应的剩余额度
	if (Meter_STS_Info.charge_type == PROCESS_CREDIT)
	{
		remaining_balance = Meter_STS_Info.credit.current_credit;
	}
	else
	{
		remaining_balance = Meter_STS_Info.currency.current_currency;
	}
	
	// 当前剩余信用小于报警阈值
	if (remaining_balance <= Meter_STS_Info.lowlimit && METER_LOW_CREDIT_ALARM_FLAG == 0)
	{
		METER_LOW_CREDIT_ALARM_FLAG = 1;
		beep_event_start(500);
		g_mtimer_info.creat(&led_dxyzs_time, led_low_credit_alarm, 100, 100);
	}
	else if (remaining_balance > Meter_STS_Info.lowlimit && METER_LOW_CREDIT_ALARM_FLAG == 1)
	{
		METER_LOW_CREDIT_ALARM_FLAG = 0;
		g_mtimer_info.stop(&led_dxyzs_time);
		LED_YCZS(0);  // 熄灭低信用指示灯
	}
}









