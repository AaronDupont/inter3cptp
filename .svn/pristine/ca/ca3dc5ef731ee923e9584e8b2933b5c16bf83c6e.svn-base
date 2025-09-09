#ifndef __KEY_H
#define __KEY_H
#include "v_stdio.h"
#include "timer.h"
#include "datalayer.h"


#define KEY1_PIN	 GPIO_Pin_4
#define KEY2_PIN	 GPIO_Pin_5

#define COVER1_UP_PIN		GPIO_Pin_2
#define COVER2_DOWN_PIN		GPIO_Pin_6


#define KEY_UPCOVER_FIRST_OPEN_FLAG key_status.bits.bit0	// 上表盖首次开盖标记
#define KEY_TERMINALCOVER_FIRST_OPEN_FLAG key_status.bits.bit1	// 终端表盖首次开盖标记

#define KEY_UPCOVER_OPEN_FLAG key_status.bits.bit2	// 上表盖 开盖标记
#define KEY_UPCOVER_CLOSE_FLAG key_status.bits.bit3	// 上表盖 关盖标记
#define KEY_TERMINALCOVER_OPEN_FLAG key_status.bits.bit4	// 终端盖 开盖标记
#define KEY_TERMINALCOVER_CLOSE_FLAG key_status.bits.bit5	// 终端盖 关盖标记


#define key1_get GPIOA_ReadInputDataBit(GPIOA,KEY1_PIN)// 主屏幕按钮
#define key2_get GPIOA_ReadInputDataBit(GPIOA,KEY2_PIN)// 编程按钮

#define cover1_get GPIOA_ReadInputDataBit(GPIOA,COVER1_UP_PIN) //上盖上按钮
#define cover2_get GPIOA_ReadInputDataBit(GPIOA,COVER2_DOWN_PIN)//上盖下按钮

#define		KEY_DOWN_BIT							  un8_key_BitVar.bits.bit0
#define		KEY_DOWN_1S_BIT						  un8_key_BitVar.bits.bit1
#define		KEY_DOWN_2S_BIT						  un8_key_BitVar.bits.bit2
#define		KEY_DOWN_3S_BIT							un8_key_BitVar.bits.bit3
#define		KEY_DOWN_5S_BIT							un8_key_BitVar.bits.bit4
#define		KEY_DOWN_MAX_BIT						un8_key_BitVar.bits.bit5


#define KEY_LONGPRESS_1S_NUM			100
#define KEY_LONGPRESS_2S_NUM			200
#define KEY_LONGPRESS_3S_NUM			300
#define KEY_LONGPRESS_5S_NUM			500
#define KEY_LONGPRESS_MAX_NUM			1000

// 定义常量，代表时间相关的数值，单位为毫秒
#define ONE_MINUTE_IN_MS 30000
#define BUTTON_CLOSED 0
#define BUTTON_OPEN 1

extern uint8_t terminal_date_time[17];
extern uint8_t top_date_time[17];

extern INT8UBIT un8_key_BitVar;
extern uint32_t key_count;

extern uint8_t lcd_top_open_flag;
extern uint8_t lcd_terminal_open_flag;
extern uint8_t write_role;//编程写权限0：非编程模式，1：编程模式
extern uint8_t terminal_isopen;//尾盖状态
extern uint8_t top_isopen;//上盖状态
extern uint8_t cover_all_clear;//是否要清除事件





//extern uint8_t terminal_cover_close_flag;
//extern uint8_t terminal_cover_open_flag;
//extern uint8_t top_cover_open_flag;
//extern uint8_t top_cover_close_flag;

extern INT32UBIT key_status;;




typedef struct 
{
	uint8_t fraud_detection_log_data[26];
	
}fraud_detection_log_data_t;


typedef struct 
{
	uint8_t standard_event_log_data[26];
	
}standard_event_log_data_t;

typedef struct 
{
	uint8_t power_quality_log_data[26];
	
}power_quality_log_data_t;

#define STANDARD_STRUCT_SIZE 	sizeof(standard_event_log_data_t)
#define COVER_STRUCT_SIZE 	sizeof(fraud_detection_log_data_t)
#define POWER_STRUCT_SIZE 	sizeof(power_quality_log_data_t)


void top_first_cover_open(void);
void key_init(void);
void key_scan(void);
void uncap_scan(void);
void key_status_scan(void);
void handle_keystatus_clearance(void);
void event_clear(void);
#endif
