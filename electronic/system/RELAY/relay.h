#ifndef __RELAY_H
#define __RELAY_H
#include "v_stdio.h"

#define RELAY_GPIO    				GPIOE  
#define RELAY_GPIO_DATINITTYPE   	GPIO_E  
#define RELAYON_PIN   				GPIO_Pin_13
#define RELAY_ON_PIN_NUM			13	

#define RELAYOFF_PIN  				GPIO_Pin_14
#define RELAY_OFF_PIN_NUM			14



#define RELAYON(var) 				GPIO_WriteBit(RELAY_GPIO_DATINITTYPE, RELAY_ON_PIN_NUM, var)
#define RELAYOFF(var) 				GPIO_WriteBit(RELAY_GPIO_DATINITTYPE, RELAY_OFF_PIN_NUM, var)




extern uint8_t relay_state;
extern uint8_t LED_JDQZS_sta;
extern uint8_t METER_CREDIT_EQ_ZERO_RELAY_FLAG;

void relay_init(void);
void relay_on(void);
void relay_off(void);
void relay_process(void);
void relay_scan(void);
void relay_test(void);
void overload_time_inc(void);
void relay_recover_handler(void);
void cur_credit_zero_relayprc(void);
#endif
