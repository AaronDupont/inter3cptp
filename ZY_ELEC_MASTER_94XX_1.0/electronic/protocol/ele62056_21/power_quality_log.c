#include "power_quality_log.h"
#include "datalayer.h"

uint16_t bypass_conut = 0;

uint8_t bypass_over_flag = 0;
uint8_t bypass_start_flag = 1;
extern volatile uint16_t gui_alert_report_Event;


//旁路事件存储
void bypass_evevt_start()
{
    //....................旁路时间数据存储(fraud detection log)........................................
    DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_power_quality_index); //读出索引值

    if(MainData.power_quality_index.power_quality_index_sum > 51)
    {
        // 如果多了， 总条数 + 1 ， 满了不执行
        MainData.power_quality_index.power_quality_index_sum = 0;
        MainData.power_quality_index.power_quality_index = 0;
    }

    if(MainData.power_quality_index.power_quality_index == 50)
    {
        // 如果条数是50 ， index恢复0 ， sum = 51
        MainData.power_quality_index.power_quality_index = 0;
        MainData.power_quality_index.power_quality_index_sum = 51;
    }

    // 加之前， index + 1
    MainData.power_quality_index.power_quality_index++;

    if(MainData.power_quality_index.power_quality_index_sum < 51)
    {
        // 如果没满， 总条数 + 1 ， 满了不执行
        MainData.power_quality_index.power_quality_index_sum++;
    }



    // 容器
    power_quality_log_data_t  power_quality_log_posite;

    // 计算协议时间
    transfer_time_2_str();

    // 旁路数据
    uint8_t bypass_evevt_start_date[26] = {tm_year[0], tm_year[1], tm_year[2], tm_year[3], tm_month[0], tm_month[1], tm_day[0], tm_day[1], 0x30, 0xB1,
                                           tm_hour[0], tm_hour[1], tm_minute[0], tm_minute[1], tm_sec[0], tm_sec[1], 0x30, 0x30, 0x30, 0x30, 0xB7, 0xB8, 0x30, 0x30, 0xC5, 0x41
                                          };


    memcpy(power_quality_log_posite.power_quality_log_data, &bypass_evevt_start_date[0], 26); //写



    power_quality_store_data_write_to_eeprom(MainData.power_quality_index.power_quality_index, (uint8_t*)&power_quality_log_posite, 26);//存储数据

    DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_power_quality_index); //存储长度

}

//旁路事件存储
void bypass_over()
{
    //....................旁路时间数据存储(fraud detection log)........................................
    DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_power_quality_index); //读出索引值

    if(MainData.power_quality_index.power_quality_index_sum > 51)
    {
        // 如果多了， 总条数 + 1 ， 满了不执行
        MainData.power_quality_index.power_quality_index_sum = 0;
        MainData.power_quality_index.power_quality_index = 0;
    }

    if(MainData.power_quality_index.power_quality_index == 50)
    {
        // 如果条数是50 ， index恢复0 ， sum = 51
        MainData.power_quality_index.power_quality_index = 0;
        MainData.power_quality_index.power_quality_index_sum = 51;
    }

    // 加之前， index + 1
    MainData.power_quality_index.power_quality_index++;

    if(MainData.power_quality_index.power_quality_index_sum < 51)
    {
        // 如果没满， 总条数 + 1 ， 满了不执行
        MainData.power_quality_index.power_quality_index_sum++;
    }

    // 计算协议时间
    transfer_time_2_str();
    // 容器
    power_quality_log_data_t  power_quality_log_posite;
    // 旁路数据
    uint8_t bypass_evevt_start_date[26] = {tm_year[0], tm_year[1], tm_year[2], tm_year[3], tm_month[0], tm_month[1], tm_day[0], tm_day[1], 0x30, 0xB1,
                                           tm_hour[0], tm_hour[1], tm_minute[0], tm_minute[1], tm_sec[0], tm_sec[1], 0x30, 0x30, 0x30, 0x30, 0xB7, 0xB8, 0x30, 0x30, 0xC5, 0x42
                                          };


    memcpy(power_quality_log_posite.power_quality_log_data, &bypass_evevt_start_date[0], 26); //写



    power_quality_store_data_write_to_eeprom(MainData.power_quality_index.power_quality_index, (uint8_t*)&power_quality_log_posite, 26);//存储数据

    DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_power_quality_index); //存储长度

}



/**********************************************************************
**函数原型:	void bypass_detection(void)
**函数作用:	旁路检测
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void bypass_detection(void)
{
    if((uint32_t)(EM_VALUE.D_Phase_parameter.Id * 100) > 100)
    {

        bypass_conut++;

    }
    else
    {

        bypass_conut = 0;
    }

    if(bypass_conut >= 10)
    {


        transfer_time_2_str();

        //....................power quality........................................
        if(bypass_start_flag)
        {
            WDT_Clear();
            bypass_evevt_start();
            bypass_detection_flag = 1;

            bypass_over_flag = 1;

            bypass_start_flag = 0;
            gui_alert_report_Event |= FLAG_ALERT_BYPASS;

        }


    }
    else
    {
        WDT_Clear();

        if(bypass_over_flag)
        {
            transfer_time_2_str();
            //....................power quality........................................
            bypass_over();
            bypass_detection_flag = 0;
            bypass_over_flag = 0;
            bypass_start_flag = 1;
            gui_alert_report_Event &= ~FLAG_ALERT_BYPASS;
        }


    }
}









