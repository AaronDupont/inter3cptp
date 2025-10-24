#ifndef __LED_H
#define __LED_H
#include "v_stdio.h"
#include "datalayer.h"

#define LED_PORT					GPIOE
#define LED_ALARM_PIN				GPIO_Pin_15
#define LED_TRIP_PIN				GPIO_Pin_14


#define LED_ALARM_Control(var)		GPIOBToF_WriteBit(LED_PORT, LED_ALARM_PIN, var)
#define LED_TRIP_Control(var)		GPIOBToF_WriteBit(LED_PORT, LED_TRIP_PIN, var)






void led_init(void);
void led_error(void);

#endif
