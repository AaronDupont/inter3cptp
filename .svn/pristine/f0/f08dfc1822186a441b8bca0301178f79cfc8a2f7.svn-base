#ifndef __FLASH_H
#define __FLASH_H
#include "main.h"
#include "v_stdio.h"


typedef struct 
{

	uint8_t loadprofile_data[24];
	

}loadprofile_data_t;


// 定义数据项结构体
typedef struct {
    uint8_t coding; // 编码数组
    void (*loadprofile_function)(loadprofile_data_t *loadprofile_store_data, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t subregion_size);  // 修改函数指针类型以接受额外参数
    uint32_t flash_offset;  // EEPROM 偏移地址
    uint32_t flash_subregion_size;  // 每个子区域的大小（字节）
} FLASH_LOADPROFILE_Function_t;










#define loadprofile_STRUCT_SIZE 	sizeof(flash_loadprofile_data_t)

void loadprofile_data_storage(void);




























#endif

