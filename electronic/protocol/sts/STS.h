#ifndef __STS_H__
#define __STS_H__
#include "type_def.h"
#include "stdint.h"
#include "sts_token.h"


// 继电器状态宏定义
#define RELAY_STATE			MainData.em_special.relay_state
// Token长度 最后一位是/0
#define TOKEN_BUF_LEN 		21

/************************ tamper相关宏定义 *****************************/
// 从这里添加Tamper
#define FLAG_TAMPER_METER_COVER			0x01	// 上盖
#define FLAG_TAMPER_TERMINAL_COVER		0x02	// 下盖
#define FLAG_TAMPER_OVERVOLT			0x04	// 过压
#define FLAG_TAMPER_LOWVOLT				0x08	// 欠压

#define FLAG_TAMPER_OVERCURRENT			0x10	// 过流
#define FLAG_TAMPER_OVERPOWER			0X20	// 过载
#define FLAG_TAMPER_REVERSE				0x40	// 反向
#define FLAG_TAMPER_BYPASS				0x80	// 旁路

#define FLAG_TAMPER_NEUTRALERR			0x100	// 掉零线
#define FLAG_TAMPER_MISS_VOLT			0x200	// 缺相
#define FLAG_TAMPER_MAGNETIC			0x400	// 磁干扰
#define FLAG_TAMPER_HIGHTEMP			0x800	// 高温

#define FLAG_TAMPER_LOWTEMP				0x1000	// 低温
#define FLAG_TAMPER_PHASEERR			0x2000	// 相位连接错误
#define FLAG_TAMPER_ALARM				0x4000	// 告警

/*****************************************************************************
** \brief	结构体定义
*****************************************************************************/
//令牌键值采集
typedef struct 
{
	uint8_t	 	buf[30];			// BCD码，只用了低位.buf[4]/buf[9]/buf[14]/buf[19]补'-',
	uint8_t  	len;				// 令牌个数。包括'-’
	uint16_t 	k_disp_dly;			// 令牌显示时间超过30s进入轮显，单位 s
	uint16_t  	k_timeout_dly;		// token超时清空时间，10s
	uint8_t  	len_x;				// 有效令牌长度
	uint8_t  	enter;				// 输入标记
	uint8_t  	input_way;			// 令牌输入方式。0x0a--645通信输入；0x0b--按键输入
}S_Token;

// 充值余量相关结构体(充的是用电量)
typedef struct
{
	float	 current_credit;			// 当前信用余量(用电量)
	float	 total_credit;				// 累计充值的余额
	uint16_t credit_token_total_num;	// 充值余量 token总数量
}STS_credit_T;

// 充值金额相关结构体(充的是金额、货币)
typedef struct
{
	float current_currency;				// 当前充值金额
	float total_currency;				// 累计充值的金额
	uint16_t currency_token_total_num;	// 充值金额 token的总数量
}STS_currency_T;

// STS Tamper相关的配置参数
typedef struct
{
	uint32_t tamper_event;	// Tamper事件标志
	
	// 此处可以增加变量用于过压、欠压等判断阈值
	uint8_t Tamper_Config_reverse_mode;		// 反向电流Tamper检测
	float Tamper_Config_OverVolt;			// 过压
	float Tamper_Config_LowVolt;			// 欠压
	float Tamper_Config_OverPower;			// 过载
	float Tamper_Config_OverCurrent;		// 过流
	float Tamper_Config_Hightemp;			// 高温
	float Tamper_Config_Lowtemp;			// 低温
	
}STS_Tamper_Config_T;


// STS相关结构体
typedef struct
{
	Token_Process_TYPE_T	charge_type;	// 充值的类型
	sts_save_data_T 		sts_save_data;	// STS相关配置
	STS_credit_T			credit;			// 余量
	STS_currency_T			currency;		// 金额
	STS_Tamper_Config_T		Tamper_Config;	// Tamper相关的配置参数
	float 					lowlimit;		// 低信用阈值
	uint16_t				CRC;			// 校验和
}Meter_STS_Info_T;



// TID相关参数
typedef struct
{
	sts_soe_t TID_credit;				// 余量相关的TID索引
	sts_soe_t TID_currency;				// 金额相关的TID索引
	sts_soe_t TID_clean;				// 清除相关的TID索引
}Meter_STS_tid_Info_T;




/*****************************************************************************
** \brief	外部声明
*****************************************************************************/
extern Meter_STS_Info_T Meter_STS_Info;
extern Meter_STS_tid_Info_T Meter_STS_tid_Info;
extern uint8_t METER_TOKEN_CREDIT_AMOUNT_WAIT_SAVE_FLAG;
extern uint8_t METER_TOKEN_CLEAN_WAIT_PROCESS_FLAG;
extern uint8_t DLMS_Token[35];
extern S_Token scan_token;
extern uint8_t sts_token[21]; 	// 最新的token
/*****************************************************************************
** \brief	函数声明
*****************************************************************************/
void STS_prepaid_amount_storage(uint8_t Type);
void STS_clean_event_process(void);
void meter_sts_handle_work(void);
void meter_sts_config_init(sts_save_data_T* data);
void Meter_Tamper_Check_process(void);
void Meter_STS_Token_Result_Display(void);
void Meter_STS_Server_Init(void);
void Meter_STS_Tamper_Display(void);
#endif
