/*****************************************************************************************************
****公司名称：■无锡中仪智能科技有限公司
****文件名称：■maindata.c
****摘    要：■
****作	  者：■xiaye
****联系方式：■1xx xxxx xxxx
****更新记录：
******************************************************************************************************/
#include "main.h"


MainData_t MainData;



// 当需要清理eeprom中除了校表相关数据之外的所有数据,并且将e2中必须的数据写入初始值
void eeprom_data_clear_and_init(void)
{
	// 清空E2内存储的数据
	eeprom_initializtion_data(Operation_Write);
	
	/************************* 数据初始化写入操作 **************************/
	// 默认场内模式
	MainData.em_special.changnei = 1;
	// 默认显示两位小数
	MainData.em_special.screen_mode = 2;
	// 默认远程控制是合闸状态
	MainData.em_special.realy_control_status = Relay_ON;
	// 默认的功率限制值
	MainData.em_special.powerlimit.power_limit1 = 13200;
	MainData.em_special.powerlimit.power_limit2 = 13200;
	MainData.em_special.powerlimit.power_limit3 = 13200;
	MainData.em_special.powerlimit.power_limit4 = 13200;
	MainData.em_special.powerlimit.power_limit5 = 13200;
	MainData.em_special.powerlimit.power_limit6 = 13200;
	MainData.em_special.powerlimit.power_limit7 = 13200;
	MainData.em_special.powerlimit.power_limit8 = 13200;
	// 默认的CT倍比参数
	MainData.em_special.CT_multiple.CT = 1;
	MainData.em_special.CT_multiple.PT = 1;
	eeprom_stroage_process(Operation_Write, Running_Status, (uint8_t*)&MainData.em_special, sizeof(MainData.em_special));	
	// 负荷曲线周期默认 60分钟一次
	MainData.meter_period.loadprofile_interval_minute = 60;
	// 最大需量检测周期默认 15分钟一次
	MainData.meter_period.maxdemand_interval_minute = 15;
	eeprom_stroage_process(Operation_Write, Config_Period, (uint8_t*)&MainData.meter_period, sizeof(MainData.meter_period));
	// 默认预付费模式
	MainData.prepay_info.prepay_mode = 1;
	// IC卡的默认参数
//	uint8_t IC_password[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
//	MainData.prepay_info.ic_config.ic_serial = 0x69469245;
//	memcpy(&MainData.prepay_info.ic_config.password, &IC_password, sizeof(IC_password));
	eeprom_stroage_process(Operation_Write, User_Prepay_Config, (uint8_t*)&MainData.prepay_info, sizeof(MainData.prepay_info));
	// STS的默认参数
	memset(&Meter_STS_Info, 0, sizeof(Meter_STS_Info));
	meter_sts_config_init(&Meter_STS_Info.sts_save_data);
	// 检测退出场内的函数会重置默认值
	// Tamper的触发阈值默认值
	// 参数 Vn:220V		Ib:5A	Imax:60A
	Meter_STS_Info.Tamper_Config.Tamper_Config_OverVolt = 253.0;		// 过压	115%Vn
	Meter_STS_Info.Tamper_Config.Tamper_Config_OverPower = 13200.0;		// 过载 Vn*Imax
	Meter_STS_Info.Tamper_Config.Tamper_Config_OverCurrent = 60.0;		// 过流 Imax
	Meter_STS_Info.Tamper_Config.Tamper_Config_LowVolt = 154.0;			// 欠压 70%Vn
	Meter_STS_Info.Tamper_Config.Tamper_Config_reverse_mode = 1;		// 默认打开反向电流Tamper检测
	Meter_STS_Info.Tamper_Config.Tamper_Config_Lowtemp = -45;			// 低温
	Meter_STS_Info.Tamper_Config.Tamper_Config_Hightemp = 75;			// 高温
	eeprom_stroage_process(Operation_Write, User_Prepay_Charge, (uint8_t*)&Meter_STS_Info, sizeof(Meter_STS_Info));
	// 默认的费率时段参数
    // 有五个费率
	MainData.tariff_info.traffic_nums = 5;
	// 每个费率时段
    MainData.tariff_info.time_line1 = 7;
    MainData.tariff_info.time_line2 = 10;
    MainData.tariff_info.time_line3 = 13;
    MainData.tariff_info.time_line4 = 17;
    MainData.tariff_info.time_line5 = 22;
	eeprom_stroage_process(Operation_Write, Config_Tariff, (uint8_t*)&MainData.tariff_info, sizeof(MainData.tariff_info));
	// 默认是Dlms HDLC协议
	MainData.communicate_info.dlms_support_protocol = DLMS_HDLC;
	eeprom_stroage_process(Operation_Write, Config_CommunicateInfo, (uint8_t*)&MainData.communicate_info, sizeof(MainData.communicate_info));
	

}

/**********************************************************************
**函数原型:	
**函数作用:	表内信息初始化
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void Meter_all_init_para(Dlms_Clean_T type)
{
	if(type == DLMS_Clean_EM)
	{
		// 清除做功数据结构体变量
		Three_phase_energy_reset();
	}
	else if(type == DLMS_Clean_Maxdemand)
	{
		// 最大需量数据清空
		monthly_maxdemand_reset();
	}
	else if(type == DLMS_Clean_Billing)
	{
		// 历史loadprofile清空
		flash_loadprofile_hisdata_numindex_reset();
		
	}
	else if(type == DLMS_Clean_Event)
	{
		// 事件清空
		flash_event_reset();
	}
	else if(type == DLMS_Clean_Loadprofile)
	{
		// loadprofile清空
		flash_loadprofile_lpdata_reset();
	}
	else if (type == DLMS_Clean_TID)
	{
		// STS TID存储清空
		sts_his_tid_buffer_clean();
	}
	else 
	{
		// 清除做功数据结构体变量
		Three_phase_energy_reset();
		// 最大需量数据清空
		monthly_maxdemand_reset();
		// 事件清空
		flash_event_reset();
		// loadprofile清空
		flash_loadprofile_lpdata_reset();
		// 历史loadprofile清空
		flash_loadprofile_hisdata_numindex_reset();
		// STS TID存储清空
		sts_his_tid_buffer_clean();	
	
	}
}

// 子分区的地址和储存大小
const static E2_Item_Info_T E2_Item_Info[] = 
{
	/*****************************配置区*****************************/
	{CONFIG_CHECK_METER_ADD, CONFIG_CHECKMETER_SIZE, (uint8_t*)&EM_Write_Module.JB_Param_Data, sizeof(EM_Write_Module.JB_Param_Data)},	// 校表数据
	{CONFIG_METERINFO_ADD, CONFIG_METERINFO_SIZE, (uint8_t*)&MainData.meter_info, sizeof(MainData.meter_info)},							// 表号数据
	{CONFIG_PASSWORDINFO_ADD, CONFIG_PASSWORDINFO_SIZE, (uint8_t*)&MainData.password_info, sizeof(MainData.password_info)},				// 密码参数
	{CONFIG_COMMUNICATEINFO_ADD, CONFIG_COMMUNICATEINFO_SIZE, (uint8_t*)&MainData.communicate_info, sizeof(MainData.communicate_info)},	// 通讯参数
	{CONFIG_AMIINFO_ADD, CONFIG_AMIINFO_SIZE, (uint8_t*)&MainData.ami_info, sizeof(MainData.ami_info)},									// AMI参数
	
	{CONFIG_PERIOD_ADD, CONFIG_PERIOD_SIZE, (uint8_t*)&MainData.meter_period, sizeof(MainData.meter_period)},							// 结算周期
	{CONFIG_TRAIFF_ADD, CONFIG_TRAIFF_SIZE, (uint8_t*)&MainData.tariff_info, sizeof(MainData.tariff_info)},								// 费率相关配置
	{CONFIG_SCREEN_ADD, CONFIG_SCREEN_SIZE, NULL, NULL},			// 屏幕显示配置
			
	/*****************************运行状态区*****************************/
	{RUNNING_STATUS_ADD, RUNNING_STATUS_SIZE, (uint8_t*)&MainData.em_special, sizeof(MainData.em_special)},	// 运行状态相关数据
	{RUNNING_EVENT_ADD, RUNNING_EVENT_SIZE, (uint8_t*)&MainData.event_data, sizeof(MainData.event_data)},	// 运行事件相关数据
	
	/*****************************用户数据区*****************************/
	{USER_ACT_ENERGY_ADD, USER_ACT_ENERGY_SIZE, (uint8_t*)&EM_Read_Module.Energy_Active, sizeof(EM_Read_Module.Energy_Active)},				// 有功总功相关数据
	{USER_REACT_ENERGY_ADD, USER_REACT_ENERGY_SIZE, (uint8_t*)&EM_Read_Module.Energy_Reactive, sizeof(EM_Read_Module.Energy_Reactive)},		// 无功总功相关数据
	{USER_PREPAY_CONFIG_ADD, USER_PREPAY_CONFIG_SIZE, (uint8_t*)&MainData.prepay_info, sizeof(MainData.prepay_info)},						// 预付费配置相关数据
	{USER_PREPAY_CHARGE_ADD, USER_PREPAY_CHARGE_SIZE, (uint8_t*)&Meter_STS_Info, sizeof(Meter_STS_Info)},									// 预付费充值相关数据
};		
/*****************************************************************************************************
函数名称：	Operation_Status_T eeprom_stroage_process(Operation_Type_T Type, uint8_t* Data_Add)
函数功能：	eeprom的存储处理
输入参数：	Operation_Type_T Type :操作类型(读/写)
			SubArea_T item	: 操作项
			uint8_t* add : 数据指针
返回参数：	Operation_Status_T 返回处理结果状态
******************************************************************************************************/
Operation_Status_T eeprom_stroage_process(Operation_Type_T Type, SubArea_T item, uint8_t* add, uint16_t datasize)
{	
	// 校验和地址
	uint8_t* crc_add = add + datasize - 2;
	// 计算出的校验和
	uint16_t crc_cal;
	// 读取出的校验和
	uint16_t crc_storage;
	// 输入参数验证
	if (add == NULL || datasize == 0 || item >= Sub_Area_Max)
	{
		return Operation_Fail;
	}
	
	// 获取要读写子区域的信息(地址,区域长度)
	const E2_Item_Info_T* Info = &E2_Item_Info[item];
	
	// 验证读写数据是否符合子区域长度
	if (datasize > Info->item_size)
	{
		return Operation_Oversize;
	}
	
	// 根据操作类型执行对应操作
	if (Type == Operation_Write)
	{
		// 计算校验和
		crc_cal = Alog_CalcChksum(add, datasize - 2);
		memcpy(crc_add, &crc_cal, 2);

		// 写入到eeprom
		eeprom_write(Info->item_add, add, datasize);
	
	}
	else if (Type == Operation_Read)
	{
		eeprom_read(Info->item_add, add, datasize);
		
		// 计算校验和
		crc_cal = Alog_CalcChksum(add, datasize - 2);
		
		memcpy(&crc_storage, crc_add, 2);
		
		// 校验和错误
		if (crc_cal != crc_storage)
		{
			return Operation_CRC_Err;
		}
	}
	else
	{
		return Operation_Fail;
	}

	return Operation_OK;
}

/*****************************************************************************************************
函数名称：	uint8_t eeprom_initializtion_data(void)Add)
函数功能：	初始化时将eeprom的数据还原
输入参数：	无
返回参数：	返回处理结果状态
******************************************************************************************************/
uint8_t eeprom_initializtion_data(Operation_Type_T Type)
{
	// 处理结果
	uint8_t result = 1;
	const E2_Item_Info_T* Info;
	Operation_Status_T Status;
	if (Type == Operation_Read)
	{
		for (uint8_t Sub = 0; Sub < (uint8_t)Sub_Area_Max; Sub ++)
		{
			// 获取要读写子区域的信息(地址,区域长度)
			Info = &E2_Item_Info[Sub];
			// 读取数据
			Status = eeprom_stroage_process(Operation_Read, 
											Sub, 
											Info->dataaddress, 
											Info->datasize);		
			// 有一项读取失败
			if (Status != Operation_OK)
				result = 0;
		}	
	}
	else
	{
		for (uint8_t Sub = Config_Checkmeter; Sub < (uint8_t)Sub_Area_Max; Sub ++)
		{
			// 获取要读写子区域的信息(地址,区域长度)
			Info = &E2_Item_Info[Sub];
			uint8_t init_data[Info->datasize];
			memset(init_data, 0x00, Info->datasize);
			
			// 除了校表数据其他数据清空
			if (Sub != Config_Checkmeter)
			{
				Status = eeprom_stroage_process(Operation_Write, 
												Sub, 
												init_data,
												Info->datasize);		
			}
			// 有一项读取失败
			if (Status != Operation_OK)
				result = 0;	
		}
	}

	return result;
}