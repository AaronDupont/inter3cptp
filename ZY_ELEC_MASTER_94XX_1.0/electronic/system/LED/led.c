/*****************************************************************************************************
****公司名称：■无锡中仪智能科技有限公司
****文件名称：■led.c
****摘    要：■故障灯模块
******************************************************************************************************/
#include "led.h"

void led_init(void)
{
	GPIO_InitType GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_OUTPUT_CMOS;
	GPIO_InitStruct.GPIO_Pin = LED_ALARM_PIN | LED_TRIP_PIN;
	GPIOBToF_Init(LED_PORT, &GPIO_InitStruct);
	
	LED_ALARM_Control(1);
	LED_TRIP_Control(1);
}



void led_error(void)
{
	if(uw_Delay_led_1ms == 0 )
	{
		uw_Delay_led_1ms = 1000;
		if((EM_SPECIAL.bypass == 1) || (EM_SPECIAL.uncap_cover1 == 1) || (EM_SPECIAL.uncap_cover2 == 1) || (EM_SPECIAL.undervoltage == 1))
		{
			LED_ALARM_Control(0);// 亮灯
		} 
		else
		{
			LED_ALARM_Control(1);// 关灯
		}
		
		// 继电器提示灯
		if (RELAY_STATE == 1)
		{
			LED_TRIP_Control(1);
		}
		else
		{
			LED_TRIP_Control(0);
		}
	}
}	

