#ifndef __SYSTICK_H
#define __SYSTICK_H
#include "v_stdio.h"
#define  crystal_frequency_0 CLK_GetHCLKFreq()  // 正常电主频频率
#define  crystal_frequency_1 CLK_GetHCLKFreq()  // 低功耗主频频率

#define systick_TicksNumb_0 crystal_frequency_0 / 1000 - 1    //滴答定时器计数溢出值
#define systick_TicksNumb_1 crystal_frequency_1 / 1000 - 1    //滴答定时器计数溢出值


/**********************************************************************/
#define		bit_1msOn								un8_DL_BitVar.bits.bit0
#define		bit_5msOn								un8_DL_BitVar.bits.bit1
#define		bit_10msOn								un8_DL_BitVar.bits.bit2
#define		bit_20msOn								un8_DL_BitVar.bits.bit3
#define		bit_50msOn								un8_DL_BitVar.bits.bit4


extern INT8UBIT	un8_DL_BitVar;
/**********************************************************************/
#define		MAX_TIMER_32_COUNT						25  			// 定时器列表最大值
#define		uw_Delay_lcd_1ms						uw_Delay1ms[1]	// lcd屏幕数据刷新时间
#define		uw_Delay_checkmater_1ms					uw_Delay1ms[2]	// 校表协议
#define 	uw_Delay_beep_1ms						uw_Delay1ms[3]	// 蜂鸣器响的时间
#define   	uw_Delay_page_1ms            			uw_Delay1ms[4]	// 轮显页面刷新时间
#define   	uw_Delay_uart_1ms						uw_Delay1ms[5]	// 串口重新初始化等待时间
#define 	uw_Delay_lcd_full_end_1ms				uw_Delay1ms[6] // 全显持续时间
#define 	uw_Delay_em_checksum_1ms				uw_Delay1ms[7] // 计量芯片检测checksum时间
#define   	time_update_storage_1ms                 uw_Delay1ms[8]	// 时间更新存储
#define   	uw_rtc_cal_1ms                          uw_Delay1ms[9]	// RTC温度补偿
#define   	uw_sleep_wait_1ms						uw_Delay1ms[10] // 允许睡眠的等待时间
#define   	uw_relay_recover_1ms					uw_Delay1ms[11] // 继电器恢复的等待时间
#define		uw_max_demand_1ms						uw_Delay1ms[12]	// 最大需量检测时间
#define		uw_energy_1ms							uw_Delay1ms[13]	// 能量保存时间
#define		uw_loadprofile_1ms						uw_Delay1ms[14]	// loadprofile 保存倒计时时间
#define		uw_token_result_1ms						uw_Delay1ms[15]	// Token解析页面显示时间
#define		uw_tamper_disp_1ms						uw_Delay1ms[16] // Tamper的页面错误码显示时间
#define 	uw_factory_change_flag_1ms				uw_Delay1ms[17]	// 切换场内外的计时
#define 	uw_change_hdlc_1ms						uw_Delay1ms[18]	// DLMS HDLC和47协议的切换
extern  uint32_t uw_Delay1ms[MAX_TIMER_32_COUNT];



/************************* 函数定义 ***********************/
void systick_time_handler(void);
void SysTick_IntService(void);
void systick_init(uint8_t num);
void delay_us_new(uint32_t us);
#endif
