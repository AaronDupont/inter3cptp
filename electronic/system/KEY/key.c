/*****************************************************************************************************
****公司名称：■无锡中仪智能科技有限公司
****文件名称：■key.c
****摘    要：■按键模块  包含秒级别的按键检测
******************************************************************************************************/
#include "key.h"
#include "main.h"

INT32UBIT key_status; // 各个端口按键动作状态

uint32_t key_up_count = 0;		// 上翻按键按下次数累计值
uint32_t key_dw_count = 0;		// 下翻按键按下次数累计值

uint8_t key_page_up_value = 0; // 上翻切屏按键状态

// 按键初始化
void key_init(void)
{
    GPIO_InitType GPIO_InitStruct;
    GPIO_InitStruct.GPIO_Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.GPIO_Pin = KEY1_PAGE_UP_PIN | 
                               COVER1_COMM_PIN | COVER2_UP_PIN | COVER3_DOWN_PIN;
    GPIOA_Init(GPIOA, &GPIO_InitStruct);
}

/**********************************************************************
**函数原型:	void key_scan(void)
**函数作用:	key1按键检测
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void key_scan(void)
{
	if (METER_SLEEP_STATUS == 0)
    {
        if (key_page_up_value != key_page_up_get)
        {
            // 上翻按键电平检测
            key_page_up_value = key_page_up_get;
        }

		if (key_page_up_value == 0)
		{
			uw_tamper_disp_1ms = 10000;
			// 检测到上翻按键按下
			key_up_count++; // 次数累加
			
			if (key_up_count == KEY_LONGPRESS_3S_NUM)
			{
				gui_key_Event |= FLAG_UPKEY_DOWN_3S_BIT;
			}
		}
		else
		{
			if (key_up_count >= 10 && key_up_count < 50)
			{
				gui_key_Event |= FLAG_UPKEY_DOWN_BIT;
				key_up_count = 0;
			}
			key_up_count = 0;
		}
	}
}

/**********************************************************************
**函数原型:	void uncap_scan(void)
**函数作用:	开盖检测
**入口参数:	无
**出口参数:	无
**备    注:
**作    者：Jay
************************************************************************/
void uncap_scan(void)
{
    if ( (METER_SLEEP_STATUS == 0 ) && (MainData.em_special.changnei == 0 ) )
    {
        // top上盖
        if (cover2_UP_get)
        {
            // 松开按钮 上盖
            KEY_UPCOVER_CLOSE_FLAG = 0; // 上盖关闭标志位打开
            /*  上盖事件保存  */
            if (KEY_UPCOVER_OPEN_FLAG == 0)// && METER_IIC_INIT_FLAG == 1)
            {
                // 上表盖打开标记为0 , 进行一次保存
				//  一直打开的情况, 只保存一次
                KEY_UPCOVER_OPEN_FLAG = 1; 
                gui_write_ee_flash_Event |= FLAG_WRITE_EE_MCOVER_OPEN_EVENT; // 上表盖开盖日志
				// Tamper触发标志
				Meter_STS_Info.Tamper_Config.tamper_event = FLAG_TAMPER_METER_COVER;
            }
        }
        else
        {
            // 按下按钮
			// 上盖开盖标记 清除, 意味着关盖
            KEY_UPCOVER_OPEN_FLAG = 0; 

            if (KEY_UPCOVER_CLOSE_FLAG == 0 )
            {
                // 如果上盖关盖标记为0 , 进行一次保存
				// 只保存一次
                KEY_UPCOVER_CLOSE_FLAG = 1; 
				gui_write_ee_flash_Event |= FLAG_WRITE_EE_MCOVER_CLOSE_EVENT; // 上表盖关盖日志
            }
        }

        // terminal终端盖
        if (cover3_DOWN_get)
        {
            // 松开按钮 终端盖
            KEY_TERMINALCOVER_CLOSE_FLAG = 0; // 终端盖关闭标志位打开

            /*  终端盖事件保存  */
            if (KEY_TERMINALCOVER_OPEN_FLAG == 0)// && METER_IIC_INIT_FLAG == 1)
            {
                // 终端盖打开标记为0 , 进行一次保存
                KEY_TERMINALCOVER_OPEN_FLAG = 1; //  一直打开的情况, 只保存一次
				gui_write_ee_flash_Event |= FLAG_WRITE_EE_TCOVER_OPEN_EVENT; // 终端盖开盖日志
				// Tamper触发标志
				Meter_STS_Info.Tamper_Config.tamper_event = FLAG_TAMPER_TERMINAL_COVER;
            }
        }
        else
        {
            // 按下按钮
            KEY_TERMINALCOVER_OPEN_FLAG = 0; // 终端盖开盖标记 清除, 意味着关盖

            if (KEY_TERMINALCOVER_CLOSE_FLAG == 0 )
            {
                // 如果终端盖关盖标记为0 , 进行一次保存
                KEY_TERMINALCOVER_CLOSE_FLAG = 1; // 只保存一次
				gui_write_ee_flash_Event |= FLAG_WRITE_EE_TCOVER_CLOSE_EVENT; // 终端盖关盖日志
            }
        }
		// 通讯模块盖
		if (cover1_COMM_get)
		{
			// 松开按钮 通讯模块盖
			KEY_COMMUNICATE_CLOSE_FLAG = 0; // 通信模块盖关闭标志位打开
			/* 通讯模块事件保存 */
			if (KEY_COMMUNICATE_OPEN_FLAG == 0)// && METER_IIC_INIT_FLAG == 1)
			{
				// 通讯模块盖打开标记为0, 进行一次保存
				// 一直打开的情况, 只保存一次
				KEY_COMMUNICATE_OPEN_FLAG = 1;
				gui_write_ee_flash_Event |= FLAG_WRITE_EE_COMMCOVER_OPEN_EVENT; // 通讯模块盖开盖日志
			}
		}
		else
		{
			// 按下按钮
			// 开盖标记清除,意味着关盖
			KEY_COMMUNICATE_OPEN_FLAG = 0;
			if (KEY_COMMUNICATE_CLOSE_FLAG == 0)
			{
				// 通讯模块盖开盖标记为0, 进行一次保存
				// 只保存一次
				KEY_COMMUNICATE_CLOSE_FLAG = 1;
				gui_write_ee_flash_Event |= FLAG_WRITE_EE_COMMCOVER_CLOSE_EVENT; // 通讯模块关盖日志
			}
		}
    }
}

/**********************************************************************
**函数原型:	void key_programming_status(void)
**函数作用:	编程模式状态更新
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
uint8_t cnt = 0;
int32_t power = 0;
void test(void)
{
	loadprofile_hisdata_generate();

	log_print(LL_ALL, "energy:%d", EM_Read_Module.Energy_Reactive.Energy_ALL[E_Q_I].Imp);
}



/**********************************************************************
**函数原型:	void key_process(void)
**函数作用:	按键处理函数
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void key_process(void)
{
    if (gui_key_Event & FLAG_UPKEY_DOWN_BIT)
    {
		Lcd_disp_mode = LCD_PAGE_DISP;
        // 上键普通按下
		if (METER_RUNNING_STATUS == 0)
		{
			lcd_page_disp_mode_autoswitch();
			// 如果没输入完token 又切屏 重置缓存
			if (scan_token.len_x > 0)
			{
				memset(&scan_token, 0, sizeof(scan_token));
			}
			
		}
		else
		{
			// 如果在低功耗下切屏更新延迟低功耗进入时间
			uw_sleep_wait_1ms = 5000;
			custom_menu_display(lowpower_menu_display);
		}
        gui_key_Event &= ~FLAG_UPKEY_DOWN_BIT;
    }

    else if (gui_key_Event & FLAG_UPKEY_DOWN_3S_BIT)
    {
        // 上键长按3s, 	切换菜单
		lcd_page_menu_change();
        gui_key_Event &= ~FLAG_UPKEY_DOWN_3S_BIT;
    }
}
