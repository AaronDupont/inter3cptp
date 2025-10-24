#ifndef __LCD_H
#define __LCD_H
#include "v_stdio.h"
#include "key.h"
#include "datalayer.h"




#define LCD_BKFILL LCD_BKFILL_0    // 空白周期填充值
#define LCD_Drv LCD_DRV_600        // LCD 驱动电阻控制寄存器
#define LCD_FBMODE LCD_FBMODE_BUFA // LCD 帧缓存转换模式控制寄存器
#define LCD_FRQ LCD_FRQ_512H       // LCD 扫描频率
#define LCD_SWPR 0                 // 帧缓存器转换周期
#define LCD_Type LCD_TYPE_8COM     // LCD 模式控制寄存器


#define LCD_LP_Drv LCD_DRV_150        // LCD 驱动电阻控制寄存器

#define EM_SPECIAL	MainData.em_special
#define LCD_BL(var) GPIOBToF_WriteBit(GPIOB, GPIO_Pin_15, var); // 背光 IO-B15

#define LCD_UP_OPEN_FLAG lcd_status.bits.bit0	// lcd 显示上表盖开盖标记
#define LCD_TERMINAL_OPEN_FLAG lcd_status.bits.bit1	// lcd 显示终端表盖开盖标记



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
#define LCD_P25 lcd_icon.bits.bit24
#define LCD_P26 lcd_icon.bits.bit25
#define LCD_P27 lcd_icon.bits.bit26
#define LCD_P28 lcd_icon.bits.bit27
#define LCD_P29 lcd_icon.bits.bit28
#define LCD_P30 lcd_icon.bits.bit29
#define LCD_P31 lcd_icon.bits.bit30 
#define LCD_P32 lcd_icon.bits.bit31

#define LCD_P33 lcd_icon2.bits.bit0
#define LCD_P34 lcd_icon2.bits.bit1
#define LCD_P35 lcd_icon2.bits.bit2
#define LCD_P36 lcd_icon2.bits.bit3
#define LCD_P37 lcd_icon2.bits.bit4
#define LCD_P38 lcd_icon2.bits.bit5
#define LCD_P39 lcd_icon2.bits.bit6
#define LCD_P40 lcd_icon2.bits.bit7
#define LCD_P41 lcd_icon2.bits.bit8
#define LCD_P42 lcd_icon2.bits.bit9
#define LCD_P43 lcd_icon2.bits.bit10
#define LCD_P44 lcd_icon2.bits.bit11
#define LCD_P45 lcd_icon2.bits.bit12
#define LCD_P46 lcd_icon2.bits.bit13
#define LCD_P47 lcd_icon2.bits.bit14
#define LCD_P48 lcd_icon2.bits.bit15
#define LCD_P49 lcd_icon2.bits.bit16
#define LCD_P50 lcd_icon2.bits.bit17
#define LCD_P51 lcd_icon2.bits.bit18

#define LCD_CL1 lcd_icon2.bits.bit19





extern INT32UBIT lcd_icon;

//extern uint8_t lcd_num_up[8];
//extern uint8_t lcd_num_down[6];

extern uint8_t terminal_cover_flag; //execute清除标志位
extern uint8_t top_cover_flag; //execute清除标志位
extern uint8_t bypass_detection_flag;

extern INT32UBIT lcd_status;	// lcd 屏幕显示标记状态


void lcd_init(void);
void lcd_init_temp_wakeup(void);
void LCD_DISPLAY(void);
void LCD_backlight(void);
void LCD_special(void);
void LCD_IO_INIT(void);
void LCD_Clean(void);
void LCD_FULL(void);
void segment_select(void);
void Down_Character_Reload_up(const char *format, ...);
void Down_Character_TIME_Reload_up(const char *format, ...);
void Down_Character_Reload_down(const char *format, ...);
void Down_Character_Reload_uint(const char *format, ...);
void Down_kvArh_Reload_uint(const char *format, ...);
void screen_display_icon(void);
void screen_display_icon_init(void);
void clear_measure_para_show(uint8_t type);
void screen_display_lowpower_icon(uint8_t type);
void clear_show(void);

#endif
