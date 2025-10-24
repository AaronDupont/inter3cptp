/*****************************************************************************************************
****公司名称：■无锡中仪智能科技有限公司
****文件名称：■timer.c
****摘    要：■定时器模块
******************************************************************************************************/
#include "timer.h"
#include "three_pha_em_pulse.h"
/**********************************************************************
**函数原型:	void timer_init(void)
**函数作用:	定时器初始化
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void timer_init(TMR_TypeDef *time_name, uint32_t ClockSource, uint32_t EXTGT, uint32_t Period, uint32_t IRQn_en)
{
  TMR_InitType TMR_InitStruct;
	IRQn_Type	interrupt_IRQn;
	
	if(time_name==TMR0)
	{
			interrupt_IRQn = TMR0_IRQn;
	}
	else if(time_name==TMR1)
	{
			interrupt_IRQn = TMR1_IRQn;
	}
	else if(time_name==TMR2)
	{
			interrupt_IRQn = TMR2_IRQn;
	}
	else if(time_name==TMR3)
	{
			interrupt_IRQn = TMR3_IRQn;
	}
	TMR_DeInit(time_name);
	TMR_InitStruct.ClockSource = ClockSource;
	TMR_InitStruct.EXTGT = EXTGT;
	TMR_InitStruct.Period = Period;
	TMR_Init(time_name, &TMR_InitStruct);
	/* Enable Timer0 interrupt */
  TMR_INTConfig(time_name, ENABLE);
	if(time_name==TMR2){
		CORTEX_SetPriority_ClearPending_EnableIRQ(interrupt_IRQn, 0);
		
	}else{
		CORTEX_SetPriority_ClearPending_EnableIRQ(interrupt_IRQn, 2);
	
	}
  
  /* Enable Timer0 */
  TMR_Cmd(time_name, ENABLE);
}
void timers_init(uint8_t type)
{
	if(type == 0){
		timer_init(TMR0,TMR_CLKSRC_INTERNAL,TMR_EXTGT_DISABLE,TIMER_LOAD,ENABLE);
		timer_init(TMR2,TMR_CLKSRC_INTERNAL,TMR_EXTGT_DISABLE,TIMER2_LOAD,ENABLE);
	}else if(type == 1){
		
		timer_init(TMR0,TMR_CLKSRC_INTERNAL,TMR_EXTGT_DISABLE,LOW_TIMER_LOAD,ENABLE);
	}
  
}


/**********************************************************************
**函数原型:	void TMR0_IRQHandler(void)
**函数作用:	定时器0中断
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void TMR0_IRQHandler(void)
{
  if (TMR_GetINTStatus(TMR0))
  {
    TMR_ClearINTStatus(TMR0);
			g_mtimer_info.ticks();
			
  }
}


void TMR3_IRQHandler(void)
{
  if (TMR_GetINTStatus(TMR3))
  {
    TMR_ClearINTStatus(TMR3);
			
  }
}

//void TMR1_IRQHandler(void)
//{
//  if (TMR_GetINTStatus(TMR1))
//  {
//    TMR_ClearINTStatus(TMR1);
//		three_pha_puse_process();
//		//log_print2(0X05,"Pc: %.3f,Ic: %.3f, Vc: %.3f",EM_VALUE.C_Phase_parameter.Pc,EM_VALUE.C_Phase_parameter.Ic,EM_VALUE.C_Phase_parameter.Vc);
//  }
//}
void TMR2_IRQHandler(void)
{
  if (TMR_GetINTStatus(TMR2))
  {
		three_pha_puse_process();
		TMR_ClearINTStatus(TMR2);//清0标志
  }
	
}
//void TMR3_IRQHandler(void)
//{
//  if (TMR_GetINTStatus(TMR3))
//  {
//    TMR_ClearINTStatus(TMR3);
//  }
//}
/**********************************************************************
**函数原型:	void Delay_ms(uint32_t times)
**函数作用:	定时器延时
**入口参数:	uint32_t times     ms级别
**出口参数:	无
**备    注:
************************************************************************/
void Delay_ms(uint32_t times)
{
  TMR1->RELOAD = times * (CLK_GetPCLKFreq()/1000 - 1);

  TMR1->VALUE = TMR1->RELOAD;
  TMR1->INT = TMR_INT_INT;
  TMR1->CTRL = TMR_CTRL_EN;
  while((TMR1->INT&TMR_INT_INT) == 0);
  TMR1->CTRL = 0;
  TMR1->INT = TMR_INT_INT;
}
