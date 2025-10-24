#ifndef __TIMER_H
#define __TIMER_H
#include "v_stdio.h"
#include "multi_timer.h"
/************************************************************************************
 TMR_name               TMR0/TMR1/TMR2/TMR3                       //定时器0123
 TMR_ClockSource        TMR_CLKSRC_EXTERNAL/TMR_CLKSRC_INTERNAL   //时钟源(外部/内部）
 TMR_EXTGT              TMR_EXTGT_ENABLE/TMR_EXTGT_DISABLE     //EXTGT开/关
 TMR_Period             5 - 1                 //定时周期
 TMR_IRQn               TMR0_IRQn             //中断向量
 TMR_Priority           0                     //中断优先级
************************************************************************************/	 
#define TIMER_LOAD    (13107200/100 - 1)   //10ms
#define LOW_TIMER_LOAD    (819200/100 - 1)   //10ms
//#define TIMER2_LOAD    (65536*2/100 - 1)  //200us
#define TIMER2_LOAD  5241 
void timer_init(TMR_TypeDef *time_name, uint32_t ClockSource, uint32_t EXTGT, uint32_t Period , uint32_t IRQn_en);
void timer_init1(TMR_TypeDef *time_name, uint32_t ClockSource, uint32_t EXTGT, uint32_t Period , uint32_t IRQn_en);
void Delay_ms(uint32_t times);
void timers_init(uint8_t type);

#endif
