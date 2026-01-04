#ifndef  __COMMON_H
#define  __COMMON_H

#include "three_pha_em.h"
#include "lcd.h"





/***********计量模块***********/
// API结构体读数据宏定义
#define EM_Read_Module		Common_EM_Data.Read
// API结构体写数据宏定义
#define EM_Write_Module		Common_EM_Data.Write





extern Em_data_process_result_T Common_EM_Data;

uint8_t Common_EM_Read(void);
uint8_t Common_EM_Write(em_write_data_type_T TYPE);


/***********显示与交互模块***********/
extern LCD_Special_process_result_T Common_LCD_Data;
/* 外部API调用特殊图标显示结构体宏定义 */
#define UpSpecial_Flag		Common_LCD_Data.UpSpecial_Register_T.Special_T
#define DownSpecial_Flag	Common_LCD_Data.DownSpecial_Register_T.Special_T

void Common_LCD_Special(void);











#endif


