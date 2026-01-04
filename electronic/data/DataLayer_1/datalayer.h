/*****************************************************************************************************
****公司名称：■无锡中仪智能科技有限公司
****文件名称：■maindata.h
****摘    要：■所有参数(头文件)
****作	  者：■孙壮
****联系方式：■182 xxxx xxxx
******************************************************************************************************/
#ifndef __DATALAYER_H
#define __DATALAYER_H

#include "eeprom.h"

/*****************************************************************************
** \brief	DEBUG 模式
*****************************************************************************/
#define MAINDATA_DEBUG

/*****************************************************************************
** \brief	log 打印函数
*****************************************************************************/
//#ifdef MAINDATA_DEBUG
//#define maindata_log_printf(...)  \
//	{                             \
//		pc_printf("[MAINDATA] "); \
//		pc_printf(__VA_ARGS__);   \
//		pc_printf("\r\n");        \
//	}
//#endif

/*****************************************************************************
** \brief	常量声明
*****************************************************************************/
// clang-format off
#define	EEPROM_KEYWORD				0X1F	//密钥关键字

#define	DATALAYER_EEPROM_BYTES			255		//单条存储读取最大字节数，针对 maindata_operation 函数

// clang-format on

/*****************************************************************************
** \brief	数据存储读取和写入
*****************************************************************************/
// clang-format off
#define	DataLayer_storage_init			eeprom_init			//myflash_init
#define	DataLayer_storage_read			eeprom_read			//myflash_read
#define	DataLayer_storage_write		eeprom_write		//myflash_write
// clang-format on

/*****************************************************************************
** \brief	全局有效数据
*****************************************************************************/

/*****************************************************************************
** \brief	数据长度定义
*****************************************************************************/

#define EEPROM_CHECK_LEN 1+1		//1位ADD8+1位标识符0x1F

#define DATA_LEN_1BYTE		1+EEPROM_CHECK_LEN
#define DATA_LEN_2BYTE		2+EEPROM_CHECK_LEN
#define DATA_LEN_3BYTE		3+EEPROM_CHECK_LEN
#define DATA_LEN_4BYTE		4+EEPROM_CHECK_LEN
#define DATA_LEN_5BYTE		5+EEPROM_CHECK_LEN
#define DATA_LEN_6BYTE		6+EEPROM_CHECK_LEN
#define DATA_LEN_7BYTE		7+EEPROM_CHECK_LEN
#define DATA_LEN_8BYTE		8+EEPROM_CHECK_LEN
#define DATA_LEN_12BYTE		12+EEPROM_CHECK_LEN
#define DATA_LEN_16BYTE		16+EEPROM_CHECK_LEN
#define DATA_LEN_32BYTE		32+EEPROM_CHECK_LEN
#define DATA_LEN_64BYTE		64+EEPROM_CHECK_LEN
/*****************************************************************************
** \brief	EEPROM存储地址		configuration	sector   配置扇区
** \brief	地址：		0X0000-0X1FFF 
** \brief 校验：		ADD8 + 关键字0X1F
** \brief 长度：		
*****************************************************************************/    
#define CONFIGURATION_SECTOR_ADDR	0x0008
#define	CONFIGURATION_SECTOR_END_ADDR 0X1FFF

#define METER_NUM_ADDR				CONFIGURATION_SECTOR_ADDR		//
#define METER_NUM_LEN					DATA_LEN_12BYTE							//

#define LOGIC_NAME_ADDR				METER_NUM_ADDR+METER_NUM_LEN	//
#define LOGIC_NAME_LEN				DATA_LEN_16BYTE								//

#define MCP_ADDR				LOGIC_NAME_ADDR+LOGIC_NAME_LEN	//meter calibration parameters  校表参数
#define MCP_LEN					DATA_LEN_64BYTE								//

#define	CONFIGURATION_SECTOR_LAST_ADDR 			MCP_ADDR+MCP_LEN					//尾地址

#if CONFIGURATION_SECTOR_LAST_ADDR>=CONFIGURATION_SECTOR_END_ADDR
	#error	configuration	sector overflow
#endif

/*****************************************************************************
** \brief	EEPROM存储地址		meter data sector   表数据扇区
** \brief	地址：		0X2000-03FFF 
** \brief 校验：		ADD8 + 关键字0X1F
** \brief 长度：		
*****************************************************************************/    
#define METER_DATA_SECTOR_ADDR	0x2000
#define METER_DATA_SECTOR_END_ADDR	0x3FFF

#define TOTAL_ENERGY_ADDR				METER_DATA_SECTOR_ADDR		//总功地址
#define TOTAL_ENERGY_LEN				DATA_LEN_4BYTE						//

#define	TOTAL_ACTIVE_ENERGY_ADDR				TOTAL_ENERGY_ADDR+TOTAL_ENERGY_LEN	//有功能量
#define	TOTAL_ACTIVE_ENERGY_LEN				DATA_LEN_4BYTE

#define	TOTAL_REACTIVE_ENERGY_ADDR				TOTAL_ACTIVE_ENERGY_ADDR+TOTAL_ACTIVE_ENERGY_LEN	//无功能量
#define	TOTAL_REACTIVE_ENERGY_LEN				DATA_LEN_4BYTE

#define	TOTAL_PASITIVE_ENERGY_ADDR				TOTAL_REACTIVE_ENERGY_ADDR+TOTAL_REACTIVE_ENERGY_LEN	//正向能量
#define	TOTAL_PASITIVE_ENERGY_LEN				DATA_LEN_4BYTE

#define	TOTAL_NEGATIVE_ENERGY_ADDR				TOTAL_PASITIVE_ENERGY_ADDR+TOTAL_PASITIVE_ENERGY_LEN	//正向能量
#define	TOTAL_NEGATIVE_ENERGY_LEN				DATA_LEN_4BYTE


#define	PASITIVE_T1_POWER_ADDR				TOTAL_NEGATIVE_ENERGY_ADDR+TOTAL_NEGATIVE_ENERGY_LEN	//正向T1功率
#define	PASITIVE_T1_POWER_LEN				DATA_LEN_4BYTE

#define	PASITIVE_T2_POWER_ADDR				PASITIVE_T1_POWER_ADDR+PASITIVE_T1_POWER_LEN	//正向T2功率
#define	PASITIVE_T2_POWER_LEN				DATA_LEN_4BYTE

#define	PASITIVE_T3_POWER_ADDR				PASITIVE_T2_POWER_ADDR + PASITIVE_T2_POWER_LEN	//正向T3功率
#define	PASITIVE_T3_POWER_LEN				DATA_LEN_4BYTE

#define	PASITIVE_T4_POWER_ADDR				PASITIVE_T3_POWER_ADDR + PASITIVE_T3_POWER_LEN	//正向T4功率
#define	PASITIVE_T4_POWER_LEN				DATA_LEN_4BYTE

#define	OPERATION_DATA_TIME_ADDR					PASITIVE_T4_POWER_ADDR	+ PASITIVE_T4_POWER_LEN            //日期时间 
#define	OPERATION_DATA_LEN					DATA_LEN_32BYTE	

#define	OPERATION_MD_DATA_TIME_ADDR			OPERATION_DATA_TIME_ADDR	+ OPERATION_DATA_LEN		//最大需量日期
#define	OPERATION_MD_DATA_LEN       DATA_LEN_32BYTE

#define	OPERATION_MD_ADDR						OPERATION_MD_DATA_TIME_ADDR + OPERATION_MD_DATA_LEN//最大需量功率		
#define	OPERATION_MD_LEN            DATA_LEN_4BYTE

#define	OPERATION_B1_MD_DATA_TIME_ADDR		OPERATION_MD_ADDR + OPERATION_MD_LEN				//B1最大需量日期时间
#define	OPERATION_B1_MD_DATA_LEN     DATA_LEN_32BYTE

#define	OPERATION_B1_MD_ADDR					OPERATION_B1_MD_DATA_TIME_ADDR + OPERATION_B1_MD_DATA_LEN	//B1最大需量功率
#define	OPERATION_B1_MD_LEN        DATA_LEN_4BYTE

#define	OPERATION_B2_MD_DATA_TIME_ADDR			OPERATION_B1_MD_ADDR + OPERATION_B1_MD_LEN			//B2最大需量日期时间
#define	OPERATION_B2_MD_DATA_LEN      DATA_LEN_32BYTE


#define	OPERATION_B2_MD_ADDR					OPERATION_B2_MD_DATA_TIME_ADDR + OPERATION_B2_MD_DATA_LEN//B2最大需量功率
#define	OPERATION_B2_MD_LEN         DATA_LEN_4BYTE
	
#define	OPERATION_PASITIVE_B1_POWER_ADDR			OPERATION_B2_MD_ADDR + 	OPERATION_B2_MD_LEN	//上2月正向功率
#define	OPERATION_PASITIVE_B1_POWER_LEN       DATA_LEN_4BYTE

#define	OPERATION_PASITIVE_B2_POWER_ADDR			OPERATION_PASITIVE_B1_POWER_ADDR + OPERATION_PASITIVE_B1_POWER_LEN			//上4月正向功率
#define	OPERATION_PASITIVE_B2_POWER_LEN       DATA_LEN_4BYTE

#define	OPERATION_PASITIVE_B3_POWER_ADDR			OPERATION_PASITIVE_B2_POWER_ADDR + 	OPERATION_PASITIVE_B2_POWER_LEN		//上6月正向功率
#define	OPERATION_PASITIVE_B3_POWER_LEN       DATA_LEN_4BYTE

#define	OPERATION_PASITIVE_B4_POWER_ADDR			OPERATION_PASITIVE_B3_POWER_ADDR + 	OPERATION_PASITIVE_B3_POWER_LEN		//上8月正向功率
#define	OPERATION_PASITIVE_B4_POWER_LEN       DATA_LEN_4BYTE

#define	OPERATION_PASITIVE_B5_POWER_ADDR			OPERATION_PASITIVE_B4_POWER_ADDR + OPERATION_PASITIVE_B4_POWER_LEN			//上10月正向功率
#define	OPERATION_PASITIVE_B5_POWER_LEN       DATA_LEN_4BYTE

#define	OPERATION_PASITIVE_B6_POWER_ADDR			OPERATION_PASITIVE_B5_POWER_ADDR + 	OPERATION_PASITIVE_B5_POWER_LEN		//上12月正向功率
#define	OPERATION_PASITIVE_B6_POWER_LEN	      DATA_LEN_4BYTE


#define	METER_DATA_SECTOR_LAST_ADDR 		OPERATION_PASITIVE_B6_POWER_ADDR+OPERATION_PASITIVE_B6_POWER_LEN			//尾地址

#if METER_DATA_SECTOR_LAST_ADDR>=METER_DATA_SECTOR_END_ADDR
	#error	meter data sector overflow
#endif

/*****************************************************************************
** \brief	EEPROM存储地址		event log sector   事件日志扇区
** \brief	地址：		0X4000-05FFF 
** \brief 校验：		ADD8 + 关键字0X1F
** \brief 长度：		最小长度4byte
*****************************************************************************/    
#define EVENT_LOG_SECTOR_ADDR	0x4000
#define EVENT_LOG_SECTOR_END_ADDR	0x5FFF

#define METER_COVER_REMOVE_ADDR				METER_DATA_SECTOR_ADDR		//总功地址
#define METER_COVER_REMOVE_LEN				DATA_LEN_1BYTE	

#define METER_COVER_CLOSE_ADDR				METER_COVER_REMOVE_ADDR+METER_COVER_REMOVE_LEN		//总功地址
#define METER_COVER_CLOSE_LEN					DATA_LEN_1BYTE	

#define	EVENT_LOG_SECTOR_LAST_ADDR 		METER_COVER_CLOSE_ADDR+METER_COVER_CLOSE_LEN		//尾地址

#if EVENT_LOG_SECTOR_LAST_ADDR>=EVENT_LOG_SECTOR_END_ADDR
	#error	event log sector overflow
#endif
						
/*****************************************************************************
** \brief	指令执行枚举
*****************************************************************************/
typedef enum
{
//====================================
//realTimeData     实时数据  不保存
//====================================
	DATALAYER_OPERATION_VOLTAGE,								//电压
	DATALAYER_OPERATION_PHASE_CURRENT,					//正向电流
	DATALAYER_OPERATION_NEUTRAL_CURRENT,				//反向电流
	DATALAYER_OPERATION_POWER_FACTOR,						//功率因数
	DATALAYER_OPERATION_FREQUENCY,							//频率
	DATALAYER_OPERATION_POWER,									//功率
//====================================
//configuration	sector	配置扇区
//====================================
	DATALAYER_OPERATION_METER_NUM,							//表号
	DATALAYER_OPERATION_LOGIC_NAME,							//逻辑地址
	DATALAYER_OPERATION_MCP,										//校表参数
//====================================
//meter data sector		表信息扇区
//====================================
	DATALAYER_OPERATION_TOTAL_ENERGY,						//总功
	DATALAYER_OPERATION_TOTAL_ACTIVE_ENERGY,		//有功总功
	DATALAYER_OPERATION_TOTAL_REACTIVE_ENERGY,	//无功总功
	DATALAYER_OPERATION_TOTAL_PASITIVE_ENERGY,	//正向总功
	DATALAYER_OPERATION_TOTAL_NEGATIVE_ENERGY,	//反向总功
	DATALAYER_OPERATION_PASITIVE_T1_POWER,						//正向T1功率
	DATALAYER_OPERATION_PASITIVE_T2_POWER,						//正向T2功率
	DATALAYER_OPERATION_PASITIVE_T3_POWER,						//正向T3功率
	DATALAYER_OPERATION_PASITIVE_T4_POWER,						//正向T4功率
	DATALAYER_OPERATION_DATA_TIME,						//日期时间
	DATALAYER_OPERATION_MD_DATA_TIME,						//最大需量日期时间
	DATALAYER_OPERATION_MD,											//最大需量功率									
	DATALAYER_OPERATION_B1_MD_DATA_TIME,						//B1最大需量日期
	DATALAYER_OPERATION_B1_MD,						//B1最大需量功率
	DATALAYER_OPERATION_B2_MD_DATA_TIME,						//B2最大需量日期时间
	DATALAYER_OPERATION_B2_MD,						//B2最大需量功率
	
	DATALAYER_OPERATION_PASITIVE_B1_POWER,						//上2月正向功率
	DATALAYER_OPERATION_PASITIVE_B2_POWER,						//上4月正向功率
	DATALAYER_OPERATION_PASITIVE_B3_POWER,						//上6月正向功率
	DATALAYER_OPERATION_PASITIVE_B4_POWER,						//上8月正向功率
	DATALAYER_OPERATION_PASITIVE_B5_POWER,						//上10月正向功率
	DATALAYER_OPERATION_PASITIVE_B6_POWER,						//上12月正向功率
 
//====================================
//event log sector 	日志扇区
//====================================
	DATALAYER_OPERATION_METER_COVER_REMOVE,			//开盖标志
	DATALAYER_OPERATION_METER_COVER_CLOSE,			//合盖标志
	
}DataLayer_operation_t;

/*****************************************************************************
** \brief	变量声明
*****************************************************************************/
typedef  struct
{
	float Voltage;
	float	PhaseCurrent;
	float	NeutralCurrent;
	float	PowerFactor;
	float	Frequency;
	float	Power;
	
	unsigned char meter_num[METER_NUM_LEN-EEPROM_CHECK_LEN];
	unsigned char logic_name[LOGIC_NAME_LEN-EEPROM_CHECK_LEN];
	unsigned char mcp[MCP_LEN-EEPROM_CHECK_LEN];
	unsigned char total_energy[TOTAL_ENERGY_LEN-EEPROM_CHECK_LEN];
	unsigned char total_active_energy[TOTAL_ACTIVE_ENERGY_LEN-EEPROM_CHECK_LEN];
	unsigned char total_reactive_energy[TOTAL_REACTIVE_ENERGY_LEN-EEPROM_CHECK_LEN];
	unsigned char total_pasitive_energy[TOTAL_PASITIVE_ENERGY_LEN-EEPROM_CHECK_LEN];
	unsigned char total_nagetive_energy[TOTAL_NEGATIVE_ENERGY_LEN-EEPROM_CHECK_LEN];
	unsigned char meter_cover_remove[METER_COVER_REMOVE_LEN-EEPROM_CHECK_LEN];
  unsigned char meter_cover_close[METER_COVER_CLOSE_LEN-EEPROM_CHECK_LEN];
	
	
}MainData_t;

extern MainData_t MainData;

/*****************************************************************************
** \brief	函数声明
*****************************************************************************/
uint8_t	DataLayer_top_read(DataLayer_operation_t operation,uint8_t * out_buf,uint32_t len);
uint8_t	DataLayer_bttm_write(DataLayer_operation_t operation,uint8_t * in_buf,uint32_t len);
uint8_t	DataLayer_bttm_read(DataLayer_operation_t operation,uint8_t * out_buf,uint32_t len);
uint8_t	DataLayer_top_write(DataLayer_operation_t operation,uint8_t * in_buf,uint32_t len);
uint8_t DataLayer_check_CheckCode(uint8_t *buf,uint32_t num);
uint8_t DataLayer_add_CheckCode(uint8_t *buf,uint32_t num);
#endif
