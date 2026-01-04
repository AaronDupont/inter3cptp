/**
  * @file    main.h
  * @author  Application Team
  * @version V2.5.0
  * @date    2022-10-18
  * @brief   Main program head.
******************************************************************************/

#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
 extern "C" {
#endif 

/* Includes ------------------------------------------------------------------*/

#include "target.h"
#include "v_stdio.h"
#include <stdio.h>
#include "stdlib.h"
#include "systick.h" 
#include "clock.h"
#include "led.h"
#include "timer.h"
#include "rtc.h"
#include "usart.h"
#include "adc.h"
#include "sleep.h"
#include "lcd.h" 
#include "key.h"
#include "relay.h"
#include "menu.h"
#include "debug.h"
#include "at.h"
#include "em.h"
#include "checkmater.h"
#include "myiic.h"
#include "eeprom.h"
#include "datalayer.h"
#include "SPI.h"
#include "KH25V16M.h"
#include "flash_datalayer.h"
#include "em_pulse.h"
#include "metertools.h"
#include "RTCLIB.h"
#include "include.h"
#include "ComConfig.h"
#include "beep.h"
#include "Raccoon.h"
#include "magnetic_detection.h"
#include "event.h"
#include "max_demand.h"
#include "his_data.h"
#include "load_profile.h"
#include "my_dlms.h"
#include "harmonic_measure.h"
#include "common.h"
#include "three_pha_em.h"
#include "S50IC.h"
#include "sts.h"
#include "sts_token.h"
#include "MatrixKey.h"

#define  FLASH_IAP_ADDR 0x00000000
#define  FLASH_APP_ADDR 0x00004000

#define UPGRADE_FLAG_ADDR  0x0007f800  // 示例地址
#define UPGRADE_MAGIC_NUM  0x55AA5A5A  // 自定义魔数

#define SOFT_VERSION	"1.0.0"



//Jump to IAP peogram
typedef  void (*IapFun)(void);

extern uint8_t test_num1;


extern mtimer_handle_t lcd_bat_icon_handler;
extern IapFun JumpToIap;


void wdt_init(void);
void Loopwork(void);
void Init_Var(void);
void err_abuse_staus_recover(void);


#ifdef __cplusplus
}
#endif     

#endif /* __MAIN_H */

/*********************************** END OF FILE ******************************/
