/*****************************************************************************************************
****公司名称：■无锡中仪智能科技有限公司
****文件名称：■clock.c
****摘    要：■时钟模块
******************************************************************************************************/
#include "clock.h"

// 时钟初始化 , hclk 26M , pclk 13M
void clock_Init(uint8_t num)
{
    if(num == 0)
    {
        clock_PLLL_26M();
    }
    else if(num == 1 || num == 2)
    {
        clock_PLLL_800K();
    }


}


/*****************************************************************************************************
//Name: SetPLL26M
//Function: 正常上电下的时钟
//Input:    nothing
//Output:   nothing
//Note:
*****************************************************************************************************/
void clock_PLLL_26M(void)
{
    CLK_InitTypeDef CLK_Struct;
    CLK_Struct.ClockType 			=	CLK_TYPE;
    CLK_Struct.AHBSource      = CLK_AHBSEL;
    CLK_Struct.PLLL.Frequency = CLK_PLLL_Frequency;
    CLK_Struct.PLLL.Source    = CLK_PLLL_Source;
    CLK_Struct.PLLL.State     = CLK_PLLL_State;
    CLK_Struct.HCLK.Divider   = HCLK_Divider;
    CLK_Struct.PCLK.Divider   = PCLK_Divider;
    CLK_ClockConfig(&CLK_Struct);
}



/*****************************************************************************************************
//Name: SetPLL
//Function: 低功耗下的时钟
//Input:    nothing
//Output:   nothing
//Note:
*****************************************************************************************************/
void clock_PLLL_800K(void)
{
    CLK_InitTypeDef CLK_Struct;

    CLK_Struct.ClockType = CLK_TYPE_AHBSRC \
                           | CLK_TYPE_PLLL   \
                           | CLK_TYPE_HCLK   \
                           | CLK_TYPE_PCLK;
    CLK_Struct.AHBSource      = CLK_AHBSEL_LSPLL;
    CLK_Struct.PLLL.Frequency = ANA_REG9_PLLLSEL_6_5M;
    CLK_Struct.PLLL.Source    = CLK_PLLLSRC_XTALL;
    CLK_Struct.PLLL.State     = CLK_PLLL_ON;
    CLK_Struct.HCLK.Divider   = 1;  //时钟源除以 1
    CLK_Struct.PCLK.Divider   = 1;  //AHB 时钟除以 1
    CLK_ClockConfig(&CLK_Struct);
}

