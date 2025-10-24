#ifndef __SYSTICK_H
#define __SYSTICK_H
#include "v_stdio.h"
#define  crystal_frequency 26214400  //主频频率
#define systick_TicksNumb crystal_frequency/1000 - 1    //滴答定时器计数溢出值
#define  crystal_rch_frequency 819200 //低功耗RCH频率
#define systick_RCH_TicksNumb crystal_rch_frequency/1000 - 1    //滴答定时器计数溢出值


/**********************************************************************/
#define		bit_1msOn									un8_DL_BitVar.bits.bit0
#define		bit_5msOn									un8_DL_BitVar.bits.bit1
#define		bit_10msOn								un8_DL_BitVar.bits.bit2
#define		bit_20msOn								un8_DL_BitVar.bits.bit3
#define		bit_50msOn								un8_DL_BitVar.bits.bit4


extern INT8UBIT	un8_DL_BitVar;
/**********************************************************************/
#define		MAX_TIMER_32_COUNT			26  //定时器列表最大值
#define		uw_Delay_led_1ms						  					uw_Delay1ms[0]
#define		uw_Delay_lcd_1ms						  					uw_Delay1ms[1]
#define		uw_Delay_communicate_1ms		  					uw_Delay1ms[2]
#define		uw_Delay_checkmater_1ms									uw_Delay1ms[3]		//校表协议
#define		uw_Delay_adc_1ms						  					uw_Delay1ms[4]		//ADC检测
#define   uw_Delay_billing_1ms          					uw_Delay1ms[5]
#define   uw_Delay_Dlt645_1ms          						uw_Delay1ms[6]
#define   uw_Delay_relay_1ms          						uw_Delay1ms[7]
#define   uw_Delay_sleep_1ms          						uw_Delay1ms[8]
#define   uw_Delay_page_1ms            						uw_Delay1ms[9]
#define   uw_Delay_rtc_1ms            						uw_Delay1ms[10]
#define   uw_Delay_first_page_lcd_1ms            	uw_Delay1ms[11]	 	//进入轮显时间，=0 进入
#define   uw_Delay_screen_scroll_1ms              uw_Delay1ms[12]
#define   uw_Delay_em_pulse_1ms             			uw_Delay1ms[13]
#define   uw_Delay_tariff_setting_wait_1ms  			uw_Delay1ms[14]
#define   uw_Delay_max_demand_update_1ms  				uw_Delay1ms[15]
#define   uw_Delay_wait_06_ms											uw_Delay1ms[16]
#define 	uw_Delay_flash_data_storage_1ms  				uw_Delay1ms[17]
#define  	uw_Delay_Pha_1ms            						uw_Delay1ms[18]   //计量定时
#define		uw_Delay_full_disp_1ms									uw_Delay1ms[19]
#define   flash_storage_current_index_1ms  				uw_Delay1ms[20]
#define   max_demand_screen_data_obtain_1ms 			uw_Delay1ms[21]
#define   em_phase_1ms   													uw_Delay1ms[22]  //屏幕下标
#define   btn_cover_1ms                           uw_Delay1ms[23]  //上下盖按钮事件
#define   time_update_storage_1ms                 uw_Delay1ms[24]  //时间更新存储
#define   uw_rtc_cal_1ms                          uw_Delay1ms[25]  //RTC温度补偿




extern  uint32_t	 uw_Delay1ms[MAX_TIMER_32_COUNT];
//void systick_init(void);
void systick_init(uint8_t type);
#endif
