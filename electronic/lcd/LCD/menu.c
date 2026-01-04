#include "main.h"
#include "type_def.h"




LCD_Disp_Mode_t Lcd_disp_mode = LCD_PAGE_DISP; // 屏幕显示模式
lcd_page_fun_t *current_page;                  // 当前页面结构体
uint16_t Menu_Index = 0;                       // 当前页面索引
LCD_SHOW_SPECIAL_T LCD_Show_special;		   // LCD页面显示特定图标
int YEAR = 32;
time_t main_data = {0};
char lcd_displaybuf[30] = {0};





// lcd 显示模式从其他模式切换到轮显模式, 且指定页面
void lcd_disp_mode_recover_disp(uint8_t index)
{
    LCD_Clean();                  // 清屏
    uw_Delay_page_1ms = 0;
    Lcd_disp_mode = LCD_PAGE_DISP;
    Menu_Index = index;
}


// 按键长按切换菜单栏
lcd_menu_level_T menu_level = LCD_MENU_1;
void lcd_page_menu_change(void)
{
    Lcd_disp_mode = LCD_PAGE_CHANGE;

    // 一级菜单切换到二级菜单
    if (menu_level + 1 == LCD_MENU_2)
    {
        menu_level = LCD_MENU_2;
        Menu_Index = LCD_LIST2_VOLT_A;
        Down_Character_Reload_down("page-2");
        uw_Delay_page_1ms = 2000;
    }
    // 二级菜单切换到三级菜单
    else if (menu_level + 1 == LCD_MENU_3)
    {
        menu_level = LCD_MENU_3;
        Menu_Index = LCD_LIST3_ACTIVE_ENERGY_POSITIVE;
        Down_Character_Reload_down("page-3");
        uw_Delay_page_1ms = 2000;
    }
	else if (menu_level + 1 == LCD_MENU_4)
	{
		menu_level = LCD_MENU_4;
		Menu_Index = LCD_LIST4_METER_BALANCE;
		Down_Character_Reload_down("page-4");
		uw_Delay_page_1ms = 2000;
	}
    // 默认情况下是一级菜单
    else
    {
        menu_level = LCD_MENU_1;
        Menu_Index = LCD_LIST1_ACTIVE_ENERGY_TOTAL;
        Down_Character_Reload_down("bAC1NG");
        uw_Delay_page_1ms = 2000;
    }

    LCD_DISPLAY();

}

// lcd 按键页面切换函数
void lcd_page_disp_mode_autoswitch(void)
{
    // 第一次上电LCD不轮显
    if (!(gui_lcd_Event & FLAG_LCD_FIRST_DISP))
    {
        // 一级菜单的页面切换
        if (menu_level == LCD_MENU_1)
        {
            if (Menu_Index + 1 > LCD_LIST1_REACTIVE_ENERGY_MAXDEMAND_TIME_HISTORY)
                Menu_Index = LCD_LIST1_ACTIVE_ENERGY_TOTAL;
            else
                Menu_Index ++;
        }
        // 二级菜单的页面切换
        else if (menu_level == LCD_MENU_2)
        {
            if (Menu_Index + 1 > LCD_LIST2_BATTERY_VOLTAGE)
                Menu_Index = LCD_LIST2_VOLT_A;
            else
                Menu_Index ++;
        }
        // 三级菜单的页面切换
        else if (menu_level == LCD_MENU_3)
        {
            if (Menu_Index + 1 > LCD_LIST3_HIS_6ST_REACT_ENERGY_OPPOSITIVE_T3)
                Menu_Index = LCD_LIST3_ACTIVE_ENERGY_POSITIVE;
            else
                Menu_Index ++;
        }
		// 四级菜单的页面切换
		else if (menu_level == LCD_MENU_4)
		{
			if (Menu_Index + 1 > LCD_LIST4_TARIFF_T8)
				Menu_Index = LCD_LIST4_METER_BALANCE;
//				Menu_Index = LCD_LIST4_POWERLIMIT;
			else
				Menu_Index ++;
		}
    }

    gui_lcd_Event &= ~FLAG_LCD_FIRST_DISP;
    memset(lcd_displaybuf, 0, sizeof(lcd_displaybuf));   				// 清除显示buf
    LCD_PAGE_COLLECTIONS[Menu_Index].page_display();                    // 切换时, 执行一次页面函数
    uw_Delay_page_1ms = MENU_PAGE_SWITCH_TIMEOUT;                       // 重置轮显时间
}


// 页面实时执行动作
void carousel_rt_disp(void)
{
    if (Lcd_disp_mode == LCD_PAGE_DISP)
    {
        // 轮显模式下
        current_page = (lcd_page_fun_t *)&LCD_PAGE_COLLECTIONS[Menu_Index]; // 获取当前页面结构体

        switch (current_page->page_exec_type)
        {
            case LCD_PAGE_EXEC_ONCETIME: // 只刷新一次的页面,不再继续执行页面函数
                break;

            case LCD_PAGE_EXEC_REALTIME:
                current_page->page_display(); // 实时刷新页面函数
                break;
        }
    }
}

/**********************************************************************
**函数原型:	void menu_token_disp_process(void)
**函数作用:	Token 输入值的显示函数
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void menu_token_disp_process(void)
{
	// 如果是Token输入模式
	if (Lcd_disp_mode == LCD_TOKEN_DISP)
	{
		// 清除单位图标
		LCD_Clean_unit();
		
		// Token 显示时间大于0
		if (scan_token.k_disp_dly)
		{
			// 令牌发生变化
			if (gui_lcd_Event & FLAG_LCD_TOKEN_CHANGE_DISP)
			{
				// Token长度显示
				Down_2shortNum_Reload_up(scan_token.len_x);
				// 输入的Token字符显示
				memset(lcd_displaybuf, 0, 30);
				hex_to_string(scan_token.buf, scan_token.len, lcd_displaybuf);
				if (scan_token.len <= 8)
				{
					Down_Character_Reload_down("%s", lcd_displaybuf);
				}
				else
				{
					Down_Character_Reload_down("%s", lcd_displaybuf + scan_token.len - 8);
				}
				
				gui_lcd_Event &= ~FLAG_LCD_TOKEN_CHANGE_DISP;
			}
		}
		else
		{
			// 时间到了 恢复页面显示
			lcd_disp_mode_recover_disp(Menu_Index);
		}
	}
	
}


/**********************************************************************
**函数原型:	void menu_poweron_process(void)
**函数作用:	显示处理函数-非低功耗模式
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void menu_poweron_process(void)
{
    // 220v上电状态屏幕显示处理
    if (METER_RUNNING_STATUS == 0)
    {
//		// Token输入显示页面
//		menu_token_disp_process();

        carousel_rt_disp();      // 轮显模式实时执行

        // 非全显模式,刷新显示屏寄存器
        if (!METER_LCD_FULL_FLAG)
        {
            // 20ms刷新一次lcd的寄存器数据(50hz)
            if (uw_Delay_lcd_1ms == 0)
            {
                uw_Delay_lcd_1ms = 20;
                Common_LCD_Special();// 同步给屏幕模块显示图标
                LCD_special(); // 特殊符号的显示
                LCD_DISPLAY(); // 20ms刷新一下屏幕(50hz)
            }
        }

        // 当前处于全显且全显时间到
        if (uw_Delay_lcd_full_end_1ms == 0  && METER_LCD_FULL_FLAG)
        {
            METER_LCD_FULL_FLAG = 0;
            lcd_disp_mode_recover_disp(Menu_Index); // 切换到指定页面
        }

        // 轮显模式下, 页面切换时间到
        if (uw_Delay_page_1ms == 0 && (Lcd_disp_mode == LCD_PAGE_DISP))
        {
            // 进入了轮显切屏就回到一级菜单的第一个页面
            menu_level = LCD_MENU_1;
            Menu_Index = 0;
            gui_lcd_Event |= FLAG_LCD_PAGE_DISP_BIT; // 轮显标记置位
        }

        // 菜单界面切换时间到
        if (Lcd_disp_mode == LCD_PAGE_CHANGE)
        {
            if (uw_Delay_page_1ms == 0)
            {
                lcd_disp_mode_recover_disp(Menu_Index); // 切换到指定页面
                LCD_PAGE_COLLECTIONS[Menu_Index].page_display();
                uw_Delay_page_1ms = MENU_PAGE_SWITCH_TIMEOUT; // 重置时间
            }
        }

    }
    // 电池上电状态屏幕处理
    else
    {
        // 临时唤醒状态下屏幕刷新
        if (uw_sleep_wait_1ms != 0)
        {
            // 20ms刷新一次lcd的寄存器数据(50hz)
            if (uw_Delay_lcd_1ms == 0)
            {
                uw_Delay_lcd_1ms = 20;
                LCD_DISPLAY(); // 20ms刷新一下屏幕(50hz)
            }
        }
    }
}

/**********************************************************************
**函数原型:	
**函数作用:	
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
// 定义一个缓冲区存储格式字符串用于存放屏幕显示小数点个数
char screen_point_cnt[5]; 
void screen_transform(void)
{
	sprintf(screen_point_cnt, "%%.%df", MainData.em_special.screen_mode);
}


/********************************************一级菜单********************************************/
/**********************************************************************
**函数原型:	static void LCD_LIST1_ACTIVE_ENERGY_TOTAL_FUN(void)
**函数作用:	有功总功(正向+反向)
************************************************************************/
static void LCD_LIST1_ACTIVE_ENERGY_TOTAL_FUN(void)
{
    float_transform_unround((float)(EM_Read_Module.Energy_Active.Energy_total) / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kWh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST1_ACTIVE_ENERGY_TOTAL_T1_FUN(void)
**函数作用:	T1有功总功(正向+反向)
************************************************************************/
static void LCD_LIST1_ACTIVE_ENERGY_TOTAL_T1_FUN(void)
{
    float_transform_unround((float)(EM_Read_Module.Energy_Active.Energy_total_tariff[E_Tariff_1]) / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kWh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST1_ACTIVE_ENERGY_TOTAL_T2_FUN(void)
**函数作用:	T2有功总功(正向+反向)
************************************************************************/
static void LCD_LIST1_ACTIVE_ENERGY_TOTAL_T2_FUN(void)
{
    float_transform_unround((float)(EM_Read_Module.Energy_Active.Energy_total_tariff[E_Tariff_2]) / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kWh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST1_ACTIVE_ENERGY_TOTAL_T3_FUN(void)
**函数作用:	T3有功总功(正向+反向)
************************************************************************/
static void LCD_LIST1_ACTIVE_ENERGY_TOTAL_T3_FUN(void)
{
    float_transform_unround((float)(EM_Read_Module.Energy_Active.Energy_total_tariff[E_Tariff_3]) / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kWh");
    LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST1_ACTIVE_ENERGY_TOTAL_T4_FUN(void)
**函数作用:	T4有功总功(正向+反向)
************************************************************************/
static void LCD_LIST1_ACTIVE_ENERGY_TOTAL_T4_FUN(void)
{
    float_transform_unround((float)(EM_Read_Module.Energy_Active.Energy_total_tariff[E_Tariff_4]) / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kWh");
    LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST1_ACTIVE_ENERGY_TOTAL_T5_FUN(void)
**函数作用:	T5有功总功(正向+反向)
************************************************************************/
static void LCD_LIST1_ACTIVE_ENERGY_TOTAL_T5_FUN(void)
{
    float_transform_unround((float)(EM_Read_Module.Energy_Active.Energy_total_tariff[E_Tariff_5]) / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kWh");
    LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST1_ACTIVE_ENERGY_TOTAL_T6_FUN(void)
**函数作用:	T6有功总功(正向+反向)
************************************************************************/
static void LCD_LIST1_ACTIVE_ENERGY_TOTAL_T6_FUN(void)
{
    float_transform_unround((float)(EM_Read_Module.Energy_Active.Energy_total_tariff[E_Tariff_6]) / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kWh");
    LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST1_ACTIVE_ENERGY_TOTAL_T7_FUN(void)
**函数作用:	T7有功总功(正向+反向)
************************************************************************/
static void LCD_LIST1_ACTIVE_ENERGY_TOTAL_T7_FUN(void)
{
    float_transform_unround((float)(EM_Read_Module.Energy_Active.Energy_total_tariff[E_Tariff_7]) / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kWh");
    LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST1_ACTIVE_ENERGY_TOTAL_T8_FUN(void)
**函数作用:	T8有功总功(正向+反向)
************************************************************************/
static void LCD_LIST1_ACTIVE_ENERGY_TOTAL_T8_FUN(void)
{
    float_transform_unround((float)(EM_Read_Module.Energy_Active.Energy_total_tariff[E_Tariff_8]) / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kWh");
    LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QI_FUN(void)
**函数作用:	第一象限无功总功(正向)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QI_FUN(void)
{
    float_transform_unround((float)EM_Read_Module.Energy_Reactive.Energy_ALL[E_Q_I].Imp / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QI_T1_FUN(void)
**函数作用:	T1第一象限无功总功(正向)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QI_T1_FUN(void)
{
    float_transform_unround((float)EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_1].Energy[E_Q_I].Imp / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QI_T2_FUN(void)
**函数作用:	T2第一象限无功总功(正向)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QI_T2_FUN(void)
{
    float_transform_unround((float)EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_2].Energy[E_Q_I].Imp / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QI_T3_FUN(void)
**函数作用:	T3第一象限无功总功(正向)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QI_T3_FUN(void)
{
    float_transform_unround((float)EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_3].Energy[E_Q_I].Imp / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QI_T4_FUN(void)
**函数作用:	T4第一象限无功总功(正向)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QI_T4_FUN(void)
{
    float_transform_unround((float)EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_4].Energy[E_Q_I].Imp / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QI_T5_FUN(void)
**函数作用:	T5第一象限无功总功(正向)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QI_T5_FUN(void)
{
    float_transform_unround((float)EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_5].Energy[E_Q_I].Imp / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QI_T6_FUN(void)
**函数作用:	T6第一象限无功总功(正向)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QI_T6_FUN(void)
{
    float_transform_unround((float)EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_6].Energy[E_Q_I].Imp / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QI_T7_FUN(void)
**函数作用:	T7第一象限无功总功(正向)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QI_T7_FUN(void)
{
    float_transform_unround((float)EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_7].Energy[E_Q_I].Imp / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QI_T8_FUN(void)
**函数作用:	T8第一象限无功总功(正向)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QI_T8_FUN(void)
{
    float_transform_unround((float)EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_8].Energy[E_Q_I].Imp / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QII_FUN(void)
**函数作用:	第二象限无功总功(正向)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QII_FUN(void)
{
    float_transform_unround((float)EM_Read_Module.Energy_Reactive.Energy_ALL[E_Q_II].Imp / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QII_T1_FUN(void)
**函数作用:	T1第二象限无功总功(正向)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QII_T1_FUN(void)
{
    float_transform_unround((float)EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_1].Energy[E_Q_II].Imp / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QII_T2_FUN(void)
**函数作用:	T2第二象限无功总功(正向)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QII_T2_FUN(void)
{
    float_transform_unround((float)EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_2].Energy[E_Q_II].Imp / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QII_T3_FUN(void)
**函数作用:	T3第二象限无功总功(正向)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QII_T3_FUN(void)
{
    float_transform_unround((float)EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_3].Energy[E_Q_II].Imp / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QII_T4_FUN(void)
**函数作用:	T4第二象限无功总功(正向)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QII_T4_FUN(void)
{
    float_transform_unround((float)EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_4].Energy[E_Q_II].Imp / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QII_T5_FUN(void)
**函数作用:	T5第二象限无功总功(正向)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QII_T5_FUN(void)
{
    float_transform_unround((float)EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_5].Energy[E_Q_II].Imp / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QII_T6_FUN(void)
**函数作用:	T6第二象限无功总功(正向)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QII_T6_FUN(void)
{
    float_transform_unround((float)EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_6].Energy[E_Q_II].Imp / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QII_T7_FUN(void)
**函数作用:	T7第二象限无功总功(正向)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QII_T7_FUN(void)
{
    float_transform_unround((float)EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_7].Energy[E_Q_II].Imp / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QII_T8_FUN(void)
**函数作用:	T8第二象限无功总功(正向)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QII_T8_FUN(void)
{
    float_transform_unround((float)EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_8].Energy[E_Q_II].Imp / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QIII_FUN(void)
**函数作用:	第三象限无功总功(反向)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QIII_FUN(void)
{
    float_transform_unround((float)EM_Read_Module.Energy_Reactive.Energy_ALL[E_Q_III].Exp / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QIII_T1_FUN(void)
**函数作用:	T1第三象限无功总功(反向)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QIII_T1_FUN(void)
{
    float_transform_unround((float)EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_1].Energy[E_Q_III].Exp / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QIII_T2_FUN(void)
**函数作用:	T2第三象限无功总功(反向)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QIII_T2_FUN(void)
{
    float_transform_unround((float)EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_2].Energy[E_Q_III].Exp / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QIII_T3_FUN(void)
**函数作用:	T3第三象限无功总功(反向)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QIII_T3_FUN(void)
{
    float_transform_unround((float)EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_3].Energy[E_Q_III].Exp / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QIII_T4_FUN(void)
**函数作用:	T4第三象限无功总功(反向)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QIII_T4_FUN(void)
{
    float_transform_unround((float)EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_4].Energy[E_Q_III].Exp / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QIII_T5_FUN(void)
**函数作用:	T5第三象限无功总功(反向)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QIII_T5_FUN(void)
{
    float_transform_unround((float)EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_5].Energy[E_Q_III].Exp / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QIII_T6_FUN(void)
**函数作用:	T6第三象限无功总功(反向)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QIII_T6_FUN(void)
{
    float_transform_unround((float)EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_6].Energy[E_Q_III].Exp / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QIII_T7_FUN(void)
**函数作用:	T7第三象限无功总功(反向)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QIII_T7_FUN(void)
{
    float_transform_unround((float)EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_7].Energy[E_Q_III].Exp / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QIII_T8_FUN(void)
**函数作用:	T8第三象限无功总功(反向)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QIII_T8_FUN(void)
{
    float_transform_unround((float)EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_8].Energy[E_Q_III].Exp / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QIV_FUN(void)
**函数作用:	第四象限无功总功(反向)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QIV_FUN(void)
{
    float_transform_unround((float)EM_Read_Module.Energy_Reactive.Energy_ALL[E_Q_IV].Exp / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QIV_T1_FUN(void)
**函数作用:	T1第四象限无功总功(反向)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QIV_T1_FUN(void)
{
    float_transform_unround((float)EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_1].Energy[E_Q_IV].Exp / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QIV_T2_FUN(void)
**函数作用:	T2第四象限无功总功(反向)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QIV_T2_FUN(void)
{
    float_transform_unround((float)EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_2].Energy[E_Q_IV].Exp / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QIV_T3_FUN(void)
**函数作用:	T3第四象限无功总功(反向)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QIV_T3_FUN(void)
{
    float_transform_unround((float)EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_3].Energy[E_Q_IV].Exp / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QIV_T4_FUN(void)
**函数作用:	T4第四象限无功总功(反向)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QIV_T4_FUN(void)
{
    float_transform_unround((float)EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_4].Energy[E_Q_IV].Exp / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QIV_T5_FUN(void)
**函数作用:	T5第四象限无功总功(反向)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QIV_T5_FUN(void)
{
    float_transform_unround((float)EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_5].Energy[E_Q_IV].Exp / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QIV_T6_FUN(void)
**函数作用:	T6第四象限无功总功(反向)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QIV_T6_FUN(void)
{
    float_transform_unround((float)EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_6].Energy[E_Q_IV].Exp / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QIV_T7_FUN(void)
**函数作用:	T7第四象限无功总功(反向)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QIV_T7_FUN(void)
{
    float_transform_unround((float)EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_7].Energy[E_Q_IV].Exp / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QIV_T8_FUN(void)
**函数作用:	T8第四象限无功总功(反向)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QIV_T8_FUN(void)
{
    float_transform_unround((float)EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_8].Energy[E_Q_IV].Exp / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST1_ACTIVE_ENERGY_TOTAL_HISTORY_FUN(void)
**函数作用:	历史有功总功(正向+反向)(上一个月)
************************************************************************/
static void LCD_LIST1_ACTIVE_ENERGY_TOTAL_HISTORY_FUN(void)
{
    Monthly_FLASH_DATA_T hisdata;
    uint32_t convert;

    // 本月历史数据存入flash
    if (em_his_data_num_index.his_data_num > 0)
    {
        flash_Read((uint8_t*)&hisdata, FLASH_HIS_DATA_ADDR + em_his_data_num_index.his_data_current * FLASH_HIS_DATA_SIZE, FLASH_HIS_DATA_SIZE);
        // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
        convert = DLMS_Convert_data(hisdata.act_energy_all);
        float_transform_unround((float)(convert) / 1000, lcd_displaybuf);
    }
    else
    {
        sprintf(lcd_displaybuf, "%.1f", 0.00);
    }

    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QI_HISTORY_FUN(void)
**函数作用:	历史第一象限无功总功(上一个月)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QI_HISTORY_FUN(void)
{
    Monthly_FLASH_DATA_T hisdata;
    uint32_t convert;

    // 本月历史数据存入flash
    if (em_his_data_num_index.his_data_num > 0)
    {
        flash_Read((uint8_t*)&hisdata, FLASH_HIS_DATA_ADDR + em_his_data_num_index.his_data_current * FLASH_HIS_DATA_SIZE, FLASH_HIS_DATA_SIZE);
        // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
        convert = DLMS_Convert_data(hisdata.for_react_energy_QI);
        float_transform_unround((float)(convert) / 1000, lcd_displaybuf);
    }
    else
    {
        sprintf(lcd_displaybuf, "%.1f", 0.00);
    }

    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QII_HISTORY_FUN(void)
**函数作用:	历史第二象限无功总功(上一个月)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QII_HISTORY_FUN(void)
{
    Monthly_FLASH_DATA_T hisdata;
    uint32_t convert;

    // 本月历史数据存入flash
    if (em_his_data_num_index.his_data_num > 0)
    {
        flash_Read((uint8_t*)&hisdata, FLASH_HIS_DATA_ADDR + em_his_data_num_index.his_data_current * FLASH_HIS_DATA_SIZE, FLASH_HIS_DATA_SIZE);
        // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
        convert = DLMS_Convert_data(hisdata.for_react_energy_QII);
        float_transform_unround((float)(convert) / 1000, lcd_displaybuf);
    }
    else
    {
        sprintf(lcd_displaybuf, "%.1f", 0.00);
    }

    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QIII_HISTORY_FUN(void)
**函数作用:	历史第三象限无功总功(上一个月)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QIII_HISTORY_FUN(void)
{
    Monthly_FLASH_DATA_T hisdata;
    uint32_t convert;

    // 本月历史数据存入flash
    if (em_his_data_num_index.his_data_num > 0)
    {
        flash_Read((uint8_t*)&hisdata, FLASH_HIS_DATA_ADDR + em_his_data_num_index.his_data_current * FLASH_HIS_DATA_SIZE, FLASH_HIS_DATA_SIZE);
        // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
        convert = DLMS_Convert_data(hisdata.reve_react_energy_QIII);
        float_transform_unround((float)(convert) / 1000, lcd_displaybuf);
    }
    else
    {
        sprintf(lcd_displaybuf, "%.1f", 0.00);
    }

    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_QIV_HISTORY_FUN(void)
**函数作用:	历史第四象限无功总功(上一个月)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_QIV_HISTORY_FUN(void)
{
    Monthly_FLASH_DATA_T hisdata;
    uint32_t convert;

    // 本月历史数据存入flash
    if (em_his_data_num_index.his_data_num > 0)
    {
        flash_Read((uint8_t*)&hisdata, FLASH_HIS_DATA_ADDR + em_his_data_num_index.his_data_current * FLASH_HIS_DATA_SIZE, FLASH_HIS_DATA_SIZE);
        // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
        convert = DLMS_Convert_data(hisdata.reve_react_energy_QIV);
        float_transform_unround((float)(convert) / 1000, lcd_displaybuf);
    }
    else
    {
        sprintf(lcd_displaybuf, "%.1f", 0.00);
    }

    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST1_ACTIVE_ENERGY_MAXDEMAND_FUN(void)
**函数作用:	正向有功最大需量(当月)
************************************************************************/
static void LCD_LIST1_ACTIVE_ENERGY_MAXDEMAND_FUN(void)
{
    // 除100 是从计量芯片读出转换系数时保留两位小数 除1000是wh到kwh的单位转换
    // 例如 2.2kwh从计量芯片读出是2200 00w = 2200.00w = 2.2kw
    float_transform_unround((float)demand_record.active_for.power_data.power / 100 / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST1_ACTIVE_ENERGY_MAXDEMAND_DATE_FUN(void)
**函数作用:	正向有功最大需量日期(当月)
************************************************************************/
static void LCD_LIST1_ACTIVE_ENERGY_MAXDEMAND_DATE_FUN(void)
{
    if (demand_record.active_for.power_data.captureTime.value.tm_year != 0)
    {
        sprintf(lcd_displaybuf,
                "%02u-%02u-%02u",
                demand_record.active_for.power_data.captureTime.value.tm_year - 100,
                demand_record.active_for.power_data.captureTime.value.tm_mon + 1,
                demand_record.active_for.power_data.captureTime.value.tm_mday);
    }
    else
    {
        sprintf(lcd_displaybuf, "%02d-%02d-%02d", 0, 0, 0);
    }

    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("");
    LCD_Show_special = LCD_SHOW_CLOCK;
}

/**********************************************************************
**函数原型:	static void LCD_LIST1_ACTIVE_ENERGY_MAXDEMAND_TIME_FUN(void)
**函数作用:	正向有功最大需量时间(当月)
************************************************************************/
static void LCD_LIST1_ACTIVE_ENERGY_MAXDEMAND_TIME_FUN(void)
{
    sprintf(lcd_displaybuf,
            "%02d:%02d:%02d",
            demand_record.active_for.power_data.captureTime.value.tm_hour,
            demand_record.active_for.power_data.captureTime.value.tm_min,
            demand_record.active_for.power_data.captureTime.value.tm_sec);

    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("");
    LCD_Show_special = LCD_SHOW_CLOCK;
}

/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_MAXDEMAND_FUN(void)
**函数作用:	正向无功最大需量(当月)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_MAXDEMAND_FUN(void)
{
    // 除100 是从计量芯片读出转换系数时保留两位小数 除1000是wh到kwh的单位转换
    // 例如 2.2kwh从计量芯片读出是2200 00w = 2200.00w = 2.2kw
    float_transform_unround((float)demand_record.reactive_for.power_data.power / 100 / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_MAXDEMAND_DATE_FUN(void)
**函数作用:	正向无功最大需量日期(当月)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_MAXDEMAND_DATE_FUN(void)
{
    if (demand_record.reactive_for.power_data.captureTime.value.tm_year != 0)
    {
        sprintf(lcd_displaybuf,
                "%02u-%02u-%02u",
                demand_record.reactive_for.power_data.captureTime.value.tm_year - 100,
                demand_record.reactive_for.power_data.captureTime.value.tm_mon + 1,
                demand_record.reactive_for.power_data.captureTime.value.tm_mday);
    }
    else
    {
        sprintf(lcd_displaybuf, "%02d-%02d-%02d", 0, 0, 0);
    }


    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("");
    LCD_Show_special = LCD_SHOW_CLOCK;
}

/**********************************************************************
**函数原型:	static void LCD_LIST1_REACTIVE_ENERGY_MAXDEMAND_TIME_FUN(void)
**函数作用:	正向无功最大需量时间(当月)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_MAXDEMAND_TIME_FUN(void)
{
    sprintf(lcd_displaybuf,
            "%02d:%02d:%02d",
            demand_record.reactive_for.power_data.captureTime.value.tm_hour,
            demand_record.reactive_for.power_data.captureTime.value.tm_min,
            demand_record.reactive_for.power_data.captureTime.value.tm_sec);

    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("");
    LCD_Show_special = LCD_SHOW_CLOCK;
}

/**********************************************************************
**函数原型:	static void LCD_LIST1_ACTIVE_ENERGY_MAXDEMAND_HISTORY_FUN(void)
**函数作用:	历史正向有功最大需量(上个月)
************************************************************************/
static void LCD_LIST1_ACTIVE_ENERGY_MAXDEMAND_HISTORY_FUN(void)
{
    demand_record_T his_record;

    query_his_demanddata(&his_record, 1);

    // 除100 是从计量芯片读出转换系数时保留两位小数 除1000是wh到kwh的单位转换
    // 例如 2.2kwh从计量芯片读出是2200 00w = 2200.00w = 2.2kw
    float_transform_unround((float)his_record.active_for.power_data.power / 100 / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST1_ACTIVE_ENERGY_MAXDEMAND_DATE_HISTORY_FUN(void)
**函数作用:	历史正向有功最大需量日期(上个月)
************************************************************************/
static void LCD_LIST1_ACTIVE_ENERGY_MAXDEMAND_DATE_HISTORY_FUN(void)
{
    demand_record_T his_record;
    query_his_demanddata(&his_record, 1);

    if (his_record.active_for.power_data.captureTime.value.tm_year != 0)
    {
        sprintf(lcd_displaybuf,
                "%02u-%02u-%02u",
                his_record.active_for.power_data.captureTime.value.tm_year - 100,
                his_record.active_for.power_data.captureTime.value.tm_mon + 1,
                his_record.active_for.power_data.captureTime.value.tm_mday);
    }
    else
    {
        sprintf(lcd_displaybuf,
                "%02u-%02u-%02u",
                0,
                0,
                0);
    }


    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("");
    LCD_Show_special = LCD_SHOW_CLOCK;
}

/**********************************************************************
**函数原型:	static void LCD_LIST1_ACTIVE_ENERGY_MAXDEMAND_TIME_HISTORY_FUN(void)
**函数作用:	历史正向有功最大需量时间(上个月)
************************************************************************/
static void LCD_LIST1_ACTIVE_ENERGY_MAXDEMAND_TIME_HISTORY_FUN(void)
{
    demand_record_T his_record;
    query_his_demanddata(&his_record, 1);

    sprintf(lcd_displaybuf,
            "%02u:%02u:%02u",
            his_record.active_for.power_data.captureTime.value.tm_hour,
            his_record.active_for.power_data.captureTime.value.tm_min,
            his_record.active_for.power_data.captureTime.value.tm_sec);

    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("");
    LCD_Show_special = LCD_SHOW_CLOCK;
}

/**********************************************************************
**函数原型:	static void LCD_LIST1_ACTIVE_ENERGY_MAXDEMAND_HISTORY_FUN(void)
**函数作用:	历史正向无功最大需量(上个月)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_MAXDEMAND_HISTORY_FUN(void)
{
    demand_record_T his_record;
    query_his_demanddata(&his_record, 1);
    // 除100 是从计量芯片读出转换系数时保留两位小数 除1000是wh到kwh的单位转换
    // 例如 2.2kwh从计量芯片读出是2200 00w = 2200.00w = 2.2kw
    float_transform_unround((float)his_record.reactive_for.power_data.power / 1000 / 100, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST1_ACTIVE_ENERGY_MAXDEMAND_DATE_HISTORY_FUN(void)
**函数作用:	历史正向无功最大需量日期(上个月)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_MAXDEMAND_DATE_HISTORY_FUN(void)
{
    demand_record_T his_record;
    query_his_demanddata(&his_record, 1);

    if (his_record.reactive_for.power_data.captureTime.value.tm_year != 0)
    {
        sprintf(lcd_displaybuf,
                "%02u-%02u-%02u",
                his_record.reactive_for.power_data.captureTime.value.tm_year - 100,
                his_record.reactive_for.power_data.captureTime.value.tm_mon + 1,
                his_record.reactive_for.power_data.captureTime.value.tm_mday);
    }
    else
    {
        sprintf(lcd_displaybuf,
                "%02u-%02u-%02u",
                0,
                0,
                0);
    }

    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("");
    LCD_Show_special = LCD_SHOW_CLOCK;
}

/**********************************************************************
**函数原型:	static void LCD_LIST1_ACTIVE_ENERGY_MAXDEMAND_TIME_HISTORY_FUN(void)
**函数作用:	历史正向无功最大需量时间(上个月)
************************************************************************/
static void LCD_LIST1_REACTIVE_ENERGY_MAXDEMAND_TIME_HISTORY_FUN(void)
{
    demand_record_T his_record;
    query_his_demanddata(&his_record, 1);
    sprintf(lcd_displaybuf,
            "%02u:%02u:%02u",
            his_record.reactive_for.power_data.captureTime.value.tm_hour,
            his_record.reactive_for.power_data.captureTime.value.tm_min,
            his_record.reactive_for.power_data.captureTime.value.tm_sec);

    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("");
    LCD_Show_special = LCD_SHOW_CLOCK;
}

/********************************************二级菜单********************************************/
/**********************************************************************
**函数原型:	static void LCD_LIST2_VOLT_A_FUN(void)
**函数作用:	A 电压 (瞬时值)(有效值保留两位小数)
************************************************************************/
static void LCD_LIST2_VOLT_A_FUN(void)
{
    sprintf(lcd_displaybuf, "%.2f", ((float)EM_Read_Module.Volt[E_PHS_A] / 100));
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("V");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST2_VOLT_A_FUN(void)
**函数作用:	B 电压 (瞬时值)(有效值保留两位小数)
************************************************************************/
static void LCD_LIST2_VOLT_B_FUN(void)
{
    sprintf(lcd_displaybuf, "%.2f", ((float)EM_Read_Module.Volt[E_PHS_B] / 100));
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("V");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST2_VOLT_A_FUN(void)
**函数作用:	C 电压 (瞬时值)(有效值保留两位小数)
************************************************************************/
static void LCD_LIST2_VOLT_C_FUN(void)
{
    sprintf(lcd_displaybuf, "%.2f", ((float)EM_Read_Module.Volt[E_PHS_C] / 100));
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("V");
    LCD_Show_special = LCD_SHOW_NONE;
}


/**********************************************************************
**函数原型:	static void LCD_LIST2_CURRENT_A_FUN(void)
**函数作用:	A 电流 (瞬时值)(有效值保留三位小数)
************************************************************************/
static void LCD_LIST2_CURRENT_A_FUN(void)
{
    sprintf(lcd_displaybuf, "%.4f", ((float)EM_Read_Module.Current[E_PHS_A] / 1000));
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("A");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST2_CURRENT_B_FUN(void)
**函数作用:	B 电流 (瞬时值)(有效值保留三位小数)
************************************************************************/
static void LCD_LIST2_CURRENT_B_FUN(void)
{
    sprintf(lcd_displaybuf, "%.4f", ((float)EM_Read_Module.Current[E_PHS_B] / 1000));
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("A");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST2_CURRENT_C_FUN(void)
**函数作用:	C 电流 (瞬时值)(有效值保留三位小数)
************************************************************************/
static void LCD_LIST2_CURRENT_C_FUN(void)
{
    sprintf(lcd_displaybuf, "%.4f", ((float)EM_Read_Module.Current[E_PHS_C] / 1000));
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("A");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST2_TOTAL_ACTIVE_POWER_FUN(void)
**函数作用:	有功总功率 (瞬时值)(有效值保留两位小数单位是W)
************************************************************************/
static void LCD_LIST2_TOTAL_ACTIVE_POWER_FUN(void)
{
    sprintf(lcd_displaybuf, "%.2f", ((float)EM_Read_Module.EnergyP[E_PHS_ALL] / 100));
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("W");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST2_TOTAL_REACTIVE_POWER_FUN(void)
**函数作用:	无功总功率 (瞬时值)
************************************************************************/
static void LCD_LIST2_TOTAL_REACTIVE_POWER_FUN(void)
{
    sprintf(lcd_displaybuf, "%.2f", ((float)EM_Read_Module.EnergyQ[E_PHS_ALL] / 100));
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("VAR");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST2_POWERFACTOR_FUN(void)
**函数作用:	有功功率因数 (瞬时值)
************************************************************************/
static void LCD_LIST2_POWERFACTOR_FUN(void)
{
    sprintf(lcd_displaybuf, "%.2f", ((float)EM_Read_Module.PF[E_PHS_ALL] / 1000));
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("");
    LCD_Show_special = LCD_SHOW_COS;
}

/**********************************************************************
**函数原型:	static void LCD_LIST2_POWERFACTOR_FUN(void)
**函数作用:	无功功率因数 (瞬时值)
************************************************************************/
static void LCD_LIST2_POWERFACTOR_1_FUN(void)
{
    sprintf(lcd_displaybuf, "%.2f", ((float)EM_Read_Module.PF_REACTIVE[E_PHS_ALL] / 1000));
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("");
    LCD_Show_special = LCD_SHOW_COS;
}

/**********************************************************************
**函数原型:	static void LCD_LIST2_FREQ_FUN(void)
**函数作用:	频率(瞬时值)
************************************************************************/
static void LCD_LIST2_FREQ_FUN(void)
{
    sprintf(lcd_displaybuf, "%.2f", (float)EM_Read_Module.Freq[E_PHS_ALL] / 100);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("HZ");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST2_BATTERY_VOLTAGE_FUN(void)
**函数作用:	电池电压值
************************************************************************/
static void LCD_LIST2_BATTERY_VOLTAGE_FUN(void)
{
    sprintf(lcd_displaybuf, "%.2f", bat_volt);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("v");
    LCD_Show_special = LCD_SHOW_NONE;
}

/********************************************三级菜单********************************************/
/**********************************************************************
**函数原型:	static void LCD_LIST3_ACTIVE_ENERGY_POSITIVE_FUN(void)
**函数作用:	正向有功总功
************************************************************************/
static void LCD_LIST3_ACTIVE_ENERGY_POSITIVE_FUN(void)
{
    float_transform_unround(((float)EM_Read_Module.Energy_Active.Energy_ALL.Imp / 1000), lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_ACTIVE_ENERGY_POSITIVE_T1_FUN(void)
**函数作用:	T1正向有功总功
************************************************************************/
static void LCD_LIST3_ACTIVE_ENERGY_POSITIVE_T1_FUN(void)
{
    float_transform_unround(((float)EM_Read_Module.Energy_Active.Energy_ALL_Tariff[E_Tariff_1].Imp / 1000), lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_ACTIVE_ENERGY_POSITIVE_T2_FUN(void)
**函数作用:	T2正向有功总功
************************************************************************/
static void LCD_LIST3_ACTIVE_ENERGY_POSITIVE_T2_FUN(void)
{
    float_transform_unround(((float)EM_Read_Module.Energy_Active.Energy_ALL_Tariff[E_Tariff_2].Imp / 1000), lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_ACTIVE_ENERGY_POSITIVE_T3_FUN(void)
**函数作用:	T3正向有功总功
************************************************************************/
static void LCD_LIST3_ACTIVE_ENERGY_POSITIVE_T3_FUN(void)
{
    float_transform_unround(((float)EM_Read_Module.Energy_Active.Energy_ALL_Tariff[E_Tariff_3].Imp / 1000), lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_ACTIVE_ENERGY_OPPOSITIVE_FUN(void)
**函数作用:	反向有功总功
************************************************************************/
static void LCD_LIST3_ACTIVE_ENERGY_OPPOSITIVE_FUN(void)
{
    float_transform_unround(((float)EM_Read_Module.Energy_Active.Energy_ALL.Exp / 1000), lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_ACTIVE_ENERGY_OPPOSITIVE_T1_FUN(void)
**函数作用:	T1反向有功总功
************************************************************************/
static void LCD_LIST3_ACTIVE_ENERGY_OPPOSITIVE_T1_FUN(void)
{
    float_transform_unround(((float)EM_Read_Module.Energy_Active.Energy_ALL_Tariff[E_Tariff_1].Exp / 1000), lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_ACTIVE_ENERGY_OPPOSITIVE_T2_FUN(void)
**函数作用:	T2反向有功总功
************************************************************************/
static void LCD_LIST3_ACTIVE_ENERGY_OPPOSITIVE_T2_FUN(void)
{
    float_transform_unround(((float)EM_Read_Module.Energy_Active.Energy_ALL_Tariff[E_Tariff_2].Exp / 1000), lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_ACTIVE_ENERGY_OPPOSITIVE_T3_FUN(void)
**函数作用:	T3反向有功总功
************************************************************************/
static void LCD_LIST3_ACTIVE_ENERGY_OPPOSITIVE_T3_FUN(void)
{
    float_transform_unround(((float)EM_Read_Module.Energy_Active.Energy_ALL_Tariff[E_Tariff_3].Exp / 1000), lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_REACTIVE_ENERGY_POSITIVE_FUN(void)
**函数作用:	正向无功总功
************************************************************************/
static void LCD_LIST3_REACTIVE_ENERGY_POSITIVE_FUN(void)
{
    float_transform_unround((float)(EM_Read_Module.Energy_Reactive.Energy_ALL[E_Q_I].Imp +
                                    EM_Read_Module.Energy_Reactive.Energy_ALL[E_Q_II].Imp +
                                    EM_Read_Module.Energy_Reactive.Energy_ALL[E_Q_III].Imp +
                                    EM_Read_Module.Energy_Reactive.Energy_ALL[E_Q_IV].Imp ) / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_REACTIVE_ENERGY_POSITIVE_T1_FUN(void)
**函数作用:	T1正向无功总功
************************************************************************/
static void LCD_LIST3_REACTIVE_ENERGY_POSITIVE_T1_FUN(void)
{
    float_transform_unround((float)(EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_1].Energy[E_Q_I].Imp +
                                    EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_1].Energy[E_Q_II].Imp +
                                    EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_1].Energy[E_Q_III].Imp +
                                    EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_1].Energy[E_Q_IV].Imp ) / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_REACTIVE_ENERGY_POSITIVE_T2_FUN(void)
**函数作用:	T2正向无功总功
************************************************************************/
static void LCD_LIST3_REACTIVE_ENERGY_POSITIVE_T2_FUN(void)
{
    float_transform_unround((float)(EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_2].Energy[E_Q_I].Imp +
                                    EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_2].Energy[E_Q_II].Imp +
                                    EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_2].Energy[E_Q_III].Imp +
                                    EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_2].Energy[E_Q_IV].Imp ) / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_REACTIVE_ENERGY_POSITIVE_T3_FUN(void)
**函数作用:	T3正向无功总功
************************************************************************/
static void LCD_LIST3_REACTIVE_ENERGY_POSITIVE_T3_FUN(void)
{
    float_transform_unround((float)(EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_3].Energy[E_Q_I].Imp +
                                    EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_3].Energy[E_Q_II].Imp +
                                    EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_3].Energy[E_Q_III].Imp +
                                    EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_3].Energy[E_Q_IV].Imp ) / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_REACTIVE_ENERGY_OPPOSITIVE_FUN(void)
**函数作用:	反向无功总功
************************************************************************/
static void LCD_LIST3_REACTIVE_ENERGY_OPPOSITIVE_FUN(void)
{
    float_transform_unround((float)(EM_Read_Module.Energy_Reactive.Energy_ALL[E_Q_I].Exp +
                                    EM_Read_Module.Energy_Reactive.Energy_ALL[E_Q_II].Exp +
                                    EM_Read_Module.Energy_Reactive.Energy_ALL[E_Q_III].Exp +
                                    EM_Read_Module.Energy_Reactive.Energy_ALL[E_Q_IV].Exp ) / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_REACTIVE_ENERGY_POSITIVE_T1_FUN(void)
**函数作用:	T1反向无功总功
************************************************************************/
static void LCD_LIST3_REACTIVE_ENERGY_OPPOSITIVE_T1_FUN(void)
{
    float_transform_unround((float)(EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_1].Energy[E_Q_I].Exp +
                                    EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_1].Energy[E_Q_II].Exp +
                                    EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_1].Energy[E_Q_III].Exp +
                                    EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_1].Energy[E_Q_IV].Exp ) / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_REACTIVE_ENERGY_POSITIVE_T2_FUN(void)
**函数作用:	T2反向无功总功
************************************************************************/
static void LCD_LIST3_REACTIVE_ENERGY_OPPOSITIVE_T2_FUN(void)
{
    float_transform_unround((float)(EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_2].Energy[E_Q_I].Exp +
                                    EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_2].Energy[E_Q_II].Exp +
                                    EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_2].Energy[E_Q_III].Exp +
                                    EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_2].Energy[E_Q_IV].Exp ) / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_REACTIVE_ENERGY_POSITIVE_T3_FUN(void)
**函数作用:	T3反向无功总功
************************************************************************/
static void LCD_LIST3_REACTIVE_ENERGY_OPPOSITIVE_T3_FUN(void)
{
    float_transform_unround((float)(EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_3].Energy[E_Q_I].Exp +
                                    EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_3].Energy[E_Q_II].Exp +
                                    EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_3].Energy[E_Q_III].Exp +
                                    EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_3].Energy[E_Q_IV].Exp ) / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}


// 历史数据
// 过去一个月
/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_1ST_ACT_ENERGY_POSITIVE_FUN(void)
**函数作用:	过去历史一个月正向有功总功
************************************************************************/
static void LCD_LIST3_HIS_1ST_ACT_ENERGY_POSITIVE_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 1);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_act_energy);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_1ST_ACT_ENERGY_POSITIVE_T1_FUN(void)
**函数作用:	过去历史一个月T1正向有功总功
************************************************************************/
static void LCD_LIST3_HIS_1ST_ACT_ENERGY_POSITIVE_T1_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 1);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_act_energy_r1);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_1ST_ACT_ENERGY_POSITIVE_T2_FUN(void)
**函数作用:	过去历史一个月T2正向有功总功
************************************************************************/
static void LCD_LIST3_HIS_1ST_ACT_ENERGY_POSITIVE_T2_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 1);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_act_energy_r2);
    float_transform_unround((float)convert	/ 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_1ST_ACT_ENERGY_POSITIVE_T3_FUN(void)
**函数作用:	过去历史一个月T3正向有功总功
************************************************************************/
static void LCD_LIST3_HIS_1ST_ACT_ENERGY_POSITIVE_T3_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 1);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_act_energy_r3);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_1ST_ACT_ENERGY_OPPOSITIVE_FUN(void)
**函数作用:	过去历史一个月反向有功总功
************************************************************************/
static void LCD_LIST3_HIS_1ST_ACT_ENERGY_OPPOSITIVE_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 1);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_act_energy);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_1ST_ACT_ENERGY_OPPOSITIVE_T1_FUN(void)
**函数作用:	过去历史一个月T1反向有功总功
************************************************************************/
static void LCD_LIST3_HIS_1ST_ACT_ENERGY_OPPOSITIVE_T1_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 1);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_act_energy_r1);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_1ST_ACT_ENERGY_OPPOSITIVE_T2_FUN(void)
**函数作用:	过去历史一个月T2反向有功总功
************************************************************************/
static void LCD_LIST3_HIS_1ST_ACT_ENERGY_OPPOSITIVE_T2_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 1);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_act_energy_r2);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_1ST_ACT_ENERGY_OPPOSITIVE_T3_FUN(void)
**函数作用:	过去历史一个月T3反向有功总功
************************************************************************/
static void LCD_LIST3_HIS_1ST_ACT_ENERGY_OPPOSITIVE_T3_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 1);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_act_energy_r3);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_1ST_REACT_ENERGY_POSITIVE_FUN(void)
**函数作用:	过去历史一个月正向无功总功
************************************************************************/
static void LCD_LIST3_HIS_1ST_REACT_ENERGY_POSITIVE_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 1);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_react_energy_all);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_1ST_REACT_ENERGY_POSITIVE_T1_FUN(void)
**函数作用:	过去历史一个月T1正向无功总功
************************************************************************/
static void LCD_LIST3_HIS_1ST_REACT_ENERGY_POSITIVE_T1_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 1);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_react_energy_r1);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_1ST_REACT_ENERGY_POSITIVE_T2_FUN(void)
**函数作用:	过去历史一个月T2正向无功总功
************************************************************************/
static void LCD_LIST3_HIS_1ST_REACT_ENERGY_POSITIVE_T2_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 1);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_react_energy_r2);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_1ST_REACT_ENERGY_POSITIVE_T3_FUN(void)
**函数作用:	过去历史一个月T3正向无功总功
************************************************************************/
static void LCD_LIST3_HIS_1ST_REACT_ENERGY_POSITIVE_T3_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 1);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_react_energy_r3);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_1ST_REACT_ENERGY_OPPOSITIVE_FUN(void)
**函数作用:	过去历史一个月反向无功总功
************************************************************************/
static void LCD_LIST3_HIS_1ST_REACT_ENERGY_OPPOSITIVE_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 1);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_react_energy_all);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_1ST_REACT_ENERGY_OPPOSITIVE_T1_FUN(void)
**函数作用:	过去历史一个月T1反向无功总功
************************************************************************/
static void LCD_LIST3_HIS_1ST_REACT_ENERGY_OPPOSITIVE_T1_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 1);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_react_energy_r1);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_1ST_REACT_ENERGY_OPPOSITIVE_T2_FUN(void)
**函数作用:	过去历史一个月T2反向无功总功
************************************************************************/
static void LCD_LIST3_HIS_1ST_REACT_ENERGY_OPPOSITIVE_T2_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 1);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_react_energy_r2);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_1ST_REACT_ENERGY_OPPOSITIVE_T3_FUN(void)
**函数作用:	过去历史一个月T3反向无功总功
************************************************************************/
static void LCD_LIST3_HIS_1ST_REACT_ENERGY_OPPOSITIVE_T3_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 1);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_react_energy_r3);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}
// 过去两个月
/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_2ST_ACT_ENERGY_POSITIVE_FUN(void)
**函数作用:	过去历史两个月正向有功总功
************************************************************************/
static void LCD_LIST3_HIS_2ST_ACT_ENERGY_POSITIVE_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 2);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_act_energy);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_2ST_ACT_ENERGY_POSITIVE_T1_FUN(void)
**函数作用:	过去历史两个月T1正向有功总功
************************************************************************/
static void LCD_LIST3_HIS_2ST_ACT_ENERGY_POSITIVE_T1_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 2);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_act_energy_r1);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_2ST_ACT_ENERGY_POSITIVE_T2_FUN(void)
**函数作用:	过去历史两个月T2正向有功总功
************************************************************************/
static void LCD_LIST3_HIS_2ST_ACT_ENERGY_POSITIVE_T2_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 2);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_act_energy_r2);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_2ST_ACT_ENERGY_POSITIVE_T3_FUN(void)
**函数作用:	过去历史两个月T3正向有功总功
************************************************************************/
static void LCD_LIST3_HIS_2ST_ACT_ENERGY_POSITIVE_T3_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 2);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_act_energy_r3);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_2ST_ACT_ENERGY_OPPOSITIVE_FUN(void)
**函数作用:	过去历史两个月反向有功总功
************************************************************************/
static void LCD_LIST3_HIS_2ST_ACT_ENERGY_OPPOSITIVE_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 2);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_act_energy);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_2ST_ACT_ENERGY_OPPOSITIVE_T1_FUN(void)
**函数作用:	过去历史两个月T1反向有功总功
************************************************************************/
static void LCD_LIST3_HIS_2ST_ACT_ENERGY_OPPOSITIVE_T1_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 2);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_act_energy_r1);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_2ST_ACT_ENERGY_OPPOSITIVE_T2_FUN(void)
**函数作用:	过去历史两个月T2反向有功总功
************************************************************************/
static void LCD_LIST3_HIS_2ST_ACT_ENERGY_OPPOSITIVE_T2_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 2);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_act_energy_r2);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_2ST_ACT_ENERGY_OPPOSITIVE_T3_FUN(void)
**函数作用:	过去历史两个月T3反向有功总功
************************************************************************/
static void LCD_LIST3_HIS_2ST_ACT_ENERGY_OPPOSITIVE_T3_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 2);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_act_energy_r3);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_2ST_REACT_ENERGY_POSITIVE_FUN(void)
**函数作用:	过去历史两个月正向无功总功
************************************************************************/
static void LCD_LIST3_HIS_2ST_REACT_ENERGY_POSITIVE_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 2);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_react_energy_all);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_2ST_REACT_ENERGY_POSITIVE_T1_FUN(void)
**函数作用:	过去历史两个月T1正向无功总功
************************************************************************/
static void LCD_LIST3_HIS_2ST_REACT_ENERGY_POSITIVE_T1_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 2);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_react_energy_r1);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_2ST_REACT_ENERGY_POSITIVE_T2_FUN(void)
**函数作用:	过去历史两个月T2正向无功总功
************************************************************************/
static void LCD_LIST3_HIS_2ST_REACT_ENERGY_POSITIVE_T2_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 2);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_react_energy_r2);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_2ST_REACT_ENERGY_POSITIVE_T3_FUN(void)
**函数作用:	过去历史两个月T3正向无功总功
************************************************************************/
static void LCD_LIST3_HIS_2ST_REACT_ENERGY_POSITIVE_T3_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 2);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_react_energy_r3);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_2ST_REACT_ENERGY_OPPOSITIVE_FUN(void)
**函数作用:	过去历史两个月反向无功总功
************************************************************************/
static void LCD_LIST3_HIS_2ST_REACT_ENERGY_OPPOSITIVE_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 2);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_react_energy_all);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_2ST_REACT_ENERGY_OPPOSITIVE_T1_FUN(void)
**函数作用:	过去历史两个月T1反向无功总功
************************************************************************/
static void LCD_LIST3_HIS_2ST_REACT_ENERGY_OPPOSITIVE_T1_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 2);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_react_energy_r1);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_2ST_REACT_ENERGY_OPPOSITIVE_T2_FUN(void)
**函数作用:	过去历史两个月T2反向无功总功
************************************************************************/
static void LCD_LIST3_HIS_2ST_REACT_ENERGY_OPPOSITIVE_T2_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 2);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_react_energy_r2);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_2ST_REACT_ENERGY_OPPOSITIVE_T3_FUN(void)
**函数作用:	过去历史两个月T3反向无功总功
************************************************************************/
static void LCD_LIST3_HIS_2ST_REACT_ENERGY_OPPOSITIVE_T3_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 2);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_react_energy_r3);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

// 过去三个月
/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_3ST_ACT_ENERGY_POSITIVE_FUN(void)
**函数作用:	过去历史三个月正向有功总功
************************************************************************/
static void LCD_LIST3_HIS_3ST_ACT_ENERGY_POSITIVE_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 3);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_act_energy);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_3ST_ACT_ENERGY_POSITIVE_T1_FUN(void)
**函数作用:	过去历史三个月T1正向有功总功
************************************************************************/
static void LCD_LIST3_HIS_3ST_ACT_ENERGY_POSITIVE_T1_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 3);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_act_energy_r1);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_3ST_ACT_ENERGY_POSITIVE_T2_FUN(void)
**函数作用:	过去历史三个月T2正向有功总功
************************************************************************/
static void LCD_LIST3_HIS_3ST_ACT_ENERGY_POSITIVE_T2_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 3);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_act_energy_r2);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_3ST_ACT_ENERGY_POSITIVE_T3_FUN(void)
**函数作用:	过去历史三个月T3正向有功总功
************************************************************************/
static void LCD_LIST3_HIS_3ST_ACT_ENERGY_POSITIVE_T3_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 3);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_act_energy_r3);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_3ST_ACT_ENERGY_OPPOSITIVE_FUN(void)
**函数作用:	过去历史三个月反向有功总功
************************************************************************/
static void LCD_LIST3_HIS_3ST_ACT_ENERGY_OPPOSITIVE_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 3);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_act_energy);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_3ST_ACT_ENERGY_OPPOSITIVE_T1_FUN(void)
**函数作用:	过去历史三个月T1反向有功总功
************************************************************************/
static void LCD_LIST3_HIS_3ST_ACT_ENERGY_OPPOSITIVE_T1_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 3);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_act_energy_r1);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_3ST_ACT_ENERGY_OPPOSITIVE_T2_FUN(void)
**函数作用:	过去历史三个月T2反向有功总功
************************************************************************/
static void LCD_LIST3_HIS_3ST_ACT_ENERGY_OPPOSITIVE_T2_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 3);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_act_energy_r2);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_3ST_ACT_ENERGY_OPPOSITIVE_T3_FUN(void)
**函数作用:	过去历史三个月T3反向有功总功
************************************************************************/
static void LCD_LIST3_HIS_3ST_ACT_ENERGY_OPPOSITIVE_T3_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 3);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_act_energy_r3);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_3ST_REACT_ENERGY_POSITIVE_FUN(void)
**函数作用:	过去历史三个月正向无功总功
************************************************************************/
static void LCD_LIST3_HIS_3ST_REACT_ENERGY_POSITIVE_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 3);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_react_energy_all);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_3ST_REACT_ENERGY_POSITIVE_T1_FUN(void)
**函数作用:	过去历史三个月T1正向无功总功
************************************************************************/
static void LCD_LIST3_HIS_3ST_REACT_ENERGY_POSITIVE_T1_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 3);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_react_energy_r1);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_3ST_REACT_ENERGY_POSITIVE_T2_FUN(void)
**函数作用:	过去历史三个月T2正向无功总功
************************************************************************/
static void LCD_LIST3_HIS_3ST_REACT_ENERGY_POSITIVE_T2_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 3);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_react_energy_r2);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_3ST_REACT_ENERGY_POSITIVE_T3_FUN(void)
**函数作用:	过去历史三个月T3正向无功总功
************************************************************************/
static void LCD_LIST3_HIS_3ST_REACT_ENERGY_POSITIVE_T3_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 3);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_react_energy_r3);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_3ST_REACT_ENERGY_OPPOSITIVE_FUN(void)
**函数作用:	过去历史三个月T2正向无功总功
************************************************************************/
static void LCD_LIST3_HIS_3ST_REACT_ENERGY_OPPOSITIVE_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 3);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_react_energy_all);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_3ST_REACT_ENERGY_OPPOSITIVE_T1_FUN(void)
**函数作用:	过去历史三个月T1反向无功总功
************************************************************************/
static void LCD_LIST3_HIS_3ST_REACT_ENERGY_OPPOSITIVE_T1_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 3);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_react_energy_r1);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_3ST_REACT_ENERGY_OPPOSITIVE_T2_FUN(void)
**函数作用:	过去历史三个月T2反向无功总功
************************************************************************/
static void LCD_LIST3_HIS_3ST_REACT_ENERGY_OPPOSITIVE_T2_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 3);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_react_energy_r2);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_3ST_REACT_ENERGY_OPPOSITIVE_T3_FUN(void)
**函数作用:	过去历史三个月T3反向无功总功
************************************************************************/
static void LCD_LIST3_HIS_3ST_REACT_ENERGY_OPPOSITIVE_T3_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 3);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_react_energy_r3);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}
// 过去四个月
/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_4ST_ACT_ENERGY_POSITIVE_FUN(void)
**函数作用:	过去历史四个月正向有功总功
************************************************************************/
static void LCD_LIST3_HIS_4ST_ACT_ENERGY_POSITIVE_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 4);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_act_energy);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_4ST_ACT_ENERGY_POSITIVE_T1_FUN(void)
**函数作用:	过去历史四个月T1正向有功总功
************************************************************************/
static void LCD_LIST3_HIS_4ST_ACT_ENERGY_POSITIVE_T1_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 4);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_act_energy_r1);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_4ST_ACT_ENERGY_POSITIVE_T2_FUN(void)
**函数作用:	过去历史四个月T2正向有功总功
************************************************************************/
static void LCD_LIST3_HIS_4ST_ACT_ENERGY_POSITIVE_T2_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 4);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_act_energy_r2);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_4ST_ACT_ENERGY_POSITIVE_T3_FUN(void)
**函数作用:	过去历史四个月T3正向有功总功
************************************************************************/
static void LCD_LIST3_HIS_4ST_ACT_ENERGY_POSITIVE_T3_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 4);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_act_energy_r3);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_4ST_ACT_ENERGY_OPPOSITIVE_FUN(void)
**函数作用:	过去历史四个月反向有功总功
************************************************************************/
static void LCD_LIST3_HIS_4ST_ACT_ENERGY_OPPOSITIVE_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 4);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_act_energy);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_4ST_ACT_ENERGY_OPPOSITIVE_T1_FUN(void)
**函数作用:	过去历史四个月T1反向有功总功
************************************************************************/
static void LCD_LIST3_HIS_4ST_ACT_ENERGY_OPPOSITIVE_T1_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 4);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_act_energy_r1);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_4ST_ACT_ENERGY_OPPOSITIVE_T2_FUN(void)
**函数作用:	过去历史四个月T2反向有功总功
************************************************************************/
static void LCD_LIST3_HIS_4ST_ACT_ENERGY_OPPOSITIVE_T2_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 4);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_act_energy_r2);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_4ST_ACT_ENERGY_OPPOSITIVE_T3_FUN(void)
**函数作用:	过去历史四个月T3反向有功总功
************************************************************************/
static void LCD_LIST3_HIS_4ST_ACT_ENERGY_OPPOSITIVE_T3_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 4);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_act_energy_r3);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_4ST_REACT_ENERGY_POSITIVE_FUN(void)
**函数作用:	过去历史四个月正向无功总功
************************************************************************/
static void LCD_LIST3_HIS_4ST_REACT_ENERGY_POSITIVE_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 4);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_react_energy_all);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_4ST_REACT_ENERGY_POSITIVE_T1_FUN(void)
**函数作用:	过去历史四个月T1正向无功总功
************************************************************************/
static void LCD_LIST3_HIS_4ST_REACT_ENERGY_POSITIVE_T1_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 4);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_react_energy_r1);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_4ST_REACT_ENERGY_POSITIVE_T2_FUN(void)
**函数作用:	过去历史四个月T2正向无功总功
************************************************************************/
static void LCD_LIST3_HIS_4ST_REACT_ENERGY_POSITIVE_T2_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 4);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_react_energy_r2);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_4ST_REACT_ENERGY_POSITIVE_T3_FUN(void)
**函数作用:	过去历史四个月T3正向无功总功
************************************************************************/
static void LCD_LIST3_HIS_4ST_REACT_ENERGY_POSITIVE_T3_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 4);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_react_energy_r3);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_4ST_REACT_ENERGY_OPPOSITIVE_FUN(void)
**函数作用:	过去历史四个月T2正向无功总功
************************************************************************/
static void LCD_LIST3_HIS_4ST_REACT_ENERGY_OPPOSITIVE_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 4);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_react_energy_all);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_4ST_REACT_ENERGY_OPPOSITIVE_T1_FUN(void)
**函数作用:	过去历史四个月T1反向无功总功
************************************************************************/
static void LCD_LIST3_HIS_4ST_REACT_ENERGY_OPPOSITIVE_T1_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 4);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_react_energy_r1);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_4ST_REACT_ENERGY_OPPOSITIVE_T2_FUN(void)
**函数作用:	过去历史四个月T2反向无功总功
************************************************************************/
static void LCD_LIST3_HIS_4ST_REACT_ENERGY_OPPOSITIVE_T2_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 4);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_react_energy_r2);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_4ST_REACT_ENERGY_OPPOSITIVE_T3_FUN(void)
**函数作用:	过去历史四个月T3反向无功总功
************************************************************************/
static void LCD_LIST3_HIS_4ST_REACT_ENERGY_OPPOSITIVE_T3_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 4);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_react_energy_r3);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}
// 过去五个月
/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_5ST_ACT_ENERGY_POSITIVE_FUN(void)
**函数作用:	过去历史五个月正向有功总功
************************************************************************/
static void LCD_LIST3_HIS_5ST_ACT_ENERGY_POSITIVE_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 5);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_act_energy);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_5ST_ACT_ENERGY_POSITIVE_T1_FUN(void)
**函数作用:	过去历史五个月T1正向有功总功
************************************************************************/
static void LCD_LIST3_HIS_5ST_ACT_ENERGY_POSITIVE_T1_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 5);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_act_energy_r1);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_5ST_ACT_ENERGY_POSITIVE_T2_FUN(void)
**函数作用:	过去历史五个月T2正向有功总功
************************************************************************/
static void LCD_LIST3_HIS_5ST_ACT_ENERGY_POSITIVE_T2_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 5);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_act_energy_r2);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_5ST_ACT_ENERGY_POSITIVE_T3_FUN(void)
**函数作用:	过去历史五个月T3正向有功总功
************************************************************************/
static void LCD_LIST3_HIS_5ST_ACT_ENERGY_POSITIVE_T3_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 5);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_act_energy_r3);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_5ST_ACT_ENERGY_OPPOSITIVE_FUN(void)
**函数作用:	过去历史五个月反向有功总功
************************************************************************/
static void LCD_LIST3_HIS_5ST_ACT_ENERGY_OPPOSITIVE_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 5);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_act_energy);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_5ST_ACT_ENERGY_OPPOSITIVE_T1_FUN(void)
**函数作用:	过去历史五个月T1反向有功总功
************************************************************************/
static void LCD_LIST3_HIS_5ST_ACT_ENERGY_OPPOSITIVE_T1_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 5);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_act_energy_r1);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_5ST_ACT_ENERGY_OPPOSITIVE_T2_FUN(void)
**函数作用:	过去历史五个月T2反向有功总功
************************************************************************/
static void LCD_LIST3_HIS_5ST_ACT_ENERGY_OPPOSITIVE_T2_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 5);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_act_energy_r2);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_5ST_ACT_ENERGY_OPPOSITIVE_T3_FUN(void)
**函数作用:	过去历史五个月T3反向有功总功
************************************************************************/
static void LCD_LIST3_HIS_5ST_ACT_ENERGY_OPPOSITIVE_T3_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 5);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_act_energy_r3);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_5ST_REACT_ENERGY_POSITIVE_FUN(void)
**函数作用:	过去历史五个月正向无功总功
************************************************************************/
static void LCD_LIST3_HIS_5ST_REACT_ENERGY_POSITIVE_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 5);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_react_energy_all);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_5ST_REACT_ENERGY_POSITIVE_T1_FUN(void)
**函数作用:	过去历史五个月T1正向无功总功
************************************************************************/
static void LCD_LIST3_HIS_5ST_REACT_ENERGY_POSITIVE_T1_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 5);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_react_energy_r1);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_5ST_REACT_ENERGY_POSITIVE_T2_FUN(void)
**函数作用:	过去历史五个月T2正向无功总功
************************************************************************/
static void LCD_LIST3_HIS_5ST_REACT_ENERGY_POSITIVE_T2_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 5);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_react_energy_r2);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_5ST_REACT_ENERGY_POSITIVE_T3_FUN(void)
**函数作用:	过去历史五个月T3正向无功总功
************************************************************************/
static void LCD_LIST3_HIS_5ST_REACT_ENERGY_POSITIVE_T3_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 5);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_react_energy_r3);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_5ST_REACT_ENERGY_OPPOSITIVE_FUN(void)
**函数作用:	过去历史五个月T2正向无功总功
************************************************************************/
static void LCD_LIST3_HIS_5ST_REACT_ENERGY_OPPOSITIVE_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 5);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_react_energy_all);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_5ST_REACT_ENERGY_OPPOSITIVE_T1_FUN(void)
**函数作用:	过去历史五个月T1反向无功总功
************************************************************************/
static void LCD_LIST3_HIS_5ST_REACT_ENERGY_OPPOSITIVE_T1_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 5);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_react_energy_r1);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_5ST_REACT_ENERGY_OPPOSITIVE_T2_FUN(void)
**函数作用:	过去历史五个月T2反向无功总功
************************************************************************/
static void LCD_LIST3_HIS_5ST_REACT_ENERGY_OPPOSITIVE_T2_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 5);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_react_energy_r2);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_5ST_REACT_ENERGY_OPPOSITIVE_T3_FUN(void)
**函数作用:	过去历史五个月T3反向无功总功
************************************************************************/
static void LCD_LIST3_HIS_5ST_REACT_ENERGY_OPPOSITIVE_T3_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 5);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_react_energy_r3);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}
// 过去六个月
/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_6ST_ACT_ENERGY_POSITIVE_FUN(void)
**函数作用:	过去历史六个月正向有功总功
************************************************************************/
static void LCD_LIST3_HIS_6ST_ACT_ENERGY_POSITIVE_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 6);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_act_energy);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_6ST_ACT_ENERGY_POSITIVE_T1_FUN(void)
**函数作用:	过去历史六个月T1正向有功总功
************************************************************************/
static void LCD_LIST3_HIS_6ST_ACT_ENERGY_POSITIVE_T1_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 6);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_act_energy_r1);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_6ST_ACT_ENERGY_POSITIVE_T2_FUN(void)
**函数作用:	过去历史六个月T2正向有功总功
************************************************************************/
static void LCD_LIST3_HIS_6ST_ACT_ENERGY_POSITIVE_T2_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 6);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_act_energy_r2);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_6ST_ACT_ENERGY_POSITIVE_T3_FUN(void)
**函数作用:	过去历史六个月T3正向有功总功
************************************************************************/
static void LCD_LIST3_HIS_6ST_ACT_ENERGY_POSITIVE_T3_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 6);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_act_energy_r3);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_6ST_ACT_ENERGY_OPPOSITIVE_FUN(void)
**函数作用:	过去历史六个月反向有功总功
************************************************************************/
static void LCD_LIST3_HIS_6ST_ACT_ENERGY_OPPOSITIVE_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 6);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_act_energy);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_6ST_ACT_ENERGY_OPPOSITIVE_T1_FUN(void)
**函数作用:	过去历史六个月T1反向有功总功
************************************************************************/
static void LCD_LIST3_HIS_6ST_ACT_ENERGY_OPPOSITIVE_T1_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 6);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_act_energy_r1);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_6ST_ACT_ENERGY_OPPOSITIVE_T2_FUN(void)
**函数作用:	过去历史六个月T2反向有功总功
************************************************************************/
static void LCD_LIST3_HIS_6ST_ACT_ENERGY_OPPOSITIVE_T2_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 6);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_act_energy_r2);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_6ST_ACT_ENERGY_OPPOSITIVE_T3_FUN(void)
**函数作用:	过去历史六个月T3反向有功总功
************************************************************************/
static void LCD_LIST3_HIS_6ST_ACT_ENERGY_OPPOSITIVE_T3_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 6);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_act_energy_r3);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_6ST_REACT_ENERGY_POSITIVE_FUN(void)
**函数作用:	过去历史六个月正向无功总功
************************************************************************/
static void LCD_LIST3_HIS_6ST_REACT_ENERGY_POSITIVE_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 6);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_react_energy_all);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_6ST_REACT_ENERGY_POSITIVE_T1_FUN(void)
**函数作用:	过去历史六个月T1正向无功总功
************************************************************************/
static void LCD_LIST3_HIS_6ST_REACT_ENERGY_POSITIVE_T1_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 6);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_react_energy_r1);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_6ST_REACT_ENERGY_POSITIVE_T2_FUN(void)
**函数作用:	过去历史六个月T2正向无功总功
************************************************************************/
static void LCD_LIST3_HIS_6ST_REACT_ENERGY_POSITIVE_T2_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 6);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_react_energy_r2);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_6ST_REACT_ENERGY_POSITIVE_T3_FUN(void)
**函数作用:	过去历史六个月T3正向无功总功
************************************************************************/
static void LCD_LIST3_HIS_6ST_REACT_ENERGY_POSITIVE_T3_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 6);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.for_react_energy_r3);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_6ST_REACT_ENERGY_OPPOSITIVE_FUN(void)
**函数作用:	过去历史六个月T2正向无功总功
************************************************************************/
static void LCD_LIST3_HIS_6ST_REACT_ENERGY_OPPOSITIVE_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 6);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_react_energy_all);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_6ST_REACT_ENERGY_OPPOSITIVE_T1_FUN(void)
**函数作用:	过去历史六个月T1反向无功总功
************************************************************************/
static void LCD_LIST3_HIS_6ST_REACT_ENERGY_OPPOSITIVE_T1_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 6);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_react_energy_r1);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_6ST_REACT_ENERGY_OPPOSITIVE_T2_FUN(void)
**函数作用:	过去历史六个月T2反向无功总功
************************************************************************/
static void LCD_LIST3_HIS_6ST_REACT_ENERGY_OPPOSITIVE_T2_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 6);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_react_energy_r2);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST3_HIS_6ST_REACT_ENERGY_OPPOSITIVE_T3_FUN(void)
**函数作用:	过去历史六个月T3反向无功总功
************************************************************************/
static void LCD_LIST3_HIS_6ST_REACT_ENERGY_OPPOSITIVE_T3_FUN(void)
{
    Monthly_FLASH_DATA_T his_data;
    uint32_t convert;
    query_his_data(&his_data, 6);
    // 历史数据是从DLMS协议捕获的,不能直接用需要做转换处理
    convert = DLMS_Convert_data(his_data.reve_react_energy_r3);
    float_transform_unround((float)convert / 1000, lcd_displaybuf);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kvarH");
    LCD_Show_special = LCD_SHOW_NONE;
}
/******************************************** 四级菜单 ********************************************/
/**********************************************************************
**函数原型:	static void LCD_LIST4_METER_BALANCE_FUN(void)
**函数作用:	余量显示
************************************************************************/
static void LCD_LIST4_METER_BALANCE_FUN(void)
{	
	if (Meter_STS_Info.charge_type == PROCESS_CREDIT)
	{
		float_transform_unround(Meter_STS_Info.credit.current_credit, lcd_displaybuf);
		Down_Character_Reload_uint("kwh");
	}
	else if (Meter_STS_Info.charge_type == PROCESS_CURRENCY)
	{
		float_transform_unround(Meter_STS_Info.currency.current_currency, lcd_displaybuf);
		Down_Character_Reload_uint("");
	}
	Down_Character_Reload_down(lcd_displaybuf);
	Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
	LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST4_CT_FUN(void)
**函数作用:	CT倍比 电流
************************************************************************/
static void LCD_LIST4_CT_FUN(void)
{
	sprintf(lcd_displaybuf, "%.2f", MainData.em_special.CT_multiple.CT);
	Down_Character_Reload_down(lcd_displaybuf);
	Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
	Down_Character_Reload_uint("");
	LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST4_PT_FUN(void)
**函数作用:	PT倍比 电压
************************************************************************/
static void LCD_LIST4_PT_FUN(void)
{
	sprintf(lcd_displaybuf, "%.2f", MainData.em_special.CT_multiple.PT);
	Down_Character_Reload_down(lcd_displaybuf);
	Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
	Down_Character_Reload_uint("");
	LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST4_DATE_FUN(void)
**函数作用:	表内日期
************************************************************************/
static void LCD_LIST4_DATE_FUN(void)
{

    snprintf(lcd_displaybuf, 9, "%02d-%02d-%02d", clock1.time.value.tm_year - 100,
             clock1.time.value.tm_mon + 1,
             clock1.time.value.tm_mday);



    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("");
    LCD_Show_special = LCD_SHOW_CLOCK;
}

/**********************************************************************
**函数原型:	static void LCD_LIST4_TIME(void)
**函数作用:	表内时间
************************************************************************/
static void LCD_LIST4_TIME_FUN(void)
{
    snprintf(lcd_displaybuf, 9, "%02d:%02d:%02d", clock1.time.value.tm_hour,
             clock1.time.value.tm_min,
             clock1.time.value.tm_sec);

//	sprintf(lcd_displaybuf, "%02d:%02d:%02d", 0,0,0);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("");
    LCD_Show_special = LCD_SHOW_CLOCK;
}

/**********************************************************************
**函数原型:	static void LCD_LIST4_METER_NUM_1_FUN(void)
**函数作用:	表号显示
************************************************************************/
static void LCD_LIST4_METER_NUM_1_FUN(void)
{
    FCpyTMem((uint8_t*)lcd_displaybuf, MainData.meter_info.meter_num, 8);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST4_METER_NUM_2_FUN(void)
**函数作用:	表号显示
************************************************************************/
static void LCD_LIST4_METER_NUM_2_FUN(void)
{
    memset(lcd_displaybuf, ' ', sizeof(lcd_displaybuf));
    memcpy(&lcd_displaybuf, &MainData.meter_info.meter_num[8], 4);
    Down_Character_Reload_down(lcd_displaybuf);
    Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("");
    LCD_Show_special = LCD_SHOW_NONE;
}

/**********************************************************************
**函数原型:	static void LCD_LIST4_POWERLIMIT_FUN(void)
**函数作用:	过载功率页面显示
************************************************************************/
static void LCD_LIST4_POWERLIMIT_FUN(void)
{
	sprintf(lcd_displaybuf, "%.2f", Meter_STS_Info.Tamper_Config.Tamper_Config_OverPower);
	Down_Character_Reload_down(lcd_displaybuf);
	Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
	Down_Character_Reload_uint("");
	LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST4_TARIFF_CNT_FUN(void)
**函数作用:	费率个数的页面显示
************************************************************************/
static void LCD_LIST4_TARIFF_CNT_FUN(void)
{
	sprintf(lcd_displaybuf, "%d", MainData.tariff_info.traffic_nums);
	Down_Character_Reload_down(lcd_displaybuf);
	Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
	Down_Character_Reload_uint("");
	LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST4_TARIFF_T1_FUN(void)
**函数作用:	T1费率起始时间的页面显示
************************************************************************/
static void LCD_LIST4_TARIFF_T1_FUN(void)
{
	sprintf(lcd_displaybuf, "%02d:00:00", MainData.tariff_info.time_line1);
	Down_Character_Reload_down(lcd_displaybuf);
	Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
	Down_Character_Reload_uint("");
	LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST4_TARIFF_T2_FUN(void)
**函数作用:	T2费率起始时间的页面显示
************************************************************************/
static void LCD_LIST4_TARIFF_T2_FUN(void)
{
	sprintf(lcd_displaybuf, "%02d:00:00", MainData.tariff_info.time_line2);
	Down_Character_Reload_down(lcd_displaybuf);
	Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
	Down_Character_Reload_uint("");
	LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST4_TARIFF_T3_FUN(void)
**函数作用:	T3费率起始时间的页面显示
************************************************************************/
static void LCD_LIST4_TARIFF_T3_FUN(void)
{
	sprintf(lcd_displaybuf, "%02d:00:00", MainData.tariff_info.time_line3);
	Down_Character_Reload_down(lcd_displaybuf);
	Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
	Down_Character_Reload_uint("");
	LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST4_TARIFF_T4_FUN(void)
**函数作用:	T4费率起始时间的页面显示
************************************************************************/
static void LCD_LIST4_TARIFF_T4_FUN(void)
{
	sprintf(lcd_displaybuf, "%02d:00:00", MainData.tariff_info.time_line4);
	Down_Character_Reload_down(lcd_displaybuf);
	Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
	Down_Character_Reload_uint("");
	LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST4_TARIFF_T5_FUN(void)
**函数作用:	T5费率起始时间的页面显示
************************************************************************/
static void LCD_LIST4_TARIFF_T5_FUN(void)
{
	sprintf(lcd_displaybuf, "%02d:00:00", MainData.tariff_info.time_line5);
	Down_Character_Reload_down(lcd_displaybuf);
	Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
	Down_Character_Reload_uint("");
	LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST4_TARIFF_T6_FUN(void)
**函数作用:	T6费率起始时间的页面显示
************************************************************************/
static void LCD_LIST4_TARIFF_T6_FUN(void)
{
	sprintf(lcd_displaybuf, "%02d:00:00", MainData.tariff_info.time_line6);
	Down_Character_Reload_down(lcd_displaybuf);
	Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
	Down_Character_Reload_uint("");
	LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST4_TARIFF_T7_FUN(void)
**函数作用:	T7费率起始时间的页面显示
************************************************************************/
static void LCD_LIST4_TARIFF_T7_FUN(void)
{
	sprintf(lcd_displaybuf, "%02d:00:00", MainData.tariff_info.time_line7);
	Down_Character_Reload_down(lcd_displaybuf);
	Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
	Down_Character_Reload_uint("");
	LCD_Show_special = LCD_SHOW_NONE;
}
/**********************************************************************
**函数原型:	static void LCD_LIST4_TARIFF_T8_FUN(void)
**函数作用:	T8费率起始时间的页面显示
************************************************************************/
static void LCD_LIST4_TARIFF_T8_FUN(void)
{
	sprintf(lcd_displaybuf, "%02d:00:00", MainData.tariff_info.time_line8);
	Down_Character_Reload_down(lcd_displaybuf);
	Down_Character_Reload_up(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
	Down_Character_Reload_uint("");
	LCD_Show_special = LCD_SHOW_NONE;
}




/*****************************************************************************************************
 **** @brief   : LCD界面分配表
 ******************************************************************************************************/
const lcd_page_fun_t LCD_PAGE_COLLECTIONS[] =
{
    /******************************************** 一级菜单 ********************************************/
    {.level = LCD_MENU_1, .page = LCD_LIST1_ACTIVE_ENERGY_TOTAL, .coding = "15.8.0", .page_display = LCD_LIST1_ACTIVE_ENERGY_TOTAL_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_ACTIVE_ENERGY_TOTAL_T1, .coding = "15.8.1", .page_display = LCD_LIST1_ACTIVE_ENERGY_TOTAL_T1_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_ACTIVE_ENERGY_TOTAL_T2, .coding = "15.8.2", .page_display = LCD_LIST1_ACTIVE_ENERGY_TOTAL_T2_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_ACTIVE_ENERGY_TOTAL_T3, .coding = "15.8.3", .page_display = LCD_LIST1_ACTIVE_ENERGY_TOTAL_T3_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_ACTIVE_ENERGY_TOTAL_T4, .coding = "15.8.4", .page_display = LCD_LIST1_ACTIVE_ENERGY_TOTAL_T4_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_ACTIVE_ENERGY_TOTAL_T5, .coding = "15.8.5", .page_display = LCD_LIST1_ACTIVE_ENERGY_TOTAL_T5_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_ACTIVE_ENERGY_TOTAL_T6, .coding = "15.8.6", .page_display = LCD_LIST1_ACTIVE_ENERGY_TOTAL_T6_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_ACTIVE_ENERGY_TOTAL_T7, .coding = "15.8.7", .page_display = LCD_LIST1_ACTIVE_ENERGY_TOTAL_T7_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_ACTIVE_ENERGY_TOTAL_T8, .coding = "15.8.8", .page_display = LCD_LIST1_ACTIVE_ENERGY_TOTAL_T8_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
	
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QI, .coding = "5.8.0", .page_display = LCD_LIST1_REACTIVE_ENERGY_QI_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QI_T1, .coding = "5.8.1", .page_display = LCD_LIST1_REACTIVE_ENERGY_QI_T1_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QI_T2, .coding = "5.8.2", .page_display = LCD_LIST1_REACTIVE_ENERGY_QI_T2_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QI_T3, .coding = "5.8.3", .page_display = LCD_LIST1_REACTIVE_ENERGY_QI_T3_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QI_T4, .coding = "5.8.4", .page_display = LCD_LIST1_REACTIVE_ENERGY_QI_T4_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QI_T5, .coding = "5.8.5", .page_display = LCD_LIST1_REACTIVE_ENERGY_QI_T5_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QI_T6, .coding = "5.8.6", .page_display = LCD_LIST1_REACTIVE_ENERGY_QI_T6_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QI_T7, .coding = "5.8.7", .page_display = LCD_LIST1_REACTIVE_ENERGY_QI_T7_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QI_T8, .coding = "5.8.8", .page_display = LCD_LIST1_REACTIVE_ENERGY_QI_T8_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
	
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QII, .coding = "6.8.0", .page_display = LCD_LIST1_REACTIVE_ENERGY_QII_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QII_T1, .coding = "6.8.1", .page_display = LCD_LIST1_REACTIVE_ENERGY_QII_T1_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QII_T2, .coding = "6.8.2", .page_display = LCD_LIST1_REACTIVE_ENERGY_QII_T2_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QII_T3, .coding = "6.8.3", .page_display = LCD_LIST1_REACTIVE_ENERGY_QII_T3_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QII_T1, .coding = "6.8.4", .page_display = LCD_LIST1_REACTIVE_ENERGY_QII_T4_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QII_T2, .coding = "6.8.5", .page_display = LCD_LIST1_REACTIVE_ENERGY_QII_T5_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QII_T3, .coding = "6.8.6", .page_display = LCD_LIST1_REACTIVE_ENERGY_QII_T6_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QII_T1, .coding = "6.8.7", .page_display = LCD_LIST1_REACTIVE_ENERGY_QII_T7_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QII_T2, .coding = "6.8.8", .page_display = LCD_LIST1_REACTIVE_ENERGY_QII_T8_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
	
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QIII, .coding = "7.8.0", .page_display = LCD_LIST1_REACTIVE_ENERGY_QIII_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QIII_T1, .coding = "7.8.1", .page_display = LCD_LIST1_REACTIVE_ENERGY_QIII_T1_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QIII_T2, .coding = "7.8.2", .page_display = LCD_LIST1_REACTIVE_ENERGY_QIII_T2_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QIII_T3, .coding = "7.8.3", .page_display = LCD_LIST1_REACTIVE_ENERGY_QIII_T3_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QIII_T1, .coding = "7.8.4", .page_display = LCD_LIST1_REACTIVE_ENERGY_QIII_T4_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QIII_T2, .coding = "7.8.5", .page_display = LCD_LIST1_REACTIVE_ENERGY_QIII_T5_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QIII_T3, .coding = "7.8.6", .page_display = LCD_LIST1_REACTIVE_ENERGY_QIII_T6_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QIII_T1, .coding = "7.8.7", .page_display = LCD_LIST1_REACTIVE_ENERGY_QIII_T7_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QIII_T2, .coding = "7.8.8", .page_display = LCD_LIST1_REACTIVE_ENERGY_QIII_T8_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},

    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QIV, .coding = "8.8.0", .page_display = LCD_LIST1_REACTIVE_ENERGY_QIV_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QIV_T1, .coding = "8.8.1", .page_display = LCD_LIST1_REACTIVE_ENERGY_QIV_T1_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QIV_T2, .coding = "8.8.2", .page_display = LCD_LIST1_REACTIVE_ENERGY_QIV_T2_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QIV_T3, .coding = "8.8.3", .page_display = LCD_LIST1_REACTIVE_ENERGY_QIV_T3_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QIV_T1, .coding = "8.8.4", .page_display = LCD_LIST1_REACTIVE_ENERGY_QIV_T4_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QIV_T2, .coding = "8.8.5", .page_display = LCD_LIST1_REACTIVE_ENERGY_QIV_T5_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QIV_T3, .coding = "8.8.6", .page_display = LCD_LIST1_REACTIVE_ENERGY_QIV_T6_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QIV_T1, .coding = "8.8.7", .page_display = LCD_LIST1_REACTIVE_ENERGY_QIV_T7_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QIV_T2, .coding = "8.8.8", .page_display = LCD_LIST1_REACTIVE_ENERGY_QIV_T8_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},

    {.level = LCD_MENU_1, .page = LCD_LIST1_ACTIVE_ENERGY_TOTAL_HISTORY, .coding = "15.8.0.1", .page_display = LCD_LIST1_ACTIVE_ENERGY_TOTAL_HISTORY_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QI_HISTORY, .coding = "5.8.0.1", .page_display = LCD_LIST1_REACTIVE_ENERGY_QI_HISTORY_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QII_HISTORY, .coding = "6.8.0.1", .page_display = LCD_LIST1_REACTIVE_ENERGY_QII_HISTORY_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QIII_HISTORY, .coding = "7.8.0.1", .page_display = LCD_LIST1_REACTIVE_ENERGY_QIII_HISTORY_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_QIV_HISTORY, .coding = "8.8.0.1", .page_display = LCD_LIST1_REACTIVE_ENERGY_QIV_HISTORY_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},

    {.level = LCD_MENU_1, .page = LCD_LIST1_ACTIVE_ENERGY_MAXDEMAND, .coding = "1.6.0", .page_display = LCD_LIST1_ACTIVE_ENERGY_MAXDEMAND_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_ACTIVE_ENERGY_MAXDEMAND_DATE, .coding = "1.6.0", .page_display = LCD_LIST1_ACTIVE_ENERGY_MAXDEMAND_DATE_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_ACTIVE_ENERGY_MAXDEMAND_TIME, .coding = "1.6.0", .page_display = LCD_LIST1_ACTIVE_ENERGY_MAXDEMAND_TIME_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},

    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_MAXDEMAND, .coding = "3.6.0", .page_display = LCD_LIST1_REACTIVE_ENERGY_MAXDEMAND_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_MAXDEMAND_DATE, .coding = "3.6.0", .page_display = LCD_LIST1_REACTIVE_ENERGY_MAXDEMAND_DATE_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_MAXDEMAND_TIME, .coding = "3.6.0", .page_display = LCD_LIST1_REACTIVE_ENERGY_MAXDEMAND_TIME_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},

    {.level = LCD_MENU_1, .page = LCD_LIST1_ACTIVE_ENERGY_MAXDEMAND_HISTORY, .coding = "1.6.0.1", .page_display = LCD_LIST1_ACTIVE_ENERGY_MAXDEMAND_HISTORY_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_ACTIVE_ENERGY_MAXDEMAND_DATE_HISTORY, .coding = "1.6.0.1", .page_display = LCD_LIST1_ACTIVE_ENERGY_MAXDEMAND_DATE_HISTORY_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_ACTIVE_ENERGY_MAXDEMAND_TIME_HISTORY, .coding = "1.6.0.1", .page_display = LCD_LIST1_ACTIVE_ENERGY_MAXDEMAND_TIME_HISTORY_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},

    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_MAXDEMAND_HISTORY, .coding = "3.6.0.1", .page_display = LCD_LIST1_REACTIVE_ENERGY_MAXDEMAND_HISTORY_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_MAXDEMAND_DATE_HISTORY, .coding = "3.6.0.1", .page_display = LCD_LIST1_REACTIVE_ENERGY_MAXDEMAND_DATE_HISTORY_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_1, .page = LCD_LIST1_REACTIVE_ENERGY_MAXDEMAND_TIME_HISTORY, .coding = "3.6.0.1", .page_display = LCD_LIST1_REACTIVE_ENERGY_MAXDEMAND_TIME_HISTORY_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},

    /******************************************** 二级菜单 ********************************************/
    {.level = LCD_MENU_2, .page = LCD_LIST2_VOLT_A, .coding = "32.7.0", .page_display = LCD_LIST2_VOLT_A_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_2, .page = LCD_LIST2_VOLT_B, .coding = "52.7.0", .page_display = LCD_LIST2_VOLT_B_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_2, .page = LCD_LIST2_VOLT_C, .coding = "72.7.0", .page_display = LCD_LIST2_VOLT_C_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},

    {.level = LCD_MENU_2, .page = LCD_LIST2_CURRENT_A, .coding = "31.7.0", .page_display = LCD_LIST2_CURRENT_A_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_2, .page = LCD_LIST2_CURRENT_B, .coding = "51.7.0", .page_display = LCD_LIST2_CURRENT_B_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_2, .page = LCD_LIST2_CURRENT_C, .coding = "71.7.0", .page_display = LCD_LIST2_CURRENT_C_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},

    {.level = LCD_MENU_2, .page = LCD_LIST2_TOTAL_ACTIVE_POWER, .coding = "15.7.0", .page_display = LCD_LIST2_TOTAL_ACTIVE_POWER_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_2, .page = LCD_LIST2_TOTAL_REACTIVE_POWER, .coding = "3.7.0", .page_display = LCD_LIST2_TOTAL_REACTIVE_POWER_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_2, .page = LCD_LIST2_POWERFACTOR, .coding = "13.7.0", .page_display = LCD_LIST2_POWERFACTOR_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_2, .page = LCD_LIST2_POWERFACTOR_1, .coding = "13.7.1", .page_display = LCD_LIST2_POWERFACTOR_1_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_2, .page = LCD_LIST2_FREQ, .coding = "14.7.0", .page_display = LCD_LIST2_FREQ_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_2, .page = LCD_LIST2_BATTERY_VOLTAGE, .coding = "96.6.3", .page_display = LCD_LIST2_BATTERY_VOLTAGE_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},

    /******************************************** 三级菜单 ********************************************/
    {.level = LCD_MENU_3, .page = LCD_LIST3_ACTIVE_ENERGY_POSITIVE, .coding = "1.8.0", .page_display = LCD_LIST3_ACTIVE_ENERGY_POSITIVE_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_ACTIVE_ENERGY_POSITIVE_T1, .coding = "1.8.1", .page_display = LCD_LIST3_ACTIVE_ENERGY_POSITIVE_T1_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_ACTIVE_ENERGY_POSITIVE_T2, .coding = "1.8.2", .page_display = LCD_LIST3_ACTIVE_ENERGY_POSITIVE_T2_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_ACTIVE_ENERGY_POSITIVE_T3, .coding = "1.8.3", .page_display = LCD_LIST3_ACTIVE_ENERGY_POSITIVE_T3_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},

    {.level = LCD_MENU_3, .page = LCD_LIST3_ACTIVE_ENERGY_OPPOSITIVE, .coding = "2.8.0", .page_display = LCD_LIST3_ACTIVE_ENERGY_OPPOSITIVE_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_ACTIVE_ENERGY_OPPOSITIVE_T1, .coding = "2.8.1", .page_display = LCD_LIST3_ACTIVE_ENERGY_OPPOSITIVE_T1_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_ACTIVE_ENERGY_OPPOSITIVE_T2, .coding = "2.8.2", .page_display = LCD_LIST3_ACTIVE_ENERGY_OPPOSITIVE_T2_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_ACTIVE_ENERGY_OPPOSITIVE_T3, .coding = "2.8.3", .page_display = LCD_LIST3_ACTIVE_ENERGY_OPPOSITIVE_T3_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},

    {.level = LCD_MENU_3, .page = LCD_LIST3_REACTIVE_ENERGY_POSITIVE, .coding = "3.8.0", .page_display = LCD_LIST3_REACTIVE_ENERGY_POSITIVE_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_REACTIVE_ENERGY_POSITIVE_T1, .coding = "3.8.1", .page_display = LCD_LIST3_REACTIVE_ENERGY_POSITIVE_T1_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_REACTIVE_ENERGY_POSITIVE_T2, .coding = "3.8.2", .page_display = LCD_LIST3_REACTIVE_ENERGY_POSITIVE_T2_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_REACTIVE_ENERGY_POSITIVE_T3, .coding = "3.8.3", .page_display = LCD_LIST3_REACTIVE_ENERGY_POSITIVE_T3_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},

    {.level = LCD_MENU_3, .page = LCD_LIST3_REACTIVE_ENERGY_OPPOSITIVE, .coding = "4.8.0", .page_display = LCD_LIST3_REACTIVE_ENERGY_OPPOSITIVE_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_REACTIVE_ENERGY_OPPOSITIVE_T1, .coding = "4.8.1", .page_display = LCD_LIST3_REACTIVE_ENERGY_OPPOSITIVE_T1_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_REACTIVE_ENERGY_OPPOSITIVE_T2, .coding = "4.8.2", .page_display = LCD_LIST3_REACTIVE_ENERGY_OPPOSITIVE_T2_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_REACTIVE_ENERGY_OPPOSITIVE_T3, .coding = "4.8.3", .page_display = LCD_LIST3_REACTIVE_ENERGY_OPPOSITIVE_T3_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},

    // 历史记录
    // 过去一个月
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_1ST_ACT_ENERGY_POSITIVE, .coding = "1.8.0.1", .page_display = LCD_LIST3_HIS_1ST_ACT_ENERGY_POSITIVE_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_1ST_ACT_ENERGY_POSITIVE_T1, .coding = "1.8.1.1", .page_display = LCD_LIST3_HIS_1ST_ACT_ENERGY_POSITIVE_T1_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_1ST_ACT_ENERGY_POSITIVE_T2, .coding = "1.8.2.1", .page_display = LCD_LIST3_HIS_1ST_ACT_ENERGY_POSITIVE_T2_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_1ST_ACT_ENERGY_POSITIVE_T3, .coding = "1.8.3.1", .page_display = LCD_LIST3_HIS_1ST_ACT_ENERGY_POSITIVE_T3_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},

    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_1ST_ACT_ENERGY_OPPOSITIVE, .coding = "2.8.0.1", .page_display = LCD_LIST3_HIS_1ST_ACT_ENERGY_OPPOSITIVE_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_1ST_ACT_ENERGY_OPPOSITIVE_T1, .coding = "2.8.1.1", .page_display = LCD_LIST3_HIS_1ST_ACT_ENERGY_OPPOSITIVE_T1_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_1ST_ACT_ENERGY_OPPOSITIVE_T2, .coding = "2.8.2.1", .page_display = LCD_LIST3_HIS_1ST_ACT_ENERGY_OPPOSITIVE_T2_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_1ST_ACT_ENERGY_OPPOSITIVE_T3, .coding = "2.8.3.1", .page_display = LCD_LIST3_HIS_1ST_ACT_ENERGY_OPPOSITIVE_T3_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},

    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_1ST_REACT_ENERGY_POSITIVE, .coding = "3.8.0.1", .page_display = LCD_LIST3_HIS_1ST_REACT_ENERGY_POSITIVE_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_1ST_REACT_ENERGY_POSITIVE_T1, .coding = "3.8.1.1", .page_display = LCD_LIST3_HIS_1ST_REACT_ENERGY_POSITIVE_T1_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_1ST_REACT_ENERGY_POSITIVE_T2, .coding = "3.8.2.1", .page_display = LCD_LIST3_HIS_1ST_REACT_ENERGY_POSITIVE_T2_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_1ST_REACT_ENERGY_POSITIVE_T3, .coding = "3.8.3.1", .page_display = LCD_LIST3_HIS_1ST_REACT_ENERGY_POSITIVE_T3_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},

    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_1ST_REACT_ENERGY_OPPOSITIVE, .coding = "4.8.0.1", .page_display = LCD_LIST3_HIS_1ST_REACT_ENERGY_OPPOSITIVE_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_1ST_REACT_ENERGY_OPPOSITIVE_T1, .coding = "4.8.1.1", .page_display = LCD_LIST3_HIS_1ST_REACT_ENERGY_OPPOSITIVE_T1_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_1ST_REACT_ENERGY_OPPOSITIVE_T2, .coding = "4.8.2.1", .page_display = LCD_LIST3_HIS_1ST_REACT_ENERGY_OPPOSITIVE_T2_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_1ST_REACT_ENERGY_OPPOSITIVE_T3, .coding = "4.8.3.1", .page_display = LCD_LIST3_HIS_1ST_REACT_ENERGY_OPPOSITIVE_T3_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},

    // 过去两个月
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_2ST_ACT_ENERGY_POSITIVE, .coding = "1.8.0.2", .page_display = LCD_LIST3_HIS_2ST_ACT_ENERGY_POSITIVE_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_2ST_ACT_ENERGY_POSITIVE_T1, .coding = "1.8.1.2", .page_display = LCD_LIST3_HIS_2ST_ACT_ENERGY_POSITIVE_T1_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_2ST_ACT_ENERGY_POSITIVE_T2, .coding = "1.8.2.2", .page_display = LCD_LIST3_HIS_2ST_ACT_ENERGY_POSITIVE_T2_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_2ST_ACT_ENERGY_POSITIVE_T3, .coding = "1.8.3.2", .page_display = LCD_LIST3_HIS_2ST_ACT_ENERGY_POSITIVE_T3_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},

    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_2ST_ACT_ENERGY_OPPOSITIVE, .coding = "2.8.0.2", .page_display = LCD_LIST3_HIS_2ST_ACT_ENERGY_OPPOSITIVE_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_2ST_ACT_ENERGY_OPPOSITIVE_T1, .coding = "2.8.1.2", .page_display = LCD_LIST3_HIS_2ST_ACT_ENERGY_OPPOSITIVE_T1_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_2ST_ACT_ENERGY_OPPOSITIVE_T2, .coding = "2.8.2.2", .page_display = LCD_LIST3_HIS_2ST_ACT_ENERGY_OPPOSITIVE_T2_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_2ST_ACT_ENERGY_OPPOSITIVE_T3, .coding = "2.8.3.2", .page_display = LCD_LIST3_HIS_2ST_ACT_ENERGY_OPPOSITIVE_T3_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},

    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_2ST_REACT_ENERGY_POSITIVE, .coding = "3.8.0.2", .page_display = LCD_LIST3_HIS_2ST_REACT_ENERGY_POSITIVE_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_2ST_REACT_ENERGY_POSITIVE_T1, .coding = "3.8.1.2", .page_display = LCD_LIST3_HIS_2ST_REACT_ENERGY_POSITIVE_T1_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_2ST_REACT_ENERGY_POSITIVE_T2, .coding = "3.8.2.2", .page_display = LCD_LIST3_HIS_2ST_REACT_ENERGY_POSITIVE_T2_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_2ST_REACT_ENERGY_POSITIVE_T3, .coding = "3.8.3.2", .page_display = LCD_LIST3_HIS_2ST_REACT_ENERGY_POSITIVE_T3_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},

    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_2ST_REACT_ENERGY_OPPOSITIVE, .coding = "4.8.0.2", .page_display = LCD_LIST3_HIS_2ST_REACT_ENERGY_OPPOSITIVE_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_2ST_REACT_ENERGY_OPPOSITIVE_T1, .coding = "4.8.1.2", .page_display = LCD_LIST3_HIS_2ST_REACT_ENERGY_OPPOSITIVE_T1_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_2ST_REACT_ENERGY_OPPOSITIVE_T2, .coding = "4.8.2.2", .page_display = LCD_LIST3_HIS_2ST_REACT_ENERGY_OPPOSITIVE_T2_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_2ST_REACT_ENERGY_OPPOSITIVE_T3, .coding = "4.8.3.2", .page_display = LCD_LIST3_HIS_2ST_REACT_ENERGY_OPPOSITIVE_T3_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},

    // 过去三个月
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_3ST_ACT_ENERGY_POSITIVE, .coding = "1.8.0.3", .page_display = LCD_LIST3_HIS_3ST_ACT_ENERGY_POSITIVE_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_3ST_ACT_ENERGY_POSITIVE_T1, .coding = "1.8.1.3", .page_display = LCD_LIST3_HIS_3ST_ACT_ENERGY_POSITIVE_T1_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_3ST_ACT_ENERGY_POSITIVE_T2, .coding = "1.8.2.3", .page_display = LCD_LIST3_HIS_3ST_ACT_ENERGY_POSITIVE_T2_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_3ST_ACT_ENERGY_POSITIVE_T3, .coding = "1.8.3.3", .page_display = LCD_LIST3_HIS_3ST_ACT_ENERGY_POSITIVE_T3_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},

    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_3ST_ACT_ENERGY_OPPOSITIVE, .coding = "2.8.0.3", .page_display = LCD_LIST3_HIS_3ST_ACT_ENERGY_OPPOSITIVE_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_3ST_ACT_ENERGY_OPPOSITIVE_T1, .coding = "2.8.1.3", .page_display = LCD_LIST3_HIS_3ST_ACT_ENERGY_OPPOSITIVE_T1_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_3ST_ACT_ENERGY_OPPOSITIVE_T2, .coding = "2.8.2.3", .page_display = LCD_LIST3_HIS_3ST_ACT_ENERGY_OPPOSITIVE_T2_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_3ST_ACT_ENERGY_OPPOSITIVE_T3, .coding = "2.8.3.3", .page_display = LCD_LIST3_HIS_3ST_ACT_ENERGY_OPPOSITIVE_T3_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},

    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_3ST_REACT_ENERGY_POSITIVE, .coding = "3.8.0.3", .page_display = LCD_LIST3_HIS_3ST_REACT_ENERGY_POSITIVE_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_3ST_REACT_ENERGY_POSITIVE_T1, .coding = "3.8.1.3", .page_display = LCD_LIST3_HIS_3ST_REACT_ENERGY_POSITIVE_T1_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_3ST_REACT_ENERGY_POSITIVE_T2, .coding = "3.8.2.3", .page_display = LCD_LIST3_HIS_3ST_REACT_ENERGY_POSITIVE_T2_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_3ST_REACT_ENERGY_POSITIVE_T3, .coding = "3.8.3.3", .page_display = LCD_LIST3_HIS_3ST_REACT_ENERGY_POSITIVE_T3_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},

    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_3ST_REACT_ENERGY_OPPOSITIVE, .coding = "4.8.0.3", .page_display = LCD_LIST3_HIS_3ST_REACT_ENERGY_OPPOSITIVE_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_3ST_REACT_ENERGY_OPPOSITIVE_T1, .coding = "4.8.1.3", .page_display = LCD_LIST3_HIS_3ST_REACT_ENERGY_OPPOSITIVE_T1_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_3ST_REACT_ENERGY_OPPOSITIVE_T2, .coding = "4.8.2.3", .page_display = LCD_LIST3_HIS_3ST_REACT_ENERGY_OPPOSITIVE_T2_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_3ST_REACT_ENERGY_OPPOSITIVE_T3, .coding = "4.8.3.3", .page_display = LCD_LIST3_HIS_3ST_REACT_ENERGY_OPPOSITIVE_T3_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},

    // 过去四个月
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_4ST_ACT_ENERGY_POSITIVE, .coding = "1.8.0.4", .page_display = LCD_LIST3_HIS_4ST_ACT_ENERGY_POSITIVE_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_4ST_ACT_ENERGY_POSITIVE_T1, .coding = "1.8.1.4", .page_display = LCD_LIST3_HIS_4ST_ACT_ENERGY_POSITIVE_T1_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_4ST_ACT_ENERGY_POSITIVE_T2, .coding = "1.8.2.4", .page_display = LCD_LIST3_HIS_4ST_ACT_ENERGY_POSITIVE_T2_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_4ST_ACT_ENERGY_POSITIVE_T3, .coding = "1.8.3.4", .page_display = LCD_LIST3_HIS_4ST_ACT_ENERGY_POSITIVE_T3_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},

    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_4ST_ACT_ENERGY_OPPOSITIVE, .coding = "2.8.0.4", .page_display = LCD_LIST3_HIS_4ST_ACT_ENERGY_OPPOSITIVE_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_4ST_ACT_ENERGY_OPPOSITIVE_T1, .coding = "2.8.1.4", .page_display = LCD_LIST3_HIS_4ST_ACT_ENERGY_OPPOSITIVE_T1_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_4ST_ACT_ENERGY_OPPOSITIVE_T2, .coding = "2.8.2.4", .page_display = LCD_LIST3_HIS_4ST_ACT_ENERGY_OPPOSITIVE_T2_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_4ST_ACT_ENERGY_OPPOSITIVE_T3, .coding = "2.8.3.4", .page_display = LCD_LIST3_HIS_4ST_ACT_ENERGY_OPPOSITIVE_T3_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},

    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_4ST_REACT_ENERGY_POSITIVE, .coding = "3.8.0.4", .page_display = LCD_LIST3_HIS_4ST_REACT_ENERGY_POSITIVE_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_4ST_REACT_ENERGY_POSITIVE_T1, .coding = "3.8.1.4", .page_display = LCD_LIST3_HIS_4ST_REACT_ENERGY_POSITIVE_T1_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_4ST_REACT_ENERGY_POSITIVE_T2, .coding = "3.8.2.4", .page_display = LCD_LIST3_HIS_4ST_REACT_ENERGY_POSITIVE_T2_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_4ST_REACT_ENERGY_POSITIVE_T3, .coding = "3.8.3.4", .page_display = LCD_LIST3_HIS_4ST_REACT_ENERGY_POSITIVE_T3_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},

    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_4ST_REACT_ENERGY_OPPOSITIVE, .coding = "4.8.0.4", .page_display = LCD_LIST3_HIS_4ST_REACT_ENERGY_OPPOSITIVE_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_4ST_REACT_ENERGY_OPPOSITIVE_T1, .coding = "4.8.1.4", .page_display = LCD_LIST3_HIS_4ST_REACT_ENERGY_OPPOSITIVE_T1_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_4ST_REACT_ENERGY_OPPOSITIVE_T2, .coding = "4.8.2.4", .page_display = LCD_LIST3_HIS_4ST_REACT_ENERGY_OPPOSITIVE_T2_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_4ST_REACT_ENERGY_OPPOSITIVE_T3, .coding = "4.8.3.4", .page_display = LCD_LIST3_HIS_4ST_REACT_ENERGY_OPPOSITIVE_T3_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},

    // 过去五个月
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_5ST_ACT_ENERGY_POSITIVE, .coding = "1.8.0.5", .page_display = LCD_LIST3_HIS_5ST_ACT_ENERGY_POSITIVE_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_5ST_ACT_ENERGY_POSITIVE_T1, .coding = "1.8.1.5", .page_display = LCD_LIST3_HIS_5ST_ACT_ENERGY_POSITIVE_T1_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_5ST_ACT_ENERGY_POSITIVE_T2, .coding = "1.8.2.5", .page_display = LCD_LIST3_HIS_5ST_ACT_ENERGY_POSITIVE_T2_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_5ST_ACT_ENERGY_POSITIVE_T3, .coding = "1.8.3.5", .page_display = LCD_LIST3_HIS_5ST_ACT_ENERGY_POSITIVE_T3_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},

    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_5ST_ACT_ENERGY_OPPOSITIVE, .coding = "2.8.0.5", .page_display = LCD_LIST3_HIS_5ST_ACT_ENERGY_OPPOSITIVE_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_5ST_ACT_ENERGY_OPPOSITIVE_T1, .coding = "2.8.1.5", .page_display = LCD_LIST3_HIS_5ST_ACT_ENERGY_OPPOSITIVE_T1_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_5ST_ACT_ENERGY_OPPOSITIVE_T2, .coding = "2.8.2.5", .page_display = LCD_LIST3_HIS_5ST_ACT_ENERGY_OPPOSITIVE_T2_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_5ST_ACT_ENERGY_OPPOSITIVE_T3, .coding = "2.8.3.5", .page_display = LCD_LIST3_HIS_5ST_ACT_ENERGY_OPPOSITIVE_T3_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},

    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_5ST_REACT_ENERGY_POSITIVE, .coding = "3.8.0.5", .page_display = LCD_LIST3_HIS_5ST_REACT_ENERGY_POSITIVE_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_5ST_REACT_ENERGY_POSITIVE_T1, .coding = "3.8.1.5", .page_display = LCD_LIST3_HIS_5ST_REACT_ENERGY_POSITIVE_T1_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_5ST_REACT_ENERGY_POSITIVE_T2, .coding = "3.8.2.5", .page_display = LCD_LIST3_HIS_5ST_REACT_ENERGY_POSITIVE_T2_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_5ST_REACT_ENERGY_POSITIVE_T3, .coding = "3.8.3.5", .page_display = LCD_LIST3_HIS_5ST_REACT_ENERGY_POSITIVE_T3_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},

    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_5ST_REACT_ENERGY_OPPOSITIVE, .coding = "4.8.0.5", .page_display = LCD_LIST3_HIS_5ST_REACT_ENERGY_OPPOSITIVE_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_5ST_REACT_ENERGY_OPPOSITIVE_T1, .coding = "4.8.1.5", .page_display = LCD_LIST3_HIS_5ST_REACT_ENERGY_OPPOSITIVE_T1_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_5ST_REACT_ENERGY_OPPOSITIVE_T2, .coding = "4.8.2.5", .page_display = LCD_LIST3_HIS_5ST_REACT_ENERGY_OPPOSITIVE_T2_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_5ST_REACT_ENERGY_OPPOSITIVE_T3, .coding = "4.8.3.5", .page_display = LCD_LIST3_HIS_5ST_REACT_ENERGY_OPPOSITIVE_T3_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},

    // 过去六个月
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_6ST_ACT_ENERGY_POSITIVE, .coding = "1.8.0.6", .page_display = LCD_LIST3_HIS_6ST_ACT_ENERGY_POSITIVE_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_6ST_ACT_ENERGY_POSITIVE_T1, .coding = "1.8.1.6", .page_display = LCD_LIST3_HIS_6ST_ACT_ENERGY_POSITIVE_T1_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_6ST_ACT_ENERGY_POSITIVE_T2, .coding = "1.8.2.6", .page_display = LCD_LIST3_HIS_6ST_ACT_ENERGY_POSITIVE_T2_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_6ST_ACT_ENERGY_POSITIVE_T3, .coding = "1.8.3.6", .page_display = LCD_LIST3_HIS_6ST_ACT_ENERGY_POSITIVE_T3_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},

    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_6ST_ACT_ENERGY_OPPOSITIVE, .coding = "2.8.0.6", .page_display = LCD_LIST3_HIS_6ST_ACT_ENERGY_OPPOSITIVE_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_6ST_ACT_ENERGY_OPPOSITIVE_T1, .coding = "2.8.1.6", .page_display = LCD_LIST3_HIS_6ST_ACT_ENERGY_OPPOSITIVE_T1_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_6ST_ACT_ENERGY_OPPOSITIVE_T2, .coding = "2.8.2.6", .page_display = LCD_LIST3_HIS_6ST_ACT_ENERGY_OPPOSITIVE_T2_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_6ST_ACT_ENERGY_OPPOSITIVE_T3, .coding = "2.8.3.6", .page_display = LCD_LIST3_HIS_6ST_ACT_ENERGY_OPPOSITIVE_T3_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},

    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_6ST_REACT_ENERGY_POSITIVE, .coding = "3.8.0.6", .page_display = LCD_LIST3_HIS_6ST_REACT_ENERGY_POSITIVE_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_6ST_REACT_ENERGY_POSITIVE_T1, .coding = "3.8.1.6", .page_display = LCD_LIST3_HIS_6ST_REACT_ENERGY_POSITIVE_T1_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_6ST_REACT_ENERGY_POSITIVE_T2, .coding = "3.8.2.6", .page_display = LCD_LIST3_HIS_6ST_REACT_ENERGY_POSITIVE_T2_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_6ST_REACT_ENERGY_POSITIVE_T3, .coding = "3.8.3.6", .page_display = LCD_LIST3_HIS_6ST_REACT_ENERGY_POSITIVE_T3_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},

    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_6ST_REACT_ENERGY_OPPOSITIVE, .coding = "4.8.0.6", .page_display = LCD_LIST3_HIS_6ST_REACT_ENERGY_OPPOSITIVE_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_6ST_REACT_ENERGY_OPPOSITIVE_T1, .coding = "4.8.1.6", .page_display = LCD_LIST3_HIS_6ST_REACT_ENERGY_OPPOSITIVE_T1_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_6ST_REACT_ENERGY_OPPOSITIVE_T2, .coding = "4.8.2.6", .page_display = LCD_LIST3_HIS_6ST_REACT_ENERGY_OPPOSITIVE_T2_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},
    {.level = LCD_MENU_3, .page = LCD_LIST3_HIS_6ST_REACT_ENERGY_OPPOSITIVE_T3, .coding = "4.8.3.6", .page_display = LCD_LIST3_HIS_6ST_REACT_ENERGY_OPPOSITIVE_T3_FUN, .page_exec_type = LCD_PAGE_EXEC_ONCETIME},


    /******************************************** 四级菜单 ********************************************/
	{.level = LCD_MENU_4, .page = LCD_LIST4_METER_BALANCE, .coding = "94.7.0", .page_display = LCD_LIST4_METER_BALANCE_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
	{.level = LCD_MENU_4, .page = LCD_LIST4_CT, .coding = "90.7.1", .page_display = LCD_LIST4_CT_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
	{.level = LCD_MENU_4, .page = LCD_LIST4_PT, .coding = "90.7.2", .page_display = LCD_LIST4_PT_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
	
    {.level = LCD_MENU_4, .page = LCD_LIST4_DATE, .coding = "0.9.2", .page_display = LCD_LIST4_DATE_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_4, .page = LCD_LIST4_TIME, .coding = "0.9.1", .page_display = LCD_LIST4_TIME_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_4, .page = LCD_LIST4_METER_NUM_1, .coding = "96.1.0", .page_display = LCD_LIST4_METER_NUM_1_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
    {.level = LCD_MENU_4, .page = LCD_LIST4_METER_NUM_2, .coding = "96.1.0", .page_display = LCD_LIST4_METER_NUM_2_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
	{.level = LCD_MENU_4, .page = LCD_LIST4_POWERLIMIT, "12.0.0", LCD_LIST4_POWERLIMIT_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
	{.level = LCD_MENU_4, .page = LCD_LIST4_TARIFF_CNT, "11.0.0", LCD_LIST4_TARIFF_CNT_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
	{.level = LCD_MENU_4, .page = LCD_LIST4_TARIFF_T1, "11.1.0", LCD_LIST4_TARIFF_T1_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
	{.level = LCD_MENU_4, .page = LCD_LIST4_TARIFF_T2, "11.2.0", LCD_LIST4_TARIFF_T2_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
	{.level = LCD_MENU_4, .page = LCD_LIST4_TARIFF_T3, "11.3.0", LCD_LIST4_TARIFF_T3_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
	{.level = LCD_MENU_4, .page = LCD_LIST4_TARIFF_T4, "11.4.0", LCD_LIST4_TARIFF_T4_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
	{.level = LCD_MENU_4, .page = LCD_LIST4_TARIFF_T5, "11.5.0", LCD_LIST4_TARIFF_T5_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
	{.level = LCD_MENU_4, .page = LCD_LIST4_TARIFF_T6, "11.6.0", LCD_LIST4_TARIFF_T6_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
	{.level = LCD_MENU_4, .page = LCD_LIST4_TARIFF_T7, "11.7.0", LCD_LIST4_TARIFF_T7_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
	{.level = LCD_MENU_4, .page = LCD_LIST4_TARIFF_T8, "11.8.0", LCD_LIST4_TARIFF_T8_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
	
	
//    /********************************************剩余页面显示********************************************/
//    {.level = LCD_SCREEN, .page = LCD_SCREEN_DATE, .coding = "0.9.2", .page_display = LCD_SCREEN_DATE_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
//    {.level = LCD_SCREEN, .page = LCD_SCREEN_TIME, .coding = "0.9.1", .page_display = LCD_SCREEN_TIME_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
//    {.level = LCD_SCREEN, .page = LCD_SCREEN_METER_NUM_1, .coding = "96.1.0", .page_display = LCD_SCREEN_METER_NUM_1_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
//    {.level = LCD_SCREEN, .page = LCD_SCREEN_METER_NUM_2, .coding = "96.1.0", .page_display = LCD_SCREEN_METER_NUM_2_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},
//	{.level = LCD_SCREEN, .page = LCD_SCREEM_METER_BALANCE, .coding = "94.7.0", .page_display = LCD_SCREEN_METER_BALANCE_FUN, .page_exec_type = LCD_PAGE_EXEC_REALTIME},

};


/**********************************************************************
**函数原型:	CustomLcdMenu_T* custom_menu_init(uint32_t max_items)
**函数作用:	初始化自定义菜单（指定最大支持的菜单项数量）
**入口参数:	uint32_t max_items 自定义菜单个数
**出口参数:	CustomLcdMenu_T* 自定义菜单的指针
**备    注:
************************************************************************/
CustomLcdMenu_T* custom_menu_init(uint32_t max_items)
{
    if (max_items == 0) return NULL;

    CustomLcdMenu_T* menu = (CustomLcdMenu_T*)malloc(sizeof(CustomLcdMenu_T));

    if (menu == NULL) return NULL;

    // 分配自定义菜单空间
    menu->items = (lcd_page_fun_t*)malloc(sizeof(lcd_page_fun_t) * max_items);

    if (menu->items == NULL)
    {
        free(menu);
        return NULL;
    }

    menu->count = 0;
    menu->max_count = max_items;
    return menu;
}

/**********************************************************************
**函数原型:	static const lcd_page_fun_t* find_menu_by_coding(const lcd_page_fun_t* original_menu, uint32_t original_count, const char* coding)
**函数作用:	从原始菜单数组中查找页码ID匹配
**入口参数:	const lcd_page_fun_t* original_menu 查找的原始菜单数组
			uint32_t original_count 查找的原始菜单的个数
			lcd_page_list_t page 要查找的页码ID
**出口参数:	无
**备    注:
************************************************************************/
static const lcd_page_fun_t* find_menu_by_page(const lcd_page_fun_t* original_menu, uint32_t original_count, lcd_page_list_t page)
{
    if (original_menu == NULL) return NULL;

    for (uint32_t i = 0; i < original_count; i++)
    {
        if (original_menu[i].page == page)
        {
            return &original_menu[i];
        }
    }

    return NULL;
}

/**********************************************************************
**函数原型:	CustomMenuStatus_T custom_menu_add_by_coding(CustomLcdMenu_T* custom_menu, const lcd_page_fun_t* original_menu, uint32_t original_count, const char* coding)
**函数作用:	向自定义菜单添加菜单页(通过页码ID)
**入口参数:	CustomLcdMenu_T* custom_menu 自定义菜单的指针
			const lcd_page_fun_t* original_menu 原始菜单的指针
			uint32_t original_count 查找原始菜单中的个数
			const char* coding 查找的页码ID
**出口参数:	返回添加结果
**备    注: 单个页面添加
************************************************************************/
CustomMenuStatus_T custom_menu_add_by_page(CustomLcdMenu_T* custom_menu, const lcd_page_fun_t* original_menu, uint32_t original_count, lcd_page_list_t page)
{
    // 参数校验
    if (custom_menu == NULL || original_menu == NULL)
    {
        return CUSTOM_MENU_NULL_PTR;
    }

    // 长度校验
    if (custom_menu->count >= custom_menu->max_count)
    {
        return CUSTOM_MENU_FULL;
    }

    // 查找原始菜单中匹配的项
    const lcd_page_fun_t* target = find_menu_by_page(original_menu, original_count, page);

    if (target == NULL)
    {
        return CUSTOM_MENU_ITEM_NOT_FOUND;
    }

    // 添加到自定义菜单
    custom_menu->items[custom_menu->count] = *target;
    custom_menu->count++;
    return CUSTOM_MENU_SUCCESS;
}
/**********************************************************************
**函数原型:	uint32_t custom_menu_add_batch_by_page(CustomLcdMenu_T* custom_menu, const lcd_page_fun_t* original_menu, uint32_t original_count, const uint32_t pages[], uint32_t page_count)
**函数作用:	CustomLcdMenu_T* custom_menu 自定义菜单指针
			const lcd_page_fun_t* original_menu 原始菜单指针
			uint32_t original_count 查找原始菜单中的个数
			uint8_t* pages 要添加的页码ID指针
			uint32_t page_count 要添加的页码ID个数
**入口参数:	无
**出口参数:	成功添加的数量
**备    注:
************************************************************************/
uint32_t custom_menu_add_batch_by_page(CustomLcdMenu_T* custom_menu, const lcd_page_fun_t* original_menu, uint32_t original_count, uint8_t* pages, uint32_t page_count)
{
    // 参数校验
    if (custom_menu == NULL || original_menu == NULL || pages == NULL || page_count == 0)
    {
        return 0;
    }

    uint32_t added_count = 0;

    for (uint32_t i = 0; i < page_count; i++)
    {
        // 检查菜单是否已满
        if (custom_menu->count >= custom_menu->max_count)
        {
            log_print(LL_ALL, "FULL");
            break;  // 菜单已满，停止添加
        }

        // 查找并添加单个项
        const lcd_page_fun_t* target = find_menu_by_page(original_menu, original_count, pages[i]);

        if (target != NULL)
        {
            custom_menu->items[custom_menu->count] = *target;
            custom_menu->count++;
            added_count++;
        }
    }

    return added_count;
}

/**********************************************************************
**函数原型:	void custom_menu_display(CustomLcdMenu_T* custom_menu)
**函数作用:	执行自定义菜单的显示（按添加顺序依次调用显示函数）
**入口参数:	CustomLcdMenu_T* custom_menu 自定义菜单的指针
**出口参数:	无
**备    注:
************************************************************************/
void custom_menu_display(CustomLcdMenu_T* custom_menu)
{
    uint16_t Menu_Index_Temp = 0;

    if (custom_menu == NULL || custom_menu->count == 0)
        return;

    // 超出自定义菜单个数从头轮显
    if (custom_menu->index > (custom_menu->max_count - 1))
    {
//		log_print(LL_ALL, "MAX:%d", custom_menu->max_count);
        custom_menu->index = 0;
    }

    if (custom_menu->items[custom_menu->index].page_display != NULL)
    {
//		// 保存切屏的索引
//		Menu_Index_Temp = Menu_Index;
        // 把屏幕索引切换到对应轮显的索引
        Menu_Index = custom_menu->items[custom_menu->index].page;
        // 执行对应的屏幕显示函数
        custom_menu->items[custom_menu->index].page_display();

//		// 还原切屏的索引
//		Menu_Index = Menu_Index_Temp;
    }

    custom_menu->index ++;
    // 重置轮显时间
    uw_Delay_page_1ms = MENU_PAGE_SWITCH_TIMEOUT;
    LCD_DISPLAY();
}
/**********************************************************************
**函数原型:	void custom_menu_destroy(CustomLcdMenu_T* custom_menu)
**函数作用:	销毁自定义菜单
**入口参数:	CustomLcdMenu_T* custom_menu 自定义菜单的指针
**出口参数:	无
**备    注: 释放内存
************************************************************************/
void custom_menu_destroy(CustomLcdMenu_T* custom_menu)
{
    if (custom_menu == NULL)
        return;

    free(custom_menu->items);
    free(custom_menu);
}

/**********************************************************************
**函数原型:	void custom_menu_init_process(void)
**函数作用:	自定义菜单初始化
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
CustomLcdMenu_T* common_menu_display;	// 常规状态下轮显自定义菜单
CustomLcdMenu_T* lowpower_menu_display;	// 低功耗状态下轮显自定义菜单
void custom_menu_init_process(void)
{
    // 清空自定义菜单
    memset(common_menu_display, 0, sizeof(CustomLcdMenu_T));
    memset(lowpower_menu_display, 0, sizeof(CustomLcdMenu_T));

    Delay_ms(20);

    // 上电模式下菜单页面轮显
    // 创建常规状态下的自定义菜单项
    uint8_t common_menu_add[] =
    {
		LCD_LIST4_METER_BALANCE,
        LCD_LIST4_DATE,
        LCD_LIST4_TIME,
        LCD_LIST4_METER_NUM_1,
        LCD_LIST4_METER_NUM_2,
        LCD_LIST2_POWERFACTOR,
        LCD_LIST1_ACTIVE_ENERGY_TOTAL,
        LCD_LIST1_ACTIVE_ENERGY_TOTAL_T1,
        LCD_LIST1_ACTIVE_ENERGY_TOTAL_T2,
        LCD_LIST1_ACTIVE_ENERGY_TOTAL_T3,
        LCD_LIST3_REACTIVE_ENERGY_POSITIVE,
        LCD_LIST1_REACTIVE_ENERGY_QI,
        LCD_LIST1_REACTIVE_ENERGY_QI_T1,
        LCD_LIST1_REACTIVE_ENERGY_QI_T2,
        LCD_LIST1_REACTIVE_ENERGY_QI_T3,
        LCD_LIST1_REACTIVE_ENERGY_QII,
        LCD_LIST1_REACTIVE_ENERGY_QII_T1,
        LCD_LIST1_REACTIVE_ENERGY_QII_T2,
        LCD_LIST1_REACTIVE_ENERGY_QII_T3,
        LCD_LIST3_REACTIVE_ENERGY_OPPOSITIVE,
        LCD_LIST1_REACTIVE_ENERGY_QIII,
        LCD_LIST1_REACTIVE_ENERGY_QIII_T1,
        LCD_LIST1_REACTIVE_ENERGY_QIII_T2,
        LCD_LIST1_REACTIVE_ENERGY_QIII_T3,
        LCD_LIST1_REACTIVE_ENERGY_QIV,
        LCD_LIST1_REACTIVE_ENERGY_QIV_T1,
        LCD_LIST1_REACTIVE_ENERGY_QIV_T2,
        LCD_LIST1_REACTIVE_ENERGY_QIV_T3,
        LCD_LIST1_ACTIVE_ENERGY_MAXDEMAND,
        LCD_LIST1_ACTIVE_ENERGY_MAXDEMAND_DATE,
        LCD_LIST1_ACTIVE_ENERGY_MAXDEMAND_TIME,
        LCD_LIST1_REACTIVE_ENERGY_MAXDEMAND,
        LCD_LIST1_REACTIVE_ENERGY_MAXDEMAND_DATE,
        LCD_LIST1_REACTIVE_ENERGY_MAXDEMAND_TIME,
    };
    // 计算要创建的自定义菜单个数
    uint8_t common_add_cnt = sizeof(common_menu_add) / sizeof(common_menu_add[0]);
    // 创建自定义菜单句柄
    common_menu_display = custom_menu_init(common_add_cnt);

    // 添加页面
    if (custom_menu_add_batch_by_page(common_menu_display, LCD_PAGE_COLLECTIONS, ORIGINAL_MENU_COUNT, common_menu_add, common_add_cnt) != common_add_cnt)
    {
        log_print(LL_ALL, "common menu init fail");
    }
    else
    {
        log_print(LL_ALL, "common menu init ok");
    }

    // 创建低功耗状态下的自定义菜单项
    uint8_t lowpower_menu_add[] =
    {
		LCD_LIST4_METER_BALANCE,
        LCD_LIST1_ACTIVE_ENERGY_TOTAL,
        LCD_LIST3_ACTIVE_ENERGY_POSITIVE,
        LCD_LIST3_ACTIVE_ENERGY_OPPOSITIVE,
        LCD_LIST3_REACTIVE_ENERGY_POSITIVE,
        LCD_LIST3_REACTIVE_ENERGY_OPPOSITIVE,
        LCD_LIST1_REACTIVE_ENERGY_QI,
        LCD_LIST1_REACTIVE_ENERGY_QIII,
    };
    // 计算要创建的自定义菜单个数
    uint8_t lowpower_add_cnt = sizeof(lowpower_menu_add) / sizeof(lowpower_menu_add[0]);
    // 低功耗模式下菜单页面轮显
    lowpower_menu_display = custom_menu_init(lowpower_add_cnt);

    // 添加页面
    if (custom_menu_add_batch_by_page(lowpower_menu_display, LCD_PAGE_COLLECTIONS, ORIGINAL_MENU_COUNT, lowpower_menu_add, lowpower_add_cnt) != lowpower_add_cnt)
    {
        log_print(LL_ALL, "lowpower menu init fail");
    }
    else
    {
        log_print(LL_ALL, "lowpower menu init ok");
    }
}






