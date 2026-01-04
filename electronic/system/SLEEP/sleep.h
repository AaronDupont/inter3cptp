#ifndef __SLEEP_H
#define __SLEEP_H
#include "v_stdio.h"
#include "main.h"


extern uint8_t vdcin_weekup_flag;
extern uint8_t upcall_weekup_flag;
extern uint8_t lcd_weekup_flag;
extern uint32_t  last_power_down_ts;


void ANA_Config(void);
void power_down_detection(void);
void power_up_handler(void);


void CLOSE_ALL_GPIO(void);
void ENTER_LOW_POWER(void);
void QUIT_LOW_POWER_PROCESS(void);
void VCDIN_INIT(void);
void mcu_init(uint8_t num );
void enter_low_power_proc(void);
uint8_t Judge_VDCIN(uint8_t Cnt);



#endif

