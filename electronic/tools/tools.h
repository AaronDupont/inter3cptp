#ifndef __TOOLS_H__
#define __TOOLS_H__
#include "v_stdio.h"


extern uint8_t tm_year[4];
extern uint8_t tm_month[2];
extern uint8_t tm_day[2];
extern uint8_t tm_hour[2];
extern uint8_t tm_minute[2];
extern uint8_t tm_sec[2];


extern uint8_t maxdemand_year[4];
extern uint8_t maxdemand_month[2];
extern uint8_t maxdemand_day[2];
extern uint8_t maxdemand_hour[2];
extern uint8_t maxdemand_minute[2];
extern uint8_t maxdemand_sec[2];

extern uint8_t *heap_buffer;
extern uint8_t sts_token[21];
extern float_t charge_credit;







uint8_t countNonZeroElements(uint8_t arr[], uint16_t size, uint8_t stopValue);
uint16_t countNonZeroElements1(uint8_t arr[], uint16_t size, uint8_t stopValue);
void replaceElements(uint8_t array[], uint8_t size, uint8_t oldValue, uint8_t newValue);
uint64_t hextobcd(uint32_t num);
uint8_t ByteBCD2HEX(int ucBCD);
void FCpyTMem1(char *des, const char *src, uint8_t len);
void FCpyTMem(uint8_t *des, const uint8_t *src, uint8_t len);
char *float2str(float val, int precision, char *buf);
int32_t bm_to_ym(int32_t bm);
void transfer_time_2_str(void);
void max_demand_transfer_time(uint8_t year,uint8_t month,uint8_t day,uint8_t hour,uint8_t minute,uint8_t sec);
int float_equals(float a, float b, float epsilon);
bool isWithPercent(double value, double reference);
uint8_t  malloc_heap_data(uint8_t buffer_size);
void floatToBytes(float value, uint8_t *bytes);
void free_heap_data(void);
void hex_to_string(const unsigned char *hex_array, size_t hex_array_size, char *str);
void removeElementInArray(uint8_t arr[], int size, int index);

#endif
