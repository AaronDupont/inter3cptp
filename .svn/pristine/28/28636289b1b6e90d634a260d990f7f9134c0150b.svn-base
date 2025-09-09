/*****************************************************************************************************
****公司名称：■无锡中仪智能科技有限公司
****文件名称：■maindata.c
****摘    要：■
****作	  者：■孙壮
****联系方式：■1xx xxxx xxxx
****更新记录：
******************************************************************************************************/
#include "datalayer.h"


MainData_t MainData;

/*****************************************************************************************************
函数名称：	uint8_t	DataLayer_top_write(DataLayer_operation_t operation,uint8_t * in_buf,uint32_t len)
函数功能：	数据层顶层写入
输入参数：	数据标识，数组指针
返回参数：	0/1    成功/失败
******************************************************************************************************/
uint8_t	DataLayer_top_write(DataLayer_operation_t operation,uint8_t * in_buf,uint32_t len)
{
	uint8_t buf[DATALAYER_EEPROM_BYTES];
	uint32_t addr;
	uint32_t num;
	
	uint8_t realTimeDataFlag;
	
	//检测实时数据
	if(len==4)
	{
		realTimeDataFlag = 1;
		
		switch(operation)
		{
			case  DATALAYER_OPERATION_VOLTAGE: 				memset(&MainData.Voltage,0,4);				memcpy(&MainData.Voltage,in_buf,4);break;
			case  DATALAYER_OPERATION_PHASE_CURRENT:	memset(&MainData.PhaseCurrent,0,4);		memcpy(&MainData.PhaseCurrent,in_buf,4);break;
			case  DATALAYER_OPERATION_NEUTRAL_CURRENT:memset(&MainData.NeutralCurrent,0,4);	memcpy(&MainData.NeutralCurrent,in_buf,4);break;
			case  DATALAYER_OPERATION_POWER_FACTOR:		memset(&MainData.PowerFactor,0,4);		memcpy(&MainData.PowerFactor,in_buf,4);break;
			case  DATALAYER_OPERATION_FREQUENCY:			memset(&MainData.Frequency,0,4);			memcpy(&MainData.Frequency,in_buf,4);break;
			case  DATALAYER_OPERATION_POWER:					memset(&MainData.Power,0,4);					memcpy(&MainData.Power,in_buf,4);break;
			default:
				realTimeDataFlag = 0;
				break;
		}
		if(realTimeDataFlag)
		{
			return 0;
		}
	}
	
	switch (operation)
	{
	case DATALAYER_OPERATION_METER_NUM:		  addr = METER_NUM_ADDR;	num = METER_NUM_LEN;	break;
	case DATALAYER_OPERATION_LOGIC_NAME:		addr = LOGIC_NAME_ADDR;	num = LOGIC_NAME_LEN;break;
	case DATALAYER_OPERATION_MCP:		addr = MCP_ADDR;	num = MCP_LEN;break;
	case DATALAYER_OPERATION_TOTAL_ENERGY:		addr = TOTAL_ENERGY_ADDR;	num = TOTAL_ENERGY_LEN;	break;
	case DATALAYER_OPERATION_TOTAL_ACTIVE_ENERGY:		addr = TOTAL_ACTIVE_ENERGY_ADDR;	num = TOTAL_ACTIVE_ENERGY_LEN;	break;
	case DATALAYER_OPERATION_TOTAL_REACTIVE_ENERGY:		addr = TOTAL_REACTIVE_ENERGY_ADDR;	num = TOTAL_REACTIVE_ENERGY_LEN;break;
	case DATALAYER_OPERATION_TOTAL_PASITIVE_ENERGY:		addr = TOTAL_PASITIVE_ENERGY_ADDR;	num = TOTAL_PASITIVE_ENERGY_LEN;break;
	case DATALAYER_OPERATION_TOTAL_NEGATIVE_ENERGY:		addr = TOTAL_NEGATIVE_ENERGY_ADDR;	num = TOTAL_NEGATIVE_ENERGY_LEN;	break;
	
	case DATALAYER_OPERATION_PASITIVE_T1_POWER:		addr = PASITIVE_T1_POWER_ADDR;	num = PASITIVE_T1_POWER_LEN;	break;
	case DATALAYER_OPERATION_PASITIVE_T2_POWER:		addr = PASITIVE_T2_POWER_ADDR;	num = PASITIVE_T2_POWER_LEN;	break;
	case DATALAYER_OPERATION_PASITIVE_T3_POWER:		addr = PASITIVE_T3_POWER_ADDR;	num = PASITIVE_T3_POWER_LEN;	break;
	case DATALAYER_OPERATION_PASITIVE_T4_POWER:		addr = PASITIVE_T4_POWER_ADDR;	num = PASITIVE_T4_POWER_LEN;	break;
	case DATALAYER_OPERATION_DATA_TIME:		addr = OPERATION_DATA_TIME_ADDR;	num = OPERATION_DATA_LEN;	break;
	case DATALAYER_OPERATION_MD_DATA_TIME:		addr = OPERATION_MD_DATA_TIME_ADDR;	num = OPERATION_MD_DATA_LEN;	break;
	case DATALAYER_OPERATION_MD:		addr = OPERATION_MD_ADDR;	num = OPERATION_MD_LEN;	break;
	case DATALAYER_OPERATION_B1_MD_DATA_TIME:		addr = OPERATION_B1_MD_DATA_TIME_ADDR;	num = OPERATION_B1_MD_DATA_LEN;	break;
	case DATALAYER_OPERATION_B1_MD:		addr = OPERATION_B1_MD_ADDR;	num = OPERATION_B1_MD_LEN;	break;
	case DATALAYER_OPERATION_B2_MD_DATA_TIME:		addr = OPERATION_B2_MD_DATA_TIME_ADDR;	num = OPERATION_B2_MD_DATA_LEN;	break;
	case DATALAYER_OPERATION_B2_MD:		addr = OPERATION_B2_MD_ADDR;	num = OPERATION_B2_MD_LEN;	break;
	case DATALAYER_OPERATION_PASITIVE_B1_POWER:		addr = OPERATION_PASITIVE_B1_POWER_ADDR;	num = OPERATION_PASITIVE_B1_POWER_LEN;	break;
	case DATALAYER_OPERATION_PASITIVE_B2_POWER:		addr = OPERATION_PASITIVE_B2_POWER_ADDR;	num = OPERATION_PASITIVE_B2_POWER_LEN;	break;
	case DATALAYER_OPERATION_PASITIVE_B3_POWER:		addr = OPERATION_PASITIVE_B3_POWER_ADDR;	num = OPERATION_PASITIVE_B3_POWER_LEN;	break;
	case DATALAYER_OPERATION_PASITIVE_B4_POWER:		addr = OPERATION_PASITIVE_B4_POWER_ADDR;	num = OPERATION_PASITIVE_B4_POWER_LEN;	break;
	case DATALAYER_OPERATION_PASITIVE_B5_POWER:		addr = OPERATION_PASITIVE_B5_POWER_ADDR;	num = OPERATION_PASITIVE_B5_POWER_LEN;	break;
	case DATALAYER_OPERATION_PASITIVE_B6_POWER:		addr = OPERATION_PASITIVE_B6_POWER_ADDR;	num = OPERATION_PASITIVE_B6_POWER_LEN;	break;
		
		
	case DATALAYER_OPERATION_METER_COVER_REMOVE:		addr = METER_COVER_REMOVE_ADDR;	num = METER_COVER_REMOVE_LEN;	break;
	case DATALAYER_OPERATION_METER_COVER_CLOSE:		addr = METER_COVER_CLOSE_ADDR;	num = METER_COVER_CLOSE_LEN;	break;		
												
	default:
		return 1;
	}
	
	if ((num > DATALAYER_EEPROM_BYTES)||(num<(len+2)))
	{
		return 1;
	}
	
	switch (operation)
	{
		case DATALAYER_OPERATION_METER_NUM:	memcpy(&MainData.meter_num,in_buf,len);break;
		case DATALAYER_OPERATION_LOGIC_NAME:	memcpy(&MainData.logic_name,in_buf,len);break;
		case DATALAYER_OPERATION_MCP:		memcpy(&MainData.mcp,in_buf,len);break;
		case DATALAYER_OPERATION_TOTAL_ENERGY:			memcpy(&MainData.total_energy,in_buf,len);break;
		case DATALAYER_OPERATION_TOTAL_ACTIVE_ENERGY:			memcpy(&MainData.total_active_energy,in_buf,len);break;
		case DATALAYER_OPERATION_TOTAL_REACTIVE_ENERGY:		memcpy(&MainData.total_reactive_energy,in_buf,len);break;
		case DATALAYER_OPERATION_TOTAL_PASITIVE_ENERGY:		memcpy(&MainData.total_pasitive_energy,in_buf,len);break;
		case DATALAYER_OPERATION_TOTAL_NEGATIVE_ENERGY:		memcpy(&MainData.total_nagetive_energy,in_buf,len);	break;
		case DATALAYER_OPERATION_METER_COVER_REMOVE:		memcpy(&MainData.meter_cover_remove,in_buf,len);	break;
		case DATALAYER_OPERATION_METER_COVER_CLOSE:	memcpy(&MainData.meter_cover_close,in_buf,len);	break;		
												
	default:
		return 1;
	}
	
	memset(buf,0,num);
	
	DataLayer_storage_write(addr,buf,num);
	
	memcpy(buf,in_buf,len);
	
	DataLayer_add_CheckCode(buf,num);
	
	DataLayer_storage_write(addr,buf,num);

	return 0;
}

/*****************************************************************************************************
函数名称：	uint8_t	DataLayer_bttm_write(DataLayer_operation_t operation,uint8_t * in_buf,uint32_t len)
函数功能：	数据层底层写入
输入参数：	数据标识，数组指针
返回参数：	0/1    成功/失败
******************************************************************************************************/
uint8_t	DataLayer_bttm_write(DataLayer_operation_t operation,uint8_t * in_buf,uint32_t len)
{
uint8_t buf[DATALAYER_EEPROM_BYTES];
	uint32_t addr;
	uint32_t num;
	
	uint8_t realTimeDataFlag;
	
	//检测实时数据
	if(len==4)
	{
		realTimeDataFlag = 1;
		
		switch(operation)
		{
			case  DATALAYER_OPERATION_VOLTAGE: 				memset(&MainData.Voltage,0,4);				memcpy(&MainData.Voltage,in_buf,4);break;
			case  DATALAYER_OPERATION_PHASE_CURRENT:	memset(&MainData.PhaseCurrent,0,4);		memcpy(&MainData.PhaseCurrent,in_buf,4);break;
			case  DATALAYER_OPERATION_NEUTRAL_CURRENT:memset(&MainData.NeutralCurrent,0,4);	memcpy(&MainData.NeutralCurrent,in_buf,4);break;
			case  DATALAYER_OPERATION_POWER_FACTOR:		memset(&MainData.PowerFactor,0,4);		memcpy(&MainData.PowerFactor,in_buf,4);break;
			case  DATALAYER_OPERATION_FREQUENCY:			memset(&MainData.Frequency,0,4);			memcpy(&MainData.Frequency,in_buf,4);break;
			case  DATALAYER_OPERATION_POWER:					memset(&MainData.Power,0,4);					memcpy(&MainData.Power,in_buf,4);break;
			default:
				realTimeDataFlag = 0;
				break;
		}
		if(realTimeDataFlag)
		{
			return 0;
		}			
	}
	
	switch (operation)
	{
	case DATALAYER_OPERATION_METER_NUM:		addr = METER_NUM_ADDR;	num = METER_NUM_LEN;	break;
	case DATALAYER_OPERATION_LOGIC_NAME:		addr = LOGIC_NAME_ADDR;	num = LOGIC_NAME_LEN;break;
	case DATALAYER_OPERATION_MCP:		addr = MCP_ADDR;	num = MCP_LEN;break;
	case DATALAYER_OPERATION_TOTAL_ENERGY:		addr = TOTAL_ENERGY_ADDR;	num = TOTAL_ENERGY_LEN;	break;
	case DATALAYER_OPERATION_TOTAL_ACTIVE_ENERGY:		addr = TOTAL_ACTIVE_ENERGY_ADDR;	num = TOTAL_ACTIVE_ENERGY_LEN;	break;
	case DATALAYER_OPERATION_TOTAL_REACTIVE_ENERGY:		addr = TOTAL_REACTIVE_ENERGY_ADDR;	num = TOTAL_REACTIVE_ENERGY_LEN;break;
	case DATALAYER_OPERATION_TOTAL_PASITIVE_ENERGY:		addr = TOTAL_PASITIVE_ENERGY_ADDR;	num = TOTAL_PASITIVE_ENERGY_LEN;break;
	case DATALAYER_OPERATION_TOTAL_NEGATIVE_ENERGY:		addr = TOTAL_NEGATIVE_ENERGY_ADDR;	num = TOTAL_NEGATIVE_ENERGY_LEN;	break;
	case DATALAYER_OPERATION_METER_COVER_REMOVE:		addr = METER_COVER_REMOVE_ADDR;	num = METER_COVER_REMOVE_LEN;	break;
	case DATALAYER_OPERATION_METER_COVER_CLOSE:		addr = METER_COVER_CLOSE_ADDR;	num = METER_COVER_CLOSE_LEN;	break;		
												
	default:
		return 1;
	}
	
	if ((num > DATALAYER_EEPROM_BYTES)||(num<(len+2)))
	{
		return 1;
	}
	
	switch (operation)
	{
	case DATALAYER_OPERATION_METER_NUM:	memcpy(&MainData.meter_num,in_buf,len);break;
	case DATALAYER_OPERATION_LOGIC_NAME:	memcpy(&MainData.logic_name,in_buf,len);break;
	case DATALAYER_OPERATION_MCP:		memcpy(&MainData.mcp,in_buf,len);break;
	case DATALAYER_OPERATION_TOTAL_ENERGY:			memcpy(&MainData.total_energy,in_buf,len);break;
	case DATALAYER_OPERATION_TOTAL_ACTIVE_ENERGY:			memcpy(&MainData.total_active_energy,in_buf,len);break;
	case DATALAYER_OPERATION_TOTAL_REACTIVE_ENERGY:		memcpy(&MainData.total_reactive_energy,in_buf,len);break;
	case DATALAYER_OPERATION_TOTAL_PASITIVE_ENERGY:		memcpy(&MainData.total_pasitive_energy,in_buf,len);break;
	case DATALAYER_OPERATION_TOTAL_NEGATIVE_ENERGY:		memcpy(&MainData.total_nagetive_energy,in_buf,len);	break;
	case DATALAYER_OPERATION_METER_COVER_REMOVE:		memcpy(&MainData.meter_cover_remove,in_buf,len);	break;
	case DATALAYER_OPERATION_METER_COVER_CLOSE:	memcpy(&MainData.meter_cover_close,in_buf,len);	break;		
												
	default:
		return 1;
	}
	
	memset(buf,0,num);
	
	DataLayer_storage_write(addr,buf,num);
	
	memcpy(buf,in_buf,len);
	
	DataLayer_add_CheckCode(buf,num);
	
	DataLayer_storage_write(addr,buf,num);

	return 0;
}



/*****************************************************************************************************
函数名称：	uint8_t	DataLayer_bttm_read(DataLayer_operation_t operation,uint8_t * out_buf,uint32_t len)
函数功能：	数据层底层读取
输入参数：	数据标识，数据指针，数据长度
返回参数：	0/1    成功/失败
******************************************************************************************************/
uint8_t	DataLayer_bttm_read(DataLayer_operation_t operation,uint8_t * out_buf,uint32_t len)
{
	
	uint8_t buf[DATALAYER_EEPROM_BYTES];
	uint8_t i;	
	uint32_t addr;
	uint32_t num;
	
	uint8_t realTimeDataFlag;
	
	//检测实时数据
	if(len==4)
	{
		realTimeDataFlag = 1;
		
		switch(operation)
		{
			case  DATALAYER_OPERATION_VOLTAGE:				memcpy(out_buf,&MainData.Voltage,4);break;
			case  DATALAYER_OPERATION_PHASE_CURRENT:	memcpy(out_buf,&MainData.PhaseCurrent,4);break;
			case  DATALAYER_OPERATION_NEUTRAL_CURRENT:memcpy(out_buf,&MainData.NeutralCurrent,4);break;
			case  DATALAYER_OPERATION_POWER_FACTOR:		memcpy(out_buf,&MainData.PowerFactor,4);break;
			case  DATALAYER_OPERATION_FREQUENCY:			memcpy(out_buf,&MainData.Frequency,4);break;
			case  DATALAYER_OPERATION_POWER:					memcpy(out_buf,&MainData.Power,4);break;
			default:
				realTimeDataFlag = 0;
				break;
		}
		
		if(realTimeDataFlag)
		{
			return 0;
		}
	}
	

	
	switch (operation)
	{
	case DATALAYER_OPERATION_METER_NUM:		addr = METER_NUM_ADDR;	num = METER_NUM_LEN;break;
	case DATALAYER_OPERATION_LOGIC_NAME:		addr = LOGIC_NAME_ADDR;	num = LOGIC_NAME_LEN;	break;
	case DATALAYER_OPERATION_MCP:		addr = MCP_ADDR;	num = MCP_LEN;	break;
	case DATALAYER_OPERATION_TOTAL_ENERGY:		addr = TOTAL_ENERGY_ADDR;	num = TOTAL_ENERGY_LEN;	break;
	case DATALAYER_OPERATION_TOTAL_ACTIVE_ENERGY:		addr = TOTAL_ACTIVE_ENERGY_ADDR;	num = TOTAL_ACTIVE_ENERGY_LEN;	break;
	case DATALAYER_OPERATION_TOTAL_REACTIVE_ENERGY:		addr = TOTAL_REACTIVE_ENERGY_ADDR;	num = TOTAL_REACTIVE_ENERGY_LEN;	break;
	case DATALAYER_OPERATION_TOTAL_PASITIVE_ENERGY:		addr = TOTAL_PASITIVE_ENERGY_ADDR;	num = TOTAL_PASITIVE_ENERGY_LEN;	break;
	case DATALAYER_OPERATION_TOTAL_NEGATIVE_ENERGY:		addr = TOTAL_NEGATIVE_ENERGY_ADDR;	num = TOTAL_NEGATIVE_ENERGY_LEN;	break;
	
	case DATALAYER_OPERATION_PASITIVE_T1_POWER:		addr = PASITIVE_T1_POWER_ADDR;	num = PASITIVE_T1_POWER_LEN;	break;
	case DATALAYER_OPERATION_PASITIVE_T2_POWER:		addr = PASITIVE_T2_POWER_ADDR;	num = PASITIVE_T2_POWER_LEN;	break;
	case DATALAYER_OPERATION_PASITIVE_T3_POWER:		addr = PASITIVE_T3_POWER_ADDR;	num = PASITIVE_T3_POWER_LEN;	break;
	case DATALAYER_OPERATION_PASITIVE_T4_POWER:		addr = PASITIVE_T4_POWER_ADDR;	num = PASITIVE_T4_POWER_LEN;	break;
	case DATALAYER_OPERATION_DATA_TIME:		addr = OPERATION_DATA_TIME_ADDR;	num = OPERATION_DATA_LEN;	break;
	case DATALAYER_OPERATION_MD_DATA_TIME:		addr = OPERATION_MD_DATA_TIME_ADDR;	num = OPERATION_MD_DATA_LEN;	break;
	case DATALAYER_OPERATION_MD:		addr = OPERATION_MD_ADDR;	num = OPERATION_MD_LEN;	break;
	case DATALAYER_OPERATION_B1_MD_DATA_TIME:		addr = OPERATION_B1_MD_DATA_TIME_ADDR;	num = OPERATION_B1_MD_DATA_LEN;	break;
	case DATALAYER_OPERATION_B1_MD:		addr = OPERATION_B1_MD_ADDR;	num = OPERATION_B1_MD_LEN;	break;
	case DATALAYER_OPERATION_B2_MD_DATA_TIME:		addr = OPERATION_B2_MD_DATA_TIME_ADDR;	num = OPERATION_B2_MD_DATA_LEN;	break;
	case DATALAYER_OPERATION_B2_MD:		addr = OPERATION_B2_MD_ADDR;	num = OPERATION_B2_MD_LEN;	break;
	case DATALAYER_OPERATION_PASITIVE_B1_POWER:		addr = OPERATION_PASITIVE_B1_POWER_ADDR;	num = OPERATION_PASITIVE_B1_POWER_LEN;	break;
	case DATALAYER_OPERATION_PASITIVE_B2_POWER:		addr = OPERATION_PASITIVE_B2_POWER_ADDR;	num = OPERATION_PASITIVE_B2_POWER_LEN;	break;
	case DATALAYER_OPERATION_PASITIVE_B3_POWER:		addr = OPERATION_PASITIVE_B3_POWER_ADDR;	num = OPERATION_PASITIVE_B3_POWER_LEN;	break;
	case DATALAYER_OPERATION_PASITIVE_B4_POWER:		addr = OPERATION_PASITIVE_B4_POWER_ADDR;	num = OPERATION_PASITIVE_B4_POWER_LEN;	break;
	case DATALAYER_OPERATION_PASITIVE_B5_POWER:		addr = OPERATION_PASITIVE_B5_POWER_ADDR;	num = OPERATION_PASITIVE_B5_POWER_LEN;	break;
	case DATALAYER_OPERATION_PASITIVE_B6_POWER:		addr = OPERATION_PASITIVE_B6_POWER_ADDR;	num = OPERATION_PASITIVE_B6_POWER_LEN;	break;
			
		
		
	case DATALAYER_OPERATION_METER_COVER_REMOVE:		addr = METER_COVER_REMOVE_ADDR;	num = METER_COVER_REMOVE_LEN;	break;
	case DATALAYER_OPERATION_METER_COVER_CLOSE:		addr = METER_COVER_CLOSE_ADDR;	num = METER_COVER_CLOSE_LEN;	break;		
												
	default:
		return 1;
	}
	
	if ((num > DATALAYER_EEPROM_BYTES)||(num>len+2))
	{
		return 1;
	}
	
	DataLayer_storage_read(addr,buf,num);
	
	
	if(DataLayer_check_CheckCode(buf,num)!=0)
	{
			memset(out_buf,0,len);
			return 1;
	}
	
//	memcpy(out_buf,buf,len);
	for(uint8_t i=0;i<len;i++)
			out_buf[i] = buf[i];
	
	return 0;
}



/*****************************************************************************************************
函数名称：	uint8_t	DataLayer_top_read(DataLayer_operation_t operation,uint8_t * out_buf,uint32_t len)
函数功能：	数据层顶层读取
输入参数：	数据标识，数组指针，数据长度
返回参数：	0/1    成功/失败
******************************************************************************************************/
uint8_t	DataLayer_top_read(DataLayer_operation_t operation,uint8_t * out_buf,uint32_t len)
{
	
	uint8_t buf[DATALAYER_EEPROM_BYTES];
	uint8_t i;	
	uint32_t addr;
	uint32_t num;
	
	
	uint8_t realTimeDataFlag;
	
	//检测实时数据
	if(len==4)
	{
		realTimeDataFlag = 1;
		
		switch(operation)
		{
			case  DATALAYER_OPERATION_VOLTAGE:				memcpy(out_buf,&MainData.Voltage,4);break;
			case  DATALAYER_OPERATION_PHASE_CURRENT:	memcpy(out_buf,&MainData.PhaseCurrent,4);break;
			case  DATALAYER_OPERATION_NEUTRAL_CURRENT:memcpy(out_buf,&MainData.NeutralCurrent,4);break;
			case  DATALAYER_OPERATION_POWER_FACTOR:		memcpy(out_buf,&MainData.PowerFactor,4);break;
			case  DATALAYER_OPERATION_FREQUENCY:			memcpy(out_buf,&MainData.Frequency,4);break;
			case  DATALAYER_OPERATION_POWER:					memcpy(out_buf,&MainData.Power,4);break;
			default:
				realTimeDataFlag = 0;
				break;
		}
		
		if(realTimeDataFlag)
		{
			return 0;
		}	
	
	}
	
	switch (operation)
	{
	case DATALAYER_OPERATION_METER_NUM:		addr = METER_NUM_ADDR;	num = METER_NUM_LEN;	break;
	case DATALAYER_OPERATION_LOGIC_NAME:		addr = LOGIC_NAME_ADDR;	num = LOGIC_NAME_LEN;	break;
	case DATALAYER_OPERATION_MCP:		addr = MCP_ADDR;	num = MCP_LEN;	break;
	case DATALAYER_OPERATION_TOTAL_ENERGY:		addr = TOTAL_ENERGY_ADDR;	num = TOTAL_ENERGY_LEN;	break;
	case DATALAYER_OPERATION_TOTAL_ACTIVE_ENERGY:		addr = TOTAL_ACTIVE_ENERGY_ADDR;	num = TOTAL_ACTIVE_ENERGY_LEN;	break;
	case DATALAYER_OPERATION_TOTAL_REACTIVE_ENERGY:		addr = TOTAL_REACTIVE_ENERGY_ADDR;	num = TOTAL_REACTIVE_ENERGY_LEN;	break;
	case DATALAYER_OPERATION_TOTAL_PASITIVE_ENERGY:		addr = TOTAL_PASITIVE_ENERGY_ADDR;	num = TOTAL_PASITIVE_ENERGY_LEN;	break;
	case DATALAYER_OPERATION_TOTAL_NEGATIVE_ENERGY:		addr = TOTAL_NEGATIVE_ENERGY_ADDR;	num = TOTAL_NEGATIVE_ENERGY_LEN;	break;
	case DATALAYER_OPERATION_METER_COVER_REMOVE:		addr = METER_COVER_REMOVE_ADDR;	num = METER_COVER_REMOVE_LEN;	break;
	case DATALAYER_OPERATION_METER_COVER_CLOSE:		addr = METER_COVER_CLOSE_ADDR;	num = METER_COVER_CLOSE_LEN;	break;		
												
	default:
		return 1;
	}
	
	if ((num > DATALAYER_EEPROM_BYTES)||(num>len+2))
	{
		return 1;
	}
	
	DataLayer_storage_read(addr,buf,num);
	
	if(DataLayer_check_CheckCode(buf,num)!=0)
	{
			memset(out_buf,0,len);
			return 1;
	}
	
//	memcpy(out_buf,buf,len);
	for(uint8_t i=0;i<len;i++)
			out_buf[i] = buf[i];
	
	return 0;
}

uint8_t DataLayer_check_CheckCode(uint8_t *buf,uint32_t num)
{
		if (EEPROM_KEYWORD != (buf[num - 1]))
		{
				return 1;
		}
		
		uint8_t ADD8_temp;
		
		ADD8_temp = 0;
		
		for(uint32_t i=0;i<num-2;i++)
		{
				ADD8_temp += buf[i];
		}
		
		if(ADD8_temp!=buf[num - 2])
		{
				return 1;
		}
		
		return 0;
}


uint8_t DataLayer_add_CheckCode(uint8_t *buf,uint32_t num)
{	
		uint8_t ADD8_temp;
	
		ADD8_temp = 0;
		
		for(uint32_t i=0;i<num-2;i++)
		{
				ADD8_temp += buf[i];
		}
		
		buf[num-2] = ADD8_temp;
		buf[num-1] = EEPROM_KEYWORD;
		
		return 0;
}



//uint8_t	DataLayer_top_write(DataLayer_operation_t operation,uint8_t * in_buf,uint32_t len);








