#ifndef __LOAD_PROFILE_H
#define __LOAD_PROFILE_H
#include "v_stdio.h"
#include "load_profile.h"
#include "gxvalueeventargs.h"
#include "flash_datalayer.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))



#define RECORD_SIZE sizeof(Load_profile_data_t) // 单条数据大小

// 负荷数据结构体 (大小 72字节 )
typedef struct
{
	uint32_t load_profile_time;		// loadprofile 结束时间的瞬时时间 时间戳
	uint32_t volt_a;				// A相电压 
	uint32_t volt_b;				// B相电压 
	uint32_t volt_c;				// C相电压 
	
	uint32_t current_a;				// A相电流
	uint32_t current_b;	            // B相电流
	uint32_t current_c;	            // C相电流

	uint32_t act_energy_all;		// 有功总功(正向+反向)

	uint32_t react_energy_QI_all;	// 无功第一象限总功(正向+反向)
	uint32_t react_energy_QII_all;	// 无功第二象限总功(正向+反向)
	uint32_t react_energy_QIII_all; // 无功第三象限总功(正向+反向)
	uint32_t react_energy_QIV_all;	// 无功第四象限总功(正向+反向)
	
	int32_t power_factor;			// 功率因数(合相)
} Load_profile_data_t;


// 每个扇区数据块维护的元数据 (第一个 数据块的起始地址是 0x19000)
typedef struct
{
    uint32_t start_time;  		// 数据块起始时间戳
    uint32_t end_time;    		// 数据块结束时间戳
    uint32_t block_addr;  		// 数据块在Flash中的物理地址
    uint8_t data_num;			// 数据在块中的目前已有的数据条数
    uint8_t find_data_off;		// 查询数据在块中的偏移量, (专门为了查询条数设置的属性, 时间遍历用不到)
}BlockIndex;


// 元数据结构(用于查找元数据索引表)
typedef struct
{
    uint32_t current_block_id;      // 当前写入块ID
    uint32_t current_record_offset; // 当前块内偏移(条数)
    uint64_t flash_data_num; 		// 写入数据的总条数, 到了最大值就不会变化
} Block_Metadata_t;



typedef struct
{
    uint8_t loadprofile_interval_minute; // loadprofile查询间隔(分钟)

    uint32_t ui_CRC ; // 校验码
} Loadprofile_period_para_t;







extern Block_Metadata_t block_metadata;
extern Load_profile_data_t loadprofile_data;
extern Load_profile_data_t loadprofile_data_arr[BLOCK_MAX_RECORD_SIZE];
extern uint32_t  loadprofile_status;
extern Loadprofile_period_para_t lp_period;

/****************************** 函数定义  *********************************/
uint8_t bcd_time_compare(Time_bcd_t time1, Time_bcd_t time2 );
uint64_t bcd_time_2_uint64(Time_bcd_t * bcd_time);
void flash_loadprofile_metadata_init(void);
void flash_loadprofile_metadata_read(void);
//void flash_loadprofile_metadata_save(void);
BlockIndex find_block_by_index(uint32_t start_num);
void query_by_index(uint32_t start_num, uint32_t count);


void  read_n_flash_records_from_addr(uint32_t start_addr, uint32_t count );
void query_by_time(Time_bcd_t start_time, Time_bcd_t end_time);
void  read_1_flash_records_from_addr(uint32_t start_addr, Load_profile_data_t * dest_data);



void loadprofile_data_write(void);
void get_start_end_index_Lpdata(gxValueEventArg* e, uint32_t st, uint32_t et);
void flash_loadprofile_lpdata_reset(void);

// 测试函数
void load_profile_test_read(void);
void load_profile_test_write(void);
void query_case1(void);
void query_case2(void);
void test_moke_data(void)	;
void flash_loadprofile_assign_index_get(BlockIndex* Index, uint16_t block_id);


#endif


