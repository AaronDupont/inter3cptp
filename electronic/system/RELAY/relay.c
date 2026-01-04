/*****************************************************************************************************
****公司名称：■无锡中仪智能科技有限公司
****文件名称：■relay.c
****摘    要：■继电器模块模块
******************************************************************************************************/
#include "main.h"

__IO uint32_t overload_time_once_ms = 0;  	// 单次过载累计时间
__IO uint32_t overload_time_total_ms = 0;	// 不连续次数过载累计时间
__IO uint8_t  overload_trip_nums = 0; 		// 过载导致跳闸次数

/**********************************************************************
**函数原型:	void relay_init(void)
**函数作用:	继电器初始化
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void relay_init(void)
{
    GPIO_InitType GPIO_InitStruct;
    GPIO_InitStruct.GPIO_Pin = RELAYON_PIN | RELAYOFF_PIN;
    GPIO_InitStruct.GPIO_Mode = GPIO_MODE_OUTPUT_CMOS;
    GPIOBToF_Init(RELAY_GPIO, &GPIO_InitStruct);
	
	relay_on();
}
/**********************************************************************
**函数原型:	void relay_on(void)
**函数作用:	继电器闭合时序
**入口参数:	无
**出口参数:	无
**备    注: 
************************************************************************/
void relay_on(void)
{
    RELAYON(1);
    Delay_ms(100);
    RELAYON(0);
    RELAYOFF(0);
	
    EM_SPECIAL.relay_state = 1;
	eeprom_stroage_process(Operation_Write, Running_Status, (uint8_t*)&EM_SPECIAL, sizeof(EM_SPECIAL));// 继电器状态 保存
}
/**********************************************************************
**函数原型:	void relay_off(void)
**函数作用:	继电器断开时序
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void relay_off(void)
{
    RELAYOFF(1);
    Delay_ms(100);
    RELAYOFF(0);
    RELAYON(0);

    EM_SPECIAL.relay_state = 0;
	eeprom_stroage_process(Operation_Write, Running_Status, (uint8_t*)&EM_SPECIAL, sizeof(EM_SPECIAL));// 继电器状态 保存
}
/**********************************************************************
**函数原型:	void cur_credit_zero_relayprc(void)
**函数作用:	如果当前表的信用余额 == 0 , 那么进行关阀 , 信用余额充值了, 就开阀
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
uint8_t METER_CREDIT_EQ_ZERO_RELAY_FLAG = 0;
void cur_credit_zero_relayprc(void)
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
	
	if (remaining_balance <= 0 && METER_CREDIT_EQ_ZERO_RELAY_FLAG == 0)
	{
		METER_CREDIT_EQ_ZERO_RELAY_FLAG = 1;
		relay_off();		
	}
	else if (remaining_balance > 0 && METER_CREDIT_EQ_ZERO_RELAY_FLAG == 1)
	{
		METER_CREDIT_EQ_ZERO_RELAY_FLAG = 0;
		relay_on();	
	}
}






// 继电器测试使用
void relay_test(void)
{
	log_print(LL_ALL, "relay test");
    relay_off();
    Delay_ms(1000);
    relay_on();
}

// 继电器从断开状态恢复
void relay_recover(void)
{
    if(!EM_SPECIAL.relay_state)
    {
        relay_on();
    }
}


// 继电器恢复正常函数
void relay_recover_handler(void)
{
    if(uw_relay_recover_1ms == 0)
    {
        relay_on();
        gui_delay_handle_Event &= ~FLAG_DELAY_RELAY_ON;
    }

}



