#ifndef __MENU_H
#define __MENU_H
#include "v_stdio.h"
#include "main.h"


#define Menu_ONE_PAGE_Index 0
#define Menu_TWO_PAGE_Index 80
#define Menu_THREE_PAGE_Index 160
#define Menu_FOUR_PAGE_Index 180
#define Menu_max_data_size 221 //数组最大长度

extern uint8_t lcd_page_flag;
typedef struct
{
    char TestBuf[10];  // 字符串  控制8个主数字及符号 例"2023.02.23"
    char TestBuf1[11]; // 字符串 控制obis索引例 "1.0.8.1"
    char Unit[3];      // 字符串 控制符号 例 "KWH" 注意 W优先级比V/A高
} LCD_Data_t;
extern LCD_Data_t LCD_Data;

extern float  am;

extern uint8_t screen_flag;

extern bool isFirstRound;
extern bool isFirs_t_KEY_DOWN_BITRound;
extern bool isFirs_t_pow_down_KEY_DOWN;
extern uint8_t clock_icon_flag;
extern uint8_t clock_icon_data_flag;
extern uint8_t battery_icon_flag;
extern uint8_t power_factor_icon_flag;


// #define LCD_DATA_TIME_YY main_data.Year Seconds   //时间-年
// #define LCD_DATA_TIME_MM main_data.Month    //时间-月
// #define LCD_DATA_TIME_DD main_data.Day    //时间-日
// #define LCD_DATA_TIME_hh main_data.Hours    //时间-时
// #define LCD_DATA_TIME_mm main_data.Minutes   //时间-分
// #define LCD_DATA_TIME_ss main_data.Seconds    //时间-秒
// #define LCD_DATA_TIME_ww main_data.week    //时间-周
// extern  time_t  main_data;

typedef enum {
		ENERGY_RA,
    ENERGY_R1,
    ENERGY_R2,
    ENERGY_R3,
    ENERGY_R4
} EnergyType;

/*****************************************************************************************************
 **** @brief   : LCD界面枚举表
 ******************************************************************************************************/
typedef enum
{
    // 主界面分支
    LCD_PAGE_LIST1_M = 0,     // 正向总功
    LCD_PAGE_LIST1_CUM_NEGA,  // 反向总功
    LCD_PAGE_LIST1_T1_POSI,   // 正向T1功率
    LCD_PAGE_LIST1_T2_POSI,  // 正向T2功率
    LCD_PAGE_LIST1_T3_POSI,  // 正向T3功率
    LCD_PAGE_LIST1_T4_POSI,  // 正向T4功率
    LCD_PAGE_LIST1_DATA,     // 日期
    LCD_PAGE_LIST1_TIME,     // 时间
    LCD_PAGE_LIST1_MET_NUM1, // 表号
    LCD_PAGE_LIST1_MET_NUM2, // 表号
	  LCD_PAGE_LIST1_MD,       // 最大需量功率
    LCD_PAGE_LIST1_MD_DATA,  // 最大需量日期
    LCD_PAGE_LIST1_MD_TIME,  // 最大需量时间
    

	  
    LCD_PAGE_LIST2_V,          // 电压
    LCD_PAGE_LIST2_VCOEF,      // 电压校准系数
    LCD_PAGE_LIST2_ICOEF,      // 电流校准系数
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
 **** @brief   : 按键屏幕菜单映射表
 ******************************************************************************************************/
typedef struct
{
	uint32_t value;
	const char* coding;
}keypress_page_map_T;


/*****************************************************************************************************
 **** @brief   : 滚动屏幕菜单映射表
 ******************************************************************************************************/
typedef struct
{
	uint32_t code;
	uint16_t index;
}screen_page_map_T;




/*****************************************************************************************************
 **** @brief   : 变量声明
 ******************************************************************************************************/
extern lcd_page_t g_lcd_page_info;

extern const lcd_page_fun_t LCD_PAGE_COLLECTIONS[347];
extern const lcd_page_fun_t NEW_LCD_PAGE_COLLECTIONS[347];
extern int scroll_index ;
extern int lcd_new_index ;

extern int lcd_screen_index;
extern int manual_index;

/*****************************************************************************************************
 **** @brief   : 函数声明
 ******************************************************************************************************/
void lcd_page_init(void);

void scroll_hex_to_dec(void);
//有功正向
static void lcd_page_LIST1_positive_active_M(void);        // 正向总功显示
static void lcd_page_LIST1_T1_positive_active_POSI(void);  // 正向T1功率
static void lcd_page_LIST1_T2_positive_active_POSI(void);  // 正向T2功率
static void lcd_page_LIST1_T3_positive_active_POSI(void);  // 正向T3功率
static void lcd_page_LIST1_T4_positive_active_POSI(void);  // 正向T4功率
//有功反向
static void lcd_page_LIST1_opositive_active_M(void);        // 反向总功显示
static void lcd_page_LIST1_T1_opositive_active_POSI(void);  // 正向T1功率
static void lcd_page_LIST1_T2_opositive_active_POSI(void);  // 正向T2功率
static void lcd_page_LIST1_T3_opositive_active_POSI(void);  // 正向T3功率
static void lcd_page_LIST1_T4_opositive_active_POSI(void);  // 正向T4功率
//无功正向
static void lcd_page_LIST1_positive_reactive_M(void);        // 正向总功显示
static void lcd_page_LIST1_T1_positive_reactive_POSI(void);  // 正向T1功率
static void lcd_page_LIST1_T2_positive_reactive_POSI(void);  // 正向T2功率
static void lcd_page_LIST1_T3_positive_reactive_POSI(void);  // 正向T3功率
static void lcd_page_LIST1_T4_positive_reactive_POSI(void);  // 正向T4功率
//无功反向
static void lcd_page_LIST1_opositive_reactive_M(void);     // 反向总功显示
static void lcd_page_LIST1_T1_opositive_reactive_POSI(void);  // 正向T1功率
static void lcd_page_LIST1_T2_opositive_reactive_POSI(void);  // 正向T2功率
static void lcd_page_LIST1_T3_opositive_reactive_POSI(void);  // 正向T3功率
static void lcd_page_LIST1_T4_opositive_reactive_POSI(void);  // 正向T4功率

static void lcd_page_LIST1_total_positive_opositive_M(void);  // 正向T4功率 15.8.0
static void lcd_page_LIST1_TOTAL_energy_rate1(void);//15.8.1
static void lcd_page_LIST1_TOTAL_energy_rate2(void);//15.8.2
static void lcd_page_LIST1_TOTAL_energy_rate3(void);//15.8.3
static void lcd_page_LIST1_TOTAL_energy_rate4(void);//15.8.4


//第一象限
static void lcd_page_LIST1_energy_QI(void);
static void lcd_page_LIST1_energy_rate1_QI(void);
static void lcd_page_LIST1_energy_rate2_QI(void);
static void lcd_page_LIST1_energy_rate3_QI(void);
static void lcd_page_LIST1_energy_rate4_QI(void);

//第二象限
static void lcd_page_LIST1_energy_QII(void);
static void lcd_page_LIST1_energy_rate1_QII(void);
static void lcd_page_LIST1_energy_rate2_QII(void);
static void lcd_page_LIST1_energy_rate3_QII(void);
static void lcd_page_LIST1_energy_rate4_QII(void);

//第三象限
static void lcd_page_LIST1_energy_QIII(void);
static void lcd_page_LIST1_energy_rate1_QIII(void);
static void lcd_page_LIST1_energy_rate2_QIII(void);
static void lcd_page_LIST1_energy_rate3_QIII(void);
static void lcd_page_LIST1_energy_rate4_QIII(void);

//第四象限
static void lcd_page_LIST1_energy_QIV(void);
static void lcd_page_LIST1_energy_rate1_QIV(void);
static void lcd_page_LIST1_energy_rate2_QIV(void);
static void lcd_page_LIST1_energy_rate3_QIV(void);
static void lcd_page_LIST1_energy_rate4_QIV(void);

static void lcd_page_LIST1_histoty_1ST_energy_QI(void); //5.8.0.1
static void lcd_page_LIST1_histoty_1ST_energy_QII(void); //6.8.0.1
static void lcd_page_LIST1_histoty_1ST_energy_QIII(void); //7.8.0.1
static void lcd_page_LIST1_histoty_1ST_energy_QIV(void); //8.8.0.1


static void lcd_page_LIST1_PRE_HISTORY_TOTAL_energy(void);//15.8.01




//最大需量 正向有功

static void lcd_page_positive_active_MD_DATA(void);
static void lcd_page_positive_active_MD_DATE(void);
static void lcd_page_positive_active_MD_TIME(void);

static void lcd_page_LIST2_T1_positive_active_MD_DATE(void);
static void lcd_page_LIST2_T1_positive_active_MD_TIME(void);
static void lcd_page_LIST2_T1_positive_active_MD_DATA(void);

static void lcd_page_LIST2_T2_positive_active_MD_DATE(void);
static void lcd_page_LIST2_T2_positive_active_MD_TIME(void);
static void lcd_page_LIST2_T2_positive_active_MD_DATA(void);

static void lcd_page_LIST2_T3_positive_active_MD_DATE(void);
static void lcd_page_LIST2_T3_positive_active_MD_TIME(void);
static void lcd_page_LIST2_T3_positive_active_MD_DATA(void);

static void lcd_page_LIST2_T4_positive_active_MD_DATE(void);
static void lcd_page_LIST2_T4_positive_active_MD_TIME(void);
static void lcd_page_LIST2_T4_positive_active_MD_DATA(void);

//最大需量 反向有功
static void lcd_page_opositive_active_MD_DATE(void);
static void lcd_page_opositive_active_MD_TIME(void);
static void lcd_page_opositive_active_MD_DATA(void);

static void lcd_page_LIST2_T1_opositive_active_MD_DATE(void);
static void lcd_page_LIST2_T1_opositive_active_MD_TIME(void);
static void lcd_page_LIST2_T1_opositive_active_MD_DATA(void);

static void lcd_page_LIST2_T2_opositive_active_MD_DATE(void);
static void lcd_page_LIST2_T2_opositive_active_MD_TIME(void);
static void lcd_page_LIST2_T2_opositive_active_MD_DATA(void);

static void lcd_page_LIST2_T3_opositive_active_MD_DATE(void);
static void lcd_page_LIST2_T3_opositive_active_MD_TIME(void);
static void lcd_page_LIST2_T3_opositive_active_MD_DATA(void);

static void lcd_page_LIST2_T4_opositive_active_MD_DATE(void);
static void lcd_page_LIST2_T4_opositive_active_MD_TIME(void);
static void lcd_page_LIST2_T4_opositive_active_MD_DATA(void);

//最大需量 正向无功
static void lcd_page_positive_reactive_MD_DATE(void);
static void lcd_page_positive_reactive_MD_TIME(void);
static void lcd_page_positive_reactive_MD_DATA(void);

static void lcd_page_LIST2_T1_positive_reactive_MD_DATE(void);
static void lcd_page_LIST2_T1_positive_reactive_MD_TIME(void);
static void lcd_page_LIST2_T1_positive_reactive_MD_DATA(void);

static void lcd_page_LIST2_T2_positive_reactive_MD_DATE(void);
static void lcd_page_LIST2_T2_positive_reactive_MD_TIME(void);
static void lcd_page_LIST2_T2_positive_reactive_MD_DATA(void);

static void lcd_page_LIST2_T3_positive_reactive_MD_DATE(void);
static void lcd_page_LIST2_T3_positive_reactive_MD_TIME(void);
static void lcd_page_LIST2_T3_positive_reactive_MD_DATA(void);

static void lcd_page_LIST2_T4_positive_reactive_MD_DATE(void);
static void lcd_page_LIST2_T4_positive_reactive_MD_TIME(void);
static void lcd_page_LIST2_T4_positive_reactive_MD_DATA(void);

//最大需量 反向无功
static void lcd_page_opositive_reactive_MD_DATE(void);
static void lcd_page_opositive_reactive_MD_TIME(void);
static void lcd_page_opositive_reactive_MD_DATA(void);

static void lcd_page_LIST2_T1_opositive_reactive_MD_DATE(void);
static void lcd_page_LIST2_T1_opositive_reactive_MD_TIME(void);
static void lcd_page_LIST2_T1_opositive_reactive_MD_DATA(void);

static void lcd_page_LIST2_T2_opositive_reactive_MD_DATE(void);
static void lcd_page_LIST2_T2_opositive_reactive_MD_TIME(void);
static void lcd_page_LIST2_T2_opositive_reactive_MD_DATA(void);

static void lcd_page_LIST2_T3_opositive_reactive_MD_DATE(void);
static void lcd_page_LIST2_T3_opositive_reactive_MD_TIME(void);
static void lcd_page_LIST2_T3_opositive_reactive_MD_DATA(void);

static void lcd_page_LIST2_T4_opositive_reactive_MD_DATE(void);
static void lcd_page_LIST2_T4_opositive_reactive_MD_TIME(void);
static void lcd_page_LIST2_T4_opositive_reactive_MD_DATA(void);


//版本号
static void lcd_page_MET_VERSION_NUM(void);
static void lcd_page_MET_NUM1(void);       // 表号
static void lcd_page_MET_NUM2(void);       // 表号

static void lcd_page_LIST1_DATA(void);     // 日期
static void lcd_page_LIST1_TIME(void);     // 时间

//功率因数
static void lcd_page_LIST_POW_FAC(void);  
static void lcd_page_LIST_F(void);          // 频率
static void lcd_page_LIST_L1_C(void);   //电流
static void lcd_page_LIST_L2_C(void);
static void lcd_page_LIST_L3_C(void);
static void lcd_page_LIST_L1_V(void);          // 电压
static void lcd_page_LIST_L2_V(void);          // 电压
static void lcd_page_LIST_L3_V(void);          // 电压
static void lcd_page_LIST_L1_POW_FAC(void);    // 功率因数
static void lcd_page_LIST_L2_POW_FAC(void);    // 功率因数
static void lcd_page_LIST_L3_POW_FAC(void);    // 功率因数
static void lcd_page_LIST_TOTAL_POWER(void);    //总功
static void lcd_page_LIST_POSITIVE_ACTIVE_POWER(void);  
static void lcd_page_LIST_OPOSITIVE_ACTIVE_POWER(void);  
static void lcd_page_LIST_POSITIVE_REACTIVE_POWER(void);  
static void lcd_page_LIST_OPOSITIVE_REACTIVE_POWER(void); 
static void lcd_page_LIST_BATTERY_V(void);

// 校准系数显示
static void lcd_page_LIST_VCOEF(void);    // 电压校准系数 90.7.1
static void lcd_page_LIST_ICOEF(void);    // 电流校准系数 90.7.2 

//正向第一阶段总功
static void lcd_page_LIST1_positive_ACTIVE_PRE_1ST_energy(void);
static void lcd_page_LIST1_T1_positive_ACTIVE_PRE_1ST_energy(void); // T1 1.8.1.101
static void lcd_page_LIST1_T2_positive_ACTIVE_PRE_1ST_energy(void);
static void lcd_page_LIST1_T3_positive_ACTIVE_PRE_1ST_energy(void);
static void lcd_page_LIST1_T4_positive_ACTIVE_PRE_1ST_energy(void);
static void lcd_page_LIST1_opositive_ACTIVE_PRE_1ST_energy(void);
static void lcd_page_LIST1_T1_opositive_ACTIVE_PRE_1ST_energy(void); // T1 2.8.1.101
static void lcd_page_LIST1_T2_opositive_ACTIVE_PRE_1ST_energy(void);
static void lcd_page_LIST1_T3_opositive_ACTIVE_PRE_1ST_energy(void);
static void lcd_page_LIST1_T4_opositive_ACTIVE_PRE_1ST_energy(void);
static void lcd_page_LIST1_positive_REACTIVE_PRE_1ST_energy(void);
static void lcd_page_LIST1_T1_positive_REACTIVE_PRE_1ST_energy(void); // T1 3.8.1.101
static void lcd_page_LIST1_T2_positive_REACTIVE_PRE_1ST_energy(void);
static void lcd_page_LIST1_T3_positive_REACTIVE_PRE_1ST_energy(void);
static void lcd_page_LIST1_T4_positive_REACTIVE_PRE_1ST_energy(void);
static void lcd_page_LIST1_opositive_REACTIVE_PRE_1ST_energy(void);
static void lcd_page_LIST1_T1_opositive_REACTIVE_PRE_1ST_energy(void); // T1 4.8.1.101
static void lcd_page_LIST1_T2_opositive_REACTIVE_PRE_1ST_energy(void);
static void lcd_page_LIST1_T3_opositive_REACTIVE_PRE_1ST_energy(void);
static void lcd_page_LIST1_T4_opositive_REACTIVE_PRE_1ST_energy(void);

//第二阶段
static void lcd_page_LIST1_positive_ACTIVE_PRE_2ST_energy(void);
static void lcd_page_LIST1_T1_positive_ACTIVE_PRE_2ST_energy(void); // T1 1.8.1.101
static void lcd_page_LIST1_T2_positive_ACTIVE_PRE_2ST_energy(void);
static void lcd_page_LIST1_T3_positive_ACTIVE_PRE_2ST_energy(void);
static void lcd_page_LIST1_T4_positive_ACTIVE_PRE_2ST_energy(void);
static void lcd_page_LIST1_opositive_ACTIVE_PRE_2ST_energy(void);
static void lcd_page_LIST1_T1_opositive_ACTIVE_PRE_2ST_energy(void); // T1 2.8.1.101
static void lcd_page_LIST1_T2_opositive_ACTIVE_PRE_2ST_energy(void);
static void lcd_page_LIST1_T3_opositive_ACTIVE_PRE_2ST_energy(void);
static void lcd_page_LIST1_T4_opositive_ACTIVE_PRE_2ST_energy(void);
static void lcd_page_LIST1_positive_REACTIVE_PRE_2ST_energy(void);
static void lcd_page_LIST1_T1_positive_REACTIVE_PRE_2ST_energy(void); // T1 3.8.1.101
static void lcd_page_LIST1_T2_positive_REACTIVE_PRE_2ST_energy(void);
static void lcd_page_LIST1_T3_positive_REACTIVE_PRE_2ST_energy(void);
static void lcd_page_LIST1_T4_positive_REACTIVE_PRE_2ST_energy(void);
static void lcd_page_LIST1_opositive_REACTIVE_PRE_2ST_energy(void);
static void lcd_page_LIST1_T1_opositive_REACTIVE_PRE_2ST_energy(void); // T1 4.8.1.101
static void lcd_page_LIST1_T2_opositive_REACTIVE_PRE_2ST_energy(void);
static void lcd_page_LIST1_T3_opositive_REACTIVE_PRE_2ST_energy(void);
static void lcd_page_LIST1_T4_opositive_REACTIVE_PRE_2ST_energy(void);

//第三阶段
static void lcd_page_LIST1_positive_ACTIVE_PRE_3ST_energy(void); //1.8.0.3
static void lcd_page_LIST1_T1_positive_ACTIVE_PRE_3ST_energy(void);
static void lcd_page_LIST1_T2_positive_ACTIVE_PRE_3ST_energy(void);
static void lcd_page_LIST1_T3_positive_ACTIVE_PRE_3ST_energy(void);
static void lcd_page_LIST1_T4_positive_ACTIVE_PRE_3ST_energy(void);
static void lcd_page_LIST1_opositive_ACTIVE_PRE_3ST_energy(void);  //2.8.0.3
static void lcd_page_LIST1_T1_opositive_ACTIVE_PRE_3ST_energy(void);
static void lcd_page_LIST1_T2_opositive_ACTIVE_PRE_3ST_energy(void);
static void lcd_page_LIST1_T3_opositive_ACTIVE_PRE_3ST_energy(void);
static void lcd_page_LIST1_T4_opositive_ACTIVE_PRE_3ST_energy(void);
static void lcd_page_LIST1_positive_REACTIVE_PRE_3ST_energy(void);  //3.8.0.3
static void lcd_page_LIST1_T1_positive_REACTIVE_PRE_3ST_energy(void);
static void lcd_page_LIST1_T2_positive_REACTIVE_PRE_3ST_energy(void);
static void lcd_page_LIST1_T3_positive_REACTIVE_PRE_3ST_energy(void);
static void lcd_page_LIST1_T4_positive_REACTIVE_PRE_3ST_energy(void);
static void lcd_page_LIST1_opositive_REACTIVE_PRE_3ST_energy(void); //4.8.0.3
static void lcd_page_LIST1_T1_opositive_REACTIVE_PRE_3ST_energy(void);
static void lcd_page_LIST1_T2_opositive_REACTIVE_PRE_3ST_energy(void);
static void lcd_page_LIST1_T3_opositive_REACTIVE_PRE_3ST_energy(void);
static void lcd_page_LIST1_T4_opositive_REACTIVE_PRE_3ST_energy(void);


//第四阶段
static void lcd_page_LIST1_positive_ACTIVE_PRE_4ST_energy(void); //1.8.0.4
static void lcd_page_LIST1_T1_positive_ACTIVE_PRE_4ST_energy(void);
static void lcd_page_LIST1_T2_positive_ACTIVE_PRE_4ST_energy(void);
static void lcd_page_LIST1_T3_positive_ACTIVE_PRE_4ST_energy(void);
static void lcd_page_LIST1_T4_positive_ACTIVE_PRE_4ST_energy(void);
static void lcd_page_LIST1_opositive_ACTIVE_PRE_4ST_energy(void);  //2.8.0.4
static void lcd_page_LIST1_T1_opositive_ACTIVE_PRE_4ST_energy(void);
static void lcd_page_LIST1_T2_opositive_ACTIVE_PRE_4ST_energy(void);
static void lcd_page_LIST1_T3_opositive_ACTIVE_PRE_4ST_energy(void);
static void lcd_page_LIST1_T4_opositive_ACTIVE_PRE_4ST_energy(void);
static void lcd_page_LIST1_positive_REACTIVE_PRE_4ST_energy(void);  //3.8.0.4
static void lcd_page_LIST1_T1_positive_REACTIVE_PRE_4ST_energy(void);
static void lcd_page_LIST1_T2_positive_REACTIVE_PRE_4ST_energy(void);
static void lcd_page_LIST1_T3_positive_REACTIVE_PRE_4ST_energy(void);
static void lcd_page_LIST1_T4_positive_REACTIVE_PRE_4ST_energy(void);
static void lcd_page_LIST1_opositive_REACTIVE_PRE_4ST_energy(void); //4.8.0.4
static void lcd_page_LIST1_T1_opositive_REACTIVE_PRE_4ST_energy(void);
static void lcd_page_LIST1_T2_opositive_REACTIVE_PRE_4ST_energy(void);
static void lcd_page_LIST1_T3_opositive_REACTIVE_PRE_4ST_energy(void);
static void lcd_page_LIST1_T4_opositive_REACTIVE_PRE_4ST_energy(void);

//第五阶段
static void lcd_page_LIST1_positive_ACTIVE_PRE_5ST_energy(void); //1.8.0.5
static void lcd_page_LIST1_T1_positive_ACTIVE_PRE_5ST_energy(void);
static void lcd_page_LIST1_T2_positive_ACTIVE_PRE_5ST_energy(void);
static void lcd_page_LIST1_T3_positive_ACTIVE_PRE_5ST_energy(void);
static void lcd_page_LIST1_T4_positive_ACTIVE_PRE_5ST_energy(void);
static void lcd_page_LIST1_opositive_ACTIVE_PRE_5ST_energy(void);  //2.8.0.5
static void lcd_page_LIST1_T1_opositive_ACTIVE_PRE_5ST_energy(void);
static void lcd_page_LIST1_T2_opositive_ACTIVE_PRE_5ST_energy(void);
static void lcd_page_LIST1_T3_opositive_ACTIVE_PRE_5ST_energy(void);
static void lcd_page_LIST1_T4_opositive_ACTIVE_PRE_5ST_energy(void);
static void lcd_page_LIST1_positive_REACTIVE_PRE_5ST_energy(void);  //3.8.0.5
static void lcd_page_LIST1_T1_positive_REACTIVE_PRE_5ST_energy(void);
static void lcd_page_LIST1_T2_positive_REACTIVE_PRE_5ST_energy(void);
static void lcd_page_LIST1_T3_positive_REACTIVE_PRE_5ST_energy(void);
static void lcd_page_LIST1_T4_positive_REACTIVE_PRE_5ST_energy(void);
static void lcd_page_LIST1_opositive_REACTIVE_PRE_5ST_energy(void); //4.8.0.5
static void lcd_page_LIST1_T1_opositive_REACTIVE_PRE_5ST_energy(void);
static void lcd_page_LIST1_T2_opositive_REACTIVE_PRE_5ST_energy(void);
static void lcd_page_LIST1_T3_opositive_REACTIVE_PRE_5ST_energy(void);
static void lcd_page_LIST1_T4_opositive_REACTIVE_PRE_5ST_energy(void);

//第六阶段
static void lcd_page_LIST1_positive_ACTIVE_PRE_6ST_energy(void); //1.8.0.6
static void lcd_page_LIST1_T1_positive_ACTIVE_PRE_6ST_energy(void);
static void lcd_page_LIST1_T2_positive_ACTIVE_PRE_6ST_energy(void);
static void lcd_page_LIST1_T3_positive_ACTIVE_PRE_6ST_energy(void);
static void lcd_page_LIST1_T4_positive_ACTIVE_PRE_6ST_energy(void);
static void lcd_page_LIST1_opositive_ACTIVE_PRE_6ST_energy(void);  //2.8.0.6
static void lcd_page_LIST1_T1_opositive_ACTIVE_PRE_6ST_energy(void);
static void lcd_page_LIST1_T2_opositive_ACTIVE_PRE_6ST_energy(void);
static void lcd_page_LIST1_T3_opositive_ACTIVE_PRE_6ST_energy(void);
static void lcd_page_LIST1_T4_opositive_ACTIVE_PRE_6ST_energy(void);
static void lcd_page_LIST1_positive_REACTIVE_PRE_6ST_energy(void);  //3.8.0.6
static void lcd_page_LIST1_T1_positive_REACTIVE_PRE_6ST_energy(void);
static void lcd_page_LIST1_T2_positive_REACTIVE_PRE_6ST_energy(void);
static void lcd_page_LIST1_T3_positive_REACTIVE_PRE_6ST_energy(void);
static void lcd_page_LIST1_T4_positive_REACTIVE_PRE_6ST_energy(void);
static void lcd_page_LIST1_opositive_REACTIVE_PRE_6ST_energy(void); //4.8.0.6
static void lcd_page_LIST1_T1_opositive_REACTIVE_PRE_6ST_energy(void);
static void lcd_page_LIST1_T2_opositive_REACTIVE_PRE_6ST_energy(void);
static void lcd_page_LIST1_T3_opositive_REACTIVE_PRE_6ST_energy(void);
static void lcd_page_LIST1_T4_opositive_REACTIVE_PRE_6ST_energy(void);

//最大需量 第一阶段
static void lcd_page_positive_active_MD_PRE_1ST_DATA(void);    //1.6.0.101
static void lcd_page_positive_active_MD_PRE_1ST_TIME(void);
static void lcd_page_positive_active_MD_PRE_1ST_DATE(void);

static void lcd_page_LIST2_T1_positive_active_MD_PRE_1ST_DATA(void);
static void lcd_page_LIST2_T1_positive_active_MD_PRE_1ST_TIME(void);
static void lcd_page_LIST2_T1_positive_active_MD_PRE_1ST_DATE(void);

static void lcd_page_LIST2_T2_positive_active_MD_PRE_1ST_DATA(void);
static void lcd_page_LIST2_T2_positive_active_MD_PRE_1ST_TIME(void);
static void lcd_page_LIST2_T2_positive_active_MD_PRE_1ST_DATE(void);

static void lcd_page_LIST2_T3_positive_active_MD_PRE_1ST_DATA(void);
static void lcd_page_LIST2_T3_positive_active_MD_PRE_1ST_TIME(void);
static void lcd_page_LIST2_T3_positive_active_MD_PRE_1ST_DATE(void);

static void lcd_page_LIST2_T4_positive_active_MD_PRE_1ST_DATA(void);
static void lcd_page_LIST2_T4_positive_active_MD_PRE_1ST_TIME(void);
static void lcd_page_LIST2_T4_positive_active_MD_PRE_1ST_DATE(void);


static void lcd_page_opositive_active_MD_PRE_1ST_DATA(void);       //2.6.0.101
static void lcd_page_opositive_active_MD_PRE_1ST_TIME(void);
static void lcd_page_opositive_active_MD_PRE_1ST_DATE(void);


static void lcd_page_LIST2_T1_opositive_active_MD_PRE_1ST_DATA(void);
static void lcd_page_LIST2_T1_opositive_active_MD_PRE_1ST_TIME(void);
static void lcd_page_LIST2_T1_opositive_active_MD_PRE_1ST_DATE(void);

static void lcd_page_LIST2_T2_opositive_active_MD_PRE_1ST_DATA(void);
static void lcd_page_LIST2_T2_opositive_active_MD_PRE_1ST_TIME(void);
static void lcd_page_LIST2_T2_opositive_active_MD_PRE_1ST_DATE(void);


static void lcd_page_LIST2_T3_opositive_active_MD_PRE_1ST_DATA(void);
static void lcd_page_LIST2_T3_opositive_active_MD_PRE_1ST_TIME(void);
static void lcd_page_LIST2_T3_opositive_active_MD_PRE_1ST_DATE(void);


static void lcd_page_LIST2_T4_opositive_active_MD_PRE_1ST_DATA(void);
static void lcd_page_LIST2_T4_opositive_active_MD_PRE_1ST_TIME(void);
static void lcd_page_LIST2_T4_opositive_active_MD_PRE_1ST_DATE(void);

static void lcd_page_positive_reactive_MD_PRE_1ST_DATA(void);       //3.6.0.101
static void lcd_page_positive_reactive_MD_PRE_1ST_TIME(void);
static void lcd_page_positive_reactive_MD_PRE_1ST_DATE(void);


static void lcd_page_LIST2_T1_positive_reactive_MD_PRE_1ST_DATA(void);
static void lcd_page_LIST2_T1_positive_reactive_MD_PRE_1ST_TIME(void);
static void lcd_page_LIST2_T1_positive_reactive_MD_PRE_1ST_DATE(void);

static void lcd_page_LIST2_T2_positive_reactive_MD_PRE_1ST_DATA(void);
static void lcd_page_LIST2_T2_positive_reactive_MD_PRE_1ST_TIME(void);
static void lcd_page_LIST2_T2_positive_reactive_MD_PRE_1ST_DATE(void);


static void lcd_page_LIST2_T3_positive_reactive_MD_PRE_1ST_DATA(void);
static void lcd_page_LIST2_T3_positive_reactive_MD_PRE_1ST_TIME(void);
static void lcd_page_LIST2_T3_positive_reactive_MD_PRE_1ST_DATE(void);


static void lcd_page_LIST2_T4_positive_reactive_MD_PRE_1ST_DATA(void);
static void lcd_page_LIST2_T4_positive_reactive_MD_PRE_1ST_TIME(void);
static void lcd_page_LIST2_T4_positive_reactive_MD_PRE_1ST_DATE(void);

static void lcd_page_opositive_reactive_MD_PRE_1ST_DATA(void); //4.6.0.101
static void lcd_page_opositive_reactive_MD_PRE_1ST_TIME(void);
static void lcd_page_opositive_reactive_MD_PRE_1ST_DATE(void);

static void lcd_page_LIST2_T1_opositive_reactive_MD_PRE_1ST_DATA(void);
static void lcd_page_LIST2_T1_opositive_reactive_MD_PRE_1ST_TIME(void);
static void lcd_page_LIST2_T1_opositive_reactive_MD_PRE_1ST_DATE(void);


static void lcd_page_LIST2_T2_opositive_reactive_MD_PRE_1ST_DATA(void);
static void lcd_page_LIST2_T2_opositive_reactive_MD_PRE_1ST_TIME(void);
static void lcd_page_LIST2_T2_opositive_reactive_MD_PRE_1ST_DATE(void);


static void lcd_page_LIST2_T3_opositive_reactive_MD_PRE_1ST_DATA(void);
static void lcd_page_LIST2_T3_opositive_reactive_MD_PRE_1ST_TIME(void);
static void lcd_page_LIST2_T3_opositive_reactive_MD_PRE_1ST_DATE(void);


static void lcd_page_LIST2_T4_opositive_reactive_MD_PRE_1ST_DATA(void);
static void lcd_page_LIST2_T4_opositive_reactive_MD_PRE_1ST_TIME(void);
static void lcd_page_LIST2_T4_opositive_reactive_MD_PRE_1ST_DATE(void);

//最大需量  第二阶段
static void lcd_page_positive_active_MD_PRE_2ST_DATA(void); //1.6.0.102
static void lcd_page_positive_active_MD_PRE_2ST_TIME(void);
static void lcd_page_LIST2_T1_positive_active_MD_PRE_2ST_DATA(void);
static void lcd_page_LIST2_T1_positive_active_MD_PRE_2ST_TIME(void);
static void lcd_page_LIST2_T2_positive_active_MD_PRE_2ST_DATA(void);
static void lcd_page_LIST2_T2_positive_active_MD_PRE_2ST_TIME(void);
static void lcd_page_LIST2_T3_positive_active_MD_PRE_2ST_DATA(void);
static void lcd_page_LIST2_T3_positive_active_MD_PRE_2ST_TIME(void);
static void lcd_page_LIST2_T4_positive_active_MD_PRE_2ST_DATA(void);
static void lcd_page_LIST2_T4_positive_active_MD_PRE_2ST_TIME(void); 

static void lcd_page_opositive_active_MD_PRE_2ST_DATA(void);  //2.6.0.102
static void lcd_page_opositive_active_MD_PRE_2ST_TIME(void);
static void lcd_page_LIST2_T1_opositive_active_MD_PRE_2ST_DATA(void);
static void lcd_page_LIST2_T1_opositive_active_MD_PRE_2ST_TIME(void);
static void lcd_page_LIST2_T2_opositive_active_MD_PRE_2ST_DATA(void);
static void lcd_page_LIST2_T2_opositive_active_MD_PRE_2ST_TIME(void);
static void lcd_page_LIST2_T3_opositive_active_MD_PRE_2ST_DATA(void);
static void lcd_page_LIST2_T3_opositive_active_MD_PRE_2ST_TIME(void);
static void lcd_page_LIST2_T4_opositive_active_MD_PRE_2ST_DATA(void);
static void lcd_page_LIST2_T4_opositive_active_MD_PRE_2ST_TIME(void); 

static void lcd_page_positive_reactive_MD_PRE_2ST_DATA(void);   //3.6.0.102
static void lcd_page_positive_reactive_MD_PRE_2ST_TIME(void);
static void lcd_page_LIST2_T1_positive_reactive_MD_PRE_2ST_DATA(void);
static void lcd_page_LIST2_T1_positive_reactive_MD_PRE_2ST_TIME(void);
static void lcd_page_LIST2_T2_positive_reactive_MD_PRE_2ST_DATA(void);
static void lcd_page_LIST2_T2_positive_reactive_MD_PRE_2ST_TIME(void);
static void lcd_page_LIST2_T3_positive_reactive_MD_PRE_2ST_DATA(void);
static void lcd_page_LIST2_T3_positive_reactive_MD_PRE_2ST_TIME(void);
static void lcd_page_LIST2_T4_positive_reactive_MD_PRE_2ST_DATA(void);
static void lcd_page_LIST2_T4_positive_reactive_MD_PRE_2ST_TIME(void); 

static void lcd_page_opositive_reactive_MD_PRE_2ST_DATA(void);  //4.6.0.102
static void lcd_page_opositive_reactive_MD_PRE_2ST_TIME(void);
static void lcd_page_LIST2_T1_opositive_reactive_MD_PRE_2ST_DATA(void);
static void lcd_page_LIST2_T1_opositive_reactive_MD_PRE_2ST_TIME(void);
static void lcd_page_LIST2_T2_opositive_reactive_MD_PRE_2ST_DATA(void);
static void lcd_page_LIST2_T2_opositive_reactive_MD_PRE_2ST_TIME(void);
static void lcd_page_LIST2_T3_opositive_reactive_MD_PRE_2ST_DATA(void);
static void lcd_page_LIST2_T3_opositive_reactive_MD_PRE_2ST_TIME(void);
static void lcd_page_LIST2_T4_opositive_reactive_MD_PRE_2ST_DATA(void);
static void lcd_page_LIST2_T4_opositive_reactive_MD_PRE_2ST_TIME(void); 





static void lcd_page_LIST2_NEU_C(void);      // 中性电流
static void lcd_page_LIST1_POWER(void);      // 实时功率
static void lcd_page_LIST2_POWER(void);      // 实时功率
static void lcd_page_LIST3_POWER(void);      // 实时功率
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

int string_to_int(const char* str);


void key_process(void);
void menu_process(void);
void menu_poweron_process(void);
uint8_t ByteBCD2HEX(int ucBCD);

#define Menu_page_MAX 3

extern uint16_t Menu_page;
extern uint16_t Menu_Index;

//屏幕自动滚屏初始化
bool menu_scroll_default_init(void);
//屏幕菜单初始化
bool menu_display_default_init(void);

void scroll_screen_page_init_add(void);

void manual_screen_page_init_add(void);

void third_screen_page_init_add(void);

void four_screen_page_init_add(void);

void low_power_screen_page_init_add(void);

void screen_page_init_add(bool is_scroll);
	
#endif	

			

		                    
		                          
		                   
 

