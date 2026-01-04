#ifndef __MENU_H
#define __MENU_H
#include "v_stdio.h"
#include "max_demand.h"

#define Menu_ONE_PAGE_Index 0
#define Menu_TWO_PAGE_Index 80
#define Menu_THREE_PAGE_Index 160
#define Menu_FOUR_PAGE_Index 180
#define Menu_max_data_size 221 // 数组最大长度

//#define MENU_PAGE_SWITCH_TIMEOUT 1000
#define MENU_PAGE_SWITCH_TIMEOUT 10000 // 轮显切换时间

// 总菜单页面个数
#define ORIGINAL_MENU_COUNT (sizeof(LCD_PAGE_COLLECTIONS)/sizeof(LCD_PAGE_COLLECTIONS[0]))


typedef enum
{
	LCD_PAGE_DISP = 0,		 // 轮显模式
	LCD_SPECIAL_STATUS_DISP, // 当出现特殊情况时候的页面显示模式
	LCD_FULL_DISP,			 // 全显模式
	LCD_PAGE_CHANGE,		 // 切屏显示
	LCD_TOKEN_RESULT,	 	// Token 解析结果
	LCD_TAMPER_DISP,		// Tamper触发页面显示
	LCD_TOKEN_DISP,			// Token的输入显示
} LCD_Disp_Mode_t;

/*****************************************************************************************************
 **** @brief   : LCD界面枚举表
 ******************************************************************************************************/
typedef enum
{
	LCD_MENU_1 = 0,		// 一级菜单
	LCD_MENU_2,			// 二级菜单
	LCD_MENU_3,			// 三级菜单
	LCD_MENU_4,			// 四级菜单
	LCD_SCREEN,			// 剩余轮显页面
}lcd_menu_level_T;

// LCD页面显示特定图标
typedef enum
{
	LCD_SHOW_CLOCK = 0,	// 显示时钟图标(日期页面)
	LCD_SHOW_COS,		// 显示功率因数图标(功率因数页面)
	LCD_SHOW_NONE,		// 不显示图标
}LCD_SHOW_SPECIAL_T;




// LCD菜单显示页码ID
typedef enum
{
	// 一级菜单		
	LCD_LIST1_ACTIVE_ENERGY_TOTAL = 0,						// 有功总功(正向+反向)
	LCD_LIST1_ACTIVE_ENERGY_TOTAL_T1,						// T1有功总功(正向+反向)
	LCD_LIST1_ACTIVE_ENERGY_TOTAL_T2,						// T2有功总功(正向+反向)
	LCD_LIST1_ACTIVE_ENERGY_TOTAL_T3,						// T3有功总功(正向+反向)
	LCD_LIST1_ACTIVE_ENERGY_TOTAL_T4,						// T4有功总功(正向+反向)
	LCD_LIST1_ACTIVE_ENERGY_TOTAL_T5,						// T5有功总功(正向+反向)
	LCD_LIST1_ACTIVE_ENERGY_TOTAL_T6,						// T6有功总功(正向+反向)
	LCD_LIST1_ACTIVE_ENERGY_TOTAL_T7,						// T7有功总功(正向+反向)
	LCD_LIST1_ACTIVE_ENERGY_TOTAL_T8,						// T8有功总功(正向+反向)

	LCD_LIST1_REACTIVE_ENERGY_QI,							// 第一象限无功总功
	LCD_LIST1_REACTIVE_ENERGY_QI_T1,						// T1第一象限无功总功
	LCD_LIST1_REACTIVE_ENERGY_QI_T2,						// T2第一象限无功总功
	LCD_LIST1_REACTIVE_ENERGY_QI_T3,						// T3第一象限无功总功
	LCD_LIST1_REACTIVE_ENERGY_QI_T4,						// T4第一象限无功总功
	LCD_LIST1_REACTIVE_ENERGY_QI_T5,						// T5第一象限无功总功
	LCD_LIST1_REACTIVE_ENERGY_QI_T6,						// T6第一象限无功总功
	LCD_LIST1_REACTIVE_ENERGY_QI_T7,						// T7第一象限无功总功
	LCD_LIST1_REACTIVE_ENERGY_QI_T8,						// T8第一象限无功总功
	
	LCD_LIST1_REACTIVE_ENERGY_QII,							// 第二象限无功总功
	LCD_LIST1_REACTIVE_ENERGY_QII_T1,						// T1第二象限无功总功
	LCD_LIST1_REACTIVE_ENERGY_QII_T2,						// T2第二象限无功总功
	LCD_LIST1_REACTIVE_ENERGY_QII_T3,						// T3第二象限无功总功
	LCD_LIST1_REACTIVE_ENERGY_QII_T4,						// T4第二象限无功总功
	LCD_LIST1_REACTIVE_ENERGY_QII_T5,						// T5第二象限无功总功
	LCD_LIST1_REACTIVE_ENERGY_QII_T6,						// T6第二象限无功总功
	LCD_LIST1_REACTIVE_ENERGY_QII_T7,						// T7第二象限无功总功
	LCD_LIST1_REACTIVE_ENERGY_QII_T8,						// T8第二象限无功总功
					
	LCD_LIST1_REACTIVE_ENERGY_QIII,							// 第三象限无功总功
	LCD_LIST1_REACTIVE_ENERGY_QIII_T1,						// T1第三象限无功总功
	LCD_LIST1_REACTIVE_ENERGY_QIII_T2,						// T2第三象限无功总功
	LCD_LIST1_REACTIVE_ENERGY_QIII_T3,						// T3第三象限无功总功
	LCD_LIST1_REACTIVE_ENERGY_QIII_T4,						// T4第三象限无功总功
	LCD_LIST1_REACTIVE_ENERGY_QIII_T5,						// T5第三象限无功总功
	LCD_LIST1_REACTIVE_ENERGY_QIII_T6,						// T6第三象限无功总功
	LCD_LIST1_REACTIVE_ENERGY_QIII_T7,						// T7第三象限无功总功
	LCD_LIST1_REACTIVE_ENERGY_QIII_T8,						// T8第三象限无功总功
			
	LCD_LIST1_REACTIVE_ENERGY_QIV,							// 第四象限无功总功
	LCD_LIST1_REACTIVE_ENERGY_QIV_T1,						// T1第四象限无功总功
	LCD_LIST1_REACTIVE_ENERGY_QIV_T2,						// T2第四象限无功总功
	LCD_LIST1_REACTIVE_ENERGY_QIV_T3,						// T3第四象限无功功率
	LCD_LIST1_REACTIVE_ENERGY_QIV_T4,						// T4第四象限无功总功
	LCD_LIST1_REACTIVE_ENERGY_QIV_T5,						// T5第四象限无功总功
	LCD_LIST1_REACTIVE_ENERGY_QIV_T6,						// T6第四象限无功功率
	LCD_LIST1_REACTIVE_ENERGY_QIV_T7,						// T7第四象限无功总功
	LCD_LIST1_REACTIVE_ENERGY_QIV_T8,						// T8第四象限无功总功
					
	LCD_LIST1_ACTIVE_ENERGY_TOTAL_HISTORY,					// 历史有功总功(正向+反向)
	LCD_LIST1_REACTIVE_ENERGY_QI_HISTORY,					// 历史第一象限无功总功
	LCD_LIST1_REACTIVE_ENERGY_QII_HISTORY,					// 历史第二象限无功总功
	LCD_LIST1_REACTIVE_ENERGY_QIII_HISTORY,					// 历史第三象限无功总功
	LCD_LIST1_REACTIVE_ENERGY_QIV_HISTORY,					// 历史第四象限无功总功
			
	LCD_LIST1_ACTIVE_ENERGY_MAXDEMAND,						// 有功最大需量
	LCD_LIST1_ACTIVE_ENERGY_MAXDEMAND_DATE,					// 有功最大需量日期
	LCD_LIST1_ACTIVE_ENERGY_MAXDEMAND_TIME,					// 有功最大需量时间
			
	LCD_LIST1_REACTIVE_ENERGY_MAXDEMAND,					// 无功最大需量
	LCD_LIST1_REACTIVE_ENERGY_MAXDEMAND_DATE,				// 无功最大需量日期
	LCD_LIST1_REACTIVE_ENERGY_MAXDEMAND_TIME,				// 无功最大需量时间
	
	LCD_LIST1_ACTIVE_ENERGY_MAXDEMAND_HISTORY,				// 历史有功最大需量
	LCD_LIST1_ACTIVE_ENERGY_MAXDEMAND_DATE_HISTORY,			// 历史有功最大需量日期
	LCD_LIST1_ACTIVE_ENERGY_MAXDEMAND_TIME_HISTORY,			// 历史有功最大需量时间
	
	LCD_LIST1_REACTIVE_ENERGY_MAXDEMAND_HISTORY,			// 历史无功最大需量
	LCD_LIST1_REACTIVE_ENERGY_MAXDEMAND_DATE_HISTORY,		// 历史无功最大需量日期
	LCD_LIST1_REACTIVE_ENERGY_MAXDEMAND_TIME_HISTORY,		// 历史无功最大需量时间
						
	// 二级菜单				
	LCD_LIST2_VOLT_A,										// A电压
	LCD_LIST2_VOLT_B,										// B电压
	LCD_LIST2_VOLT_C,										// C电压
					
	LCD_LIST2_CURRENT_A,									// A电流
	LCD_LIST2_CURRENT_B,									// B电流
	LCD_LIST2_CURRENT_C,									// C电流
					
	LCD_LIST2_TOTAL_ACTIVE_POWER,							// 有功功率瞬时值
	LCD_LIST2_TOTAL_REACTIVE_POWER,							// 无功功率瞬时值
	LCD_LIST2_POWERFACTOR,									// 有功功率因数
	LCD_LIST2_POWERFACTOR_1,								// 无功功率因数
	LCD_LIST2_FREQ,											// 频率
	LCD_LIST2_BATTERY_VOLTAGE,								// 电池电压
				
	// 三级菜单		
	LCD_LIST3_ACTIVE_ENERGY_POSITIVE,						// 正向有功总功
	LCD_LIST3_ACTIVE_ENERGY_POSITIVE_T1,					// T1正向有功总功
	LCD_LIST3_ACTIVE_ENERGY_POSITIVE_T2,					// T2正向有功总功
	LCD_LIST3_ACTIVE_ENERGY_POSITIVE_T3,					// T3正向有功总功
	
	LCD_LIST3_ACTIVE_ENERGY_OPPOSITIVE,						// 反向有功总功
	LCD_LIST3_ACTIVE_ENERGY_OPPOSITIVE_T1,					// T1反向有功总功
	LCD_LIST3_ACTIVE_ENERGY_OPPOSITIVE_T2,					// T2反向有功总功
	LCD_LIST3_ACTIVE_ENERGY_OPPOSITIVE_T3,					// T3反向有功总功
	
	LCD_LIST3_REACTIVE_ENERGY_POSITIVE,						// 正向无功总功
	LCD_LIST3_REACTIVE_ENERGY_POSITIVE_T1,					// T1正向无功总功
	LCD_LIST3_REACTIVE_ENERGY_POSITIVE_T2,					// T2正向无功总功
	LCD_LIST3_REACTIVE_ENERGY_POSITIVE_T3,					// T3正向无功总功
	
	LCD_LIST3_REACTIVE_ENERGY_OPPOSITIVE,					// 反向无功总功
	LCD_LIST3_REACTIVE_ENERGY_OPPOSITIVE_T1,				// T1反向无功总功
	LCD_LIST3_REACTIVE_ENERGY_OPPOSITIVE_T2,				// T2反向无功总功
	LCD_LIST3_REACTIVE_ENERGY_OPPOSITIVE_T3,				// T3反向无功总功
	
	LCD_LIST3_HIS_1ST_ACT_ENERGY_POSITIVE,					// 过去历史一个月正向有功总功
	LCD_LIST3_HIS_1ST_ACT_ENERGY_POSITIVE_T1,             	// 过去历史一个月T1正向有功总功
	LCD_LIST3_HIS_1ST_ACT_ENERGY_POSITIVE_T2,             	// 过去历史一个月T2正向有功总功
	LCD_LIST3_HIS_1ST_ACT_ENERGY_POSITIVE_T3,             	// 过去历史一个月T3正向有功总功
	
	LCD_LIST3_HIS_1ST_ACT_ENERGY_OPPOSITIVE,				// 过去历史一个月反向有功总功
	LCD_LIST3_HIS_1ST_ACT_ENERGY_OPPOSITIVE_T1,             // 过去历史一个月T1反向有功总功
	LCD_LIST3_HIS_1ST_ACT_ENERGY_OPPOSITIVE_T2,             // 过去历史一个月T2反向有功总功
	LCD_LIST3_HIS_1ST_ACT_ENERGY_OPPOSITIVE_T3,             // 过去历史一个月T3反向有功总功
	
	LCD_LIST3_HIS_1ST_REACT_ENERGY_POSITIVE,				// 过去历史一个月正向无功总功
	LCD_LIST3_HIS_1ST_REACT_ENERGY_POSITIVE_T1,             // 过去历史一个月T1正向无功总功
	LCD_LIST3_HIS_1ST_REACT_ENERGY_POSITIVE_T2,             // 过去历史一个月T2正向无功总功
	LCD_LIST3_HIS_1ST_REACT_ENERGY_POSITIVE_T3,             // 过去历史一个月T3正向无功总功
	
	LCD_LIST3_HIS_1ST_REACT_ENERGY_OPPOSITIVE,				// 过去历史一个月反向无功总功
	LCD_LIST3_HIS_1ST_REACT_ENERGY_OPPOSITIVE_T1,           // 过去历史一个月T1反向无功总功
	LCD_LIST3_HIS_1ST_REACT_ENERGY_OPPOSITIVE_T2,           // 过去历史一个月T2反向无功总功
	LCD_LIST3_HIS_1ST_REACT_ENERGY_OPPOSITIVE_T3,           // 过去历史一个月T3反向无功总功
				
	LCD_LIST3_HIS_2ST_ACT_ENERGY_POSITIVE,					// 过去历史两个月正向有功总功
	LCD_LIST3_HIS_2ST_ACT_ENERGY_POSITIVE_T1,             	// 过去历史两个月T1正向有功总功
	LCD_LIST3_HIS_2ST_ACT_ENERGY_POSITIVE_T2,             	// 过去历史两个月T2正向有功总功
	LCD_LIST3_HIS_2ST_ACT_ENERGY_POSITIVE_T3,             	// 过去历史两个月T3正向有功总功
	
	LCD_LIST3_HIS_2ST_ACT_ENERGY_OPPOSITIVE,				// 过去历史两个月反向有功总功
	LCD_LIST3_HIS_2ST_ACT_ENERGY_OPPOSITIVE_T1,             // 过去历史两个月T1反向有功总功
	LCD_LIST3_HIS_2ST_ACT_ENERGY_OPPOSITIVE_T2,             // 过去历史两个月T2反向有功总功
	LCD_LIST3_HIS_2ST_ACT_ENERGY_OPPOSITIVE_T3,             // 过去历史两个月T3反向有功总功
	
	LCD_LIST3_HIS_2ST_REACT_ENERGY_POSITIVE,				// 过去历史两个月正向无功总功
	LCD_LIST3_HIS_2ST_REACT_ENERGY_POSITIVE_T1,             // 过去历史两个月T1正向无功总功
	LCD_LIST3_HIS_2ST_REACT_ENERGY_POSITIVE_T2,             // 过去历史两个月T2正向无功总功
	LCD_LIST3_HIS_2ST_REACT_ENERGY_POSITIVE_T3,             // 过去历史两个月T3正向无功总功
	
	LCD_LIST3_HIS_2ST_REACT_ENERGY_OPPOSITIVE,				// 过去历史两个月反向无功总功
	LCD_LIST3_HIS_2ST_REACT_ENERGY_OPPOSITIVE_T1,           // 过去历史两个月T1反向无功总功
	LCD_LIST3_HIS_2ST_REACT_ENERGY_OPPOSITIVE_T2,           // 过去历史两个月T2反向无功总功
	LCD_LIST3_HIS_2ST_REACT_ENERGY_OPPOSITIVE_T3,           // 过去历史两个月T3反向无功总功
	
	LCD_LIST3_HIS_3ST_ACT_ENERGY_POSITIVE,					// 过去历史三个月正向有功总功
	LCD_LIST3_HIS_3ST_ACT_ENERGY_POSITIVE_T1,             	// 过去历史三个月T1正向有功总功
	LCD_LIST3_HIS_3ST_ACT_ENERGY_POSITIVE_T2,             	// 过去历史三个月T2正向有功总功
	LCD_LIST3_HIS_3ST_ACT_ENERGY_POSITIVE_T3,             	// 过去历史三个月T3正向有功总功
	
	LCD_LIST3_HIS_3ST_ACT_ENERGY_OPPOSITIVE,				// 过去历史三个月反向有功总功
	LCD_LIST3_HIS_3ST_ACT_ENERGY_OPPOSITIVE_T1,             // 过去历史三个月T1反向有功总功
	LCD_LIST3_HIS_3ST_ACT_ENERGY_OPPOSITIVE_T2,             // 过去历史三个月T2反向有功总功
	LCD_LIST3_HIS_3ST_ACT_ENERGY_OPPOSITIVE_T3,             // 过去历史三个月T3反向有功总功
	
	LCD_LIST3_HIS_3ST_REACT_ENERGY_POSITIVE,				// 过去历史三个月正向无功总功
	LCD_LIST3_HIS_3ST_REACT_ENERGY_POSITIVE_T1,             // 过去历史三个月T1正向无功总功
	LCD_LIST3_HIS_3ST_REACT_ENERGY_POSITIVE_T2,             // 过去历史三个月T2正向无功总功
	LCD_LIST3_HIS_3ST_REACT_ENERGY_POSITIVE_T3,             // 过去历史三个月T3正向无功总功
	
	LCD_LIST3_HIS_3ST_REACT_ENERGY_OPPOSITIVE,				// 过去历史三个月反向无功总功
	LCD_LIST3_HIS_3ST_REACT_ENERGY_OPPOSITIVE_T1,           // 过去历史三个月T1反向无功总功
	LCD_LIST3_HIS_3ST_REACT_ENERGY_OPPOSITIVE_T2,           // 过去历史三个月T2反向无功总功
	LCD_LIST3_HIS_3ST_REACT_ENERGY_OPPOSITIVE_T3,           // 过去历史三个月T3反向无功总功

	LCD_LIST3_HIS_4ST_ACT_ENERGY_POSITIVE,					// 过去历史四个月正向有功总功
	LCD_LIST3_HIS_4ST_ACT_ENERGY_POSITIVE_T1,             	// 过去历史四个月T1正向有功总功
	LCD_LIST3_HIS_4ST_ACT_ENERGY_POSITIVE_T2,             	// 过去历史四个月T2正向有功总功
	LCD_LIST3_HIS_4ST_ACT_ENERGY_POSITIVE_T3,             	// 过去历史四个月T3正向有功总功
	
	LCD_LIST3_HIS_4ST_ACT_ENERGY_OPPOSITIVE,				// 过去历史四个月反向有功总功
	LCD_LIST3_HIS_4ST_ACT_ENERGY_OPPOSITIVE_T1,             // 过去历史四个月T1反向有功总功
	LCD_LIST3_HIS_4ST_ACT_ENERGY_OPPOSITIVE_T2,             // 过去历史四个月T2反向有功总功
	LCD_LIST3_HIS_4ST_ACT_ENERGY_OPPOSITIVE_T3,             // 过去历史四个月T3反向有功总功
	
	LCD_LIST3_HIS_4ST_REACT_ENERGY_POSITIVE,				// 过去历史四个月正向无功总功
	LCD_LIST3_HIS_4ST_REACT_ENERGY_POSITIVE_T1,             // 过去历史四个月T1正向无功总功
	LCD_LIST3_HIS_4ST_REACT_ENERGY_POSITIVE_T2,             // 过去历史四个月T2正向无功总功
	LCD_LIST3_HIS_4ST_REACT_ENERGY_POSITIVE_T3,             // 过去历史四个月T3正向无功总功
	
	LCD_LIST3_HIS_4ST_REACT_ENERGY_OPPOSITIVE,				// 过去历史四个月反向无功总功
	LCD_LIST3_HIS_4ST_REACT_ENERGY_OPPOSITIVE_T1,           // 过去历史四个月T1反向无功总功
	LCD_LIST3_HIS_4ST_REACT_ENERGY_OPPOSITIVE_T2,           // 过去历史四个月T2反向无功总功
	LCD_LIST3_HIS_4ST_REACT_ENERGY_OPPOSITIVE_T3,           // 过去历史四个月T3反向无功总功
	
	LCD_LIST3_HIS_5ST_ACT_ENERGY_POSITIVE,					// 过去历史五个月正向有功总功
	LCD_LIST3_HIS_5ST_ACT_ENERGY_POSITIVE_T1,             	// 过去历史五个月T1正向有功总功
	LCD_LIST3_HIS_5ST_ACT_ENERGY_POSITIVE_T2,             	// 过去历史五个月T2正向有功总功
	LCD_LIST3_HIS_5ST_ACT_ENERGY_POSITIVE_T3,             	// 过去历史五个月T3正向有功总功
	
	LCD_LIST3_HIS_5ST_ACT_ENERGY_OPPOSITIVE,				// 过去历史五个月反向有功总功
	LCD_LIST3_HIS_5ST_ACT_ENERGY_OPPOSITIVE_T1,             // 过去历史五个月T1反向有功总功
	LCD_LIST3_HIS_5ST_ACT_ENERGY_OPPOSITIVE_T2,             // 过去历史五个月T2反向有功总功
	LCD_LIST3_HIS_5ST_ACT_ENERGY_OPPOSITIVE_T3,             // 过去历史五个月T3反向有功总功
	
	LCD_LIST3_HIS_5ST_REACT_ENERGY_POSITIVE,				// 过去历史五个月正向无功总功
	LCD_LIST3_HIS_5ST_REACT_ENERGY_POSITIVE_T1,             // 过去历史五个月T1正向无功总功
	LCD_LIST3_HIS_5ST_REACT_ENERGY_POSITIVE_T2,             // 过去历史五个月T2正向无功总功
	LCD_LIST3_HIS_5ST_REACT_ENERGY_POSITIVE_T3,             // 过去历史五个月T3正向无功总功
	
	LCD_LIST3_HIS_5ST_REACT_ENERGY_OPPOSITIVE,				// 过去历史五个月反向无功总功
	LCD_LIST3_HIS_5ST_REACT_ENERGY_OPPOSITIVE_T1,           // 过去历史五个月T1反向无功总功
	LCD_LIST3_HIS_5ST_REACT_ENERGY_OPPOSITIVE_T2,           // 过去历史五个月T2反向无功总功
	LCD_LIST3_HIS_5ST_REACT_ENERGY_OPPOSITIVE_T3,           // 过去历史五个月T3反向无功总功
				  
	LCD_LIST3_HIS_6ST_ACT_ENERGY_POSITIVE,					// 过去历史六个月正向有功总功
	LCD_LIST3_HIS_6ST_ACT_ENERGY_POSITIVE_T1,             	// 过去历史六个月T1正向有功总功
	LCD_LIST3_HIS_6ST_ACT_ENERGY_POSITIVE_T2,             	// 过去历史六个月T2正向有功总功
	LCD_LIST3_HIS_6ST_ACT_ENERGY_POSITIVE_T3,             	// 过去历史六个月T3正向有功总功
	 
	LCD_LIST3_HIS_6ST_ACT_ENERGY_OPPOSITIVE,				// 过去历史六个月反向有功总功
	LCD_LIST3_HIS_6ST_ACT_ENERGY_OPPOSITIVE_T1,             // 过去历史六个月T1反向有功总功
	LCD_LIST3_HIS_6ST_ACT_ENERGY_OPPOSITIVE_T2,             // 过去历史六个月T2反向有功总功
	LCD_LIST3_HIS_6ST_ACT_ENERGY_OPPOSITIVE_T3,             // 过去历史六个月T3反向有功总功
	
	LCD_LIST3_HIS_6ST_REACT_ENERGY_POSITIVE,				// 过去历史六个月正向无功总功
	LCD_LIST3_HIS_6ST_REACT_ENERGY_POSITIVE_T1,             // 过去历史六个月T1正向无功总功
	LCD_LIST3_HIS_6ST_REACT_ENERGY_POSITIVE_T2,             // 过去历史六个月T2正向无功总功
	LCD_LIST3_HIS_6ST_REACT_ENERGY_POSITIVE_T3,             // 过去历史六个月T3正向无功总功
	
	LCD_LIST3_HIS_6ST_REACT_ENERGY_OPPOSITIVE,				// 过去历史六个月反向无功总功
	LCD_LIST3_HIS_6ST_REACT_ENERGY_OPPOSITIVE_T1,           // 过去历史六个月T1反向无功总功
	LCD_LIST3_HIS_6ST_REACT_ENERGY_OPPOSITIVE_T2,           // 过去历史六个月T2反向无功总功
	LCD_LIST3_HIS_6ST_REACT_ENERGY_OPPOSITIVE_T3,           // 过去历史六个月T3反向无功总功

	// 四级菜单		
	LCD_LIST4_METER_BALANCE,								// 余量显示
	LCD_LIST4_CT,											// CT倍比
	LCD_LIST4_PT,	                                        // PT倍比
	LCD_LIST4_DATE,                                         // 日期显示
	LCD_LIST4_TIME,                                         // 事件显示
	LCD_LIST4_METER_NUM_1,                                  // 表号1
	LCD_LIST4_METER_NUM_2,                                  // 表号2
	LCD_LIST4_POWERLIMIT,									// 过载值显示
	LCD_LIST4_TARIFF_CNT,									// 费率数量显示
	LCD_LIST4_TARIFF_T1,									// T1费率时间		
	LCD_LIST4_TARIFF_T2,									// T2费率时间												
	LCD_LIST4_TARIFF_T3,									// T3费率时间										
	LCD_LIST4_TARIFF_T4,									// T4费率时间										
	LCD_LIST4_TARIFF_T5,									// T5费率时间										
	LCD_LIST4_TARIFF_T6,									// T6费率时间										
	LCD_LIST4_TARIFF_T7,									// T7费率时间										
	LCD_LIST4_TARIFF_T8,									// T8费率时间										
	
	
//	// 剩余页面显示
//	LCD_SCREEN_DATE,
//	LCD_SCREEN_TIME,
//	LCD_SCREEN_METER_NUM_1,
//	LCD_SCREEN_METER_NUM_2,
//	LCD_SCREEM_METER_BALANCE,
} lcd_page_list_t;


typedef enum
{
	LCD_PAGE_EXEC_ONCETIME, // 单次刷新
	LCD_PAGE_EXEC_REALTIME	// 多次刷新

} LCD_PAGE_EXEC_T;

/*****************************************************************************************************
 **** @brief   : LCD界面功能结构体
 ******************************************************************************************************/
typedef struct
{
	lcd_menu_level_T level;	 		 // 菜单级别
	lcd_page_list_t page;			 // 当前页面
	char coding[10];				 // 当前页面编码
//	lcd_page_list_t short_next_page; // 短按跳转页面
//	lcd_page_list_t long_next_page;	 // 长按跳转页面
	void (*page_display)(void);		 // 显示函数
	LCD_PAGE_EXEC_T page_exec_type;	 // 页面刷新类型
} lcd_page_fun_t;


// 自定义菜单管理器结构体
typedef struct 
{
    lcd_page_fun_t* items;       // 存储自定义菜单项的动态数组
	uint32_t index;				 // 当前显示页面索引
    uint32_t count;              // 当前菜单项数量
    uint32_t max_count;          // 最大支持的菜单项数量（防止溢出）
}CustomLcdMenu_T;
// 错误码定义
typedef enum 
{
    CUSTOM_MENU_SUCCESS = 0,     // 操作成功
    CUSTOM_MENU_NULL_PTR = -1,   // 空指针错误
    CUSTOM_MENU_OUT_OF_MEM = -2, // 内存不足
    CUSTOM_MENU_ITEM_NOT_FOUND = -3, // 未找到菜单项
    CUSTOM_MENU_FULL = -4        // 菜单已满
}CustomMenuStatus_T;


/*****************************************************************************************************
 **** @brief   : 变量声明
 ******************************************************************************************************/
extern const lcd_page_fun_t LCD_PAGE_COLLECTIONS[];
extern uint16_t Menu_Index;
extern LCD_Disp_Mode_t Lcd_disp_mode;
extern CustomLcdMenu_T* common_menu_display;	
extern CustomLcdMenu_T* lowpower_menu_display;
extern LCD_SHOW_SPECIAL_T LCD_Show_special;
extern uint8_t lowpower_menu_flag;
extern char screen_point_cnt[5]; 
/*****************************************************************************************************
 **** @brief   : 函数声明
 ******************************************************************************************************/
void lcd_page_init(void);
void lcd_disp_mode_recover_disp(uint8_t index);
void lcd_disp_mode_change_special(void);
void lcd_page_disp_mode_autoswitch(void);
void lcd_page_key_up_switch(void);
void menu_poweron_process(void);
void custom_menu_init_process(void);
void custom_menu_display(CustomLcdMenu_T* custom_menu);
void lcd_page_menu_change(void);
void screen_transform(void);
void menu_token_disp_process(void);
#endif
