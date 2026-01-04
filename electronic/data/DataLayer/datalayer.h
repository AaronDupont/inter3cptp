#ifndef __DATALAYER_H
#define __DATALAYER_H

#include "eeprom.h"
#include "em.h"
#include "usart.h"
#include <stddef.h>
#include "event.h"
#include "his_data.h"
#include "three_pha_em.h"
#include "sts_token.h"
/************************************修改************************************/
/*****************************************************************************
** \brief	数据存储读取和写
*****************************************************************************/
#define	DataLayer_storage_init			eeprom_init			//myflash_init
#define	DataLayer_storage_read			eeprom_read			//myflash_read
#define	DataLayer_storage_write			eeprom_write		//myflash_write

// 主区域划分(单位 字节)
/************************************配置区域************************************/
//10KB
#define CONFIG_AREA_START				0x0000
#define CONFIG_AREA_SIZE				10240		
	
// 校表数据地址	
#define CONFIG_CHECK_METER_ADD			CONFIG_AREA_START
#define CONFIG_CHECKMETER_SIZE			300
	
// 表号数据地址	
#define CONFIG_METERINFO_ADD			CONFIG_CHECK_METER_ADD + CONFIG_CHECKMETER_SIZE
#define CONFIG_METERINFO_SIZE			20
	
// 密码数据地址
#define CONFIG_PASSWORDINFO_ADD			CONFIG_METERINFO_ADD + CONFIG_METERINFO_SIZE
#define CONFIG_PASSWORDINFO_SIZE		20
	
// 通讯数据地址
#define CONFIG_COMMUNICATEINFO_ADD		CONFIG_PASSWORDINFO_ADD + CONFIG_PASSWORDINFO_SIZE
#define CONFIG_COMMUNICATEINFO_SIZE		20
	
// AMI数据地址
#define CONFIG_AMIINFO_ADD				CONFIG_COMMUNICATEINFO_ADD + CONFIG_COMMUNICATEINFO_SIZE
#define CONFIG_AMIINFO_SIZE				20
	
// 周期数据地址	
#define CONFIG_PERIOD_ADD				CONFIG_AMIINFO_ADD + CONFIG_AMIINFO_SIZE
#define CONFIG_PERIOD_SIZE				20
	
// 费率数据地址	
#define CONFIG_TRAIFF_ADD				CONFIG_PERIOD_ADD + CONFIG_PERIOD_SIZE
#define CONFIG_TRAIFF_SIZE				300
	
// 屏幕配置数据地址	
#define CONFIG_SCREEN_ADD				CONFIG_TRAIFF_ADD + CONFIG_TRAIFF_SIZE
#define CONFIG_SCREEN_SIZE				300 



/************************************运行状态区域************************************/
//10KB
#define RUNNING_AREA_START				(CONFIG_AREA_START + CONFIG_AREA_SIZE)
#define RUNNING_AREA_SIZE				10240		
	
// 运行状态数据地址	
#define RUNNING_STATUS_ADD				RUNNING_AREA_START
#define RUNNING_STATUS_SIZE				200
	
// 运行事件相关数据地址	
#define RUNNING_EVENT_ADD				RUNNING_STATUS_ADD + RUNNING_STATUS_SIZE
#define RUNNING_EVENT_SIZE				200


/************************************用户数据区域************************************/
//12KB

// 用户数据区域		12KB
#define USER_AREA_START					(RUNNING_AREA_START + RUNNING_AREA_SIZE)
#define USER_AREA_SIZE					12288		
	
// 有功总功相关数据	
#define USER_ACT_ENERGY_ADD				USER_AREA_START
#define USER_ACT_ENERGY_SIZE			1024
	
// 无功总功相关数据
#define USER_REACT_ENERGY_ADD			(USER_ACT_ENERGY_ADD + USER_ACT_ENERGY_SIZE)
#define USER_REACT_ENERGY_SIZE			1024
	
// 预付费配置相关数据	
#define USER_PREPAY_CONFIG_ADD			(USER_REACT_ENERGY_ADD + USER_REACT_ENERGY_SIZE)
#define USER_PREPAY_CONFIG_SIZE			500

// 预付费充值相关数据
#define USER_PREPAY_CHARGE_ADD			(USER_PREPAY_CONFIG_ADD + USER_PREPAY_CONFIG_SIZE)
#define USER_PREPAY_CHARGE_SIZE			500

// STS相关数据
#define USER_STS_ADD					(USER_PREPAY_CHARGE_ADD + USER_PREPAY_CHARGE_SIZE)
#define USER_STS_SIZE					1024


// 主分区的枚举定义
typedef enum
{
	MainArea_Config = 0,	// 配置区
	MainArea_Running,		// 运行状态区
	MainArea_User,			// 用户数据区
}MainArea_T;

// 操作返回状态枚举定义
typedef enum
{
	Operation_OK,			// 操作成功
	Operation_Fail,			// 操作失败
	Operation_Oversize,		// 超出读写空间
	Operation_CRC_Err,		// 校验错误
}Operation_Status_T;

// 操作类型枚举定义
typedef enum
{
	Operation_Write,		// 写操作
	Operation_Read,			// 读操作
}Operation_Type_T;

// DLMS协议类型
typedef enum
{
	DLMS_62056_47 = 0,
	DLMS_HDLC,
	DLMS_62056_21,
}DLMS_support_protocol_T;

// 远程控制继电器状态类型
typedef enum
{
	Relay_ON = 0,
	Relay_OFF,
}Relay_Control_T;

// Dlms 清除脚本的枚举
typedef enum
{
	DLMS_Clean_ALL = 0,
	DLMS_Clean_EM,
	DLMS_Clean_Maxdemand,
	DLMS_Clean_Billing,
	DLMS_Clean_Event,
	DLMS_Clean_Loadprofile,
	DLMS_Clean_TID,
}Dlms_Clean_T;


// E2子区域信息结构体
typedef struct
{
	uint16_t item_add;			// 数据储存地址
	uint16_t item_size;			// 数据最大长度
	uint8_t* dataaddress;		// 储存数据指针
	uint16_t datasize;			// 储存数据大小
}E2_Item_Info_T;

// E2初始化操作结果
typedef struct
{
	Operation_Status_T Status;	// 最终操作结果
	uint8_t success_cnt;		// 成功次数
}E2_init_result;

// 密码权限结构体
typedef struct
{
	uint8_t password[8];
	uint16_t CRC;
}password_info_T;

// 通讯参数结构体
typedef struct
{
	DLMS_support_protocol_T dlms_support_protocol;
	uint8_t address;
	uint16_t band;
	uint16_t CRC;
}communicate_info_T;

// AMI系统参数结构体
typedef struct
{
	uint8_t reserved;
	uint16_t CRC;
}ami_info_T;

// 表号参数结构体
typedef struct 
{
	unsigned char meter_num[16];
	uint16_t CRC;
}meter_info_t;


// RTC信息结构体
typedef struct
{
	RTC_TimeTypeDef e2_rtime;
	int32_t time_zone;
	uint16_t CRC;
} meter_rtc_time_t  ;

// 结算周期相关数据结构体
typedef struct
{
	uint32_t loadprofile_interval_minute;	// loadprofile查询间隔(分钟)
	uint32_t maxdemand_interval_minute;		// 最大需量检测时间(分钟)
	uint16_t CRC;							// 校验和
}meter_period_T;

// 功率限制的数据结构体
typedef struct
{
	float power_limit1;
	float power_limit2;
	float power_limit3;
	float power_limit4;
	float power_limit5;
	float power_limit6;
	float power_limit7;
	float power_limit8;
}meter_powerlimit_T;

// CT倍比数据结构体
typedef struct
{
	float CT; // 电流
	float PT; // 电压
}CT_multiple_T;

// 运行状态相关数据结构体
typedef struct
{
	uint8_t changnei;    					// 场内                  
	uint8_t relay_state;					// 继电器状态
	uint8_t e2_init_flag;					// e2初始化标记
	uint8_t flash_init_flag;				// flash初始化标记
	uint8_t rct_init_flag;					// rtc初始化标记
	meter_rtc_time_t meter_save_rtime;		// e2存储的rtime
	uint8_t screen_mode;					// 屏幕显示小数位数
	Relay_Control_T realy_control_status;	// 远程继电器控制状态
	meter_powerlimit_T powerlimit;			// 功率限制
	CT_multiple_T CT_multiple;				// CT倍比数据
	uint16_t CRC ; 							// 校验码
} em_special_t; 

// 各种数据初始化标记集合结构体
typedef struct
{
	uint8_t flash_metadata_init_flag; // flash元数据更新标记, (0x88 说明初始化完成)
	uint8_t first_rtc_time_init_flag; // 首次初始化时间标记
	uint32_t CRC ; // 校验码
} Meter_global_var_init_flag_t;

// 事件相关数据结构体
typedef struct
{
	uint16_t meter_open_nums;			// 开盖次数
	uint16_t meter_close_nums;			// 终端盖开盖次数
	uint16_t power_up_nums;				// 上电次数
	uint16_t power_down_nums;			// 掉电次数
	
	uint16_t CRC ; // 校验码	
} Meter_event_data_t;

// IC卡相关结构体
typedef struct
{
	uint32_t ic_serial;		// IC卡序列号
    uint8_t password[6];    // IC卡密码
}Meter_ic_config_T;

// 预付费相关结构体
typedef struct
{
	uint8_t 			prepay_mode;			// 预付费模式状态
	Meter_ic_config_T 	ic_config;				// IC相关配置
	uint16_t			CRC;					// 校验和
}Meter_prepay_T;

// 费率时段数据结构体
typedef struct 
{
	uint8_t traffic_nums; // 费率时段个数
	uint8_t time_line1;
	uint8_t time_line2;
	uint8_t time_line3;
	uint8_t time_line4;
	uint8_t time_line5;
	uint8_t time_line6;
	uint8_t time_line7;
	uint8_t time_line8;

	uint32_t ui_CRC; // 校验码
}Tariff_Info_T;



/*****************************************************************************
** \brief	全局有效数据
*****************************************************************************/
typedef  struct
{
	meter_info_t 		meter_info;			// 表内信息参数
	password_info_T 	password_info;		// 密码参数
	communicate_info_T 	communicate_info;	// 通讯参数 
	ami_info_T 			ami_info;			// AMI参数
	meter_period_T 		meter_period;		// 周期参数
	em_special_t 		em_special;			// 运行状态相关数据
	Meter_event_data_t 	event_data;			// 运行事件相关数据	
	Meter_prepay_T		prepay_info;		// 预付费相关数据
	Tariff_Info_T		tariff_info;		// 费率时段参数
}MainData_t;


// 子分区的枚举定义
typedef enum
{
	Config_Checkmeter = 0,		// 校表数据
	Config_MeterInfo,			// 表号
	Config_PasswordInfo,		// 密码参数
	Config_CommunicateInfo,		// 通讯参数
	Config_AMI_Info,			// AMI参数
	
	Config_Period,				// 结算周期
	Config_Tariff,				// 费率相关配置
	Config_Screen,				// 屏幕显示配置	
		
	Running_Status,				// 运行状态相关数据
	Running_Event,				// 运行事件相关数据
		
	User_Act_Energy,			// 正向总功相关数据
	User_React_Energy,			// 反向总功相关数据
	User_Prepay_Config,			// 预付费配置相关数据
	User_Prepay_Charge,			// 预付费充值相关数据
	Sub_Area_Max,
	
	
	
}SubArea_T;

/* ------------------------------ 外部声明 ------------------------------ */
extern MainData_t MainData;

/* ------------------------------ 函数声明 ------------------------------ */
Operation_Status_T eeprom_stroage_process(Operation_Type_T Type, SubArea_T item, uint8_t* add, uint16_t datasize);
uint8_t eeprom_initializtion_data(Operation_Type_T Type);
void eeprom_data_clear_and_init(void);
void Meter_all_init_para(Dlms_Clean_T type);
#endif


