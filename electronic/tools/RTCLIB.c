#define RTCLIBEXT
#include "main.h"

uint32_t rtcplldivsrc = 26214400UL;

/**
  * @brief  Get_Temperature:
  * @param  [out]T:  The pointer of temperature value got by this function
  * @retval 1  Function error.
            0  Function successed.

  */
uint32_t Get_Temperature(int16_t *T)
{
    ADC_InitType ADC_InitStruct;
    int16_t adc_data;
    /* ADC DeInit */
    ADC_DeInit();
    /* ADC interface initialization */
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
    /* Enable ADC */
    ADC_Cmd(ENABLE);
    /* Start Manual ADC conversion */
    ADC_StartManual();

    /* Waiting Manual ADC conversion done */
    if (ADC_WaitForManual(DELAY_MS(100))) {
        /*Reset ADC*/
        while (ADC_SoftReset(&ADC_InitStruct) != 0);
    } else {
        /* Get ADC data */
        adc_data = ADC_GetADCConversionValue(ADC_CHANNEL_TEMP);

        /*-------------------------- Manual calibration  -----------------------------*/
        /* Get temperature original data */
        if (ADC_CalculateValue(ADC_TEMP, adc_data, T)) {
            return 1;
        }
    }

    /* Disable ADC */
    ADC_Cmd(DISABLE);
    return 0;
}


void CalRTC(uint32_t rtcplldivsrc, int16_t T)
{
    uint32_t cal_value, div_value;
    int16_t ack_used, PPMx10;
    int16_t ktemp0, ktemp1, ktemp2, ktemp3;
    int16_t Ti;
    /* Get section x temperature */
    ktemp0 = (int16_t)(RTC->ACKTEMP << 8 & 0xFF00);
    ktemp1 = (int16_t)((RTC->ACKTEMP) & 0xFF00);
    ktemp2 = (int16_t)((RTC->ACKTEMP >> 8) & 0xFF00);
    ktemp3 = (int16_t)((RTC->ACKTEMP >> 16) & 0xFF00);
    /* Calculate temperature(float) */
    Ti = RTC->ACTI;

    /* Get ACK(K parameter) */
    if (T < ktemp0) {
        ack_used = RTC->ACK[0];
    } else if ((T >= ktemp0) && (T < ktemp1)) {
        ack_used = RTC->ACK[1];
    } else if ((T >= ktemp1) && (T < ktemp2)) {
        ack_used = RTC->ACK[2];
    } else if ((T >= ktemp2) && (T < ktemp3)) {
        ack_used = RTC->ACK[3];
    } else {
        ack_used = RTC->ACK[4];
    }

    /* Calculate 10*PPM */
    PPMx10 = (int16_t)((((ack_used) * (((T - Ti) * (T - Ti)) >> 16)) >> 16) + (int16_t)(RTC->ACP4));
    /* Calculate the value of RTC_CAL, RTC_DIV */
    cal_value = (uint32_t)((((PPMx10 * (int16_t)(RTC->ACP5)) >> 16)) + 1);
    div_value = (uint32_t)((rtcplldivsrc >> 1) - ((PPMx10 * (int16_t)(RTC->ACP6)) >> 12) - 1);
    /* Write RTC_CAL/RTC_DIV register */
    RTC_WriteRegisters((uint32_t)&RTC->CAL, &cal_value, 1);
    RTC->DIV = div_value;
}




void rtc_cal_init(void)
{
    NVR_RTCINFO RTCData;
    uint32_t retval;

    /*------------------------- RTC PLL divider output ---------------------------*/
    /* Enable RTC PLL divider output, IOA3 IOA7 */
    GPIOA_AFConfig(PMUIO7_AF_PLLDIV, ENABLE);
    RTC_PLLDIVConfig(RTC_PLLDIVSOURCE_PLLL, 1);
    RTC_PLLDIVOutputCmd(ENABLE);
    /* Get/load RTC NVR information */
    retval = NVR_GetInfo_LoadRTCData(&RTCData, rtcplldivsrc);

    if (retval) {
#ifdef __GNUC__
        printf("Get/load RTC NVR information error, return value 0x%lx\r\n", (long)retval);
#else
        //			printf("Get/load RTC NVR information error, return value 0x%x\r\n", retval);
#endif
    } else {
        log_print(LL_ALL, "Get/load RTC NVR information OK!\r\n");
    }
}

// rtcÐ£×¼º¯Êý
void rtc_cal(void)
{
    int16_t T;

    /* Get temperature */
    if (Get_Temperature(&T)) {
        //      	printf("Calculate temperature, checksum error\r\n");
    }

    /* Calibrate RTC_CAL RTC_DIV */
    CalRTC(rtcplldivsrc, T);
}




