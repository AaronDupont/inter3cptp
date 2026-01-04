#include "main.h"

///**
// * @file    max_demand.c
// * @author  XiaYe.
// * @version V1.0.0
// * @date    2025-04-21
// * @brief    最大视在功率需量部分的代码 .
// ******************************************************************************/
// 存储的历史最大需量数据数量和索引
his_demand_num_index_T his_demand_num_index;
// 当月最大需量数据
demand_record_T demand_record;
/**********************************************************************
**函数原型:	Demand_Status_T max_demand_data_update(void)
**函数作用:	最大需量检测
**入口参数:	无
**出口参数:	返回对应需要更新需量的状态
**备    注:
************************************************************************/
Demand_data_T max_demand_active = {0};		// 有功最大需量数据结构体
Demand_data_T max_demand_reactive = {0};	// 无功最大需量数据结构体
Demand_Status_T max_demand_data_update(void)
{
	// 最大需量更新状态
	Demand_Status_T Demand_Status;
	Demand_Status.Register_T.Demand_Status = 0;
	// 比较出三相中最大有功功率值
	uint32_t active_power = abs(Compare_Max(EM_Read_Module.EnergyP[E_PHS_A], EM_Read_Module.EnergyP[E_PHS_B], EM_Read_Module.EnergyP[E_PHS_C]));
	// 比较出三相中最大无功功率值
	uint32_t reactive_power = abs(Compare_Max(EM_Read_Module.EnergyQ[E_PHS_A], EM_Read_Module.EnergyQ[E_PHS_B], EM_Read_Module.EnergyQ[E_PHS_C]));
	
	// 有功功率
	// 正向
	if (EM_Read_Module.PF > 0)
	{
		// 发现更大的功率需量, 正向有功需量记录
		if (active_power > max_demand_active.power_data.forpower)
		{
			max_demand_active.power_data.forpower = active_power;
		}
		// 对应费率所属需量指针
		uint32_t* rate_act_md_ptr;
		
		// 不同费率判断
		switch (current_rate)
		{
			case 2:
				rate_act_md_ptr = &max_demand_active.power_data_r2.forpower;
				break;
		
			case 3:
				rate_act_md_ptr = &max_demand_active.power_data_r3.forpower;
				break;
		
			case 4:
				rate_act_md_ptr = &max_demand_active.power_data_r4.forpower;
				break;
			
			case 5:
				rate_act_md_ptr = &max_demand_active.power_data_r5.forpower;
				break;
			
			case 6:
				rate_act_md_ptr = &max_demand_active.power_data_r6.forpower;
				break;
			
			case 7:
				rate_act_md_ptr = &max_demand_active.power_data_r7.forpower;
				break;
			
			case 8:
				rate_act_md_ptr = &max_demand_active.power_data_r8.forpower;
			
			default:
				rate_act_md_ptr = &max_demand_active.power_data_r1.forpower;
				break;
		}
		// 发现更大的功率需量, 正向有功需量记录
		if (active_power > *rate_act_md_ptr)
		{
			*rate_act_md_ptr = active_power;
			// 有新的最大需量标志
			Demand_Status.Register_T.Demand_Status_Register_T.demand_act = 1;
		}
	}
	// 反向
	else
	{
		// 发现更大的功率需量, 反向有功需量记录
		if (active_power > max_demand_active.power_data.revepower)
		{
			max_demand_active.power_data.revepower = active_power;
		}
		
		// 对应费率所属需量指针
		uint32_t* rate_act_md_ptr;
		
		// 不同费率判断
		switch (current_rate)
		{
			case 2:
				rate_act_md_ptr = &max_demand_active.power_data_r2.revepower;
				break;
		
			case 3:
				rate_act_md_ptr = &max_demand_active.power_data_r3.revepower;
				break;
		
			case 4:
				rate_act_md_ptr = &max_demand_active.power_data_r4.revepower;
				break;
			
			case 5:
				rate_act_md_ptr = &max_demand_active.power_data_r5.revepower;
				break;
			
			case 6:
				rate_act_md_ptr = &max_demand_active.power_data_r6.revepower;
				break;
			
			case 7:
				rate_act_md_ptr = &max_demand_active.power_data_r7.revepower;
				break;
			
			case 8:
				rate_act_md_ptr = &max_demand_active.power_data_r8.revepower;
				break;
			
			default:
				rate_act_md_ptr = &max_demand_active.power_data_r1.revepower;
				break;
		}
		
		// 发现更大的功率需量, 反向有功需量记录
		if (active_power > *rate_act_md_ptr)
		{
			*rate_act_md_ptr = active_power;
			// 有新的最大需量标志
			Demand_Status.Register_T.Demand_Status_Register_T.demand_act_reve = 1;
		}		
	}
	
	
	
	// 无功功率
	// 正向
	if (EM_Read_Module.PF_REACTIVE > 0)
	{
		// 发现更大的功率需量, 正向有功需量记录
		if (reactive_power > max_demand_reactive.power_data.forpower)
		{
			max_demand_reactive.power_data.forpower = reactive_power;
		}
		// 对应费率所属需量指针
		uint32_t* rate_act_md_ptr;
		
		// 不同费率判断
		switch (current_rate)
		{
			case 2:
				rate_act_md_ptr = &max_demand_reactive.power_data_r2.forpower;
				break;
		
			case 3:
				rate_act_md_ptr = &max_demand_reactive.power_data_r3.forpower;
				break;
		
			case 4:
				rate_act_md_ptr = &max_demand_reactive.power_data_r4.forpower;
				break;
			
			case 5:
				rate_act_md_ptr = &max_demand_reactive.power_data_r5.forpower;
				break;
			
			case 6:
				rate_act_md_ptr = &max_demand_reactive.power_data_r6.forpower;
				break;
			
			case 7:
				rate_act_md_ptr = &max_demand_reactive.power_data_r7.forpower;
				break;
			
			case 8:
				rate_act_md_ptr = &max_demand_reactive.power_data_r8.forpower;
				break;
		
			default:
				rate_act_md_ptr = &max_demand_reactive.power_data_r1.forpower;
				break;
		}
		// 发现更大的功率需量, 正向有功需量记录
		if (reactive_power > *rate_act_md_ptr)
		{
			*rate_act_md_ptr = reactive_power;
			// 有新的最大需量标志
			Demand_Status.Register_T.Demand_Status_Register_T.demand_react = 1;
		}
	}
	else
	{
		// 发现更大的功率需量, 反向有功需量记录
		if (reactive_power > max_demand_reactive.power_data.revepower)
		{
			max_demand_reactive.power_data.revepower = reactive_power;
		}
		
		// 对应费率所属需量指针
		uint32_t* rate_act_md_ptr;
		
		// 不同费率判断
		switch (current_rate)
		{
			case 2:
				rate_act_md_ptr = &max_demand_reactive.power_data_r2.revepower;
				break;
		
			case 3:
				rate_act_md_ptr = &max_demand_reactive.power_data_r3.revepower;
				break;
			
			case 4:
				rate_act_md_ptr = &max_demand_reactive.power_data_r4.revepower;
				break;
			
			case 5:
				rate_act_md_ptr = &max_demand_reactive.power_data_r5.revepower;
				break;
			
			case 6:
				rate_act_md_ptr = &max_demand_reactive.power_data_r6.revepower;
				break;
			
			case 7:
				rate_act_md_ptr = &max_demand_reactive.power_data_r7.revepower;
				break;
			
			case 8:
				rate_act_md_ptr = &max_demand_reactive.power_data_r8.revepower;
				break;
			
			default:
				rate_act_md_ptr = &max_demand_reactive.power_data_r1.revepower;
				break;
		}
		
		// 发现更大的功率需量, 反向有功需量记录
		if (reactive_power > *rate_act_md_ptr)
		{
			*rate_act_md_ptr = reactive_power;
			// 有新的最大需量标志
			Demand_Status.Register_T.Demand_Status_Register_T.demand_react_reve = 1;
		}		
	}

	// 返回需量更新状态
	return Demand_Status;
}


/**********************************************************************
**函数原型:	static void demand_updata_prepare(Demand_ALL_AND_RATE_T* record,
								  Demand_data_T* demand,
								  uint8_t rate,
								  gxtime time,
								  Demand_TYPE_T dir)
**函数作用:	最大需量数据存储预处理
**入口参数:	demand_record_T* record	需量储存结构体
            Demand_data_T* demand 需量记录结构体
            uint8_t rate 当前费率
            gxtime time	捕获时间
			Demand_Direction_T dir 正反向需量类型 
**出口参数:	返回对应需要更新需量的状态
**备    注:
************************************************************************/
static void demand_updata_prepare(Demand_ALL_AND_RATE_T* record,
								  Demand_data_T* demand,
								  uint8_t rate,
								  gxtime time,
								  Demand_Direction_T dir)
{
	uint32_t base_power;
	// 确定保存的正反向数据
	if (dir == Demand_Forward)
	{
		base_power = demand->power_data.forpower;
		memcpy(&demandRegister_foract_all.captureTime, &time, sizeof(gxtime));
	}
	else
	{
		base_power = demand->power_data.revepower;
		memcpy(&demandRegister_reveact_all.captureTime, &time, sizeof(gxtime));
	}
	
	
	// 更新总最大需量
	record->power_data.power = base_power;
	record->power_data.captureTime = time;
	
	
	// 更新对应费率的最大需量
	switch (rate)
	{
		case 2:
		{
			// 确定保存的正反向数据
			if (dir == Demand_Forward)
			{
				base_power = demand->power_data_r2.forpower;
				memcpy(&demandRegister_foract_r2.captureTime, &time, sizeof(gxtime));
			}
			else
			{
				base_power = demand->power_data_r2.revepower;
				memcpy(&demandRegister_reveact_r2.captureTime, &time, sizeof(gxtime));
			}
			
			record->power_data_r2.power = base_power;
			record->power_data_r2.captureTime = time;
		}
		break;
		
		case 3:
		{
			// 确定保存的正反向数据
			if (dir == Demand_Forward)
			{
				base_power = demand->power_data_r3.forpower;
				memcpy(&demandRegister_foract_r3.captureTime, &time, sizeof(gxtime));
			}
			else
			{
				base_power = demand->power_data_r3.revepower;
				memcpy(&demandRegister_reveact_r3.captureTime, &time, sizeof(gxtime));
			}
						
			record->power_data_r3.power = base_power;
			record->power_data_r3.captureTime = time;			
		}
		break;
		
		case 4:
		{
			// 确定保存的正反向数据
			if (dir == Demand_Forward)
			{
				base_power = demand->power_data_r4.forpower;
				memcpy(&demandRegister_foract_r4.captureTime, &time, sizeof(gxtime));
			}
			else
			{
				base_power = demand->power_data_r4.revepower;
				memcpy(&demandRegister_reveact_r4.captureTime, &time, sizeof(gxtime));
			}
						
			record->power_data_r4.power = base_power;
			record->power_data_r4.captureTime = time;			
		}
		break;
		
		case 5:
		{
			// 确定保存的正反向数据
			if (dir == Demand_Forward)
			{
				base_power = demand->power_data_r5.forpower;
				memcpy(&demandRegister_foract_r5.captureTime, &time, sizeof(gxtime));
			}
			else
			{
				base_power = demand->power_data_r5.revepower;
				memcpy(&demandRegister_reveact_r5.captureTime, &time, sizeof(gxtime));
			}
						
			record->power_data_r5.power = base_power;
			record->power_data_r5.captureTime = time;			
		}
		break;
		
		case 6:
		{
			// 确定保存的正反向数据
			if (dir == Demand_Forward)
			{
				base_power = demand->power_data_r6.forpower;
				memcpy(&demandRegister_foract_r6.captureTime, &time, sizeof(gxtime));
			}
			else
			{
				base_power = demand->power_data_r6.revepower;
				memcpy(&demandRegister_reveact_r6.captureTime, &time, sizeof(gxtime));
			}
						
			record->power_data_r6.power = base_power;
			record->power_data_r6.captureTime = time;			
		}
		break;
		
		case 7:
		{
			// 确定保存的正反向数据
			if (dir == Demand_Forward)
			{
				base_power = demand->power_data_r7.forpower;
				memcpy(&demandRegister_foract_r7.captureTime, &time, sizeof(gxtime));
			}
			else
			{
				base_power = demand->power_data_r7.revepower;
				memcpy(&demandRegister_reveact_r7.captureTime, &time, sizeof(gxtime));
			}
						
			record->power_data_r7.power = base_power;
			record->power_data_r7.captureTime = time;				
		}
		break;
		
		case 8:
		{
			// 确定保存的正反向数据
			if (dir == Demand_Forward)
			{
				base_power = demand->power_data_r8.forpower;
				memcpy(&demandRegister_foract_r8.captureTime, &time, sizeof(gxtime));
			}
			else
			{
				base_power = demand->power_data_r8.revepower;
				memcpy(&demandRegister_reveact_r8.captureTime, &time, sizeof(gxtime));
			}
						
			record->power_data_r8.power = base_power;
			record->power_data_r8.captureTime = time;				
		}
		break;
		
		default:
		{
			// 确定保存的正反向数据
			if (dir == Demand_Forward)
			{
				base_power = demand->power_data_r1.forpower;
				memcpy(&demandRegister_foract_r1.captureTime, &time, sizeof(gxtime));
			}
			else
			{
				base_power = demand->power_data_r1.revepower;
				memcpy(&demandRegister_reveact_r1.captureTime, &time, sizeof(gxtime));
			}
			
			record->power_data_r1.power = base_power;
			record->power_data_r1.captureTime = time;			
		}
		break;
	}
}
/**********************************************************************
**函数原型:	static void demand_process(bool status,
						   Demand_ALL_AND_RATE_T* record,
						   Demand_data_T* demand,
						   flash_DataLayer_operation_t OP,
						   uint8_t rate,
						   gxtime time,
						   Demand_Direction_T dir)
**函数作用:	最大需量存储处理
**入口参数:	bool status 是否需要保存
		    Demand_ALL_AND_RATE_T* record 需量储存结构体
		    Demand_data_T* demand 需量记录结构体
		    flash_DataLayer_operation_t OP 储存项
		    uint8_t rate 费率
		    gxtime time 捕获时间
		    Demand_Direction_T dir 正反向需量类型
**出口参数:	无
**备    注:
************************************************************************/
static void demand_process(bool status,
						   Demand_ALL_AND_RATE_T* record,
						   Demand_data_T* demand,
						   flash_DataLayer_operation_t OP,
						   uint8_t rate,
						   gxtime time,
						   Demand_Direction_T dir)
{
	// 判断是否需要保存
	if (status)
	{
		// 需量储存结构体数据预处理
		demand_updata_prepare(record, demand, rate, time, dir);
		// 写入flash储存
		Flash_storage_process(Operation_Write, OP, (uint8_t*)record);
	}
}

/**********************************************************************
**函数原型:	static void demand_starttime_update(gxtime time, demand_record_T* demand_data)
**函数作用:	最大需量起始时间更新
**入口参数:	gxtime time 起始时间
			demand_record_T* demand_data 需量储存结构体
**出口参数:	无
**备    注: 
************************************************************************/
static void demand_starttime_update(gxtime time, demand_record_T* demand_data)
{
	demand_data->active_for.power_data.startTimeCurrent = time;
	demand_data->active_for.power_data_r1.startTimeCurrent = time;
	demand_data->active_for.power_data_r2.startTimeCurrent = time;
	demand_data->active_for.power_data_r3.startTimeCurrent = time;
	demand_data->active_for.power_data_r4.startTimeCurrent = time;
	demand_data->active_for.power_data_r5.startTimeCurrent = time;
	demand_data->active_for.power_data_r6.startTimeCurrent = time;
	demand_data->active_for.power_data_r7.startTimeCurrent = time;
	demand_data->active_for.power_data_r8.startTimeCurrent = time;
	
	demand_data->active_reve.power_data.startTimeCurrent = time;
	demand_data->active_reve.power_data_r1.startTimeCurrent = time;
	demand_data->active_reve.power_data_r2.startTimeCurrent = time;
	demand_data->active_reve.power_data_r3.startTimeCurrent = time;
	demand_data->active_reve.power_data_r4.startTimeCurrent = time;
	demand_data->active_reve.power_data_r5.startTimeCurrent = time;
	demand_data->active_reve.power_data_r6.startTimeCurrent = time;
	demand_data->active_reve.power_data_r7.startTimeCurrent = time;
	demand_data->active_reve.power_data_r8.startTimeCurrent = time;

	demand_data->reactive_for.power_data.startTimeCurrent = time;
	demand_data->reactive_for.power_data_r1.startTimeCurrent = time;
	demand_data->reactive_for.power_data_r2.startTimeCurrent = time;
	demand_data->reactive_for.power_data_r3.startTimeCurrent = time;
	demand_data->reactive_for.power_data_r4.startTimeCurrent = time;
	demand_data->reactive_for.power_data_r5.startTimeCurrent = time;
	demand_data->reactive_for.power_data_r6.startTimeCurrent = time;
	demand_data->reactive_for.power_data_r7.startTimeCurrent = time;
	demand_data->reactive_for.power_data_r8.startTimeCurrent = time;

	demand_data->reactive_reve.power_data.startTimeCurrent = time;
	demand_data->reactive_reve.power_data_r1.startTimeCurrent = time;
	demand_data->reactive_reve.power_data_r2.startTimeCurrent = time;
	demand_data->reactive_reve.power_data_r3.startTimeCurrent = time;
	demand_data->reactive_reve.power_data_r4.startTimeCurrent = time;
	demand_data->reactive_reve.power_data_r5.startTimeCurrent = time;
	demand_data->reactive_reve.power_data_r6.startTimeCurrent = time;
	demand_data->reactive_reve.power_data_r7.startTimeCurrent = time;
	demand_data->reactive_reve.power_data_r8.startTimeCurrent = time;	
	
	demandRegister_foract_all.startTimeCurrent = time;		
	demandRegister_foract_r1.startTimeCurrent = time;  	
	demandRegister_foract_r2.startTimeCurrent = time;  	
	demandRegister_foract_r3.startTimeCurrent = time;  	
	demandRegister_foract_r4.startTimeCurrent = time;  	
	demandRegister_foract_r5.startTimeCurrent = time;  	
	demandRegister_foract_r6.startTimeCurrent = time;  	
	demandRegister_foract_r7.startTimeCurrent = time;  	
	demandRegister_foract_r8.startTimeCurrent = time;  	

	demandRegister_reveact_all.startTimeCurrent = time; 	
	demandRegister_reveact_r1.startTimeCurrent = time;  	
	demandRegister_reveact_r2.startTimeCurrent = time;  	
	demandRegister_reveact_r3.startTimeCurrent = time;  	
	demandRegister_reveact_r4.startTimeCurrent = time;  	
	demandRegister_reveact_r5.startTimeCurrent = time;  	
	demandRegister_reveact_r6.startTimeCurrent = time;  	
	demandRegister_reveact_r7.startTimeCurrent = time;  	
	demandRegister_reveact_r8.startTimeCurrent = time;  	

	demandRegister_forreact_all.startTimeCurrent = time;	
	demandRegister_forreact_r1.startTimeCurrent = time;  	
	demandRegister_forreact_r2.startTimeCurrent = time;  	
	demandRegister_forreact_r3.startTimeCurrent = time;  	
	demandRegister_forreact_r4.startTimeCurrent = time;  	
	demandRegister_forreact_r5.startTimeCurrent = time;  	
	demandRegister_forreact_r6.startTimeCurrent = time;  	
	demandRegister_forreact_r7.startTimeCurrent = time;  	
	demandRegister_forreact_r8.startTimeCurrent = time;  	

	demandRegister_revereact_all.startTimeCurrent = time; 
	demandRegister_revereact_r1.startTimeCurrent = time;  
	demandRegister_revereact_r2.startTimeCurrent = time;  
	demandRegister_revereact_r3.startTimeCurrent = time;  
	demandRegister_revereact_r4.startTimeCurrent = time;  	
	demandRegister_revereact_r5.startTimeCurrent = time;  
	demandRegister_revereact_r6.startTimeCurrent = time;  
	demandRegister_revereact_r7.startTimeCurrent = time;  
	demandRegister_revereact_r8.startTimeCurrent = time;  	
}

/**********************************************************************
**函数原型:	void query_his_data(Monthly_FLASH_DATA_T* his_data, uint8_t his_num)
**函数作用:	查找指定历史loadprofile数据
**入口参数:	Monthly_FLASH_DATA_T* his_data 数据指针
			uint8_t his_num	要查找的历史月份
**出口参数:	
**备    注: 
************************************************************************/
void query_his_demanddata(demand_record_T* his_data, uint8_t his_num)
{
	uint8_t real_index;
	memset(his_data, 0, sizeof(demand_record_T));
	
	// 要查找的历史月份还没存过直接返回
	if (his_num > his_demand_num_index.his_data_num)
	{
		return;
	}
	
	// 数组存储是0-11  实际输入数值是1-12 做适配
	his_num -= 1;
	log_print(LL_ALL, "his_num:%d", his_num);
	// 确定查找月份的位置
	// 查找月份和最新记录索引的位置关系
	if (his_num <= his_demand_num_index.his_data_current)
	{
		real_index = his_demand_num_index.his_data_current - his_num;
	}
	else
	{
		real_index = FLASH_HIS_DATA_MAX - (his_num - his_demand_num_index.his_data_current);
	}
	log_print(LL_ALL, "current:%d", his_demand_num_index.his_data_current);
	log_print(LL_ALL, "realindex:%d", real_index);
	log_print(LL_ALL, "read:%X", FLASH_HIS_MAXDEMAND_DATA_ADDR + real_index * FLASH_HIS_MAXDEMAND_DATA_SIZE);
	flash_Read((uint8_t*)his_data, FLASH_HIS_MAXDEMAND_DATA_ADDR + real_index * FLASH_HIS_MAXDEMAND_DATA_SIZE, FLASH_HIS_MAXDEMAND_DATA_SIZE);
}

/**********************************************************************
**函数原型:	void his_maxdemand_storage(void)
**函数作用:	历史最大需量的存储
**入口参数:	无
**出口参数:	无
**备    注: 
************************************************************************/
void his_maxdemand_storage(void)
{	
	// 本月数据存入历史记录flash
	log_print(LL_ALL, "write:%X", FLASH_HIS_MAXDEMAND_DATA_ADDR + his_demand_num_index.his_data_flash_index * FLASH_HIS_MAXDEMAND_DATA_SIZE);
	flash_Write((uint8_t*)&demand_record, FLASH_HIS_MAXDEMAND_DATA_ADDR + his_demand_num_index.his_data_flash_index * FLASH_HIS_MAXDEMAND_DATA_SIZE, FLASH_HIS_MAXDEMAND_DATA_SIZE);
	
	// 保存上月存入的flash索引
	his_demand_num_index.his_data_current = his_demand_num_index.his_data_flash_index;
	
	// 写完后更新新历史数据数量, fifo格式写入和读取
	if (his_demand_num_index.his_data_num < FLASH_HIS_DATA_MAX)
	{
		his_demand_num_index.his_data_num ++;
	}
	// 历史数据索引更新
	his_demand_num_index.his_data_flash_index = (his_demand_num_index.his_data_flash_index + 1) % FLASH_HIS_DATA_MAX;
	
	// 历史条数存储到flash
	flash_Write((uint8_t*)&his_demand_num_index, FLASH_MAXDEMAND_INDEX_ADDR, FLASH_MAXDEMAND_INDEX_SIZE);
	
	// 清空本月数据
	memset((uint8_t*)&demand_record, 0, MAX_DEMAND_DATASIZE * 4);
	memset((uint8_t*)&max_demand_active, 0, sizeof(max_demand_active));;
	memset((uint8_t*)&max_demand_reactive, 0, sizeof(max_demand_reactive));
	flash_Write((uint8_t*)&demand_record, FLASH_MAX_DEMAND_START_ADDR, MAX_DEMAND_DATASIZE * 4);
}

/**********************************************************************
**函数原型:	void max_demand_data_record(void)
**函数作用:	最大需量检测并记录保存
**入口参数:	无
**出口参数:	无
**备    注: 
************************************************************************/
void max_demand_data_record(void)
{
	// 需要更新历史最大需量的标志
	uint8_t his_demand_updata_flag = 0;
	
	// 上个月
	static uint32_t last_month = 0; 
		
	// 更新时间
	gxtime tmp_gt = clock1.time;
	
	// 最大需量更新状态
	Demand_Status_T Demand_Status = max_demand_data_update();
	
	// 是否有数据需要更新
	if (Demand_Status.Register_T.Demand_Status)
	{
		log_print(LL_ALL, "demandcreate");
		// 有功正向最大需量
		demand_process(Demand_Status.Register_T.Demand_Status_Register_T.demand_act,
						&demand_record.active_for,
						&max_demand_active,
						FLASH_OP_FOR_ACT_MD,
						current_rate,
						tmp_gt,
						Demand_Forward);
		
		// 有功反向最大需量
		demand_process(Demand_Status.Register_T.Demand_Status_Register_T.demand_act_reve,
						&demand_record.active_reve,
						&max_demand_active,
						FLASH_OP_REVE_ACT_MD,
						current_rate,
						tmp_gt,
						Demand_Reverse);
		
		// 无功正向最大需量
		demand_process(Demand_Status.Register_T.Demand_Status_Register_T.demand_react,
						&demand_record.reactive_for,
						&max_demand_reactive,
						FLASH_OP_FOR_REACT_MD,
						current_rate,
						tmp_gt,
						Demand_Forward);

		// 无功反向最大需量
		demand_process(Demand_Status.Register_T.Demand_Status_Register_T.demand_react_reve,
						&demand_record.reactive_reve,
						&max_demand_reactive,
						FLASH_OP_REVE_REACT_MD,
						current_rate,
						tmp_gt,
						Demand_Reverse);
				
		// 更新本月最大需量数据
		flash_Write((uint8_t*)&demand_record, FLASH_MAX_DEMAND_START_ADDR, MAX_DEMAND_DATASIZE * 4);
	}
	
	// 是否是新的月份
	if (last_month != rTime.Month)
	{
		// 更新月份时间
		last_month = rTime.Month;
		// 更新历史最大需量
		his_maxdemand_storage();
		// 更新最大需量的起始捕获时间
		demand_starttime_update(tmp_gt, &demand_record);
	}
	
}

/**********************************************************************
**函数原型:	void monthly_maxdemand_reset(void)
**函数作用:	最大需量数据清空
**入口参数:	无
**出口参数:	无
**备    注: 主要用于校表流程的需量清空
************************************************************************/
void monthly_maxdemand_reset(void)
{
	// 清空本月数据
	memset((uint8_t*)&demand_record, 0, MAX_DEMAND_DATASIZE * 4);
	memset((uint8_t*)&max_demand_active, 0, sizeof(max_demand_active));;
	memset((uint8_t*)&max_demand_reactive, 0, sizeof(max_demand_reactive));
	
	// 更新起始时间
	gxtime tmp_gt = clock1.time;
	demand_starttime_update(tmp_gt, &demand_record);
	
	// 清空需量历史索引
	memset((uint8_t*)&his_demand_num_index, 0, sizeof(his_demand_num_index));
	
	// 存储到flash
	flash_Write((uint8_t*)&demand_record, FLASH_MAX_DEMAND_START_ADDR, MAX_DEMAND_DATASIZE * 4);
	flash_Write((uint8_t*)&his_demand_num_index, FLASH_MAXDEMAND_INDEX_ADDR, FLASH_MAXDEMAND_INDEX_SIZE);
}




