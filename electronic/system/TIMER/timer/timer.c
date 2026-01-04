/*****************************************************************************************************
****公司名称：■无锡中仪智能科技有限公司
****文件名称：■timer.c
****摘    要：■定时器模块
******************************************************************************************************/
#include "main.h"


/**********************************************************************
**函数原型:	void timer_init(void)
**函数作用:	定时器初始化
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void timer_init(TMR_Type *time_name, uint32_t ClockSource, uint32_t EXTGT, uint32_t Period, uint32_t IRQn_en)
{
    TMR_InitType TMR_InitStruct;
    IRQn_Type	interrupt_IRQn;

    if(time_name == TMR0)
    {
        interrupt_IRQn = TMR0_IRQn;
    }
    else if(time_name == TMR1)
    {
        interrupt_IRQn = TMR1_IRQn;
    }
    else if(time_name == TMR2)
    {
        interrupt_IRQn = TMR2_IRQn;
    }
    else if(time_name == TMR3)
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

    if(time_name == TMR2)
    {
        CORTEX_SetPriority_ClearPending_EnableIRQ(interrupt_IRQn, 0);

    }
    else
    {
        CORTEX_SetPriority_ClearPending_EnableIRQ(interrupt_IRQn, 2);

    }

    /* Enable Timer0 */
    TMR_Cmd(time_name, ENABLE);
}




void timers_init(uint8_t type)
{

    if(type == 0)
    {
        timer_init(TMR0, TMR_CLKSRC_INTERNAL, TMR_EXTGT_DISABLE, TIMER0_LOAD, ENABLE); // 10ms定时执行的基本定时器
    }
    else if(type == 1)
    {
        timer_init(TMR0, TMR_CLKSRC_INTERNAL, TMR_EXTGT_DISABLE, TIMER0_LOAD_LP, ENABLE); // 10ms定时执行的基本定时器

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
        g_mtimer_info.ticks(); // 定时器的tick处理
		Three_phase_em_read_timer_handler(); // 读取计量数据处理
		s50ic_check_recv_down();	// IC卡接收数据完成判断
    }
}

void TMR1_IRQHandler(void)
{
	if (TMR_GetINTStatus(TMR1))
	{
        TMR_ClearINTStatus(TMR1);
	}
}




void TMR2_IRQHandler(void)
{
    if (TMR_GetINTStatus(TMR2))
    {

        TMR_ClearINTStatus(TMR2);//清0标志


    }
}


void TMR3_IRQHandler(void)
{
    if (TMR_GetINTStatus(TMR3))
    {
        TMR_ClearINTStatus(TMR3);

    }
}



