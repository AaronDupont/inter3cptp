#ifndef __RELAY_H
#define __RELAY_H
#include "v_stdio.h"
#include "datalayer.h"
#include "timer.h"
#define RELAY_GPIO    GPIOF  
#define RELAYON_PIN   GPIO_Pin_1
#define RELAYOFF_PIN  GPIO_Pin_0


#define RELAY_STATE			MainData.relay_state

#define RELAYON(var) 		GPIOBToF_WriteBit(RELAY_GPIO, RELAYON_PIN, var)
#define RELAYOFF(var) 		GPIOBToF_WriteBit(RELAY_GPIO, RELAYOFF_PIN, var)

void relay_init(void);
void relay_on(void);
void relay_off(void);
void relay_state_init(void);


#endif
