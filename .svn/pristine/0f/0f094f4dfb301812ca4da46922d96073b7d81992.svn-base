#ifndef __FLASH_DATALAYER_H
#define __FLASH_DATALAYER_H
#include "main.h"
#include "eeprom.h"
#include "usart.h"
#include <stddef.h>
#include "gxobjects.h"


typedef struct 
{
	  int number_of_items_max;
	  int number_of_items;
	
}loadprofile_number_of_items_t;


typedef struct 
{
	uint8_t loadprofile_configure_data1[198];
	uint8_t loadprofile_configure_data2[198];
	uint8_t loadprofile_configure_data3[198];
	uint8_t loadprofile_configure_data4[198];
	 
}loadprofile_configure_t;




typedef struct 
{
	  uint8_t capture_period[8];
	 
}loadprofile_capture_period_t;



/*****************************************************************************
** \brief	全局有效数据
*****************************************************************************/
typedef  struct
{
	uint8_t	flah_MainData_EE_start;	
  loadprofile_configure_t flash_loadprofile_configure; //	loadprofile_configure
	
	loadprofile_capture_period_t loadprofile_capture_period;
	
	loadprofile_number_of_items_t  loadprofile_number_of_items;  //flash写入的条数

	
}flash_MainData_t;

extern flash_MainData_t flash_MainData;


typedef enum
{
	DATALAYER_OPERATION_loadprofile_configure=0,    //profile 配置
	DATALAYER_OPERATION_loadprofile_capture_period, //生成周期
	DATALAYER_OPERATION_loadprofile_number_of_items,   //flash写入的条数
	
}flash_DataLayer_operation_t;


typedef enum
{
	flash_MAINDATA_READ,
	flash_MAINDATA_WRITE,
} flash_maindata_rw_t;


uint8_t	FLASH_DataLayer_operation(flash_maindata_rw_t rw,flash_DataLayer_operation_t FLASH_operation);




#endif
