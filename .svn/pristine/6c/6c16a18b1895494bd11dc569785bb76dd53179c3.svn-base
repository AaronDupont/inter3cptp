/**
 * @file    main.c
 * @author  HS.
 * @version V1.0.0
 * @date    2023-7-13
 * @brief   Main program .
 ******************************************************************************/

#include "main.h"
uint32_t key_11 = 0;
void wdt_init(void)
{
	WDT_SetPeriod(WDT_1_SECS); // 1s喂狗
	WDT_Enable();
}
static mtimer_handle_t key_time;
int main()
{
	clock_Init();
	systick_init();
  timers_init();
	lcd_init();
	g_mtimer_info.creat(&key_time, key_scan, 10, 10);
	 wdt_init();


	while (1)
	{
		
			g_mtimer_info.loop();  //软件定时器循环任务
      menu_process();
		  WDT_Clear();
	}
}
