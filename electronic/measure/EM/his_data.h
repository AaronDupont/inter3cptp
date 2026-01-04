#ifndef __HIS_DATA_H_
#define __HIS_DATA_H_

#include "v_stdio.h"
#include "max_demand.h"

// 电能方向枚举
typedef enum{
	FORWORD = 0,
	REVERSE

} ENERGY_DIRECTION ;


// 电能类型枚举
typedef enum{
	ACTIVE = 0,
	REACTIVE
} ENERGY_TYPE ;






// 历史数据存储的单月计量数据累计
typedef struct
{
	uint32_t his_data_time; 			// loadprofile结束的瞬时时间 事件戳
	uint8_t meter_num[16];				// 表号
	uint32_t bat_capacity; 				// 电池容量
		
	uint32_t for_act_energy_r1; 		// 正向有功电能r1
	uint32_t for_act_energy_r2; 		// 正向有功电能r2
	uint32_t for_act_energy_r3; 		// 正向有功电能r3
	uint32_t for_act_energy_r4; 		// 正向有功电能r4
	uint32_t for_act_energy_r5; 		// 正向有功电能r5
	uint32_t for_act_energy_r6; 		// 正向有功电能r6
	uint32_t for_act_energy_r7; 		// 正向有功电能r7
	uint32_t for_act_energy_r8; 		// 正向有功电能r8
	uint32_t for_act_energy; 			// 正向有功总电能累计
		
	uint32_t reve_act_energy_r1; 		// 反向有功电能r1
	uint32_t reve_act_energy_r2; 		// 反向有功电能r2
	uint32_t reve_act_energy_r3; 		// 反向有功电能r3
	uint32_t reve_act_energy_r4; 		// 反向有功电能r4
	uint32_t reve_act_energy_r5; 		// 反向有功电能r5
	uint32_t reve_act_energy_r6; 		// 反向有功电能r6
	uint32_t reve_act_energy_r7; 		// 反向有功电能r7
	uint32_t reve_act_energy_r8; 		// 反向有功电能r8	
	uint32_t reve_act_energy; 			// 反向有功总电能累计
	uint32_t act_energy_all;			// 有功总功(正向+反向)
		
	uint32_t for_react_energy_r1;		// 正向无功电能r1
	uint32_t for_react_energy_r2;   	// 正向无功电能r2
	uint32_t for_react_energy_r3;   	// 正向无功电能r3
	uint32_t for_react_energy_r4;		// 正向无功电能r4
	uint32_t for_react_energy_r5;		// 正向无功电能r5
	uint32_t for_react_energy_r6;   	// 正向无功电能r6
	uint32_t for_react_energy_r7;   	// 正向无功电能r7
	uint32_t for_react_energy_r8;		// 正向无功电能r8
	uint32_t for_react_energy_all;  	// 正向无功总电能累计
										
	uint32_t reve_react_energy_r1;  	// 反向无功电能r1
	uint32_t reve_react_energy_r2;  	// 反向无功电能r2
	uint32_t reve_react_energy_r3;  	// 反向无功电能r3
	uint32_t reve_react_energy_r4;		// 反向无功电能r4
	uint32_t reve_react_energy_r5;  	// 反向无功电能r5
	uint32_t reve_react_energy_r6;  	// 反向无功电能r6
	uint32_t reve_react_energy_r7;  	// 反向无功电能r7
	uint32_t reve_react_energy_r8;		// 反向无功电能r8	
	uint32_t reve_react_energy_all;		// 反向无功总电能累计
		
	uint32_t for_react_energy_QI;		// 无功正向第一象限电能
	uint32_t for_react_energy_QII;		// 无功正向第二象限电能
	uint32_t reve_react_energy_QIII;	// 无功反向第三象限电能
	uint32_t reve_react_energy_QIV;		// 无功反向第四象限电能
	

}Monthly_FLASH_DATA_T ;



typedef struct{
	uint32_t 	meter_off_event_nums;
	uint32_t  tamper_incident_event_nums;
	uint32_t ui_CRC ; // 校验码
	
} Monthly_event_num_t; 



typedef struct{
	uint32_t his_data_num; // 历史数据数量
	uint32_t his_data_flash_index; // 历史数据数量存储索引位置
	uint32_t his_data_current;		// 上月的历史数据索引
	uint32_t ui_CRC ; // 校验码
} His_em_data_num_index_t; 


// 计量设计到时间相关参数设置数据
typedef struct{
		uint8_t md_interval_minute; // 最大需量查询间隔(分钟)
		
	
		uint32_t ui_CRC ; // 校验码
} Em_period_para_t;



/***************************** 变量定义  ************************************/
extern Monthly_FLASH_DATA_T monthly_flash_hisdata;
extern Em_period_para_t em_period_data; 
extern His_em_data_num_index_t em_his_data_num_index;
extern Monthly_event_num_t his_event_num_data;


/********************************** 函数定义 *******************************************/
void flash_his_data_save(void);
void his_data_save_time_judge(void);
void month_trip_event_num_add_save(void);
void month_abuse_event_num_add_save(void);
void get_recent_pre123month_hisdata(void);

void get_hisdata_by_offset(uint8_t offset , Monthly_FLASH_DATA_T * his_data);

void flash_loadprofile_hisdata_numindex_reset(void);
void query_his_data(Monthly_FLASH_DATA_T* his_data, uint8_t his_num);

void flash_loadprofile_hisdata_reset(void);
#endif
