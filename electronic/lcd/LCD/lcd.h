#ifndef __LCD_H
#define __LCD_H
#include "v_stdio.h"
#include "key.h"
#include "datalayer.h"

#define LCD_BL_GPIO_PIN		GPIO_Pin_13
#define LCD_BL_GPIO 		GPIOB
#define LCD_BL_PIN_NUM		13

#define LCD_BL(var) 		GPIO_WriteBit(GPIO_B, LCD_BL_PIN_NUM, var); // 背光 PB13


#define LCD_BKFILL 		LCD_BKFILL_0    			// 空白周期填充值
#define LCD_Drv 		LCD_DRV_300        			// LCD 驱动电阻控制寄存器
#define LCD_FBMODE 		LCD_FBMODE_BUFA 			// LCD 帧缓存转换模式控制寄存器
#define LCD_FRQ 		LCD_FRQ_512H       			// LCD 扫描频率
#define LCD_SWPR 		0                 			// 帧缓存器转换周期
#define LCD_COM_Type 	LCD_TYPE_8COM				// LCD 模式控制寄存器

#define LCD_LP_Drv 		LCD_DRV_600       	 		// LCD 驱动电阻控制寄存器



#define EM_SPECIAL	MainData.em_special
#define LCD_UP_OPEN_FLAG lcd_status.bits.bit0	// lcd 显示上表盖开盖标记
#define LCD_TERMINAL_OPEN_FLAG lcd_status.bits.bit1	// lcd 显示终端表盖开盖标记


/* 外部API调用特殊图标显示结构体宏定义 */
#define UpSpecial_Flag		Common_LCD_Data.UpSpecial_Register_T.Special_T
#define DownSpecial_Flag	Common_LCD_Data.DownSpecial_Register_T.Special_T



// 象限图标
#define LCD_P1		lcd_icon.bits.bit0		// 坐标
#define LCD_P2      lcd_icon.bits.bit1		// 第二象限
#define LCD_P3		lcd_icon.bits.bit2		// 第一象限
#define LCD_P4      lcd_icon.bits.bit3		// 第三象限
#define LCD_P5		lcd_icon.bits.bit4		// 第四象限
// 时钟图标
#define LCD_P6      lcd_icon.bits.bit5
// 通讯图标
#define LCD_P7		lcd_icon.bits.bit6
// 上排小数点
#define LCD_P8		lcd_icon.bits.bit7		
#define LCD_P9		lcd_icon.bits.bit8	
#define LCD_P10		lcd_icon.bits.bit9		
#define LCD_P11		lcd_icon.bits.bit10
// 电池图标
#define LCD_P12		lcd_icon.bits.bit11		
// 功率因数图标
#define LCD_P13		lcd_icon.bits.bit12		
// 单位图标
#define LCD_P14		lcd_icon.bits.bit13		// M
#define LCD_P15		lcd_icon.bits.bit14		// K
#define LCD_P16		lcd_icon.bits.bit15		// 左边V
#define LCD_P17		lcd_icon.bits.bit16		// W中间
#define LCD_P18		lcd_icon.bits.bit17		// A左边
#define LCD_P19		lcd_icon.bits.bit18		// A右边
#define LCD_P20		lcd_icon.bits.bit19		// h左边
#define LCD_P21		lcd_icon.bits.bit20		// h右边
#define LCD_P22		lcd_icon.bits.bit21		// H左边
#define LCD_P23		lcd_icon.bits.bit22		// H右边
#define LCD_P24		lcd_icon.bits.bit23		// Z
// 相位图标
#define LCD_P25		lcd_icon.bits.bit24		// L1
#define LCD_P26		lcd_icon.bits.bit25		// L2
#define LCD_P27		lcd_icon.bits.bit26		// L3
// 电流图标
#define LCD_P28		lcd_icon.bits.bit27		// L1
#define LCD_P29		lcd_icon.bits.bit28		// L2	
#define LCD_P30		lcd_icon.bits.bit29		// L3
// 电流方向图标
#define LCD_P31		lcd_icon.bits.bit30		// L1 左箭头
#define LCD_P32		lcd_icon.bits.bit31		// L1 横杠
#define LCD_P33		lcd_icon1.bits.bit1		// L1 右箭头
#define LCD_P34		lcd_icon1.bits.bit2		// L2 左箭头
#define LCD_P35		lcd_icon1.bits.bit3	    // L2 横杠
#define LCD_P36		lcd_icon1.bits.bit4		// L2 右箭头
#define LCD_P37		lcd_icon1.bits.bit5		// L3 左箭头
#define LCD_P38		lcd_icon1.bits.bit6	    // L3 横杠
#define LCD_P39		lcd_icon1.bits.bit7	    // L3 右箭头
// 场内外图标
#define LCD_P40		lcd_icon1.bits.bit8
// 费率图标
#define LCD_P41		lcd_icon1.bits.bit9
// 编辑模式图标
#define LCD_P42		lcd_icon1.bits.bit10
// 继电器状态图标
#define LCD_P43		lcd_icon1.bits.bit11	
#define LCD_P44		lcd_icon1.bits.bit12
// 欠费图标
#define LCD_P45		lcd_icon1.bits.bit13
// 开盖图标
#define LCD_P46		lcd_icon1.bits.bit14
#define LCD_P47		lcd_icon1.bits.bit15
// 下排小数点
#define LCD_P48		lcd_icon1.bits.bit16	
#define LCD_P49		lcd_icon1.bits.bit17	
#define LCD_P50		lcd_icon1.bits.bit18	
#define LCD_P51		lcd_icon1.bits.bit19
// 旁路图标
#define LCD_P52		lcd_icon1.bits.bit20	
// 暂定
#define LCD_P53		lcd_icon1.bits.bit21	
// 反向电流图标
#define LCD_P54		lcd_icon1.bits.bit22	
// 信号值图标
#define LCD_P55		lcd_icon1.bits.bit23	
#define LCD_P56		lcd_icon1.bits.bit24	
#define LCD_P57		lcd_icon1.bits.bit25	
#define LCD_P58		lcd_icon1.bits.bit26	
// 下排冒号
#define LCD_mh1		lcd_icon1.bits.bit27	// 第一个
#define LCD_mh2		lcd_icon1.bits.bit28	// 第二个


/* 外部API调用特殊图标显示结构体 */
typedef struct
{
	// 上排特殊图标联合体
	union
	{
		uint8_t upspecial;
		struct
		{
			uint8_t Special_E_Q_I : 1;
			uint8_t Special_E_Q_II : 1;
			uint8_t Special_E_Q_III : 1;
			uint8_t Special_E_Q_IV : 1;
			uint8_t Special_clock : 1;
			uint8_t Special_communicate : 1;
			uint8_t Special_battery : 1;
			uint8_t Special_cos : 1;
		}Special_T;
	}UpSpecial_Register_T;

	// 下排特殊图标联合体
	union
	{
		uint32_t downspecial;
		struct
		{
			uint32_t Special_L1 : 1;
			uint32_t Special_L2 : 1;
			uint32_t Special_L3 : 1;
			uint32_t Special_I1 : 1;
			
			uint32_t Special_I1_reverse : 1;
			uint32_t Special_I1_transverse : 1;
			uint32_t Special_I1_forward : 1;
			uint32_t Special_I2 : 1;
			
			uint32_t Special_I2_reverse : 1;
			uint32_t Special_I2_transverse : 1;
			uint32_t Special_I2_forward : 1;
			uint32_t Special_I3 : 1;
			
			uint32_t Special_I3_reverse : 1;
			uint32_t Special_I3_transverse : 1;
			uint32_t Special_I3_forward : 1;
			uint32_t Special_changnei : 1;
			
			uint32_t Special_alt : 1;
			uint32_t Special_relay_up : 1;
			uint32_t Special_relay_down : 1;
			uint32_t Special_balance : 1;
			
			uint32_t Special_cover_1 : 1;
			uint32_t Special_cover_2 : 1;
			uint32_t Special_bypass : 1;
			uint32_t Special_alarm : 1;
			
			uint32_t Special_reverse_flag : 1;
			uint32_t Special_signal : 1;
			uint32_t Special_signal_1 : 1;
			uint32_t Special_signal_2 : 1;
			uint32_t Special_signal_3 : 1;			
		}Special_T;
	}DownSpecial_Register_T;
}LCD_Special_process_result_T;






extern INT32UBIT lcd_icon;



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
void Down_Character_Reload_down(const char *format, ...);
void Down_Character_Reload_uint(const char *format, ...);


void lcd_event_proc(void);
void Lcd_bat_icon_flash(void);
void Down_2shortNum_Reload_up(int upNum);
void LCD_Clean_unit();

#endif
