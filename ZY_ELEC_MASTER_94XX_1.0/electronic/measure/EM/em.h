#ifndef __EM_H
#define __EM_H
#include "main.h"
#include "v_stdio.h"

#include "rtc.h"
#include "menu.h"
#include <ctype.h>
#define EM_CHECK	MainData.em_check
#define EM_VALUE	MainData.em_value
#define EM_DATA	  MainData.em_data
#define EM_MD	  MainData.energy_md
#define EM_ALL_ENERGY	  MainData.all_energy
//#define EM_VALUE_DISPLAY	MainData.em_value_display

extern uint8_t EM_VALUE_Ia_flag;
extern uint8_t EM_VALUE_Ia_oppsite_flag;

extern uint8_t bypass_flag;
extern uint8_t bypass_opposite_flag;

extern uint8_t setting_day_flag;

extern int real_hour;
extern int real_minute;
extern int real_rate1;
extern int real_rate2;
extern int real_rate3;
extern int real_rate4;
extern int calendar_setting_hour11;
extern int calendar_setting_minute11;
extern int calendar_setting_hour22;
extern int calendar_setting_minute22;
extern int calendar_setting_hour33;
extern int calendar_setting_minute33;
extern int calendar_setting_hour44;
extern int calendar_setting_minute44;

extern int Tariff;

extern uint8_t active_tarriff[1];


#define rated_voltage  220  //220V
/*****************   40A     ******叙利亚*****************/
#define start_current   0.017 
#define rated_current   5 
#define manganin_resistance   250   //锰铜阻值 250  微欧 
#define transformer_parameter  2    //互感器参数 2ma   
#define Pulse_constant   32  

#define threshold_value 		// 启动和潜动阈值电流


/*****************   60A     ********自研****************/
//#define start_current   0.01 
//#define rated_current   5 
//#define manganin_resistance   250   //锰铜阻值 250  微欧 
//#define transformer_parameter  2  //互感器参数 2ma   
//#define Pulse_constant   12  



/*****************   100A     **********自研**************/
//#define start_current   0.02 
//#define rated_current   10     
//#define manganin_resistance   250   //锰铜阻值 170微欧 
//#define transformer_parameter  4  //互感器参数 4ma   
//#define Pulse_constant   8         //脉冲常数（100的倍数）


 ////#define manganin_resistance   170   //锰铜阻值 170微欧 




typedef struct
{
	float_t intput_v;       	//到单片机电压                                
	float_t intput_Ia;   		//到单片机a路电流                  
	float_t intput_Ib;   		//到单片机b路电流
	uint32_t ratio_volt; 		//电压比例系数
	uint32_t ratio_IA;   		//a路电流比例系数
	uint32_t ratio_IB;   		//b路电流比例系数
	uint32_t ratio_PA;   		//a路功率比例系数
	uint32_t ratio_PB;   		//b路功率比例系数
	uint32_t Pulse_threshold;	//能量桶门限值
	uint32_t start_threshold;	//启动阈值
} em_config_t;
extern em_config_t em_config;


typedef struct
{
	int32_t volt_average;       		//表显电压                                
	int32_t am_average_A;       		//表显电流                   
	int32_t am_average_B;       		//表显电流 
	int32_t frequency;          		//表显频率 
	int32_t signed_active_power_a;		// 带符号的a路有功功率
	int32_t active_power_A;     		//表显a路有功功率 
	int32_t reactive_power_A;   		//表显a路无功功率  
	int32_t apparent_power_A;   		//表显a路视在功率 
	
	int32_t signed_active_power_b;	// 带符号的b路有功功率	
	int32_t active_power_B;     		//表显b路有功功率 
	int32_t reactive_power_B;   		//表显b路无功功率 
	int32_t apparent_power_B;   		//表显b路有功功率 
	uint32_t temp_EM_SYS_STS;   		//计量状态 
	uint32_t temp_EM_SYS_INTSTS;		//计量状态 
	float_t Pa_powerfactor;     		//表显a路视在功率 
	float_t Pb_powerfactor;     		//表显b路视在功率 
} em_register_t;




 
typedef struct
{
    uint32_t count1;//能量桶1                                  
    uint32_t count2;//能量桶2                     
    uint32_t count3;//能量桶3     
    uint32_t count4;//能量桶4  
    uint32_t count5;//能量桶5  	
    uint32_t count6;//能量桶6                    
  	uint32_t count7;//能量桶7                    
	uint32_t count8;//能量桶8   
} em_Pulse_t;

typedef struct
{
    uint32_t count1;//能量桶1                                   
    uint32_t count2;//能量桶2                     
    uint32_t count3;//能量桶3     
    uint32_t count4;//能量桶4  
    uint32_t count5;//能量桶5  	
    uint32_t count6;//能量桶6                    
  	uint32_t count7;//能量桶7                    
		uint32_t count8;//能量桶8   
} em_Pulse_history_t;


// 定义时间段结构体（判断费率该在哪个时间段）
typedef struct 
{
    uint8_t start_hour;		// 起始的小时
    uint8_t start_minute; 	// 起始的分钟
    uint8_t end_hour;		// 截至的小时
    uint8_t end_minute;		// 截至的分钟
    float rate;  			// 对应时间的费率
} TimeSegment;


typedef enum
{
	phase_data_read = 0,//读取寄存器
	phase_data_handle,//数据计算
	phase_tariff_check,//费率检查
	phase_tariff_setting,//费率设置
	phase_data_cumm,//计量结算
	phase_max_demand,//最大需量
	phase_alarm,//异常检测
	phase_save//数据存储
} phase_process_t;


void em_init(void);
void em_checkdata_init(void);
void em_checkdata_write(void);
void em_Set_checksum(void);
void em_Billing_Positive_MD(void);
void Cummulative_collect(void);
void bypass_detection(void);
void em_Set_checksum(void);

float_t em_error_compute(float_t value_n, float_t value);
float_t em_ratioerror_compute(float_t E, int32_t em_check); 

void em_process(void);
void emerr_check(void);
int calendar_setting(uint8_t * data, int length);
void Real_time_rate(int Tariff);
void single_phase_max_demad_handle(void);



#endif
