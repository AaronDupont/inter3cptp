#ifndef __MATRIXKEY_STS_02_H
#define __MATRIXKEY_STS_02_H

#include "v_stdio.h"
#include "timer.h"
#include "debug.h"

#define MATRIX_ROW_KEY1 GPIO_Pin_6
#define MATRIX_ROW_KEY2 GPIO_Pin_7
#define MATRIX_ROW_KEY3 GPIO_Pin_8
#define MATRIX_ROW_KEY4 GPIO_Pin_9

#define MATRIX_COL_KEY5 GPIO_Pin_8
#define MATRIX_COL_KEY6 GPIO_Pin_9
#define MATRIX_COL_KEY7 GPIO_Pin_11



#define MATRIX_BUTTON_PUSH_FLAG  				MatrixKey_wakeUp_bit32_flag.bits.bit0
#define MATRIX_LCD_TOKEN_CHANGE_FLAG  			MatrixKey_wakeUp_bit32_flag.bits.bit1   //token令牌变化标志
//#define MATRIX_TOKEN_COMMIT_FLAG 				MatrixKey_wakeUp_bit32_flag.bits.bit1



#define BEEP_TIME 10			//蜂鸣器延时时间,单位10ms
#define KEY_TIME 10000			//按键显示延时时间,单位1ms
#define SCAN_KEYLEN 20			//按键有效长度
#define K_TIME_DLY	3			//按键超时时间，超时清除按键内容	

//按键控制
typedef struct
{
    uint8_t dly;
    uint8_t lock;		// 1:键按下后锁住信号
    uint8_t value;	// 1:键按下信号
} S_Key;

//令牌键值采集
typedef struct
{
    uint8_t	 	buf[24];			//BCD码，只用了低位.buf[4]/buf[9]/buf[14]/buf[19]补'-',
    uint8_t  	len;				//令牌个数。包括'-’
    uint16_t 	k_disp_dly;			//令牌显示时间超过30s进入轮显，单位 s
    uint16_t  	k_timeout_dly;		// token超时清空时间，10s
    uint8_t  	len_x;				//有效令牌长度
    uint8_t  	enter;				// 输入标记
    uint8_t  	input_way;			//令牌输入方式。0x0a--645通信输入；0x0b--按键输入
} S_Token;

//EXTERN skey_type button;        //键值数据
extern  S_Key  button[12];            //对应12个按键
extern S_Token scan_token;     //采集令牌


extern INT32UBIT MatrixKey_wakeUp_bit32_flag;
void MatrixKey_Scan(void);
void Key_Bord_Init(void);
void Key_EXTI_Mode(void);
uint8_t MatrixKey_GetValue(void);
void handle_key_result(void);

extern void MatrixKey_button_release(void);


void change_lowlimit_credit_by_tag(void);
void PMU_IRQHandler(void);
uint16_t Get_KeyNum(uint16_t GPIO_Pin);





#endif
