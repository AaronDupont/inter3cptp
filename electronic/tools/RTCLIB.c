#define RTCLIBEXT
#include "main.h"

// 0:成功，1：AVCCLV欠压错误 2：RCH未打开错误 3：ANA_ADCCTRL_MTRIG ADC  手动未转换结束错误 4:nvr参数错误 5: PLLL错误 6: RTC忙错误 7: 校正错误
#define    succ 0
#define    avccerr 1
#define    rcherr 2
#define    adcerr 3
#define    nvrerr 4
#define    plllerr 5
#define    rtcerr 6


#define WDTCLR_KEY  0x55AAAA55

#define RTCPWD_KEY    0x5AA55AA5
#define RTCCE_SETKEY  0xA55AA55B
#define RTCCE_CLRKEY  0xA55AA55A

#define NVR_REALTEMP1                 (__IO uint32_t *)(0x40D70)
#define NVR_MEATEMP1                  (__IO uint32_t *)(0x40D74)
#define NVR_TEMP_CHECKSUM1            (__IO uint32_t *)(0x40D78)
#define NVR_REALTEMP2                 (__IO uint32_t *)(0x40D7C)
#define NVR_MEATEMP2                  (__IO uint32_t *)(0x40D80)
#define NVR_TEMP_CHECKSUM2            (__IO uint32_t *)(0x40D84)

#define NVR_RTC1_P1_P0                (__IO uint32_t *)(0x40D00)
#define NVR_RTC1_P2                   (__IO uint32_t *)(0x40D04)
#define NVR_RTC1_P5_P4                (__IO uint32_t *)(0x40D08)
#define NVR_RTC1_P7_P6                (__IO uint32_t *)(0x40D0C)
#define NVR_RTC1_PCHECHSUM            (__IO uint32_t *)(0x40D10)
#define NVR_RTC2_P1_P0                (__IO uint32_t *)(0x40D14)
#define NVR_RTC2_P2                   (__IO uint32_t *)(0x40D18)
#define NVR_RTC2_P5_P4                (__IO uint32_t *)(0x40D1C)
#define NVR_RTC2_P7_P6                (__IO uint32_t *)(0x40D20)
#define NVR_RTC2_PCHECHSUM            (__IO uint32_t *)(0x40D24)


uint16_t RTC_WakeUpFlg = 0;
/*=========================================================================================\n
* @function_name: CalRTC_REG
* @function_file:
* @描述: 计算RTC补偿值，pll_div 分频值
* @参数: PCLK：高频秒脉冲时钟源; mode: 1 上电 0 掉电；tmpval：温度值
* @返回: 0:成功，1：AVCCLV欠压错误 2：RCH未打开错误 3：ANA_ADCCTRL_MTRIG ADC  手动未转换结束错误 4:nvr参数错误 5: PLLL错误 6: RTC忙错误
* @作者:   hjj (2020-06-17)
* @备注:
*-------------------------------------------------------------------------------------------
* @修改人:
* @修改内容:
===========================================================================================*/
uint8_t CalRTC_REG(uint32_t PCLK, int8_t mode, float tmpval) //传温度参数
{
    int8_t ktemp1, ktemp2, ktemp3, ktemp4;
    //int16_t temp_org;
    int16_t ack_used;
    int16_t PPMx10, ACP4, ACP5, ACP6;
    float Ti;
    uint32_t cal_value, div_value;
    uint8_t cnt = 0;
    int32_t tmp;
    /* Get temperature original data */
    // temp_org = ((RTC->ACP0 * ((RTC->ACADCW*RTC->ACADCW)>>16)) + RTC->ACP1*RTC->ACADCW + RTC->ACP2) >> 8;
    /* Get section x temperature */
    ktemp1 = (int8_t)(RTC->ACKTEMP & 0xFF);
    ktemp2 = (int8_t)((RTC->ACKTEMP >> 8) & 0xFF);
    ktemp3 = (int8_t)((RTC->ACKTEMP >> 16) & 0xFF);
    ktemp4 = (int8_t)((RTC->ACKTEMP >> 24) & 0xFF);
    /* Calculate temperature(float) */
    Ti = RTC->ACTI / 256.0;
    // T = temp_org / 256.0;

    /* Get ACK(K parameter) */
    if (tmpval < (float)ktemp1) {
        ack_used = RTC->ACK1;
    } else if ((tmpval >= (float)ktemp1) && (tmpval < (float)ktemp2)) {
        ack_used = RTC->ACK2;
    } else if ((tmpval >= (float)ktemp2) && (tmpval < (float)ktemp3)) {
        ack_used = RTC->ACK3;
    } else if ((tmpval >= (float)ktemp3) && (tmpval < (float)ktemp4)) {
        ack_used = RTC->ACK4;
    } else {
        ack_used = RTC->ACK5;
    }

    ACP4 = RTC->ACP4;
    ACP5 = RTC->ACP5;
    ACP6 = RTC->ACP6;
    /* Calculate 10*PPM */
    //  PPMx10 = (int16_t)(((float)ack_used)*(tmpval-Ti)*(tmpval-Ti)/65536.0 + ACP4);
    PPMx10 = (int16_t)((((float)ack_used) * (tmpval - Ti) * (tmpval - Ti) / 65536.0 + ACP4) * 10);

    if (PPMx10 >= 0) {
        PPMx10 = PPMx10 + 5;
        PPMx10 = PPMx10 / 10;
    } else {
        PPMx10 = PPMx10 - 5;
        PPMx10 = PPMx10 / 10;
    }

    /* Calculate the value of RTC_CAL, RTC_DIV */
    cal_value = (uint32_t)(((PPMx10 * ACP5 / 65536)) + 1);
    div_value = (uint32_t)(PCLK / 2 - (int16_t)((PPMx10 * ACP6) >> 12) - 1);
    /* Write RTC_CAL/RTC_DIV register */
    RTC->DIV = div_value;

    while (RTC->CE & RTC_CE_BSY) {
        if (mode) {
            Delayms_Normal();
        } else {
            Delayms_Wakeup();
        }

        cnt++;
        PMU->WDTCLR = WDTCLR_KEY; //watch dog

        if (cnt > 10) {
            return rtcerr;
        }
    }

    RTC->PWD = RTCPWD_KEY;
    RTC->CE = RTCCE_SETKEY;
    RTC->CAL = cal_value;
    RTC->PWD = RTCPWD_KEY;
    RTC->CE = RTCCE_CLRKEY;
    cnt = 0;

    while (RTC->CE & RTC_CE_BSY) {
        if (mode) {
            Delayms_Normal();
        } else {
            Delayms_Wakeup();
        }

        cnt++;
        PMU->WDTCLR = WDTCLR_KEY; //watch dog

        if (cnt > 10) {
            return rtcerr;
        }
    }

    return succ;
}


/*=========================================================================================\n
* @function_name: Read_Temperature_Normal
* @function_file:
* @描述: 上电读温度 (ADC时钟频率固定6.5536MHzRCH)
* @参数:  result：温度值
* @返回: 0:成功，1：AVCCLV欠压错误 2：RCH未打开错误 3：ANA_ADCCTRL_MTRIG ADC  手动未转换结束错误 4:nvr参数错误 5: PLLL错误 6: RTC忙错误
* @作者:   hjj (2020-06-17)
* @备注:
*-------------------------------------------------------------------------------------------
* @修改人:
* @修改内容:
===========================================================================================*/

uint8_t Read_Temperature_Normal(float* result)  //计算温度
{
    uint8_t i, cnt;
    //uint32_t retval;
    int32_t value;
    int32_t tmp1, tmp2, tmp3;
    int16_t temp_org;
    uint32_t real_temp, mea_temp;
    uint32_t rtc_data1, rtc_data2, rtc_data3, rtc_data4;
    uint32_t checksum;
    int16_t TempDelta;

    /* ADC initialization */
    //    if (ANA->COMPOUT & ANA_COMPOUT_AVCCLV)
    //		{
    //				return avccerr;
    //		}

    if (ANA->REG3 & ANA_REG3_RCHPD) {
        return rcherr;
    }

    cnt = 0;

    while (ANA->ADCCTRL & ANA_ADCCTRL_MTRIG) {
        PMU->WDTCLR = WDTCLR_KEY; //watch dog
        Delayms_Normal();
        cnt++;

        if (cnt > 10) {
            return adcerr;
        }
    }

    ANA->ADCCTRL = 0;
    ANA->ADCCTRL =  ANA_ADCCTRL_CLKDIV_1 + ANA_ADCCTRL_CICSKIP_3 + ANA_ADCCTRL_DSRSEL_512 + 0x0a;
    ANA->REG3 |= ANA_REG3_ADCPDN;

    for (i = 0; i < 3; i++) { /*remove first 3 adc data*/
        cnt = 0;
        ANA->ADCCTRL |= ANA_ADCCTRL_MTRIG;

        /* Waiting Manual ADC conversion done */
        while (ANA->ADCCTRL & ANA_ADCCTRL_MTRIG) {
            Delayms_Normal();
            cnt++;
            PMU->WDTCLR = WDTCLR_KEY; //watch dog

            if (cnt > 10) {
                return adcerr;
            }
        }
    }

    value = 0;

    for (i = 0; i < 7; i++) { /*get the average value of 7 adc data*/
        cnt = 0;
        ANA->ADCCTRL |= ANA_ADCCTRL_MTRIG;

        /* Waiting Manual ADC conversion done */
        while (ANA->ADCCTRL & ANA_ADCCTRL_MTRIG) {
            Delayms_Normal();
            cnt++;
            PMU->WDTCLR = WDTCLR_KEY; //watch dog

            if (cnt > 10) {
                return adcerr;
            }
        }

        value += ANA->ADCDATAA;
    }

    value = value / 7;
    //value = 0x45E1;
    ANA->ADCCTRL = 0;
    ANA->REG3 &= ~ANA_REG3_ADCPDN;
    /* Calculate temperature */
    real_temp = *(NVR_REALTEMP1);
    mea_temp  = *(NVR_MEATEMP1);
    /* Calculate checksum1 */
    checksum = ~(real_temp + mea_temp);

    if (checksum == (*(NVR_TEMP_CHECKSUM1))) { //checksum1 true
        TempDelta = (int16_t)real_temp - (int16_t)mea_temp;
    } else {
        real_temp = *(NVR_REALTEMP2);
        mea_temp  = *(NVR_MEATEMP2);
        /* Calculate checksum2 */
        checksum = ~(real_temp + mea_temp);

        if (checksum == (*(NVR_TEMP_CHECKSUM2))) { //checksum2 true
            TempDelta = (int16_t)real_temp - (int16_t)mea_temp;
        } else {
            return nvrerr;
        }
    }

    rtc_data1 = *(NVR_RTC1_P1_P0);
    rtc_data2 = *(NVR_RTC1_P2);
    rtc_data3 = *(NVR_RTC1_P5_P4);
    rtc_data4 = *(NVR_RTC1_P7_P6);
    /* Calculate checksum1 */
    checksum = ~(rtc_data1 + rtc_data2 + rtc_data3 + rtc_data4);

    if (checksum == (*(NVR_RTC1_PCHECHSUM))) { //checksum1 true
        /* Get information */
        tmp1 = (int16_t)(rtc_data1);
        tmp2 = (int16_t)(rtc_data1 >> 16);
        tmp3 = (int32_t)((int32_t)rtc_data2 + (((int32_t)TempDelta) * 256));
    } else {
        rtc_data1 = *(NVR_RTC2_P1_P0);
        rtc_data2 = *(NVR_RTC2_P2);
        rtc_data3 = *(NVR_RTC2_P5_P4);
        rtc_data4 = *(NVR_RTC2_P7_P6);
        /* Calculate checksum2 */
        checksum = ~(rtc_data1 + rtc_data2 + rtc_data3 + rtc_data4);

        if (checksum == (*(NVR_RTC2_PCHECHSUM))) { //checksum2 true
            tmp1 = (int16_t)(rtc_data1);
            tmp2 = (int16_t)(rtc_data1 >> 16);
            tmp3 = (int32_t)((int32_t)rtc_data2 + (((int32_t)TempDelta) * 256));
        } else {
            /* Get information */
            return nvrerr;
        }
    }

    //tmp1=RTC->ACP0;
    // tmp2=RTC->ACP1;
    //tmp3=RTC->ACP2;
    temp_org = (int16_t)(((tmp1 * ((value * value) >> 16)) + tmp2 * value + tmp3) >> 8);
    *result = temp_org / 256.0;
    return succ;
}

/*=========================================================================================\n
* @function_name: Read_Temperature_Wakeup
* @function_file:
* @描述: 唤醒读温度
* @参数: ADC_CLKSRC：ADC时钟源0 RCH,1 PLLL(PLLL频率必须是6.5536MHz,3.2768MHz,1.6384MHz,0.8192MHz,0.4096MHz); result：温度值
* @返回: 0:成功，1：AVCCLV欠压错误 2：RCH未打开错误 3：ANA_ADCCTRL_MTRIG ADC  手动未转换结束错误 4:nvr参数错误 5: PLLL错误 6: RTC忙错误
* @作者:   hjj (2020-06-17)
* @备注:
*-------------------------------------------------------------------------------------------
* @修改人:
* @修改内容:
===========================================================================================*/

uint8_t Read_Temperature_Wakeup(uint8_t ADC_CLKSRC, float* result)
{
    int16_t value;
    uint8_t cnt, i;
    int32_t tmp1, tmp2, tmp3;
    int16_t temp_org;
    uint32_t real_temp, mea_temp;
    uint32_t rtc_data1, rtc_data2, rtc_data3, rtc_data4;
    uint32_t checksum;
    int16_t TempDelta;
    //        if (ANA->COMPOUT & ANA_COMPOUT_AVCCLV)
    //    	{
    //        	return avccerr;
    //    	}
    cnt = 0;

    while (ANA->ADCCTRL & ANA_ADCCTRL_MTRIG) {
        Delayms_Wakeup();
        cnt++;
        PMU->WDTCLR = WDTCLR_KEY; //watch dog

        if (cnt > 10) {
            return adcerr;
        }
    }

    ANA->ADCCTRL = 0;

    if (ADC_CLKSRC == 0) {
        if (ANA->REG3 & ANA_REG3_RCHPD) {
            return rcherr;
        }

        ANA->ADCCTRL =  ANA_ADCCTRL_CLKDIV_1 + ANA_ADCCTRL_CICSKIP_3 + ANA_ADCCTRL_DSRSEL_64 + 0x0a;
    } else {
        if ((ANA->REG3 & ANA_REG3_PLLLPDN) == 0) {
            return plllerr;
        }

        if ((ANA->REG9 & ANA_REG9_PLLLSEL) <= 1 || (ANA->REG9 & ANA_REG9_PLLLSEL) == 7) {
            return plllerr;
        }

        //if((PMU->CONTROL & PMU_CONTROL_PLLL_SEL) == 1)
        // {
        //     return plllerr;
        //  }
        if ((ANA->COMPOUT & ANA_COMPOUT_LOCKL) == 0) {
            Delayms_Wakeup();

            if ((ANA->COMPOUT & ANA_COMPOUT_LOCKL) == 0) {
                return plllerr;
            }
        }

        ANA->ADCCTRL =  ANA_ADCCTRL_CLKDIV_1 + ANA_ADCCTRL_CICSKIP_3 + ANA_ADCCTRL_DSRSEL_64 + ANA_ADCCTRL_CLKSEL + 0x0a;
    }

    ANA->REG3 |= ANA_REG3_ADCPDN;

    /*---------- Get ADC data ----------*/
    for (i = 0; i < 4; i++) {
        ANA->ADCCTRL |= ANA_ADCCTRL_MTRIG;
        /* Waiting Manual ADC conversion done */
        cnt = 0;

        while (ANA->ADCCTRL & ANA_ADCCTRL_MTRIG) {
            Delayms_Wakeup();
            cnt++;
            PMU->WDTCLR = WDTCLR_KEY; //watch dog

            if (cnt > 10) {
                return adcerr;
            }
        }

        if (i == 3) { /*remove first 3 adc data*/
            value = ANA->ADCDATAA;
        }
    }

    // ANA->ADCCTRL = 0;
    //ANA->REG3 &= ~ANA_REG3_ADCPDN;
    /* Calculate temperature */
    real_temp = *(NVR_REALTEMP1);
    mea_temp  = *(NVR_MEATEMP1);
    /* Calculate checksum1 */
    checksum = ~(real_temp + mea_temp);

    if (checksum == (*(NVR_TEMP_CHECKSUM1))) { //checksum1 true
        TempDelta = (int16_t)real_temp - (int16_t)mea_temp;
    } else {
        real_temp = *(NVR_REALTEMP2);
        mea_temp  = *(NVR_MEATEMP2);
        /* Calculate checksum2 */
        checksum = ~(real_temp + mea_temp);

        if (checksum == (*(NVR_TEMP_CHECKSUM2))) { //checksum2 true
            TempDelta = (int16_t)real_temp - (int16_t)mea_temp;
        } else {
            //TempDelta = 0;
            return nvrerr;
        }
    }

    rtc_data1 = *(NVR_RTC1_P1_P0);
    rtc_data2 = *(NVR_RTC1_P2);
    rtc_data3 = *(NVR_RTC1_P5_P4);
    rtc_data4 = *(NVR_RTC1_P7_P6);
    /* Calculate checksum1 */
    checksum = ~(rtc_data1 + rtc_data2 + rtc_data3 + rtc_data4);

    if (checksum == (*(NVR_RTC1_PCHECHSUM))) { //checksum1 true
        /* Get information */
        tmp1 = (int16_t)(rtc_data1);
        tmp2 = (int16_t)(rtc_data1 >> 16);
        tmp3 = (int32_t)((int32_t)rtc_data2 + (((int32_t)TempDelta) * 256));
    } else {
        rtc_data1 = *(NVR_RTC2_P1_P0);
        rtc_data2 = *(NVR_RTC2_P2);
        rtc_data3 = *(NVR_RTC2_P5_P4);
        rtc_data4 = *(NVR_RTC2_P7_P6);
        /* Calculate checksum2 */
        checksum = ~(rtc_data1 + rtc_data2 + rtc_data3 + rtc_data4);

        if (checksum == (*(NVR_RTC2_PCHECHSUM))) { //checksum2 true
            tmp1 = (int16_t)(rtc_data1);
            tmp2 = (int16_t)(rtc_data1 >> 16);
            tmp3 = (int32_t)((int32_t)rtc_data2 + (((int32_t)TempDelta) * 256));
        } else {
            /* Get information */
            return nvrerr;
        }
    }

    //     tmp1=RTC->ACP0;
    //    tmp2=RTC->ACP1;
    //	tmp3=RTC->ACP2;
    temp_org = (int16_t)(((tmp1 * ((value * value) >> 16)) + tmp2 * value + tmp3) >> 8);
    *result = temp_org / 256.0;

    if (ADC_CLKSRC == 0) {
        //	ANA->ADCCTRL = ANA_ADCCTRL_MCH + ANA_ADCCTRL_CLKDIV_1 + ANA_ADCCTRL_CICSKIP_3 + ANA_ADCCTRL_DSRSEL_64 + 0;
        ANA->ADCCTRL = ANA_ADCCTRL_CLKDIV_1 + ANA_ADCCTRL_CICSKIP_3 + ANA_ADCCTRL_DSRSEL_64 + 0;
    } else {
        //	ANA->ADCCTRL = ANA_ADCCTRL_MCH + ANA_ADCCTRL_CLKDIV_1 + ANA_ADCCTRL_CICSKIP_3 + ANA_ADCCTRL_DSRSEL_64 +ANA_ADCCTRL_CLKSEL + 0;
        ANA->ADCCTRL =  ANA_ADCCTRL_CLKDIV_1 + ANA_ADCCTRL_CICSKIP_3 + ANA_ADCCTRL_DSRSEL_64 + ANA_ADCCTRL_CLKSEL + 0;
    }

    ANA->ADCCTRL |= ANA_ADCCTRL_MTRIG;
    /* Waiting Manual ADC conversion done */
    cnt = 0;

    while (ANA->ADCCTRL & ANA_ADCCTRL_MTRIG) {
        Delayms_Wakeup();
        cnt++;
        PMU->WDTCLR = WDTCLR_KEY; //watch dog

        if (cnt > 10) {
            return adcerr;
        }
    }

    ANA->ADCCTRL = 0;
    ANA->REG3 &= ~ANA_REG3_ADCPDN;
    return succ;
}

/*=========================================================================================\n
* @function_name: CalRTC_Wakeup
* @function_file:
* @描述: 休眠手动温补
* @参数: PCLK：pll_div时钟源 ADC_CLKSRC：ADC时钟源0 RCH,1 PLLL;
* @返回:  0:成功，1：AVCCLV欠压错误 2：RCH未打开错误 3：ANA_ADCCTRL_MTRIG ADC  手动未转换结束错误 4:nvr参数错误 5: PLLL错误 6: RTC忙错误
* @作者:   hjj (2020-06-17)
* @备注:
*-------------------------------------------------------------------------------------------
* @修改人:
* @修改内容:
===========================================================================================*/

uint8_t CalRTC_Wakeup(uint32_t PCLK, uint8_t ADC_CLKSRC)
{
    float tmpval;
    uint8_t status_read;
    uint8_t status_cal;
    status_read = Read_Temperature_Wakeup(ADC_CLKSRC, &tmpval);

    if (status_read == 0) {
        status_cal = CalRTC_REG(PCLK, 0, tmpval);

        if (status_cal == 0) {
            return succ;
        } else {
            return status_cal;
        }
    } else {
        return status_read;
    }
}

/*=========================================================================================\n
* @function_name: CalRTC_Normal
* @function_file:
* @描述: 有电手动温补
* @参数: PCLK：pll_div时钟源 ADC_CLKSRC
* @返回: 0:成功，1：AVCCLV欠压错误 2：RCH未打开错误 3：ANA_ADCCTRL_MTRIG ADC  手动未转换结束错误 4:nvr参数错误 5: PLLL错误 6: RTC忙错误
* @作者:   hjj (2020-06-17)
* @备注:
*-------------------------------------------------------------------------------------------
* @修改人:
* @修改内容:
===========================================================================================*/
uint8_t CalRTC_Normal(uint32_t PCLK)
{
    float tmpval;
    uint8_t status_read;
    uint8_t status_cal;
    status_read = Read_Temperature_Normal(&tmpval);

    if (status_read == 0) {
        status_cal = CalRTC_REG(PCLK, 1, tmpval);

        if (status_cal == 0) {
            return succ;
        } else {
            return status_cal;
        }
    } else {
        return status_read;
    }
}

/*=========================================================================================\n
* @function_name: Delayms_Normal
* @function_file:
* @描述: 上电延时，客户自己做
* @参数: 无
* @返回: 无
* @作者:   hjj (2020-06-17)
* @备注:
*-------------------------------------------------------------------------------------------
* @修改人:
* @修改内容:
===========================================================================================*/
void Delayms_Normal(void)
{
    uint8_t i, j;

    for (j = 0; j < 50; j++) { //  1MS
        for (i = 0; i < 20; i++) {
        }
    }
}

/*=========================================================================================\n
* @function_name: Delayms_Normal
* @function_file:
* @描述: 唤醒延时，客户自己做
* @参数: 无
* @返回: 无
* @作者:   hjj (2020-06-17)
* @备注:
*-------------------------------------------------------------------------------------------
* @修改人:
* @修改内容:
===========================================================================================*/
void Delayms_Wakeup(void)
{
    uint8_t i, j;

    for (j = 0; j < 50; j++) { //   1MS
        for (i = 0; i < 2; i++) {
        }
    }
}


//rtc温度补偿
void rtc_cal(uint8_t type){
	 if(type == 1 && uw_rtc_cal_1ms == 0)// 非低功耗下温补
   {
        CalRTC_Normal(6553600); // 手动温补
				uw_rtc_cal_1ms = RTC_CAL_TIMEOUT;
   }else if(type == 0 && 0x55AA == RTC_WakeUpFlg){//低功耗唤醒温补
				RTC_WakeUpFlg = 0;
				CalRTC_Wakeup(6553600,0);// 唤醒温补
				ENTER_LOW_POWER();       // 进入低功耗
				
	 }

}


