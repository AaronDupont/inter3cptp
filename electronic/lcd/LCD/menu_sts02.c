#include "main.h"

char hardware_version[7] = "VER 01"; // 硬件版本


int STS_YEAR = 32;
uint8_t STS_Menu_page = 0;	// 菜单编号
uint8_t STS_Menu_Index = 0;	// 页面下标
STS_LCD_Disp_Mode_t Lcd_disp_mode = LCD_PAGE_DISP; // 屏幕显示模式
char short_code_menu_coding_num = LCD_SHORT_CODING_MAX;

char STS_lcd_displaybuf[25] = {0}; // 页面函数使用的页面展示数据容器

STS_lcd_page_fun_t *current_page;  // 当前页面结构体


uint8_t STS_lcd_child_disp_index = 1; //一个页面如果需要展示多个界面,用到这个来标识展示的子页面下标
uint8_t STS_lcd_child_disp_flag = 0; // 有无子页面标记,有的话,到时间点切换子屏幕
uint8_t STS_lcd_exec_func_once_flag = 0;  // 当页面函数不想一直刷新, 使用这个标记进行置位

uint8_t STS_lcd_child_disp_num = 0;		// 子页面数量

uint8_t STS_screen_flag = 1;

/*****************************************************************************************************
 **** @brief   : STS LCD界面分配表
 ******************************************************************************************************/
const STS_lcd_page_fun_t STS_LCD_PAGE_COLLECTIONS[(uint16_t)STS_LCD_PAGE_LIST_MAX] =
{

    // 一级菜单
    {.page = STS_LCD_PAGE_LIST1_Margin, .coding = "94.7.0", .page_display = STS_lcd_page_LIST1_Margin},				// 余量
    {.page = STS_LCD_PAGE_LIST1_M, .coding = "1.8.0", .page_display = STS_lcd_page_LIST1_M },						// 正向有功总功
    {.page = STS_LCD_PAGE_LIST1_CUM_NEGA, .coding = "2.8.0", .page_display = STS_lcd_page_LIST1_CUM_NEGA},			// 反向有功总功
    {.page = STS_LCD_PAGE_LIST1_T1_POSI, .coding = "1.8.1", .page_display = STS_lcd_page_LIST1_T1_POSI},			// T1有功总功
    {.page = STS_LCD_PAGE_LIST1_T2_POSI, .coding = "1.8.2", .page_display = STS_lcd_page_LIST1_T2_POSI},			// T2有功总功
    {.page = STS_LCD_PAGE_LIST1_T3_POSI, .coding = "1.8.3", .page_display = STS_lcd_page_LIST1_T3_POSI},			// T3有功总功
    {.page = STS_LCD_PAGE_LIST1_DATA, .coding = "0.9.2", .page_display = STS_lcd_page_LIST1_DATA},					// 日期
    {.page = STS_LCD_PAGE_LIST1_TIME, .coding = "0.9.1", .page_display = STS_lcd_page_LIST1_TIME},					// 时间
    {.page = STS_LCD_PAGE_LIST1_MET_NUM1, .coding = "c.1.0", .page_display = STS_lcd_page_MET_NUM1},				// 表号
    {.page = STS_LCD_PAGE_LIST1_MET_NUM2, .coding = "c.1.0", .page_display = STS_lcd_page_MET_NUM2},				// 表号
    {.page = STS_LCD_PAGE_LIST1_MD, .coding = "1.6.0", .page_display = STS_lcd_page_MD},							// 当月最大需量
    {.page = STS_LCD_PAGE_LIST1_MD_DATA, .coding = "1.6.0", .page_display = STS_lcd_page_MD_DATA},					// 当月最大需量日期
    {.page = STS_LCD_PAGE_LIST1_MD_TIME, .coding = "1.6.0", .page_display = STS_lcd_page_MD_TIME},					// 当月最大需量时间

    // 二级菜单
    {.page = STS_LCD_PAGE_LIST2_V, .coding = "32.7.0", .page_display = STS_lcd_page_LIST2_V},						// 电压
    {.page = STS_LCD_PAGE_LIST2_PHASE_C, .coding = "31.7.0", .page_display = STS_lcd_page_LIST2_PHASE_C},			// 电流（火线电流）
    {.page = STS_LCD_PAGE_LIST2_NEU_C, .coding = "51.7.0", .page_display = STS_lcd_page_LIST2_NEU_C},				// 中性电流（零线电流）
    {.page = STS_LCD_PAGE_LIST2_POW_FAC, .coding = "13.7.0", .page_display = STS_lcd_page_LIST2_POW_FAC},			// 功率因数
    {.page = STS_LCD_PAGE_LIST2_F, .coding = "14.7.0", .page_display = STS_lcd_page_LIST2_F},						// 频率
    {.page = STS_LCD_PAGE_LIST2_POWER, .coding = "15.7.0", .page_display = STS_lcd_page_LIST2_POWER},				// 实时功率
    {.page = STS_LCD_PAGE_LIST2_B1_MD, .coding = "16.0.1", .page_display = STS_lcd_page_LIST2_B1_MD},				// B1最大需量（上一个月当月）
    {.page = STS_LCD_PAGE_LIST2_B1_MD_DATA, .coding = "16.0.1", .page_display = STS_lcd_page_LIST2_B1_MD_DATA}, 	// B1最大需量日期（上一个月当月）
    {.page = STS_LCD_PAGE_LIST2_B1_MD_TIME, .coding = "16.0.1", .page_display = STS_lcd_page_LIST2_B1_MD_TIME}, 	// B1最大需量时间（上一个月当月）
    {.page = STS_LCD_PAGE_LIST2_B2_MD, .coding = "16.0.2", .page_display = STS_lcd_page_LIST2_B2_MD},				// B2最大需量（上两个月当月）
    {.page = STS_LCD_PAGE_LIST2_B2_MD_DATA, .coding = "16.0.2", .page_display = STS_lcd_page_LIST2_B2_MD_DATA},     // B2最大需量日期（上两个月当月）
    {.page = STS_LCD_PAGE_LIST2_B2_MD_TIME, .coding = "16.0.2", .page_display = STS_lcd_page_LIST2_B2_MD_TIME},     // B2最大需量时间（上两个月当月）

    // 三级菜单
    {.page = STS_LCD_PAGE_LIST3_B1_POSI, .coding = "1.8.0.1", .page_display = STS_lcd_page_LIST3_B1_POSI}, 			// Billing 1历史1月有功（上一个月当月）
    {.page = STS_LCD_PAGE_LIST3_B2_POSI, .coding = "1.8.0.2", .page_display = STS_lcd_page_LIST3_B2_POSI}, 			// Billing 2历史2月有功（上两个月当月）
    {.page = STS_LCD_PAGE_LIST3_B3_POSI, .coding = "1.8.0.3", .page_display = STS_lcd_page_LIST3_B3_POSI},          // Billing 3历史3月有功（上三个月当月）
    {.page = STS_LCD_PAGE_LIST3_B4_POSI, .coding = "1.8.0.4", .page_display = STS_lcd_page_LIST3_B4_POSI},          // Billing 4历史4月有功（上四个月当月）
    {.page = STS_LCD_PAGE_LIST3_B5_POSI, .coding = "1.8.0.5", .page_display = STS_lcd_page_LIST3_B5_POSI},          // Billing 5历史5月有功（上五个月当月）
    {.page = STS_LCD_PAGE_LIST3_B6_POSI, .coding = "1.8.0.6", .page_display = STS_lcd_page_LIST3_B6_POSI},          // Billing 6历史6月有功（上六个月当月）
};



bool STS_isFirstRound = true;
bool STS_isFirs_t_KEY_DOWN_BITRound = true;
/**********************************************************************
**函数原型:	void key_process(void)
**函数作用:	按键处理函数
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void STS_key_process(void)
{
    if (KEY_DOWN_3S_BIT)
    {
        STS_screen_flag = 0;
        uw_Delay_first_page_lcd_1ms = 60000;
        KEY_DOWN_3S_BIT = 0;
        STS_LCD_Clean();
        STS_Menu_page = 0;
        STS_Menu_Index = STS_LCD_PAGE_LIST1_Margin;
        uw_Delay_page_1ms = 2000;
        STS_Down_Character_Reload_up("bAC1NG");
    }
    else if (KEY_DOWN_2S_BIT)
    {
        STS_screen_flag = 0;
        uw_Delay_first_page_lcd_1ms = 60000;
        KEY_DOWN_2S_BIT = 0;
        STS_LCD_Clean();
        STS_Menu_page++;

        if (STS_Menu_page == 0)
        {
            STS_Menu_Index = STS_LCD_PAGE_LIST1_Margin;
        }

        if (STS_Menu_page == 1)
        {
            STS_Menu_Index = STS_LCD_PAGE_LIST2_V;
            uw_Delay_page_1ms = 2000;
            STS_Down_Character_Reload_up("page-2");
        }

        if (STS_Menu_page == 2)
        {
            STS_Menu_Index = STS_LCD_PAGE_LIST3_B1_POSI;
            uw_Delay_page_1ms = 2000;
            STS_Down_Character_Reload_up("page-3");
        }
    }
    else if (KEY_DOWN_BIT)
    {
        if (STS_isFirs_t_KEY_DOWN_BITRound)
        {
            STS_screen_flag = 0;
            uw_Delay_first_page_lcd_1ms = 60000;
            KEY_DOWN_BIT = 0;
            STS_LCD_Clean();
            STS_Menu_Index++;

            if (STS_Menu_page == 0)
            {
                if (STS_Menu_Index > STS_LCD_PAGE_LIST1_MD_TIME)
                {
                    STS_Menu_Index = STS_LCD_PAGE_LIST1_Margin;
                }
            }
            else if (STS_Menu_page == 1)
            {
                if (STS_Menu_Index > STS_LCD_PAGE_LIST2_B2_MD_TIME)
                {
                   STS_Menu_Index = STS_LCD_PAGE_LIST2_V;
                }
            }
            else if (STS_Menu_page == 2)
            {
                if (STS_Menu_Index > STS_LCD_PAGE_LIST3_B6_POSI)
                {
                    STS_Menu_Index = STS_LCD_PAGE_LIST3_B1_POSI;
                }
            }
        }
        else
        {
            if (STS_Menu_page == 0)
            {
                STS_isFirs_t_KEY_DOWN_BITRound = true;
                STS_screen_flag = 0;
                uw_Delay_first_page_lcd_1ms = 60000;
                KEY_DOWN_BIT = 0;
                STS_LCD_Clean();
                STS_Menu_Index = STS_LCD_PAGE_LIST1_Margin;
                STS_Menu_page = 0;
            }

            if (STS_Menu_page == 1)
            {
                STS_isFirs_t_KEY_DOWN_BITRound = true;
            }

            if (STS_Menu_page == 2)
            {
                STS_isFirs_t_KEY_DOWN_BITRound = true;
            }
        }
    }
}


/**********************************************************************
**函数原型:	void lcd_disp_mode_rst()
**函数作用:	还原执行模式到轮显模式
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void lcd_disp_mode_rst()
{	
	STS_LCD_TEST_FULL_DISP(0);
	METER_MatrixKey_FLAG = 0;
    if (HEAP_USE_FLAG == 1)
    {
        free_heap_data(); // 切屏时候, 释放申请的堆内存
        HEAP_USE_FLAG = 0;
    }
}


/**********************************************************************
**函数原型:	void carousel_display()
**函数作用:	还原执行模式到轮显模式 指定的界面
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void lcd_disp_mode_target_page(uint8_t index)
{
    Lcd_disp_mode = LCD_PAGE_DISP; // 直接切换到轮显模式
    STS_lcd_exec_func_once_flag = LCD_PAGE_EXEC_MORETIME;
    STS_lcd_child_disp_index = 1;
    STS_lcd_child_disp_flag = 0;
    STS_lcd_child_disp_num = 0;
    STS_lcd_rotation_time =		LCD_STANARD_ROTATION_TIME;
    Menu_Index = index;

    if (HEAP_USE_FLAG == 1)
    {
        free_heap_data(); // 切屏时候, 释放申请的堆内存
        HEAP_USE_FLAG = 0;
    }
}


/**********************************************************************
**函数原型:	void carousel_display()
**函数作用:	还原执行模式到功能码页面显示模式
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void lcd_disp_mode_code_menu(void)
{
    Lcd_disp_mode = LCD_SHORT_CODE_MENU_DISP; // 切换到功能码页面显示模式
    STS_lcd_exec_func_once_flag = LCD_PAGE_EXEC_MORETIME;
    STS_lcd_child_disp_index = 1;
    STS_lcd_child_disp_flag = 0;
    STS_lcd_child_disp_num = 0;
    STS_lcd_rotation_time = LCD_STANARD_CODE_MENU_TIME;

    if (HEAP_USE_FLAG == 1)
    {
        free_heap_data(); // 切屏时候, 释放申请的堆内存
        HEAP_USE_FLAG = 0;
    }
}


/**********************************************************************
**函数原型:	void carousel_display()
**函数作用:	轮显处理函数
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void carousel_display(void)
{
//    if (Lcd_disp_mode == LCD_PAGE_DISP)   // 轮显模式
//    {
//        // 到时间切换显示页面,如果有子页面, 不切换主页面(短码)
//        if (STS_lcd_rotation_time == 0 && STS_lcd_child_disp_flag == LCD_HAS_CHILD_PAGE_FALSE)
//        {
//            STS_lcd_rotation_time = LCD_STANARD_ROTATION_TIME; // 轮显5s切屏
//            STS_lcd_exec_func_once_flag =
//                LCD_PAGE_EXEC_MORETIME; // 切屏时, 切屏时候置为执行多次, 在页面函数中可以改变,控制显示函数只执行一次
//            STS_lcd_child_disp_index = 1;	// 子页面恢复到第一页
//            Menu_Index++;	// 显示页面号 + 1

//            if (Menu_Index >= LCD_PAGE_LIST_MAX)   // 超过页数,重置为0
//            {
//                //									Menu_Index = 0;
//                Menu_Index = LCD_CODE_03_TOTAL_CUMULATIVE_ENERGY;
//            }

//            LCD_Clean(); // 清屏

//            if (HEAP_USE_FLAG == 1)
//            {
//                free_heap_data(); // 切屏时候, 释放申请的堆内存
//                HEAP_USE_FLAG = 0;
//            }
//        }
//        else
//        {
//            // 只有当循环刷新的页面才会进行清除单位和小数点及时间格式
//            if (STS_lcd_exec_func_once_flag == LCD_PAGE_EXEC_MORETIME)
//            {
////                STS_lcd_clean_unit();// 清除掉上次显示的单位和小数以及时间格式
//                // 找到对应的页面, 执行函数
//                current_page = (STS_lcd_page_fun_t *)&STS_LCD_PAGE_COLLECTIONS[(uint16_t)Menu_Index];
//                current_page->page_display();
//            }
//        }
//    }
}

/**********************************************************************
**函数原型:	void token_timeout_func()
**函数作用: 	token 超时清空
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void token_timeout_func()
{
    if (scan_token.k_timeout_dly == 0)
    {
        // 清空之前所有的token数据
        memset(scan_token.buf, 0, 24);
        scan_token.len = 0;
        scan_token.len_x = 0;
    }
}

//
/**********************************************************************
**函数原型:	void key_token_display(void )
**函数作用: 	token 显示函数
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
static uint8_t LCD_Clear_Flag = 0;
void key_token_display(void)
{
	
    // 如果模式是token显示模式
    if (Lcd_disp_mode == LCD_KEY_TOKEN_DISP)
    {
		// 下排显示888888,作为进入键盘输入模式的标志
        if (scan_token.len_x == 0 )
		{
			// 没输入token的时候会清一次屏，避免错误显示
			if (LCD_Clear_Flag == 0)
			{
				STS_LCD_Clean();
				LCD_Clear_Flag = 1;
			}
			
			STS_Down_Character_Reload_down("888888");
			STS_LCD_DISPLAY();
		}
		else
		{
			LCD_Clear_Flag = 0;
		}
		
		// token显示时间大于0
        if (scan_token.k_disp_dly)   
        {
            if (MATRIX_LCD_TOKEN_CHANGE_FLAG == 1)   // 令牌变化了
            {
                // 更新令牌的屏幕显示
				memset( STS_lcd_num_down, 0, sizeof(STS_lcd_num_down));	
                STS_Down_2shortNum_Reload_down(scan_token.len_x); // 在屏幕下排显示输入的数字个数
                memset(STS_lcd_displaybuf, 0, 25);
                hex_to_string(scan_token.buf, scan_token.len, STS_lcd_displaybuf);  // 将hex数组转化成字符串数组
                //log_print1(LL_ALL , "%s", STS_lcd_displaybuf);

				// 在上排显示输入的密钥
				// 小于8时, 从起始读取
                if (scan_token.len <= 8)   
                {
                    STS_Down_Character_Reload_up("%s", STS_lcd_displaybuf);
                }
				// 大于8时候,读取最后八位
                else  	
                {
                    STS_Down_Character_Reload_up("%s", STS_lcd_displaybuf + scan_token.len - 8);
                }

                MATRIX_LCD_TOKEN_CHANGE_FLAG = 0;

            }
        }
        else  	// token显示时间到期
        {
            lcd_disp_mode_rst();
        }
    }
}

/**********************************************************************
**函数原型:	void code_menu_page_display(void)
**函数作用: 	短代码对应页面显示函数 显示函数
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void code_menu_page_display(void)
{
//    int i = 0; // 循环变量
//    static LCD_Code_Menu_Status_t code_menu_status = CODE_MENU_FIND_INIT;  // 功能页面寻找状态

//    if (Lcd_disp_mode == LCD_SHORT_CODE_MENU_DISP)   // 如果处于功能码显示模式
//    {
//        scan_token.k_timeout_dly = 0; // 进入短代码页面 ,就清空 token

//        if (STS_lcd_rotation_time)   // 显示时间还有 或者  还有子页面
//        {
//            if (code_menu_status == CODE_MENU_FIND_INIT)   // 第一次寻找
//            {
//                for (i = 0; i < LCD_PAGE_LIST_MAX ; i++)
//                {
//                    if (STS_LCD_PAGE_COLLECTIONS[i].coding ==  short_code_menu_coding_num)  	// 找到对应的短代码页面号
//                    {
//                        LCD_Clean();// 清屏
//                        current_page = (STS_lcd_page_fun_t *)&STS_LCD_PAGE_COLLECTIONS[(uint16_t) i];
//                        code_menu_status = CODE_MENU_FIND_SUC; // 找到了对应的页面
//                        log_print(LL_ALL, "find this page");
//                        current_page->page_display();
//                        break;
//                    }
//                }

//                if (i == LCD_PAGE_LIST_MAX)   // 没找到对应的短码函数
//                {
//                    //显示NIHIL ,返回
//                    lcd_not_found_code_page();
//                    log_print(LL_ALL, "fail to find page");
//                    code_menu_status = CODE_MENU_FIND_FAIL;
//                }
//            }
//            else if (code_menu_status == CODE_MENU_FIND_SUC)     // 之前找到了, 直接调用
//            {
//                if (STS_lcd_exec_func_once_flag == LCD_PAGE_EXEC_MORETIME)   // 判断是否需要循环执行
//                {
//                    current_page->page_display();
//                }
//            }
//            else
//            {
//                lcd_not_found_code_page();
//            }
//        }
//        else     // 函数显示时间到了
//        {
//            if (STS_lcd_child_disp_flag == 0)   // 没有子页面要显示
//            {
//                code_menu_status = CODE_MENU_FIND_INIT; // 还原功能码寻找状态
//                lcd_disp_mode_rst(); // 还原执行模式
//            }
//            else     // 还有子页面
//            {
//                current_page->page_display(); // 执行页面函数
//            }
//        }
//    }
}

/**********************************************************************
**函数原型:	void special_mode_disp(void)
**函数作用:	特殊状态的lcd显示函数
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void special_mode_disp(void)
{
//    if (Lcd_disp_mode == LCD_SPECIAL_STATUS_DISP)
//    {
//        if (METER_OVERLOAD_FLAG)   // 过载
//        {
//            STS_lcd_clean_unit();
//            overload_disp();
//        }

//        if (METER_RELAYOFF_ERROR_FLAG)   // 继电器故障
//        {
//            lcd_clean_unit();
//            relayoff_err_disp();
//        }
//    }
}


/**********************************************************************
**函数原型:	void  full_disp_status_handle(void)
**函数作用:	全显状态处理函数
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void  full_disp_status_handle(void)
{
//    // 全显页面时间到了之后,清除全显标记
//    if (uw_Delay_full_disp_1ms == 0 && FULL_DISP_FLAG == 1)
//    {
//        FULL_DISP_FLAG = 0; // 全显标记清除
//        STS_LCD_Clean(); // 清屏
//        lcd_disp_mode_target_page(Menu_Index); // 恢复显示模式为轮显
//    }

//    // 如果全显标记为1 , 且不是全显模式
//    if (FULL_DISP_FLAG == 1 && Lcd_disp_mode != LCD_FULL_DISP)
//    {
//        Lcd_disp_mode  = LCD_FULL_DISP;
//    }
}


/**********************************************************************
**函数原型:	void token_handle_result_disp(void)
**函数作用:	token 解析结果显示函数
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void token_handle_result_disp(void)
{
    if (Lcd_disp_mode == LCD_TOKEN_RESULT)
    {
        // token接受
        if (sts_token_data.TokenResult == Accept
                && sts_token_data.AuthenticationResult == Authentic
                && sts_token_data.ValidationResult == Valid)

        {
            token_accepted_disp();
        }
        // token使用过
        else if (sts_token_data.ValidationResult == UsedError)

        {
            token_used_disp();
        }
        // token 过期
        else if (sts_token_data.ValidationResult == OldError)
        {
            token_expired_disp();
        }
		// meterkey错误
		else if ((sts_token_data.ValidationResult == MeterkeyError) || (sts_token_data.ValidationResult == CRCError))
		{
			token_meterkeyError_disp();
		}
		// token长度错误
		else if (sts_token_data.ValidationResult == TokenError)
		{
			token_TokenLengthError_disp();
		}
        // 其他错误
        else
        {
            token_rejected_disp();
        }
		
		
		

		
		
    }

    if ( (uw_Delay_token_result_disp_1ms == 0) && (Lcd_disp_mode == LCD_TOKEN_RESULT) )
    {
        // 恢复轮询
//		uw_Delay_token_result_disp_1ms = 5000;
        
		STS_LCD_TEST_FULL_DISP(0);
		memset(&scan_token, 0, sizeof(scan_token));
		METER_MatrixKey_FLAG = 0;
    }
}


/**********************************************************************
**函数原型:	void menu_process(void)
**函数作用:	显示处理函数
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void STS_menu_process(void)
{
	// STS相关功能  在220V使用键盘的情况下
	if ((METER_MatrixKey_FLAG == 1) &&(PMU_GetVDCINDropStatus() == 0))
	{
		key_token_display(); // token界面显示	
		token_timeout_func(); // token 的过期处理
	}
	// Token 充值后的提示码显示
	// 1-000 充值成功
	// 1-001 Token使用过
	// 1-002 Token过期
	// 1-003 Token输入错误或者MeterKey错误
	// 1-004 MeterKey长度设置错误
	// 1-005 Token输入长度错误
	else if ( (Lcd_disp_mode == LCD_TOKEN_RESULT) && (uw_Delay_token_result_disp_1ms != 0) )
	{
		token_handle_result_disp();// Token解析屏幕提示
		// 充值后显示第一个界面也就是余量
		STS_screen_flag = 1;
		STS_Menu_page = 0;
		STS_Menu_Index = STS_LCD_PAGE_LIST1_Margin;
		STS_isFirstRound = true; // 确保返回首页后，首次轮显不自增Menu_Index
	}
	// 不使用键盘的情况下
	else 
	{
		STS_LCD_special();
		STS_key_process();
		
	   // 如果是电池上电, 没有接电源, 且不属于临时唤醒 不显示屏幕
		if (METER_ONLY_BAT_INIT_FLAG == 1  && METER_TEMP_WAKE_UP_FLAG == 0)
		{
			return;
		}
		
		
		if (uw_Delay_page_1ms == 0)  	// 页面时间到期执行一次页面函数
		{
			const STS_lcd_page_fun_t *page_fun = (const STS_lcd_page_fun_t *)&STS_LCD_PAGE_COLLECTIONS[(uint16_t)STS_Menu_Index];
			page_fun->page_display();
		}
		//.....................返回首页........................
		if (uw_Delay_first_page_lcd_1ms == 0)
		{
			STS_screen_flag = 1;
			STS_Menu_page = 0;
			STS_Menu_Index = STS_LCD_PAGE_LIST1_Margin;
			STS_isFirstRound = true; // 确保返回首页后，首次轮显不自增Menu_Index
		}

		//.....................轮显............................
		if ((uw_Delay_screen_scroll_1ms == 0) && (STS_screen_flag == 1))
		{
			uw_Delay_first_page_lcd_1ms = 60000;  //返回首页
			uw_Delay_screen_scroll_1ms = 10000; // 轮显5s切屏
			STS_isFirs_t_KEY_DOWN_BITRound = false;

			if (STS_isFirstRound)
			{
				STS_isFirstRound = false;   // 第一次执行轮显时，不自增Menu_Index
			}
			else
			{
				if (STS_Menu_page == 0)
				{
					STS_Menu_Index++;

					if (STS_Menu_Index > STS_LCD_PAGE_LIST1_MD_TIME)
					{
						STS_Menu_Index = STS_LCD_PAGE_LIST1_Margin;
					}
				}

				STS_Menu_Index++;
			}

			STS_LCD_Clean();
		}
	}
	
	// 20ms 刷新一次页面
	if (uw_Delay_lcd_1ms == 0)
	{
		uw_Delay_lcd_1ms = 20;
		STS_LCD_DISPLAY();
	}
}




void lcd_page_full_disp(void) // 全显
{
    LCD_FULL(); //全显
}

// 没找到短代码对应页面后 , 执行的函数
void lcd_not_found_code_page()
{
    if (STS_lcd_exec_func_once_flag == LCD_PAGE_EXEC_MORETIME)
    {
        STS_lcd_rotation_time = 2000; // 切屏时间也变为2s
        memset(STS_lcd_num_up, 0, sizeof(STS_lcd_num_up));
        STS_Down_Character_Reload_down(" NIHIL  ");
        STS_lcd_child_disp_flag = 0;  // 避免之前设置过子页面显示
        STS_lcd_exec_func_once_flag = LCD_PAGE_EXEC_ONCETIME;
    }
}

/**********************************************************************
**函数原型:	static void lcd_code_00()
**函数作用:	单个菜单显示函数
**入口参数:	无
**出口参数:	无
**备    注:

************************************************************************/
static void lcd_code_00() //全显
{
    STS_LCD_TEST_FULL_DISP(1);
    FULL_DISP_FLAG = 1;	// 全显标记
    uw_Delay_full_disp_1ms = 2000; // 保持两秒
    STS_lcd_rotation_time = 2000; // 切屏时间也变为2s
    STS_lcd_exec_func_once_flag = LCD_PAGE_EXEC_ONCETIME;
}

static void lcd_code_01() // 继电器开关
{
    // 等有了继电器,之后调用继电器开关函数
    relay_off();
    Delay_ms(1000);
    relay_on();
    STS_Down_Character_Reload_down(current_page->coding);
    STS_lcd_rotation_time = 2000; // 切屏时间也变为2s
    STS_lcd_exec_func_once_flag = LCD_PAGE_EXEC_ONCETIME;
}

static void lcd_code_02() // 测试全显和蜂鸣器
{
    STS_LCD_TEST_FULL_DISP(1);
    FULL_DISP_FLAG = 1;	// 全显标记
    uw_Delay_full_disp_1ms = 2000; // 保持两秒
    STS_lcd_rotation_time = 2000; // 切屏时间也变为2s
    #if	 defined(METER_STS_02)
    #elif defined(METER_STS_MASTER)
    Buzzer_Beep(2000);
    #endif
    STS_Down_Character_Reload_down(current_page->coding);
    STS_lcd_exec_func_once_flag = LCD_PAGE_EXEC_ONCETIME;
}

static void lcd_code_03() //累计寄存器总能量  (KWH)
{
    float total_power =  EM_DATA.total_power_active_for;
    STS_Down_Character_Reload_down(current_page->coding);
    STS_Down_Character_Reload_down("%.2f", total_power);
    Down_Character_Reload_uint("kwh");
}

static void lcd_code_04() //秘钥修订编号, 和秘钥类型
{
    STS_lcd_child_disp_num = 2;
    char Key_buf[9];

    memset(Key_buf, 0, sizeof(Key_buf));

    switch (STS_lcd_child_disp_index)
    {
        case 1:
            // token的前8位
            sprintf(Key_buf, "KRN %02d", EEPROM_STS_SAVE_DATA.KRN );
            STS_lcd_child_disp_flag = LCD_HAS_CHILD_PAGE_TRUE;  // 需要切换子页面
            break;

        case 2:
            // token的中8位
            sprintf(Key_buf, "KT %02d", EEPROM_STS_SAVE_DATA.KeyType);
            STS_lcd_child_disp_flag = LCD_HAS_CHILD_PAGE_FALSE;  // 最后一页显示完成之后, 子页面展示标记清除
            break;

        default:
            break;
    }

    STS_Down_Character_Reload_down(current_page->coding); // 短代码
    STS_Down_Character_Reload_down("%s", Key_buf);

    // 针对轮播的子页面切换, 到时间点切换子页面
    if (STS_lcd_rotation_time == 0 && STS_lcd_child_disp_flag == LCD_HAS_CHILD_PAGE_TRUE
            && STS_lcd_child_disp_index < STS_lcd_child_disp_num)
    {
        STS_lcd_child_disp_index++;
        STS_lcd_rotation_time = 5000; // token的每一页展示完, 重置一下更新时间
    }
}


static void lcd_code_05() // 关税指数
{

    STS_Down_Character_Reload_down(current_page->coding);
    sprintf(STS_lcd_displaybuf, "  TI %02d", EEPROM_STS_SAVE_DATA.TariffRate );
    STS_Down_Character_Reload_down(STS_lcd_displaybuf);
    STS_lcd_exec_func_once_flag = LCD_PAGE_EXEC_ONCETIME;
}

static void lcd_code_06() // 测试令牌阅读设备
{
    STS_Down_Character_Reload_down(current_page->coding);
    STS_Down_Character_Reload_down(" NIHIL  ");
    STS_lcd_exec_func_once_flag = LCD_PAGE_EXEC_ONCETIME;
}

static void lcd_code_07() // 最大功率限制
{
    STS_Down_Character_Reload_down(current_page->coding);
    STS_Down_Character_Reload_down("13.800");
    Down_Character_Reload_uint("kw");
}



static void lcd_code_08() // 篡改状态 篡改码
{
    STS_Down_Character_Reload_down(current_page->coding);
    STS_Down_Character_Reload_down("012_____");
    STS_lcd_exec_func_once_flag = LCD_PAGE_EXEC_ONCETIME;
}

static void lcd_code_09() // 有源负载功率
{
    STS_Down_Character_Reload_down(current_page->coding);
    STS_Down_Character_Reload_down("0.00");
    Down_Character_Reload_uint("w");
}

static void lcd_code_10() // 软件版本
{
    char lcd_disp_buf[9] = {0};
    STS_lcd_exec_func_once_flag = LCD_PAGE_EXEC_ONCETIME;
    STS_Down_Character_Reload_down(current_page->coding);
    sprintf(lcd_disp_buf, "%s", YAX_SOFTWARE_VERSION );
    STS_Down_Character_Reload_down(lcd_disp_buf);
}

static void lcd_code_11() // 极限相位功率不平衡
{
    STS_Down_Character_Reload_down(current_page->coding);
    STS_Down_Character_Reload_down("10");
}

static void lcd_code_14() // 加密算法
{
    STS_Down_Character_Reload_down(current_page->coding);
    STS_Down_Character_Reload_down("EA  07");
    STS_lcd_exec_func_once_flag = LCD_PAGE_EXEC_ONCETIME;
}

static void lcd_code_15() // 支持Jumlahkey更改令牌
{
    STS_Down_Character_Reload_down(current_page->coding);
    STS_Down_Character_Reload_down("2");
}

static void lcd_code_16() // 供应商组代码
{

    STS_Down_Character_Reload_down(current_page->coding);
    sprintf(STS_lcd_displaybuf, "%d", EEPROM_STS_SAVE_DATA.SGC );
    STS_Down_Character_Reload_down(STS_lcd_displaybuf);
    STS_lcd_exec_func_once_flag = LCD_PAGE_EXEC_ONCETIME;
}

static void lcd_code_17() // 密钥到期编号
{
    STS_Down_Character_Reload_down(current_page->coding);
    STS_Down_Character_Reload_down("255");
    STS_lcd_exec_func_once_flag = LCD_PAGE_EXEC_ONCETIME;
}


//解码器参考号（ DRN） 一页
static void lcd_code_18() // 密钥到期编号第一页
{
    STS_lcd_child_disp_num = 2;
    memcpy(STS_lcd_displaybuf, EEPROM_STS_SAVE_DATA.DRN, sizeof(EEPROM_STS_SAVE_DATA.DRN));
    static char DRN[9] = {0};
    memset(DRN, 0, 8);   // 清除显示内容

    switch (STS_lcd_child_disp_index)
    {
        case 1:
            // 前8个数
            FCpyTMem((uint8_t *)DRN, (uint8_t *)STS_lcd_displaybuf, 8);
            STS_lcd_child_disp_flag = 1;  // 需要切换子页面
            break;

        case 2:
            // token的中8位
            FCpyTMem((uint8_t *)DRN, (uint8_t *)STS_lcd_displaybuf + 8, 7);
            STS_lcd_child_disp_flag = 0;  // // 最后一页显示完成之后, 子页面展示标记清楚
            break;

        default:
            break;
    }

    STS_Down_Character_Reload_down(current_page->coding); // 短代码
    STS_Down_Character_Reload_down("%s", DRN);

    // 针对轮播的子页面切换
    if (STS_lcd_rotation_time == 0 && STS_lcd_child_disp_flag == 1 && STS_lcd_child_disp_index < STS_lcd_child_disp_num)   // 到时间点
    {
        STS_lcd_child_disp_index++;
        STS_lcd_rotation_time = 5000; // token的每一页展示完, 重置一下更新时间
    }
}


static void lcd_code_37() // 剩余信用额度(kwh)
{
    // 读取信用额度
    float_t curr_credit = MainData.current_credit;
    STS_Down_Character_Reload_down(current_page->coding);
    STS_Down_Character_Reload_down("%.2f", curr_credit);
    Down_Character_Reload_uint("kwh");
}

static void lcd_code_38() // 累计充值信用额度(kwh)
{

    float_t total_charge_credit = MainData.sts_token_data.total_credit;
    STS_Down_Character_Reload_down(current_page->coding);
    STS_Down_Character_Reload_down("%.2f", EEPROM_STS_TOKEN_DATA.total_credit);
    Down_Character_Reload_uint("kwh");
    STS_lcd_exec_func_once_flag = LCD_PAGE_EXEC_ONCETIME;
}

static void lcd_code_39() // 功率因素
{
    STS_Down_Character_Reload_down(current_page->coding);
    STS_Down_Character_Reload_down("%.3f", EM_VALUE.powerfactor);
}

static void lcd_code_40() // 表观功率
{
    float  power = 0.0f;
    power = ((EM_VALUE.Pa > EM_VALUE.Pb) ? EM_VALUE.Pa : EM_VALUE.Pb);
    STS_Down_Character_Reload_down(current_page->coding);
    STS_Down_Character_Reload_down("%.2f", power);
    Down_Character_Reload_uint("v");
    Down_Character_Reload_uint("a");
}

static void lcd_code_41() // RMS 电压
{
    STS_Down_Character_Reload_down(current_page->coding);
    STS_Down_Character_Reload_down("%.1f", EM_VALUE.Vlot);
    Down_Character_Reload_uint("v");
}

static void lcd_code_44() // RMS交流电电流 A
{
    STS_Down_Character_Reload_down(current_page->coding);
    STS_Down_Character_Reload_down("%.3f", EM_VALUE.Ia);
    Down_Character_Reload_uint("A");
}

static void lcd_code_45() // RMS phase电流 A
{
    float  am = 0;
    am = ((EM_VALUE.Ia > EM_VALUE.Ib) ? EM_VALUE.Ia : EM_VALUE.Ib);
    STS_Down_Character_Reload_down(current_page->coding);
    STS_Down_Character_Reload_down("%.3f", am);
    Down_Character_Reload_uint("A");
}


static void lcd_code_46() // 暂时不清楚什么意思
{
    STS_Down_Character_Reload_down(current_page->coding);
    STS_Down_Character_Reload_down("0.000");
    Down_Character_Reload_uint("A");
}

static void lcd_code_47() // 瞬时功率
{
    float  power = 0;
    power = ((EM_VALUE.Pa > EM_VALUE.Pb) ? EM_VALUE.Pa : EM_VALUE.Pb);
    STS_Down_Character_Reload_down(current_page->coding);
    STS_Down_Character_Reload_down("%.2f", power);
    Down_Character_Reload_uint("W");
}


static void lcd_code_50() // A相电流差值
{
    STS_Down_Character_Reload_down(current_page->coding);
    STS_Down_Character_Reload_down("%.3f", EM_VALUE.Ia_err);
    Down_Character_Reload_uint("A");
}

static void lcd_code_51() // 中性电流差值
{
    STS_Down_Character_Reload_down(current_page->coding);
    STS_Down_Character_Reload_down("0.000");
    Down_Character_Reload_uint("A");
}

static void lcd_code_53() //接受到的 历史总共 费用信令数量
{

    STS_Down_Character_Reload_down(current_page->coding);
    STS_Down_Character_Reload_down("%d", EEPROM_STS_TOKEN_DATA.credit_token_total_num);
    STS_lcd_exec_func_once_flag = LCD_PAGE_EXEC_ONCETIME;
}

static void lcd_code_54() // 最后一次接收到的kwh信用token
{
    static uint8_t data_addr = 0;

    if (HEAP_USE_FLAG == 0)
    {
        data_addr = 0;
        disp_nth_credit_token(1, &data_addr);
    }

    if (heap_buffer != NULL)
    {
        lcd_display_token((char *) heap_buffer + 20 * data_addr);
    }
    else
    {
        lcd_display_token("00000000000000000000");
    }
}


//Last 2nd kWh credit token received
static void lcd_code_55() //收到倒数第二个千瓦时信用令牌
{
    static uint8_t data_addr = 0;

    if (HEAP_USE_FLAG == 0)
    {
        data_addr = 0;
        disp_nth_credit_token(2, &data_addr);
    }

    if (heap_buffer != NULL)
    {
        lcd_display_token((char *) heap_buffer + 20 * data_addr);
    }
    else
    {
        lcd_display_token("00000000000000000000");
    }
}

static void lcd_code_56() //收到倒数第三个千瓦时信用令牌
{
    static uint8_t data_addr = 0;

    if (HEAP_USE_FLAG == 0)
    {
        data_addr = 0;
        disp_nth_credit_token(3, &data_addr);
    }

    if (heap_buffer != NULL)
    {
        lcd_display_token((char *) heap_buffer + 20 * data_addr);
    }
    else
    {
        lcd_display_token("00000000000000000000");
    }
}

static void lcd_code_57() //收到最后第四个千瓦时信用令牌
{
    static uint8_t data_addr = 0;

    if (HEAP_USE_FLAG == 0)
    {
        data_addr = 0;
        disp_nth_credit_token(4, &data_addr);
    }

    if (heap_buffer != NULL)
    {
        lcd_display_token((char *) heap_buffer + 20 * data_addr);
    }
    else
    {
        lcd_display_token("00000000000000000000");
    }
}


static void lcd_code_58() //收到最后第五个千瓦时信用令牌
{
    static uint8_t data_addr = 0;

    if (HEAP_USE_FLAG == 0)
    {
        data_addr = 0;
        disp_nth_credit_token(5, &data_addr);
    }

    if (heap_buffer != NULL)
    {
        lcd_display_token((char *) heap_buffer + 20 * data_addr);
    }
    else
    {
        lcd_display_token("00000000000000000000");
    }
}




static void lcd_code_59() //收到倒数第1个千瓦时信用kwh
{
    STS_lcd_exec_func_once_flag = LCD_PAGE_EXEC_ONCETIME;
    disp_nth_credit_kwh(1);
}

static void lcd_code_60() //收到倒数第2个千瓦时信用kwh
{
    STS_lcd_exec_func_once_flag = LCD_PAGE_EXEC_ONCETIME;
    disp_nth_credit_kwh(2);
}

static void lcd_code_61() //收到倒数第3个千瓦时信用kwh
{
    STS_lcd_exec_func_once_flag = LCD_PAGE_EXEC_ONCETIME;
    disp_nth_credit_kwh(3);
}

static void lcd_code_62() //收到倒数第4个千瓦时信用kwh
{
    STS_lcd_exec_func_once_flag = LCD_PAGE_EXEC_ONCETIME;
    disp_nth_credit_kwh(4);
}

static void lcd_code_63() //收到倒数第5个千瓦时信用kwh
{
    STS_lcd_exec_func_once_flag = LCD_PAGE_EXEC_ONCETIME;
    disp_nth_credit_kwh(5);
}


static void lcd_code_64()// 收到的技术令牌数量
{
    STS_Down_Character_Reload_down(current_page->coding);
    STS_Down_Character_Reload_down("%d", EEPROM_STS_TOKEN_DATA.technical_token_num);
    STS_lcd_exec_func_once_flag = LCD_PAGE_EXEC_ONCETIME;
}

static void lcd_code_65() // 收到的倒数第1个技术令牌
{
    static uint8_t data_addr = 0;

    if (HEAP_USE_FLAG == 0)
    {
        data_addr = 0;
        disp_nth_tech_token(1, &data_addr);
    }

    if (heap_buffer != NULL)
    {
        lcd_display_token((char *) heap_buffer + 20 * data_addr);
    }
    else
    {
        lcd_display_token("00000000000000000000");
    }
}

static void lcd_code_66() // 收到的倒数第2个技术令牌
{
    static uint8_t data_addr = 0;

    if (HEAP_USE_FLAG == 0)
    {
        data_addr = 0;
        disp_nth_tech_token(2, &data_addr);
    }

    if (heap_buffer != NULL)
    {
        lcd_display_token((char *) heap_buffer + 20 * data_addr);
    }
    else
    {
        lcd_display_token("00000000000000000000");
    }
}

static void lcd_code_67() // 收到的倒数第3个技术令牌
{
    static uint8_t data_addr = 0;

    if (HEAP_USE_FLAG == 0)
    {
        data_addr = 0;
        disp_nth_tech_token(3, &data_addr);
    }

    if (heap_buffer != NULL)
    {
        lcd_display_token((char *) heap_buffer + 20 * data_addr);
    }
    else
    {
        lcd_display_token("00000000000000000000");
    }
}

static void lcd_code_68() // 过载导致的跳闸数量
{

    STS_Down_Character_Reload_down(current_page->coding);
    STS_Down_Character_Reload_down("%d", EEPROM_STS_EVENT_DATA.overload_trips);
    STS_lcd_exec_func_once_flag = LCD_PAGE_EXEC_ONCETIME;
}

static void lcd_code_69() // 停电次数 (这里理解为掉电的次数)
{
    STS_Down_Character_Reload_down(current_page->coding);
    STS_Down_Character_Reload_down("%d", EEPROM_STS_EVENT_DATA.power_outage_nums);
    STS_lcd_exec_func_once_flag = LCD_PAGE_EXEC_ONCETIME;
}

static void lcd_code_70() //已打开的终端盖数
{
    uint8_t terminal_box_open_num = 0;
    char open_num[3] = {0};
    // e2 中读取表的开盖次数
    DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_cover_open_numbers);
    memcpy(open_num, MainData.cover_open_numbers.terminal_box_open_number, 2);
    terminal_box_open_num = atoi(open_num);
    STS_Down_Character_Reload_down(current_page->coding);
    STS_Down_Character_Reload_down("%d", terminal_box_open_num);
    STS_lcd_exec_func_once_flag = LCD_PAGE_EXEC_ONCETIME;
}

static void lcd_code_71() // 已经打开的表盖的数量
{
    uint8_t merter_cover_opennum = 0;
    char open_num[3] = {0};
    // e2 中读取表的开盖次数
    DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_cover_open_numbers);
    memcpy(open_num, MainData.cover_open_numbers.merter_cover_open_number, 2);
    merter_cover_opennum = atoi(open_num);
    STS_Down_Character_Reload_down(current_page->coding);
    STS_Down_Character_Reload_down("%d", merter_cover_opennum);
    STS_lcd_exec_func_once_flag = LCD_PAGE_EXEC_ONCETIME;
}

static void lcd_code_72() // 篡改事件的总数 (没做, 不清楚)
{
    STS_Down_Character_Reload_down(current_page->coding);
    STS_Down_Character_Reload_down("0");
    STS_lcd_exec_func_once_flag = LCD_PAGE_EXEC_ONCETIME;
}

static void lcd_code_73() //负消耗千瓦时信用kwh
{
    float naga_consum_credit = 0.0f;

    if (MainData.current_credit >= 0)
    {
        naga_consum_credit = 0.0f;
    }
    else
    {
        naga_consum_credit = MainData.current_credit;
    }

    STS_Down_Character_Reload_down(current_page->coding);
    STS_Down_Character_Reload_down("%.2f", naga_consum_credit);
    Down_Character_Reload_uint("kwh");
    STS_lcd_exec_func_once_flag = LCD_PAGE_EXEC_ONCETIME;
}

static void lcd_code_74() // 硬件版本
{
    STS_Down_Character_Reload_down(current_page->coding);
    STS_Down_Character_Reload_down("%s", hardware_version);
    STS_lcd_exec_func_once_flag = LCD_PAGE_EXEC_ONCETIME;
}

static void lcd_code_75() //  表号和 18 号处理步骤一样
{

    lcd_display_meter_id();


}

static void lcd_code_76() //  恒定的meters
{
    STS_Down_Character_Reload_down(current_page->coding);
    STS_Down_Character_Reload_down("1600");
}

static void lcd_code_77() // SGC 同16
{
    lcd_code_16();
}


static void lcd_code_78() // 看不清
{
    STS_Down_Character_Reload_down(current_page->coding);
    STS_Down_Character_Reload_down("30");
}

static void lcd_code_79() // (低信用额度)报警信用下限
{
    STS_Down_Character_Reload_down(current_page->coding);
    STS_Down_Character_Reload_down("%.2f", EEPROM_STS_EVENT_DATA.lowlimit_credit);
    Down_Character_Reload_uint("kwh");
    STS_lcd_exec_func_once_flag = LCD_PAGE_EXEC_ONCETIME;
}

static void lcd_code_81() // 预计信贷到期时间 (不确定)
{
    STS_Down_Character_Reload_down(current_page->coding);
    STS_Down_Character_Reload_down("0");
    STS_lcd_exec_func_once_flag = LCD_PAGE_EXEC_ONCETIME;
}

static void lcd_code_82() // 最终篡改时间 (数据没做, 不知道篡改是什么操作)
{
    // 获取最终篡改时间
    FLASH_DataLayer_operation(flash_MAINDATA_READ, flash_DATALAYER_OPERATION_final_tampering_time);
    // 展示数据
    lcd_display_time(heap_buffer);
}

static void lcd_code_83() // 上月耗电量
{
    STS_Down_Character_Reload_down(current_page->coding);
    STS_Down_Character_Reload_down("%.2f", EEPROM_STS_EVENT_DATA.recently_consum_credit.consum_credit_last_mon);
    Down_Character_Reload_uint("kwh");
    STS_lcd_exec_func_once_flag = LCD_PAGE_EXEC_ONCETIME;
}

static void lcd_code_84() // 倒数第二月耗电量
{
    STS_Down_Character_Reload_down(current_page->coding);
    STS_Down_Character_Reload_down("%.2f", EEPROM_STS_EVENT_DATA.recently_consum_credit.consum_credit_last2_mon);
    Down_Character_Reload_uint("kwh");
    STS_lcd_exec_func_once_flag = LCD_PAGE_EXEC_ONCETIME;
}

static void lcd_code_85() // 倒数第三月耗电量
{

    STS_Down_Character_Reload_down(current_page->coding);
    STS_Down_Character_Reload_down("%.2f", EEPROM_STS_EVENT_DATA.recently_consum_credit.consum_credit_last3_mon);
    Down_Character_Reload_uint("kwh");
    STS_lcd_exec_func_once_flag = LCD_PAGE_EXEC_ONCETIME;
}

static void lcd_code_86() // 最后一次过载跳闸时间
{
    FLASH_DataLayer_operation(flash_MAINDATA_READ, flash_DATALAYER_OPERATION_overload_trip_time_his);
    lcd_display_time(heap_buffer + 24 * ((EEPROM_STS_EVENT_DATA.overload_trips + 1) % 2));
}

static void lcd_code_87() // 倒数第二次过载跳闸时间
{
    FLASH_DataLayer_operation(flash_MAINDATA_READ, flash_DATALAYER_OPERATION_overload_trip_time_his);
    lcd_display_time(heap_buffer + 24 * ((EEPROM_STS_EVENT_DATA.overload_trips) % 2));
}

static void lcd_code_88() // 上次掉电时间
{
//    DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_meter_power_outage_time);
//    lcd_display_time(heap_buffer);
}

static void lcd_code_89() // 上次电源坏了时间
{
    FLASH_DataLayer_operation(flash_MAINDATA_READ, flash_DATALAYER_OPERATION_power_source_wentout_time);
    lcd_display_time(heap_buffer);
}

static void lcd_code_90() // 倒数第一终端关闭时间
{
    FLASH_DataLayer_operation(flash_MAINDATA_READ, flash_DATALAYER_OPERATION_terminal_close_time_his);
    lcd_display_time(heap_buffer + 24 * ((EEPROM_STS_EVENT_DATA.termincal_close_num + 1) % 2));
}

static void lcd_code_91() // 倒数第二终端关闭时间
{
    FLASH_DataLayer_operation(flash_MAINDATA_READ, flash_DATALAYER_OPERATION_terminal_close_time_his);
    lcd_display_time(heap_buffer + 24 * ((EEPROM_STS_EVENT_DATA.termincal_close_num) % 2));
}

static void lcd_code_92() // 最后一次开盖时间
{
    FLASH_DataLayer_operation(flash_MAINDATA_READ, flash_DATALAYER_OPERATION_last_meter_cover_open_time);
    lcd_display_time(heap_buffer);
}

static void lcd_code_93() // 本月最大功率
{

    STS_Down_Character_Reload_down(current_page->coding);
    STS_Down_Character_Reload_down("%.2f", EEPROM_STS_EVENT_DATA.maximum_power_this_mon);
    Down_Character_Reload_uint("w");
    STS_lcd_exec_func_once_flag = LCD_PAGE_EXEC_ONCETIME;
}


static void lcd_code_94() // 最大功率时间
{
    FLASH_DataLayer_operation(flash_MAINDATA_READ, flash_DATALAYER_OPERATION_max_power_this_mon_time);
    lcd_display_time(heap_buffer);
}

static void lcd_code_95() // 当前时间
{
    char date_arr[9] = {0};
    sprintf(date_arr, "%02d:%02d:%02d",
            ByteBCD2HEX(MainData.mytmstruct.tm_hour),
            ByteBCD2HEX(MainData.mytmstruct.tm_min),
            ByteBCD2HEX(MainData.mytmstruct.tm_sec));
    STS_Down_Character_Reload_down(current_page->coding); // 短代码
    STS_Down_Character_Reload_down("%s", date_arr);
}


static void lcd_code_96() // 当前日期
{
    char date_arr[9] = {'\0'};
    struct tm display_time =  MainData.mytmstruct;
    sprintf(date_arr, "%02d-%02d-%02d",
            ByteBCD2HEX(MainData.mytmstruct.tm_mday),
            ByteBCD2HEX(MainData.mytmstruct.tm_mon),
            ByteBCD2HEX(MainData.mytmstruct.tm_year));
    STS_Down_Character_Reload_down(current_page->coding); // 短代码
    STS_Down_Character_Reload_down("%s", date_arr);
}


static void lcd_code_99() // 校验和软件 + 功能
{
    char check_arr[8] = {0};
    STS_Down_Character_Reload_down(current_page->coding); // 短代码
    STS_Down_Character_Reload_down("%s", check_arr);
    STS_lcd_exec_func_once_flag = LCD_PAGE_EXEC_ONCETIME;
}


/*-------------------------------------------------------
函数名：lcd_display_meter_id
描  述：lcd屏幕显示表号函数
输  入：bcd_data_buf: bcd数据存储的字节数组, 一般都是以int类型存储
输  出：无
返回值：无
-------------------------------------------------------*/
static void lcd_display_meter_id(void)
{
    STS_lcd_child_disp_num = 2; // 子页面个数

    memset(STS_lcd_displaybuf, 0, sizeof(STS_lcd_displaybuf));

    // 表号转化成字符串格式
    memcpy(STS_lcd_displaybuf, MainData.meter_info.meter_num, 12 );

    char meter_id_data[9] = {0};

    // 根据子页面定时切换屏幕
    switch (STS_lcd_child_disp_index)
    {
        case 1:
            // 前8位
            FCpyTMem((uint8_t *)meter_id_data, (uint8_t *)STS_lcd_displaybuf, 8);
            meter_id_data[8] = '\0';
            STS_lcd_child_disp_flag = 1;  // 需要切换子页面
            break;

        case 2:
            // 后四位
            FCpyTMem((uint8_t *)meter_id_data, (uint8_t *)(STS_lcd_displaybuf + 8), 8);
            meter_id_data[8] = '\0';
            STS_lcd_child_disp_flag = 0;  // 需要切换子页面
            break;

        default:
            break;
    }

    STS_Down_Character_Reload_down(current_page->coding); // 短代码
    STS_Down_Character_Reload_down("%s", meter_id_data);

    // 针对轮播的子页面切换
    if (STS_lcd_rotation_time == 0 && STS_lcd_child_disp_flag == 1 && STS_lcd_child_disp_index < STS_lcd_child_disp_num)   // 到时间点
    {
        STS_lcd_child_disp_index++;
        STS_lcd_rotation_time = 5000; // 一页展示完, 重置一下更新时间
    }
}



/*-------------------------------------------------------
函数名：lcd_display_time
描  述：lcd屏幕显示时间函数
输  入：bcd_data_buf: bcd数据存储的字节数组, 一般都是以int类型存储
输  出：无
返回值：无
-------------------------------------------------------*/
static void lcd_display_time(uint8_t* bcd_data_buf)
{
    STS_lcd_child_disp_num = 2; // 子页面个数
    int *timeaddr = (int *)bcd_data_buf;
    // 日期转化成字符串格式
    sprintf(STS_lcd_displaybuf, "%02d-%02d-%02d%02d:%02d:%02d",
            ByteBCD2HEX(timeaddr[5]),
            ByteBCD2HEX(timeaddr[4]),
            ByteBCD2HEX(timeaddr[3]),
            ByteBCD2HEX(timeaddr[2]),
            ByteBCD2HEX(timeaddr[1]),
            ByteBCD2HEX(timeaddr[0]));
    char date_arr[9] = {0};

    // 根据子页面定时切换屏幕
    switch (STS_lcd_child_disp_index)
    {
        case 1:
            // 年月日
            FCpyTMem((uint8_t *)date_arr, (uint8_t *)STS_lcd_displaybuf, 8);
            date_arr[8] = '\0';
            STS_lcd_child_disp_flag = 1;  // 需要切换子页面
            break;

        case 2:
            // 时分秒
            FCpyTMem((uint8_t *)date_arr, (uint8_t *)(STS_lcd_displaybuf + 8), 8);
            date_arr[8] = '\0';
            STS_lcd_child_disp_flag = 0;  // 需要切换子页面
            break;

        default:
            break;
    }

    STS_Down_Character_Reload_down(current_page->coding); // 短代码
    STS_Down_Character_Reload_down("%s", date_arr);

    // 针对轮播的子页面切换
    if (STS_lcd_rotation_time == 0 && STS_lcd_child_disp_flag == 1 && STS_lcd_child_disp_index < STS_lcd_child_disp_num)   // 到时间点
    {
        STS_lcd_child_disp_index++;
        STS_lcd_rotation_time = 5000; // 一页展示完, 重置一下更新时间
    }
}



// 屏幕展示指定的TOKEN key
static void lcd_display_token(char * dest_token)
{
    static char token_addr[9] = {0}; // token屏幕展示数组
    STS_lcd_child_disp_num = 3; // 子页面个数
    memcpy(STS_lcd_displaybuf, dest_token, 20);    // 将屏幕显示
    memset(token_addr, 0, 9);  // 重置显示数组

    // 根据子页面定时切换屏幕
    switch (STS_lcd_child_disp_index)
    {
        case 1:
            // token的前8位
            FCpyTMem((uint8_t *)token_addr, (uint8_t *)STS_lcd_displaybuf, 8);
            STS_lcd_child_disp_flag = 1;  // 需要切换子页面
            break;

        case 2:
            // token的中8位
            FCpyTMem((uint8_t *)token_addr, (uint8_t *)STS_lcd_displaybuf + 8, 8);
            STS_lcd_child_disp_flag = 1;  // 需要切换子页面
            break;

        case 3:
            // token的后4位
            FCpyTMem((uint8_t *)token_addr, (uint8_t *)STS_lcd_displaybuf + 16, 4);
            //						token_addr[4] = '\0';
            STS_lcd_child_disp_flag = 0;
            break;

        default:
            break;
    }

    STS_Down_Character_Reload_down(current_page->coding); // 短代码
    STS_Down_Character_Reload_down("%s", token_addr);
    //				log_print1(LL_ALL , "%s", token_addr);

    // 针对轮播的子页面切换
    if (STS_lcd_rotation_time == 0 && STS_lcd_child_disp_flag == 1 && STS_lcd_child_disp_index < STS_lcd_child_disp_num)   // 到时间点
    {
        STS_lcd_child_disp_index++;
        STS_lcd_rotation_time = 5000; // token的每一页展示完, 重置一下更新时间
    }
}



// 查看最近第n个credit token的处理函数
static void  disp_nth_credit_token(uint8_t find_token_th, uint8_t * data_addr)
{
    if (find_token_th > 5)
    {
        return;
    }

    /*************** 读取历史 credit总token个数 *************/
    uint16_t his_credit_token_num = EEPROM_STS_TOKEN_DATA.credit_token_total_num; // 历史累计的信用token个数

    // 累计token 个数小于要查询的倒数次数
    if (his_credit_token_num < find_token_th)
    {
        return;
    }

    uint8_t lastNth_data_index = 0;	// 要找的第N个token 的index

    if (his_credit_token_num  < 5)
    {
        his_credit_token_num += 5;    // 避免token个数小于5情况下的数据下标异常
    }


    lastNth_data_index = (his_credit_token_num - find_token_th) % 5 ;
    // 读 历史token 数据
    FLASH_DataLayer_operation(flash_MAINDATA_READ, flash_DATALAYER_OPERATION_sts_credit_token_his);
    *data_addr = lastNth_data_index;
}

// 查看倒数第n个充值的kwh信用
static void disp_nth_credit_kwh(uint8_t find_credit_th)
{
    STS_Down_Character_Reload_down(current_page->coding);
    Down_Character_Reload_uint("kwh");
    float_t kwh_credit_f = 0.0f;
    uint8_t   *data_addr  = NULL;
    uint8_t lastNth_data_index = 0;	// 要找的第N个 kwh credit 的index

    // 查询的个数出出错
    if (find_credit_th > 5)
    {
        STS_Down_Character_Reload_down("0.00");
        return;
    }

    uint16_t his_credit_token_num = EEPROM_STS_TOKEN_DATA.credit_token_total_num; // 历史累计的信用token个数


    // 累计 kwh credit	个数小于要查询的 倒数 第几次数
    if (his_credit_token_num < find_credit_th)
    {
        STS_Down_Character_Reload_down("0.00");
        return;
    }

    if (his_credit_token_num  < 5)
    {
        his_credit_token_num += 5;    // 避免token个数小于5情况下的数据下标异常
    }

    lastNth_data_index = (his_credit_token_num - find_credit_th) % 5 ;	// 获取数据的存储起始位置
    FLASH_DataLayer_operation(flash_MAINDATA_READ,
                              flash_DATALAYER_OPERATION_sts_kwh_credit_his);	// 读取历史的kwh 信用数据
    data_addr = heap_buffer + (4 * lastNth_data_index);

    memcpy(&kwh_credit_f, data_addr, 4);
    STS_Down_Character_Reload_down("%.2f", kwh_credit_f);
    // 只调用一次, 用完释放堆内存
    free_heap_data();
    HEAP_USE_FLAG = 0;
}


// 查看最近第n个 技术令牌 的处理函数
static void  disp_nth_tech_token(uint8_t find_token_th, uint8_t * data_addr)
{
    if (find_token_th > 3)
    {
        return;
    }

    uint16_t tech_token_total_num = EEPROM_STS_TOKEN_DATA.technical_token_num; // 历史累计的技术token个数

    // 累计token 个数小于要查询的倒数次数
    if (tech_token_total_num < find_token_th)
    {
        return;
    }

    uint8_t lastNth_data_index = 0;	// 要找的第N个token 的index

    if (tech_token_total_num  < 3)
    {
        tech_token_total_num += 3;    // 避免token个数小于5情况下的数据下标异常
    }

    lastNth_data_index = (tech_token_total_num - find_token_th) % 3 ;
    // 读 历史token 数据
    FLASH_DataLayer_operation(flash_MAINDATA_READ, flash_DATALAYER_OPERATION_sts_tech_token_his);
    *data_addr = lastNth_data_index;
}



/*
如果有特殊场景, 那么切换到lcd的特殊显示模式
*/
void lcd_special_status_switch(void)
{
//    if (METER_OVERLOAD_FLAG && (Lcd_disp_mode != LCD_SPECIAL_STATUS_DISP))
//    {
//        Lcd_disp_mode = LCD_SPECIAL_STATUS_DISP;

//    }
//    else if (METER_RELAYOFF_ERROR_FLAG && (Lcd_disp_mode != LCD_SPECIAL_STATUS_DISP))     // 负载故障页面显示切换
//    {
//        Lcd_disp_mode = LCD_SPECIAL_STATUS_DISP;

//    }
//    else
//    {
//        // 不是特殊情况, 如果在特殊显示模式, 那么退出, 如果不是, 不做处理
//        if ((Lcd_disp_mode == LCD_SPECIAL_STATUS_DISP) &&  !METER_OVERLOAD_FLAG && !METER_RELAYOFF_ERROR_FLAG)
//        {
//            lcd_disp_mode_rst();

//        }
//    }
}


/******************************************************
函数说明:	void overload_disp(void)
作用:			电表过载之后的显示处理
参数:			无
返回

*******************************************************/
static void overload_disp(void)
{
    STS_Down_Character_Reload_down("DY-MORE");
}


static void relayoff_err_disp(void)
{
    STS_Down_Character_Reload_down(" Err202 ");
}

// 功率增加5倍
void more_power_by_5x(void)
{
    STS_Down_Character_Reload_down(" DISCON ");
}

// 滥用显示
void abuse_disp(void)
{
    STS_Down_Character_Reload_down(" CHECK  ");
}

// 数据为空显示
void empty_data_disp(void)
{
    STS_Down_Character_Reload_down("NOTHING ");
}


// 损坏或打开仪表盖
void damage_open_meter_cover(void)
{
    STS_Down_Character_Reload_down("DAMAGED ");
}



// token接收之后函数
void token_accepted_disp(void)
{
    STS_Down_Character_Reload_up("1-000");
}

// token 使用过 函数
void token_used_disp(void)
{
    STS_Down_Character_Reload_up("1-001");
}
// token 过期 函数
void token_expired_disp(void)
{
    STS_Down_Character_Reload_up("1-002");
}

// token 拒绝函数
void token_rejected_disp(void)
{
    STS_Down_Character_Reload_up("1-003");
}
// token MeterKey错误
void token_meterkeyError_disp(void)
{
	STS_Down_Character_Reload_up("1-004");
}
// token输入长度错误
void token_TokenLengthError_disp(void)
{
	STS_Down_Character_Reload_up("1-005");
}

/**********************************************************************
**函数原型:	static void lcd_page_LIST1_M(void)
**函数作用:	单个菜单显示函数
**入口参数:	无
**出口参数:	无
**备    注:

************************************************************************/
static void STS_lcd_page_LIST1_Margin(void)// 余量
{    	
	float_t curr_credit = MainData.current_credit;
	STS_Down_Character_Reload_up("%.1f", curr_credit);
    STS_Down_Character_Reload_down(STS_LCD_PAGE_COLLECTIONS[STS_Menu_Index].coding);
    STS_Down_Character_Reload_uint("kwh");
}

static void STS_lcd_page_LIST1_M(void) // 正向有功总功
{
    sprintf(STS_lcd_displaybuf, "%.1f", (EM_DATA.total_power_active_for));
    STS_Down_Character_Reload_up(STS_lcd_displaybuf);
    STS_Down_Character_Reload_down(STS_LCD_PAGE_COLLECTIONS[STS_Menu_Index].coding);
    STS_Down_Character_Reload_uint("kwh");
}

static void STS_lcd_page_LIST1_CUM_NEGA(void) // 反向有功总功
{
    sprintf(STS_lcd_displaybuf, "%.1f", (EM_DATA.total_power_active_reve));
    STS_Down_Character_Reload_up(STS_lcd_displaybuf);
    STS_Down_Character_Reload_down(STS_LCD_PAGE_COLLECTIONS[STS_Menu_Index].coding);
    STS_Down_Character_Reload_uint("kwh");
}

static void STS_lcd_page_LIST1_T1_POSI(void) // T1有功总功
{
    sprintf(STS_lcd_displaybuf, "%.1f", EM_DATA.total_power_for_active_t1);
    STS_Down_Character_Reload_up(STS_lcd_displaybuf);
    STS_Down_Character_Reload_down(STS_LCD_PAGE_COLLECTIONS[STS_Menu_Index].coding);
    STS_Down_Character_Reload_uint("kwh");
}

static void STS_lcd_page_LIST1_T2_POSI(void) // T2有功总功
{
    sprintf(STS_lcd_displaybuf, "%.1f", EM_DATA.total_power_for_active_t2);
    STS_Down_Character_Reload_up(STS_lcd_displaybuf);
    STS_Down_Character_Reload_down(STS_LCD_PAGE_COLLECTIONS[STS_Menu_Index].coding);
    STS_Down_Character_Reload_uint("kwh");
}

static void STS_lcd_page_LIST1_T3_POSI(void) // T3有功总功
{
    sprintf(STS_lcd_displaybuf, "%.1f", EM_DATA.total_power_for_active_t3);
    STS_Down_Character_Reload_up(STS_lcd_displaybuf);
    STS_Down_Character_Reload_down(STS_LCD_PAGE_COLLECTIONS[STS_Menu_Index].coding);
    STS_Down_Character_Reload_uint("kwh");
}

static void STS_lcd_page_LIST1_T4_POSI(void) // T4有功总功
{
    sprintf(STS_lcd_displaybuf, "%.1f", EM_DATA.total_power_for_active_t4);
    STS_Down_Character_Reload_up(STS_lcd_displaybuf);
    STS_Down_Character_Reload_down(STS_LCD_PAGE_COLLECTIONS[STS_Menu_Index].coding);
    STS_Down_Character_Reload_uint("kwh");
}

static void STS_lcd_page_LIST1_DATA(void) // 日期
{
    sprintf(STS_lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(STS_YEAR),
	ByteBCD2HEX(MainData.mytmstruct.tm_year),
	ByteBCD2HEX(MainData.mytmstruct.tm_mon),
	ByteBCD2HEX(MainData.mytmstruct.tm_mday));
    STS_Down_Character_Reload_up(STS_lcd_displaybuf);
    STS_Down_Character_Reload_down(STS_LCD_PAGE_COLLECTIONS[STS_Menu_Index].coding);
    STS_Down_Character_Reload_uint(" ");
}

static void STS_lcd_page_LIST1_TIME(void) // 时间
{
    sprintf(STS_lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(MainData.mytmstruct.tm_hour),
	ByteBCD2HEX(MainData.mytmstruct.tm_min),
	ByteBCD2HEX(MainData.mytmstruct.tm_sec));
    STS_Down_Character_Reload_up(STS_lcd_displaybuf);
    STS_Down_Character_Reload_down(STS_LCD_PAGE_COLLECTIONS[STS_Menu_Index].coding);
    STS_Down_Character_Reload_uint(" ");
}

static void STS_lcd_page_MET_NUM1(void) // 表号
{
    memset(STS_lcd_displaybuf, 0, sizeof(STS_lcd_displaybuf));
    FCpyTMem((uint8_t*)STS_lcd_displaybuf, &MainData.meter_info.meter_num[8], 4);
    STS_Down_Character_Reload_up((char *)STS_lcd_displaybuf);
    STS_Down_Character_Reload_down(STS_LCD_PAGE_COLLECTIONS[STS_Menu_Index].coding);
    STS_Down_Character_Reload_uint(" ");
}

static void STS_lcd_page_MET_NUM2(void) // 表号
{
    memset(STS_lcd_displaybuf, 0, sizeof(STS_lcd_displaybuf));
    FCpyTMem((uint8_t*)STS_lcd_displaybuf, MainData.meter_info.meter_num, 8);
    STS_Down_Character_Reload_up((char *)STS_lcd_displaybuf);
    STS_Down_Character_Reload_down(STS_LCD_PAGE_COLLECTIONS[STS_Menu_Index].coding);
    STS_Down_Character_Reload_uint(" ");
}

static void STS_lcd_page_MD_DATA(void) // 当月最大需量日期
{
    sprintf(STS_lcd_displaybuf, "%02d.%02d.%02d", ByteBCD2HEX(MainData.all_energy.max_demand_Billing.year),
	ByteBCD2HEX(MainData.all_energy.max_demand_Billing.month),
	ByteBCD2HEX(MainData.all_energy.max_demand_Billing.day));
    STS_Down_Character_Reload_up(STS_lcd_displaybuf);
    STS_Down_Character_Reload_down(STS_LCD_PAGE_COLLECTIONS[STS_Menu_Index].coding);
    STS_Down_Character_Reload_uint(" ");
}

static void STS_lcd_page_MD_TIME(void) // 当月最大需量时间
{
    sprintf(STS_lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(MainData.all_energy.max_demand_Billing.hour),
	ByteBCD2HEX(MainData.all_energy.max_demand_Billing.minute),
	ByteBCD2HEX(MainData.all_energy.max_demand_Billing.second));
    STS_Down_Character_Reload_up(STS_lcd_displaybuf);
    STS_Down_Character_Reload_down(STS_LCD_PAGE_COLLECTIONS[STS_Menu_Index].coding);
    STS_Down_Character_Reload_uint(" ");
}

static void STS_lcd_page_MD(void) // 当月最大需量
{
    sprintf(STS_lcd_displaybuf, "%.1f", MainData.all_energy.max_demand_Billing.MD / 1000);
    STS_Down_Character_Reload_up(STS_lcd_displaybuf);
    STS_Down_Character_Reload_down(STS_LCD_PAGE_COLLECTIONS[STS_Menu_Index].coding);
    STS_Down_Character_Reload_uint("kw");
}

static void STS_lcd_page_LIST2_V(void) // 电压
{
    sprintf(STS_lcd_displaybuf, "%.2f", EM_VALUE.Vlot);
    STS_Down_Character_Reload_up(STS_lcd_displaybuf);
    STS_Down_Character_Reload_down(STS_LCD_PAGE_COLLECTIONS[STS_Menu_Index].coding);
    STS_Down_Character_Reload_uint("v");
}

static void STS_lcd_page_LIST2_PHASE_C(void) // 火线电流
{
    float  am = 0;
    am = EM_VALUE.Ia;
    sprintf(STS_lcd_displaybuf, "%.4f", am);
    STS_Down_Character_Reload_up(STS_lcd_displaybuf);
    STS_Down_Character_Reload_down(STS_LCD_PAGE_COLLECTIONS[STS_Menu_Index].coding);
    STS_Down_Character_Reload_uint("a");
}

static void STS_lcd_page_LIST2_NEU_C(void) // 中性电流（零线电流）
{
    bm =  EM_VALUE.Ib;
    sprintf(STS_lcd_displaybuf, "%.4f", bm);
    STS_Down_Character_Reload_up(STS_lcd_displaybuf);
    STS_Down_Character_Reload_down(STS_LCD_PAGE_COLLECTIONS[STS_Menu_Index].coding);
    STS_Down_Character_Reload_uint("a");
}

static void STS_lcd_page_LIST2_POW_FAC(void) // 功率因数
{
    sprintf(STS_lcd_displaybuf, "%.2f", 	EM_VALUE.powerfactor);
    STS_Down_Character_Reload_up(STS_lcd_displaybuf);
    STS_Down_Character_Reload_down(STS_LCD_PAGE_COLLECTIONS[STS_Menu_Index].coding);
}

static void STS_lcd_page_LIST2_F(void) // 频率
{
    sprintf(STS_lcd_displaybuf, "%.2f", EM_VALUE.frequency);
    STS_Down_Character_Reload_up(STS_lcd_displaybuf);
    STS_Down_Character_Reload_down(STS_LCD_PAGE_COLLECTIONS[STS_Menu_Index].coding);
    STS_Down_Character_Reload_uint("");
}

static void STS_lcd_page_LIST2_POWER(void) // 实时功率
{
    float  power = 0;
    power = ((EM_VALUE.Pa > EM_VALUE.Pb) ? EM_VALUE.Pa : EM_VALUE.Pb);
    sprintf(STS_lcd_displaybuf, "%.4f", power / 1000);
    STS_Down_Character_Reload_up(STS_lcd_displaybuf);
    STS_Down_Character_Reload_down(STS_LCD_PAGE_COLLECTIONS[STS_Menu_Index].coding);
    STS_Down_Character_Reload_uint("kw");
}

static void STS_lcd_page_LIST2_B1_MD(void) // B1最大需量（上一个月当月）
{
    sprintf(STS_lcd_displaybuf, "%.1f", MainData.all_energy.max_demand_Billing1.MD / 1000);
    STS_Down_Character_Reload_up(STS_lcd_displaybuf);
    STS_Down_Character_Reload_down(STS_LCD_PAGE_COLLECTIONS[STS_Menu_Index].coding);
    STS_Down_Character_Reload_uint("kw");
}


static void STS_lcd_page_LIST2_B1_MD_DATA(void) // B1最大需量日期（上一个月当月）
{
    sprintf(STS_lcd_displaybuf, "%02d.%02d.%02d", ByteBCD2HEX(MainData.all_energy.max_demand_Billing1.year),
	ByteBCD2HEX(MainData.all_energy.max_demand_Billing1.month),
	ByteBCD2HEX(MainData.all_energy.max_demand_Billing1.day));
    STS_Down_Character_Reload_up(STS_lcd_displaybuf);
    STS_Down_Character_Reload_down(STS_LCD_PAGE_COLLECTIONS[STS_Menu_Index].coding);
    STS_Down_Character_Reload_uint(" ");
}

static void STS_lcd_page_LIST2_B1_MD_TIME(void) // B1最大需量时间（上一个月当月）
{
    sprintf(STS_lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(MainData.all_energy.max_demand_Billing1.hour),
	ByteBCD2HEX(MainData.all_energy.max_demand_Billing1.minute),
	ByteBCD2HEX(MainData.all_energy.max_demand_Billing1.second));
    STS_Down_Character_Reload_up(STS_lcd_displaybuf);
    STS_Down_Character_Reload_down(STS_LCD_PAGE_COLLECTIONS[STS_Menu_Index].coding);
    STS_Down_Character_Reload_uint(" ");
}

static void STS_lcd_page_LIST2_B2_MD(void) // B2最大需量（上两个月当月）
{
    sprintf(STS_lcd_displaybuf, "%.1f", MainData.all_energy.max_demand_Billing2.MD / 1000);
    STS_Down_Character_Reload_up(STS_lcd_displaybuf);
    STS_Down_Character_Reload_down(STS_LCD_PAGE_COLLECTIONS[STS_Menu_Index].coding);
    STS_Down_Character_Reload_uint("kw");
}

static void STS_lcd_page_LIST2_B2_MD_DATA(void) // B2最大需量日期（上两个月当月）
{
    sprintf(STS_lcd_displaybuf, "%02d.%02d.%02d", ByteBCD2HEX(MainData.all_energy.max_demand_Billing2.year),
	ByteBCD2HEX(MainData.all_energy.max_demand_Billing2.month),
	ByteBCD2HEX(MainData.all_energy.max_demand_Billing2.day));
    STS_Down_Character_Reload_up(STS_lcd_displaybuf);
    STS_Down_Character_Reload_down(STS_LCD_PAGE_COLLECTIONS[STS_Menu_Index].coding);
    STS_Down_Character_Reload_uint(" ");
}

static void STS_lcd_page_LIST2_B2_MD_TIME(void) // B2最大需量时间（上两个月当月）
{
    sprintf(STS_lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(MainData.all_energy.max_demand_Billing2.hour),
	ByteBCD2HEX(MainData.all_energy.max_demand_Billing2.minute),
	ByteBCD2HEX(MainData.all_energy.max_demand_Billing2.second));
    STS_Down_Character_Reload_up(STS_lcd_displaybuf);
    STS_Down_Character_Reload_down(STS_LCD_PAGE_COLLECTIONS[STS_Menu_Index].coding);
    STS_Down_Character_Reload_uint(" ");
}

static void STS_lcd_page_LIST3_B1_POSI(void) // Billing 1历史1月有功（上一个月当月）
{
    sprintf(STS_lcd_displaybuf, "%.1f", MainData.energy_total_energy_B1ToB12[0]);
    STS_Down_Character_Reload_up(STS_lcd_displaybuf);
    STS_Down_Character_Reload_down(STS_LCD_PAGE_COLLECTIONS[STS_Menu_Index].coding);
    STS_Down_Character_Reload_uint("kwh");
}

static void STS_lcd_page_LIST3_B2_POSI(void) // Billing 2历史2月有功（上两个月当月）
{
    sprintf(STS_lcd_displaybuf, "%.1f", MainData.energy_total_energy_B1ToB12[1]);
    STS_Down_Character_Reload_up(STS_lcd_displaybuf);
    STS_Down_Character_Reload_down(STS_LCD_PAGE_COLLECTIONS[STS_Menu_Index].coding);
    STS_Down_Character_Reload_uint("kwh");
}

static void STS_lcd_page_LIST3_B3_POSI(void) // Billing 3历史3月有功（上三个月当月）
{
    sprintf(STS_lcd_displaybuf, "%.1f", MainData.energy_total_energy_B1ToB12[2]);
    STS_Down_Character_Reload_up(STS_lcd_displaybuf);
    STS_Down_Character_Reload_down(STS_LCD_PAGE_COLLECTIONS[STS_Menu_Index].coding);
    STS_Down_Character_Reload_uint("kwh");
}

static void STS_lcd_page_LIST3_B4_POSI(void) // Billing 4历史4月有功（上四个月当月）
{
    sprintf(STS_lcd_displaybuf, "%.1f", MainData.energy_total_energy_B1ToB12[3]);
    STS_Down_Character_Reload_up(STS_lcd_displaybuf);
    STS_Down_Character_Reload_down(STS_LCD_PAGE_COLLECTIONS[STS_Menu_Index].coding);
    STS_Down_Character_Reload_uint("kwh");
}

static void STS_lcd_page_LIST3_B5_POSI(void) // Billing 5历史5月有功（上五个月当月）
{
    sprintf(STS_lcd_displaybuf, "%.1f", MainData.energy_total_energy_B1ToB12[4]);
    STS_Down_Character_Reload_up(STS_lcd_displaybuf);
    STS_Down_Character_Reload_down(STS_LCD_PAGE_COLLECTIONS[STS_Menu_Index].coding);
    STS_Down_Character_Reload_uint("kwh");
}

static void STS_lcd_page_LIST3_B6_POSI(void) // Billing 6历史6月有功（上六个月当月）
{
    sprintf(STS_lcd_displaybuf, "%.1f", MainData.energy_total_energy_B1ToB12[5]);
    STS_Down_Character_Reload_up(STS_lcd_displaybuf);
    STS_Down_Character_Reload_down(STS_LCD_PAGE_COLLECTIONS[STS_Menu_Index].coding);
    STS_Down_Character_Reload_uint("kwh");
}









