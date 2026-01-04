#ifndef __ADC_H
#define __ADC_H
#include "v_stdio.h"
#include "debug.h"

/* ADC channel 8 input IOE5 */
#define ADC_CHANNEL8_GPIO GPIOE
#define ADC_CHANNEL8_Pin  GPIO_Pin_5

void adc_init(void);
void ADC_collect(void);
void GetBat(void);
void temp_measurement(void);


/*************************** 变量定义  *****************************/
extern int16_t bat_vdd ;
extern uint8_t battery_voltage[6];
extern float bat_volt; // 电池电压浮点数值
#endif


