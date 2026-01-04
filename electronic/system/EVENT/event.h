#ifndef __EVENT_H_
#define __EVENT_H_

#include "v_stdio.h"


#define EVENT_NUM_MAX		50
#define EVENT_DATA_SIZE		sizeof(Event_data_t)
#define EVENT_INDEX_SIZE	sizeof(Meter_event_T)	// 单条事件大小


typedef struct
{
	uint32_t event_ts;		// 时间戳
	uint32_t event_code;
	uint32_t volt_L1;
	uint32_t volt_L2;
	uint32_t volt_L3;
	uint32_t current_L1;
	uint32_t current_L2;
	uint32_t current_L3;
} Event_data_t;


// e2中存储事件个数和索引位置的结构体
typedef struct
{
	uint8_t event_num;		// 事件个数
	uint8_t event_index;	// 事件存储索引
}Meter_event_T;

typedef struct
{
	/******************** 事件日志  ************************/
	Meter_event_T meter_up_open_cover;				// 上盖开盖事件
	Meter_event_T meter_up_close_cover;				// 上盖关盖事件
	Meter_event_T meter_terminal_open_cover;		// 终端盖开盖事件
	Meter_event_T meter_terminal_close_cover;		// 终端盖关盖事件
	Meter_event_T meter_communicate_open_cover;		// 通讯盖开盖事件
	Meter_event_T meter_communicate_close_cover;	// 通讯盖关盖事件
	Meter_event_T meter_power_up;					// 上电事件
	Meter_event_T meter_power_down;					// 掉电事件
	Meter_event_T meter_bat_low;					// 电池低电压事件
	Meter_event_T meter_magnetic;					// 磁检测事件
	Meter_event_T meter_bypass;						// 旁路事件
	Meter_event_T meter_ic;							// IC刷卡事件
	Meter_event_T meter_alarm;						// 告警事件
	Meter_event_T meter_over_power;					// 过载事件
	Meter_event_T meter_over_current;				// 过流事件
	Meter_event_T meter_over_volt;					// 过压事件
	Meter_event_T meter_low_volt;					// 低压事件
	Meter_event_T meter_reverse;					// 电流反向事件
	Meter_event_T meter_missphase;					// 缺相事件
	Meter_event_T meter_errphase;					// 错误相位连接事件
	Meter_event_T meter_hightemp;					// 高温事件
	Meter_event_T meter_lowtemp;					// 低温事件
	Meter_event_T meter_neutralerr;					// 掉零线事件

	uint32_t ui_CRC; // 存储校验值
	
} e2_event_num_index_t; 


typedef struct
{
	union
	{
		uint16_t logtype;
		struct
		{
			uint16_t mcover_open : 1;	// 上盖开盖
			uint16_t mcover_close : 1;	// 上盖关盖
			uint16_t tcover_open : 1;	// 终端盖开盖
			uint16_t tcover_close : 1;	// 终端盖关盖
			uint16_t ccover_open : 1;	// 通讯盖开盖
			uint16_t ccover_close : 1;	// 通讯盖关盖
			uint16_t power_down : 1;	// 掉电
		}type_T;
	
	}log_register_T;
	
	uint32_t mcover_open[10];
	uint8_t mcover_open_num;
	uint8_t mcover_open_index;
	uint8_t mcover_open_read_index;
	
	uint32_t mcover_close[10];
	uint8_t mcover_close_num;
	uint8_t mcover_close_index;
	uint8_t mcover_close_read_index;
	
	uint32_t tcover_open[10];
	uint8_t tcover_open_num;
	uint8_t tcover_open_index;
	uint8_t tcover_open_read_index;
	
	uint32_t tcover_close[10];
	uint8_t tcover_close_num;
	uint8_t tcover_close_index;
	uint8_t tcover_close_read_index;
	
	uint32_t ccover_open[10];
	uint8_t ccover_open_num;
	uint8_t ccover_open_index;
	uint8_t ccover_open_read_index;
	
	uint32_t ccover_close[10];
	uint8_t ccover_close_num;
	uint8_t ccover_close_index;
	uint8_t ccover_close_read_index;
	

	uint32_t power_down[10];
	uint8_t power_down_num;
	uint8_t power_down_index;
	uint8_t power_down_read_index;	
	
}event_record_T;







/*************************** 变量定义 *******************************/
extern e2_event_num_index_t event_num_index;
extern event_record_T event_record;

/*******************************修改*******************************/
// 把事件索引存储到flash中
void flash_event_num_index_stroage(void);
// 保存1条上盖开盖事件
void flash_up_cover_open_event_save(Event_data_t * event_data_ptr);
// 保存1条上盖关盖事件
void flash_up_cover_close_event_save(Event_data_t * event_data_ptr);
// 保存1条终端盖开盖事件
void flash_terminal_cover_open_event_save(Event_data_t * event_data_ptr);
// 保存1条终端盖关盖事件
void flash_terminal_cover_close_event_save(Event_data_t * event_data_ptr);
// 保存1条通信模块盖开盖事件
void flash_communicate_cover_open_event_save(Event_data_t * event_data_ptr);
// 保存1条通信模块盖关盖事件
void flash_communicate_cover_close_event_save(Event_data_t * event_data_ptr);
// 保存1条上电事件
void flash_power_up_event_save(Event_data_t * event_data_ptr);
// 保存1条掉电事件
void flash_power_down_event_save(Event_data_t * event_data_ptr);
// 保存1条欠压事件
void flash_bat_low_event_save(Event_data_t * event_data_ptr);
// 保存1条磁检测事件
void flash_magnetic_event_save(Event_data_t * event_data_ptr);
// 保存1条旁路事件
void flash_bypass_event_save(Event_data_t * event_data_ptr);
// 保存1条IC刷卡事件
void flash_ic_event_save(Event_data_t * event_data_ptr);
// 保存1条过载事件
void flash_overpower_event_save(Event_data_t * event_data_ptr);
// 保存1条过流事件
void flash_overcurrent_event_save(Event_data_t * event_data_ptr);
// 保存1条过压事件
void flash_overvolt_event_save(Event_data_t * event_data_ptr);
// 保存1条欠压事件
void flash_lowvolt_event_save(Event_data_t * event_data_ptr);
// 保存1条反向电流事件
void flash_reverse_event_save(Event_data_t * event_data_ptr);
// 保存1条缺相事件
void flash_missphase_event_save(Event_data_t * event_data_ptr);
// 保存1条相位错误连接事件
void flash_errphase_event_save(Event_data_t * event_data_ptr);
// 保存1条高温事件
void flash_hightemp_event_save(Event_data_t * event_data_ptr);
// 保存1条低温事件
void flash_lowtemp_event_save(Event_data_t * event_data_ptr);
// 保存1条掉零线事件
void flash_neutralerr_event_save(Event_data_t * event_data_ptr);
// 读取指定地址的1条数据
void  read_1_event_from_flashaddr(uint32_t start_addr, Event_data_t * dest_data);


uint32_t event_log_get_cache(uint32_t loadpf_code_op_rt, Event_data_t* event);
void cache_event_storage(void);


void flash_event_reset(void);


#endif


