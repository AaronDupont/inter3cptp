#ifndef _INCLUDE_H_
#define _INCLUDE_H_

#include "v_stdio.h"

#define METER_CONSTANT_METER 1200
#define METER_MAX_VOLT 230
#define METER_MAX_CURRENT 80
#define MRTER_HARDWARE_VERSION "V1.0.0"
#define MRTER_SOFTWARE_VERSION "V1.0.0"

#define CUSTOMER_ID	"zysmart"



/***************  lcd显示错误码定义 ***************/
#define IN_ERR_FLASH 		0    	// flash错误
#define IN_ERR_RAM 			1       // ram错误
#define IN_ERR_CLK_LOSS 	2 		// 时钟丢失
#define IN_ERR_BAT_LOW 		3  		// 电池低电压
#define IN_ERR_MCU 			4       // 内部错误
#define IN_ERR_ADC 			5       // adc错误
#define IN_ERR_SUPERCAP 	6 		// 超级电容错误
#define IN_ERR_RELAY 		7    	// 继电器错误

/********** 篡改码定义****************/
#define TEMPER_CODE_METER_COVER_OPEN  					1<<0   // 表盖开
#define TEMPER_CODE_TERMINAL_OPEN_UNDER_VOLT   			1<<1   // 带电, 终端盖开
#define TEMPER_CODE_TERMINAL_OPEN_WITHOUT_VOLT 			1<<2 	//  不带电, 终端盖开
#define TEMPER_CODE_REVERSE_PHASE 						1<<3 	// 反向电流
#define TEMPER_CODE_MAGNETIC_INDUCTION 				 	1<<4  	// 电磁感应
#define TEMPER_CODE_INSCEK 								1<<5   // 安装检测
#define TEMPER_CODE_GNDCEK 								1<<6   // 接地检测
#define TEMPER_CODE_NBTL_M6 							1<<7   // 零线电流大于火线超过2A, 连续大于6小时

extern volatile uint16_t gui_system_Event; 		// 系统事件变量
#define FLAG_ET_POWERDOWN  		0x0001          // 下电事件
#define FLAG_ET_POWERUP    		0x0002          // 上电事件
#define FLAG_ET_IAP_JUMP		0x0004			// IAP程序跳转
#define FLAG_ET_READRMS 	 	0x0080			// 读取电量
#define FLAG_ET_CHECKSUM	 	0x0100			// 计量检测checksum
#define FLAG_ET_LP_RTCCAL	 	0x0200			// 低功耗rtc校时事件




extern volatile uint16_t gui_timer_Event;  		//	定时处理的事件变量
#define FLAG_ETTIM_SEC1S 				0x01    // 单秒到达
#define FLAG_ETTIM_SAVERTCTIME  		0x02    // 保存电表时间 1小时
#define FLAG_ETTIM_HIS_DATA_SAVE 		0x04	// 每月1号10点, 历史数据保存
#define FLAG_ETTIM_MD_DATA_SAVE 		0x08	// 最大需量的数据存储e2
#define FLAG_ETTIM_ENERGY_DATA_SAVE 	0x10	// 最大需量的数据存储e2
#define FLAG_ETTIM_LOADPROFILE 			0x20	// loadprofile 曲线存储



extern volatile uint16_t gui_op_Event; 			// 涉及到相关操作的事件变量
#define FLAG_OP_CHECK_METER 		0x01       	// 校表操作标记
#define FLAG_OP_EM_INIT     		0x02      	// 计量初始化标记
#define	FLAG_OP_OVERLOAD_TRIP 		0x04		// 连续过载45s跳闸
#define FLAG_OP_AT_FLAG				0x08		// AT指令操作标记


extern volatile uint16_t gui_delay_handle_Event; 	// 需要延迟时间处理的时间
#define FLAG_DELAY_UART_REINIT 		0x01            // 串口重新初始化标记
#define FLAG_DELAY_BEEP_Buzzer 		0x02            // 蜂鸣器响事件
#define FLAG_DELAY_RELAY_ON		 	0x04			// 继电器延迟打开

extern volatile uint16_t gui_key_Event; // 按键相关事件变量
#define FLAG_UPKEY_DOWN_BIT    		0x01
#define FLAG_UPKEY_DOWN_3S_BIT 		0x02


extern volatile uint32_t gui_lcd_Event; 	// 屏幕显示相关事件
#define FLAG_LCD_FULL_DISP_BIT    	0x01	// lcd全显事件标记
#define FLAG_LCD_PAGE_DISP_BIT    	0x02	// 轮显页面刷新标记
#define FLAG_LCD_FIRST_DISP			0x04	// 第一次上电LCD显示标记
#define FLAG_LCD_TOKEN_CHANGE_DISP	0x18	// Token令牌发生变化的标记



extern volatile uint32_t gui_err_Event; 	// 故障处理事件
#define FLAG_ERR_FLASH		0x01 			// flash错误/损坏
#define FLAG_ERR_RAM		0x02 			// RAM错误/损坏
#define FLAG_ERR_RTC_LOSS	0x04 			// rtc时钟丢失
#define FLAG_ERR_BATLOW		0x08  			// 电池掉电事件
#define FLAG_ERR_MCU		0x10			// mcu异常
#define FLAG_ERR_ADC		0x20 			// adc采样故障
#define FLAG_ERR_SUPERCAP	0x40  			// 超级电容故障
#define FLAG_ERR_RELAY		0x80 			// 继电器无法打开



extern volatile uint32_t gui_abuse_Event; 			// 篡改事件
#define FLAG_ABUSE_MCOVER_OPEN				0x01 	// 打开表盖
#define FLAG_ABUSE_TCOVER_OPEN_UNDER_VOLT  	0x02	// 带电表开尾盖	
#define FLAG_ABUSE_TCOVER_OPEN_NO_VOLT		0x04 	// 掉电开尾盖
#define FLAG_ABUSE_REVERSE_POWER    		0x08  	// 反向功率
#define FLAG_ABUSE_MAGNETIC					0x10	// 磁感应
#define FLAG_ABUSE_INSCEK					0x20 	// 零线 > 火线 电流, 最大电流>=300ma, 60s内,电流差超过10%
#define FLAG_ABUSE_GNDCEK					0x40  	// 零线 > 火箭, 反向, 最大电流超过300ma, 60s内相差超过10%
#define FLAG_ABUSE_NBTL_M6					0x80 	// 零线大于火线2A, 超过6小时


extern volatile uint32_t gui_data_save_Event;					// 存储数据事件
#define FLAG_DATA_SAVE_PREPAY							0x01	// 预付费充值事件



extern volatile uint32_t gui_write_ee_flash_Event; 		// 持久化数据存储事件
#define FLAG_WRITE_EE_POWER_DOWN_EVENT			0x00000001	// 存储掉电事件
#define FLAG_WRITE_EE_POWER_UP_EVENT 			0x00000002	// 存储上电事件
#define FLAG_WRITE_EE_RTC_LOSS_EVENT			0x00000004	// 时钟丢失
#define FLAG_WRITE_EE_MCOVER_OPEN_EVENT			0x00000008	// 表上盖开盖事件
												  
#define FLAG_WRITE_EE_MCOVER_CLOSE_EVENT		0x00000010	// 表上盖关盖事件
#define FLAG_WRITE_EE_TCOVER_OPEN_EVENT			0x00000020	// 表下盖开盖事件
#define FLAG_WRITE_EE_TCOVER_CLOSE_EVENT		0x00000040	// 表下盖关盖事件
#define FLAG_WRITE_EE_COMMCOVER_OPEN_EVENT		0x00000080	// 通讯模块盖开盖事件
												  
#define FLAG_WRITE_EE_COMMCOVER_CLOSE_EVENT		0x00000100	// 通讯模块盖关盖事件
#define FLAG_WRITE_EE_REVERSE_POWER_EVENT		0x00000200	// 反向功率事件
#define FLAG_WRITE_EE_MAGNETIC_EVENT			0x00000400	// 磁检测事件
#define FLAG_WRITE_EE_BATLOW_EVENT				0x00000800	// 电池欠压事件
												  
#define FLAG_WRITE_EE_RTCTIMEUPDATE_EVENT 		0x00001000	// 存储时间修改事件
#define FLAG_WRITE_EE_IC_READ_EVENT				0x00002000	// IC卡Token充值事件
#define FLAG_WRITE_EE_OVERPOWER_EVENT			0x00004000	// 过载事件
#define FLAG_WRITE_EE_OVERCURRENT_EVENT			0x00008000	// 过流事件
												  
#define FLAG_WRITE_EE_OVERVOLT_EVENT			0x00010000	// 过压事件
#define FLAG_WRITE_EE_LOWVOLT_EVENT				0x00020000	// 欠压事件
#define FLAG_WRITE_EE_REVERSE_EVENT				0x00040000	// 反向电流事件
#define FLAG_WRITE_EE_MISSPHASE_EVENT			0x00080000	// 缺相事件
												  
#define FLAG_WRITE_EE_ERRPHASE_EVENT			0x00100000	// 错误相位连接事件
#define FLAG_WRITE_EE_HIGHTEMP_EVENT		    0x00200000	// 高温事件
#define FLAG_WRITE_EE_LOWTEMP_EVENT			    0x00400000	// 低温事件
#define FLAG_WRITE_EE_NEUTRALERR_EVENT		    0x00800000	// 掉零线事件

#define FLAG_WRITE_EE_BYPASS_EVENT				0x01000000	// 旁路









#define FLAG_ABUSE_NUM_ADD_SAVE   	0x01000000 // 篡改事件数量累加保存



#define KEY_LONGPRESS_1S_NUM 		100
#define KEY_LONGPRESS_2S_NUM 		200
#define KEY_LONGPRESS_3S_NUM 		300
#define KEY_LONGPRESS_5S_NUM 		500
#define KEY_LONGPRESS_MAX_NUM 		1000



/* DEFINES --------------------------------------------------------------------*/
extern INT32UBIT meter_status;
#define METER_SLEEP_STATUS 						meter_status.bits.bit0      // 睡眠状态标记
#define METER_TEMP_WAKE_UP_FLAG 				meter_status.bits.bit1      // 电表处于临时唤醒状态
#define METER_IIC_INIT_FLAG 					meter_status.bits.bit2      // EPPROM初始化状态
#define METER_COMMUNICATION_FLAG 				meter_status.bits.bit3      // 通讯状态标记
#define METER_OVERLOAD_FLAG 					meter_status.bits.bit4		// 电表过载状态
#define METER_OVERLOAD_MORE_5X_FLAG 			meter_status.bits.bit5		// 连续过载超过5次
#define METER_EM_NORMAL_FLAG 					meter_status.bits.bit6		// 计量状态正常标记
#define METER_RELAY_OFF_BY_TAMPER_OTHER			meter_status.bits.bit7 		// 因为篡改事件导致的关阀
#define METER_RELAY_OFF_BY_TAMPER_TERMINAL		meter_status.bits.bit8 		// 因为尾盖开盖篡改事件导致的关阀
#define METER_BAT_INIT_FLAG						meter_status.bits.bit9		// 电池上电标记
#define METER_DLMS_SET_TIME_FLAG 				meter_status.bits.bit10		// dlms协议设置时间标记
#define METER_DLMS_SET_TIMEZONE_FLAG 			meter_status.bits.bit11		// dlms协议设置时区标记
#define METER_MAGNETIC_EVENT_WRITE_FLAG  		meter_status.bits.bit12		// 磁场事件写入标记
#define METER_PROGRAMMING_FLAG					meter_status.bits.bit13		// ALT编程模式状态
#define METER_RUNNING_STATUS					meter_status.bits.bit14		// 电表上电模式(220v还是电池)	(1:电池上电		0:220v上电)
#define METER_INIT_STATUS						meter_status.bits.bit15		// 电表是否是完全重新上电的状态
#define METER_FACTORY_MODE_CHANGE_FLAG			meter_status.bits.bit16		// 场内外的切换标志
#define METER_DLMS_SERVER_INIT_SUC_FLAG			meter_status.bits.bit17		// DLMS HDLC和47协议的切换标志


// ALARM标记
#define ALARM_FLASH_MEMEROY_ERR_FLAG    		alarm_status.bits.bit0		// 闪存存储器损坏标记
#define ALARM_RAM_ERR_FLAG 						alarm_status.bits.bit1		// RAM错误标记
#define ALARM_CLK_LOSS_FLAG 					alarm_status.bits.bit2		// 时钟丢失标记
#define ALARM_BATLOW_FLAG 						alarm_status.bits.bit3		// 电池欠压状态
#define ALARM_MCU_ERROR_FLAG 					alarm_status.bits.bit4		// mcu错误
#define ALARM_ADC_ERR_FLAG 						alarm_status.bits.bit5		// ADC错误
#define ALARM_SUPCAP_ERR_FLAG 					alarm_status.bits.bit6		// 超级电容松动
#define ALARM_RELAY_ERR_FLAG  					alarm_status.bits.bit7		// 继电器开关错误


extern INT32UBIT lcd_status;
#define METER_LCD_FULL_FLAG 					lcd_status.bits.bit0 		// 电表全显状态标记

#endif
