#ifndef __DATALAYER_H
#define __DATALAYER_H
#include "main.h"
#include "eeprom.h"
#include "three_pha_em.h"
#include "usart.h"
#include <stddef.h>
#include "gxobjects.h"

/*****************************************************************************
** \brief	DEBUG 妯″紡
*****************************************************************************/
#define MAINDATA_DEBUG

/*****************************************************************************
** \brief	log 鎵撳嵃鍑芥暟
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
** \brief	甯搁噺澹版槑
*****************************************************************************/
// clang-format off
#define	EEPROM_KEYWORD				0X1F	//密钥关键字

#define	DATALAYER_EEPROM_BYTES			2047		//单条存储读取最大字节数，针??? maindata_operation 函数

#define	EEPROM_START_ADDR  25000			// 原来的eeprom 起始地址

#define EEPROM_PROTOCOL_ADDR	0	// 62056协议数据存放的起始地址

#define	FLASH_START_ADDR  10			//flash存储数据起始地址


#define PROC_ADDR_MAX_DEMAND_POWER_START	0
#define PROC_ADDR_NTH_MAX_DEMAND_POWER_START	 4 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)  //2 max demand
#define PROC_ADDR_ENERGY_START	 52 * sizeof(MAXIMUM_POWER_ALL_AND_4RATE_T)   //energy


//新增 eeprom
#define CURRENT_ID_ERR_ADDR                  EEPROM_START_ADDR + sizeof(MainData)
#define CURRENT_ID_ERR_SIZE                  sizeof(int)

//校准系数存储地址
#define VOLTAGE_COEF_ADDR                    CURRENT_ID_ERR_ADDR + CURRENT_ID_ERR_SIZE
#define VOLTAGE_COEF_SIZE                    sizeof(float)
#define CURRENT_COEF_ADDR                    VOLTAGE_COEF_ADDR + VOLTAGE_COEF_SIZE
#define CURRENT_COEF_SIZE                    sizeof(float)
#define POWER_COEF_ADDR                      CURRENT_COEF_ADDR + CURRENT_COEF_SIZE
#define POWER_COEF_SIZE                      sizeof(float)

extern volatile uint16_t gui_alert_report_Event;
#define FLAG_ALERT_METER_COVER_OPEN 0x01 //上表盖开盖告警
#define FLAG_ALERT_METER_TERMINAL_COVER_OPEN 0x02 //下表盖开盖告警
#define FLAG_ALERT_REVERSE_CURRENT 0X04 //反向电流告警
#define FLAG_ALERT_POWER_ON 0X08 //上电告警
#define FLAG_ALERT_TINE_SET 0X10 //时间设置告警
#define FLAG_ALERT_BYPASS 0X20 //旁路报警


extern	int offset_read;



typedef struct 
{
	unsigned char meter_num[10];
	uint8_t meter_num_input[5];
}meter_info_t;





typedef struct 
{
	  int32_t  a_angular_deviation;             //有功功率角差 BIT[24:16]为IB通道;BIT[8:0]为IA通道
    int32_t  Va_value;              //电压有效值比差
    int32_t  Ia_value;             //A路电流有效值比差
    int32_t  Pa_activepower;             //A路有功功率比差
    int32_t  Pa_activepower_small;           //A路有功功率二次补偿                
    int32_t  Pa_reactivepower_small;           //A路无功功率二次补偿
    int32_t  Ia_value_small;           //A路电流有效值二次校正
	
}A_phase_error_correct_t;


typedef struct 
{
	  int32_t  b_angular_deviation;             //有功功率角差 BIT[24:16]为IB通道;BIT[8:0]为IA通道
    int32_t  Vb_value;              //电压有效值比差
    int32_t  Ib_value;             //A路电流有效值比差
    int32_t  Pb_activepower;             //A路有功功率比差
    int32_t  Pb_activepower_small;           //A路有功功率二次补偿                
    int32_t  Pb_reactivepower_small;           //A路无功功率二次补偿
    int32_t  Ib_value_small;           //A路电流有效值二次校正
	
}B_phase_error_correct_t;

typedef struct 
{
	  int32_t  c_angular_deviation;             //有功功率角差 BIT[24:16]为IB通道;BIT[8:0]为IA通道
    int32_t  Vc_value;              //电压有效值比差
    int32_t  Ic_value;             //A路电流有效值比差
    int32_t  Pc_activepower;             //A路有功功率比差
    int32_t  Pc_activepower_small;           //A路有功功率二次补偿                
    int32_t  Pc_reactivepower_small;           //A路无功功率二次补偿
    int32_t  Ic_value_small;           //A路电流有效值二次校正
	
}C_phase_error_correct_t;

typedef struct 
{
	  int32_t  d_angular_deviation;             //有功功率角差 BIT[24:16]为IB通道;BIT[8:0]为Id通道
    int32_t  Vd_value;              //电压有效值比差
    int32_t  Id_value;             //D路电流有效值比差
    int32_t  Pd_activepower;             //D路有功功率比差
    int32_t  Pd_activepower_small;           //D路有功功率二次补偿                
    int32_t  Pd_reactivepower_small;           //D路无功功率二次补偿
    int32_t  Id_value_small;           //D路电流有效值二次校正
	
}D_phase_error_correct_t;

typedef struct
{
	
	  A_phase_error_correct_t A_phase_error_correct;
	  B_phase_error_correct_t B_phase_error_correct;
	  C_phase_error_correct_t C_phase_error_correct;
		D_phase_error_correct_t D_phase_error_correct;
    
} em_check_t;

typedef struct
{
	float_t total_power;          //总功
	float_t positive_active_total_power;    //正向总功	
	float_t positive_active_rate1_power;    //正向总功
	float_t positive_active_rate2_power;    //正向总功
	float_t positive_active_rate3_power;    //正向总功
	float_t positive_active_rate4_power;    //正向总功

	float_t positive_reactive_total_power;    //正向总功	
	float_t positive_reactive_rate1_power;    //正向总功
	float_t positive_reactive_rate2_power;    //正向总功
	float_t positive_reactive_rate3_power;    //正向总功
	float_t positive_reactive_rate4_power;    //正向总功

	float_t opositive_active_total_power;    //反向总功	
	float_t opositive_active_rate1_power;    //反向总功		
	float_t opositive_active_rate2_power;    //反向总功
	float_t opositive_active_rate3_power;    //反向总功	
	float_t opositive_active_rate4_power;    //反向总功				

	float_t opositive_reactive_total_power;    //反向总功	
	float_t opositive_reactive_rate1_power;    //反向总功
	float_t opositive_reactive_rate2_power;    //反向总功
	float_t opositive_reactive_rate3_power;    //反向总功
	float_t opositive_reactive_rate4_power;    //反向总功


	float_t reactive_energy_QI_total_power;    //第一象限	
	float_t reactive_energy_QI_rate1_power;    
	float_t reactive_energy_QI_rate2_power;    
	float_t reactive_energy_QI_rate3_power;    
	float_t reactive_energy_QI_rate4_power;    


	float_t reactive_energy_QII_total_power;    //第二象限	
	float_t reactive_energy_QII_rate1_power;    
	float_t reactive_energy_QII_rate2_power;    
	float_t reactive_energy_QII_rate3_power;    
	float_t reactive_energy_QII_rate4_power;    


	float_t reactive_energy_QIII_total_power;    //第三象限	
	float_t reactive_energy_QIII_rate1_power;    
	float_t reactive_energy_QIII_rate2_power;    
	float_t reactive_energy_QIII_rate3_power;    
	float_t reactive_energy_QIII_rate4_power;    


	float_t reactive_energy_QIV_total_power;    //第四象限	
	float_t reactive_energy_QIV_rate1_power;    
	float_t reactive_energy_QIV_rate2_power;    
	float_t reactive_energy_QIV_rate3_power;    
	float_t reactive_energy_QIV_rate4_power;    
} em_data_t;
//extern em_check EM_CHECK;

typedef struct
{
	float_t Va;                    // A相电压有效值
	float_t Ia;                    // A相电流有效值 
	float_t Pa;                    // A相有功率有效值
	float_t real_Pa;                    // A相有功率有效值
	float_t Qa;                    // A相有功率有效值
	float_t real_Qa;                    // A相有功率有效值
	float_t Pa_apparent;					 //视在功率
	float_t Va_err;                // A相电压误差
	float_t Ia_err;                // A相电流误差
	float_t Pa_err;                // A相功率误差
	float_t Pa_small_err;          // A相小信号功率误差
	float_t a_angular_deviation_err;// A相角差误差
	float_t a_frequency;             //A相频率
	float_t a_active_powerfactor;           //功率因数
	float_t a_reactive_powerfactor;           //功率因数
	float_t a_angle;   //电压与电流夹角
} A_Phase_parameter_t;

typedef struct
{
    float_t Vb;                    // A相电压有效值
	  float_t Ib;                    // A相电流有效值 
	  float_t Pb;                    // A相功率有效值
	  float_t real_Pb;                    // A相功率有效值
	  float_t Qb;                    // A相有功率有效值
	  float_t real_Qb;                    // A相有功率有效值
	  float_t Pb_apparent;					 //视在功率
	  float_t Vb_err;                // A相电压误差
	  float_t Ib_err;                // A相电流误差
	  float_t Pb_err;                // A相功率误差
	  float_t Pb_small_err;          // A相小信号功率误差
    float_t b_angular_deviation_err;// A相角差误差
	  float_t b_frequency;             //A相频率
	  float_t b_active_powerfactor;           //功率因数
    float_t b_reactive_powerfactor;           //功率因数
	  float_t b_angle;   //电压与电流夹角
} B_Phase_parameter_t;

typedef struct
{
    float_t Vc;                    // A相电压有效值
	  float_t Ic;                    // A相电流有效值 
	  float_t Pc;                    // A相功率有效值
	  float_t real_Pc;                    // A相功率有效值
	  float_t Qc;                    // A相有功率有效值
	  float_t real_Qc;                    // A相有功率有效值
	  float_t Pc_apparent;					 //视在功率
	  float_t Vc_err;                // A相电压误差
	  float_t Ic_err;                // A相电流误差
	  float_t Pc_err;                // A相功率误差
	  float_t Pc_small_err;          // A相小信号功率误差
    float_t c_angular_deviation_err;// A相角差误差
	  float_t c_frequency;             //A相频率
	  float_t c_active_powerfactor;           //功率因数
    float_t c_reactive_powerfactor;           //功率因数
	  float_t c_angle;     //电压与电流夹角
} C_Phase_parameter_t;

typedef struct
{
    float_t Vd;                    // A相电压有效值
	  float_t Id;                    // A相电流有效值 
	  float_t Pd;                    // A相功率有效值
	  float_t real_Pd;                    // A相功率有效值
	  float_t Qd;                    // A相有功率有效值
	  float_t real_Qd;                    // A相有功率有效值
	  float_t Pd_apparent;					 //视在功率
	  float_t Vd_err;                // A相电压误差
	  float_t Id_err;                // A相电流误差
	  float_t Pd_err;                // A相功率误差
	  float_t Pd_small_err;          // A相小信号功率误差
    float_t d_angular_deviation_err;// A相角差误差
	  float_t d_frequency;             //A相频率
	  float_t d_active_powerfactor;           //功率因数
    float_t d_reactive_powerfactor;           //功率因数
} D_Phase_parameter_t;


typedef struct
{
    float_t Rated_Vn;              // 额定电压
    float_t Rated_In;              // 额定电流-
    float_t Rated_Pn;              // 额定功率
	  float_t active_max_demand;
	  float_t reactive_max_demand;
    A_Phase_parameter_t A_Phase_parameter;
	  B_Phase_parameter_t B_Phase_parameter;
		C_Phase_parameter_t C_Phase_parameter;
	  D_Phase_parameter_t D_Phase_parameter;
	
} em_value_t;

//extern em_value EM_VALUE;

typedef struct
{
  	uint8_t changnei;    //场内                               
    uint8_t key_down;    //按键                  
    uint8_t uncap_cover1;//表上盖拆盖 
    uint8_t uncap_cover2;//透明底壳拆盖 	
    uint8_t bypass;      //旁路             
  	uint8_t worring;     //报警              
		uint8_t undervoltage;//欠压  
		
} em_special_t;

typedef struct
{
	float_t	MD;    //需量
	RTC_TimeTypeDef MD_time;//需量时间
}energy_md_t;






typedef struct
{
	uint32_t ERR_num;
	uint32_t ERR[5];
	RTC_TimeTypeDef ERR_time[5];
}energy_em_err_t;




typedef struct
{
	uint8_t standard_event_index ;
	uint8_t standard_event_index_sum ;
} standard_event_index_t;


typedef struct
{
	uint8_t cover1_cover2_index ;		// 当前索引
	uint8_t cover1_cover2_index_sum ; // 总条数
} fraud_detection_index_t;


typedef struct
{
	uint8_t power_quality_index ;		// 当前索引
	uint8_t power_quality_index_sum ; // 总条数
} power_quality_index_t;


typedef struct 
{
	  uint32_t number_of_items_max;
	  uint32_t number_of_items;
	
}flash_number_of_items_t;



typedef struct 
{
	uint8_t period_data[2];
	uint8_t number_of_period_data[2];
}demad_register_t;


typedef struct 
{
	uint8_t clock_data[24];
}time_clock_t;

typedef struct 
{
	uint8_t calendar_setting_name[2];
	uint8_t calendar_setting_season[128];
	uint8_t calendar_setting_week[72];
	uint8_t calendar_setting_day1[50];
	uint8_t calendar_setting_day2[50];
	uint8_t calendar_setting_day3[50];
	uint8_t calendar_setting_day4[50];
	uint8_t calendar_setting_day5[50];
	uint8_t calendar_setting_day6[50];
	uint8_t calendar_setting_day7[50];
	uint8_t calendar_setting_day8[50];
	uint8_t calendar_setting_end[24];
	
}calendar_setting_t;


typedef struct 
{
	uint8_t billing_configure_data[793];
	
}billing_configure_t;

typedef struct 
{
	uint8_t scroll_display_configure_data [221];//1-10
	uint8_t scroll_display_configure_data1[221];//11-20
	uint8_t scroll_display_configure_data2[221];//21-30
	uint8_t scroll_display_configure_data3[221];//31-40
	uint8_t scroll_display_configure_data4[221];//41-50
	uint8_t scroll_display_configure_data5[221];//51-60
	uint8_t scroll_display_configure_data6[221];//61-64
}scroll_display_configure_t;


typedef struct 
{
	uint8_t manual_display_configure_data[221];//1-10
	uint8_t manual_display_configure_data1[221];//11-20
	uint8_t manual_display_configure_data2[221];//21-30
	uint8_t manual_display_configure_data3[221];//31-40
	uint8_t manual_display_configure_data4[221];//41-50
	uint8_t manual_display_configure_data5[221];//51-60
	uint8_t manual_display_configure_data6[221];//62-64
	
}manual_display_configure_t;



typedef struct 
{
	 uint8_t end_of_billing_data[24];
}end_of_billing_t;




typedef struct
{
	uint8_t terminal_date_time[16];  
	
} cover1_open_t;




typedef struct
{

	uint8_t top_date_time[16];  

} cover2_open_t;

typedef struct
{
	uint8_t terminal_date_time[14];  
	

} cover1_close_t;


typedef struct
{

	uint8_t top_date_time[14];  

} cover2_close_t;


typedef struct
{

	uint8_t terminal_box_open_number[2];  
	uint8_t merter_cover_open_number[2];  

} cover_open_numbers_t;


typedef struct
{
 
	uint8_t billing_month_index;  
	uint8_t billing_month_total_index;  
	
} billing_index_t;


typedef struct
{
 
	uint8_t password_level1[8]; 
	uint8_t password_level2[8]; 
	uint8_t password_level3[8]; 
	
} password_setting_t;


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
	meter_info_t meter_info;		//表信息
	em_check_t em_check;				//校表数据
	em_data_t em_data;					//总功		
	em_special_t em_special;		//图标数据
	password_setting_t password_setting;
	energy_em_err_t energy_em_err;	
	demad_register_t demad_register;  //最大需量设置的周期与次数
	time_clock_t time_clock;    //时钟
	calendar_setting_t calendar_setting;  // 费率设置
	end_of_billing_t end_of_billing;    //  结算时间节点
	billing_configure_t billing_configure; //计费配置

	standard_event_index_t standard_event_index;  //标准事件（上电掉电）
	fraud_detection_index_t fraud_detection_index;  //主盖、尾盖打开事件
	power_quality_index_t power_quality_index;  //电源连接事件（旁路检测事件，反向电流事件）

	billing_index_t billing_index;  //billing数据
	flash_number_of_items_t  flash_number_of_items;  //flash写入的条数
	cover1_open_t cover1_open;  //主盖打开时间
	cover2_open_t cover2_open;  //尾盖打开时间

	cover_open_numbers_t cover_open_numbers;  //开盖次数


	scroll_display_configure_t scroll_display_configure; 
	manual_display_configure_t manual_display_configure;

	//	cover1_close_t cover1_close;
	//	cover2_close_t cover2_close;

	///////////////////////

	struct tm mytmstruct;		


	em_value_t em_value; // 计量数据
	INT32UBIT em_err;
	uint8_t communicate;
	uint8_t production_mode;//生产模式：0：非生产模式，1:生产模式,2:禁用
	uint8_t  power_up_para_init_flag;
	uint8_t billing_month;	//当前已经生成billing数据的月份
	uint8_t relay_state;	// 继电器状态
	float balance;

	em_data_t pre_saveem_data;//计量的时候比较计量差值的上次计量数据
	uint8_t em_saveArea_index;

}MainData_t;

extern MainData_t MainData;



						
/************************************故障位报警****************************************/
#define delay_err   MainData.em_err.bits.bit0  //继电器故障
#define epprom_err   MainData.em_err.bits.bit1 //epprom故障
#define bat_err   MainData.em_err.bits.bit2//电池故障
#define clock_err   MainData.em_err.bits.bit3//时钟故障
#define esam_err   MainData.em_err.bits.bit4//esam故障
#define current_unbalance_err   MainData.em_err.bits.bit5//电流不平衡
#define current_reverse_err   MainData.em_err.bits.bit6//电流反向
#define overvoltage_err   MainData.em_err.bits.bit7//过压
#define overpower_err   MainData.em_err.bits.bit8//超功率故障
#define openupcap_err   MainData.em_err.bits.bit9//开上盖
#define overcurrent_err   MainData.em_err.bits.bit10//过流
#define opendowmcap_err   MainData.em_err.bits.bit11//开下盖

/*****************************************************************************
** \brief	指令执行枚举
*****************************************************************************/
typedef enum
{
	DATALAYER_OPERATION_METER_INFO = 0,
	DATALAYER_OPERATION_EM_CHECK,
	DATALAYER_OPERATION_ALL_ENERGY,
	DATALAYER_OPERATION_EM_DATA,
	DATALAYER_OPERATION_TIME,
	DATALAYER_OPERATION_EM_SPECIAL,
	DATALAYER_OPERATION_SECRET_SETTING,
	DATALAYER_OPERATION_cover1_open,   //主盖打开时间
	DATALAYER_OPERATION_cover2_open,   //尾盖打开时间
	DATALAYER_OPERATION_cover_open_numbers,     //开盖次数
	DATALAYER_OPERATION_DEMAND_REGISTER,       //最大需量设置的周期与次数
	DATALAYER_OPERATION_calendar_setting,  //费率
	DATALAYER_OPERATION_CLOCK,                 //时钟
	DATALAYER_OPERATION_flash_number_of_items,   //flash写入的条数
	DATALAYER_OPERATION_EM_ERR_REPORT, 	//错误  
	DATALAYER_OPERATION_standard_evevt_index,    //标准事件（上电掉电）
	DATALAYER_OPERATION_cover_index,          //主盖、尾盖打开事件
	DATALAYER_OPERATION_power_quality_index,      //电源连接事件（旁路检测事件，反向电流事件）
	DATALAYER_OPERATION_billing_index,
	DATALAYER_OPERATION_productmode_configure,   //生产模式
	DATALAYER_OPERATION_power_up_para_init_flag,   //初始化参数标记
	DATALAYER_OPERATION_billing_month,						//billing上一次生成的月份值 
	DATALAYER_OPERATION_RELAY_STATE,				// 继电器状态
	DATALAYER_OPERATION_BALANCE,					// 余量存储
	
	DATALAYER_OPERATION_EM_SAVEAREA_INDEX, // 计量数据存储位置读取

	DATALAYER_OPERATION_CURRENT_D_ERR, // D相电流错误比例
	
	DATALAYER_OPERATION_VOLTAGE_COEF,   // 电压校准系数
	DATALAYER_OPERATION_CURRENT_COEF,   // 电流校准系数
	DATALAYER_OPERATION_POWER_COEF,     // 功率校准系数
	
	DATALAYER_OPERATION_MAX,
	
	     
	DATALAYER_OPERATION_end_of_billing,       //billing数据
	DATALAYER_OPERATION_Billing_configure,    //计费配置
	
	
	//DATALAYER_OPERATION_end_of_billing_data,  //billing数据
	DATALAYER_OPERATION_scroll_display_configure,
	DATALAYER_OPERATION_manual_display_configure,
	
	
	
}DataLayer_operation_t;

















typedef enum {
    /**************************  最大需量相关   *******************************/
    MAXIMUM_FORWORD_ACTIVE_POWER = 0,	// 正向有功 all & 4 rate 最大需量
    MAXIMUM_REVERSE_ACTIVE_POWER,			// 反向有功 all & 4 rate 最大需量
    MAXIMUM_FORWORD_REACTIVE_POWER,		// 正向无功 all & 4 rate 最大需量
    MAXIMUM_REVERSE_REACTIVE_POWER,		// 反向无功 all & 4 rate 最大需量

    HIS_PRE1_MAX_FOR_ACT_POWER,			// 历史需量 正向有功 前1个月 all & 4 rate,
    HIS_PRE1_MAX_REVE_ACT_POWER,		// 历史需量 反向有功 前1个月 all & 4 rate,
    HIS_PRE1_MAX_FOR_REACT_POWER,		// 历史需量 正向无功 前1个月 all & 4 rate,
    HIS_PRE1_MAX_REVE_REACT_POWER,	// 历史需量 反向无功 前1个月 all & 4 rate,

    HIS_PRE2_MAX_FOR_ACT_POWER,		// 历史需量 正向有功 前第2个月 all & 4 rate,
    HIS_PRE2_MAX_REVE_ACT_POWER,	// 历史需量 反向有功 前第2个月 all & 4 rate,
    HIS_PRE2_MAX_FOR_REACT_POWER,	// 历史需量 正向无功 前第2个月 all & 4 rate,
    HIS_PRE2_MAX_REVE_REACT_POWER,// 历史需量 反向无功 前第2个月 all & 4 rate,

    HIS_PRE3_MAX_FOR_ACT_POWER,		// 历史需量 正向有功 前3个月 all & 4 rate,
    HIS_PRE3_MAX_REVE_ACT_POWER,	// 历史需量 反向有功 前第3个月 all & 4 rate,
    HIS_PRE3_MAX_FOR_REACT_POWER,	// 历史需量 正向无功 前第3个月 all & 4 rate,
    HIS_PRE3_MAX_REVE_REACT_POWER,// 历史需量 反向无功 前第3个月 all & 4 rate,

    HIS_PRE4_MAX_FOR_ACT_POWER,		// 历史需量 前4个月 all & 4 rate,
    HIS_PRE4_MAX_REVE_ACT_POWER,	// 历史需量 反向有功 前第4个月 all & 4 rate,
    HIS_PRE4_MAX_FOR_REACT_POWER,	// 历史需量 正向无功 前第4个月 all & 4 rate,
    HIS_PRE4_MAX_REVE_REACT_POWER,// 历史需量 反向无功 前第4个月 all & 4 rate,

    HIS_PRE5_MAX_FOR_ACT_POWER,		// 历史需量 前5个月 all & 4 rate,
    HIS_PRE5_MAX_REVE_ACT_POWER,	// 历史需量 反向有功 前第5个月 all & 4 rate,
    HIS_PRE5_MAX_FOR_REACT_POWER,	// 历史需量 正向无功 前第5个月 all & 4 rate,
    HIS_PRE5_MAX_REVE_REACT_POWER,// 历史需量 反向无功 前第5个月 all & 4 rate,

    HIS_PRE6_MAX_FOR_ACT_POWER,		// 历史需量 前6个月 all & 4 rate,
    HIS_PRE6_MAX_REVE_ACT_POWER,	// 历史需量 反向有功 前第6个月 all & 4 rate,
    HIS_PRE6_MAX_FOR_REACT_POWER,	// 历史需量 正向无功 前第6个月 all & 4 rate,
    HIS_PRE6_MAX_REVE_REACT_POWER,// 历史需量 反向无功 前第6个月 all & 4 rate,

    HIS_PRE7_MAX_FOR_ACT_POWER,	// 历史需量 前7个月 all & 4 rate,
    HIS_PRE7_MAX_REVE_ACT_POWER,	// 历史需量 反向有功 前第7个月 all & 4 rate,
    HIS_PRE7_MAX_FOR_REACT_POWER,	// 历史需量 正向无功 前第7个月 all & 4 rate,
    HIS_PRE7_MAX_REVE_REACT_POWER,// 历史需量 反向无功 前第7个月 all & 4 rate,

    HIS_PRE8_MAX_FOR_ACT_POWER,	// 历史需量 前8个月 all & 4 rate,
    HIS_PRE8_MAX_REVE_ACT_POWER,	// 历史需量 反向有功 前第8个月 all & 4 rate,
    HIS_PRE8_MAX_FOR_REACT_POWER,	// 历史需量 正向无功 前第8个月 all & 4 rate,
    HIS_PRE8_MAX_REVE_REACT_POWER,// 历史需量 反向无功 前第8个月 all & 4 rate,


    HIS_PRE9_MAX_FOR_ACT_POWER,	// 历史需量 前9个月 all & 4 rate,
    HIS_PRE9_MAX_REVE_ACT_POWER,	// 历史需量 反向有功 前第9个月 all & 4 rate,
    HIS_PRE9_MAX_FOR_REACT_POWER,	// 历史需量 正向无功 前第9个月 all & 4 rate,
    HIS_PRE9_MAX_REVE_REACT_POWER,// 历史需量 反向无功 前第9个月 all & 4 rate,

    HIS_PRE10_MAX_FOR_ACT_POWER,	// 历史需量 前10个月 all & 4 rate,
    HIS_PRE10_MAX_REVE_ACT_POWER,	// 历史需量 反向有功 前第10个月 all & 4 rate,
    HIS_PRE10_MAX_FOR_REACT_POWER,	// 历史需量 正向无功 前第10个月 all & 4 rate,
    HIS_PRE10_MAX_REVE_REACT_POWER,// 历史需量 反向无功 前第10个月 all & 4 rate,

    HIS_PRE11_MAX_FOR_ACT_POWER,	// 历史需量 前11个月 all & 4 rate,
    HIS_PRE11_MAX_REVE_ACT_POWER,	// 历史需量 反向有功 前第11个月 all & 4 rate,
    HIS_PRE11_MAX_FOR_REACT_POWER,	// 历史需量 正向无功 前第11个月 all & 4 rate,
    HIS_PRE11_MAX_REVE_REACT_POWER,// 历史需量 反向无功 前第11个月 all & 4 rate,

    HIS_PRE12_MAX_FOR_ACT_POWER,	// 历史需量 前12个月 all & 4 rate,
    HIS_PRE12_MAX_REVE_ACT_POWER,	// 历史需量 反向有功 前第12个月 all & 4 rate,
    HIS_PRE12_MAX_FOR_REACT_POWER,	// 历史需量 正向无功 前第12个月 all & 4 rate,
    HIS_PRE12_MAX_REVE_REACT_POWER,// 历史需量 反向无功 前第12个月 all & 4 rate,


    //	MAXIMUM_DEMAND_PURE,		// 不考虑正向反向有功无功的最大需量


    FOR_ACTIVE_ENERGY, 		// 累计正向总电能
    REVE_ACTIVE_ENERGY, 	// 累计反向总电能
    FOR_REACTIVE_ENERGY, 	// 累计正向总电能
    REVE_REACTIVE_ENERGY, // 累计反向总电能

    REACTIVE_ENERGY_QI,			// 无功第一象限总功
    REACTIVE_ENERGY_QII,		// 无功第二象限总功
    REACTIVE_ENERGY_QIII,		// 无功第三象限总功
    REACTIVE_ENERGY_QIV,		// 无功第四象限总功

		HIS_PRE1_FOR_ACTIVE_ENERGY,		 // 1th累计正向总电能
		HIS_PRE1_REVE_ACTIVE_ENERGY, 	 // 1th累计反向总电能
	  HIS_PRE1_FOR_REACTIVE_ENERGY,  // 1th累计正向总电能
		HIS_PRE1_REVE_REACTIVE_ENERGY, // 1th累计反向总电能
		HIS_PRE1_REACTIVE_ENERGY_QI,	 // 1th 无功第一象限
		HIS_PRE1_REACTIVE_ENERGY_QII,	 // 1th 无功第二象限
		HIS_PRE1_REACTIVE_ENERGY_QIII, // 1th 无功第三象限
		HIS_PRE1_REACTIVE_ENERGY_QIV,	 // 1th 无功第四象限
		
		HIS_PRE2_FOR_ACTIVE_ENERGY,		 // 2th累计正向总电能
		HIS_PRE2_REVE_ACTIVE_ENERGY, 	 // 2th累计反向总电能
	  HIS_PRE2_FOR_REACTIVE_ENERGY,  // 2th累计正向总电能
		HIS_PRE2_REVE_REACTIVE_ENERGY, // 2th累计反向总电能
		HIS_PRE2_REACTIVE_ENERGY_QI,	 // 2th 无功第一象限
		HIS_PRE2_REACTIVE_ENERGY_QII,	 // 2th 无功第二象限
		HIS_PRE2_REACTIVE_ENERGY_QIII, // 2th 无功第三象限
		HIS_PRE2_REACTIVE_ENERGY_QIV,	 // 2th 无功第四象限
		
		HIS_PRE3_FOR_ACTIVE_ENERGY,		 // 3th累计正向总电能
		HIS_PRE3_REVE_ACTIVE_ENERGY, 	 // 3th累计反向总电能
	  HIS_PRE3_FOR_REACTIVE_ENERGY,  // 3th累计正向总电能
		HIS_PRE3_REVE_REACTIVE_ENERGY, // 3th累计反向总电能
		HIS_PRE3_REACTIVE_ENERGY_QI,	 // 3th 无功第一象限
		HIS_PRE3_REACTIVE_ENERGY_QII,	 // 3th 无功第二象限
		HIS_PRE3_REACTIVE_ENERGY_QIII, // 3th 无功第三象限
		HIS_PRE3_REACTIVE_ENERGY_QIV,	 // 3th 无功第四象限
		
		HIS_PRE4_FOR_ACTIVE_ENERGY,		 // 4th累计正向总电能
		HIS_PRE4_REVE_ACTIVE_ENERGY, 	 // 4th累计反向总电能
	  HIS_PRE4_FOR_REACTIVE_ENERGY,  // 4th累计正向总电能
		HIS_PRE4_REVE_REACTIVE_ENERGY, // 4th累计反向总电能
		HIS_PRE4_REACTIVE_ENERGY_QI,	 // 4th 无功第一象限
		HIS_PRE4_REACTIVE_ENERGY_QII,	 // 4th 无功第二象限
		HIS_PRE4_REACTIVE_ENERGY_QIII, // 4th 无功第三象限
		HIS_PRE4_REACTIVE_ENERGY_QIV,	 // 4th 无功第四象限
																			
		HIS_PRE5_FOR_ACTIVE_ENERGY,		 // 5th累计正向总电能
		HIS_PRE5_REVE_ACTIVE_ENERGY, 	 // 5th累计反向总电能
	  HIS_PRE5_FOR_REACTIVE_ENERGY,  // 5th累计正向总电能
		HIS_PRE5_REVE_REACTIVE_ENERGY, // 5th累计反向总电能
		HIS_PRE5_REACTIVE_ENERGY_QI,	 // 5th 无功第一象限
		HIS_PRE5_REACTIVE_ENERGY_QII,	 // 5th 无功第二象限
		HIS_PRE5_REACTIVE_ENERGY_QIII, // 5th 无功第三象限
		HIS_PRE5_REACTIVE_ENERGY_QIV,	 // 5th 无功第四象限
		
		
		HIS_PRE6_FOR_ACTIVE_ENERGY,		 // 6th累计正向总电能
		HIS_PRE6_REVE_ACTIVE_ENERGY, 	 // 6th累计反向总电能
	  HIS_PRE6_FOR_REACTIVE_ENERGY,  // 6th累计正向总电能
		HIS_PRE6_REVE_REACTIVE_ENERGY, // 6th累计反向总电能
		HIS_PRE6_REACTIVE_ENERGY_QI,	 // 6th 无功第一象限
		HIS_PRE6_REACTIVE_ENERGY_QII,	 // 6th 无功第二象限
		HIS_PRE6_REACTIVE_ENERGY_QIII, // 6th 无功第三象限
		HIS_PRE6_REACTIVE_ENERGY_QIV,	 // 6th 无功第四象限
																			
		
		HIS_PRE7_FOR_ACTIVE_ENERGY,		 // 7th累计正向总电能
		HIS_PRE7_REVE_ACTIVE_ENERGY, 	 // 7th累计反向总电能
	  HIS_PRE7_FOR_REACTIVE_ENERGY,  // 7th累计正向总电能
		HIS_PRE7_REVE_REACTIVE_ENERGY, // 7th累计反向总电能
		HIS_PRE7_REACTIVE_ENERGY_QI,	 // 7th 无功第一象限
		HIS_PRE7_REACTIVE_ENERGY_QII,	 // 7th 无功第二象限
		HIS_PRE7_REACTIVE_ENERGY_QIII, // 7th 无功第三象限
		HIS_PRE7_REACTIVE_ENERGY_QIV,	 // 7th 无功第四象限
		
		
		HIS_PRE8_FOR_ACTIVE_ENERGY,		 // 2th累计正向总电能
		HIS_PRE8_REVE_ACTIVE_ENERGY, 	 // 2th累计反向总电能
	  HIS_PRE8_FOR_REACTIVE_ENERGY,  // 2th累计正向总电能
		HIS_PRE8_REVE_REACTIVE_ENERGY, // 2th累计反向总电能
		HIS_PRE8_REACTIVE_ENERGY_QI,	 // 2th 无功第一象限
		HIS_PRE8_REACTIVE_ENERGY_QII,	 // 2th 无功第二象限
		HIS_PRE8_REACTIVE_ENERGY_QIII, // 2th 无功第三象限
		HIS_PRE8_REACTIVE_ENERGY_QIV,	 // 2th 无功第四象限
		
		HIS_PRE9_FOR_ACTIVE_ENERGY,		 // 2th累计正向总电能
		HIS_PRE9_REVE_ACTIVE_ENERGY, 	 // 2th累计反向总电能
	  HIS_PRE9_FOR_REACTIVE_ENERGY,  // 2th累计正向总电能
		HIS_PRE9_REVE_REACTIVE_ENERGY, // 2th累计反向总电能
		HIS_PRE9_REACTIVE_ENERGY_QI,	 // 2th 无功第一象限
		HIS_PRE9_REACTIVE_ENERGY_QII,	 // 2th 无功第二象限
		HIS_PRE9_REACTIVE_ENERGY_QIII, // 2th 无功第三象限
		HIS_PRE9_REACTIVE_ENERGY_QIV,	 // 2th 无功第四象限
		
		
		HIS_PRE10_FOR_ACTIVE_ENERGY,		 // 10th累计正向总电能
		HIS_PRE10_REVE_ACTIVE_ENERGY, 	 // 10th累计反向总电能
	  HIS_PRE10_FOR_REACTIVE_ENERGY,   // 10th累计正向总电能
		HIS_PRE10_REVE_REACTIVE_ENERGY,  // 10th累计反向总电能
		HIS_PRE10_REACTIVE_ENERGY_QI,	   // 10th 无功第一象限
		HIS_PRE10_REACTIVE_ENERGY_QII,	 // 10th 无功第二象限
		HIS_PRE10_REACTIVE_ENERGY_QIII,  // 10th 无功第三象限
		HIS_PRE10_REACTIVE_ENERGY_QIV,	 // 10th 无功第四象限
		
		HIS_PRE11_FOR_ACTIVE_ENERGY,		 // 11th累计正向总电能
		HIS_PRE11_REVE_ACTIVE_ENERGY, 	 // 11th累计反向总电能
	  HIS_PRE11_FOR_REACTIVE_ENERGY,   // 11th累计正向总电能
		HIS_PRE11_REVE_REACTIVE_ENERGY,  // 11th累计反向总电能
		HIS_PRE11_REACTIVE_ENERGY_QI,	   // 11th 无功第一象限
		HIS_PRE11_REACTIVE_ENERGY_QII,	 // 11th 无功第二象限
		HIS_PRE11_REACTIVE_ENERGY_QIII,  // 11th 无功第三象限
		HIS_PRE11_REACTIVE_ENERGY_QIV,	 // 11th 无功第四象限
																				
		HIS_PRE12_FOR_ACTIVE_ENERGY,		 // 12th累计正向总电能
		HIS_PRE12_REVE_ACTIVE_ENERGY, 	 // 12th累计反向总电能
	  HIS_PRE12_FOR_REACTIVE_ENERGY,   // 12th累计正向总电能
		HIS_PRE12_REVE_REACTIVE_ENERGY,  // 12th累计反向总电能
		HIS_PRE12_REACTIVE_ENERGY_QI,	   // 12th 无功第一象限
		HIS_PRE12_REACTIVE_ENERGY_QII,	 // 12th 无功第二象限
		HIS_PRE12_REACTIVE_ENERGY_QIII,  // 12th 无功第三象限
		HIS_PRE12_REACTIVE_ENERGY_QIV,	 // 12th 无功第四象限
		
		
		// 历史截至上个月的总消耗
		HIS_PRE_MONTH_TOTAL_FOR_ACTIVE_ENERGY,
		HIS_PRE_MONTH_TOTAL_REVE_ACTIVE_ENERGY, 	
		HIS_PRE_MONTH_TOTAL_FOR_REACTIVE_ENERGY,  
		HIS_PRE_MONTH_TOTAL_REVE_REACTIVE_ENERGY, 
		HIS_PRE_MONTH_TOTAL_REACTIVE_ENERGY_QI,	  
		HIS_PRE_MONTH_TOTAL_REACTIVE_ENERGY_QII,	
		HIS_PRE_MONTH_TOTAL_REACTIVE_ENERGY_QIII, 
		HIS_PRE_MONTH_TOTAL_REACTIVE_ENERGY_QIV,	
		
		
//		/*.......billing................*/
//		end_of_billing_data1,
//		end_of_billing_data2,
//		end_of_billing_data3,
		
																	
																	
} EEPROM_PROTOCOL_DATA_T;






typedef enum
{
	MAINDATA_READ,
	MAINDATA_WRITE,
} maindata_rw_t;


#define EEPROM_EM_DATA_ADDR 0x7580	// eeprom 协议起始地址 (30080)

#define EEPROM_EM_AREA_NUM 8  // 8个轮换区域
#define EM_DATA_LEN sizeof(em_data_t)       // 核心数据长度
#define AREA_LEN 64 * 3       // 每个区域总长度（含冗余）
#define CRC_LEN 2          // CRC校验码长度

// 每块数据块中存储的数据结构体
typedef struct {
    uint8_t data[EM_DATA_LEN];
    uint8_t crc[CRC_LEN];
} Em_Eeprom_Data_t;






/*****************************************************************************
** \brief	变量声明
*****************************************************************************/

/*****************************************************************************
** \brief	函数声明
*****************************************************************************/
uint8_t	DataLayer_operation(maindata_rw_t rw,DataLayer_operation_t operation);
uint8_t	DataLayer_top_read(DataLayer_operation_t operation,uint8_t * out_buf,uint32_t len);
uint8_t	DataLayer_bttm_write(DataLayer_operation_t operation,uint8_t * in_buf,uint32_t len);
uint8_t	DataLayer_bttm_read(DataLayer_operation_t operation,uint8_t * out_buf,uint32_t len);
uint8_t	DataLayer_top_write(DataLayer_operation_t operation,uint8_t * in_buf,uint32_t len);
uint8_t DataLayer_check_CheckCode(uint8_t *buf,uint32_t num);
uint8_t DataLayer_add_CheckCode(uint8_t *buf,uint32_t num);



void energy_data_protocol_data_response_use_global_var(float data);
void DataLayer_operation_use_param(maindata_rw_t rw, EEPROM_PROTOCOL_DATA_T protocol_data, void * data_ptr);

uint8_t rotate_read_em_data(uint8_t* read_data);
void 	rotate_write_em_data(uint8_t* new_data);
void  	save_emData(void);
void  	emData_init_fromEeprom(void);
void 	clear_eeprm_emData(void);

#endif


