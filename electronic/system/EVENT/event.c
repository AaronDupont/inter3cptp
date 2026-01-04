#include "main.h"
/**
 * @file    event.c
 * @author  XiaYe.
 * @version V1.0.0
 * @date    2025-04-21
 * @brief   事件存储的代码 .
 ******************************************************************************/



e2_event_num_index_t event_num_index; // 事件数据存储数量和索引
event_record_T event_record;



//void  event_loadprofile_save(void)



// 读取指定地址的1条数据
void  read_1_event_from_flashaddr(uint32_t start_addr, Event_data_t * dest_data)
{
    memset((uint8_t *)dest_data , 0,  EVENT_DATA_SIZE);     // 清空数据
    flash_Read((uint8_t *)dest_data, start_addr,  EVENT_DATA_SIZE);     //读取全部的数据放入容器
}

/**************************************修改**************************************/
// 把事件索引存储到flash中
void flash_event_num_index_stroage(void)
{
	// 更新校验
	event_num_index.ui_CRC = Alog_CalcChksum((uint8_t*)&event_num_index, offsetof(e2_event_num_index_t, ui_CRC));
	// 保存事件的数量和index
	flash_Write((uint8_t*)&event_num_index, FLASH_EVENT_NUM_INDEX_ADDR, FLASH_EVENT_NUM_INDEX_SIZE);
}


// 保存1条上盖开盖事件
void flash_up_cover_open_event_save(Event_data_t * event_data_ptr)
{
	// 把日志写入到flash
	flash_Write((uint8_t*)event_data_ptr, FLASH_UP_COVER_OPEN_EVENT_ADDR + event_num_index.meter_up_open_cover.event_index * EVENT_DATA_SIZE, EVENT_DATA_SIZE);
		
	// 索引位置变化
	// 日志最多30条
	if ((event_num_index.meter_up_open_cover.event_index + 1) != EVENT_NUM_MAX)
	{
		event_num_index.meter_up_open_cover.event_index ++;
	}
	else
	{
		event_num_index.meter_up_open_cover.event_index = 0;
	}
	
	if (event_num_index.meter_up_open_cover.event_num < EVENT_NUM_MAX)
	{
		event_num_index.meter_up_open_cover.event_num ++;
	}
	
	// 开盖次数增加 并储存到E2
	MainData.event_data.meter_open_nums ++;
	eeprom_stroage_process(Operation_Write, Running_Event, (uint8_t*)&MainData.event_data, sizeof(MainData.event_data));	
	
	// 保存事件的数量和index
	flash_event_num_index_stroage();
}

// 保存1条上盖关盖事件
void flash_up_cover_close_event_save(Event_data_t * event_data_ptr)
{
	// 把日志写入到flash
	flash_Write((uint8_t*)event_data_ptr, FLASH_UP_COVER_CLOSE_EVENT_ADDR + event_num_index.meter_up_close_cover.event_index * EVENT_DATA_SIZE, EVENT_DATA_SIZE);
	
	// 索引位置变化
	// 日志最多30条
	if ((event_num_index.meter_up_close_cover.event_index + 1) != EVENT_NUM_MAX)
	{
		event_num_index.meter_up_close_cover.event_index ++;
	}
	else
	{
		event_num_index.meter_up_close_cover.event_index = 0;
	}
	
	if (event_num_index.meter_up_close_cover.event_num < EVENT_NUM_MAX)
	{
		event_num_index.meter_up_close_cover.event_num ++;
	}
	
	// 关盖次数增加 并储存到E2
	MainData.event_data.meter_close_nums ++;
	eeprom_stroage_process(Operation_Write, Running_Event, (uint8_t*)&MainData.event_data, sizeof(MainData.event_data));	
	
	// 保存事件的数量和index
	flash_event_num_index_stroage();
}

// 保存1条终端盖开盖事件
void flash_terminal_cover_open_event_save(Event_data_t * event_data_ptr)
{
	// 把日志写入到flash
	flash_Write((uint8_t*)event_data_ptr, FLASH_TERMINAL_COVER_OPEN_EVENT_ADDR + event_num_index.meter_terminal_open_cover.event_index * EVENT_DATA_SIZE, EVENT_DATA_SIZE);
	
	// 索引位置变化
	// 日志最多30条
	if ((event_num_index.meter_terminal_open_cover.event_index + 1) != EVENT_NUM_MAX)
	{
		event_num_index.meter_terminal_open_cover.event_index ++;
	}
	else
	{
		event_num_index.meter_terminal_open_cover.event_index = 0;
	}
	
	if (event_num_index.meter_terminal_open_cover.event_num < EVENT_NUM_MAX)
	{
		event_num_index.meter_terminal_open_cover.event_num ++;
	}
	
	// 开盖次数增加 并储存到E2
	MainData.event_data.meter_open_nums ++;
	eeprom_stroage_process(Operation_Write, Running_Event, (uint8_t*)&MainData.event_data, sizeof(MainData.event_data));	
	
	// 保存事件的数量和index
	flash_event_num_index_stroage();
}

// 保存1条终端盖关盖事件
void flash_terminal_cover_close_event_save(Event_data_t * event_data_ptr)
{
	// 把日志写入到flash
	flash_Write((uint8_t*)event_data_ptr, FLASH_TERMINAL_COVER_CLOSE_EVENT_ADDR + event_num_index.meter_terminal_close_cover.event_index * EVENT_DATA_SIZE, EVENT_DATA_SIZE);
	
	// 索引位置变化
	// 日志最多30条
	if ((event_num_index.meter_terminal_close_cover.event_index + 1) != EVENT_NUM_MAX)
	{
		event_num_index.meter_terminal_close_cover.event_index ++;
	}
	else
	{
		event_num_index.meter_terminal_close_cover.event_index = 0;
	}
	
	if (event_num_index.meter_terminal_close_cover.event_num < EVENT_NUM_MAX)
	{
		event_num_index.meter_terminal_close_cover.event_num ++;
	}
	
	// 关盖次数增加 并储存到E2
	MainData.event_data.meter_close_nums ++;
	eeprom_stroage_process(Operation_Write, Running_Event, (uint8_t*)&MainData.event_data, sizeof(MainData.event_data));	
	
	// 保存事件的数量和index
	flash_event_num_index_stroage();
}

// 保存1条通信模块盖开盖事件
void flash_communicate_cover_open_event_save(Event_data_t * event_data_ptr)
{
	// 把日志写入到flash
	flash_Write((uint8_t*)event_data_ptr, FLASH_COMMUNICATE_COVER_OPEN_EVENT_ADDR + event_num_index.meter_communicate_open_cover.event_index * EVENT_DATA_SIZE, EVENT_DATA_SIZE);
	
	// 索引位置变化
	// 日志最多30条
	if ((event_num_index.meter_communicate_open_cover.event_index + 1) != EVENT_NUM_MAX)
	{
		event_num_index.meter_communicate_open_cover.event_index ++;
	}
	else
	{
		event_num_index.meter_communicate_open_cover.event_index = 0;
	}
	
	if (event_num_index.meter_communicate_open_cover.event_num < EVENT_NUM_MAX)
	{
		event_num_index.meter_communicate_open_cover.event_num ++;
	}
	
//	// 开盖次数增加 并储存到E2
//	MainData.event_data.meter_open_nums ++;
//	eeprom_stroage_process(Operation_Write, Running_Event, (uint8_t*)&MainData.event_data, sizeof(MainData.event_data));	
	
	// 保存事件的数量和index
	flash_event_num_index_stroage();
}

// 保存1条通信模块盖关盖事件
void flash_communicate_cover_close_event_save(Event_data_t * event_data_ptr)
{
	// 把日志写入到flash
	flash_Write((uint8_t*)event_data_ptr, FLASH_COMMUNICATE_COVER_CLOSE_EVENT_ADDR + event_num_index.meter_communicate_close_cover.event_index * EVENT_DATA_SIZE, EVENT_DATA_SIZE);
	
	// 索引位置变化
	// 日志最多30条
	if ((event_num_index.meter_communicate_close_cover.event_index + 1) != EVENT_NUM_MAX)
	{
		event_num_index.meter_communicate_close_cover.event_index ++;
	}
	else
	{
		event_num_index.meter_communicate_close_cover.event_index = 0;
	}
	
	if (event_num_index.meter_communicate_close_cover.event_num < EVENT_NUM_MAX)
	{
		event_num_index.meter_communicate_close_cover.event_num ++;
	}
	
//	// 开盖次数增加 并储存到E2
//	MainData.event_data.meter_open_nums ++;
//	eeprom_stroage_process(Operation_Write, Running_Event, (uint8_t*)&MainData.event_data, sizeof(MainData.event_data));	
	
	// 保存事件的数量和index
	flash_event_num_index_stroage();
}

// 保存1条上电事件
void flash_power_up_event_save(Event_data_t * event_data_ptr)
{
	// 把日志写入到flash
	flash_Write((uint8_t*)event_data_ptr, FLASH_POWER_UP_EVENT_ADDR + event_num_index.meter_power_up.event_index * EVENT_DATA_SIZE, EVENT_DATA_SIZE);
	// 索引位置变化
	// 日志最多30条
	if ((event_num_index.meter_power_up.event_index + 1) != EVENT_NUM_MAX)
	{
		event_num_index.meter_power_up.event_index ++;
	}
	else
	{
		event_num_index.meter_power_up.event_index = 0;
	}
	
	if (event_num_index.meter_power_up.event_num < EVENT_NUM_MAX)
	{
		event_num_index.meter_power_up.event_num ++;
	}
	// 保存事件的数量和index
	flash_event_num_index_stroage();
}

// 保存1条掉电事件
void flash_power_down_event_save(Event_data_t * event_data_ptr)
{
	
	// 把日志写入到flash
	flash_Write((uint8_t*)event_data_ptr, FLASH_POWER_DOWN_EVENT_ADDR + event_num_index.meter_power_down.event_index * EVENT_DATA_SIZE, EVENT_DATA_SIZE);
	
	// 索引位置变化
	// 日志最多30条
	if ((event_num_index.meter_power_down.event_index + 1) != EVENT_NUM_MAX)
	{
		event_num_index.meter_power_down.event_index ++;
	}
	else
	{
		event_num_index.meter_power_down.event_index = 0;
	}
	
	if (event_num_index.meter_power_down.event_num < EVENT_NUM_MAX)
	{
		event_num_index.meter_power_down.event_num ++;
	}
	
	// 保存事件的数量和index
	flash_event_num_index_stroage();
}

// 保存1条欠压事件
void flash_bat_low_event_save(Event_data_t * event_data_ptr)
{
	// 把日志写入到flash
	flash_Write((uint8_t*)event_data_ptr, FLASH_BAT_LOW_EVENT_ADDR + event_num_index.meter_bat_low.event_index * EVENT_DATA_SIZE, EVENT_DATA_SIZE);
	
	// 索引位置变化
	// 日志最多30条
	if ((event_num_index.meter_bat_low.event_index + 1) != EVENT_NUM_MAX)
	{
		event_num_index.meter_bat_low.event_index ++;
	}
	else
	{
		event_num_index.meter_bat_low.event_index = 0;
	}
	
	if (event_num_index.meter_bat_low.event_num < EVENT_NUM_MAX)
	{
		event_num_index.meter_bat_low.event_num ++;
	}
	
	// 保存事件的数量和index
	flash_event_num_index_stroage();
}

// 保存1条磁检测事件
void flash_magnetic_event_save(Event_data_t * event_data_ptr)
{
	// 把日志写入到flash
	flash_Write((uint8_t*)event_data_ptr, FLASH_MAGNETIC_EVENT_ADDR + event_num_index.meter_magnetic.event_index * EVENT_DATA_SIZE, EVENT_DATA_SIZE);
	
	// 索引位置变化
	// 日志最多30条
	if ((event_num_index.meter_magnetic.event_index + 1) != EVENT_NUM_MAX)
	{
		event_num_index.meter_magnetic.event_index ++;
	}
	else
	{
		event_num_index.meter_magnetic.event_index = 0;
	}
	
	if (event_num_index.meter_magnetic.event_num < EVENT_NUM_MAX)
	{
		event_num_index.meter_magnetic.event_num ++;
	}
	
	// 保存事件的数量和index
	flash_event_num_index_stroage();
}

// 保存1条旁路事件
void flash_bypass_event_save(Event_data_t * event_data_ptr)
{
	// 把日志写入到flash
	flash_Write((uint8_t*)event_data_ptr, FLASH_BYPASS_EVENT_ADDR + event_num_index.meter_bypass.event_index * EVENT_DATA_SIZE, EVENT_DATA_SIZE);
	
	// 索引位置变化
	// 日志最多30条
	if ((event_num_index.meter_bypass.event_index + 1) != EVENT_NUM_MAX)
	{
		event_num_index.meter_bypass.event_index ++;
	}
	else
	{
		event_num_index.meter_bypass.event_index = 0;
	}
	
	if (event_num_index.meter_bypass.event_num < EVENT_NUM_MAX)
	{
		event_num_index.meter_bypass.event_num ++;
	}
	
	// 保存事件的数量和index
	flash_event_num_index_stroage();
}

// 保存1条IC刷卡事件
void flash_ic_event_save(Event_data_t * event_data_ptr)
{
	// 把日志写入到flash
	flash_Write((uint8_t*)event_data_ptr, FLASH_IC_EVENT_ADDR + event_num_index.meter_ic.event_index * EVENT_DATA_SIZE, EVENT_DATA_SIZE);
	
	// 索引位置变化
	// 日志最多30条
	if ((event_num_index.meter_ic.event_index + 1) != EVENT_NUM_MAX)
	{
		event_num_index.meter_ic.event_index ++;
	}
	else
	{
		event_num_index.meter_ic.event_index = 0;
	}
	
	if (event_num_index.meter_ic.event_num < EVENT_NUM_MAX)
	{
		event_num_index.meter_ic.event_num ++;
	}
	
	// 保存事件的数量和index
	flash_event_num_index_stroage();
}

// 保存1条过载事件
void flash_overpower_event_save(Event_data_t * event_data_ptr)
{
	// 把日志写入到flash
	flash_Write((uint8_t*)event_data_ptr, FLASH_OVERPOWER_EVENT_ADDR + event_num_index.meter_over_power.event_index * EVENT_DATA_SIZE, EVENT_DATA_SIZE);
	
	// 索引位置变化
	// 日志最多30条
	if ((event_num_index.meter_over_power.event_index + 1) != EVENT_NUM_MAX)
	{
		event_num_index.meter_over_power.event_index ++;
	}
	else
	{
		event_num_index.meter_over_power.event_index = 0;
	}
	
	if (event_num_index.meter_over_power.event_num < EVENT_NUM_MAX)
	{
		event_num_index.meter_over_power.event_num ++;
	}
	
	// 保存事件的数量和index
	flash_event_num_index_stroage();
}

// 保存1条过流事件
void flash_overcurrent_event_save(Event_data_t * event_data_ptr)
{
	// 把日志写入到flash
	flash_Write((uint8_t*)event_data_ptr, FLASH_OVERCURRENT_EVENT_ADDR + event_num_index.meter_over_current.event_index * EVENT_DATA_SIZE, EVENT_DATA_SIZE);
	
	// 索引位置变化
	// 日志最多30条
	if ((event_num_index.meter_over_current.event_index + 1) != EVENT_NUM_MAX)
	{
		event_num_index.meter_over_current.event_index ++;
	}
	else
	{
		event_num_index.meter_over_current.event_index = 0;
	}
	
	if (event_num_index.meter_over_current.event_num < EVENT_NUM_MAX)
	{
		event_num_index.meter_over_current.event_num ++;
	}
	
	// 保存事件的数量和index
	flash_event_num_index_stroage();
}
// 保存1条过压事件
void flash_overvolt_event_save(Event_data_t * event_data_ptr)
{
	// 把日志写入到flash
	flash_Write((uint8_t*)event_data_ptr, FLASH_OVERVOLT_EVENT_ADDR + event_num_index.meter_over_volt.event_index * EVENT_DATA_SIZE, EVENT_DATA_SIZE);
	
	// 索引位置变化
	// 日志最多30条
	if ((event_num_index.meter_over_volt.event_index + 1) != EVENT_NUM_MAX)
	{
		event_num_index.meter_over_volt.event_index ++;
	}
	else
	{
		event_num_index.meter_over_volt.event_index = 0;
	}
	
	if (event_num_index.meter_over_volt.event_num < EVENT_NUM_MAX)
	{
		event_num_index.meter_over_volt.event_num ++;
	}
	
	// 保存事件的数量和index
	flash_event_num_index_stroage();
}

// 保存1条欠压事件
void flash_lowvolt_event_save(Event_data_t * event_data_ptr)
{
	// 把日志写入到flash
	flash_Write((uint8_t*)event_data_ptr, FLASH_LOWVOLT_EVENT_ADDR + event_num_index.meter_low_volt.event_index * EVENT_DATA_SIZE, EVENT_DATA_SIZE);
	
	// 索引位置变化
	// 日志最多30条
	if ((event_num_index.meter_low_volt.event_index + 1) != EVENT_NUM_MAX)
	{
		event_num_index.meter_low_volt.event_index ++;
	}
	else
	{
		event_num_index.meter_low_volt.event_index = 0;
	}
	
	if (event_num_index.meter_low_volt.event_num < EVENT_NUM_MAX)
	{
		event_num_index.meter_low_volt.event_num ++;
	}
	
	// 保存事件的数量和index
	flash_event_num_index_stroage();
}
// 保存1条反向电流事件
void flash_reverse_event_save(Event_data_t * event_data_ptr)
{
	// 把日志写入到flash
	flash_Write((uint8_t*)event_data_ptr, FLASH_REVERSE_EVENT_ADDR + event_num_index.meter_reverse.event_index * EVENT_DATA_SIZE, EVENT_DATA_SIZE);
	
	// 索引位置变化
	// 日志最多30条
	if ((event_num_index.meter_reverse.event_index + 1) != EVENT_NUM_MAX)
	{
		event_num_index.meter_reverse.event_index ++;
	}
	else
	{
		event_num_index.meter_reverse.event_index = 0;
	}
	
	if (event_num_index.meter_reverse.event_num < EVENT_NUM_MAX)
	{
		event_num_index.meter_reverse.event_num ++;
	}
	
	// 保存事件的数量和index
	flash_event_num_index_stroage();
}
// 保存1条缺相事件
void flash_missphase_event_save(Event_data_t * event_data_ptr)
{
	// 把日志写入到flash
	flash_Write((uint8_t*)event_data_ptr, FLASH_MISSPHASE_EVENT_ADDR + event_num_index.meter_missphase.event_index * EVENT_DATA_SIZE, EVENT_DATA_SIZE);
	
	// 索引位置变化
	// 日志最多30条
	if ((event_num_index.meter_missphase.event_index + 1) != EVENT_NUM_MAX)
	{
		event_num_index.meter_missphase.event_index ++;
	}
	else
	{
		event_num_index.meter_missphase.event_index = 0;
	}
	
	if (event_num_index.meter_missphase.event_num < EVENT_NUM_MAX)
	{
		event_num_index.meter_missphase.event_num ++;
	}
	
	// 保存事件的数量和index
	flash_event_num_index_stroage();
}
// 保存1条相位错误连接事件
void flash_errphase_event_save(Event_data_t * event_data_ptr)
{
	// 把日志写入到flash
	flash_Write((uint8_t*)event_data_ptr, FLASH_ERRPHASE_EVENT_ADDR + event_num_index.meter_errphase.event_index * EVENT_DATA_SIZE, EVENT_DATA_SIZE);
	
	// 索引位置变化
	// 日志最多30条
	if ((event_num_index.meter_errphase.event_index + 1) != EVENT_NUM_MAX)
	{
		event_num_index.meter_errphase.event_index ++;
	}
	else
	{
		event_num_index.meter_errphase.event_index = 0;
	}
	
	if (event_num_index.meter_errphase.event_num < EVENT_NUM_MAX)
	{
		event_num_index.meter_errphase.event_num ++;
	}
	
	// 保存事件的数量和index
	flash_event_num_index_stroage();
}
// 保存1条高温事件
void flash_hightemp_event_save(Event_data_t * event_data_ptr)
{
	// 把日志写入到flash
	flash_Write((uint8_t*)event_data_ptr, FLASH_HIGHTEMP_EVENT_ADDR + event_num_index.meter_hightemp.event_index * EVENT_DATA_SIZE, EVENT_DATA_SIZE);
	
	// 索引位置变化
	// 日志最多30条
	if ((event_num_index.meter_hightemp.event_index + 1) != EVENT_NUM_MAX)
	{
		event_num_index.meter_hightemp.event_index ++;
	}
	else
	{
		event_num_index.meter_hightemp.event_index = 0;
	}
	
	if (event_num_index.meter_hightemp.event_num < EVENT_NUM_MAX)
	{
		event_num_index.meter_errphase.event_num ++;
	}
	
	// 保存事件的数量和index
	flash_event_num_index_stroage();
}
// 保存1条低温事件
void flash_lowtemp_event_save(Event_data_t * event_data_ptr)
{
	// 把日志写入到flash
	flash_Write((uint8_t*)event_data_ptr, FLASH_LOWTEMP_EVENT_ADDR + event_num_index.meter_lowtemp.event_index * EVENT_DATA_SIZE, EVENT_DATA_SIZE);
	
	// 索引位置变化
	// 日志最多30条
	if ((event_num_index.meter_lowtemp.event_index + 1) != EVENT_NUM_MAX)
	{
		event_num_index.meter_lowtemp.event_index ++;
	}
	else
	{
		event_num_index.meter_lowtemp.event_index = 0;
	}
	
	if (event_num_index.meter_lowtemp.event_num < EVENT_NUM_MAX)
	{
		event_num_index.meter_errphase.event_num ++;
	}
	
	// 保存事件的数量和index
	flash_event_num_index_stroage();
}
// 保存1条掉零线事件
void flash_neutralerr_event_save(Event_data_t * event_data_ptr)
{
	// 把日志写入到flash
	flash_Write((uint8_t*)event_data_ptr, FLASH_NEUTRALERR_EVENT_ADDR + event_num_index.meter_neutralerr.event_index * EVENT_DATA_SIZE, EVENT_DATA_SIZE);
	
	// 索引位置变化
	// 日志最多30条
	if ((event_num_index.meter_neutralerr.event_index + 1) != EVENT_NUM_MAX)
	{
		event_num_index.meter_neutralerr.event_index ++;
	}
	else
	{
		event_num_index.meter_neutralerr.event_index = 0;
	}
	
	if (event_num_index.meter_neutralerr.event_num < EVENT_NUM_MAX)
	{
		event_num_index.meter_errphase.event_num ++;
	}
	
	// 保存事件的数量和index
	flash_event_num_index_stroage();
}
 

/**********************************************************************
**函数原型:	
**函数作用:	低功耗下的事件记录
**入口参数:	无
**出口参数:	无
**备    注: 在低功耗下先将事件时间记录下来，上电在存储事件
************************************************************************/
void cache_event_storage(void)
{
	// 获取触发时间
	gxtime tmp_gt = clock1.time;
	uint32_t event_create_ts;
	time_addMinutes(&tmp_gt, clock1.timeZone);
	event_create_ts = time_toUnixTime2(&tmp_gt);

	// 上盖开盖事件
	if (gui_write_ee_flash_Event & FLAG_WRITE_EE_MCOVER_OPEN_EVENT)
	{
		event_record.mcover_open[event_record.mcover_open_index] = event_create_ts;
		event_record.log_register_T.type_T.mcover_open = 1;
		event_record.mcover_open_num ++;
		event_record.mcover_open_index = (event_record.mcover_open_index + 1) % 10;
		gui_write_ee_flash_Event &= ~FLAG_WRITE_EE_MCOVER_OPEN_EVENT;
	}
	// 上盖关盖事件
	else if (gui_write_ee_flash_Event & FLAG_WRITE_EE_MCOVER_CLOSE_EVENT)
	{
		event_record.mcover_close[event_record.mcover_close_index] = event_create_ts;
		event_record.log_register_T.type_T.mcover_close = 1;
		event_record.mcover_close_num ++;
		event_record.mcover_close_index = (event_record.mcover_close_index + 1) % 10;			
		gui_write_ee_flash_Event &= ~FLAG_WRITE_EE_MCOVER_CLOSE_EVENT;
	}
	// 终端盖开盖事件
	else if (gui_write_ee_flash_Event & FLAG_WRITE_EE_TCOVER_OPEN_EVENT)
	{
		event_record.tcover_open[event_record.tcover_open_index] = event_create_ts;
		event_record.log_register_T.type_T.tcover_open = 1;
		event_record.tcover_open_num ++;
		event_record.tcover_open_index = (event_record.tcover_open_index + 1) % 10;
		gui_write_ee_flash_Event &= ~FLAG_WRITE_EE_TCOVER_OPEN_EVENT;
	}
	// 终端盖关盖事件
	else if (gui_write_ee_flash_Event & FLAG_WRITE_EE_TCOVER_CLOSE_EVENT)
	{
		event_record.tcover_close[event_record.tcover_close_index] = event_create_ts;
		event_record.log_register_T.type_T.tcover_close = 1;
		event_record.tcover_close_num ++;
		event_record.tcover_close_index = (event_record.tcover_close_index + 1) % 10;	
		gui_write_ee_flash_Event &= ~FLAG_WRITE_EE_TCOVER_CLOSE_EVENT;
	}
	// 通信模块盖开盖事件
	else if (gui_write_ee_flash_Event & FLAG_WRITE_EE_COMMCOVER_OPEN_EVENT)
	{
		event_record.ccover_open[event_record.ccover_open_index] = event_create_ts;
		event_record.log_register_T.type_T.ccover_open = 1;
		event_record.ccover_open_num ++;
		event_record.ccover_open_index = (event_record.ccover_open_index + 1) % 10;			
		gui_write_ee_flash_Event &= ~FLAG_WRITE_EE_COMMCOVER_OPEN_EVENT;
	}
	// 通信模块盖关盖事件
	else if (gui_write_ee_flash_Event & FLAG_WRITE_EE_COMMCOVER_CLOSE_EVENT)
	{
		event_record.ccover_close[event_record.ccover_close_index] = event_create_ts;
		event_record.log_register_T.type_T.ccover_close = 1;
		event_record.ccover_close_num ++;
		event_record.ccover_close_index = (event_record.ccover_close_index + 1) % 10;
		gui_write_ee_flash_Event &= ~FLAG_WRITE_EE_COMMCOVER_CLOSE_EVENT;
	}

}

/**********************************************************************
**函数原型:	uint32_t event_log_get_cache(uint32_t loadpf_code_op_rt)
**函数作用: 将事件触发的缓存记录读出
**入口参数:	uint32_t loadpf_code_op_rt 对应的事件
**出口参数:	事件缓存的记录时间
**备    注: 
************************************************************************/
uint32_t event_log_get_cache(uint32_t loadpf_code_op_rt, Event_data_t* event)
{
	if (event_record.log_register_T.logtype != 0)
	{
		uint8_t read_index = 0;
		switch (loadpf_code_op_rt)
		{
			// 上盖开盖事件
			case GURUX_EVENT_CODES_UP_COVER_OPEN:
				// 存储的缓存事件都记录完了把标志清除
				if (event_record.mcover_open_num - 1 == 0)
				{
					event_record.log_register_T.type_T.mcover_open = 0;
				}
				event_record.mcover_open_num --;
				// 获取读取缓存的索引
				read_index = event_record.mcover_open_read_index;
				event_record.mcover_open_read_index = (event_record.mcover_open_read_index + 1) % 10;
				return event_record.mcover_open[read_index];
				break;
			
			// 上盖关盖事件
			case GURUX_EVENT_CODES_UP_COVER_CLOSE:
				// 存储的缓存事件都记录完了把标志清除
				if (event_record.mcover_close_num - 1 == 0)
				{
					event_record.log_register_T.type_T.mcover_close = 0;
				}
				event_record.mcover_close_num --;
				// 获取读取缓存的索引
				read_index = event_record.mcover_close_read_index;
				event_record.mcover_close_read_index = (event_record.mcover_close_read_index + 1) % 10;
				return event_record.mcover_close[read_index];
				
				break;
			
			// 终端盖开盖事件
			case GURUX_EVENT_CODES_TERMINAL_COVER_OPEN:
				// 存储的缓存事件都记录完了把标志清除
				if (event_record.tcover_open_num - 1 == 0)
				{
					event_record.log_register_T.type_T.tcover_open = 0;
				}
				event_record.tcover_open_num --;
				// 获取读取缓存的索引
				read_index = event_record.tcover_open_read_index;
				event_record.tcover_open_read_index = (event_record.tcover_open_read_index + 1) % 10;
				return event_record.tcover_open[read_index];
				break;
			
			// 终端盖关盖事件
			case GURUX_EVENT_CODES_TERMINAL_COVER_CLOSE:
				// 存储的缓存事件都记录完了把标志清除
				if (event_record.tcover_close_num - 1 == 0)
				{
					event_record.log_register_T.type_T.tcover_close = 0;
				}
				event_record.tcover_close_num --;
				// 获取读取缓存的索引
				read_index = event_record.tcover_close_read_index;
				event_record.tcover_close_read_index = (event_record.tcover_close_read_index + 1) % 10;
				return event_record.tcover_close[read_index];
				break;
			
			// 通讯盖开盖事件
			case GURUX_EVENT_CODES_COMMUNICATE_COVER_OPEN:
				// 存储的缓存事件都记录完了把标志清除
				if (event_record.ccover_open_num - 1 == 0)
				{
					event_record.log_register_T.type_T.ccover_open = 0;
				}
				event_record.ccover_open_num --;
				// 获取读取缓存的索引
				read_index = event_record.ccover_open_read_index;
				event_record.ccover_open_read_index = (event_record.ccover_open_read_index + 1) % 10;
				return event_record.ccover_open[read_index];
				break;
			
			// 通讯盖关盖事件
			case GURUX_EVENT_CODES_COMMUNICATE_COVER_CLOSE:
				// 存储的缓存事件都记录完了把标志清除
				if (event_record.ccover_close_num - 1 == 0)
				{
					event_record.log_register_T.type_T.ccover_close = 0;
				}
				event_record.ccover_close_num --;
				// 获取读取缓存的索引
				read_index = event_record.ccover_close_read_index;
				event_record.ccover_close_read_index = (event_record.ccover_close_read_index + 1) % 10;
				return event_record.ccover_close[read_index];
				break;		
			
			default:
				break;
		}
	
	}
	// 如果不是低功耗下触发的直接返回时间
	return event->event_ts;
}
/**********************************************************************
**函数原型:	void flash_event_reset(void)
**函数作用:	事件清空
**入口参数:	无
**出口参数:	无
**备    注: 主要用于校表流程的事件清空
************************************************************************/
void flash_event_reset(void)
{
	
	memset(&event_num_index, 0x00, sizeof(event_num_index));

	loadpf_upcover_open_event.entriesInUse = 0;			
	loadpf_upcover_close_event.entriesInUse = 0;		
	loadpf_termcover_open_event.entriesInUse = 0;	
	loadpf_termcover_close_event.entriesInUse = 0;	
	loadpf_commcover_open_event.entriesInUse = 0;	
	loadpf_commcover_close_event.entriesInUse = 0;	
	loadpf_power_up_event.entriesInUse = 0;
	loadpf_power_down_event.entriesInUse = 0;
	loadpf_bat_low_event.entriesInUse = 0;
	loadpf_magnetic_event.entriesInUse = 0;
	loadpf_bypass_event.entriesInUse = 0;
	loadpf_ic_event.entriesInUse = 0;
	loadpf_overpower_event.entriesInUse = 0;		
	loadpf_overcurrent_event.entriesInUse = 0;		
	loadpf_overvolt_event.entriesInUse = 0;			
	loadpf_lowvolt_event.entriesInUse = 0;			
	loadpf_reverse_event.entriesInUse = 0;			
	loadpf_missphase_event.entriesInUse = 0;		
	loadpf_errphase_event.entriesInUse = 0;			
	loadpf_hightemp_event.entriesInUse = 0;			
	loadpf_lowtemp_event.entriesInUse = 0;			
	loadpf_neutralerr_event.entriesInUse = 0;		
	
	MainData.event_data.meter_open_nums = 0;
	MainData.event_data.meter_close_nums = 0;
	eeprom_stroage_process(Operation_Write, Running_Event, (uint8_t*)&MainData.event_data, sizeof(MainData.event_data));	
	
	// 保存事件的数量和index
	flash_event_num_index_stroage();
	
}