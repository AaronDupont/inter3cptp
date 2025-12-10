#ifndef __METERTOOLS_H__
#define __METERTOOLS_H__
#include "v_stdio.h"

/* DEFINES --------------------------------------------------------------------*/
#define SLEEP_STATUS  meter_status.bits.bit0 	// 睡眠状态标记
#define BYPASS_DETECTION_FLAG  meter_status.bits.bit1	// 旁路检测标记


#define HEAP_USE_FLAG  meter_status.bits.bit4
#define METER_TEMP_WAKE_UP_FLAG meter_status.bits.bit5 // 电表处于临时唤醒状态
#define METER_RECOVER_FROM_SLEEP_FLAG	meter_status.bits.bit6	// 电表恢复上电标记
#define METER_VDD_DOWN_FLAG	meter_status.bits.bit7		// 电表掉电态标记
#define METER_ONLY_BAT_INIT_FLAG  meter_status.bits.bit8	// 只有电池上电初始化
#define METER_EEPROM_OTHER_DATA_INIT_FLAG meter_status.bits.bit9	// 电表初始化其他比较大的eeprom数据, 比如时间,biling
#define METER_LCD_FULL_FLAG	meter_status.bits.bit10	// 电表全显设置
#define METER_FULL_DISP_STAT	meter_status.bits.bit11	// 电表全显状态
#define METER_IIC_INIT_FLAG	meter_status.bits.bit12	// EPPROM初始化状态
	

//=======================分页定义===========================

// 定义用于存储分页参数的结构体
typedef struct PageConfig {
   int dataSizePerItem;    // 每条数据的字节数
   int dataItemsPerPage;   // 每页包含的数据条数
   int maxTotalItems;      // 数组中总的数据条数上限（可根据实际情况决定是否使用，这里保留方便扩展功能）
} PageConfig;


/**************************** EXTERN ************************************/
extern INT32UBIT meter_status;

extern uint8_t tm_year[4];
extern uint8_t tm_month[2];
extern uint8_t tm_day[2];
extern uint8_t tm_hour[2];
extern uint8_t tm_minute[2];
extern uint8_t tm_sec[2];

extern uint8_t maxdemand_year[4];
extern uint8_t maxdemand_month[2];
extern uint8_t maxdemand_day[2];
extern uint8_t maxdemand_hour[2];
extern uint8_t maxdemand_minute[2];
extern uint8_t maxdemand_sec[2];

void max_demand_transfer_time(uint8_t year,uint8_t month,uint8_t day,uint8_t hour,uint8_t minute,uint8_t sec);
void transfer_time_2_str(void);
void getPageData(void *data, int pageIndex, PageConfig config, void **newData, int *newDataSize,int *totalPages);
void time_update_storage(void);
uint8_t add_even_parity(uint8_t data);
uint8_t trans_data_bit8(uint8_t data);
uint32_t hex_to_bcd(uint16_t hex);
#endif
