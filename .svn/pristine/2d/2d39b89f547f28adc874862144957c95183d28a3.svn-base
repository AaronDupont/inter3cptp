#ifndef __ADC_H
#define __ADC_H
#include "v_stdio.h"
#include "debug.h"
#include "lcd.h"
/* ADC channel 8 input IOE5 */
#define ADC_CHANNEL8_GPIO GPIOE
#define ADC_CHANNEL8_Pin  GPIO_Pin_5

void adc_init(void);
void ADC_collect(void);
void GetBat(void);
void Get_volt(void);
void dlms62056_time_init(void);
void standard_evevt_down(void);
void standard_evevt_up(void);
void datalayer_event_handler(void);

extern float bat2_vdd ;



extern uint8_t battery_voltage[5];

#endif


