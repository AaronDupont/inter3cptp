#ifndef __ele62056_21_H
#define __ele62056_21_H
#include "v_stdio.h"
#include "usart.h"
#include "debug.h"
/*****************************************************************************
** \brief	电表协议组成数据
*****************************************************************************/

extern uint32_t billing_configure_size;
//extern int interval_date_item;
extern uint8_t first_scroll_flag; //第一屏滚动屏幕设置标志
extern uint8_t first_manual_flag; //第二屏非滚动屏幕设置标志

extern int load_profile_remain_items;



// 定义存储十进制数的数组
extern	int Dec_Obs[7];
extern	int Dec_Obs_End[1];


extern uint8_t scroll_screen_add_flag;
extern uint8_t	scroll_screen_add_count;

extern uint8_t standard_event_reset_flag;
extern uint8_t standard_event_count;
extern uint8_t fraud_event_reset_flag;
extern uint8_t fraud_event_count;
extern uint8_t power_quality_event_reset_flag;
extern uint8_t power_quality_event_count;
extern uint8_t clear_event_record_flag;
extern uint8_t clear_event_record_count;


extern uint8_t md_reset_flag;
extern uint8_t md_reset_count;


#define Number_of_MAX_cycles 10

#define at_log_printf5(...)                  log_print5(log_status.level,__VA_ARGS__)
#define DLMS62056_USART_REC_LEN                                  200          //定义最大接收字节数 200

#define START_BYTE1 0xFF
#define START_BYTE2 0x82
#define FIXED_DATA_LENGTH 20
#define START_VARIABLE_DATA 0x28
#define END_BYTE3 0xA9
#define END_BYTE2 0x03
#define END_BYTE1 0x84

#define TIMEOUT_COUNT 6000 // 设置超时计数阈值


extern uint32_t timeout_counter;


typedef enum
{
	DLMS62056_PROCESS_NULL = 0,
	DLMS62056_LINK_OK,
} DLMS62056_process_t;



typedef enum
{
	   DLMS62056_demand_NULL = 0,
	   DLMS62056_demand_next,
	
} DLMS62056_demand_register_t;




typedef enum
{
	LINK_STA0 = 0,
	LINK_STA1,
} LINK_STA_t;



typedef struct
{
	uint8_t len;
	uint8_t end;
  uint8_t buf[uart_recvbuf_max];
}DLMS62056_rx_t;

extern DLMS62056_rx_t DLMS62056_rx;




typedef struct
{
	uint8_t program_mode;  //编程模式
	uint8_t header;    //帧头1
	uint8_t password_rank[2]; // 密码等级
	uint8_t data_len; // 数据长度
	uint8_t control_code[18];
	uint8_t read[2]; //读
	uint8_t data[20]; // 数据内容
	uint8_t end[2];//结束
	uint8_t len;//flash结尾A9位置长度
	uint8_t loadprofile_item_data[10];
	uint8_t loadprofile_date_data[48];

} DLMS62056_data_read_t;

extern DLMS62056_data_read_t DLMS62056_data_read;

extern uint8_t DLMS62056_data_rxflag;



typedef struct
{
	uint8_t header;
	
	uint8_t write[2]; //功能码
	uint8_t bracket; //括号
	uint8_t control_code[18]; //功能码

	uint8_t data[80]; // 数据内容
	uint8_t end;

} DLMS62056_data_write_t;


typedef struct
{
	uint8_t password[8]; // 密码

} password_write_t;

extern password_write_t password_write;

typedef struct
{
    int coding[7];                 // 功能码
    void (*read_store_function)(void);      // 函数
} read_store_fun_t;

extern read_store_fun_t read_function_map;





typedef struct
{
    int coding[7];                 // 功能码
    void (*read_store_function)(void);      // 函数
} dlms62056_bcs_read_fun_t;


// 定义宏来简化数组元素的输入
#define READ_FUNCTION_MAP_ITEM(c1, c2, c3, c4, c5, c6, c7, func) \
    {{c1, c2, c3, c4, c5, c6, c7}, func}

// 定义宏来初始化数组
#define single_read_fun_map \
    READ_FUNCTION_MAP_ITEM(1,0,0,96,1,0,255, meter_serial_number), \
    READ_FUNCTION_MAP_ITEM(1,1,0,0,2,0,255, firmware_version), \
    READ_FUNCTION_MAP_ITEM(1,0,0,96,14,0,255, currently_active_tarriff), \
    READ_FUNCTION_MAP_ITEM(1,1,0,0,9,1,255, local_time), \
    READ_FUNCTION_MAP_ITEM(1,1,0,0,9,2,255, local_date), \
    READ_FUNCTION_MAP_ITEM(1,0,0,96,15,40,255, terminal_cover_open_number), \
    READ_FUNCTION_MAP_ITEM(1,0,0,96,15,42,255, magnetic_field_detected), \
    READ_FUNCTION_MAP_ITEM(1,0,0,96,15,44,255, meter_cover_open_number), \
    READ_FUNCTION_MAP_ITEM(1,0,0,96,54,46,255, first_terminal_cover_open), \
		READ_FUNCTION_MAP_ITEM(1,0,0,96,54,47,255, first_top_cover_open), \
		READ_FUNCTION_MAP_ITEM(1,0,0,96,51,7,255, event_prefix), \
    READ_FUNCTION_MAP_ITEM(1,1,0,0,1,2,255, end_of_billing_read), \
		READ_FUNCTION_MAP_ITEM(8,0,0,1,0,0,255, clock_read), \
		READ_FUNCTION_MAP_ITEM(19,0,0,20,0,0,255, password_setup_read)



#define double_nominal_parameters_map \
    READ_FUNCTION_MAP_ITEM(3,1,0,0,6,0,255, nominal_voltage), \
    READ_FUNCTION_MAP_ITEM(3,1,0,0,6,1,255, nominal_current), \
    READ_FUNCTION_MAP_ITEM(3,1,0,0,6,2,255, meter_frequency), \
    READ_FUNCTION_MAP_ITEM(3,1,0,0,6,3,255, max_current), \
    READ_FUNCTION_MAP_ITEM(3,1,0,0,3,0,255, meter_constant_active), \
    READ_FUNCTION_MAP_ITEM(3,1,0,0,3,1,255, meter_constant_reactive)




#define double_variable_parameters_map \
    READ_FUNCTION_MAP_ITEM(3,1,0,32,7,0,255, voltage_L1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,52,7,0,255, voltage_L1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,72,7,0,255, voltage_L3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,31,7,0,255, current_L1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,51,7,0,255, current_L2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,71,7,0,255, current_L3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,7,0,255, total_active_power), \
		READ_FUNCTION_MAP_ITEM(3,1,0,35,7,0,255, active_power_L1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,55,7,0,255, active_power_L2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,75,7,0,255, active_power_L3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,14,7,0,255, frequency), \
		READ_FUNCTION_MAP_ITEM(3,1,0,13,7,0,255, power_factor), \
		READ_FUNCTION_MAP_ITEM(3,1,0,33,7,0,255, power_factor_L1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,53,7,0,255, power_factor_L2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,73,7,0,255, power_factor_L3), \
		READ_FUNCTION_MAP_ITEM(3,0,0,96,6,3,255, battery_volt), \
		READ_FUNCTION_MAP_ITEM(3,1,0,81,7,40,255, Angle_L1_L1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,81,7,51,255, Angle_L2_L2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,81,7,62,255, Angle_L3_L3)




// 正向反向 有功无功 最大功率需量 的 all 和 费率1234 的查询映射
#define double_max_demand_map \
    READ_FUNCTION_MAP_ITEM(4,1,0,1,6,0,255, max_demand_for_act_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,1,255, max_demand_for_act_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,2,255, max_demand_for_act_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,3,255, max_demand_for_act_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,4,255, max_demand_for_act_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,0,255, max_demand_reve_act_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,1,255, max_demand_reve_act_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,2,255, max_demand_reve_act_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,3,255, max_demand_reve_act_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,4,255, max_demand_reve_act_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,0,255, max_demand_for_react_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,1,255, max_demand_for_react_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,2,255, max_demand_for_react_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,3,255, max_demand_for_react_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,4,255, max_demand_for_react_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,0,255, max_demand_reve_react_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,1,255, max_demand_reve_react_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,2,255, max_demand_reve_react_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,3,255, max_demand_reve_react_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,4,255, max_demand_reve_react_power_rate4)




// 前1 -4 月 正向反向 有功无功 最大功率需量 的 all 和 费率1234 的查询映射
#define double_history_max_demand101_104_map \
    READ_FUNCTION_MAP_ITEM(4,1,0,1,6,0,101, pre_1st_max_demand_for_act_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,1,101, pre_1st_max_demand_for_act_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,2,101, pre_1st_max_demand_for_act_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,3,101, pre_1st_max_demand_for_act_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,4,101, pre_1st_max_demand_for_act_power_rate4), \
    READ_FUNCTION_MAP_ITEM(4,1,0,2,6,0,101, pre_1st_max_demand_reve_act_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,1,101, pre_1st_max_demand_reve_act_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,2,101, pre_1st_max_demand_reve_act_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,3,101, pre_1st_max_demand_reve_act_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,4,101, pre_1st_max_demand_reve_act_power_rate4), \
    READ_FUNCTION_MAP_ITEM(4,1,0,3,6,0,101, pre_1st_max_demand_for_react_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,1,101, pre_1st_max_demand_for_react_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,2,101, pre_1st_max_demand_for_react_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,3,101, pre_1st_max_demand_for_react_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,4,101, pre_1st_max_demand_for_react_power_rate4), \
    READ_FUNCTION_MAP_ITEM(4,1,0,4,6,0,101, pre_1st_max_demand_reve_react_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,1,101, pre_1st_max_demand_reve_react_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,2,101, pre_1st_max_demand_reve_react_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,3,101, pre_1st_max_demand_reve_react_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,4,101, pre_1st_max_demand_reve_react_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,0,102, pre_2st_max_demand_for_act_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,1,102, pre_2st_max_demand_for_act_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,2,102, pre_2st_max_demand_for_act_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,3,102, pre_2st_max_demand_for_act_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,4,102, pre_2st_max_demand_for_act_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,0,102, pre_2st_max_demand_reve_act_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,1,102, pre_2st_max_demand_reve_act_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,2,102, pre_2st_max_demand_reve_act_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,3,102, pre_2st_max_demand_reve_act_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,4,102, pre_2st_max_demand_reve_act_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,0,102, pre_2st_max_demand_for_react_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,1,102, pre_2st_max_demand_for_react_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,2,102, pre_2st_max_demand_for_react_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,3,102, pre_2st_max_demand_for_react_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,4,102, pre_2st_max_demand_for_react_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,0,102, pre_2st_max_demand_reve_react_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,1,102, pre_2st_max_demand_reve_react_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,2,102, pre_2st_max_demand_reve_react_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,3,102, pre_2st_max_demand_reve_react_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,4,102, pre_2st_max_demand_reve_react_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,0,103, pre_3st_max_demand_for_act_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,1,103, pre_3st_max_demand_for_act_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,2,103, pre_3st_max_demand_for_act_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,3,103, pre_3st_max_demand_for_act_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,4,103, pre_3st_max_demand_for_act_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,0,103, pre_3st_max_demand_reve_act_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,1,103, pre_3st_max_demand_reve_act_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,2,103, pre_3st_max_demand_reve_act_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,3,103, pre_3st_max_demand_reve_act_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,4,103, pre_3st_max_demand_reve_act_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,0,103, pre_3st_max_demand_for_react_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,1,103, pre_3st_max_demand_for_react_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,2,103, pre_3st_max_demand_for_react_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,3,103, pre_3st_max_demand_for_react_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,4,103, pre_3st_max_demand_for_react_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,0,103, pre_3st_max_demand_reve_react_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,1,103, pre_3st_max_demand_reve_react_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,2,103, pre_3st_max_demand_reve_react_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,3,103, pre_3st_max_demand_reve_react_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,4,103, pre_3st_max_demand_reve_react_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,0,104, pre_4st_max_demand_for_act_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,1,104, pre_4st_max_demand_for_act_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,2,104, pre_4st_max_demand_for_act_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,3,104, pre_4st_max_demand_for_act_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,4,104, pre_4st_max_demand_for_act_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,0,104, pre_4st_max_demand_reve_act_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,1,104, pre_4st_max_demand_reve_act_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,2,104, pre_4st_max_demand_reve_act_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,3,104, pre_4st_max_demand_reve_act_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,4,104, pre_4st_max_demand_reve_act_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,0,104, pre_4st_max_demand_for_react_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,1,104, pre_4st_max_demand_for_react_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,2,104, pre_4st_max_demand_for_react_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,3,104, pre_4st_max_demand_for_react_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,4,104, pre_4st_max_demand_for_react_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,0,104, pre_4st_max_demand_reve_react_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,1,104, pre_4st_max_demand_reve_react_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,2,104, pre_4st_max_demand_reve_react_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,3,104, pre_4st_max_demand_reve_react_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,4,104, pre_4st_max_demand_reve_react_power_rate4)
		
	

#define double_history_max_demand105_108_map \
    READ_FUNCTION_MAP_ITEM(4,1,0,1,6,0,105, pre_5st_max_demand_for_act_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,1,105, pre_5st_max_demand_for_act_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,2,105, pre_5st_max_demand_for_act_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,3,105, pre_5st_max_demand_for_act_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,4,105, pre_5st_max_demand_for_act_power_rate4), \
    READ_FUNCTION_MAP_ITEM(4,1,0,2,6,0,105, pre_5st_max_demand_reve_act_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,1,105, pre_5st_max_demand_reve_act_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,2,105, pre_5st_max_demand_reve_act_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,3,105, pre_5st_max_demand_reve_act_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,4,105, pre_5st_max_demand_reve_act_power_rate4), \
    READ_FUNCTION_MAP_ITEM(4,1,0,3,6,0,105, pre_5st_max_demand_for_react_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,1,105, pre_5st_max_demand_for_react_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,2,105, pre_5st_max_demand_for_react_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,3,105, pre_5st_max_demand_for_react_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,4,105, pre_5st_max_demand_for_react_power_rate4), \
    READ_FUNCTION_MAP_ITEM(4,1,0,4,6,0,105, pre_5st_max_demand_reve_react_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,1,105, pre_5st_max_demand_reve_react_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,2,105, pre_5st_max_demand_reve_react_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,3,105, pre_5st_max_demand_reve_react_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,4,105, pre_5st_max_demand_reve_react_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,0,106, pre_6st_max_demand_for_act_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,1,106, pre_6st_max_demand_for_act_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,2,106, pre_6st_max_demand_for_act_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,3,106, pre_6st_max_demand_for_act_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,4,106, pre_6st_max_demand_for_act_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,0,106, pre_6st_max_demand_reve_act_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,1,106, pre_6st_max_demand_reve_act_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,2,106, pre_6st_max_demand_reve_act_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,3,106, pre_6st_max_demand_reve_act_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,4,106, pre_6st_max_demand_reve_act_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,0,106, pre_6st_max_demand_for_react_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,1,106, pre_6st_max_demand_for_react_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,2,106, pre_6st_max_demand_for_react_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,3,106, pre_6st_max_demand_for_react_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,4,106, pre_6st_max_demand_for_react_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,0,106, pre_6st_max_demand_reve_react_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,1,106, pre_6st_max_demand_reve_react_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,2,106, pre_6st_max_demand_reve_react_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,3,106, pre_6st_max_demand_reve_react_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,4,106, pre_6st_max_demand_reve_react_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,0,107, pre_7st_max_demand_for_act_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,1,107, pre_7st_max_demand_for_act_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,2,107, pre_7st_max_demand_for_act_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,3,107, pre_7st_max_demand_for_act_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,4,107, pre_7st_max_demand_for_act_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,0,107, pre_7st_max_demand_reve_act_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,1,107, pre_7st_max_demand_reve_act_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,2,107, pre_7st_max_demand_reve_act_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,3,107, pre_7st_max_demand_reve_act_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,4,107, pre_7st_max_demand_reve_act_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,0,107, pre_7st_max_demand_for_react_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,1,107, pre_7st_max_demand_for_react_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,2,107, pre_7st_max_demand_for_react_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,3,107, pre_7st_max_demand_for_react_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,4,107, pre_7st_max_demand_for_react_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,0,107, pre_7st_max_demand_reve_react_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,1,107, pre_7st_max_demand_reve_react_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,2,107, pre_7st_max_demand_reve_react_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,3,107, pre_7st_max_demand_reve_react_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,4,107, pre_7st_max_demand_reve_react_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,0,108, pre_8st_max_demand_for_act_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,1,108, pre_8st_max_demand_for_act_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,2,108, pre_8st_max_demand_for_act_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,3,108, pre_8st_max_demand_for_act_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,4,108, pre_8st_max_demand_for_act_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,0,108, pre_8st_max_demand_reve_act_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,1,108, pre_8st_max_demand_reve_act_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,2,108, pre_8st_max_demand_reve_act_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,3,108, pre_8st_max_demand_reve_act_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,4,108, pre_8st_max_demand_reve_act_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,0,108, pre_8st_max_demand_for_react_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,1,108, pre_8st_max_demand_for_react_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,2,108, pre_8st_max_demand_for_react_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,3,108, pre_8st_max_demand_for_react_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,4,108, pre_8st_max_demand_for_react_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,0,108, pre_8st_max_demand_reve_react_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,1,108, pre_8st_max_demand_reve_react_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,2,108, pre_8st_max_demand_reve_react_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,3,108, pre_8st_max_demand_reve_react_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,4,108, pre_8st_max_demand_reve_react_power_rate4)



#define double_history_max_demand109_112_map \
    READ_FUNCTION_MAP_ITEM(4,1,0,1,6,0,109, pre_9st_max_demand_for_act_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,1,109, pre_9st_max_demand_for_act_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,2,109, pre_9st_max_demand_for_act_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,3,109, pre_9st_max_demand_for_act_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,4,109, pre_9st_max_demand_for_act_power_rate4), \
    READ_FUNCTION_MAP_ITEM(4,1,0,2,6,0,109, pre_9st_max_demand_reve_act_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,1,109, pre_9st_max_demand_reve_act_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,2,109, pre_9st_max_demand_reve_act_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,3,109, pre_9st_max_demand_reve_act_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,4,109, pre_9st_max_demand_reve_act_power_rate4), \
    READ_FUNCTION_MAP_ITEM(4,1,0,3,6,0,109, pre_9st_max_demand_for_react_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,1,109, pre_9st_max_demand_for_react_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,2,109, pre_9st_max_demand_for_react_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,3,109, pre_9st_max_demand_for_react_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,4,109, pre_9st_max_demand_for_react_power_rate4), \
    READ_FUNCTION_MAP_ITEM(4,1,0,4,6,0,109, pre_9st_max_demand_reve_react_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,1,109, pre_9st_max_demand_reve_react_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,2,109, pre_9st_max_demand_reve_react_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,3,109, pre_9st_max_demand_reve_react_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,4,109, pre_9st_max_demand_reve_react_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,0,110, pre_10st_max_demand_for_act_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,1,110, pre_10st_max_demand_for_act_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,2,110, pre_10st_max_demand_for_act_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,3,110, pre_10st_max_demand_for_act_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,4,110, pre_10st_max_demand_for_act_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,0,110, pre_10st_max_demand_reve_act_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,1,110, pre_10st_max_demand_reve_act_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,2,110, pre_10st_max_demand_reve_act_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,3,110, pre_10st_max_demand_reve_act_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,4,110, pre_10st_max_demand_reve_act_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,0,110, pre_10st_max_demand_for_react_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,1,110, pre_10st_max_demand_for_react_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,2,110, pre_10st_max_demand_for_react_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,3,110, pre_10st_max_demand_for_react_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,4,110, pre_10st_max_demand_for_react_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,0,110, pre_10st_max_demand_reve_react_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,1,110, pre_10st_max_demand_reve_react_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,2,110, pre_10st_max_demand_reve_react_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,3,110, pre_10st_max_demand_reve_react_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,4,110, pre_10st_max_demand_reve_react_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,0,111, pre_11st_max_demand_for_act_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,1,111, pre_11st_max_demand_for_act_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,2,111, pre_11st_max_demand_for_act_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,3,111, pre_11st_max_demand_for_act_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,4,111, pre_11st_max_demand_for_act_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,0,111, pre_11st_max_demand_reve_act_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,1,111, pre_11st_max_demand_reve_act_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,2,111, pre_11st_max_demand_reve_act_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,3,111, pre_11st_max_demand_reve_act_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,4,111, pre_11st_max_demand_reve_act_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,0,111, pre_11st_max_demand_for_react_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,1,111, pre_11st_max_demand_for_react_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,2,111, pre_11st_max_demand_for_react_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,3,111, pre_11st_max_demand_for_react_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,4,111, pre_11st_max_demand_for_react_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,0,111, pre_11st_max_demand_reve_react_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,1,111, pre_11st_max_demand_reve_react_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,2,111, pre_11st_max_demand_reve_react_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,3,111, pre_11st_max_demand_reve_react_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,4,111, pre_11st_max_demand_reve_react_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,0,112, pre_12st_max_demand_for_act_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,1,112, pre_12st_max_demand_for_act_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,2,112, pre_12st_max_demand_for_act_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,3,112, pre_12st_max_demand_for_act_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,1,6,4,112, pre_12st_max_demand_for_act_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,0,112, pre_12st_max_demand_reve_act_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,1,112, pre_12st_max_demand_reve_act_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,2,112, pre_12st_max_demand_reve_act_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,3,112, pre_12st_max_demand_reve_act_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,2,6,4,112, pre_12st_max_demand_reve_act_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,0,112, pre_12st_max_demand_for_react_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,1,112, pre_12st_max_demand_for_react_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,2,112, pre_12st_max_demand_for_react_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,3,112, pre_12st_max_demand_for_react_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,3,6,4,112, pre_12st_max_demand_for_react_power_rate4), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,0,112, pre_12st_max_demand_reve_react_power), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,1,112, pre_12st_max_demand_reve_react_power_rate1), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,2,112, pre_12st_max_demand_reve_react_power_rate2), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,3,112, pre_12st_max_demand_reve_react_power_rate3), \
		READ_FUNCTION_MAP_ITEM(4,1,0,4,6,4,112, pre_12st_max_demand_reve_react_power_rate4)
		
		
#define write_to_read_map \
		READ_FUNCTION_MAP_ITEM(5,1,0,1,4,0,255, demand_configure_read), \
		READ_FUNCTION_MAP_ITEM(20,0,0,13,0,0,255, activity_calendar_read), \
		READ_FUNCTION_MAP_ITEM(7,0,0,99,98,0,255, standard_event_log), \
		READ_FUNCTION_MAP_ITEM(7,0,0,99,98,1,255, fraud_detection_log), \
		READ_FUNCTION_MAP_ITEM(7,0,0,99,98,4,255, power_quality_log), \
		READ_FUNCTION_MAP_ITEM(7,1,0,98,1,0,255, billing_read), \
		READ_FUNCTION_MAP_ITEM(7,1,0,99,1,0,255, profile_configure_read1), \
		READ_FUNCTION_MAP_ITEM(7,1,0,99,2,0,255, profile_configure_read2), \
		READ_FUNCTION_MAP_ITEM(7,1,0,99,3,0,255, profile_configure_read3), \
		READ_FUNCTION_MAP_ITEM(7,1,0,99,4,0,255, profile_configure_read4), \
		READ_FUNCTION_MAP_ITEM(7,0,0,21,0,1,255, scrol_display_configure_read), \
		READ_FUNCTION_MAP_ITEM(7,0,0,21,0,2,255, manual_display_configure_read)
		
		
#define write_map \
		READ_FUNCTION_MAP_ITEM(1,1,0,0,1,2,255, end_of_billing_write), \
		READ_FUNCTION_MAP_ITEM(1,0,0,96,1,0,255, meter_number_write), \
		READ_FUNCTION_MAP_ITEM(5,1,0,1,4,0,255, demand_configure_write), \
		READ_FUNCTION_MAP_ITEM(8,0,0,1,0,0,255, clock_write), \
		READ_FUNCTION_MAP_ITEM(20,0,0,13,0,0,255, activity_calendar_write), \
		READ_FUNCTION_MAP_ITEM(7,1,0,98,1,0,255, billing_configure_write), \
		READ_FUNCTION_MAP_ITEM(7,1,0,99,1,0,255, load_profile_write1), \
		READ_FUNCTION_MAP_ITEM(7,1,0,99,2,0,255, load_profile_write2), \
		READ_FUNCTION_MAP_ITEM(7,1,0,99,3,0,255, load_profile_write3), \
		READ_FUNCTION_MAP_ITEM(7,1,0,99,4,0,255, load_profile_write4), \
		READ_FUNCTION_MAP_ITEM(7,0,0,21,0,1,255, scroll_dispaly_configure_write), \
		READ_FUNCTION_MAP_ITEM(7,0,0,21,0,2,255, manual_dispaly_configure_write),\
		READ_FUNCTION_MAP_ITEM(9,0,0,10,2,0,255, md_reset_write),\
		READ_FUNCTION_MAP_ITEM(9,0,0,10,4,0,255, event_reset_write),\
		READ_FUNCTION_MAP_ITEM(9,0,0,10,7,0,255, alarm_reset_write),\
		READ_FUNCTION_MAP_ITEM(9,0,0,10,0,1,255, active_billing_reset_write),\
		READ_FUNCTION_MAP_ITEM(19,0,0,20,0,0,255, password_setup_write)
		 


void dlms62056_secrect_clear(void);

void DLMS62056_SECRECT_PROCESS(void);
void DLMS62056_rx_clear(void);

uint8_t tra_or(uint8_t *buff1,uint8_t len);
void  DLMS62056_REV(uint8_t data);
void  DLMS62056_LINK_REV(uint8_t data);
void  DLMS62056_DATA_REV(uint8_t data);
void  DLMS62056_PROCESS(void);
void buffer_to_data_DLMS62056(void);
uint8_t DLMS62056_request(void);
uint8_t DLMS62056_mode(void);
void DLMS62056_DATA_P1_P2_analysis(void);

void DLMS62056_init(void);
int countElementsBetweenValues(uint8_t array[], uint8_t startValue, uint8_t endValue, uint8_t arraySize);
void request_response(void);
void mode_response(void);
void DLMS62056_write_response(void);
int str_to_hex(const uint8_t * _str, uint8_t * hex_str);
void outputVariableData(uint8_t *data, uint8_t length);
void outputVariableData1(uint8_t *data, uint8_t length);
void outputVariableData2(uint8_t *data, uint8_t length); 
void outputVariableData3(uint8_t *data, uint8_t length);
int countNonZeroElements(uint8_t arr[], int size, uint8_t stopValue);
void replaceElements(uint8_t array[], uint8_t size, uint8_t oldValue, uint8_t newValue);




uint8_t DLMS62056_mode_send(void);
void up_check(void);
void buffer_to_dlms62056_secrect(void);
void DLMS62056_secrect_process(uint8_t data);



void hex_to_dec_read(void);
void hex_to_dec_write(void);

void meter_serial_number(void);
void firmware_version(void);
void currently_active_tarriff(void);
void local_time(void);
void local_date(void);
void terminal_cover_open_number(void);
void magnetic_field_detected(void);
void meter_cover_open_number(void);
void local_date(void);
void event_prefix(void);
void end_of_billing_read(void);
void clock_read(void);

void nominal_voltage(void);
void nominal_current(void);
void meter_frequency(void);
void max_current(void);
void meter_constant_active(void);
void meter_constant_reactive(void);

void active_energy1(void);
void active_energy1_rate1(void);
void active_energy1_rate2(void);
void active_energy1_rate3(void);
void active_energy1_rate4(void);

void voltage_L1(void);
void voltage_L2(void);
void voltage_L3(void);
void current_L1(void);
void current_L2(void);
void current_L3(void);
void total_active_power(void);
void active_power_L1(void);
void active_power_L2(void);
void active_power_L3(void);
void frequency(void);
void power_factor(void);
void power_factor_L1(void);
void power_factor_L2(void);
void power_factor_L3(void);
void battery_volt(void);
void Angle_L1_L1(void);
void Angle_L2_L2(void);
void Angle_L3_L3(void);

void max_demand1(void);
void max_demand1_rate1(void);
void max_demand1_rate2(void);
void max_demand1_rate3(void);
void max_demand1_rate4(void);
void max_demand2(void);
void max_demand2_rate1(void);
void max_demand2_rate2(void);
void max_demand2_rate3(void);
void max_demand2_rate4(void);
void max_demand3(void);
void max_demand3_rate1(void);
void max_demand3_rate2(void);
void max_demand3_rate3(void);
void max_demand3_rate4(void);
void max_demand4(void);
void max_demand4_rate1(void);
void max_demand4_rate2(void);
void max_demand4_rate3(void);
void max_demand4_rate4(void);

void pre_1st_max_demand1(void);
void pre_1st_max_demand1_rate1(void);
void pre_1st_max_demand1_rate2(void);
void pre_1st_max_demand1_rate3(void);
void pre_1st_max_demand1_rate4(void);


void md_reset_write(void);
void event_reset_write(void);
void profile_reset_write(void);
void billing_data_reset_write(void);
void alarm_reset_write(void);

void password_setup_write(void);
			
void cover_store_data_write_to_eeprom(uint8_t month, uint8_t *data, uint8_t data_len);
void cover_store_data_read_eeprom(uint8_t month, uint8_t *data, uint8_t data_len);
void standard_event_store_data_write_to_eeprom(uint8_t num, uint8_t *data, uint8_t data_len);
void power_quality_store_data_write_to_eeprom(uint8_t num, uint8_t *data, uint8_t data_len);
int wait_for_uart_response(uint8_t expected_byte);
void dlms62056_event_clear(void);
void standard_event_reset(void);
void fraud_event_reset(void);
void power_quality_event_reset(void);
void dlms62056_para_power_on_init(void);
void three_phase_para_init(void);
void alarm_reset(void);//标志位清零
void three_phase_para_init1(void);
void three_phase_para_init2(void);
void three_phase_para_init3(void);
void three_phase_para_init4(void);
void three_phase_para_init5(void);
#endif 



