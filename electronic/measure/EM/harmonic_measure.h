#ifndef __HARMONIC_MEASURE_H
#define __HARMONIC_MEASURE_H


#include "Raccoon.h"
/***************** 宏定义 ****************/
#define FFTLEN 128






/***************** 结构体 ****************/
struct complex
{       //构造复数结构
    float  real;
    float  imag;
};

typedef struct complex COMPLEX;



typedef struct {
	
	float total_Ih; // 总谐波含有量
	float	thd_i; // 电流谐波畸变率
	float tdd_i; 
	
	// 当前周期内的最大电流
	float max_Ia ; 
			

} HARMONIC_MEASURE_DATA_T;



//变量
extern HARMONIC_MEASURE_DATA_T harmonic_ms_data;




// 函数
extern void get_THD_TDD_i(void);

#endif
