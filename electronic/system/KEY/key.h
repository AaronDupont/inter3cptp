#ifndef __KEY_H
#define __KEY_H
#include "v_stdio.h"
#include "timer.h"


#define S50IC_GPIO    GPIOF 
#define S50IC_GPIO_DATINITTYPE    GPIO_F  
#define S50IC_PIN   GPIO_Pin_1
#define S50IC_PIN_NUM	1	
#define S50IC_CTL(var) 						GPIO_WriteBit(GPIO_F, 1, var) 




// 按键IO口宏定义
#define KEY1_PAGE_UP_PIN 				GPIO_Pin_2					// 按键1(切屏)  上键
														
#define COVER1_COMM_PIN 				GPIO_Pin_6					// 通讯板盖子
#define COVER2_UP_PIN 					GPIO_Pin_15					// 主盖
#define COVER3_DOWN_PIN 				GPIO_Pin_8					// 尾盖
			

// 关盖标记
#define KEY_UPCOVER_CLOSE_FLAG 			key_status.bits.bit1		// 上表盖 关盖标记
#define KEY_TERMINALCOVER_CLOSE_FLAG	key_status.bits.bit2		// 终端盖 关盖标记
#define KEY_COMMUNICATE_CLOSE_FLAG		key_status.bits.bit3		// 通讯盖 关盖标记
	
// 开盖标记
#define KEY_UPCOVER_OPEN_FLAG 			abuse_status.bits.bit0		// 上表盖 开盖标记
#define KEY_TERMINALCOVER_OPEN_FLAG 	abuse_status.bits.bit1		// 终端盖 开盖标记
#define KEY_COMMUNICATE_OPEN_FLAG		abuse_status.bits.bit2		// 通讯盖 开盖标记

// 按键状态获取
#define key_page_up_get 				GPIOA_ReadInputDataBit(GPIOA, KEY1_PAGE_UP_PIN)	  	// 上翻按钮
	
#define cover1_COMM_get 				GPIOA_ReadInputDataBit(GPIOA, COVER1_COMM_PIN) 		// 通讯板盖按钮
#define cover2_UP_get 					GPIOA_ReadInputDataBit(GPIOA, COVER2_UP_PIN)	   	// 表盖按钮
#define cover3_DOWN_get 				GPIOA_ReadInputDataBit(GPIOA, COVER3_DOWN_PIN) 		// 下盖按钮


extern uint32_t key_count;
extern INT32UBIT key_status;



void key_init(void);
void key_scan(void);
void uncap_scan(void);
void key_status_scan(void);
void handle_keystatus_clearance(void);
void event_clear(void);
void key_process(void);

#endif
