#ifndef __THREE_PHA_EM_PULSE_H
#define __THREE_PHA_EM_PULSE_H
#include "main.h"
#include "v_stdio.h"
#include "debug.h"
#include "rtc.h"
#include "menu.h"


#define GateCF  100
#define UnitCF  0.01
#define full_screen 99999999   //最大9999999.9kwh


// 计算IOB_DAT寄存器位带别名地址宏
#define BITBAND_ADDR(addr, bitnum) ((volatile unsigned long *)((((uint32_t)addr) & 0xF0000000) + 0x2000000 + ((((uint32_t)addr) & 0xFFFFF) << 5) + (bitnum << 2)))

// IOB_DAT寄存器的BIT0位带别名地址
#define IOB_DAT_BIT0 BITBAND_ADDR(IOB_DAT, 0)
// IOB_DAT寄存器的BIT6位带别名地址
#define IOB_DAT_BIT6 BITBAND_ADDR(IOB_DAT, 6)


extern uint8_t is_screen_full;

typedef struct
{
	  uint8_t total_positive_active_count; //正向总脉冲数  
	  uint8_t total_positive_reactive_count; //总脉冲数  
	  uint8_t total_opositive_active_count; //反向总脉冲数  
	  uint8_t total_opositive_reactive_count; //总脉冲数  
    
} em_Pulse_t;

typedef struct
{       
    uint32_t  abc_positive_active_power_all_acc;	
    uint32_t  abc_positive_reactive_power_all_acc;	
    uint32_t  abc_opositive_active_power_all_acc;	
    uint32_t  abc_opositive_reactive_power_all_acc;	
    
}power_all_acc_t;

typedef struct
{       
   
    uint16_t  abc_positive_active_power_rem_acc;	
    uint16_t  abc_positive_reactive_power_rem_acc;
    uint16_t  abc_opositive_active_power_rem_acc;	
    uint16_t  abc_opositive_reactive_power_rem_acc;
    
}power_rem_acc_t;

typedef struct
{         
    power_all_acc_t power_all_acc ;          
    power_rem_acc_t power_rem_acc ;

}power_t;

extern power_t power; 

//脉冲延时处理
typedef struct
{
    uint16_t  uc_80msCnt;            // 小信号有功80MS  
    uint16_t  uc_80msCntRE;      //小信号无功80ms
    uint16_t  uc_160msCnt;         //大信号有功160ms
    uint16_t  uc_160msCntRE;   //大信号无功160ms
    uint16_t  uc_1280msCnt;     //秒平均计数
}S_IMPTIM_t;

static S_IMPTIM_t gs_ipmtim;


void EnyB_IntCF(uint8_t phadd);   
void three_pha_puse_process(void);
#endif

