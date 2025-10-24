#ifndef __MENU_STS02_H
#define __MENU_STS02_H
#include "v_stdio.h"
#include "datalayer.h"
#include "time.h"


#define LCD_STANARD_ROTATION_TIME 5000
#define LCD_STANARD_CODE_MENU_TIME 10000

#define LCD_PAGE_EXEC_ONCETIME 1
#define LCD_PAGE_EXEC_MORETIME 0

#define LCD_HAS_CHILD_PAGE_TRUE 1
#define LCD_HAS_CHILD_PAGE_FALSE 0

#define LCD_SHORT_CODING_MAX 100



typedef struct
{
    char TestBuf[10];  // 字符串  控制8个主数字及符号 例"2023.02.23"
    char TestBuf1[11]; // 字符串 控制obis索引例 "1.0.8.1"
    char Unit[3];      // 字符串 控制符号 例 "KWH" 注意 W优先级比V/A高
} STS_LCD_Data_t;
//extern STS_LCD_Data_t LCD_Data;



typedef enum 
{
	LCD_PAGE_DISP = 0,  		// 轮显模式
	LCD_KEY_TOKEN_DISP,			// token显示模式
	LCD_SHORT_CODE_MENU_DISP,	// 短代码指定页面显示模式
	LCD_SPECIAL_STATUS_DISP,	// 当出现特殊情况时候的页面显示模式
	LCD_LOW_POWE_DISP,			// 低功耗屏幕显示
	LCD_FULL_DISP,				// 全显模式
	LCD_TOKEN_RESULT,			// token 解析结果
	
	
} STS_LCD_Disp_Mode_t;

extern STS_LCD_Disp_Mode_t Lcd_disp_mode;


typedef enum
{
	CODE_MENU_FIND_INIT = 0,
	CODE_MENU_FIND_SUC,
	CODE_MENU_FIND_FAIL,
	
} LCD_Code_Menu_Status_t;



/*****************************************************************************************************
 **** @brief   : LCD界面枚举表 (单相电表使用)
 ******************************************************************************************************/
typedef enum
{
    // 主界面分支
	STS_LCD_PAGE_LIST1_Margin = 0,	// 余量
    STS_LCD_PAGE_LIST1_M,   		// 正向有功总功
    STS_LCD_PAGE_LIST1_CUM_NEGA, 	// 反向有功总功
    STS_LCD_PAGE_LIST1_T1_POSI,  	// T1有功总功
    STS_LCD_PAGE_LIST1_T2_POSI,  	// T2有功总功
    STS_LCD_PAGE_LIST1_T3_POSI,  	// T3有功总功
//    LCD_PAGE_LIST1_T4_POSI,  	
    STS_LCD_PAGE_LIST1_DATA,     	// 日期
    STS_LCD_PAGE_LIST1_TIME,     	// 时间
    STS_LCD_PAGE_LIST1_MET_NUM1, 	// 表号
    STS_LCD_PAGE_LIST1_MET_NUM2, 	// 表号
	STS_LCD_PAGE_LIST1_MD,       	// 当月最大需量
    STS_LCD_PAGE_LIST1_MD_DATA,  	// 当月最大需量日期
    STS_LCD_PAGE_LIST1_MD_TIME,  	// 当月最大需量时间


    STS_LCD_PAGE_LIST2_V,          	// 电压
    STS_LCD_PAGE_LIST2_PHASE_C,    	// 电流（火线电流）
    STS_LCD_PAGE_LIST2_NEU_C,      	// 中性电流（零线电流）
    STS_LCD_PAGE_LIST2_POW_FAC,    	// 功率因数
    STS_LCD_PAGE_LIST2_F,          	// 频率
    STS_LCD_PAGE_LIST2_POWER,      	// 实时功率
    STS_LCD_PAGE_LIST2_B1_MD,      	// B1最大需量（上一个月当月）
    STS_LCD_PAGE_LIST2_B1_MD_DATA, 	// B1最大需量日期（上一个月当月）
    STS_LCD_PAGE_LIST2_B1_MD_TIME, 	// B1最大需量时间（上一个月当月）
    STS_LCD_PAGE_LIST2_B2_MD,      	// B2最大需量（上两个月当月）
    STS_LCD_PAGE_LIST2_B2_MD_DATA, 	// B2最大需量日期（上两个月当月）
    STS_LCD_PAGE_LIST2_B2_MD_TIME, 	// B2最大需量时间（上两个月当月）

    STS_LCD_PAGE_LIST3_B1_POSI,    	// Billing 1历史1月有功（上一个月当月）
    STS_LCD_PAGE_LIST3_B2_POSI,    	// Billing 2历史2月有功（上两个月当月）
    STS_LCD_PAGE_LIST3_B3_POSI,    	// Billing 3历史3月有功（上三个月当月）
    STS_LCD_PAGE_LIST3_B4_POSI,    	// Billing 4历史4月有功（上四个月当月）
    STS_LCD_PAGE_LIST3_B5_POSI,    	// Billing 5历史5月有功（上五个月当月）
    STS_LCD_PAGE_LIST3_B6_POSI,    	// Billing 6历史6月有功（上六个月当月）

    // 指示总页面数量
    STS_LCD_PAGE_LIST_MAX,
} STS_lcd_page_list_t;


///*****************************************************************************************************
// **** @brief   : LCD短代码对应界面枚举表 (STS单相电表使用)
// ******************************************************************************************************/
//typedef enum 
//{
//	LCD_CODE_00_DISP_FULL = 0,
//	LCD_CODE_01_TEST_RELAY,
//	LCD_CODE_02_TEST_BEEP_DISP,
//	LCD_CODE_03_TOTAL_CUMULATIVE_ENERGY,
//	LCD_CODE_04_KRN_KT,
//	LCD_CODE_05_TRAFFIC_INDEX,
//	LCD_CODE_06_TOKEN_READ_DEV,
//	LCD_CODE_07_POW_LIMIT,
//	LCD_CODE_08_TAMPER_CODE,
//	LCD_CODE_09_ACTIVE_LOAD_POWER,
//	LCD_CODE_10_SOFT_VER,
//	LCD_CODE_11_LIMIT_PHASE_POWER_UNBALANCE,
//	LCD_CODE_14_EA,
//	LCD_CODE_15_SUP_JUMLAHKEY,
//	LCD_CODE_16_SGC,
//	LCD_CODE_17_KER,
//	LCD_CODE_18_DRN,
////	LCD_CODE_18_DRN_2,
//	LCD_CODE_37_REMAIN_CREDIT,
//	LCD_CODE_38_CUMULATIVE_CREDIT,
//	LCD_CODE_39_POWER_FACTOR,
//	LCD_CODE_40_APPARENT_POWER,
//	LCD_CODE_41_RMS_VOLT,
//	LCD_CODE_44_RMS_CURRENT_TRANSCATION,
//	LCD_CODE_45_RMS_CURRENT_PHASE,
//	LCD_CODE_46_ARUS_NETRAL,
//	LCD_CODE_47_INSTANTANEOUS_POWER,
//	LCD_CODE_50_A_CURRENT_DIFFERENCE,
//	LCD_CODE_51_NEUTRAL_CURRENT_DIFFERENCE,
//	LCD_CODE_53_CREDIT_RECV_TOKENS_NUM,
//	LCD_CODE_54_LAST_CREDIT_TOKEN,
//	LCD_CODE_55_LAST_2ND_CREDIT_TOKEN,
//	
//	LCD_CODE_56_LAST_3ND_CREDIT_TOKEN,	
//	LCD_CODE_57_LAST_4ND_CREDIT_TOKEN,
//	LCD_CODE_58_LAST_5ND_CREDIT_TOKEN,
//	LCD_CODE_59_LAST_KWH_CREDIT,
//	LCD_CODE_60_LAST_2TH_KWH_CREDIT,
//	LCD_CODE_61_LAST_3TH_KWH_CREDIT,
//	LCD_CODE_62_LAST_4TH_KWH_CREDIT,
//	LCD_CODE_63_LAST_5TH_KWH_CREDIT,
//	LCD_CODE_64_TECHNICAL_TOKEN_RECV_NUMS,
//	LCD_CODE_65_LAST_TECHNICAL_TOKEN,
//	LCD_CODE_66_LAST_2ND_TECHNICAL_TOKEN,
//	LCD_CODE_67_LAST_3ND_TECHNICAL_TOKEN,
//	LCD_CODE_68_OVERLOAD_TRIPS_NUMS,
//	LCD_CODE_69_POWER_OUTAGES_NUMS,
//	LCD_CODE_70_TERMINAL_LIDS_OPENED_NUMS,
//	LCD_CODE_71_METERS_CAPS_OPENED_NUMS,
//	LCD_CODE_72_TAMPER_INCIDENT_NUMS,
//	LCD_CODE_73_NEGATIVE_CREDIT_CONSUME_ENERGY,
//	LCD_CODE_74_HARDWARE_VERSION,
//	LCD_CODE_75_METER_ID,
//	LCD_CODE_76_CONSTANT_METERS,
//	LCD_CODE_77_SGC,
//	LCD_CODE_78,
//	LCD_CODE_79_ALARM_CREDIT_LOW_LIMIT,
//	LCD_CODE_81_ESIMATED_CREDIT_EXPIRATION_TIME,
//	LCD_CODE_82_FINAL_TAMPER_TIME,
//	LCD_CODE_83_ENERGY_CONSUMED_LAST_MONTH,
//	LCD_CODE_84_ENERGY_CONSUMED_LAST_2ND_MONTH,
//	LCD_CODE_85_ENERGY_CONSUMED_LAST_3ND_MONTH,
//	LCD_CODE_86_LAST_LOVERLOAD_TRIP_TIME,
//	
//	LCD_CODE_87_LAST_2ND_LOVERLOAD_TRIP_TIME,
//	LCD_CODE_88_LAST_POWER_OUTAGE_TIME,
//	LCD_CODE_89_POWER_SOURCE_WENTOUT_TIME,
//	LCD_CODE_90_LAST_TERMINAL_CLOSE_TIME,
//	LCD_CODE_91_LAST_2ND_TERMINAL_CLOSE_TIME,
//	LCD_CODE_92_LAST_METER_COVER_OPEN_TIME,
//	LCD_CODE_93_MAX_POWER_THIS_MONTH,
//	LCD_CODE_94_MAX_TIMER_POWER_THIS_MONTH,
//	LCD_CODE_95_CURRENT_TIME,
//	LCD_CODE_96_CURRENT_DATE,
//	LCD_CODE_99_CHECKSUM_SOFTWARE_FRATURES,
//	//  71
//	
//	STS_LCD_PAGE_LIST_MAX,
///*******相同短代码的多个页面*********/
//} STS_lcd_short_code_page_list_t;



/*****************************************************************************************************
 **** @brief   : LCD界面功能结构体
 ******************************************************************************************************/
typedef struct
{
//    STS_lcd_short_code_page_list_t page;            // 当前页面
//    char coding[16];                 // 当前页面编码
//    STS_lcd_short_code_page_list_t short_next_page; // 短按跳转页面
//    STS_lcd_page_list_t long_next_page;  // 长按跳转页面
//    void (*page_display)(void);      // 显示函数
	
    STS_lcd_page_list_t page;            // 当前页面
    char coding[16];                 // 当前页面编码
    STS_lcd_page_list_t short_next_page; // 短按跳转页面
    STS_lcd_page_list_t long_next_page;  // 长按跳转页面
    void (*page_display)(void);      // 显示函数	
} STS_lcd_page_fun_t;

/*****************************************************************************************************
 **** @brief   : LCD界面功能结构体
 ******************************************************************************************************/
typedef struct
{
    STS_lcd_page_list_t page;        	// 当前页面
    uint32_t time_out;           		// 超时自动返回主界面,单位S
    STS_lcd_page_list_t return_page; 	// 返回页面
    uint32_t return_time;        		// 返回特定界面倒计时,单位S
    uint8_t refresh;             		// 更新数据标识
} STS_lcd_page_t;

/*****************************************************************************************************
 **** @brief   : 变量声明
 ******************************************************************************************************/
//extern STS_lcd_page_t g_lcd_page_info;

extern const STS_lcd_page_fun_t STS_LCD_PAGE_COLLECTIONS[(uint16_t)STS_LCD_PAGE_LIST_MAX];

extern uint8_t lcd_exec_func_once_flag;
extern char short_code_menu_coding_num;


extern uint8_t STS_Menu_page;
extern uint8_t STS_Menu_Index;
extern uint8_t STS_lcd_child_disp_index;
extern uint8_t STS_lcd_child_disp_num;


/*****************************************************************************************************
 **** @brief   : 函数声明
 ******************************************************************************************************/
void lcd_page_init(void);

void lcd_not_found_code_page(void); // 没有对应功能码显示界面
void lcd_disp_mode_rst(void); // 页面模式还原到轮显
void lcd_disp_mode_code_menu(void);	//页面模式切换到功能码页面 
void token_timeout_func(void); // 超时清空token数据
void lcd_disp_mode_target_page(uint8_t index); // 切换轮显指定的界面






static void STS_lcd_page_LIST1_Margin(void);   // 余量
static void STS_lcd_page_LIST1_M(void);        // 正向总功显示
static void STS_lcd_page_LIST1_CUM_NEGA(void); // 反向总功
static void STS_lcd_page_LIST1_T1_POSI(void);  // 正向T1功率
static void STS_lcd_page_LIST1_T2_POSI(void);  // 正向T2功率
static void STS_lcd_page_LIST1_T3_POSI(void);  // 正向T3功率
static void STS_lcd_page_LIST1_T4_POSI(void);  // 正向T4功率
static void STS_lcd_page_LIST1_DATA(void);     // 日期
static void STS_lcd_page_LIST1_TIME(void);     // 时间
static void STS_lcd_page_MET_NUM1(void);       // 表号
static void STS_lcd_page_MET_NUM2(void);       // 表号
static void STS_lcd_page_MD_DATA(void);        // 最大需量日期
static void STS_lcd_page_MD_TIME(void);        // 最大需量时间
static void STS_lcd_page_MD(void);             // 最大需量功率
static void STS_lcd_page_LIST1_VERSION_NUMBER(void);  //版本号


static void STS_lcd_page_LIST2_V(void);          // 电压
static void STS_lcd_page_LIST2_PHASE_C(void);    // 电流
static void STS_lcd_page_LIST2_NEU_C(void);      // 中性电流
static void STS_lcd_page_LIST2_POW_FAC(void);    // 功率因数
static void STS_lcd_page_LIST2_F(void);          // 频率
static void STS_lcd_page_LIST2_POWER(void);      // 实时功率
static void STS_lcd_page_LIST2_B1_MD(void);      // B1最大需量功率
static void STS_lcd_page_LIST2_B1_MD_DATA(void); // B1最大需量日期
static void STS_lcd_page_LIST2_B1_MD_TIME(void); // B1最大需量时间
static void STS_lcd_page_LIST2_B2_MD(void);      // B2最大需量功率
static void STS_lcd_page_LIST2_B2_MD_DATA(void); // B2最大需量日期
static void STS_lcd_page_LIST2_B2_MD_TIME(void); // B2最大需量时间

static void STS_lcd_page_LIST3_B1_POSI(void); // Billing 1历史1月有功
static void STS_lcd_page_LIST3_B2_POSI(void); // Billing 2历史2月有功
static void STS_lcd_page_LIST3_B3_POSI(void); // Billing 3历史3月有功
static void STS_lcd_page_LIST3_B4_POSI(void); // Billing 4历史4月有功
static void STS_lcd_page_LIST3_B5_POSI(void); // Billing 5历史5月有功
static void STS_lcd_page_LIST3_B6_POSI(void); // Billing 6历史6月有功
static void STS_lcd_page_LIST3_B7_POSI(void); // Billing 1历史7月有功
static void STS_lcd_page_LIST3_B8_POSI(void); // Billing 2历史8月有功
static void STS_lcd_page_LIST3_B9_POSI(void); // Billing 3历史9月有功
static void STS_lcd_page_LIST3_B10_POSI(void);// Billing 4历史10月有功
static void STS_lcd_page_LIST3_B11_POSI(void);// Billing 5历史11月有功
static void STS_lcd_page_LIST3_B12_POSI(void);// Billing 6历史12月有功



static void lcd_display_meter_id(void);
static void lcd_display_time(uint8_t * bcd_data_buf);
static void lcd_display_token(char * dest_token);
static void disp_nth_credit_token(uint8_t find_token_th , uint8_t * data_addr );
static void disp_nth_credit_kwh(uint8_t find_credit_th );
static void  disp_nth_tech_token(uint8_t find_token_th , uint8_t * data_addr);

void lcd_page_full_disp(void);
void STS_menu_process(void);

static void relayoff_err_disp(void);
static void overload_disp(void);
static void special_mode_disp(void);
void lcd_special_status_switch(void);
void  full_disp_status_handle(void);



void more_power_by_5x(void);
void abuse_disp(void);
void empty_data_disp(void);
void damage_open_meter_cover(void);


void token_accepted_disp(void);
void token_rejected_disp(void);
void token_used_disp(void);
void token_expired_disp(void);
void token_meterkeyError_disp(void);
void token_TokenLengthError_disp(void);



void STS_key_process(void);

#define Menu_page_MAX 3


#endif
