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
#include "ele62056_21.h"
#include "rtc.h"



#define EEPROM_STS_SAVE_DATA		MainData.sts_save_data
#define EEPROM_STS_TOKEN_DATA  		MainData.sts_token_data
#define EEPROM_STS_EVENT_DATA  		MainData.sts_event_data


/***** 不使用全局变量存储的eeprom数据地址 ****/
#define METER_POWER_OUTAGE_TIME_ADDR	  EEPROM_START_ADDR +	sizeof(MainData)   // 最新掉电时间
#define METER_POWER_OUTAGE_TIME_SIZE   	  6 * sizeof(int)



/************************** sts token的tid相关的存储 从末尾开始存储 *******************************/
// tid 个数 起始地址
#define TOKEN_TID_NUMS_ADDR				METER_POWER_OUTAGE_TIME_ADDR +	METER_POWER_OUTAGE_TIME_SIZE
#define TOKEN_TID_NUM_SIZE				sizeof(sts_soe_data)

// 给TID 1k空间
#define TOKEN_TID_ADDR  				TOKEN_TID_NUMS_ADDR + TOKEN_TID_NUM_SIZE
#define TOKEN_HIS_TID_BUFFER_SIZE		sizeof(int) * 256
#define TOKEN_TID_DATA_SIZE				sizeof(int)




//密钥类型
typedef enum
{
    DITK = 0,			//初始密钥
    DDTK = 1,			//默认密钥
    DUTK = 2,			//唯一密钥
    DCTK = 3			//公共密钥(TCT=0x01 Only)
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
	MeterkeyError,
	TokenError,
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
    int amount;				//充值数量
    char unit[10];

    AuthenticationResult_t AuthenticationResult;
    ValidationResult_t ValidationResult;
    TokenResult_t TokenResult;

} sts_token_t;
extern sts_token_t sts_token_data;



//常规存储参数结构体
typedef struct
{
    int min_tid;		//最小密钥过期时间
    uint8_t m_code;
    uint8_t KEN;
    uint8_t KRN;
    uint8_t KeyType;	//0:DITK,1:DDTK,2:DUTK,3:DCTK
    uint8_t TariffRate;	//费率
    char meter_key[18];
    char DRN[14];
    int MaxCredit;		//最大充值数量
    int SGC;
    uint16_t kct_timeout;//KCT超时时间
} sts_save_data_t;




#define SAVE_TID_MAX_CNT	256

typedef struct
{
    /*存储TID*/
    int Soe_TID;
    int write_index;
    uint8_t write_max_flag;
} sts_soe_t;
extern sts_soe_t sts_soe_data;





#define DECRYPT	0	//解密
#define ENCRYPT	1	//加密

#define KWH			0
#define CURRENCY	1


void str_hex (char *str, uint8_t *hex);
void decimal_to_hex(const char* decimal_str, char* hex);
unsigned char * substitution(unsigned char* raw_data, unsigned char * key, unsigned char action);
unsigned char * permutation(unsigned char* raw_data, unsigned char action);
unsigned char * key_rotation_right(unsigned char* meter_key);
void token_calc_crc(uint8_t *data, uint32_t datalen, uint16_t *crc);

unsigned char DecryptToken(char *token, char *key);
void sts_update_meter_key (void);
void sts_token_init (void);


void sts_token_save_soe_data (int tid);


void sts_write_index_read(void);
void sts_write_index_write(void);
void sts_soe_his_tid_read(uint8_t * receive_data);
void sts_soe_tid_write(int  tid_data);
void sts_his_tid_buffer_clear(uint8_t * zero_arr);


void handle_token_resolve_flag(void);


#endif
