///*****************************************************************************************************
//****公司名称：■无锡中仪智能科技有限公司
//****文件名称：■led.c
//****摘    要：■故障灯模块
//******************************************************************************************************/
#include "main.h"

void led_init(void)
{
    GPIO_InitType GPIO_InitStruct;
    GPIO_WriteBit(YCZS_GPIO_DATINITTYPE, YCZS_Pin_NUM, 0);

    // 报警指示灯初始化
    GPIO_InitStruct.GPIO_Mode = GPIO_MODE_OUTPUT_CMOS;
    GPIO_InitStruct.GPIO_Pin = YCZS_GPIO_PIN;
    GPIOBToF_Init(YCZS_GPIO, &GPIO_InitStruct);

    // 电源指示灯初始化
    GPIO_InitStruct.GPIO_Mode = GPIO_MODE_OUTPUT_CMOS;
    GPIO_InitStruct.GPIO_Pin = DYZS_GPIO_PIN;
    GPIOBToF_Init(DYZS_GPIO, &GPIO_InitStruct);

    // 反向电流指示灯初始化
    GPIO_InitStruct.GPIO_Mode = GPIO_MODE_OUTPUT_CMOS;
    GPIO_InitStruct.GPIO_Pin = FXZS_GPIO_PIN;
    GPIOBToF_Init(FXZS_GPIO, &GPIO_InitStruct);

    // 有功指示灯初始化
    GPIO_InitStruct.GPIO_Mode = GPIO_MODE_OUTPUT_CMOS;
    GPIO_InitStruct.GPIO_Pin = ACT_LED_GPIO_PIN;
    GPIOBToF_Init(ACT_LED_GPIO, &GPIO_InitStruct);

    // 无功指示灯初始化
    GPIO_InitStruct.GPIO_Mode = GPIO_MODE_OUTPUT_CMOS;
    GPIO_InitStruct.GPIO_Pin = REACT_LED_GPIO_PIN;
    GPIOA_Init(REACT_LED_GPIO, &GPIO_InitStruct);

	// 灯状态初始化
	LED_ACT(0);
    LED_REACT(0);
}

/**********************************************************************
**函数原型:	void led_low_credit_alarm(void)
**函数作用:	低信用情况下的灯告警
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void led_low_credit_alarm(void)
{
    // 低信用指示灯闪烁
    if (GPIOBToF_ReadOutputDataBit(YCZS_GPIO, YCZS_GPIO_PIN)) 
	{
        LED_YCZS(0);
    } else 
	{
        LED_YCZS(1);
    }	
}

