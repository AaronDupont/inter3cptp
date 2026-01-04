#ifndef __CLOCK_H
#define __CLOCK_H
#include "v_stdio.h"

#define CLK_TYPE            CLK_TYPE_AHBSRC \
                           | CLK_TYPE_PLLL   \
                           | CLK_TYPE_HCLK   \
                           | CLK_TYPE_PCLK;//开启全部时钟//CLK_TYPE_AHBSRC|CLK_TYPE_PLLL|CLK_TYPE_HCLK|CLK_TYPE_PCLK      
#define CLK_AHBSEL          CLK_AHBSEL_LSPLL        // AHB 时钟源
#define CLK_PLLL_Frequency  CLK_PLLL_26_2144MHz     //pll频率
#define CLK_PLLL_Source     CLK_PLLLSRC_XTALL       //pll时钟源
#define CLK_PLLL_State      CLK_PLLL_ON             //pll状态
#define HCLK_Divider        2    //AHBCLK分频系数
#define PCLK_Divider        1    //APBCLK分频系数
void clock_Init(uint8_t num);
void clock_PLLL_26M(void);
void clock_PLLL_800K(void);
#endif
