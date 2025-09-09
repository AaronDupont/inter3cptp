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
函数名称：	uint8_t	DataLayer_operation(maindata_rw_t rw,DataLayer_operation_t operation)
函数功能：	数据层顶层写入
输入参数：	数据标识，数组指针
返回参数：	0/1    成功/失败
******************************************************************************************************/
uint8_t	DataLayer_operation(maindata_rw_t rw,DataLayer_operation_t operation)
{	
	uint8_t buf[DATALAYER_EEPROM_BYTES];
	uint32_t addr;
	uint32_t num;
	uint8_t ret;
	
	memset(buf,0,DATALAYER_EEPROM_BYTES);
	
	switch (rw)
	{
	case MAINDATA_READ:

		switch(operation)
		{
			case  DATALAYER_OPERATION_TEST: 	
				addr = ((uint8_t *)&MainData.test_data - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.test_data);

				DataLayer_storage_read(addr+EEPROM_START_ADDR,buf,num);
				
				memcpy(&MainData.test_data,buf,num);

				break;

			default:
				break;
		}

		break;

	case MAINDATA_WRITE:

		switch(operation)
		{
			case  DATALAYER_OPERATION_TEST: 	
				addr = ((uint8_t *)&MainData.test_data - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.test_data);
				// memset(buf,0,num);
				// DataLayer_storage_write(addr+EEPROM_START_ADDR,buf,num);	//先清零E2
				memcpy(buf,&MainData.test_data,num);
				DataLayer_storage_write(addr+EEPROM_START_ADDR,buf,num);
				break;
			
			default:
				break;
		}
		break;
	default:
			ret = 1;
		break;
	}
	return ret;;
}
//======================
//uint8_t DataLayer_check_CheckCode(uint8_t *buf,uint32_t num)
//{
//		if (EEPROM_KEYWORD != (buf[num - 1]))
//		{
//				return 1;
//		}
//		
//		uint8_t ADD8_temp;
//		
//		ADD8_temp = 0;
//		
//		for(uint32_t i=0;i<num-2;i++)
//		{
//				ADD8_temp += buf[i];
//		}
//		
//		if(ADD8_temp!=buf[num - 2])
//		{
//				return 1;
//		}
//		
//		return 0;
//}


//uint8_t DataLayer_add_CheckCode(uint8_t *buf,uint32_t num)
//{	
//		uint8_t ADD8_temp;
//	
//		ADD8_temp = 0;
//		
//		for(uint32_t i=0;i<num-2;i++)
//		{
//				ADD8_temp += buf[i];
//		}
//		
//		buf[num-2] = ADD8_temp;
//		buf[num-1] = EEPROM_KEYWORD;
//		
//		return 0;
//}



//uint8_t	DataLayer_top_write(DataLayer_operation_t operation,uint8_t * in_buf,uint32_t len);








