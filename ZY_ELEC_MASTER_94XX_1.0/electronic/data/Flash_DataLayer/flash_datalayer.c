/**文件名称：■flash_MainData.c
****摘    要：■
****作	  者：■孙壮
****联系方式：■1xx xxxx xxxx
****更新记录：
******************************************************************************************************/
#include "main.h"
#include "flash_datalayer.h"

flash_MainData_t flash_MainData;


/*****************************************************************************************************
函数名称：	uint8_t	DataLayer_operation(maindata_rw_t rw,DataLayer_operation_t operation)
函数功能：	数据层顶层写入
输入参数：	数据标识，数组指针
返回参数：	0/1    成功/失败
******************************************************************************************************/
int offset_read = 0;

uint8_t	FLASH_DataLayer_operation(flash_maindata_rw_t rw,flash_DataLayer_operation_t FLASH_operation)
{	
	uint8_t buf[DATALAYER_EEPROM_BYTES];
	uint32_t addr;
	uint32_t num;
	uint8_t ret=0;
	
	memset(buf,0,DATALAYER_EEPROM_BYTES);
	
	switch (rw)
	{
	  case flash_MAINDATA_READ:

		switch(FLASH_operation)
		{
			  case  DATALAYER_OPERATION_loadprofile_configure: 	
				addr = ((uint8_t *)&flash_MainData.flash_loadprofile_configure - (uint8_t *)&flash_MainData.flah_MainData_EE_start);  
				num = sizeof(flash_MainData.flash_loadprofile_configure);
			  flash_Read(buf,addr+FLASH_START_ADDR,num);	
				memcpy(&flash_MainData.flash_loadprofile_configure,buf,num);
				break;
				
				case  DATALAYER_OPERATION_loadprofile_capture_period: 	
				addr = ((uint8_t *)&flash_MainData.loadprofile_capture_period - (uint8_t *)&flash_MainData.flah_MainData_EE_start);  
				num = sizeof(flash_MainData.loadprofile_capture_period);
			  flash_Read(buf,addr+FLASH_START_ADDR,num);	
				memcpy(&flash_MainData.loadprofile_capture_period,buf,num);
				break;
				
			
  			case  DATALAYER_OPERATION_loadprofile_number_of_items: 	
				addr = ((uint8_t *)&flash_MainData.loadprofile_number_of_items - (uint8_t *)&flash_MainData.flah_MainData_EE_start);  
				num = sizeof(flash_MainData.loadprofile_number_of_items);
       
			  flash_Read(buf,addr+FLASH_START_ADDR,num);	
				memcpy(&flash_MainData.loadprofile_number_of_items,buf,num);
			
				break;
				
			
			default:
				break;
		}

		break;

	case flash_MAINDATA_WRITE:

		switch(FLASH_operation)
		{
			  case  DATALAYER_OPERATION_loadprofile_configure: 	
				addr = ((uint8_t *)&flash_MainData.flash_loadprofile_configure - (uint8_t *)&flash_MainData.flah_MainData_EE_start); 
				num = sizeof(flash_MainData.flash_loadprofile_configure);
				memcpy(buf,&flash_MainData.flash_loadprofile_configure,num);
			  flash_Write((uint8_t*)buf,addr+FLASH_START_ADDR,num);			//从倒数第100个地址处开始,写入SIZE长度的数据
				
				break;
				
				case  DATALAYER_OPERATION_loadprofile_capture_period: 	
				addr = ((uint8_t *)&flash_MainData.loadprofile_capture_period - (uint8_t *)&flash_MainData.flah_MainData_EE_start); 
				num = sizeof(flash_MainData.loadprofile_capture_period);
				memcpy(buf,&flash_MainData.loadprofile_capture_period,num);
			  flash_Write((uint8_t*)buf,addr+FLASH_START_ADDR,num);			//从倒数第100个地址处开始,写入SIZE长度的数据
				
				break;
				
			  case  DATALAYER_OPERATION_loadprofile_number_of_items: 	
				addr = ((uint8_t *)&flash_MainData.loadprofile_number_of_items - (uint8_t *)&flash_MainData.flah_MainData_EE_start); 
				num = sizeof(flash_MainData.loadprofile_number_of_items);
				memcpy(buf,&flash_MainData.loadprofile_number_of_items,num);
			  flash_Write((uint8_t*)buf,addr+FLASH_START_ADDR,num);			//从倒数第100个地址处开始,写入SIZE长度的数据
				
				break;
				
			default:
				break;
		}
		
			ret = 1;
		break;
	}
	return ret;
}

//======================
uint8_t FLASH_DataLayer_check_CheckCode(uint8_t *buf,uint32_t num)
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


uint8_t FLASH_DataLayer_add_CheckCode(uint8_t *buf,uint32_t num)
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








