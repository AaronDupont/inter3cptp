#ifndef __power_quality_log_H
#define __power_quality_log_H
#include "v_stdio.h"


extern uint8_t bypass_over_flag;
extern uint8_t bypass_start_flag;


void bypass_detection(void);
void power_quality_store_data_write_to_eeprom(uint8_t num, uint8_t *data, uint8_t data_len);
#endif 



