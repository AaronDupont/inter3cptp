#ifndef __MATRIXKEY_H
#define __MATRIXKEY_H

#include "v_stdio.h"
#include "timer.h"
#include "debug.h"


// 按键显示延时时间,单位1ms
#define KEY_TIME 10000		
// 按键有效长度
#define SCAN_KEYLEN 20			

#define MATRIX_BUTTON_PUSH_FLAG  				MatrixKey_wakeUp_bit32_flag.bits.bit0




extern INT32UBIT MatrixKey_wakeUp_bit32_flag;


void Key_Bord_Init(void);
void handle_key_result(void);
uint16_t Get_KeyNum(uint16_t GPIO_Pin);
void MatrixKey_button_release();



#endif
