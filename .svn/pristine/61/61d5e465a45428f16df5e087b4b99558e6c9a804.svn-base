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
	
	DLMS_init();

	//  wdt_init();      // printf("wdt INIT OK!!!\r\n");
	while (1)
	{
			DLMS_sever_program();
	}
}


