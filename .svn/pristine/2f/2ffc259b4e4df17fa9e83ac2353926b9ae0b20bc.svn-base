#ifndef __CHECKMATER_H
#define __CHECKMATER_H
#include "v_stdio.h"
#include "usart.h"
#include "debug.h"

extern uint8_t three_phase_correct_flag;	
/*****************************************************************************
** \brief	电表协议组成数据
*****************************************************************************/
typedef struct
{
	uint8_t header1;//帧头
	
	uint8_t mater_num[6]; // 标号
	uint8_t header2;//帧头
	
	uint8_t control_code; // 功能长度

	uint8_t data_len; // 数据长度

	uint8_t data[31]; // 数据内容
	

	uint8_t add8_num; //校验码
	
	uint8_t end;//帧尾

} dlt645_data_t;

typedef struct
{
	uint8_t flag;
	uint8_t len;
  uint8_t buf[50];
} check_mater_t;


typedef struct
{
	uint8_t len;
	uint8_t end;
  uint8_t buf[uart_recvbuf_max];
}dlt645_rx_t;	
extern dlt645_rx_t dlt645_rx;
void  checkmater_process(uint8_t data);
void adk_checkmater_init(void);
void adk_checkmater_1(void);
void adk_checkmater_2(void);
void adk_checkmater_3(void);
void adk_checkmater_response(uint8_t result,uint8_t control_code);
void product_test_response(void);
void adk_readmaternum(void);
void meter_rx_clear(void);
void dlt645_rx_clear(void);
void  dtl645checkmeter_analysis(void);
void three_phase_volt_correct(void);
void three_phase_current_correct(void);
void three_phase_power_correct(void);	
void buffer_to_dtl645(void);
void three_phase_checkmater_init(void);
void three_phase_power_angle_correct(void); //三相功率角差校正	
void three_phase_power_small_correct(void);
void phased_current_correct(void);
void event_reset(void);
void clear_event_record(void);
uint8_t add8(uint8_t *buf,uint8_t start,uint8_t end);
uint8_t compareArrays(uint8_t arr1[], uint8_t arr2[], uint8_t size);
#endif

