#ifndef __MY_DLMS_H
#define __MY_DLMS_H

#include "v_stdio.h"
#include "max_demand.h"

#include "bytebuffer.h"
#include "dlmssettings.h"
#include "variant.h"
#include "cosem.h"
#include "server.h"
#include "date.h"
#include "gxserializer.h"
#include "notify.h"


#define PDU_MAX_PROFILE_GENERIC_COLUMN_SIZE 100

#define HDLC_HEADER_SIZE 			17
#define HDLC_BUFFER_SIZE 			512
#define PDU_BUFFER_SIZE  			500

#define WRAPPER_BUFFER_SIZE 		8 + PDU_BUFFER_SIZE
#define WRAPPER_MAX_APDU_LEN  		512

#define FLAG_ID 					"ZYS"
#define SERIAL_NUMBER 				123456l
#define MFN_STR						"SBCS"

#define DEVICE_NAME					"xuliya_three"
#define METER_TYPE					"SMART AMI"
#define INIT_RATE					"RATE1"


#define  HIS_DATA_LNSTR  	 "1.0.99.1.0.255"  



/******* 日志 各个字段的 lnstr********/
#define EVENT_CODE_LNSTR						"0.0.96.11.0.255"		// 事件编码
#define METER_UP_COVER_OPEN_EVENT_LNSTR			"0.0.99.98.1.255"		// 上盖开盖事件
#define METER_UP_COVER_CLOSE_EVENT_LNSTR		"0.0.99.98.2.255"       // 上盖关盖事件
#define METER_TERMINAL_OPEN_EVENT_LNSTR			"0.0.99.98.3.255"       // 终端盖开盖事件
#define METER_TERMINAL_CLOSE_EVENT_LNSTR		"0.0.99.98.4.255"       // 终端盖关盖事件
#define METER_COMMUNICATE_OPEN_EVENT_LNSTR		"0.0.99.98.5.255"       // 通讯模块开盖事件
#define METER_COMMUNICATE_CLOSE_EVENT_LNSTR		"0.0.99.98.6.255"       // 通讯模块关盖事件
#define METER_POWER_UP_EVENT_LNSTR				"0.0.99.98.7.255"		// 上电事件
#define METER_POWER_DOWN_EVENT_LNSTR			"0.0.99.98.8.255"		// 掉电事件
#define METER_BAT_LOW_EVENT_LNSTR				"0.0.99.98.9.255"		// 欠压事件
#define METER_MAGNETIC_EVENT_LNSTR				"0.0.99.98.10.255"		// 磁检测事件
#define METER_BYPASS_EVENT_LNSTR				"0.0.99.98.11.255"		// 旁路事件
#define METER_IC_EVENT_LNSTR					"0.0.99.98.12.255"		// 刷卡事件

#define METER_OVERPOWER_LNSTR					"0.0.99.98.13.255"		// 过载事件
#define METER_OVERCURRENT_LNSTR					"0.0.99.98.14.255"		// 过流事件
#define METER_OVERVOLT_LNSTR					"0.0.99.98.15.255"		// 过压事件
#define METER_LOWVOLT_LNSTR						"0.0.99.98.16.255"		// 欠压事件
#define METER_REVERSE_LNSTR						"0.0.99.98.17.255"		// 反向电流事件
#define METER_MISSPHASE_LNSTR					"0.0.99.98.18.255"		// 缺相事件
#define METER_ERRPHASE_LNSTR					"0.0.99.98.19.255"		// 错误相位连接事件
#define METER_HIGHTEMP_LNSTR					"0.0.99.98.20.255"		// 高温事件
#define METER_LOWTEMP_LNSTR						"0.0.99.98.21.255"		// 低温事件
#define METER_NEUTRALERR_LNSTR					"0.0.99.98.22.255"		// 掉零线事件
		







/******* 负荷曲线 各个字段的 lnstr********/
// 电压
#define LP_VOLT_A_LNSTR				"1.0.32.7.0.255"
#define LP_VOLT_B_LNSTR				"1.0.52.7.0.255"
#define LP_VOLT_C_LNSTR				"1.0.72.7.0.255"
// 电流
#define LP_CURRENT_A_LNSTR			"1.0.31.7.0.255"
#define LP_CURRENT_B_LNSTR			"1.0.51.7.0.255"
#define LP_CURRENT_C_LNSTR			"1.0.71.7.0.255"
// 电能
#define LP_ACT_ALL_ENERGY			"1.0.15.8.0.255"
#define LP_REACT_QI_ENERGY			"1.0.5.8.0.255"
#define LP_REACT_QII_ENERGY         "1.0.6.8.0.255"
#define LP_REACT_QIII_ENERGY        "1.0.7.8.0.255"
#define LP_REACT_QIV_ENERGY         "1.0.8.8.0.255"
// 功率因数
#define LP_PF_LNSTR					"1.0.13.7.0.255"







/******* 历史数据 各个字段的 lnstr********/
#define	HIS_METERID_LNSTR		"0.0.96.1.0.255"	// 表号
#define HIS_BAT_LNSTR			"0.0.96.6.3.255"	// 电池
#define	HIS_FAEGY_R1_LNSTR		"1.0.1.8.1.255"		// 正向有功电能r1
#define	HIS_FAEGY_R2_LNSTR		"1.0.1.8.2.255"     // 正向有功电能r2
#define	HIS_FAEGY_R3_LNSTR		"1.0.1.8.3.255"     // 正向有功电能r3
#define	HIS_FAEGY_R4_LNSTR		"1.0.1.8.4.255"     // 正向有功电能r4
#define	HIS_FAEGY_R5_LNSTR		"1.0.1.8.5.255"		// 正向有功电能r5
#define	HIS_FAEGY_R6_LNSTR		"1.0.1.8.6.255"     // 正向有功电能r6
#define	HIS_FAEGY_R7_LNSTR		"1.0.1.8.7.255"     // 正向有功电能r7
#define	HIS_FAEGY_R8_LNSTR		"1.0.1.8.8.255"     // 正向有功电能r8
#define	HIS_FAEGY_ALL_LNSTR		"1.0.1.8.0.255"     // 正向有功总电能累计
	
#define	HIS_RAEGY_R1_LNSTR		"1.0.2.8.1.255"		// 反向有功电能r1
#define	HIS_RAEGY_R2_LNSTR		"1.0.2.8.2.255"     // 反向有功电能r2
#define	HIS_RAEGY_R3_LNSTR		"1.0.2.8.3.255"     // 反向有功电能r3
#define	HIS_RAEGY_R4_LNSTR		"1.0.2.8.4.255"     // 反向有功电能r4
#define	HIS_RAEGY_R5_LNSTR		"1.0.2.8.5.255"		// 反向有功电能r5
#define	HIS_RAEGY_R6_LNSTR		"1.0.2.8.6.255"     // 反向有功电能r6
#define	HIS_RAEGY_R7_LNSTR		"1.0.2.8.7.255"     // 反向有功电能r7
#define	HIS_RAEGY_R8_LNSTR		"1.0.2.8.8.255"     // 反向有功电能r8
#define	HIS_RAEGY_ALL_LNSTR		"1.0.2.8.0.255"     // 反向有功总电能累计

#define HIS_ACTEGY_ALL_LENSTR	"1.0.15.8.0.255"	// 有功总功(正向+反向)

#define	HIS_FREGY_R1_LNSTR		"1.0.3.8.1.255"		// 正向无功电能r1
#define	HIS_FREGY_R2_LNSTR		"1.0.3.8.2.255"     // 正向无功电能r2
#define	HIS_FREGY_R3_LNSTR		"1.0.3.8.3.255"     // 正向无功电能r3
#define	HIS_FREGY_R4_LNSTR		"1.0.3.8.4.255"     // 正向无功电能r4
#define	HIS_FREGY_R5_LNSTR		"1.0.3.8.5.255"		// 正向无功电能r5
#define	HIS_FREGY_R6_LNSTR		"1.0.3.8.6.255"     // 正向无功电能r6
#define	HIS_FREGY_R7_LNSTR		"1.0.3.8.7.255"     // 正向无功电能r7
#define	HIS_FREGY_R8_LNSTR		"1.0.3.8.8.255"     // 正向无功电能r8
#define	HIS_FREGY_ALL_LNSTR		"1.0.3.8.0.255"     // 正向无功总电能累计
	
#define	HIS_RREGY_R1_LNSTR		"1.0.4.8.1.255"		// 反向无功电能r1
#define	HIS_RREGY_R2_LNSTR		"1.0.4.8.2.255"     // 反向无功电能r2
#define	HIS_RREGY_R3_LNSTR		"1.0.4.8.3.255"     // 反向无功电能r3
#define	HIS_RREGY_R4_LNSTR		"1.0.4.8.4.255"     // 反向无功电能r4
#define	HIS_RREGY_R5_LNSTR		"1.0.4.8.5.255"		// 反向无功电能r5
#define	HIS_RREGY_R6_LNSTR		"1.0.4.8.6.255"     // 反向无功电能r6
#define	HIS_RREGY_R7_LNSTR		"1.0.4.8.7.255"     // 反向无功电能r7
#define	HIS_RREGY_R8_LNSTR		"1.0.4.8.8.255"     // 反向无功电能r8
#define	HIS_RREGY_ALL_LNSTR		"1.0.4.8.0.255"     // 反向无功总电能累计

#define HIS_QIEGY_LNSTR			"1.0.5.8.0.255"		// 无功正向第一象限电能
#define HIS_QIIEGY_LNSTR        "1.0.6.8.0.255"     // 无功正向第二象限电能
#define HIS_QIIIEGY_LNSTR       "1.0.7.8.0.255"     // 无功反向第三象限电能
#define HIS_QIVEGY_LNSTR        "1.0.8.8.0.255"     // 无功反向第四象限电能






/********************************************
** 相关结构体定义
********************************************/
typedef enum {
	DLMS_PROCESS_NULL = 0,
	DLMS_PROCESS_LINK,
	DLMS_PROCESS_LINK_OK,
} MY_DLMS_PROCESS_STATE_T;

typedef struct {
	MY_DLMS_PROCESS_STATE_T process;
	
} MY_DLMS_T;


typedef enum{
	OCTER_STRING = 0,
	BIT_STRING,
	FLOAT_DT,
	INT16_DT,
	UINT8_DT,
	INT32_DT,
	UINT16_DT,
	UINT32_DT,

	
	
} ASSOCIATED_DATA_TYPE;

typedef struct{
	uint8_t ln[6]; // logicname
	gxData* gxData_ptr;	// gxdata地址
	uint8_t * data_ptr; // 数据指针
	uint8_t data_size;	// 数据大小
	uint8_t data_arr_capacity; // 数组容量大小
	ASSOCIATED_DATA_TYPE data_type; // 数据类型

} Init_data_object_t;


// dlms协议中 data类型查询需要的数据集合
typedef struct{
	uint8_t logic_device_name_str[17]; // 逻辑设备名
	uint8_t mfn_arr[10];	// 设备厂商名
	uint8_t device_type[13]; // 设备类别
	uint8_t current_rate[6]; // 当前费率

} Dlms_data_object_data_t; 



typedef struct{
	uint8_t ln[6]; // logicname
	gxRegister* gxData_ptr;	// gxdata地址
	uint8_t * data_ptr; // 数据指针
	ASSOCIATED_DATA_TYPE data_type; // 数据类型
	DLMS_UNIT data_unit; // register 单位
	int8_t scaler;	// 小数位
} Init_register_object_t;


// 需量object对象
typedef struct
{
	uint8_t ln[6]; // logicname
	gxDemandRegister * gxDemandReg_ptr; // 需量指针
	int32_t * current_valve;
	Demand_register_T * cap_reg_ptr ; // 捕获对象的指针
} Demand_register_object_t ;



typedef struct{
	uint8_t ln[6];
	gxProfileGeneric * gx_pfG;
	uint8_t * event_num_ptr;
	

} Init_loadprofile_event_object_t;



typedef enum
{
	GURUX_EVENT_CODES_UP_COVER_OPEN = 0,		// 上盖开盖事件	
	GURUX_EVENT_CODES_UP_COVER_CLOSE,			// 上盖关盖事件
	GURUX_EVENT_CODES_TERMINAL_COVER_OPEN,		// 终端盖开盖事件
	GURUX_EVENT_CODES_TERMINAL_COVER_CLOSE,		// 终端盖关盖事件
	GURUX_EVENT_CODES_COMMUNICATE_COVER_OPEN,	// 通讯盖开盖事件
	GURUX_EVENT_CODES_COMMUNICATE_COVER_CLOSE,	// 通讯盖关盖事件
	GURUX_EVENT_CODES_BAT_LOW,					// 电池低电压事件
	GURUX_EVENT_CODES_POWER_UP,					// 电表上电事件
	GURUX_EVENT_CODES_POWER_DOWN,				// 电表掉电事件
	GURUX_EVENT_CODES_MAGNETIC,					// 磁检测事件
	GURUX_EVENT_CODES_BYPASS,					// 旁路事件
	GURUX_EVENT_CODES_IC,						// 刷卡事件
	
	GURUX_EVENT_CODES_OVERPOWER,				// 过载事件
	GURUX_EVENT_CODES_OVERCURRENT,				// 过流事件
	GURUX_EVENT_CODES_OVERVOLT,					// 过压事件
	GURUX_EVENT_CODES_LOWVOLT,					// 欠压事件
	GURUX_EVENT_CODES_REVERSE,					// 反向电流事件
	GURUX_EVENT_CODES_MISSPHASE,				// 缺相事件
	GURUX_EVENT_CODES_ERRPHASE,					// 错误相位连接事件
	GURUX_EVENT_CODES_HIGHTEMP,					// 高温事件
	GURUX_EVENT_CODES_LOWTEMP,					// 低温事件
	GURUX_EVENT_CODES_NEUTRALERR,				// 掉零线事件
	
	
//	//Meter is powered.
//	GURUX_EVENT_CODES_POWER_UP = 0x1,
//	//User has change the time.
//	GURUX_EVENT_CODES_TIME_CHANGE = 0x2,
//	//DST status is changed.
//	GURUX_EVENT_CODES_DST = 0x4,
//	//Push message is sent.
//	GURUX_EVENT_CODES_PUSH = 0x8,
//	//Meter makes auto connect.
//	GURUX_EVENT_CODES_AUTO_CONNECT = 0x10,
//	//User has change the password.
//	GURUX_EVENT_CODES_PASSWORD_CHANGED = 0x20,
//	//Wrong password tried 3 times.
//	GURUX_EVENT_CODES_WRONG_PASSWORD = 0x40,
//	//Disconnect control state is changed.
//	GURUX_EVENT_CODES_OUTPUT_RELAY_STATE = 0x80,
//	//User has reset the meter.
//	GURUX_EVENT_CODES_GLOBAL_METER_RESET = 0x100,
//	// low bat .
//	GURUX_EVENT_CODES_LOW_BAT = 0x200,
//	// FLASH ERR
//	GURUX_EVENT_CODES_FLASH_ERR = 0x201,
//	// ram err
//	GURUX_EVENT_CODES_RAM_ERR = 0x202,
//	// rtc err
//	GURUX_EVENT_CODES_RTCLOSS = 0x203,
//	// mcu err
//	GURUX_EVENT_CODES_MCU_ERR = 0x204,

//	GURUX_EVENT_CODES_ADCERR = 0x205,
//	GURUX_EVENT_CODES_SUPCAPERR  = 0x206,
//	GURUX_EVENT_CODES_RELAYERR  = 0x207,


//	GURUX_EVENT_CODES_POWERDOWN = 0x208 ,
//	GURUX_EVENT_CODES_POWERUP  =0x209  ,
//	GURUX_EVENT_CODES_RTCTIMEUPDATE =0x20A  ,
//	GURUX_EVENT_CODES_OTHERSETUPDATE =0x20B  ,
//	GURUX_EVENT_CODES_STOPEM =0x20C ,
//	GURUX_EVENT_CODES_IOUPDATE  =0x20D ,
//	GURUX_EVENT_CODES_METERRESET =0x20E  ,
//	GURUX_EVENT_CODES_HOLEPHIN  =0x20F ,
//	GURUX_EVENT_CODES_METERRECONN =0x210  ,

//	GURUX_EVENT_CODES_METER_COVER_OPEN = 0x211 ,
//	GURUX_EVENT_CODES_TERM_COVER_OPEN_UNDERVOLT = 0x212 ,
//	GURUX_EVENT_CODES_TERM_COVER_OPEN_WITHOUTVOLT = 0x213 ,
//	GURUX_EVENT_CODES_REVERSE_POWER = 0x214 , 
//	GURUX_EVENT_CODES_MAGNETIC = 0x215 , 
//	GURUX_EVENT_CODES_INSCCEK = 0x216 , 
//	GURUX_EVENT_CODES_GNDCEK = 0x217 , 
//	GURUX_EVENT_CODES_NBTL_M6 = 0x218,

} GURUX_EVENT_CODES;



/********************************************
** 变量声明
********************************************/
extern uint8_t Rx_data;
extern gxByteBuffer data2;
extern MY_DLMS_T g_dlms_info;
extern gxClock clock1;
extern gxData currentlyActiveTariff; 
extern Dlms_data_object_data_t dlms_data_data; // data object 中的数据


/*******************************loadprofile****************************************/
extern gxProfileGeneric loadpf_data;
extern gxProfileGeneric loadpf_hisdata; // 历史数据profile
/******************************* alram 日志  ****************************************/



/******************************* 事件 日志  ****************************************/
extern gxProfileGeneric loadpf_upcover_open_event;		// 上盖开盖事件的loadprofile
extern gxProfileGeneric loadpf_upcover_close_event;		// 上盖关盖事件的loadprofile
extern gxProfileGeneric loadpf_termcover_open_event;	// 终端盖开盖事件的loadprofile
extern gxProfileGeneric loadpf_termcover_close_event;  	// 终端盖关盖事件的loadprofile
extern gxProfileGeneric loadpf_commcover_open_event;	// 通讯模块盖开盖事件的loadprofile
extern gxProfileGeneric loadpf_commcover_close_event;	// 通讯模块盖关盖事件的loadprofile
extern gxProfileGeneric loadpf_power_up_event;			// 上电事件的loadprofile
extern gxProfileGeneric loadpf_power_down_event;		// 掉电事件的loadprofile
extern gxProfileGeneric loadpf_bat_low_event;			// 电池欠压的loadprofile
extern gxProfileGeneric loadpf_magnetic_event;			// 磁检测的loadprofile
extern gxProfileGeneric loadpf_bypass_event;			// 旁路的loadprofile
extern gxProfileGeneric loadpf_ic_event;				// ic刷卡的loadprofile

extern gxProfileGeneric loadpf_overpower_event;			// 过载的loadprofile
extern gxProfileGeneric loadpf_overcurrent_event;		// 过流的loadprofile
extern gxProfileGeneric loadpf_overvolt_event;			// 过压的loadprofile 
extern gxProfileGeneric loadpf_lowvolt_event;			// 欠压的loadprofile
extern gxProfileGeneric loadpf_reverse_event;			// 反向的loadprofile
extern gxProfileGeneric loadpf_missphase_event;			// 缺相的loadprofile
extern gxProfileGeneric loadpf_errphase_event;			// 错误相位连接的loadprofile
extern gxProfileGeneric loadpf_hightemp_event;			// 高温的loadprofile
extern gxProfileGeneric loadpf_lowtemp_event;			// 低温的loadprofile
extern gxProfileGeneric loadpf_neutralerr_event;		// 掉零线的loadprofile

/******************************* 篡改 日志  ****************************************/




/******************************* 最大需量  ****************************************/
extern gxDemandRegister demandRegister_foract_all;				// 本月总正向有功功率需量
extern gxDemandRegister demandRegister_foract_r1;  				// 本月r1正向有功功率需量
extern gxDemandRegister demandRegister_foract_r2;  				// 本月r2正向有功功率需量
extern gxDemandRegister demandRegister_foract_r3;  				// 本月r3正向有功功率需量
extern gxDemandRegister demandRegister_foract_r4;  				// 本月r4正向有功功率需量
extern gxDemandRegister demandRegister_foract_r5;  				// 本月r5正向有功功率需量
extern gxDemandRegister demandRegister_foract_r6;  				// 本月r6正向有功功率需量
extern gxDemandRegister demandRegister_foract_r7;  				// 本月r7正向有功功率需量
extern gxDemandRegister demandRegister_foract_r8;  				// 本月r8正向有功功率需量

extern gxDemandRegister demandRegister_reveact_all; 			// 本月总反向有功功率需量
extern gxDemandRegister demandRegister_reveact_r1;  			// 本月r1反向有功功率需量
extern gxDemandRegister demandRegister_reveact_r2;  			// 本月r2反向有功功率需量
extern gxDemandRegister demandRegister_reveact_r3;  			// 本月r3反向有功功率需量
extern gxDemandRegister demandRegister_reveact_r4;  			// 本月r4反向有功功率需量
extern gxDemandRegister demandRegister_reveact_r5;  			// 本月r5反向有功功率需量
extern gxDemandRegister demandRegister_reveact_r6;  			// 本月r6反向有功功率需量
extern gxDemandRegister demandRegister_reveact_r7;  			// 本月r7反向有功功率需量
extern gxDemandRegister demandRegister_reveact_r8;  			// 本月r8反向有功功率需量

extern gxDemandRegister demandRegister_forreact_all;			// 本月总正向无功功率需量
extern gxDemandRegister demandRegister_forreact_r1;  			// 本月r1正向无功功率需量
extern gxDemandRegister demandRegister_forreact_r2;  			// 本月r2正向无功功率需量
extern gxDemandRegister demandRegister_forreact_r3;  			// 本月r3正向无功功率需量
extern gxDemandRegister demandRegister_forreact_r4;  			// 本月r4正向无功功率需量
extern gxDemandRegister demandRegister_forreact_r5;  			// 本月r5正向无功功率需量
extern gxDemandRegister demandRegister_forreact_r6;  			// 本月r6正向无功功率需量
extern gxDemandRegister demandRegister_forreact_r7;  			// 本月r7正向无功功率需量
extern gxDemandRegister demandRegister_forreact_r8;  			// 本月r8正向无功功率需量

extern gxDemandRegister demandRegister_revereact_all; 			// 本月总反向无功功率需量
extern gxDemandRegister demandRegister_revereact_r1;  			// 本月r1反向无功功率需量
extern gxDemandRegister demandRegister_revereact_r2;  			// 本月r2反向无功功率需量
extern gxDemandRegister demandRegister_revereact_r3;  			// 本月r3反向无功功率需量
extern gxDemandRegister demandRegister_revereact_r4;  			// 本月r4反向无功功率需量
extern gxDemandRegister demandRegister_revereact_r5;  			// 本月r5反向无功功率需量
extern gxDemandRegister demandRegister_revereact_r6;  			// 本月r6反向无功功率需量
extern gxDemandRegister demandRegister_revereact_r7;  			// 本月r7反向无功功率需量
extern gxDemandRegister demandRegister_revereact_r8;  			// 本月r8反向无功功率需量




/******************************* 费率相关  ****************************************/
extern gxActivityCalendar activityCalendar;
extern gxDayProfileAction ACTIVE_DAY_PROFILE_ACTIONS1[8];





/********************************************
** 函数声明
********************************************/
uint8_t my_dlms_init(void);
void time_now(gxtime* value, unsigned char meterTime);
void my_dlms_perform(void);

void loadprofile_updateEventState(uint32_t value , gxProfileGeneric * pg);
void get_flash_addr_and_dataIndex( uint32_t * flash_read_addr , uint8_t * diff_event_index);

void loadprofile_generate(void);
void send_errRegister(void);
void send_hisdata(void);
void send_lpdata(void);
void loadprofile_hisdata_generate(void);

void dlms_wrapper_recv_byte(uint8_t data);







#endif
