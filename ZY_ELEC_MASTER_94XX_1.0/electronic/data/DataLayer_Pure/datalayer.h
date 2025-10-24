#ifndef __DATALAYER_H
#define __DATALAYER_H
#include "main.h"
#include "eeprom.h"
#include <stddef.h>

/*****************************************************************************
** \brief	DEBUG 模式
*****************************************************************************/
#define MAINDATA_DEBUG

/*****************************************************************************
** \brief	log 打印函数
*****************************************************************************/
//#ifdef MAINDATA_DEBUG
//#define maindata_log_printf(...)  \
//	{                             	\
//		pc_printf("[MAINDATA] "); 	\
//		pc_printf(__VA_ARGS__);   	\
//		pc_printf("\r\n");        	\
//	}
//#endif

/*****************************************************************************
** \brief	常量声明
*****************************************************************************/
// clang-format off

#define	DATALAYER_EEPROM_BYTES			511		//单条存储读取最大字节数，针??? maindata_operation 函数

#define	EEPROM_START_ADDR  0000			//eeprom 起始地址

typedef struct
{
		uint32_t	test;
}test_data_t;





/*****************************************************************************
** \brief	数据存储读取和写???
*****************************************************************************/
// clang-format off
#define	DataLayer_storage_init			eeprom_init			//myflash_init
#define	DataLayer_storage_read			eeprom_read			//myflash_read
#define	DataLayer_storage_write			eeprom_write		//myflash_write
// clang-format on

/*****************************************************************************
** \brief	全局有效数据
*****************************************************************************/
typedef  struct
{
	uint8_t	MainData_EE_start;						

	test_data_t test_data;
	
	uint8_t	MainData_EE_END;
	///////////////////////
}MainData_t;

extern MainData_t MainData;

/*****************************************************************************
** \brief	指令执???枚???
*****************************************************************************/
typedef enum
{
	DATALAYER_OPERATION_METER_INFO = 0,
	DATALAYER_OPERATION_TEST,
	DATALAYER_OPERATION_MAX,
}DataLayer_operation_t;

typedef enum
{
	MAINDATA_READ,
	MAINDATA_WRITE,
} maindata_rw_t;

/*****************************************************************************
** \brief	变量声明
*****************************************************************************/

/*****************************************************************************
** \brief	函数声明
*****************************************************************************/
uint8_t	DataLayer_operation(maindata_rw_t rw,DataLayer_operation_t operation);
uint8_t DataLayer_check_CheckCode(uint8_t *buf,uint32_t num);
uint8_t DataLayer_add_CheckCode(uint8_t *buf,uint32_t num);
#endif
