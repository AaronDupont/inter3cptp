#ifndef __billing_H
#define __billing_H
#include "v_stdio.h"


typedef struct 
{
	uint8_t billing_data[100];
	
}billing_data_t;


//extern uint8_t billing_iscreate;//指定日期是否已经创建了billing数据 ，如果未创建为0，已创建为1。状态标记次日重置为0未生成



// 定义数据项结构体
typedef struct {
    uint8_t coding[1]; // 编码数组
    void (*billing_function)(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size);  // 修改函数指针类型以接受额外参数
    uint16_t eeprom_offset;  // EEPROM 偏移地址
    uint16_t subregion_size;  // 每个子区域的大小（字节）
} BillingFunction_t;

extern BillingFunction_t billing_function_map[];

#define billing_data_max_size 793 //billing_config 数组最大长度，一个obis 22字节，最长36个obis码


typedef struct
{
    uint8_t coding[22];                 // 功能码
    void (*store_function1)(uint8_t *billing_read_data, billing_data_t *billing_read_data_t,uint8_t *billing_read_data_size);      // 函数
} store_fun_t1;


#define BILLING_STRUCT_SIZE 	sizeof(billing_data_t)
	
//#define BILLING1_ADDR		BILLING_ADDR+(0 * BILLING_STRUCT_SIZE)
//#define BILLING2_ADDR		BILLING_ADDR+(1 * BILLING_STRUCT_SIZE)
//#define BILLING3_ADDR		BILLING_ADDR+(2 * BILLING_STRUCT_SIZE)
		
void data_of_billing_storage(void);	

//billing定时任务
void billing_process(void);
void billing_data_reset(void); //15000-25000
//billing_config初始化
bool billing_default_config_init(void);

#endif 



