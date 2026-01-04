#ifndef __METERTOOLS_H__
#define __METERTOOLS_H__
#include "v_stdio.h"
#include "my_dlms.h"

#define OTA_START  0x10
#define OTA_START_DATA {0x10 , 0x77 , 0x88 , 0x77 , 0x88 , 0x12 }
#define OTA_END  	 0x12

// 冒泡排序的字节大小
#define INT_BYTE_LEN					4
	


//=======================分页定义===========================

// 定义用于存储分页参数的结构体
typedef struct PageConfig {
   int dataSizePerItem;    // 每条数据的字节数
   int dataItemsPerPage;   // 每页包含的数据条数
   int maxTotalItems;      // 数组中总的数据条数上限（可根据实际情况决定是否使用，这里保留方便扩展功能）
} PageConfig;



typedef enum
{
	OTA_WAIT = 0,
	OTA_RECE

} OTA_PROCESS ;



/**************************** EXTERN ************************************/
extern INT32UBIT meter_status;
extern INT32UBIT alarm_status;
extern INT32UBIT abuse_status;


extern uint8_t maxdemand_year[4];
extern uint8_t maxdemand_month[2];
extern uint8_t maxdemand_day[2];
extern uint8_t maxdemand_hour[2];
extern uint8_t maxdemand_minute[2];
extern uint8_t maxdemand_sec[2];


int string_to_int(const char* str);
uint8_t ByteBCD2HEX(int ucBCD);
uint64_t hextobcd(uint32_t num);

void FCpyTMem1(char *des, const char *src, uint8_t len);
void FCpyTMem(uint8_t *des, const uint8_t *src, uint8_t len);
uint32_t bm_to_ym(uint32_t bm);
uint16_t do_CRC(uint8_t *str,uint8_t len);
uint8_t compareArrays(uint8_t arr1[], uint8_t arr2[], uint8_t size);
uint32_t trans_float_2_bm(float_t  float_data);
float_t em_error_compute(float_t value_n, float_t value);
float_t em_ratioerror_compute(float_t E, float_t em_check);
float_t em_ratioerror_compute_test(float_t E, float_t em_check); // 计算比差值


bool isZero(float num);

uint8_t  malloc_heap_data( uint8_t *  heap_buffer , uint8_t buffer_size);
void free_heap_data(uint8_t *  heap_buffer);


int get_days(int year, int month);
int get_previous_day(int year, int month, int day, int last_n, int *result_year, int *result_month, int *result_day);
uint32_t hex_to_bcd(unsigned int num);
int check_bit(unsigned char byte, int n);

void ota_enter(uint8_t data);
uint16_t Alog_CalcChksum(uint8_t *pucBuff, uint16_t usLen);
int32_t Compare_Max(int32_t TempA, int32_t TempB, int32_t TempC);
void float_transform_unround(float value, char* buff);
uint32_t DLMS_Convert_data(uint32_t value);
int countNonZeroHour(gxDayProfileAction arr[], int arrLen);
int compareByHour(const void *a, const void *b);
void hex_to_string(const unsigned char *hex_array, size_t hex_array_size, char *str);








// 定义日期时间结构体
typedef struct {
    uint16_t year;   // 年份
    uint8_t  month;  // 月份 (1-12)
    uint8_t  day;    // 日期 (1-31)
    uint8_t  hour;   // 小时 (0-23)
    uint8_t  minute; // 分钟 (0-59)
    uint8_t  second; // 秒 (0-59)
} DateTime;

void array_to_hexstr(const unsigned char *arr, int len, char *str);


void timestampToDateTime(uint32_t timestamp, DateTime *dt);
void RTC_Time_Increment_10min(	uint32_t init_year,
								uint32_t init_month,
								uint32_t init_date,
								uint32_t init_utc_hour,
								uint32_t init_minute,
								uint32_t init_second,
								uint32_t loop_count);


void RTC_Time_Set_Test(	uint32_t init_year,
								uint32_t init_month,
								uint32_t init_date,
								uint32_t init_utc_hour,
								uint32_t init_minute,
								uint32_t init_second);

#endif
