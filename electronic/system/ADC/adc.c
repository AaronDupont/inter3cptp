/*****************************************************************************************************
****公司名称：■无锡中仪智能科技有限公司
****文件名称：■adc.c
****摘    要：■电池电压采集模块
******************************************************************************************************/
#include "adc.h"
float bat2_vdd = 0;
float bat3_vdd = 0;
float bat_low = 0;//欠压检测次数

uint8_t battery_voltage[5];
extern volatile uint16_t gui_alert_report_Event;

void GetBat(void)  //电源电压采集模块
{
    int16_t adc_data = 0;
    ADCInitType ADC_InitStruct;
    /* ADC initialization */
    ADC_DeInit();
    ADC_InitStruct.TrigMode = ADC_TRIGMODE_MANUAL;
    ADC_InitStruct.ConvMode = ADC_CONVMODE_SINGLECHANNEL;
    ADC_InitStruct.Channel = ADC_CHANNEL2;
    ADC_InitStruct.ClockDivider = ADC_CLKDIV_4;
    ADC_InitStruct.ClockSource = ADC_CLKSRC_RCH;
    ADC_Init(&ADC_InitStruct);
    ADC_CAPDivisionCmd(ENABLE);
    /* Enable ADC */
    ADC_Cmd(ENABLE);
    /* Starts a manual ADC conversion */
    ADC_StartManual();
    /* Waiting Manual ADC conversion done */
    ADC_WaitForManual();
    adc_data = (int16_t)ADC_GetADCConversionValue(ADC_CHANNEL2);
    /* ADC resource release */
    ADC_DeInit();
    /* Calculate the voltage of channel BATRTC */
    ADC_CalculateVoltage(ADC_3V_BATRTC_CAPDIV, adc_data, &bat2_vdd);
    //bat2_vdd *= 1.038;
    sprintf((char *)battery_voltage, "%.3f", bat2_vdd);
    //uart0_SendBuf(battery_voltage,5);
    //log_print(0X05,"%.2f",bat2_vdd);
}

void ADC_collect(void)
{
    if (uw_Delay_adc_1ms == 0) {
        uw_Delay_adc_1ms = 5000;
        GetBat();

        if (bat2_vdd < 3.00) {//欠压
						bat_low++;
						if(bat_low > 10){//满10次
							EM_SPECIAL.undervoltage = 1;
							battery_icon_flag = 1;
							
						}
            
        }else{//正常
					EM_SPECIAL.undervoltage = 0;
					battery_icon_flag = 0;
					
					if(bat2_vdd >= 3.5){
						product_process(2,1011,1);//检测状态变更
					}
				}
    }
}

///////////////////////////////////////////////////////////////////////////////////////////
//上电事件存储
void standard_evevt_up(void)
{
    //....................上电盖时间数据存储(fraud detection log)........................................
    DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_standard_evevt_index); //读出索引值
    if(MainData.standard_event_index.standard_event_index_sum>51)
		{	// 如果多了， 总条数 + 1 ， 满了不执行
				MainData.standard_event_index.standard_event_index_sum=0;
				MainData.standard_event_index.standard_event_index=0;
		}
	
	
    if (MainData.standard_event_index.standard_event_index == 50) {
        // 如果条数是50 ， index恢复0 ， sum = 51
        MainData.standard_event_index.standard_event_index = 0;
        MainData.standard_event_index.standard_event_index_sum = 51;
    }

    // 加之前， index + 1
    MainData.standard_event_index.standard_event_index++;

    if (MainData.standard_event_index.standard_event_index_sum < 51) {
        // 如果没满， 总条数 + 1 ， 满了不执行
        MainData.standard_event_index.standard_event_index_sum++;
    }

    // 容器
    standard_event_log_data_t  standard_event_log_posite;
		transfer_time_2_str();
		
    // 上电数据
    uint8_t standard_evevt_up_date[26] = {tm_year[0], tm_year[1], tm_year[2], tm_year[3], tm_month[0], tm_month[1], tm_day[0], tm_day[1], 0x30, 0xB4,
                                          tm_hour[0], tm_hour[1], tm_minute[0], tm_minute[1], tm_sec[0], tm_sec[1], 0x30, 0x30, 0x30, 0x30, 0xB7, 0xB8, 0x30, 0x30, 0x30, 0xB2
                                         };
    memcpy(standard_event_log_posite.standard_event_log_data, &standard_evevt_up_date[0], 26); //写
    standard_event_store_data_write_to_eeprom(MainData.standard_event_index.standard_event_index,
                                     (uint8_t*)&standard_event_log_posite, 26);//存储数据
    DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_standard_evevt_index); //存储长度
    gui_alert_report_Event |= FLAG_ALERT_POWER_ON;
}

//下电事件存储
void standard_evevt_down(void)
{
    //....................下电时间数据存储(fraud detection log)........................................
    DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_standard_evevt_index); //读出索引值
    if(MainData.standard_event_index.standard_event_index_sum>51)
		{	// 如果多了， 总条数 + 1 ， 满了不执行
				MainData.standard_event_index.standard_event_index_sum=0;
				MainData.standard_event_index.standard_event_index=0;
		}
	
    if (MainData.standard_event_index.standard_event_index == 50) {
        // 如果条数是50 ， index恢复0 ， sum = 51
        MainData.standard_event_index.standard_event_index = 0;
        MainData.standard_event_index.standard_event_index_sum = 51;
    }

    // 加之前， index + 1
    MainData.standard_event_index.standard_event_index++;

    if (MainData.standard_event_index.standard_event_index_sum < 51) {
        // 如果没满， 总条数 + 1 ， 满了不执行
        MainData.standard_event_index.standard_event_index_sum++;
    }

		 // 下电数据
		transfer_time_2_str();
    // 容器
    standard_event_log_data_t  standard_event_log_posite;
  
    uint8_t standard_evevt_up_date[26] = {tm_year[0], tm_year[1], tm_year[2], tm_year[3], tm_month[0], tm_month[1], tm_day[0], tm_day[1], 0x30, 0xB4,
                                          tm_hour[0], tm_hour[1], tm_minute[0], tm_minute[1], tm_sec[0], tm_sec[1], 0x30, 0x30, 0x30, 0x30, 0xB7, 0xB8, 0x30, 0x30, 0x30, 0xB1
                                         };
    memcpy(standard_event_log_posite.standard_event_log_data, &standard_evevt_up_date[0], 26); //写
    standard_event_store_data_write_to_eeprom(MainData.standard_event_index.standard_event_index,
                                     (uint8_t*)&standard_event_log_posite, 26);//存储数据
    DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_standard_evevt_index); //存储长度
    gui_alert_report_Event &= ~FLAG_ALERT_POWER_ON;
}



// 表上电事件存储 eeprom
void datalayer_event_handler(void)
{

		if(METER_RECOVER_FROM_SLEEP_FLAG == 1)
		{
				METER_RECOVER_FROM_SLEEP_FLAG = 0;		
				standard_evevt_up();
			
		}
		
}


