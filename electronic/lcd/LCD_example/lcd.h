#ifndef __LCD_H
#define __LCD_H
#include "v_stdio.h"

#define LCD_BKFILL LCD_BKFILL_0    // 空白周期填充值
#define LCD_Drv LCD_DRV_300        // LCD 驱动电阻控制寄存器
#define LCD_FBMODE LCD_FBMODE_BUFA // LCD 帧缓存转换模式控制寄存器
#define LCD_FRQ LCD_FRQ_512H       // LCD 扫描频率
#define LCD_SWPR 0                 // 帧缓存器转换周期
#define LCD_Type LCD_TYPE_6COM     // LCD 模式控制寄存器




#define LCD_BL(var) GPIOBToF_WriteBit(GPIOE, GPIO_Pin_9, var); // 背光 IO-E9

#define LCD_P1 lcd_icon.bits.bit0
#define LCD_P2 lcd_icon.bits.bit1
#define LCD_P3 lcd_icon.bits.bit2
#define LCD_P4 lcd_icon.bits.bit3
#define LCD_P5 lcd_icon.bits.bit4
#define LCD_P6 lcd_icon.bits.bit5
#define LCD_P7 lcd_icon.bits.bit6
#define LCD_P8 lcd_icon.bits.bit7
#define LCD_P9 lcd_icon.bits.bit8
#define LCD_P10 lcd_icon.bits.bit9
#define LCD_P11 lcd_icon.bits.bit10
#define LCD_P12 lcd_icon.bits.bit11
#define LCD_P13 lcd_icon.bits.bit12
#define LCD_P14 lcd_icon.bits.bit13
#define LCD_P15 lcd_icon.bits.bit14
#define LCD_P16 lcd_icon.bits.bit15
#define LCD_P17 lcd_icon.bits.bit16
#define LCD_P18 lcd_icon.bits.bit17
#define LCD_P19 lcd_icon.bits.bit18
#define LCD_P20 lcd_icon.bits.bit19
#define LCD_P21 lcd_icon.bits.bit20
#define LCD_P22 lcd_icon.bits.bit21
#define LCD_P23 lcd_icon.bits.bit22
#define LCD_P24 lcd_icon.bits.bit23
#define LCD_1 lcd_icon.bits.bit24
#define LCD_2 lcd_icon.bits.bit25
#define LCD_3 lcd_icon.bits.bit26
#define LCD_4 lcd_icon.bits.bit27
#define LCD_CL1 lcd_icon.bits.bit28
#define LCD_CL2 lcd_icon.bits.bit29
#define LCD_CL3 lcd_icon.bits.bit30
extern INT32UBIT lcd_icon;

//extern uint8_t lcd_num_up[8];
//extern uint8_t lcd_num_down[6];


void lcd_init(void);
void LCD_DISPLAY(void);
void LCD_IO_INIT(void);
void LCD_Clean(void);
void LCD_FULL(void);
void segment_select(void);
void Down_Character_Reload_up(const char *format, ...);
void Down_Character_Reload_down(const char *format, ...);
void Down_Character_Reload_uint(const char *format, ...);
#endif
