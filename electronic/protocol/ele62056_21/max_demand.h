#ifndef __MAX_DEMAND_H
#define __MAX_DEMAND_H
#include "v_stdio.h"
#include "datalayer.h"
#include "date.h"
#include "his_data.h"


/*****************************************************************************
** \brief	最大保存数据指令执行枚举
*****************************************************************************/

typedef enum 
{
    /**************************  最大需量相关   *******************************/
	MAXIMUM_FORWORD_ACTIVE_POWER = 0,	// 正向有功 all & 4 rate 最大需量
	MAXIMUM_REVERSE_ACTIVE_POWER,		// 反向有功 all & 4 rate 最大需量
	MAXIMUM_FORWORD_REACTIVE_POWER,		// 正向无功 all & 4 rate 最大需量
	MAXIMUM_REVERSE_REACTIVE_POWER,		// 反向无功 all & 4 rate 最大需量
														
																	
} EEPROM_PROTOCOL_DATA_T;



// 组需量数据包时, 根据此选项选择对应需量类型
typedef enum 
{
	MAX_DEMAND_TYPE_ALL = 0,
	MAX_DEMAND_TYPE_RATE1,
	MAX_DEMAND_TYPE_RATE2,
	MAX_DEMAND_TYPE_RATE3,
	MAX_DEMAND_TYPE_RATE4,
	MAX_DEMAND_TYPE_RATE5,
} MAX_DEMAND_TYPE;





typedef struct 
{
	float_t total_energy;	// 总功
	float_t energy_r1;		// 费率1 总功
	float_t energy_r2;		// 费率2 总功
	float_t energy_r3;		// 费率3 总功
	float_t energy_r4;		// 费率4 总功
	float_t energy_r5;		// 费率5 总功	
} energy_total_4rate_data_t	;


//extern Demand_ALL_AND_5RATE_T apparent_power_md_data;







/***************修改***************/
// 需量正反向枚举
typedef enum
{
	Demand_Forward = 0,
	Demand_Reverse,
}Demand_Direction_T;

// 最大需量的更新状态
typedef struct
{
	union
	{
		uint8_t Demand_Status;
		struct
		{
			uint8_t demand_act : 1;
			uint8_t demand_act_reve : 1;	
			uint8_t demand_react : 1;
			uint8_t demand_react_reve : 1;
			uint8_t reserved : 4;
		}Demand_Status_Register_T;
	}Register_T;
}Demand_Status_T;


// 正反向最大需量数据
typedef struct
{
	uint32_t forpower;
	uint32_t revepower;
}Demand_TYPE_T;

// 保存总的和各个费率 需量的通用结构体
typedef struct
{
	Demand_TYPE_T	power_data;
	Demand_TYPE_T	power_data_r1;
	Demand_TYPE_T	power_data_r2;
	Demand_TYPE_T	power_data_r3;
	Demand_TYPE_T	power_data_r4;
	Demand_TYPE_T	power_data_r5;
	Demand_TYPE_T	power_data_r6;
	Demand_TYPE_T	power_data_r7;
	Demand_TYPE_T	power_data_r8;
	
	
}Demand_data_T;


// DLMS最大需量的读取数据基本结构体
typedef struct 
{
	int32_t power; 					// 最大需量
	gxtime startTimeCurrent; 		// 起始时间
	gxtime captureTime; 		 	// 捕获时间
}Demand_register_T; 


// 保存总的和各个费率 功率的通用结构体
typedef struct 
{
	Demand_register_T	power_data;
	Demand_register_T	power_data_r1;
	Demand_register_T	power_data_r2;
	Demand_register_T	power_data_r3;
	Demand_register_T	power_data_r4;
	Demand_register_T	power_data_r5;
	Demand_register_T	power_data_r6;
	Demand_register_T	power_data_r7;
	Demand_register_T	power_data_r8;
}Demand_ALL_AND_RATE_T;

// 有功、无功最大需量数据结构体
typedef struct
{
	Demand_ALL_AND_RATE_T active_for;		// 正向有功
	Demand_ALL_AND_RATE_T active_reve;		// 反向有功
	Demand_ALL_AND_RATE_T reactive_for;		// 正向无功
	Demand_ALL_AND_RATE_T reactive_reve;	// 反向无功
}demand_record_T;

typedef struct
{
	uint32_t his_data_num; // 历史数据数量
	uint32_t his_data_flash_index; // 历史数据数量存储索引位置
	uint32_t his_data_current;		// 上月的历史数据索引
}his_demand_num_index_T;



extern his_demand_num_index_T his_demand_num_index;
extern Demand_data_T max_demand_active;
extern Demand_data_T max_demand_reactive;
extern demand_record_T demand_record;
void query_his_demanddata(demand_record_T* his_data, uint8_t his_num);
Demand_Status_T max_demand_data_update(void);
void max_demand_data_record(void);
void monthly_maxdemand_reset(void);



#endif

