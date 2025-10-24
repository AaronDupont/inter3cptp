#ifndef __MAX_DEMAND_H
#define __MAX_DEMAND_H
#include "v_stdio.h"
#include "datalayer.h"
#include "ele62056_21.h"



/*****************************************************************************
** \brief	协议eeprom保存数据指令执行枚举
*****************************************************************************/


#define MAX_DEMAND_STRUCT_SIZE 	sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

/*****************************************************************************
** \brief	 62056协议相关的数据的地址和字节存储
*****************************************************************************/
// 正向有功功率 最大需量数据   //1.....................................................................
#define	PROC_ADDR_MAX_FOR_ACT_POWER			0 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)
#define PROC_BYTE_MAX_FOR_ACT_POWER		sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// 正向有功功率 最大需量数据
#define	PROC_ADDR_MAX_REVERSE_ACT_POWER			1* sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)
#define PROC_BYTE_MAX_REVERSE_ACT_POWER	 sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// 正向无功功率 最大需量数据
#define	PROC_ADDR_MAX_FOR_REACT_POWER			2* sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)
#define PROC_BYTE_MAX_FOR_REACT_POWER	 sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// 反向无功功率 最大需量数据
#define	PROC_ADDR_MAX_REVERSE_REACT_POWER			3* sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)
#define PROC_BYTE_MAX_REVERSE_REACT_POWER	 sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)



/******** pre 1 *******/
// pre 1 正向有功功率 最大需量数据
#define	PROC_ADDR_PRE1_MAX_FOR_ACT_POWER			4 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// pre 1 反向有功功率 最大需量数据
#define	PROC_ADDR_PRE1_MAX_REVE_ACT_POWER			5 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// pre 1 正向无功功率 最大需量数据
#define	PROC_ADDR_PRE1_MAX_FOR_REACT_POWER			6 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// pre 1 反向无功功率 最大需量数据
#define	PROC_ADDR_PRE1_MAX_REVE_REACT_POWER			7 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)


/******** pre 2 *******/
// pre 2 正向有功功率 最大需量数据
#define	PROC_ADDR_PRE2_MAX_FOR_ACT_POWER			8 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// pre 2 反向有功功率 最大需量数据
#define	PROC_ADDR_PRE2_MAX_REVE_ACT_POWER			9 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// pre 2 正向无功功率 最大需量数据
#define	PROC_ADDR_PRE2_MAX_FOR_REACT_POWER			10 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// pre 2 反向无功功率 最大需量数据
#define	PROC_ADDR_PRE2_MAX_REVE_REACT_POWER			11 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

/******** pre 3 *******/
// pre 3 正向有功功率 最大需量数据
#define	PROC_ADDR_PRE3_MAX_FOR_ACT_POWER			12 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// pre 3 反向有功功率 最大需量数据
#define	PROC_ADDR_PRE3_MAX_REVE_ACT_POWER			13 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// pre 3 正向无功功率 最大需量数据
#define	PROC_ADDR_PRE3_MAX_FOR_REACT_POWER			14 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// pre 3 反向无功功率 最大需量数据
#define	PROC_ADDR_PRE3_MAX_REVE_REACT_POWER			15 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

/******** pre 4 *******/
// pre 4 正向有功功率 最大需量数据
#define	PROC_ADDR_PRE4_MAX_FOR_ACT_POWER			16 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// pre 4 反向有功功率 最大需量数据
#define	PROC_ADDR_PRE4_MAX_REVE_ACT_POWER			17 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// pre 4 正向无功功率 最大需量数据
#define	PROC_ADDR_PRE4_MAX_FOR_REACT_POWER			18 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// pre 4 反向无功功率 最大需量数据
#define	PROC_ADDR_PRE4_MAX_REVE_REACT_POWER			19 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

/******** pre 5 *******/
// pre 5 正向有功功率 最大需量数据
#define	PROC_ADDR_PRE5_MAX_FOR_ACT_POWER			20 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// pre 5 反向有功功率 最大需量数据
#define	PROC_ADDR_PRE5_MAX_REVE_ACT_POWER			21 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// pre 5 正向无功功率 最大需量数据
#define	PROC_ADDR_PRE5_MAX_FOR_REACT_POWER		22 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// pre 5 反向无功功率 最大需量数据
#define	PROC_ADDR_PRE5_MAX_REVE_REACT_POWER		23 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

/******** pre 6 *******/
// pre 6 正向有功功率 最大需量数据
#define	PROC_ADDR_PRE6_MAX_FOR_ACT_POWER			24 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// pre 6 反向有功功率 最大需量数据
#define	PROC_ADDR_PRE6_MAX_REVE_ACT_POWER			25 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// pre 6 正向无功功率 最大需量数据
#define	PROC_ADDR_PRE6_MAX_FOR_REACT_POWER		26 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// pre 6 反向无功功率 最大需量数据
#define	PROC_ADDR_PRE6_MAX_REVE_REACT_POWER		27 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)


/******** pre 7 *******/
// pre 7 正向有功功率 最大需量数据
#define	PROC_ADDR_PRE7_MAX_FOR_ACT_POWER			28 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// pre 7 反向有功功率 最大需量数据
#define	PROC_ADDR_PRE7_MAX_REVE_ACT_POWER			29 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// pre 7 正向无功功率 最大需量数据
#define	PROC_ADDR_PRE7_MAX_FOR_REACT_POWER		30 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// pre 7 反向无功功率 最大需量数据
#define	PROC_ADDR_PRE7_MAX_REVE_REACT_POWER		31 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

/******** pre 8 *******/
// pre 8 正向有功功率 最大需量数据
#define	PROC_ADDR_PRE8_MAX_FOR_ACT_POWER			32 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// pre 8 反向有功功率 最大需量数据
#define	PROC_ADDR_PRE8_MAX_REVE_ACT_POWER			33 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// pre 8 正向无功功率 最大需量数据
#define	PROC_ADDR_PRE8_MAX_FOR_REACT_POWER		34 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// pre 8 反向无功功率 最大需量数据
#define	PROC_ADDR_PRE8_MAX_REVE_REACT_POWER		35 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)


/******** pre 9 *******/
// pre 9 正向有功功率 最大需量数据
#define	PROC_ADDR_PRE9_MAX_FOR_ACT_POWER			36 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// pre 9 反向有功功率 最大需量数据
#define	PROC_ADDR_PRE9_MAX_REVE_ACT_POWER			37 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// pre 9 正向无功功率 最大需量数据
#define	PROC_ADDR_PRE9_MAX_FOR_REACT_POWER		38 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// pre 9 反向无功功率 最大需量数据
#define	PROC_ADDR_PRE9_MAX_REVE_REACT_POWER		39 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)


/******** pre 10 *******/
// pre 10 正向有功功率 最大需量数据
#define	PROC_ADDR_PRE10_MAX_FOR_ACT_POWER			40 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// pre 10 反向有功功率 最大需量数据
#define	PROC_ADDR_PRE10_MAX_REVE_ACT_POWER			41 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// pre 10 正向无功功率 最大需量数据
#define	PROC_ADDR_PRE10_MAX_FOR_REACT_POWER		42 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// pre 10 反向无功功率 最大需量数据
#define	PROC_ADDR_PRE10_MAX_REVE_REACT_POWER		43 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)


/******** pre 11 *******/
// pre 11 正向有功功率 最大需量数据
#define	PROC_ADDR_PRE11_MAX_FOR_ACT_POWER			44 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// pre 11 反向有功功率 最大需量数据
#define	PROC_ADDR_PRE11_MAX_REVE_ACT_POWER			45 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// pre 11 正向无功功率 最大需量数据
#define	PROC_ADDR_PRE11_MAX_FOR_REACT_POWER		46 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// pre 11 反向无功功率 最大需量数据
#define	PROC_ADDR_PRE11_MAX_REVE_REACT_POWER		47 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)


/******** pre 12 *******/
// pre 12 正向有功功率 最大需量数据
#define	PROC_ADDR_PRE12_MAX_FOR_ACT_POWER			48 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// pre 12 反向有功功率 最大需量数据
#define	PROC_ADDR_PRE12_MAX_REVE_ACT_POWER			49 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// pre 12 正向无功功率 最大需量数据
#define	PROC_ADDR_PRE12_MAX_FOR_REACT_POWER		50 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)

// pre 12 反向无功功率 最大需量数据
#define	PROC_ADDR_PRE12_MAX_REVE_REACT_POWER		51 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)









// 组需量数据包时, 根据此选项选择对应需量类型
typedef enum {
    MAX_DEMAND_TYPE_ALL = 0,
    MAX_DEMAND_TYPE_RATE1,
    MAX_DEMAND_TYPE_RATE2,
    MAX_DEMAND_TYPE_RATE3,
    MAX_DEMAND_TYPE_RATE4,
} MAX_DEMAND_TYPE;




typedef struct {
    float_t	MD;     // 需量
    uint8_t year;		// 时间的bcd码 转化成 hex值
    uint8_t month;
    uint8_t day;
    uint8_t hour;
    uint8_t minute;
    uint8_t second;
} max_demand_md_t; // 内存大小字节


// 保存总的和各个费率 功率的通用结构体 , 占用内存大小 160字节
typedef struct {
    max_demand_md_t	total_power;
    max_demand_md_t	total_power_r1;
    max_demand_md_t	total_power_r2;
    max_demand_md_t	total_power_r3;
    max_demand_md_t	total_power_r4;
}	MAXIMUM_POWER_ALL_AND_4RATE_T;


typedef struct {
    float_t total_energy;	// 总功
    float_t energy_r1;		// 费率1 总功
    float_t energy_r2;		// 费率2 总功
    float_t energy_r3;		// 费率3 总功
    float_t energy_r4;		// 费率4 总功
} energy_total_4rate_data_t	;


typedef struct
{
	  float_t positive_opositive_active_energy_total;
    float_t positive_opositive_active_energy_rate1;        
    float_t positive_opositive_active_energy_rate2;
	  float_t positive_opositive_active_energy_rate3;
	  float_t maximum_demand_160__power_data;
	  int maximum_demand_160__power_year;
		int maximum_demand_160__power_month;
		int maximum_demand_160__power_day;
		int maximum_demand_160__power_hour;
		int maximum_demand_160__power_minute;
		int maximum_demand_160__power_second;
		float_t maximum_demand_360__power_data;
	  int maximum_demand_360__power_year;
		int maximum_demand_360__power_month;
		int maximum_demand_360__power_day;
		int maximum_demand_360__power_hour;
		int maximum_demand_360__power_minute;
		int maximum_demand_360__power_second;
	
} max_demand_screen_scroll_data_t;

extern max_demand_screen_scroll_data_t max_demand_screen_scroll_data;

/********************    max demand 相关函数说明      **********************/


void max_demand_for_act_power(void);
void max_demand_for_act_power_rate1(void);
void max_demand_for_act_power_rate2(void);
void max_demand_for_act_power_rate3(void);
void max_demand_for_act_power_rate4(void);
void max_demand_reve_act_power(void);
void max_demand_reve_act_power_rate1(void);
void max_demand_reve_act_power_rate2(void);
void max_demand_reve_act_power_rate3(void);
void max_demand_reve_act_power_rate4(void);
void max_demand_for_react_power(void);
void max_demand_for_react_power_rate1(void);
void max_demand_for_react_power_rate2(void);
void max_demand_for_react_power_rate3(void);
void max_demand_for_react_power_rate4(void);
void max_demand_reve_react_power(void);
void max_demand_reve_react_power_rate1(void);
void max_demand_reve_react_power_rate2(void);
void max_demand_reve_react_power_rate3(void);
void max_demand_reve_react_power_rate4(void);
void pre_1st_max_demand_for_act_power(void);
void pre_1st_max_demand_for_act_power_rate1(void);
void pre_1st_max_demand_for_act_power_rate2(void);
void pre_1st_max_demand_for_act_power_rate3(void);
void pre_1st_max_demand_for_act_power_rate4(void);
void pre_1st_max_demand_reve_act_power(void);
void pre_1st_max_demand_reve_act_power_rate1(void);
void pre_1st_max_demand_reve_act_power_rate2(void);
void pre_1st_max_demand_reve_act_power_rate3(void);
void pre_1st_max_demand_reve_act_power_rate4(void);
void pre_1st_max_demand_for_react_power(void);
void pre_1st_max_demand_for_react_power_rate1(void);
void pre_1st_max_demand_for_react_power_rate2(void);
void pre_1st_max_demand_for_react_power_rate3(void);
void pre_1st_max_demand_for_react_power_rate4(void);
void pre_1st_max_demand_reve_react_power(void);
void pre_1st_max_demand_reve_react_power_rate1(void);
void pre_1st_max_demand_reve_react_power_rate2(void);
void pre_1st_max_demand_reve_react_power_rate3(void);
void pre_1st_max_demand_reve_react_power_rate4(void);
void pre_2st_max_demand_for_act_power(void);
void pre_2st_max_demand_for_act_power_rate1(void);
void pre_2st_max_demand_for_act_power_rate2(void);
void pre_2st_max_demand_for_act_power_rate3(void);
void pre_2st_max_demand_for_act_power_rate4(void);
void pre_2st_max_demand_reve_act_power(void);
void pre_2st_max_demand_reve_act_power_rate1(void);
void pre_2st_max_demand_reve_act_power_rate2(void);
void pre_2st_max_demand_reve_act_power_rate3(void);
void pre_2st_max_demand_reve_act_power_rate4(void);
void pre_2st_max_demand_for_react_power(void);
void pre_2st_max_demand_for_react_power_rate1(void);
void pre_2st_max_demand_for_react_power_rate2(void);
void pre_2st_max_demand_for_react_power_rate3(void);
void pre_2st_max_demand_for_react_power_rate4(void);
void pre_2st_max_demand_reve_react_power(void);
void pre_2st_max_demand_reve_react_power_rate1(void);
void pre_2st_max_demand_reve_react_power_rate2(void);
void pre_2st_max_demand_reve_react_power_rate3(void);
void pre_2st_max_demand_reve_react_power_rate4(void);
void pre_3st_max_demand_for_act_power(void);
void pre_3st_max_demand_for_act_power_rate1(void);
void pre_3st_max_demand_for_act_power_rate2(void);
void pre_3st_max_demand_for_act_power_rate3(void);
void pre_3st_max_demand_for_act_power_rate4(void);
void pre_3st_max_demand_reve_act_power(void);
void pre_3st_max_demand_reve_act_power_rate1(void);
void pre_3st_max_demand_reve_act_power_rate2(void);
void pre_3st_max_demand_reve_act_power_rate3(void);
void pre_3st_max_demand_reve_act_power_rate4(void);
void pre_3st_max_demand_for_react_power(void);
void pre_3st_max_demand_for_react_power_rate1(void);
void pre_3st_max_demand_for_react_power_rate2(void);
void pre_3st_max_demand_for_react_power_rate3(void);
void pre_3st_max_demand_for_react_power_rate4(void);
void pre_3st_max_demand_reve_react_power(void);
void pre_3st_max_demand_reve_react_power_rate1(void);
void pre_3st_max_demand_reve_react_power_rate2(void);
void pre_3st_max_demand_reve_react_power_rate3(void);
void pre_3st_max_demand_reve_react_power_rate4(void);
void pre_4st_max_demand_for_act_power(void);
void pre_4st_max_demand_for_act_power_rate1(void);
void pre_4st_max_demand_for_act_power_rate2(void);
void pre_4st_max_demand_for_act_power_rate3(void);
void pre_4st_max_demand_for_act_power_rate4(void);
void pre_4st_max_demand_reve_act_power(void);
void pre_4st_max_demand_reve_act_power_rate1(void);
void pre_4st_max_demand_reve_act_power_rate2(void);
void pre_4st_max_demand_reve_act_power_rate3(void);
void pre_4st_max_demand_reve_act_power_rate4(void);
void pre_4st_max_demand_for_react_power(void);
void pre_4st_max_demand_for_react_power_rate1(void);
void pre_4st_max_demand_for_react_power_rate2(void);
void pre_4st_max_demand_for_react_power_rate3(void);
void pre_4st_max_demand_for_react_power_rate4(void);
void pre_4st_max_demand_reve_react_power(void);
void pre_4st_max_demand_reve_react_power_rate1(void);
void pre_4st_max_demand_reve_react_power_rate2(void);
void pre_4st_max_demand_reve_react_power_rate3(void);
void pre_4st_max_demand_reve_react_power_rate4(void);
void pre_5st_max_demand_for_act_power(void);
void pre_5st_max_demand_for_act_power_rate1(void);
void pre_5st_max_demand_for_act_power_rate2(void);
void pre_5st_max_demand_for_act_power_rate3(void);
void pre_5st_max_demand_for_act_power_rate4(void);
void pre_5st_max_demand_reve_act_power(void);
void pre_5st_max_demand_reve_act_power_rate1(void);
void pre_5st_max_demand_reve_act_power_rate2(void);
void pre_5st_max_demand_reve_act_power_rate3(void);
void pre_5st_max_demand_reve_act_power_rate4(void);
void pre_5st_max_demand_for_react_power(void);
void pre_5st_max_demand_for_react_power_rate1(void);
void pre_5st_max_demand_for_react_power_rate2(void);
void pre_5st_max_demand_for_react_power_rate3(void);
void pre_5st_max_demand_for_react_power_rate4(void);
void pre_5st_max_demand_reve_react_power(void);
void pre_5st_max_demand_reve_react_power_rate1(void);
void pre_5st_max_demand_reve_react_power_rate2(void);
void pre_5st_max_demand_reve_react_power_rate3(void);
void pre_5st_max_demand_reve_react_power_rate4(void);
void pre_6st_max_demand_for_act_power(void);
void pre_6st_max_demand_for_act_power_rate1(void);
void pre_6st_max_demand_for_act_power_rate2(void);
void pre_6st_max_demand_for_act_power_rate3(void);
void pre_6st_max_demand_for_act_power_rate4(void);
void pre_6st_max_demand_reve_act_power(void);
void pre_6st_max_demand_reve_act_power_rate1(void);
void pre_6st_max_demand_reve_act_power_rate2(void);
void pre_6st_max_demand_reve_act_power_rate3(void);
void pre_6st_max_demand_reve_act_power_rate4(void);
void pre_6st_max_demand_for_react_power(void);
void pre_6st_max_demand_for_react_power_rate1(void);
void pre_6st_max_demand_for_react_power_rate2(void);
void pre_6st_max_demand_for_react_power_rate3(void);
void pre_6st_max_demand_for_react_power_rate4(void);
void pre_6st_max_demand_reve_react_power(void);
void pre_6st_max_demand_reve_react_power_rate1(void);
void pre_6st_max_demand_reve_react_power_rate2(void);
void pre_6st_max_demand_reve_react_power_rate3(void);
void pre_6st_max_demand_reve_react_power_rate4(void);
void pre_7st_max_demand_for_act_power(void);
void pre_7st_max_demand_for_act_power_rate1(void);
void pre_7st_max_demand_for_act_power_rate2(void);
void pre_7st_max_demand_for_act_power_rate3(void);
void pre_7st_max_demand_for_act_power_rate4(void);
void pre_7st_max_demand_reve_act_power(void);
void pre_7st_max_demand_reve_act_power_rate1(void);
void pre_7st_max_demand_reve_act_power_rate2(void);
void pre_7st_max_demand_reve_act_power_rate3(void);
void pre_7st_max_demand_reve_act_power_rate4(void);
void pre_7st_max_demand_for_react_power(void);
void pre_7st_max_demand_for_react_power_rate1(void);
void pre_7st_max_demand_for_react_power_rate2(void);
void pre_7st_max_demand_for_react_power_rate3(void);
void pre_7st_max_demand_for_react_power_rate4(void);
void pre_7st_max_demand_reve_react_power(void);
void pre_7st_max_demand_reve_react_power_rate1(void);
void pre_7st_max_demand_reve_react_power_rate2(void);
void pre_7st_max_demand_reve_react_power_rate3(void);
void pre_7st_max_demand_reve_react_power_rate4(void);
void pre_8st_max_demand_for_act_power(void);
void pre_8st_max_demand_for_act_power_rate1(void);
void pre_8st_max_demand_for_act_power_rate2(void);
void pre_8st_max_demand_for_act_power_rate3(void);
void pre_8st_max_demand_for_act_power_rate4(void);
void pre_8st_max_demand_reve_act_power(void);
void pre_8st_max_demand_reve_act_power_rate1(void);
void pre_8st_max_demand_reve_act_power_rate2(void);
void pre_8st_max_demand_reve_act_power_rate3(void);
void pre_8st_max_demand_reve_act_power_rate4(void);
void pre_8st_max_demand_for_react_power(void);
void pre_8st_max_demand_for_react_power_rate1(void);
void pre_8st_max_demand_for_react_power_rate2(void);
void pre_8st_max_demand_for_react_power_rate3(void);
void pre_8st_max_demand_for_react_power_rate4(void);
void pre_8st_max_demand_reve_react_power(void);
void pre_8st_max_demand_reve_react_power_rate1(void);
void pre_8st_max_demand_reve_react_power_rate2(void);
void pre_8st_max_demand_reve_react_power_rate3(void);
void pre_8st_max_demand_reve_react_power_rate4(void);
void pre_9st_max_demand_for_act_power(void);
void pre_9st_max_demand_for_act_power_rate1(void);
void pre_9st_max_demand_for_act_power_rate2(void);
void pre_9st_max_demand_for_act_power_rate3(void);
void pre_9st_max_demand_for_act_power_rate4(void);
void pre_9st_max_demand_reve_act_power(void);
void pre_9st_max_demand_reve_act_power_rate1(void);
void pre_9st_max_demand_reve_act_power_rate2(void);
void pre_9st_max_demand_reve_act_power_rate3(void);
void pre_9st_max_demand_reve_act_power_rate4(void);
void pre_9st_max_demand_for_react_power(void);
void pre_9st_max_demand_for_react_power_rate1(void);
void pre_9st_max_demand_for_react_power_rate2(void);
void pre_9st_max_demand_for_react_power_rate3(void);
void pre_9st_max_demand_for_react_power_rate4(void);
void pre_9st_max_demand_reve_react_power(void);
void pre_9st_max_demand_reve_react_power_rate1(void);
void pre_9st_max_demand_reve_react_power_rate2(void);
void pre_9st_max_demand_reve_react_power_rate3(void);
void pre_9st_max_demand_reve_react_power_rate4(void);
void pre_10st_max_demand_for_act_power(void);
void pre_10st_max_demand_for_act_power_rate1(void);
void pre_10st_max_demand_for_act_power_rate2(void);
void pre_10st_max_demand_for_act_power_rate3(void);
void pre_10st_max_demand_for_act_power_rate4(void);
void pre_10st_max_demand_reve_act_power(void);
void pre_10st_max_demand_reve_act_power_rate1(void);
void pre_10st_max_demand_reve_act_power_rate2(void);
void pre_10st_max_demand_reve_act_power_rate3(void);
void pre_10st_max_demand_reve_act_power_rate4(void);
void pre_10st_max_demand_for_react_power(void);
void pre_10st_max_demand_for_react_power_rate1(void);
void pre_10st_max_demand_for_react_power_rate2(void);
void pre_10st_max_demand_for_react_power_rate3(void);
void pre_10st_max_demand_for_react_power_rate4(void);
void pre_10st_max_demand_reve_react_power(void);
void pre_10st_max_demand_reve_react_power_rate1(void);
void pre_10st_max_demand_reve_react_power_rate2(void);
void pre_10st_max_demand_reve_react_power_rate3(void);
void pre_10st_max_demand_reve_react_power_rate4(void);
void pre_11st_max_demand_for_act_power(void);
void pre_11st_max_demand_for_act_power_rate1(void);
void pre_11st_max_demand_for_act_power_rate2(void);
void pre_11st_max_demand_for_act_power_rate3(void);
void pre_11st_max_demand_for_act_power_rate4(void);
void pre_11st_max_demand_reve_act_power(void);
void pre_11st_max_demand_reve_act_power_rate1(void);
void pre_11st_max_demand_reve_act_power_rate2(void);
void pre_11st_max_demand_reve_act_power_rate3(void);
void pre_11st_max_demand_reve_act_power_rate4(void);
void pre_11st_max_demand_for_react_power(void);
void pre_11st_max_demand_for_react_power_rate1(void);
void pre_11st_max_demand_for_react_power_rate2(void);
void pre_11st_max_demand_for_react_power_rate3(void);
void pre_11st_max_demand_for_react_power_rate4(void);
void pre_11st_max_demand_reve_react_power(void);
void pre_11st_max_demand_reve_react_power_rate1(void);
void pre_11st_max_demand_reve_react_power_rate2(void);
void pre_11st_max_demand_reve_react_power_rate3(void);
void pre_11st_max_demand_reve_react_power_rate4(void);
void pre_12st_max_demand_for_act_power(void);
void pre_12st_max_demand_for_act_power_rate1(void);
void pre_12st_max_demand_for_act_power_rate2(void);
void pre_12st_max_demand_for_act_power_rate3(void);
void pre_12st_max_demand_for_act_power_rate4(void);
void pre_12st_max_demand_reve_act_power(void);
void pre_12st_max_demand_reve_act_power_rate1(void);
void pre_12st_max_demand_reve_act_power_rate2(void);
void pre_12st_max_demand_reve_act_power_rate3(void);
void pre_12st_max_demand_reve_act_power_rate4(void);
void pre_12st_max_demand_for_react_power(void);
void pre_12st_max_demand_for_react_power_rate1(void);
void pre_12st_max_demand_for_react_power_rate2(void);
void pre_12st_max_demand_for_react_power_rate3(void);
void pre_12st_max_demand_for_react_power_rate4(void);
void pre_12st_max_demand_reve_react_power(void);
void pre_12st_max_demand_reve_react_power_rate1(void);
void pre_12st_max_demand_reve_react_power_rate2(void);
void pre_12st_max_demand_reve_react_power_rate3(void);
void pre_12st_max_demand_reve_react_power_rate4(void);

void max_demand_data_update(uint8_t forword_phase,  float_t  active_power, float_t reactive_power);
void md_reset(void);
void max_demand_screen_data_obtain(void);

#endif

