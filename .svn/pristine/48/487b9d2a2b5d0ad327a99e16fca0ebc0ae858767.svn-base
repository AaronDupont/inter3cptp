/**
 * @file    main.c
 * @author  HS.
 * @version V1.0.0
 * @date    2023-7-13
 * @brief   Main program .
 ******************************************************************************/

#include "main.h"
__IO uint32_t delay_cycles;
void wdt_init(void)
{
	WDT_SetPeriod(WDT_1_SECS); // 1sÎ¹¹·
	WDT_Enable();
}

int main()
{
	clock_Init();	// printf("Clock INIT OK!!!\r\n");
	systick_init(); // printf("systick INIT OK!!!\r\n");
	
	GPIO_InitType GPIO_InitStruct_led;
	GPIO_InitStruct_led.GPIO_Pin = GPIO_Pin_6;
	GPIO_InitStruct_led.GPIO_Mode = GPIO_Mode_OUTPUT_CMOS;
  GPIO_Init( (uint32_t *)GPIOA,&GPIO_InitStruct_led);	

	usart_init();	

	uint8_t test;
	
	test = 15;
	
	log_print(LL_ALL,"MCU START %d",test);
	
	DataLayer_storage_init();
				
	DataLayer_operation(MAINDATA_WRITE,DATALAYER_OPERATION_TEST);
	

	while (1)
	{		
			DataLayer_operation(MAINDATA_READ,DATALAYER_OPERATION_TEST);				//µ×²ã¶ÁÈ¡±íºÅ
	}
}
	




