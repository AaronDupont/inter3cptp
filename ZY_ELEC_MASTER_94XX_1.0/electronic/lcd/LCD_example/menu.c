#include "menu.h"
uint8_t Menu_page = 0;
uint8_t Menu_Index = 0;

time_t main_data = {0};
LCD_Data_t LCD_Data = {

	.TestBuf = {0},
	.TestBuf1 = {0},
	.Unit = {0},
};

void FCpyTMem1(char *des, const char *src, uint8_t len)
{
	while (len--)
	{
		*(des++) = *(src++);
	}
}
void FCpyTMem(uint8_t *des, const uint8_t *src, uint8_t len)
{
	while (len--)
	{
		*(des++) = *(src++);
	}
}
char *float2str(float val, int precision, char *buf)
{
	char *cur, *end;

	sprintf(buf, "%.6f", val);
	if (precision < 6)
	{
		cur = buf + strlen(buf) - 1;
		end = cur - 6 + precision;
		while ((cur > end) && (*cur == '0'))
		{
			*cur = '\0';
			cur--;
		}
	}

	return buf;
}

/*****************************************************************************************************
 **** @brief   : LCD界面分配表
 ******************************************************************************************************/
const lcd_page_fun_t LCD_PAGE_COLLECTIONS[(uint16_t)LCD_PAGE_LIST_MAX] = {

	// 一级菜单

	{.page = LCD_PAGE_LIST1_M, .coding = "1.8.0", .page_display = lcd_page_LIST1_M},
	{.page = LCD_PAGE_LIST1_CUM_NEGA, .coding = "2.8.0", .page_display = lcd_page_LIST1_CUM_NEGA},
	{.page = LCD_PAGE_LIST1_T1_POSI, .coding = "1.8.1", .page_display = lcd_page_LIST1_T1_POSI},
	{.page = LCD_PAGE_LIST1_T2_POSI, .coding = "1.8.2", .page_display = lcd_page_LIST1_T2_POSI},
	{.page = LCD_PAGE_LIST1_T3_POSI, .coding = "1.8.3", .page_display = lcd_page_LIST1_T3_POSI},
	{.page = LCD_PAGE_LIST1_T4_POSI, .coding = "1.8.4", .page_display = lcd_page_LIST1_T4_POSI},
	{.page = LCD_PAGE_LIST1_DATA, .coding = "0.9.2", .page_display = lcd_page_LIST1_DATA},
	{.page = LCD_PAGE_LIST1_TIME, .coding = "0.9.1", .page_display = lcd_page_LIST1_TIME},
	{.page = LCD_PAGE_LIST1_MET_NUM1, .coding = "c.1.0", .page_display = lcd_page_MET_NUM1},
	{.page = LCD_PAGE_LIST1_MET_NUM2, .coding = "c.1.0", .page_display = lcd_page_MET_NUM2},
	{.page = LCD_PAGE_LIST1_MD_DATA, .coding = "1.6.0", .page_display = lcd_page_MD_DATA},
	{.page = LCD_PAGE_LIST1_MD_TIME, .coding = "1.6.0", .page_display = lcd_page_MD_TIME},
	{.page = LCD_PAGE_LIST1_MD, .coding = "1.6.0", .page_display = lcd_page_MD},

	// 二级菜单
	{.page = LCD_PAGE_LIST2_V, .coding = "32.7.0", .page_display = lcd_page_LIST2_V},					// 12
	{.page = LCD_PAGE_LIST2_PHASE_C, .coding = "31.7.0", .page_display = lcd_page_LIST2_PHASE_C},		// 13
	{.page = LCD_PAGE_LIST2_NEU_C, .coding = "51.7.0", .page_display = lcd_page_LIST2_NEU_C},			// 14
	{.page = LCD_PAGE_LIST2_POW_FAC, .coding = "13.7.0", .page_display = lcd_page_LIST2_POW_FAC},		// 15
	{.page = LCD_PAGE_LIST2_F, .coding = "14.7.0", .page_display = lcd_page_LIST2_F},					// 16
	{.page = LCD_PAGE_LIST2_POWER, .coding = "15.7.0", .page_display = lcd_page_LIST2_POWER},			// 17
	{.page = LCD_PAGE_LIST2_B1_MD, .coding = "16.0.1", .page_display = lcd_page_LIST2_B1_MD},			// 18
	{.page = LCD_PAGE_LIST2_B1_MD_DATA, .coding = "16.0.1", .page_display = lcd_page_LIST2_B1_MD_DATA}, // 19
	{.page = LCD_PAGE_LIST2_B1_MD_TIME, .coding = "16.0.1", .page_display = lcd_page_LIST2_B1_MD_TIME}, // 20
	{.page = LCD_PAGE_LIST2_B2_MD, .coding = "16.0.2", .page_display = lcd_page_LIST2_B2_MD},			// 21
	{.page = LCD_PAGE_LIST2_B2_MD_DATA, .coding = "16.0.2", .page_display = lcd_page_LIST2_B2_MD_DATA}, // 22
	{.page = LCD_PAGE_LIST2_B2_MD_TIME, .coding = "16.0.2", .page_display = lcd_page_LIST2_B2_MD_TIME}, // 23

	// 三级菜单
	{.page = LCD_PAGE_LIST3_B1_POSI, .coding = "1.8.0.1", .page_display = lcd_page_LIST3_B1_POSI}, // 24
	{.page = LCD_PAGE_LIST3_B2_POSI, .coding = "1.8.0.2", .page_display = lcd_page_LIST3_B2_POSI}, // 25
	{.page = LCD_PAGE_LIST3_B3_POSI, .coding = "1.8.0.3", .page_display = lcd_page_LIST3_B3_POSI}, // 26
	{.page = LCD_PAGE_LIST3_B4_POSI, .coding = "1.8.0.4", .page_display = lcd_page_LIST3_B4_POSI}, // 27
	{.page = LCD_PAGE_LIST3_B5_POSI, .coding = "1.8.0.5", .page_display = lcd_page_LIST3_B5_POSI}, // 28
	{.page = LCD_PAGE_LIST3_B6_POSI, .coding = "1.8.0.6", .page_display = lcd_page_LIST3_B6_POSI}, // 29

};

void menu_process(void)
{
		key_process();

	if(uw_Delay_lcd_1ms == 0)
	{
		uw_Delay_lcd_1ms = 20;
		LCD_DISPLAY();
	}
	
	
	const lcd_page_fun_t *page_fun = (const lcd_page_fun_t *)&LCD_PAGE_COLLECTIONS[(uint16_t)Menu_Index];
	page_fun->page_display();
	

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
	if (KEY_DOWN_3S_BIT)
	{
		KEY_DOWN_3S_BIT = 0;
		LCD_Clean();
		Menu_page = 0;
		Menu_Index = LCD_PAGE_LIST1_M;
	}
	else if (KEY_DOWN_2S_BIT)
	{
		KEY_DOWN_2S_BIT = 0;
		LCD_Clean();
		Menu_page++;
		if (Menu_page == 0)
			Menu_Index = LCD_PAGE_LIST1_M;
		if (Menu_page == 1)
			Menu_Index = LCD_PAGE_LIST2_V;
		if (Menu_page == 2)
			Menu_Index = LCD_PAGE_LIST3_B1_POSI;
		if (Menu_page >= Menu_page_MAX)
		{
			Menu_page = 0;
		}
	}
	else if (KEY_DOWN_BIT)
	{
		KEY_DOWN_BIT = 0;
		LCD_Clean();
		Menu_Index++;
		if (Menu_page == 0)
		{

			if (Menu_Index > LCD_PAGE_LIST1_MD)
			{
				Menu_Index = LCD_PAGE_LIST1_M;
			}
		}
		else if (Menu_page == 1)
		{
			if (Menu_Index > LCD_PAGE_LIST2_B2_MD_TIME)
			{
				Menu_Index = LCD_PAGE_LIST2_V;
			}
		}
		else if (Menu_page == 2)
		{
			if (Menu_Index > LCD_PAGE_LIST3_B6_POSI)
			{
				Menu_Index = LCD_PAGE_LIST3_B1_POSI;
			}
		}
	}
}
/*****************************************************************************************************
 **** @defgroup: static void lcd_page_display_m(void)
 **** @brief   : LCD显示单个界面-
 **** @param    {*}
 **** @return   {*}
 ******************************************************************************************************/
static void lcd_page_LIST1_M(void) // 正向总功显示
{

	Down_Character_Reload_up("1");
	Down_Character_Reload_down(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
	Down_Character_Reload_uint("kwh");
}
static void lcd_page_LIST1_CUM_NEGA(void) // 反向总功
{
Down_Character_Reload_up("2");
	Down_Character_Reload_down(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
	Down_Character_Reload_uint("kwh");
}
static void lcd_page_LIST1_T1_POSI(void) // 正向T1功率
{
Down_Character_Reload_up("3");
	Down_Character_Reload_down(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
	Down_Character_Reload_uint("kw");
}
static void lcd_page_LIST1_T2_POSI(void) // 正向T2功率
{
Down_Character_Reload_up("4");
	Down_Character_Reload_down(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
	Down_Character_Reload_uint("kw");
}

static void lcd_page_LIST1_T3_POSI(void) // 正向T3功率
{
Down_Character_Reload_up("5");
	Down_Character_Reload_down(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
	Down_Character_Reload_uint("kw");
}
static void lcd_page_LIST1_T4_POSI(void) // 正向T4功率
{
	Down_Character_Reload_up("6");
	Down_Character_Reload_down(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
	Down_Character_Reload_uint("kw");
}
static void lcd_page_LIST1_DATA(void) // 日期
{

	Down_Character_Reload_up("7");
	Down_Character_Reload_down(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
}
static void lcd_page_LIST1_TIME(void) // 时间
{

	Down_Character_Reload_up("8");
	Down_Character_Reload_down(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
}
static void lcd_page_MET_NUM1(void) // 表号
{
Down_Character_Reload_up("9");
	Down_Character_Reload_down(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
}

static void lcd_page_MET_NUM2(void) // 表号
{
	Down_Character_Reload_up("10");
	Down_Character_Reload_down(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
}
static void lcd_page_MD_DATA(void) // 最大需量日期
{
Down_Character_Reload_up("11");
	Down_Character_Reload_down(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
}
static void lcd_page_MD_TIME(void) // 最大需量时间
{
	Down_Character_Reload_up("12");
	Down_Character_Reload_down(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
}
static void lcd_page_MD(void) // 最大需量功率
{
	Down_Character_Reload_up("13");
	Down_Character_Reload_down(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
	Down_Character_Reload_uint("kw");
}

static void lcd_page_LIST2_V(void) // 电压
{
	Down_Character_Reload_up("14");
	Down_Character_Reload_down(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
	Down_Character_Reload_uint("v");
}
static void lcd_page_LIST2_PHASE_C(void) // 电流
{
	Down_Character_Reload_up("15");
	Down_Character_Reload_down(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
	Down_Character_Reload_uint("a");
}
static void lcd_page_LIST2_NEU_C(void) // 中性电流
{

	Down_Character_Reload_up("16");
	Down_Character_Reload_down(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
	Down_Character_Reload_uint("a");
}
static void lcd_page_LIST2_POW_FAC(void) // 功率因数
{
Down_Character_Reload_up("17");
	Down_Character_Reload_down(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
}
static void lcd_page_LIST2_F(void) // 频率
{
	Down_Character_Reload_up("18");
	Down_Character_Reload_down(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
	Down_Character_Reload_uint("h");
}
static void lcd_page_LIST2_POWER(void) // 实时功率
{
	Down_Character_Reload_up("19");
	Down_Character_Reload_down(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
	Down_Character_Reload_uint("kw");
}
static void lcd_page_LIST2_B1_MD(void) // B1最大需量功率
{

	Down_Character_Reload_up("20");
	Down_Character_Reload_down(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
	Down_Character_Reload_uint("kw");
}
static void lcd_page_LIST2_B1_MD_DATA(void) // B1最大需量日期
{
	Down_Character_Reload_up("21");
	Down_Character_Reload_down(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
}
static void lcd_page_LIST2_B1_MD_TIME(void) // B1最大需量时间
{
Down_Character_Reload_up("22");
	Down_Character_Reload_down(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
}
static void lcd_page_LIST2_B2_MD(void) // B2最大需量功率
{
Down_Character_Reload_up("23");
	Down_Character_Reload_down(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
	Down_Character_Reload_uint("kw");
}
static void lcd_page_LIST2_B2_MD_DATA(void) // B2最大需量日期
{
	Down_Character_Reload_up("24");
	Down_Character_Reload_down(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
}
static void lcd_page_LIST2_B2_MD_TIME(void) // B2最大需量时间
{
	Down_Character_Reload_up("25");
	Down_Character_Reload_down(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
}

static void lcd_page_LIST3_B1_POSI(void) // 上2月正向功率
{
	Down_Character_Reload_up("26");
	Down_Character_Reload_down(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
	Down_Character_Reload_uint("kw");
}
static void lcd_page_LIST3_B2_POSI(void) // 上4月正向功率
{
	Down_Character_Reload_up("27");
	Down_Character_Reload_down(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
	Down_Character_Reload_uint("kw");
}
static void lcd_page_LIST3_B3_POSI(void) // 上6月正向功率
{
	Down_Character_Reload_up("28");
	Down_Character_Reload_down(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
	Down_Character_Reload_uint("kw");
}
static void lcd_page_LIST3_B4_POSI(void) // 上8月正向功率
{
	Down_Character_Reload_up("29");
	Down_Character_Reload_down(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
	Down_Character_Reload_uint("kw");
}
static void lcd_page_LIST3_B5_POSI(void) // 上10月正向功率
{
	Down_Character_Reload_up("30");
	Down_Character_Reload_down(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
	Down_Character_Reload_uint("kw");
}
static void lcd_page_LIST3_B6_POSI(void) // 上12月正向功率
{
	
	Down_Character_Reload_up("31");
	Down_Character_Reload_down(LCD_PAGE_COLLECTIONS[Menu_Index].coding);
	Down_Character_Reload_uint("kw");
}
