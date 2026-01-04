/**文件名称：■flash_MainData.c
****摘    要：■
****作	  者：■xiaye
****联系方式：■1xx xxxx xxxx
****更新记录：
******************************************************************************************************/
#include "main.h"

flash_MainData_t flash_MainData;

/**********************************************************************
**函数原型:	void flash_system_metadata_init(void)
**函数作用:	Flash数据初始化
**入口参数:	无
**出口参数:	无
**备    注: 只有E2初始化或第一次下程序,写入loadprofile的元数据索引和设备信息
			如果不是就读出Flash中的元数据
************************************************************************/
void flash_system_metadata_init(void)
{
	// E2初始化或第一次下程序
	if (MainData.em_special.flash_init_flag != 1)
	{
		// 设备信息
		Flash_Info_T Flash_Info = {
			.flashsize = FLASH_SIZE,
			.sectorsize = TOTAL_SECTORS,
			.Version = "ZY_xuliya_AMI",
			.flashmodel = "IS25LP064A",
		};
		// 设备信息写入flash
		flash_Write((uint8_t *)&Flash_Info, FLASH_SYSTEM_INFO_START_ADDR, FLASH_SYSTEM_INFO_DATASIZE);
		
		// 元数据写入flash(用于查找元数据索引数组)
		memset((uint8_t *)&block_metadata, 0, sizeof(block_metadata));
		flash_Write((uint8_t*)&block_metadata, FLASH_LOADPROFILE_METADATA_START_ADDR, sizeof(block_metadata));

		// 创建临时元数据索引数组(查询每个扇区的数据储存情况)
		uint16_t init_cnt = 0;	// 初始化过的扇区索引表个数
		uint16_t Block_init_cnt = 0; // 分段初始化的次数
		BlockIndex Block_Index[FLASH_METADATA_INIT_SIZE];	// 初始化扇区索引数组的临时容器
	
		// 初始化元素据索引数组	1024个分段初始化 一次256个
		while (init_cnt < MAX_BLOCK_NUM)
		{
			memset((uint8_t *)&Block_Index, 0, sizeof(Block_Index));
			
			// 计算本次循环实际可处理的数量
			uint16_t current_count = (MAX_BLOCK_NUM - init_cnt) < FLASH_METADATA_INIT_SIZE 
									? (MAX_BLOCK_NUM - init_cnt) 
									: FLASH_METADATA_INIT_SIZE;
			
			for (uint16_t i = 0; i < current_count; i++)
			{
				Block_Index[i].block_addr = 0x19000 + (0x1000 * init_cnt);
				init_cnt++;
			}
			
			// 写入flash
			flash_Write((uint8_t*)&Block_Index, FLASH_LOADPROFILE_INDEX_START_ADDR + Block_init_cnt * sizeof(Block_Index), sizeof(Block_Index));
			Block_init_cnt++;
		}
	
		 // 清空事件数量和索引
		memset(&event_num_index, 0, FLASH_EVENT_NUM_INDEX_SIZE);
		flash_event_num_index_stroage();
		
		// 清空历史loadprofile数据条数和索引读取
		memset((uint8_t*)&em_his_data_num_index, 0, FLASH_HIS_LP_INDEX_SIZE);
		flash_Write((uint8_t*)&em_his_data_num_index, FLASH_HIS_LP_INDEX_ADDR, FLASH_HIS_LP_INDEX_SIZE);

		// 清空历史最大需量数据条数读取
		memset((uint8_t*)&his_demand_num_index, 0, FLASH_MAXDEMAND_INDEX_SIZE);
		flash_Write((uint8_t*)&his_demand_num_index, FLASH_MAXDEMAND_INDEX_ADDR, FLASH_MAXDEMAND_INDEX_SIZE);
		
		// 清空本月最大需量数据读取
		memset((uint8_t*)&demand_record, 0, MAX_DEMAND_DATASIZE * 4);
		flash_Write((uint8_t*)&demand_record, FLASH_MAX_DEMAND_START_ADDR, MAX_DEMAND_DATASIZE * 4);		
		
		// 初始化完flash的基础数据, 将初始化标记置1, 后续加载不在初始化
		MainData.em_special.flash_init_flag = 1;
		eeprom_stroage_process(Operation_Write, Running_Status, (uint8_t*)&MainData.em_special, sizeof(MainData.em_special));	
	}
	else
	{	
		// 元数据读取(用于查找元数据索引数组)
		memset((uint8_t *)&block_metadata, 0, sizeof(block_metadata));
		flash_Read((uint8_t*)&block_metadata, FLASH_LOADPROFILE_METADATA_START_ADDR, sizeof(block_metadata));
				
		// 历史loadprofile数据条数和索引读取
		memset((uint8_t*)&em_his_data_num_index, 0, FLASH_HIS_LP_INDEX_SIZE);
		flash_Read((uint8_t*)&em_his_data_num_index, FLASH_HIS_LP_INDEX_ADDR, FLASH_HIS_LP_INDEX_SIZE);
		
		// 历史最大需量数据条数读取
		memset((uint8_t*)&his_demand_num_index, 0, FLASH_MAXDEMAND_INDEX_SIZE);
		flash_Read((uint8_t*)&his_demand_num_index, FLASH_MAXDEMAND_INDEX_ADDR, FLASH_MAXDEMAND_INDEX_SIZE);
		
		// 本月最大需量数据读取
		memset((uint8_t*)&demand_record, 0, MAX_DEMAND_DATASIZE * 4);
		flash_Read((uint8_t*)&demand_record, FLASH_MAX_DEMAND_START_ADDR, MAX_DEMAND_DATASIZE * 4);		
		
		// 获取事件日志索引
		memset((uint8_t*)&event_num_index, 0, FLASH_EVENT_NUM_INDEX_SIZE);
		flash_Read((uint8_t*)&event_num_index, FLASH_EVENT_NUM_INDEX_ADDR, FLASH_EVENT_NUM_INDEX_SIZE);
		
	}
}
/**********************************************************************
**函数原型:	static void flash_get_operation_param(flash_DataLayer_operation_t Operation, uint32_t* add, uint32_t* size)
**函数作用:	查找flash存储地址
**入口参数:	flash_DataLayer_operation_t Operation 查找项
			uint32_t* add	数据地址指针
			uint32_t* size	数据存储大小指针
**出口参数:	无
**备    注: 
************************************************************************/
static void flash_get_operation_param(flash_DataLayer_operation_t Operation, uint32_t* add, uint32_t* size)
{
	*add = 0;
	*size = 0;
	
	switch (Operation)
	{
		// 历史loadprofile索引
		case FLASH_OP_HIS_LP_INDEX:
		{
			*add = FLASH_HIS_LP_INDEX_ADDR;
			*size = FLASH_HIS_LP_INDEX_SIZE;			
		}
		break;
		// 正向有功最大需量
		case FLASH_OP_FOR_ACT_MD:		
		{    
			*add = FLASH_FOR_ACT_MD_ADDR;
			*size = MAX_DEMAND_DATASIZE;
		}
		break;
		// 反向有功最大需量
		case FLASH_OP_REVE_ACT_MD:		
		{    
			*add = FLASH_REVE_ACT_MD_ADDR;
			*size = MAX_DEMAND_DATASIZE;
		}
		break;
		// 正向无功最大需量
		case FLASH_OP_FOR_REACT_MD:	
		{    
			*add = FLASH_FOR_REACT_MD_ADDR;
			*size = MAX_DEMAND_DATASIZE;
		}
		break;
		// 反向无功最大需量
		case FLASH_OP_REVE_REACT_MD:
		{    
			*add = FLASH_REVE_REACT_MD_ADDR;
			*size = MAX_DEMAND_DATASIZE;
		}
		break;
		// STS 余量TID索引
		case FLASH_OP_STS_TID_CREDIT_INDEX:
		{
			*add = FLASH_STS_TID_CREDIT_INDEX_ADDR;
			*size = FLASH_STS_TID_INDEX_SIZE;
		}
		break;
		// STS 余量TID数据
		case FLASH_OP_STS_TID_CREDIT_DATA:
		{
			*add = FLASH_STS_TID_CREDIT_DATA_ADDR;
			*size = FLASH_STS_TID_DATA_SIZE;
		}
		break;
		// STS 金额TID索引
		case FLASH_OP_STS_TID_CUREENCY_INDEX:
		{
			*add = FLASH_STS_TID_CURRENCY_INDEX_ADDR;
			*size = FLASH_STS_TID_INDEX_SIZE;
		}		
		break;
		// STS 金额TID数据
		case FLASH_OP_STS_TID_CUREENCY_DATA:
		{
			*add = FLASH_STS_TID_CURRENCY_DATA_ADDR;
			*size = FLASH_STS_TID_DATA_SIZE;
		}
		break;
		// STS 清除TID索引
		case FLASH_OP_STS_TID_CLEAN_INDEX:
		{
			*add = FLASH_STS_TID_CLEAN_INDEX_ADDR;
			*size = FLASH_STS_TID_INDEX_SIZE;
		}
		break;	
		// STS 清除TID数据			
		case FLASH_OP_STS_TID_CLEAN_DATA:
		{
			*add = FLASH_STS_TID_CLEAN_DATA_ADDR;
			*size = FLASH_STS_TID_DATA_SIZE;
		}
		break;		
		
		
		default:
			break;
	}
}
/**********************************************************************
**函数原型:	uint8_t Flash_storage_process(Operation_Type_T RW, flash_DataLayer_operation_t OP, uint8_t* data)
**函数作用:	Flash存储处理
**入口参数:	Operation_Type_T RW 操作类型
			flash_DataLayer_operation_t OP 数据项
			uint8_t* data 数据指针
**出口参数:	0 失败		1 成功
**备    注: 
************************************************************************/
uint8_t Flash_storage_process(Operation_Type_T RW, flash_DataLayer_operation_t OP, uint8_t* data)
{
	// 验证数据合法性
	if (data == NULL)
	{
		return 0;
	}
	
	uint32_t add, size;
	// 查找存储地址
	flash_get_operation_param(OP, &add, &size);
	
	if (add == 0 || size == 0)
	{
		return 0;
	}
	// 根据操作类型对数据进行读写
	if  (RW == Operation_Read)
	{
		flash_Read(data, add, size);
	}
	else
	{
		flash_Write(data, add, size);
	}
	return 1;	
}


/**********************************************************************
**函数原型:	void flash_system_metadata_init(void)
**函数作用:	Flash初始化
**入口参数:	无
**出口参数:	无
**备    注: 
************************************************************************/
void flash_datalayer_init(void)
{
	KH25V16_Init();      			// Flash SPI初始化
	flash_system_metadata_init();	// Flash初始数据初始化
}








