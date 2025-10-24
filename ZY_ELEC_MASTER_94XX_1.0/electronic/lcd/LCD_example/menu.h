#ifndef __MENU_H
#define __MENU_H
#include "v_stdio.h"
#include "lcd.h"
#include "key.h"
typedef struct
{
    char TestBuf[10];  // 字符串  控制8个主数字及符号 例"2023.02.23"
    char TestBuf1[11]; // 字符串 控制obis索引例 "1.0.8.1"
    char Unit[3];      // 字符串 控制符号 例 "KWH" 注意 W优先级比V/A高
} LCD_Data_t;
extern LCD_Data_t LCD_Data;

// #define LCD_DATA_TIME_YY main_data.Year Seconds   //时间-年
// #define LCD_DATA_TIME_MM main_data.Month    //时间-月
// #define LCD_DATA_TIME_DD main_data.Day    //时间-日
// #define LCD_DATA_TIME_hh main_data.Hours    //时间-时
// #define LCD_DATA_TIME_mm main_data.Minutes   //时间-分
// #define LCD_DATA_TIME_ss main_data.Seconds    //时间-秒
// #define LCD_DATA_TIME_ww main_data.week    //时间-周
// extern  time_t  main_data;

/*****************************************************************************************************
 **** @brief   : LCD界面枚举表
 ******************************************************************************************************/
typedef enum
{
    // 主界面分支

    LCD_PAGE_LIST1_M = 0,    // 正向总功
    LCD_PAGE_LIST1_CUM_NEGA, // 反向总功
    LCD_PAGE_LIST1_T1_POSI,  // 正向T1功率
    LCD_PAGE_LIST1_T2_POSI,  // 正向T2功率
    LCD_PAGE_LIST1_T3_POSI,  // 正向T3功率
    LCD_PAGE_LIST1_T4_POSI,  // 正向T4功率
    LCD_PAGE_LIST1_DATA,     // 日期
    LCD_PAGE_LIST1_TIME,     // 时间
    LCD_PAGE_LIST1_MET_NUM1, // 表号
    LCD_PAGE_LIST1_MET_NUM2, // 表号
    LCD_PAGE_LIST1_MD_DATA,  // 最大需量日期
    LCD_PAGE_LIST1_MD_TIME,  // 最大需量时间
    LCD_PAGE_LIST1_MD,       // 最大需量功率

    LCD_PAGE_LIST2_V,          // 电压
    LCD_PAGE_LIST2_PHASE_C,    // 电流
    LCD_PAGE_LIST2_NEU_C,      // 中性电流
    LCD_PAGE_LIST2_POW_FAC,    // 功率因数
    LCD_PAGE_LIST2_F,          // 频率
    LCD_PAGE_LIST2_POWER,      // 实时功率
    LCD_PAGE_LIST2_B1_MD,      // B1最大需量功率
    LCD_PAGE_LIST2_B1_MD_DATA, // B1最大需量日期
    LCD_PAGE_LIST2_B1_MD_TIME, // B1最大需量时间
    LCD_PAGE_LIST2_B2_MD,      // B2最大需量功率
    LCD_PAGE_LIST2_B2_MD_DATA, // B2最大需量日期
    LCD_PAGE_LIST2_B2_MD_TIME, // B2最大需量时间

    LCD_PAGE_LIST3_B1_POSI, // 上2月正向功率
    LCD_PAGE_LIST3_B2_POSI, // 上4月正向功率
    LCD_PAGE_LIST3_B3_POSI, // 上6月正向功率
    LCD_PAGE_LIST3_B4_POSI, // 上8月正向功率
    LCD_PAGE_LIST3_B5_POSI, // 上10月正向功率
    LCD_PAGE_LIST3_B6_POSI, // 上12月正向功率

    // 指示总页面数量
    LCD_PAGE_LIST_MAX,
} lcd_page_list_t;
/*****************************************************************************************************
 **** @brief   : LCD界面功能结构体
 ******************************************************************************************************/
typedef struct
{
    lcd_page_list_t page;            // 当前页面
    char coding[16];                 // 当前页面编码
    lcd_page_list_t short_next_page; // 短按跳转页面
    lcd_page_list_t long_next_page;  // 长按跳转页面
    void (*page_display)(void);      // 显示函数
} lcd_page_fun_t;

/*****************************************************************************************************
 **** @brief   : LCD界面功能结构体
 ******************************************************************************************************/
typedef struct
{
    lcd_page_list_t page;        // 当前页面
    uint32_t time_out;           // 超时自动返回主界面,单位S
    lcd_page_list_t return_page; // 返回页面
    uint32_t return_time;        // 返回特定界面倒计时,单位S
    uint8_t refresh;             // 更新数据标识
} lcd_page_t;

/*****************************************************************************************************
 **** @brief   : 变量声明
 ******************************************************************************************************/
extern lcd_page_t g_lcd_page_info;

extern const lcd_page_fun_t LCD_PAGE_COLLECTIONS[(uint16_t)LCD_PAGE_LIST_MAX];

/*****************************************************************************************************
 **** @brief   : 函数声明
 ******************************************************************************************************/
void lcd_page_init(void);

static void lcd_page_LIST1_M(void);        // 正向总功显示
static void lcd_page_LIST1_CUM_NEGA(void); // 反向总功
static void lcd_page_LIST1_T1_POSI(void);  // 正向T1功率
static void lcd_page_LIST1_T2_POSI(void);  // 正向T2功率
static void lcd_page_LIST1_T3_POSI(void);  // 正向T3功率
static void lcd_page_LIST1_T4_POSI(void);  // 正向T4功率
static void lcd_page_LIST1_DATA(void);     // 日期
static void lcd_page_LIST1_TIME(void);     // 时间
static void lcd_page_MET_NUM1(void);       // 表号
static void lcd_page_MET_NUM2(void);       // 表号
static void lcd_page_MD_DATA(void);        // 最大需量日期
static void lcd_page_MD_TIME(void);        // 最大需量时间
static void lcd_page_MD(void);             // 最大需量功率

static void lcd_page_LIST2_V(void);          // 电压
static void lcd_page_LIST2_PHASE_C(void);    // 电流
static void lcd_page_LIST2_NEU_C(void);      // 中性电流
static void lcd_page_LIST2_POW_FAC(void);    // 功率因数
static void lcd_page_LIST2_F(void);          // 频率
static void lcd_page_LIST2_POWER(void);      // 实时功率
static void lcd_page_LIST2_B1_MD(void);      // B1最大需量功率
static void lcd_page_LIST2_B1_MD_DATA(void); // B1最大需量日期
static void lcd_page_LIST2_B1_MD_TIME(void); // B1最大需量时间
static void lcd_page_LIST2_B2_MD(void);      // B2最大需量功率
static void lcd_page_LIST2_B2_MD_DATA(void); // B2最大需量日期
static void lcd_page_LIST2_B2_MD_TIME(void); // B2最大需量时间

static void lcd_page_LIST3_B1_POSI(void); // 上2月正向功率
static void lcd_page_LIST3_B2_POSI(void); // 上4月正向功率
static void lcd_page_LIST3_B3_POSI(void); // 上6月正向功率
static void lcd_page_LIST3_B4_POSI(void); // 上8月正向功率
static void lcd_page_LIST3_B5_POSI(void); // 上10月正向功率
static void lcd_page_LIST3_B6_POSI(void); // 上12月正向功率

void key_process(void);
void menu_process(void);
#define Menu_page_MAX 3

extern uint8_t Menu_page;
extern uint8_t Menu_Index;

#endif
