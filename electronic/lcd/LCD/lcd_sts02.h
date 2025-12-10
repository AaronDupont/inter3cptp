#ifndef __LCD_STS02_H
#define __LCD_STS02_H
#include "v_stdio.h"
#include "datalayer.h"

#define STS_LCD_BKFILL 		LCD_BKFILL_0    // 空白周期填充值
#define STS_LCD_Drv 		LCD_DRV_150        // LCD 驱动电阻控制寄存器
#define STS_LCD_FBMODE 		LCD_FBMODE_BUFA // LCD 帧缓存转换模式控制寄存器
#define STS_LCD_FRQ 		LCD_CTRL_FRQ_512HZ       // LCD 扫描频率
#define STS_LCD_SWPR 		0                 // 帧缓存器转换周期
#define STS_LCD_Type 		LCD_TYPE_6COM     // LCD 模式控制寄存器

//#define EM_SPECIAL	MainData.em_special

//#define L14_NULL 0x0000
//#define L14_A 0x0001
//#define L14_B 0x0002
//#define L14_C 0x0004
//#define L14_D 0x0008
//#define L14_E 0x0010
//#define L14_F 0x0020
//#define L14_G 0x0040
//#define L14_H 0x0080
//#define L14_I 0x0100
//#define L14_J 0x0200
//#define L14_K 0x0400
//#define L14_L 0x0800
//#define L14_M 0x1000
//#define L14_N 0x2000



// 屏幕特殊图标标记位

//#define STS_LCD_T1 STS_lcd_icon.bits.bit0	// 负载使用水平
//#define STS_LCD_T2 STS_lcd_icon.bits.bit1
//#define STS_LCD_T3 STS_lcd_icon.bits.bit2
//#define STS_LCD_T4 STS_lcd_icon.bits.bit3
//#define STS_LCD_T5 STS_lcd_icon.bits.bit4
//		   
//#define STS_LCD_S1 STS_lcd_icon.bits.bit5	// 能量反向
//#define STS_LCD_S2 STS_lcd_icon.bits.bit6	// 篡改标记
//#define STS_LCD_S3 STS_lcd_icon.bits.bit7	// k
//#define STS_LCD_S4 STS_lcd_icon.bits.bit8	// 继电器状态
//#define STS_LCD_S5 STS_lcd_icon.bits.bit9	// 
//#define STS_LCD_S6 STS_lcd_icon.bits.bit10
//#define STS_LCD_S7 STS_lcd_icon.bits.bit11
//#define STS_LCD_P6 STS_lcd_icon.bits.bit12
//#define STS_LCD_P5 STS_lcd_icon.bits.bit13
//#define STS_LCD_P4 STS_lcd_icon.bits.bit14
//#define STS_LCD_P3 STS_lcd_icon.bits.bit15
//#define STS_LCD_P2 STS_lcd_icon.bits.bit16
//#define STS_LCD_P1 STS_lcd_icon.bits.bit17		   
//#define STS_LCD_S8 STS_lcd_icon.bits.bit18
//#define STS_LCD_S9 STS_lcd_icon.bits.bit19
//extern INT32UBIT STS_lcd_icon;

#define STS_LCD_P1 				STS_lcd_icon.bits.bit0
#define STS_LCD_P2 				STS_lcd_icon.bits.bit1
#define STS_LCD_P3 				STS_lcd_icon.bits.bit2
#define STS_LCD_P4 				STS_lcd_icon.bits.bit3
#define STS_LCD_P5 				STS_lcd_icon.bits.bit4
#define STS_LCD_P6 				STS_lcd_icon.bits.bit5		// 反向电流图标
#define STS_LCD_P7 				STS_lcd_icon.bits.bit6		
#define STS_LCD_P8 				STS_lcd_icon.bits.bit7		// 终端盖开盖图标
#define STS_LCD_P9 				STS_lcd_icon.bits.bit8		// 上盖开盖图标
#define STS_LCD_P10 			STS_lcd_icon.bits.bit9		// 旁路图标
#define STS_LCD_P11 			STS_lcd_icon.bits.bit10		
#define STS_LCD_P12 			STS_lcd_icon.bits.bit11     // 按键图标
#define STS_LCD_P13 			STS_lcd_icon.bits.bit12		// 按键图标
#define STS_LCD_P14 			STS_lcd_icon.bits.bit13		
#define STS_LCD_P15 			STS_lcd_icon.bits.bit14		// 低电压图标
#define STS_LCD_P16 			STS_lcd_icon.bits.bit15		// 场内图标
#define STS_LCD_P17 			STS_lcd_icon.bits.bit16     // 通讯图标
#define STS_LCD_P18 			STS_lcd_icon.bits.bit17		
#define STS_LCD_P19 			STS_lcd_icon.bits.bit18     
#define STS_LCD_P20 			STS_lcd_icon.bits.bit19     
#define STS_LCD_P21 			STS_lcd_icon.bits.bit20     
#define STS_LCD_P22 			STS_lcd_icon.bits.bit21     
#define STS_LCD_P23 			STS_lcd_icon.bits.bit22     
#define STS_LCD_P24 			STS_lcd_icon.bits.bit23     
#define STS_LCD_1 				STS_lcd_icon.bits.bit24		// T1费率图标
#define STS_LCD_2 				STS_lcd_icon.bits.bit25		// T2费率图标
#define STS_LCD_3 				STS_lcd_icon.bits.bit26		// T3费率图标
#define STS_LCD_4 				STS_lcd_icon.bits.bit27		// T4费率图标
#define STS_LCD_CL1 			STS_lcd_icon.bits.bit28
#define STS_LCD_CL2 			STS_lcd_icon.bits.bit29
#define STS_LCD_CL3 			STS_lcd_icon.bits.bit30
extern INT32UBIT 				STS_lcd_icon;


//extern uint8_t terminal_cover_close_flag;
//extern uint8_t terminal_cover_open_flag;
//extern uint8_t top_cover_open_flag;
//extern uint8_t top_cover_close_flag;


extern uint8_t STS_lcd_num_up[8];
extern uint16_t STS_lcd_num_down[6];
extern INT16UBIT STS_meter_lcd_flag;
extern uint8_t load_service_level;
extern uint32_t STS_lcd_rotation_time; 


void STS_lcd_init(void);
void STS_LCD_DISPLAY(void);
void STS_LCD_TEST_FULL_DISP(uint8_t disp_flag);

void STS_LCD_IO_INIT(void);
void STS_LCD_Clean(void);
void STS_LCD_FULL(void);
void STS_segment_select(void);


void STS_Down_Character_Reload_up(const char *format, ...);
void STS_Down_Character_Reload_down(const char *format, ...);
void STS_Down_Character_Reload_uint(const char *format, ...);

void STS_lcd_clean_unit(void);
void STS_Down_2shortNum_Reload_down(int downNum);
void STS_LCD_special(void);
void STS_lcd_low_pow_init(void);
void STS_LCD_TEST_FLAG(uint8_t flag);




#endif


