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
	systick_init();
	
	DLT645_init();

	while (1)
	{
			DLT645_program();
	}
}
