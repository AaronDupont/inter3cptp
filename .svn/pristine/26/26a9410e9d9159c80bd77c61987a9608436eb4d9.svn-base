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

	clock_Init();
	usart_init();
	log_print(LL_ALL, "usart INIT OK!!!\r\n");
	systick_init();
	log_print(LL_ALL, "systick INIT OK!!!\r\n");
	led_init();
	log_print(LL_ALL, "led INIT OK!!!\r\n");
	em_init();
	log_print(LL_ALL, "EM INIT OK!!!\r\n");

	//  wdt_init();      // printf("wdt INIT OK!!!\r\n");
	em_check_compute();

	uw_Delay_EMSTS_1ms = 1000;
	while (1)
	{
		system_led_runing();
		em_process();
		// WDT_Clear();
	}
}
