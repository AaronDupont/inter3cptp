/*****************************************************************************************************
****公司名称：■无锡中仪智能科技有限公司
****文件名称：■clock.c
****摘    要：■时钟模块
******************************************************************************************************/
#include "clock.h"

void SetPLLL_6M5(void)
{
	CLK_InitTypeDef CLK_Struct;

  CLK_Struct.ClockType =CLK_TYPE;
  CLK_Struct.AHBSource      = CLK_AHBSEL;
  CLK_Struct.PLLL.Frequency = CLK_PLLL_Frequency;
  CLK_Struct.PLLL.Source    = CLK_PLLL_Source;
  CLK_Struct.PLLL.State     = CLK_PLLL_State;
  CLK_Struct.HCLK.Divider   = HCLK_Divider;
  CLK_Struct.PCLK.Divider   = PCLK_Divider;
  CLK_ClockConfig(&CLK_Struct);
	
}


void SetRCH_6M5(void)
{
  CLK_InitTypeDef CLK_Struct;

  CLK_Struct.ClockType = CLK_TYPE_AHBSRC \
                        |CLK_TYPE_HCLK   \
                        |CLK_TYPE_PCLK;
  CLK_Struct.AHBSource      = CLK_AHBSEL_6_5MRC;
  CLK_Struct.HCLK.Divider   = 8;  //时钟源除以 1
  CLK_Struct.PCLK.Divider   = 1;  //AHB 时钟除以 1
  CLK_ClockConfig(&CLK_Struct);
}

void SetPLLL_3M2(void)
{
  CLK_InitTypeDef CLK_Struct;

  CLK_Struct.ClockType = CLK_TYPE_AHBSRC \
                        |CLK_TYPE_PLLL   \
                        |CLK_TYPE_HCLK   \
                        |CLK_TYPE_PCLK;
  CLK_Struct.AHBSource      = CLK_AHBSEL_LSPLL;
  CLK_Struct.PLLL.Frequency = ANA_REG9_PLLLSEL_3_2M;
  CLK_Struct.PLLL.Source    = CLK_PLLLSRC_XTALL;
  CLK_Struct.PLLL.State     = CLK_PLLL_ON;
  CLK_Struct.HCLK.Divider   = 4;  //时钟源除以 1
  CLK_Struct.PCLK.Divider   = 1;  //AHB 时钟除以 1
  CLK_ClockConfig(&CLK_Struct);
}

void clock_Init(uint8_t type)
{
//	CLK_InitTypeDef CLK_Struct;

//  CLK_Struct.ClockType =CLK_TYPE;
//  CLK_Struct.AHBSource      = CLK_AHBSEL;
//  CLK_Struct.PLLL.Frequency = CLK_PLLL_Frequency;
//  CLK_Struct.PLLL.Source    = CLK_PLLL_Source;
//  CLK_Struct.PLLL.State     = CLK_PLLL_State;
//  CLK_Struct.HCLK.Divider   = HCLK_Divider;
//  CLK_Struct.PCLK.Divider   = PCLK_Divider;
//  CLK_ClockConfig(&CLK_Struct);
	
	if(type == 0){
		SetPLLL_6M5();
	
	}else if(type == 1){
		SetPLLL_3M2();
	
	}
}


