/*****************************************************************************************************
****公司名称：■无锡中仪智能科技有限公司
****文件名称：■relay.c
****摘    要：■继电器模块模块
******************************************************************************************************/
#include "relay.h"

//uint8_t relay_state = 1;
////uint8_t relay_last_state = 0;
////uint8_t relay_detec_sta = 0;
////uint8_t LED_JDQZS_sta = 0;
extern volatile uint16_t gui_alert_report_Event;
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
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_OUTPUT_CMOS;
	GPIOBToF_Init(RELAY_GPIO,&GPIO_InitStruct);	
	relay_on();

//	RELAYON(1);
//	GPIO_InitStruct.GPIO_Pin = RELAYDETEC_PIN;													
//	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_INPUT;
//	GPIO_Init( (uint32_t *)RELAYDETEC_GPIO,&GPIO_InitStruct);	
}
/**********************************************************************
**函数原型:	void relay_on(void)
**函数作用:	继电器闭合时序
**入口参数:	无
**出口参数:	无
**备    注: 继电器吸合，电表通电
************************************************************************/
void relay_on(void)
{
	RELAYON(1);
	Delay_ms(100);
	RELAYON(0);
	RELAYOFF(0);
	RELAY_STATE = 1;
	DataLayer_operation(MAINDATA_WRITE , DATALAYER_OPERATION_RELAY_STATE);
}
/**********************************************************************
**函数原型:	void relay_off(void)
**函数作用:	继电器断开时序
**入口参数:	无
**出口参数:	无
**备    注: 继电器断开，电表不通电
************************************************************************/
void relay_off(void)
{
	RELAYOFF(1);
	Delay_ms(100);
	RELAYOFF(0);	
	RELAYON(0);
	RELAY_STATE = 0;
	DataLayer_operation(MAINDATA_WRITE , DATALAYER_OPERATION_RELAY_STATE);
}
/**********************************************************************
**函数原型:	void relay_state_init(void)
**函数作用:	继电器状态读取处理函数
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void relay_state_init(void)
{
	if(RELAY_STATE) 
		relay_on(),
	  gui_alert_report_Event |= FLAG_ALERT_POWER_ON;//
	else	
		relay_off();
}

/**********************************************************************
**函数原型:	void relay_process(void)
**函数作用:	继电器处理函数
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void relay_process(void)
{
//	if (RELAY_STATE == 1)
//	{
//		relay_off();
//	}
//	else
//	{
//		relay_on();
//	}
	
	
	
//	if(LED_JDQZS_sta == 1)
//	{
//	LED_JDQZS(0);	
//	}
//	else if(LED_JDQZS_sta == 0)
//	{
//	 LED_JDQZS(1);
//	}
//	
	
	
//	relay_scan();
}	


/////**********************************************************************
////**函数原型:	void relay_scan(void)
////**函数作用:	电表断电检测
////**入口参数:	无
////**出口参数:	无
////**备    注:检测正弦波波形
////************************************************************************/
////void relay_scan(void)
////{
////static uint8_t sta = 0;
////	switch(sta)  
////	{
////	  case 0:
////		{
////			if(relaydetec_get == true)
////			{
////		     uw_Delay_relay_1ms = 50;
////				 sta++;
////			}
////		}
////		break;
////		case 1:
////		{
////			if(relaydetec_get == false)
////			{
////			  uw_Delay_relay_1ms = 50;
////				sta++;
////			}
////			if(uw_Delay_relay_1ms == 0)
////			{
////			 sta = 0;
////		   LED_JDQZS_sta = 0;
////			}
////		}
////		break;
////		case 2:
////		{
////		 	if(relaydetec_get == true)
////			{
////				LED_JDQZS_sta = 1;
////				 sta = 0;
////			}
////			if(uw_Delay_relay_1ms == 0)
////			{
////			  sta = 0;
////			}
////		}
////		break;
////		default:
////			break;
////	}
////		if(LED_JDQZS_sta == relay_state )
////	{
////	delay_err = 0;
////	}
////	else
////	{
////	delay_err = 1;
////	}
////}
////		
