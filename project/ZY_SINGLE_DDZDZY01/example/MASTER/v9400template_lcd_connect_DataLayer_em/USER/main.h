/**
  * @file    main.h
  * @author  Application Team
  * @version V5.0.0
  * @date    2022-10-19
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
#include "three_pha_em.h"
#include "lib_energymetering.h"
#include "checkmater.h"

#include "GXDLMSServer.h"
#include "ArduinoIgnore.h"
#include "mydlms.h"

#include "myiic.h"
#include "eeprom.h"
#include "datalayer.h"

#include "mydlt645.h"
#include "dlt645_api_07.h"
#include "ele62056_21.h"

#include "SPI.h"
#include "KH25V16M.h"
#include "flash_datalayer.h"
#include "three_pha_em_pulse.h"
#include "max_demand.h"
#include "protocol_energy.h"
#include "billing.h"
#include "flash.h"
#include "power_quality_log.h"
#include "metertools.h"
#include "load_profile.h"
#include "protest.h"
#include "activity_calendar.h"
#include "RTCLIB.h"
#define  SOFTWARE_VERSION  "1.1.0"

extern uint8_t three_pha_em_init_state;//计量初始化状态

void test(void);
void wdt_init(void);
void Loopwork(void);
void meter_eeprom_other_data_init(void);
	
#ifdef __cplusplus
}
#endif     





















#endif /* __MAIN_H */

/*********************************** END OF FILE ******************************/
