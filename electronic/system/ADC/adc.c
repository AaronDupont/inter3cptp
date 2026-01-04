/*****************************************************************************************************
****公司名称：■无锡中仪智能科技有限公司
****文件名称：■adc.c
****摘    要：■电池电压采集模块
******************************************************************************************************/
#include "adc.h"
#include "sts.h"
int16_t bat_vdd = 0;

float bat_volt; // 电池电压浮点数值
float_t bat3_vdd = 0;
float bat_low = 0;//欠压检测次数



/**********************************************************************
**函数原型:	void adc_init(void)
**函数作用:	adc 初始化
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void adc_init(void)
{
    uint32_t  nCount;
    /* Ensure AVCC is higher than 2.5V */
    nCount = 0;

    while (1)
    {
        if (!PMU_GetAVCCLVStatus())
        {
            nCount++;
        }
        else
        {
            nCount = 0;
        }

        if (nCount >= 10)
        {
            break;
        }

        /* delay 1ms */
        Delay_ms(1);
    }

    /* ADC DeInit */
    ADC_DeInit();

    /* ADC Calibration */
    while (1)
    {
        if (ADC_Calibration() == 0)
        {
//            log_print(LL_ALL, "adc cal suc");
            break;
        }
    }
}


uint8_t battery_voltage[6];

void GetBat(void)  //电源电压采集模块
{
    ADC_DeInit();	// adc 重新初始化
    ADC_InitType ADC_InitStruct;
    int16_t adc_data = 0;

    /* ADC Init */
    ADC_StructInit(&ADC_InitStruct);
    ADC_InitStruct.Mode = ADC_MODE_DC;
    ADC_InitStruct.ClockSource = ADC_CLKSRC_RCH;
    ADC_InitStruct.SkipSample = ADC_SKIP_4;
    ADC_InitStruct.AverageSample = ADC_AVERAGE_4;
    ADC_InitStruct.TriggerSource = ADC_TRIGSOURCE_OFF;
    ADC_InitStruct.Channel = ADC_CHANNEL_BAT1;
    ADC_InitStruct.AverageEnable = ADC_CHANNEL_BAT1;
    ADC_InitStruct.ResDivEnable = ADC_CHANNEL_BAT1;
    ADC_Init(&ADC_InitStruct);
    ADC_Cmd(ENABLE);
    /* Get ADC Value */
    ADC_StartManual();

    if (ADC_WaitForManual(DELAY_MS(100)))
    {
        /*Reset ADC*/
        while (ADC_SoftReset(&ADC_InitStruct) != 0);
    }
    else
    {
        adc_data = ADC_GetADCConversionValue(ADC_CHANNEL_BAT1);

        if (ADC_CalculateValue(ADC_5V_BATRTC_RESDIV, adc_data, &bat_vdd))
        {
            //            log_print(LL_ALL,"NVR checksum error.\r\n");
            ALARM_ADC_ERR_FLAG = 1;	// adc错误
        }
        else
        {
            //            log_print(LL_ALL,"BATRTC is %.3fV.\r\n", (float)bat_vdd/1000.0);
            ALARM_ADC_ERR_FLAG = 0;
        }
    }

    ADC_Cmd(DISABLE);
    bat_volt = (float)bat_vdd / 1000.0;
    //bat2_vdd *= 1.038;
//	log_print(LL_ALL, "bat:%.2f", bat_volt);
}

// 电池检测
void ADC_collect(void)
{
    GetBat();

    if (bat_volt < 3.20)  //欠压
    {
        //				log_print(LL_ALL , "batrtc low");
        bat_low++;

        if (bat_low > 3)   //满3次
        {
            bat_low = 0;

            if (ALARM_BATLOW_FLAG == 0)
            {
                ALARM_BATLOW_FLAG = 1;	// 电池欠压状态置位
                gui_err_Event |= FLAG_ERR_BATLOW; //电池欠压事件
                UpSpecial_Flag.Special_battery = 1;
                gui_write_ee_flash_Event |= FLAG_WRITE_EE_BATLOW_EVENT; // 日志产生标志
            }
        }
    }
    else     //电池电压正常
    {
        bat_low = 0;
        ALARM_BATLOW_FLAG = 0;
        UpSpecial_Flag.Special_battery = 0;
    }

}


float ntemper;
void Get_temp(void)  //温度采集模块
{
    ADC_DeInit();        // adc 重新初始化
    ADC_InitType ADC_InitStruct;
    int16_t adc_data = 0;
    int16_t temp_data_ori;// 温度原始值


    ADC_StructInit(&ADC_InitStruct);
    ADC_InitStruct.Mode = ADC_MODE_TEMP;
    ADC_InitStruct.ClockSource = ADC_CLKSRC_RCH;
    ADC_InitStruct.SkipSample = ADC_SKIP_4;
    ADC_InitStruct.AverageSample = ADC_AVERAGE_64;
    ADC_InitStruct.TriggerSource = ADC_TRIGSOURCE_OFF;
    ADC_InitStruct.Channel = ADC_CHANNEL_TEMP;
    ADC_InitStruct.AverageEnable = ADC_CHANNEL_TEMP;
    ADC_InitStruct.ResDivEnable = ADC_CHANNEL_NONE;
    ADC_Init(&ADC_InitStruct);
    ADC_Cmd(ENABLE);

    /* Get ADC Value */
    ADC_StartManual();

    if (ADC_WaitForManual(DELAY_MS(100)))
    {
        /*Reset ADC*/
        while (ADC_SoftReset(&ADC_InitStruct) != 0);
    }
    else
    {
        adc_data = ADC_GetADCConversionValue(ADC_CHANNEL_TEMP);

        if (ADC_CalculateValue(ADC_TEMP, adc_data, &temp_data_ori))
        {
            //            log_print(LL_ALL,"NVR checksum error.\r\n");
            ALARM_ADC_ERR_FLAG = 1;        // adc错误
        }
        else
        {
            //            log_print(LL_ALL,"BATRTC is %.3fV.\r\n", (float)bat_vdd/1000.0);
            ALARM_ADC_ERR_FLAG = 0;
        }
    }

    ADC_Cmd(DISABLE);
    ntemper = (float)temp_data_ori / 256.0;
}


uint8_t hightemp_cnt = 0;
uint8_t lowtemp_cnt = 0;
void temp_measurement(void)
{
    Get_temp();
//	log_print(LL_ALL, "Tamp:%.2f", ntemper);
    // 高温
	if(ntemper > Meter_STS_Info.Tamper_Config.Tamper_Config_Hightemp)
	{
		hightemp_cnt ++;
		if (hightemp_cnt > 3)
		{
			hightemp_cnt = 0;
			Alarm_Start(THREE_PHASE_ALARM_WRITE_FLAG.hightemp, THREE_PHASE_ALARM_READ_FLAG.hightemp);
		}
	}
	else
	{
		hightemp_cnt = 0;
		Alarm_End(THREE_PHASE_ALARM_WRITE_FLAG.hightemp, THREE_PHASE_ALARM_READ_FLAG.hightemp);
	}

	// 低温
	if(ntemper < Meter_STS_Info.Tamper_Config.Tamper_Config_Lowtemp)
	{
		lowtemp_cnt ++;
		if (lowtemp_cnt > 3)
		{
			lowtemp_cnt = 0;
			Alarm_Start(THREE_PHASE_ALARM_WRITE_FLAG.lowtemp, THREE_PHASE_ALARM_READ_FLAG.lowtemp);
		}
	}
	else
	{
		lowtemp_cnt = 0;
		Alarm_End(THREE_PHASE_ALARM_WRITE_FLAG.lowtemp, THREE_PHASE_ALARM_READ_FLAG.lowtemp);
	}
}






