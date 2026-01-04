#ifndef __FLASH_DATALAYER_H
#define __FLASH_DATALAYER_H
#include "main.h"
#include "eeprom.h"
#include "usart.h"








/*****************************************************************************
** \brief	全局有效数据
*****************************************************************************/
typedef  struct {
    uint8_t	flah_MainData_EE_start;
		
} flash_MainData_t;

extern flash_MainData_t flash_MainData;




typedef enum {
    flash_MAINDATA_READ,
    flash_MAINDATA_WRITE,
} flash_maindata_rw_t;






/***************************** 函数定义  ***************************************/
//uint8_t	FLASH_DataLayer_operation(flash_maindata_rw_t rw, flash_DataLayer_operation_t FLASH_operation , uint8_t * recv_data);
void current_time_set(Time_bcd_t* target_data);
void flash_his_data_save(void);
void flash_data_read(void);



/***************************** 修改  ***************************************/
/*
Flash分区	一个扇区4096byte
	文件系统信息区	25个扇区		100KB			0x000000
	负荷曲线区		1024个扇区		4MB				0x19000
	事件记录区		512个扇区		2MB				0x419000
	历史数据区 		461个扇区 		1.8MB			0x619000
	预备区 			25个扇区		100KB			0x7E6000
*/

/*********************************************文件系统信息区*********************************************/
// 索引元数据数据区
#define FLASH_LOADPROFILE_METADATA_START_ADDR 		0x000000 					// loadprofile索引元数据的地址 
#define FLASH_LOADPROFILE_METADATA_DATASIZE			sizeof(Block_Metadata_t) 	// 元数据大小	16byte
// 每个扇区的数据储存情况	
#define FLASH_LOADPROFILE_INDEX_START_ADDR			FLASH_LOADPROFILE_METADATA_START_ADDR + FLASH_LOADPROFILE_METADATA_DATASIZE
#define FLASH_LOADPROFILE_INDEX_DATASIZE			sizeof(BlockIndex)			// 每个元数据索引的大小		16byte
#define FLASH_METADATA_CNT							1024		
#define FLASH_METADATA_INIT_SIZE					256							// 元数据索引数组一次性初始化的个数
// 设备信息数据区	
#define FLASH_SYSTEM_INFO_START_ADDR				FLASH_LOADPROFILE_INDEX_START_ADDR + FLASH_LOADPROFILE_INDEX_DATASIZE * FLASH_METADATA_CNT
#define FLASH_SYSTEM_INFO_DATASIZE					sizeof(Flash_Info_T)

/*********************************************负荷曲线区*********************************************/	
#define LOAD_PROFILE_ITEM_MAX 						57344 						// 最大 57344 条数据
#define BLOCK_MAX_RECORD_SIZE						56  						// 每个扇区能存储的数据最大条数		一条loadprofile占72个byte	4096 / 72
#define MAX_BLOCK_NUM								1024						// loadprofile 存储数据所用的扇区为1024个
#define FLASH_LOAD_PROFILE_START_ADDR				0x19000						// loadprofile数据的起始地址, 存储数据1024个分区





/*********************************************事件记录区*********************************************/	
#define FLASH_EVENT_START_ADDR						0x41900
#define EVENT_MAX_DATA_SIZE							50 * EVENT_DATA_SIZE
#define FLASH_EVENT_NUM_INDEX_SIZE					sizeof(e2_event_num_index_t)
///************************ 事件日志  ****************************/
// 日志查找索引地址
#define FLASH_EVENT_NUM_INDEX_ADDR					FLASH_EVENT_START_ADDR
// 上盖开盖事件日志地址
#define FLASH_UP_COVER_OPEN_EVENT_ADDR				FLASH_EVENT_NUM_INDEX_ADDR + EVENT_MAX_DATA_SIZE
// 上盖关盖事件日志地址
#define FLASH_UP_COVER_CLOSE_EVENT_ADDR				FLASH_UP_COVER_OPEN_EVENT_ADDR + EVENT_MAX_DATA_SIZE
// 终端盖开盖事件日志地址
#define FLASH_TERMINAL_COVER_OPEN_EVENT_ADDR		FLASH_UP_COVER_CLOSE_EVENT_ADDR + EVENT_MAX_DATA_SIZE
// 终端盖关盖事件日志地址
#define FLASH_TERMINAL_COVER_CLOSE_EVENT_ADDR		FLASH_TERMINAL_COVER_OPEN_EVENT_ADDR + EVENT_MAX_DATA_SIZE
// 通讯盖开盖事件日志地址
#define FLASH_COMMUNICATE_COVER_OPEN_EVENT_ADDR		FLASH_TERMINAL_COVER_CLOSE_EVENT_ADDR + EVENT_MAX_DATA_SIZE
// 通讯盖关盖事件日志地址
#define FLASH_COMMUNICATE_COVER_CLOSE_EVENT_ADDR	FLASH_COMMUNICATE_COVER_OPEN_EVENT_ADDR + EVENT_MAX_DATA_SIZE
// 上电事件日志地址
#define FLASH_POWER_UP_EVENT_ADDR					FLASH_COMMUNICATE_COVER_CLOSE_EVENT_ADDR + EVENT_MAX_DATA_SIZE
// 掉电事件日志地址
#define FLASH_POWER_DOWN_EVENT_ADDR					FLASH_POWER_UP_EVENT_ADDR + EVENT_MAX_DATA_SIZE
// 欠压事件日志地址
#define FLASH_BAT_LOW_EVENT_ADDR					FLASH_POWER_DOWN_EVENT_ADDR + EVENT_MAX_DATA_SIZE
// 磁检测事件地址
#define FLASH_MAGNETIC_EVENT_ADDR					FLASH_BAT_LOW_EVENT_ADDR + EVENT_MAX_DATA_SIZE
// 旁路事件地址
#define FLASH_BYPASS_EVENT_ADDR						FLASH_MAGNETIC_EVENT_ADDR + EVENT_MAX_DATA_SIZE
// IC刷卡事件地址
#define FLASH_IC_EVENT_ADDR							FLASH_BYPASS_EVENT_ADDR + EVENT_MAX_DATA_SIZE
// 过载事件地址
#define FLASH_OVERPOWER_EVENT_ADDR					FLASH_IC_EVENT_ADDR + EVENT_MAX_DATA_SIZE
// 过流事件地址
#define FLASH_OVERCURRENT_EVENT_ADDR				FLASH_OVERPOWER_EVENT_ADDR + EVENT_MAX_DATA_SIZE
// 过压事件地址
#define FLASH_OVERVOLT_EVENT_ADDR					FLASH_OVERCURRENT_EVENT_ADDR + EVENT_MAX_DATA_SIZE
// 欠压事件地址
#define FLASH_LOWVOLT_EVENT_ADDR					FLASH_OVERVOLT_EVENT_ADDR + EVENT_MAX_DATA_SIZE
// 反向电流事件地址
#define FLASH_REVERSE_EVENT_ADDR					FLASH_LOWVOLT_EVENT_ADDR + EVENT_MAX_DATA_SIZE
// 缺相事件地址
#define FLASH_MISSPHASE_EVENT_ADDR					FLASH_REVERSE_EVENT_ADDR + EVENT_MAX_DATA_SIZE
// 错误相位连接地址
#define FLASH_ERRPHASE_EVENT_ADDR					FLASH_MISSPHASE_EVENT_ADDR + EVENT_MAX_DATA_SIZE
// 高温地址
#define FLASH_HIGHTEMP_EVENT_ADDR					FLASH_ERRPHASE_EVENT_ADDR + EVENT_MAX_DATA_SIZE
// 低温地址
#define FLASH_LOWTEMP_EVENT_ADDR					FLASH_HIGHTEMP_EVENT_ADDR + EVENT_MAX_DATA_SIZE
// 掉零线地址
#define FLASH_NEUTRALERR_EVENT_ADDR					FLASH_LOWTEMP_EVENT_ADDR + EVENT_MAX_DATA_SIZE




/*********************************************历史数据区*********************************************/	
#define FLASH_HIS_EMDATA_START_ADDR  		0x619000						// 历史数据的起始地址
// 历史loadprofile索引	
#define FLASH_HIS_LP_INDEX_ADDR				FLASH_HIS_EMDATA_START_ADDR		
#define FLASH_HIS_LP_INDEX_SIZE				sizeof(His_em_data_num_index_t)
	
// 历史loadprofile数据	
#define FLASH_HIS_DATA_ADDR					FLASH_HIS_LP_INDEX_ADDR + FLASH_HIS_LP_INDEX_SIZE	// 历史loadprofile数据存储地址
#define FLASH_HIS_DATA_SIZE 				sizeof(Monthly_FLASH_DATA_T) 	// 单条历史数据大小
#define FLASH_HIS_DATA_MAX					12								// 历史loadprofile的储存条数
	
// 最大需量	
// 当月最大需量	
#define FLASH_MAX_DEMAND_START_ADDR			FLASH_HIS_DATA_ADDR + FLASH_HIS_DATA_SIZE * FLASH_HIS_DATA_MAX
#define MAX_DEMAND_DATASIZE					sizeof(Demand_ALL_AND_RATE_T)	// 最大需量数据大小
#define FLASH_FOR_ACT_MD_ADDR 				FLASH_MAX_DEMAND_START_ADDR + 0 * MAX_DEMAND_DATASIZE
#define FLASH_REVE_ACT_MD_ADDR 				FLASH_MAX_DEMAND_START_ADDR + 1 * MAX_DEMAND_DATASIZE
#define FLASH_FOR_REACT_MD_ADDR 			FLASH_MAX_DEMAND_START_ADDR + 2 * MAX_DEMAND_DATASIZE
#define FLASH_REVE_REACT_MD_ADDR 			FLASH_MAX_DEMAND_START_ADDR + 3 * MAX_DEMAND_DATASIZE
	
// 历史最大需量	
// 历史最大需量索引	
#define FLASH_MAXDEMAND_INDEX_ADDR			FLASH_REVE_REACT_MD_ADDR + MAX_DEMAND_DATASIZE
#define FLASH_MAXDEMAND_INDEX_SIZE			sizeof(his_demand_num_index_T)
	
// 历史最大需量数据存储地址(存12条)	
#define FLASH_HIS_MAXDEMAND_DATA_ADDR		FLASH_MAXDEMAND_INDEX_ADDR + FLASH_MAXDEMAND_INDEX_SIZE
#define FLASH_HIS_MAXDEMAND_DATA_SIZE		sizeof(demand_record_T)
#define FLASH_HIS_MAXDEMAND_MAX				12

// STS TID相关数据存储
// TID查找索引大小
#define FLASH_STS_TID_INDEX_SIZE			sizeof(sts_soe_data)
// 单条TID大小
#define FLASH_STS_TID_DATA_BUFFER_SIZE		sizeof(int)
// TID历史数据大小
#define FLASH_STS_TID_DATA_SIZE				FLASH_STS_TID_DATA_BUFFER_SIZE * 255

// STS 余量相关TID索引存储地址
#define FLASH_STS_TID_CREDIT_INDEX_ADDR		FLASH_HIS_MAXDEMAND_DATA_ADDR + FLASH_HIS_MAXDEMAND_DATA_SIZE * FLASH_HIS_MAXDEMAND_MAX
// STS 金额相关TID索引存储地址
#define FLASH_STS_TID_CURRENCY_INDEX_ADDR	FLASH_STS_TID_CREDIT_INDEX_ADDR + FLASH_STS_TID_INDEX_SIZE
// STS 清除事件相关TID索引存储地址
#define FLASH_STS_TID_CLEAN_INDEX_ADDR		FLASH_STS_TID_CURRENCY_INDEX_ADDR + FLASH_STS_TID_INDEX_SIZE

// STS 余量TID的历史数据存储地址
#define FLASH_STS_TID_CREDIT_DATA_ADDR		FLASH_STS_TID_CLEAN_INDEX_ADDR + FLASH_STS_TID_INDEX_SIZE
// STS 金额TID的历史数据存储地址      
#define FLASH_STS_TID_CURRENCY_DATA_ADDR	FLASH_STS_TID_CREDIT_DATA_ADDR + FLASH_STS_TID_DATA_SIZE
// STS 清除事件TID的历史数据存储地址  
#define FLASH_STS_TID_CLEAN_DATA_ADDR		FLASH_STS_TID_CURRENCY_DATA_ADDR + FLASH_STS_TID_DATA_SIZE


/*********************************************备用区*********************************************/	
#define FLASH_RESERVED_START_ADDR			0x7E6000






// 基础Flash配置
#define FLASH_SIZE							(8 * 1024 * 1024)  				// 8MB
#define SECTOR_SIZE							4096               				// 每个扇区4096字节
#define TOTAL_SECTORS						(FLASH_SIZE / SECTOR_SIZE)  	// 总扇区数: 2048
#define MAX_AREA							5								// 主分区个数

// 文件系统信息区数据
typedef struct
{
	uint32_t flashsize;		// flash大小
	uint16_t sectorsize;	// 每个扇区大小
	uint8_t Version[14];	// 设备信息版本
	uint8_t flashmodel[11];	// flash型号
}Flash_Info_T;


// 主分区枚举
typedef enum
{
	Flash_Area_System = 0,		// 文件系统信息区
	Flash_Area_Loadprofile,		// 负荷曲线区
	Flash_Area_Event,			// 事件记录区
	Flash_Area_History,			// 历史数据区
	Flash_Area_Reserved,		// 备用区
	Flash_Area_MAX,				
}Flash_Area_T;

// Flash主分区数据定义
typedef struct
{
	char name[16];				// 分区名称
	Flash_Area_T type;			// 分区类型
	uint32_t start_sector;		// 起始扇区
	uint32_t sector_count;		// 扇区数量
}Flash_Item_Info_T;

// Flash子分区数据定义
typedef struct
{
	char name[32];				// 分区名称	
	uint32_t offset;			// 偏移地址
	uint32_t size;				// 数据大小
}Flash_Sub_Info_T;


// Flash数据项
typedef enum 
{
	FLASH_OP_HIS_LP_INDEX,				// 历史loadprofile索引
	FLASH_OP_HIS_LP_DATA,				// 历史loadprofile数据
	FLASH_OP_FOR_ACT_MD,				// 正向有功最大需量
	FLASH_OP_REVE_ACT_MD,				// 反向有功最大需量
	FLASH_OP_FOR_REACT_MD,				// 正向无功最大需量
	FLASH_OP_REVE_REACT_MD,				// 反向无功最大需量
	FLASH_OP_STS_TID_CREDIT_INDEX,		// STS 余量TID索引
	FLASH_OP_STS_TID_CREDIT_DATA,		// STS 余量TID数据
	FLASH_OP_STS_TID_CUREENCY_INDEX,	// STS 金额TID索引
	FLASH_OP_STS_TID_CUREENCY_DATA,		// STS 金额TID数据
	FLASH_OP_STS_TID_CLEAN_INDEX,		// STS 清除TID索引
	FLASH_OP_STS_TID_CLEAN_DATA,		// STS 清除TID数据
	
	FLASH_DATALAYER_OPERATION_END,
} flash_DataLayer_operation_t;



void flash_datalayer_init(void);
uint8_t Flash_storage_process(Operation_Type_T RW, flash_DataLayer_operation_t OP, uint8_t* data);


#endif
