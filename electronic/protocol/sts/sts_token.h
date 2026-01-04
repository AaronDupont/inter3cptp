/*****************************************************************************************************
 **** @CompanyName  : Wuxi Zhongyi Smart Technology Co., Ltd.
 **** @FlieName     : sts_token.h
 **** @Description  : sts_token
 **** @Author       : YangAiXiang
 **** @Contact      : 18651577416
******************************************************************************************************/
#ifndef __STS_TOKEN_H
#define __STS_TOKEN_H

#include "v_stdio.h"

#define STS_save_data			Meter_STS_Info.sts_save_data
#define STS_credit_Info			Meter_STS_Info.credit
#define STS_currency_Info		Meter_STS_Info.currency

#define SOFTWARE_VERSION		"V1.0"
#define STS_log_print(...)		log_print(log_status.level,__VA_ARGS__)


#define DECRYPT	0	//解密
#define ENCRYPT	1	//加密

//充值类型：电能/货币
#define KWH			0
#define CURRENCY	1

//时间记录结构体
#define SAVE_TID_MAX_CNT	255

//密钥类型
typedef enum
{
    DITK = 0,
    DDTK,
    DUTK,
    DCTK,
} Key_Type_t;

//AuthenticationResult验证结果
typedef enum
{
    Authentic = 0,
    CRCError,
    MfrCodeError,
} AuthenticationResult_t;

//ValidationResult验证结果
typedef enum
{
    Valid = 0,
    OldError,
    UsedError,
    KeyExpiredError,
    DDTKError,
} ValidationResult_t;

//TokenResult验证结果
typedef enum
{
    Accept = 0,
    KCT1,
    KCT2,
    OverflowError,
    KeyTypeError,
    FormatError,
    RangeError,
    FunctionError,
} TokenResult_t;

//数据结构体
typedef struct
{
    float currency;			//货币充值类型
    int amount;				//充值数量
    char unit[32];


    AuthenticationResult_t AuthenticationResult;
    ValidationResult_t ValidationResult;
    TokenResult_t TokenResult;
} sts_token_t;
extern sts_token_t sts_token_data;

//常规存储参数结构体
typedef struct
{
    int min_tid;		//最下密钥过期时间
    uint8_t m_code;
    uint8_t KEN;
    uint8_t KRN;
    uint8_t KeyType;	//0:DITK,1:DDTK,2:DUTK,3:DCTK
    uint8_t TariffRate;	//费率
    char meter_key[18];
    char DRN[14];
    int MaxCredit;
    int SGC;
    uint16_t kct_timeout;//KCT超市时间
    uint32_t MaximumPowerLimit;
} sts_save_data_T;



typedef struct
{
    int Soe_TID;
    uint16_t write_index;
    uint8_t write_max_flag;
	int min_tid;				// 最小TID值
} sts_soe_t;
extern sts_soe_t sts_soe_data;


// TID的枚举类型
typedef enum
{
	PROCESS_NULL = 0,
	PROCESS_CREDIT,			// 余量
	PROCESS_CURRENCY,		// 金额
	PROCESS_CLEAN,			// 清除事件
}Token_Process_TYPE_T;




void str_hex (char *str, uint8_t *hex);
void decimal_to_hex(const char* decimal_str, char* hex);
uint8_t * substitution(uint8_t* raw_data, uint8_t * key, uint8_t action);
uint8_t * permutation(uint8_t* raw_data, uint8_t action);
uint8_t * key_rotation_right(uint8_t* meter_key);

uint8_t sts_token_cal_crc (uint8_t * data, uint8_t class);
uint8_t sts_token_cal_crc_c (uint8_t * data, uint8_t class);

uint8_t DecryptToken(char *token, char *key);
void sts_update_meter_key (void);

void sts_token_save_soe_data(Token_Process_TYPE_T type, int tid);

void sts_his_tid_buffer_clean(void);
void sts_token_init (void);

#endif
