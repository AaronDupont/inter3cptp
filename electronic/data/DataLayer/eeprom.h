/*****************************************************************************************************
****公司名称：■无锡淘金智能科技有限公司
****文件名称：■eeprom.h
****摘    要：■EEPROM驱动程序驱动程序(头文件)
****作	  者：■杨爱祥
****联系方式：■18651577416
******************************************************************************************************/
#ifndef __EEPROM_H
#define __EEPROM_H

#include "myiic.h"

/*****************************************************************************
** \brief DEBUG 模式
*****************************************************************************/
#define EEPROM_DEBUG

/*****************************************************************************
** \brief log 打印函数
*****************************************************************************/
//#ifdef EEPROM_DEBUG
//#define eeprom_log_printf(...)  \
//	{                           \
//		pc_printf("[EEPROM] ");   \
//		pc_printf(__VA_ARGS__); \
//		pc_printf("\r\n");      \
//	}
//#endif

/*****************************************************************************
** \brief 变量声明-EEPROM规格
*****************************************************************************/
// clang-format off
#define AT24C01					(uint32_t)0X007F		//128Byte -->page:  8byte
#define AT24C02					(uint32_t)0X00FF		//256Byte -->page:  8byte
#define AT24C04					(uint32_t)0X01FF		//512Byte -->page: 16byte
#define AT24C08					(uint32_t)0X03FF		//1KByte  -->page: 16byte
#define AT24C16					(uint32_t)0X07FF		//2KByte  -->page: 16byte
#define AT24C32					(uint32_t)0X0FFF		//4KByte  -->page: 32byte
#define AT24C64					(uint32_t)0X1FFF		//8KByte  -->page: 32byte
#define AT24C128				(uint32_t)0X3FFF		//16KByte -->page: 64byte
#define AT24C256				(uint32_t)0X7FFF		//32KByte -->page: 64byte
#define AT24C512				(uint32_t)0XFFFF		//64KByte -->page:128byte
#define AT24C1024				(uint32_t)0X1FFFF		//128KByte-->page:128byte
// clang-format on

/*****************************************************************************
** \brief 变量声明-EEPROM_PAGE_NUM规格
*****************************************************************************/
// clang-format off
#define AT24C01_PAGE_NUM		8				//128Byte -->page:  8byte
#define AT24C02_PAGE_NUM		8				//256Byte -->page:  8byte
#define AT24C04_PAGE_NUM		16				//512Byte -->page: 16byte
#define AT24C08_PAGE_NUM		16				//1KByte  -->page: 16byte
#define AT24C16_PAGE_NUM		16				//2KByte  -->page: 16byte
#define AT24C32_PAGE_NUM		32				//4KByte  -->page: 32byte
#define AT24C64_PAGE_NUM		32				//8KByte  -->page: 32byte
#define AT24C128_PAGE_NUM		64				//16KByte -->page: 64byte
#define AT24C256_PAGE_NUM		64				//32KByte -->page: 64byte
#define AT24C512_PAGE_NUM		128				//64KByte -->page:128byte
#define AT24C1024_PAGE_NUM		128				//128KByte-->page:128byte
// clang-format on

/*****************************************************************************
** \brief 变量声明-使用的哪款EEPROM-需要手动填写
*****************************************************************************/
// clang-format off
#define EEPROM_TYPE				AT24C256
#define EEPROM_PAGE_NUM			AT24C256_PAGE_NUM
// clang-format on

/*****************************************************************************
** \brief 变量声明-EEPROM读写
*****************************************************************************/
// clang-format off
#define EEPROM_CMD_WRITE		0xA0			//写操作
#define EEPROM_CMD_READ			0xA1			//读操作

#define EEPROM_RESET			0x12345681 //修改其他值，复位EEPROM 
//#define EEPROM_RESET			0x12345679 //修改其他值，复位EEPROM 

//0x56789BA4 - 叙利亚三相电表生产20250116
// clang-format on

/*****************************************************************************
** \brief 函数声明
*****************************************************************************/
uint8_t eeprom_init(void);										 //初始化EEPROM
uint8_t eeprom_read_byte(uint32_t addr);						 //指定地址读取一个字节
void eeprom_write_byte(uint32_t addr, uint8_t data);			 //指定地址写入一个字节
void eeprom_read(uint32_t addr, uint8_t *pbuffer, uint32_t num); //在指定位置连续读取n个字节
void eeprom_page_write(uint32_t addr, uint8_t *pbuffer, uint32_t num);
void eeprom_page_read(uint32_t addr, uint8_t *pbuffer, uint32_t num);
void eeprom_big_read(uint32_t addr, uint8_t *pbuffer, uint32_t num);
void eeprom_write(uint32_t addr, uint8_t *pbuffer, uint32_t num); //在指定位置连续写入n个字节
uint8_t eeprom_check(void);										  //检查器件
uint8_t eeprom_text(void);										  //检查器件批量读写测试

#endif
