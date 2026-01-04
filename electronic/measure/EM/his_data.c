#include "main.h"
/**
 * @file    his_data.c
 * @author  XiaYe.
 * @version V1.0.0
 * @date    2025-04-21
 * @brief   月度历史数据处理的代码 .
 ******************************************************************************/


Monthly_FLASH_DATA_T monthly_flash_hisdata;	 // 每个月的flash历史数据
His_em_data_num_index_t em_his_data_num_index; // e2 中存储的历史数据数量和索引
Em_period_para_t em_period_data; // 周期数据

Monthly_event_num_t his_event_num_data; // 保存历史数据事件数量

// 当前时间设置
void current_time_set(Time_bcd_t* target_data)
{
    target_data->year = 	rTime.Year;
    target_data->month = 	rTime.Month;
    target_data->day = 		rTime.Date;
    target_data->hour = 	rTime.Hours;
    target_data->minute = rTime.Minutes;
    target_data->second = rTime.Seconds;
}


// 历史数据保存时间判断
void his_data_save_time_judge(void)
{
    static uint8_t save_month = 0x00;

    if(	save_month != rTime.Month && rTime.Date == 0x01 && rTime.Hours == 0x10) //每月的1号上午10点
    {
        save_month = rTime.Month;// 保存月份更新
        gui_timer_Event |= FLAG_ETTIM_HIS_DATA_SAVE;	// 事件标记置位
    }
}


// 每月1号10点钟的flash历史数据存储和e2清空
void flash_his_data_save(void)
{
	// 本月历史数据存入flash
	log_print(LL_ALL, "write:%X", FLASH_HIS_DATA_ADDR + em_his_data_num_index.his_data_flash_index * FLASH_HIS_DATA_SIZE);
    flash_Write( (uint8_t*) &monthly_flash_hisdata, FLASH_HIS_DATA_ADDR + em_his_data_num_index.his_data_flash_index * FLASH_HIS_DATA_SIZE, FLASH_HIS_DATA_SIZE);

	
	log_print(LL_ALL, "data d:%d", monthly_flash_hisdata.for_act_energy);
	log_print(LL_ALL, "data x:%X", monthly_flash_hisdata.for_act_energy);
	
	
	// 保存上月存入的flash索引
	em_his_data_num_index.his_data_current = em_his_data_num_index.his_data_flash_index;
	
    // 写完之后需要跟新历史数据数量, fifo格式写入和读取
    if(em_his_data_num_index.his_data_num < FLASH_HIS_DATA_MAX)  //最多存储12个月数据
    {
        em_his_data_num_index.his_data_num++;
    }

    // e2中flash历史数据索引地址更新, 新数据覆盖老数据
    em_his_data_num_index.his_data_flash_index = (em_his_data_num_index.his_data_flash_index + 1) % FLASH_HIS_DATA_MAX;

	// 历史数据条数和flash存储索引
	Flash_storage_process(Operation_Write, FLASH_OP_HIS_LP_INDEX, (uint8_t*)&em_his_data_num_index);
	
    // 清空本月数据
    memset( (uint8_t *)&monthly_flash_hisdata, 0, FLASH_HIS_DATA_SIZE);
}

// 根据offset读取flash中的数据
void get_hisdata_by_offset(uint8_t offset, Monthly_FLASH_DATA_T * his_data)
{
    uint32_t data_index = 0;

    if((em_his_data_num_index.his_data_num < FLASH_HIS_DATA_MAX ) )
    {
        data_index = offset ;
    }
    else
    {
        data_index = (em_his_data_num_index.his_data_flash_index + offset) % FLASH_HIS_DATA_MAX;
    }
	uint32_t add = FLASH_HIS_DATA_ADDR +  data_index * FLASH_HIS_DATA_SIZE;
	
    flash_Read((uint8_t *)his_data, FLASH_HIS_DATA_ADDR +  data_index * FLASH_HIS_DATA_SIZE, FLASH_HIS_DATA_SIZE );
}

// loadprofile 历史数据的元数据清空, 包括数量, 索引
void flash_loadprofile_hisdata_numindex_reset(void)
{
	loadpf_hisdata.entriesInUse = 0;
	memset(&em_his_data_num_index, 0, sizeof(em_his_data_num_index));
	Flash_storage_process(Operation_Write, FLASH_OP_HIS_LP_INDEX, (uint8_t*)&em_his_data_num_index);
}

/**********************************************************************
**函数原型:	void query_his_data(Monthly_FLASH_DATA_T* his_data, uint8_t his_num)
**函数作用:	查找指定历史loadprofile数据
**入口参数:	Monthly_FLASH_DATA_T* his_data 数据指针
			uint8_t his_num	要查找的历史月份
**出口参数:	
**备    注: 
************************************************************************/
void query_his_data(Monthly_FLASH_DATA_T* his_data, uint8_t his_num)
{
	uint8_t real_index;
	memset(his_data, 0, sizeof(Monthly_FLASH_DATA_T));
	
	// 要查找的历史月份还没存过直接返回
	if (his_num > em_his_data_num_index.his_data_num)
	{
		return;
	}
	
	// 数组存储是0-11  实际输入数值是1-12 做适配
	his_num -= 1;
	log_print(LL_ALL, "his_num:%d", his_num);
	// 确定查找月份的位置
	// 查找月份和最新记录索引的位置关系
	if (his_num <= em_his_data_num_index.his_data_current)
	{
		real_index = em_his_data_num_index.his_data_current - his_num;
	}
	else
	{
		real_index = FLASH_HIS_DATA_MAX - (his_num - em_his_data_num_index.his_data_current);
	}
	log_print(LL_ALL, "current:%d", em_his_data_num_index.his_data_current);
	log_print(LL_ALL, "realindex:%d", real_index);
	log_print(LL_ALL, "read:%X", FLASH_HIS_DATA_ADDR + real_index * FLASH_HIS_DATA_SIZE);
	flash_Read((uint8_t*)his_data, FLASH_HIS_DATA_ADDR + real_index * FLASH_HIS_DATA_SIZE, FLASH_HIS_DATA_SIZE);
}


/**********************************************************************
**函数原型:	void flash_loadprofile_hisdata_reset(void)
**函数作用:	历史loadprofile的数据清空
**入口参数:	无
**出口参数:	无
**备    注: 主要用于校表流程的事件清空
************************************************************************/
void flash_loadprofile_hisdata_reset(void)
{
	loadpf_hisdata.entriesInUse = 0;
	memset((uint8_t*)&monthly_flash_hisdata, 0, FLASH_HIS_DATA_SIZE);
	memset((uint8_t*)&em_his_data_num_index, 0, sizeof(em_his_data_num_index));
	
	// 本月历史数据存入flash
    flash_Write( (uint8_t*) &monthly_flash_hisdata, FLASH_HIS_DATA_ADDR + em_his_data_num_index.his_data_flash_index * FLASH_HIS_DATA_SIZE, FLASH_HIS_DATA_SIZE);

	// 历史数据条数和flash存储索引
	Flash_storage_process(Operation_Write, FLASH_OP_HIS_LP_INDEX, (uint8_t*)&em_his_data_num_index);	
}




