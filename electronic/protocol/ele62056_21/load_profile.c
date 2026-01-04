#include "main.h"
/**
 * @file    his_data.c
 * @author  XiaYe.
 * @version V1.0.0
 * @date    2025-04-21
 * @brief   loadprofile数据处理的代码 .
 ******************************************************************************/

Block_Metadata_t block_metadata; // loadprofile 元数据
Load_profile_data_t loadprofile_data; // 数据保存时使用的全局变量
Load_profile_data_t loadprofile_data_arr[BLOCK_MAX_RECORD_SIZE] = {0}; // 每个数据块最多读取的数据大小
uint32_t  loadprofile_status = 0; // loadprofile 状态
Loadprofile_period_para_t lp_period; // 查询周期
uint8_t data_find_num = 0; //  测试数据
uint8_t loadprofile_record_max_flag = 0; // 扇区写满的标志


// loadprofile 历史数据的元数据清空, 包括数量, 索引
void flash_loadprofile_lpdata_reset(void)
{
	// 元数据写入flash(用于查找元数据索引数组)
	memset((uint8_t *)&block_metadata, 0, sizeof(block_metadata));
	flash_Write((uint8_t*)&block_metadata, FLASH_LOADPROFILE_METADATA_START_ADDR, sizeof(block_metadata));

	loadpf_data.entriesInUse = 0; // DLMS协议标志清除
	
	// 创建临时元数据索引数组(查询每个扇区的数据储存情况)
	uint16_t init_cnt = 0;	// 初始化过的扇区索引表个数
	uint16_t Block_init_cnt = 0; // 分段初始化的次数
	BlockIndex Block_Index[128];	// 初始化扇区索引数组的临时容器

	// 初始化元素据索引数组	1024个分段初始化 一次128个
	while (init_cnt < MAX_BLOCK_NUM)
	{
		memset((uint8_t *)&Block_Index, 0, sizeof(Block_Index));
		
		// 计算本次循环实际可处理的数量
		uint16_t current_count = (MAX_BLOCK_NUM - init_cnt) < 128 
								? (MAX_BLOCK_NUM - init_cnt) 
								: 128;
		
		for (uint16_t i = 0; i < current_count; i++)
		{
			Block_Index[i].block_addr = 0x19000 + (0x1000 * init_cnt);
			init_cnt++;
		}
		
		// 写入flash
		flash_Write((uint8_t*)&Block_Index, FLASH_LOADPROFILE_INDEX_START_ADDR + Block_init_cnt * sizeof(Block_Index), sizeof(Block_Index));
		Block_init_cnt++;
	}
	log_print(LL_ALL, "loadprofile clean");
}
/**********************************************************************
**函数原型:	void flash_loadprofile_metadata_read(void)
**函数作用:	元数据读取
**入口参数:	无
**出口参数:	无
**备    注: 用于查找元数据索引数组
************************************************************************/
void flash_loadprofile_metadata_read(void)
{
    // 写入flash
    flash_Read((uint8_t *)&block_metadata, FLASH_LOADPROFILE_METADATA_START_ADDR, FLASH_LOADPROFILE_METADATA_DATASIZE);
}
/**********************************************************************
**函数原型:	void flash_loadprofile_index_get(BlockIndex* Index, Block_Metadata_t* Metadata)
**函数作用:	元数据索引表读取
**入口参数:	BlockIndex* Index 元数据索引表指针
			Block_Metadata_t* Metadata 元数据指针
**出口参数:	无
**备    注: 用于查找每个扇区的数据储存情况
************************************************************************/
void flash_loadprofile_index_get(BlockIndex* Index, Block_Metadata_t* Metadata)
{
	flash_Read((uint8_t*)Index, FLASH_LOADPROFILE_INDEX_START_ADDR + Metadata->current_block_id * FLASH_LOADPROFILE_INDEX_DATASIZE, FLASH_LOADPROFILE_INDEX_DATASIZE);
}
/**********************************************************************
**函数原型:	void flash_loadprofile_assign_index_get(BlockIndex* Index, Block_Metadata_t* Metadata)
**函数作用:	查找指定的元数据索引的数据
**入口参数:	BlockIndex* Index 元数据索引表指针
			uint16_t block_id 元数据索引
**出口参数:	无
**备    注: 
************************************************************************/
void flash_loadprofile_assign_index_get(BlockIndex* Index, uint16_t block_id)
{
	flash_Read((uint8_t*)Index, FLASH_LOADPROFILE_INDEX_START_ADDR + block_id * FLASH_LOADPROFILE_INDEX_DATASIZE, FLASH_LOADPROFILE_INDEX_DATASIZE);
}
/**********************************************************************
**函数原型:	void flash_loadprofile_metadata_save(BlockIndex* Block)
**函数作用:	更新元数据到flash
**入口参数:	BlockIndex* Block 元数据索引表指针
			uint16_t block_id 当前要写入的块ID
**出口参数:	
**备    注: 
************************************************************************/
void flash_loadprofile_metadata_save(BlockIndex* Block, uint16_t block_id)
{
	// 元数据保存
	flash_Write((uint8_t*)&block_metadata, FLASH_LOADPROFILE_METADATA_START_ADDR, FLASH_LOADPROFILE_METADATA_DATASIZE);
	flash_Write((uint8_t*)Block, FLASH_LOADPROFILE_INDEX_START_ADDR + block_id * FLASH_LOADPROFILE_INDEX_DATASIZE, FLASH_LOADPROFILE_INDEX_DATASIZE);

}

/*****************************************  查询场景一: 从指定条数 start_num, 读取 count条   *********************************************/
/**********************************************************************
**函数原型:	BlockIndex find_block_by_index(uint32_t start_num)
**函数作用:	根据查询条件的索引, 获取对应起始数据开始所在的数据块
**入口参数:	start_num : 从第几条开始查
			uint16_t block_id 元数据索引
**出口参数:	BlockIndex 返回数据所在的元数据索引表
**备    注: 最小为1,最大不超过 LOAD_PROFILE_ITEM_MAX
************************************************************************/
BlockIndex find_block_by_index(uint32_t start_num)
{
	BlockIndex target_blockIndex;	// 返回的元数据索引表数据块
	uint8_t block_logic_index = 0;	// 要查询的起始数据所在的元数据数组索引(也就是哪个扇区)
	
	// 如果没有写满所有的数据块(小于上限值)
	if (block_metadata.flash_data_num < LOAD_PROFILE_ITEM_MAX)
	{
		block_logic_index = (start_num - 1) / BLOCK_MAX_RECORD_SIZE;	// 查询条数在哪个元数据数组索引(也就是哪个扇区)
		flash_loadprofile_assign_index_get(&target_blockIndex, block_logic_index);	// 获取对应的元数据数组索引数据
		target_blockIndex.find_data_off = (start_num - 1) % BLOCK_MAX_RECORD_SIZE;	// 获取偏移量(也就是要读取的数据在第几条)
	}
	// 如果写满过,开始覆盖写了
	// 那么查找的逻辑要从,覆盖过的条数的后一条开始,是起始的第一条数据
	else if (block_metadata.flash_data_num == LOAD_PROFILE_ITEM_MAX)
	{
		// 获取 覆盖写过的条数  比如 current_block_id: 2; current_record_offset: 3		那么覆盖过的条数是: 2 * 73 + 3 = 149条
		uint16_t pre_upd_data_num = block_metadata.current_block_id * BLOCK_MAX_RECORD_SIZE + block_metadata.current_record_offset;
		
		// 1. 情况1 pre_upd_data_num + start_num 没有超过上限条数
		if (pre_upd_data_num + start_num <= LOAD_PROFILE_ITEM_MAX)
		{
			block_logic_index = (pre_upd_data_num + start_num - 1) / BLOCK_MAX_RECORD_SIZE;	// 查询条数在哪个元数据数组索引(也就是哪个扇区)
			flash_loadprofile_assign_index_get(&target_blockIndex, block_logic_index);		// 获取对应的元数据数组索引数据
			target_blockIndex.find_data_off = (pre_upd_data_num + start_num - 1) % BLOCK_MAX_RECORD_SIZE;	// 获取偏移量(也就是要读取的数据在第几条)
		}
		// 2. 情况2 超过了上限条数
		else
		{
			block_logic_index = (pre_upd_data_num + start_num - LOAD_PROFILE_ITEM_MAX - 1) / BLOCK_MAX_RECORD_SIZE;	// 查询条数在哪个元数据数组索引(也就是哪个扇区)
			flash_loadprofile_assign_index_get(&target_blockIndex, block_logic_index);		// 获取对应的元数据数组索引数据
			target_blockIndex.find_data_off = (pre_upd_data_num + start_num - 1) % BLOCK_MAX_RECORD_SIZE;	// 获取偏移量(也就是要读取的数据在第几条)			
		}
	}

    return target_blockIndex;
}

/*****************************************  查询场景二: 按时间查找  *********************************************/
// 根据起始和结束时间, 从flash中获取起始和结束的索引
/**********************************************************************
**函数原型:	void get_start_end_index_Lpdata(gxValueEventArg* e, uint32_t st, uint32_t et)
**函数作用:	根据起始和结束时间, 从flash中获取起始和结束的索引
**入口参数:	gxValueEventArg* e 		DLMS结构体指针
			uint32_t st				起始时间
			uint32_t et 			结束时间
**出口参数:	
**备    注: 
************************************************************************/
void get_start_end_index_Lpdata(gxValueEventArg* e, uint32_t st, uint32_t et)
{
	// 存放元数据索引的临时容器
	BlockIndex block;
	// 首次负荷条件的数据找到标记
    uint8_t first_index_find_flag = 0; 
	//查找结束标记
    uint8_t find_data_end = 0; 	
	// 如果数据没存满过
	if (block_metadata.flash_data_num < LOAD_PROFILE_ITEM_MAX)
	{
		// 遍历元数据索引
		for (int i = 0; i < MAX_BLOCK_NUM; i ++)
		{
			// 获取元数据索引
			flash_loadprofile_assign_index_get(&block, i);
			
			// 如果该元数据索引里没有存过数据,直接跳过
			if (block.data_num == 0)
			{
				continue;
			}
			
			// 要查询的起始时间大于元数据索引的结束时间
			// 元数据索引的起始时间大于要查询的结束时间
			if (st > block.end_time || block.start_time > et)
			{
				// 只有没有找到对应的数据时,索引才需要跳过所有的块数据
				if (first_index_find_flag == 0)
				{
					e->transactionStartIndex += block.data_num;
					e->transactionEndIndex   += block.data_num;
				}
				else
				{
					;
				}
				// 跳过无关块
				continue;
			}
			
			// 如果元数据索引内存在符合时间的数据,读取该块并筛选符合时间范围的数据
			memset((uint8_t*)&loadprofile_data_arr[0], 0, BLOCK_MAX_RECORD_SIZE * RECORD_SIZE);
			// 读取全部数据
			flash_Read((uint8_t*)&loadprofile_data_arr[0], block.block_addr, BLOCK_MAX_RECORD_SIZE * RECORD_SIZE);
			
			// 对数据块内的所有数据进行处理,筛选符合条件的数据
			for (int j = 0; j < block.data_num; j ++)
			{
				// 数据时间 >= 起始时间
				// 数据时间 <= 结束时间
				// 符合条件
				if ((loadprofile_data_arr[j].load_profile_time >= st) &&
					(et >= loadprofile_data_arr[j].load_profile_time))
				{
					// 如果是第一次查找到符合条件的数据
					if (first_index_find_flag == 0)
					{
						e->transactionStartIndex += 1;
						e->transactionEndIndex   += 1;
						first_index_find_flag = 1;
					}
					else
					{
						e->transactionEndIndex += 1;
					}
				}
				// 不符合条件
				else
				{
					// 没有找到符合条件的数据, 开始和结束索引都增加
					if (first_index_find_flag == 0)
					{
						e->transactionStartIndex += 1;
						e->transactionEndIndex   += 1;						
					}
					// 已经找到了对应的索引,代表已经找全符合条件的数据
					else
					{
						find_data_end = 1;
						break;
					}
				}
			}
			// 不需要继续查询block块
			if (find_data_end == 1)   
			{
				break;
			}		
		}
		
		// 如果到最后都没有找到, 起始结束索引置为0
		if (first_index_find_flag == 0)
        {
            e->transactionStartIndex = e->transactionEndIndex = 0;
        }
	}
	// 如果数据存满过,开始覆盖了
	// 要从最新的元数据索引开始查找遍历
	else
	{
		// 第一轮 
		// 从最新的元数据索引开始遍历到最后一个元数据索引
		for (int i = block_metadata.current_block_id; i < MAX_BLOCK_NUM; i ++)
		{
			// 获取元数据索引
			flash_loadprofile_assign_index_get(&block, i);
			// 要查询的起始时间大于元数据索引的结束时间
			// 元数据索引的起始时间大于要查询的结束时间
			if ((st > block.end_time) || (block.start_time > et))
			{
				// 如果没有找到对应的数据时
				if (first_index_find_flag == 0)
				{
					// 跳过整个块
					if (i != block_metadata.current_block_id)
					{
						e->transactionStartIndex += block.data_num;
						e->transactionEndIndex   += block.data_num;
					}
					// 如果当前是覆盖过一点的块,跳过还没覆盖的数据
					else
					{
						e->transactionStartIndex += block.data_num - block_metadata.current_record_offset;
						e->transactionEndIndex   += block.data_num - block_metadata.current_record_offset;
					}
				}
				// 跳过无关块
				continue;
			}
			//如果块内存在符合时间的数据, 读取该块并筛选符合时间范围的记录
            memset((uint8_t *)&loadprofile_data_arr[0], 0, BLOCK_MAX_RECORD_SIZE * RECORD_SIZE);    // 清空数组中所有的数据
            flash_Read((uint8_t *)&loadprofile_data_arr[0], block.block_addr, BLOCK_MAX_RECORD_SIZE * RECORD_SIZE);     //读取全部的数据放入容器
			
			// 如果是当前写入块, 从当前指针开始遍历
			if (i == block_metadata.current_block_id)
			{
				// 遍历数据项
				for (int j = block_metadata.current_record_offset; j < block.data_num; j++)
				{
					// 筛选符合条件的数据
					// 数据时间 >= 起始时间
					// 数据时间 <= 结束时间
					if ((loadprofile_data_arr[j].load_profile_time >= st) &&
						(et >= loadprofile_data_arr[j].load_profile_time))
					{
						if (first_index_find_flag == 0)
						{
							e->transactionStartIndex += 1;
							e->transactionEndIndex   += 1;
							first_index_find_flag = 1;
						}
						else
						{
							e->transactionEndIndex += 1;
						}
					}
					// 不符合条件
					else
					{
						// 没有找到符合条件的数据,开始和结束索引都增加
						if (first_index_find_flag == 0)
						{
							e->transactionStartIndex += 1;
							e->transactionEndIndex   += 1;
						}
						// 已经找到了对应的索引,代表已经找全所有符合条件的数据
						else
						{
							find_data_end = 1;
							break;
						}
					}
				}
			}
			// 如果不是当前写入数据块, 那么从第一条开始遍历
			else
			{
				// 遍历数据项
				for (int j = 0; j < block.data_num; j ++)
				{
					// 筛选符合条件的数据
					// 数据时间 >= 起始时间
					// 数据时间 <= 结束时间
					if ((loadprofile_data_arr[j].load_profile_time >= st) &&
						(et >= loadprofile_data_arr[j].load_profile_time))
					{
						if (first_index_find_flag == 0)
						{
							e->transactionStartIndex += 1;
							e->transactionEndIndex   += 1;
							first_index_find_flag = 1;
						}
						else
						{
							e->transactionEndIndex += 1;
						}
					}
					// 不符合条件
					else
					{
						// 没有找到符合条件的数据,开始和结束索引都增加
						if (first_index_find_flag == 0)
						{
							e->transactionStartIndex += 1;
							e->transactionEndIndex   += 1;
						}
						// 已经找到了对应的索引,代表已经找全所有符合条件的数据
						else
						{
							find_data_end = 1;
							break;
						}
					}
				}
			}
			// 不需要继续查询block块
			if (find_data_end == 1)   
            {
                break;
            }
		}
		
		// 如果第一轮已经把数据查找完了
		if (find_data_end == 1)
		{
			;
		}
		// 如果第一轮查找完了还有数据没查完 
		else
		{
			// 开始第二轮
			// 从第一个数据块开始遍历查找
			for (int i = 0; i <= block_metadata.current_block_id; i ++)
			{
				// 获取元数据索引
				flash_loadprofile_assign_index_get(&block, i);
				// 要查询的起始时间大于元数据索引的结束时间
				// 元数据索引的起始时间大于要查询的结束时间
				if ((st > block.end_time) || (block.start_time > et))
				{
					// 如果没有找到对应的数据时
					if (first_index_find_flag == 0)
					{
						// 跳过整个块
						if (i != block_metadata.current_block_id)
						{
							e->transactionStartIndex += block.data_num;
							e->transactionEndIndex   += block.data_num;
						}
						// 如果当前是覆盖过一点的块,跳过还没覆盖的数据
						else
						{
							e->transactionStartIndex += block.data_num - block_metadata.current_record_offset;
							e->transactionEndIndex   += block.data_num - block_metadata.current_record_offset;
						}
					}
					// 跳过无关块
					continue;
				}
				
				//如果块内存在符合时间的数据, 读取该块并筛选符合时间范围的记录
				memset((uint8_t *)&loadprofile_data_arr[0], 0, BLOCK_MAX_RECORD_SIZE * RECORD_SIZE);    // 清空数组中所有的数据
				flash_Read((uint8_t *)&loadprofile_data_arr[0], block.block_addr, BLOCK_MAX_RECORD_SIZE * RECORD_SIZE);     //读取全部的数据放入容器
				
				
				// 如果是当前写入块
				if (i == block_metadata.current_block_id)
				{
					// 从0开始遍历 到当前要写入的位置
					for (int j = 0; j < block_metadata.current_record_offset; j++)
					{
						// 筛选符合条件的数据
						// 数据时间 >= 起始时间
						// 数据时间 <= 结束时间
						if ((loadprofile_data_arr[j].load_profile_time >= st) &&
							(et >= loadprofile_data_arr[j].load_profile_time))
						{
							if (first_index_find_flag == 0)
							{
								e->transactionStartIndex += 1;
								e->transactionEndIndex   += 1;
								first_index_find_flag = 1;
							}
							else
							{
								e->transactionEndIndex += 1;
							}
						}
						// 不符合条件
						else
						{
							// 没有找到符合条件的数据,开始和结束索引都增加
							if (first_index_find_flag == 0)
							{
								e->transactionStartIndex += 1;
								e->transactionEndIndex   += 1;
							}
							// 已经找到了对应的索引,代表已经找全所有符合条件的数据
							else
							{
								find_data_end = 1;
								break;
							}
						}
					}
				}
				// 如果不是当前写入数据块
				else
				{
					// 从第一条开始遍历
					for (int j = 0; j < block.data_num; j ++)
					{
						// 筛选符合条件的数据
						// 数据时间 >= 起始时间
						// 数据时间 <= 结束时间
						if ((loadprofile_data_arr[j].load_profile_time >= st) &&
							(et >= loadprofile_data_arr[j].load_profile_time))
						{
							if (first_index_find_flag == 0)
							{
								e->transactionStartIndex += 1;
								e->transactionEndIndex   += 1;
								first_index_find_flag = 1;
							}
							else
							{
								e->transactionEndIndex += 1;
							}
						}
						// 不符合条件
						else
						{
							// 没有找到符合条件的数据,开始和结束索引都增加
							if (first_index_find_flag == 0)
							{
								e->transactionStartIndex += 1;
								e->transactionEndIndex   += 1;
							}
							// 已经找到了对应的索引,代表已经找全所有符合条件的数据
							else
							{
								find_data_end = 1;
								break;
							}
						}
					}
				}
				if (find_data_end == 1)   // 不需要继续查询block块
                {
                    break;
                }
			}
			if (first_index_find_flag == 0)
			{
				// 如果到最后都没有找到, 起始结束索引置为0
				e->transactionStartIndex = e->transactionEndIndex = 0;
			}
		}	
	}
}

/****************************************** loadprofile数据写入 & 元数据更新 ********************************************/
/**********************************************************************
**函数原型:	void loadprofile_data_write(void)
**函数作用:	loadprofile的数据存储
**入口参数:	无
**出口参数:	无
**备    注: 
************************************************************************/
void loadprofile_data_write(void)
{
	BlockIndex current_index_block; // 当前写入的元数据索引
	BlockIndex next_index_block; // 下一个元数据索引
	uint16_t current_block;	// 当前写入的块ID(也就是哪个扇区)
	
	// step1: 获取写入的元数据索引表
	flash_loadprofile_index_get(&current_index_block, &block_metadata);
	current_block = block_metadata.current_block_id;
////	log_print(LL_ALL, "addr:%X",current_index_block.block_addr + block_metadata.current_record_offset * RECORD_SIZE);
////	log_print(LL_ALL, "addr:%X", current_index_block.block_addr);
//////	// 对齐打印负荷数据结构体，字段名左对齐占20字符，数值右对齐保证列对齐
//log_print(LL_ALL,
////          "volt_a    = %2u\n"  // A相电压（uint32_t）
////          "volt_b    = %2u\n"  // B相电压（uint32_t）
////          "volt_c    = %2u\n"  // C相电压（uint32_t）
////          "current_a = %2u\n"  // A相电流（uint32_t）
////          "current_b = %2u\n"  // B相电流（uint32_t）
////          "current_c = %2u\n",  // C相电流（uint32_t）
////		 
////          loadprofile_data.volt_a,
////          loadprofile_data.volt_b,
////          loadprofile_data.volt_c,
////          loadprofile_data.current_a,
////          loadprofile_data.current_b,
////          loadprofile_data.current_c)
//		  
//		  
//          "pf  = %d\n"  // A相电压（uint32_t）
//          "pfa = %d\n"  // B相电压（uint32_t）
//          "pfb = %d\n"  // C相电压（uint32_t）
//          "pfc = %d\n",  // A相电流（uint32_t）

////          "current_b = %2u\n"  // B相电流（uint32_t）
////          "current_c = %2u\n",  // C相电流（uint32_t）
//		 
//          loadprofile_data.power_factor,
//          loadprofile_data.power_factor_a,
//          loadprofile_data.power_factor_b,
//          loadprofile_data.power_factor_c);
//		  
//Delay_ms(500);
//log_print(LL_ALL, 	
//		  "act_power        = %2d\n"  // 有功功率（int32_t，带符号）
//          "act_power_a    	= %2d\n"  // 正向有功电能（uint32_t）
//          "act_power_b   	= %2d\n"  // 反向有功电能（uint32_t）
//          "act_power_c  	= %2d\n"  // 正向无功电能（uint32_t）
//		  "react_power      = %2d\n",  // 无功功率（int32_t，带符号）
//							 
//	      loadprofile_data.act_power,
//          loadprofile_data.act_power_a,
//          loadprofile_data.act_power_b,
//          loadprofile_data.act_power_c,
//          loadprofile_data.react_power);	
	
	// step2: 写入对应的flash地址
	flash_Write((uint8_t *)&loadprofile_data,
                current_index_block.block_addr + block_metadata.current_record_offset * RECORD_SIZE, RECORD_SIZE);
	
	// step3: 整体数据更新
	if (block_metadata.flash_data_num < LOAD_PROFILE_ITEM_MAX)
	{
		// 条数存满 长度不增加
		block_metadata.flash_data_num ++;
	}
	
	// step4: 当前写入块ID的索引更新
	if (block_metadata.current_record_offset + 1 < BLOCK_MAX_RECORD_SIZE)
	{
		// 当前扇区没写完
		block_metadata.current_record_offset += 1;	// 当前写入条数索引 + 1
		next_index_block = current_index_block;	// 下一个写入的数据还是当前元数据索引扇区
	}
	// 当前扇区写完了 要切换到下一个扇区
	else
	{
		// 下一个数据块的条数索引清0
		block_metadata.current_record_offset = 0;
		// 是否超过最大扇区
		if (block_metadata.current_block_id + 1 < MAX_BLOCK_NUM)
		{
			block_metadata.current_block_id += 1;
		}
		// 超过循环到第一个扇区
		else
		{
			block_metadata.current_block_id = 0;
		}
		// 得到下一个元数据索引
		flash_loadprofile_index_get(&next_index_block, &block_metadata);
	}
	
	// step5: 元数据索引表数据更新, 起始时间和结束时间更新
	// 当前扇区没有数据存储过
	if (current_index_block.data_num < BLOCK_MAX_RECORD_SIZE)
	{
		// 条数索引 +1
		current_index_block.data_num += 1;
		// 如果是第一条 更新元数据索引表的起始时间
		if (current_index_block.data_num == 1)
		{
			current_index_block.start_time = loadprofile_data.load_profile_time;
		}
		
		// 更新元数据索引表的结束时间
		current_index_block.end_time = loadprofile_data.load_profile_time;	
	}
	// 当前的扇区数据储存过,需要进行覆盖(循环存储的情况)
	else
	{
		// 元数据索引表的结束时间更新
		current_index_block.end_time = loadprofile_data.load_profile_time;
		// 读取下一条数据的容器
		Load_profile_data_t next_data;

		// 元数据索引表的开始时间更新
		// 如果当前扇区没写完 
		// 该元数据索引扇区的起始时间为下一条数据的时间
		if (next_index_block.block_addr == current_index_block.block_addr)
		{
			// 读取下一条要覆盖的数据时间作为扇区的起始时间
			read_1_flash_records_from_addr(current_index_block.block_addr + block_metadata.current_record_offset * RECORD_SIZE, 
											&next_data);
			
			current_index_block.start_time = next_data.load_profile_time;
		}
		// 扇区覆盖完了
		else
		{
			// 该扇区的起始时间为第一个数据的时间
			// 读取第一个数据的时间
			read_1_flash_records_from_addr(current_index_block.block_addr, &next_data);
			current_index_block.start_time = next_data.load_profile_time;
		}
	}
	
	// 保存元数据到flash
	flash_loadprofile_metadata_save(&current_index_block, current_block);
}

/***********************************************************
	查询主函数: 从指定的start_num条数开始, 最低为1 , 查询指定个数count条数据

	按条数偏移查询函数
***********************************************************/
void  read_n_flash_records_from_addr(uint32_t start_addr, uint32_t count)
{
    memset((uint8_t *)&loadprofile_data_arr[0], 0, 75 * RECORD_SIZE);    // 清空数组中所有的数据
    flash_Read((uint8_t *)&loadprofile_data_arr[0], start_addr, count * RECORD_SIZE);     //读取全部的数据放入容器
}

// 读取指定地址的1条数据
void  read_1_flash_records_from_addr(uint32_t start_addr, Load_profile_data_t * dest_data)
{
    memset((uint8_t *)dest_data, 0,  RECORD_SIZE);     // 清空数据
    flash_Read((uint8_t *)dest_data, start_addr,  RECORD_SIZE);     //读取全部的数据放入容器
}


/***********************************************************
	查询主函数: 从指定的start_num条数开始, 最低为1 , 查询指定个数count条数据

	按条数偏移查询函数
***********************************************************/
void query_by_index(uint32_t start_num, uint32_t count)
{
    if (start_num > LOAD_PROFILE_ITEM_MAX
            || start_num > block_metadata.flash_data_num)   // 开始条数错误大于最大值, 或者开始条数超过目前 值
    {
        return ;
    }

    if (start_num + count - 1 > block_metadata.flash_data_num)   // 查询条数超过已有的总条数
    {
        count = block_metadata.flash_data_num  - start_num  + 1 ; // 查询条数限制, 不能超过最大条数
    }

    uint32_t remaining = count; // 剩余读取条数

    while (remaining > 0)  // 当剩余读取条数>0 , 往下执行
    {
        BlockIndex block = find_block_by_index(start_num);// 调用函数, 获取目标起始数据所在的block块和指向的index
        uint32_t read_count = MIN(remaining,
                                  BLOCK_MAX_RECORD_SIZE - block.find_data_off);  // 读取条数和当前块剩余条数去最小值, 作为这批次能读取的数据
        read_n_flash_records_from_addr(block.block_addr + block.find_data_off * RECORD_SIZE, read_count);
        remaining -= read_count;
        start_num += read_count;
        data_find_num += read_count;
    }
}



