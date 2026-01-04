/*****************************************************************************************************
****公司名称：■无锡中仪智能科技有限公司
****文件名称：■magnetic_detection.c
****摘    要：■磁检测模块
******************************************************************************************************/
#include "main.h"

/*=========================================================================================\n
* @function_name: mag_detection_init
* @function_file:
* @描述: 磁检测gpio口初始化
* @参数:
* @返回:
*-------------------------------------------------------------------------------------------
* @修改人:
* @修改内容:
===========================================================================================*/
void mag_detection_init(void)
{
    GPIO_InitType GPIO_InitStruct;
    GPIO_InitStruct.GPIO_Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.GPIO_Pin = MAG_DETECTION_Pin;
    GPIOBToF_Init(MAG_DETECTION_GPIO, &GPIO_InitStruct);

}


// 磁场检测函数处理
uint8_t TAMPER_MAGNETIC_INDUCTION_FLAG = 0;
uint8_t mag_detection_process(void)
{
    static uint8_t mag_cnt = 0;

    uint8_t mag_result = MAG_STATUS_GET;

    if(mag_result == 0) //  高电平检测到磁场
    {
        if(mag_cnt < 0x7F)  
			mag_cnt++;

    }
    else
    {

        TAMPER_MAGNETIC_INDUCTION_FLAG = 0;
        mag_cnt = 0;
    }

    if(TAMPER_MAGNETIC_INDUCTION_FLAG == 0 && mag_cnt >= 3 )
    {
//		Meter_STS_Info.Tamper_Config.tamper_event = FLAG_
        gui_write_ee_flash_Event |= FLAG_WRITE_EE_MAGNETIC_EVENT;
        TAMPER_MAGNETIC_INDUCTION_FLAG = 1;
    }

    return 0;
}


