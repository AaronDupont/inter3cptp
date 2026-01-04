#ifndef __CHECKMATER_H
#define __CHECKMATER_H
#include "v_stdio.h"
#include "usart.h"
#include "debug.h"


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


// 校表中间数据
typedef struct
{
	float Vn; 				// 额定电压
	float Va_err; 			// A相电压误差值
	float Vb_err;			// B相电压误差值
	float Vc_err;			// C相电压误差值

	float In; 				// 额定电流
	float Ia_err; 			// A路电流误差值
	float Ib_err; 			// B路电流误差值
	float Ic_err;			// C相电流误差值
	float In_err;			// N相电流误差值
	
	float Pn; 				// 额定功率
	float Pa_err; 			// A路功率误差值
	float Pb_err; 			// B路功率误差值
	float Pc_err; 			// C路功率误差值

	float phc_erra; 		// A路角差误差值
	float phc_errb; 		// B路角差误差值
	float phc_errc;			// C路角差误差值
	
	float Pa_small_err; 	// A路小功率误差
	float Pb_small_err; 	// B路小功率误差
	float Pc_small_err;		// C路小功率误差	
} CHECK_MIDDLE_DATA_T;


typedef struct
{
	uint8_t len;
	uint8_t end;
	uint8_t buf[uart_recvbuf_max];
}dlt645_rx_t;	
extern dlt645_rx_t dlt645_rx;


/************ 函数申明 ************/
void single_checkmater_init(void);
void volt_correct(void);
void current_correct(void);
void power_correct(void);
void angle_correct(void);
void small_power_correct(void);
void N_phase_current_corrent(void);

void  checkmater_process(uint8_t data);
void adk_checkmater_init(void);
void adk_checkmater_1(void);
void adk_checkmater_2(void);
void adk_checkmater_3(void);
void adk_checkmater_response(uint8_t result);

void adk_readmaternum(void);
void meter_rx_clear(void);
void dlt645_rx_clear(void);
void  dtl645checkmeter_analysis(void);

void buffer_to_dtl645(void);




void event_reset(void);

uint8_t add8(uint8_t *buf,uint8_t start,uint8_t end);

#endif

