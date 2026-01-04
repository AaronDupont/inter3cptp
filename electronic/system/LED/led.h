#ifndef __LED_H
#define __LED_H
#include "v_stdio.h"

/************* 异常指示灯   *************/
#define YCZS_GPIO_PIN						GPIO_Pin_8
#define YCZS_GPIO							GPIOB
#define YCZS_GPIO_DATINITTYPE				GPIO_B
#define YCZS_Pin_NUM						8
#define LED_YCZS(var) 						GPIO_WriteBit(YCZS_GPIO_DATINITTYPE, YCZS_Pin_NUM, var);	


/************* 电源指示灯   *************/
#define DYZS_GPIO_PIN						GPIO_Pin_15
#define DYZS_GPIO							GPIOB
#define DYZS_GPIO_DATINITTYPE				GPIO_B
#define DYZS_Pin_NUM						15
#define LED_DYZS(var) 						GPIO_WriteBit(DYZS_GPIO_DATINITTYPE, DYZS_Pin_NUM, var);	



/************* Tamper指示灯   *************/
#define FXZS_GPIO_PIN						GPIO_Pin_14
#define FXZS_GPIO							GPIOB
#define FXZS_GPIO_DATINITTYPE				GPIO_B
#define FXZS_Pin_NUM						14
#define LED_FXZS(var) 						GPIO_WriteBit(FXZS_GPIO_DATINITTYPE, FXZS_Pin_NUM, var);	


/************* 有功指示灯   *************/
#define ACT_LED_GPIO_PIN					GPIO_Pin_7
#define ACT_LED_GPIO						GPIOB
#define ACT_LED_GPIO_DATINITTYPE			GPIO_B
#define ACT_LED_Pin_NUM						7
#define LED_ACT(var) 						GPIO_WriteBit(ACT_LED_GPIO_DATINITTYPE, ACT_LED_Pin_NUM, var);	


/************* 无功指示灯   *************/
#define REACT_LED_GPIO_PIN					GPIO_Pin_11
#define REACT_LED_GPIO						GPIOA
#define REACT_LED_GPIO_DATINITTYPE			GPIO_A
#define REACT_LED_Pin_NUM					11
#define LED_REACT(var) 						GPIO_WriteBit(REACT_LED_GPIO_DATINITTYPE, REACT_LED_Pin_NUM, var);	


void led_init(void);
void led_low_credit_alarm(void);

#endif
