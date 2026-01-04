#ifndef __THREE_PULSE_EM_H
#define __THREE_PULSE_EM_H

#include "v_stdio.h"


// 脉冲
//#define PULSE_LED_OFF            (0) 
//#define PULSE_LED_ON             (1)
//#define PULSE_LED_TOGGLE         (2)
//#define PULSE_WIDTH              (80)     //pulse width  units: ms
//#define PULSE_WIDTH_CNT          (PULSE_WIDTH * 1000 / 156.25) //pulse width cnt
//#define PULSE_PWR_THRESHOLD      (uint32_t)(720000000ULL * 4)

#define CF0_IRQ						(1 << 7)						
#define CF1_IRQ						(1 << 8)

// 能量桶值
#define ENERGY0001_CONST			(100)         	/* 1wh */
#define ENERGY0005_CONST			(500)        	/* 5wh */
// 用电量               			              
#define ENERGY0001_DELTA			(1)            /* 1wh */
#define ENERGY0005_DELTA			(5)            /* 5wh */



//typedef struct
//{
////	uint32_t 
////	uint32_t 

//}Three_phase_pulse_T;





#endif



