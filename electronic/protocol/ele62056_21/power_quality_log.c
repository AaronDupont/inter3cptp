#include "power_quality_log.h"
#include "datalayer.h"

uint16_t bypass_conut = 0;

uint8_t bypass_over_flag = 0;
uint8_t bypass_start_flag = 1;


//��·�¼��洢
void bypass_evevt_start()
{
    //....................��·ʱ�����ݴ洢(fraud detection log)........................................
    DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_power_quality_index); //��������ֵ

    if(MainData.power_quality_index.power_quality_index_sum > 51)
    {
        // ������ˣ� ������ + 1 �� ���˲�ִ��
        MainData.power_quality_index.power_quality_index_sum = 0;
        MainData.power_quality_index.power_quality_index = 0;
    }

    if(MainData.power_quality_index.power_quality_index == 50)
    {
        // ���������50 �� index�ָ�0 �� sum = 51
        MainData.power_quality_index.power_quality_index = 0;
        MainData.power_quality_index.power_quality_index_sum = 51;
    }

    // ��֮ǰ�� index + 1
    MainData.power_quality_index.power_quality_index++;

    if(MainData.power_quality_index.power_quality_index_sum < 51)
    {
        // ���û���� ������ + 1 �� ���˲�ִ��
        MainData.power_quality_index.power_quality_index_sum++;
    }



    // ����
    power_quality_log_data_t  power_quality_log_posite;

    // ����Э��ʱ��
    transfer_time_2_str();

    // ��·����
    uint8_t bypass_evevt_start_date[26] = {tm_year[0], tm_year[1], tm_year[2], tm_year[3], tm_month[0], tm_month[1], tm_day[0], tm_day[1], 0x30, 0xB1,
                                           tm_hour[0], tm_hour[1], tm_minute[0], tm_minute[1], tm_sec[0], tm_sec[1], 0x30, 0x30, 0x30, 0x30, 0xB7, 0xB8, 0x30, 0x30, 0xC5, 0x41
                                          };


    memcpy(power_quality_log_posite.power_quality_log_data, &bypass_evevt_start_date[0], 26); //д



    power_quality_store_data_write_to_eeprom(MainData.power_quality_index.power_quality_index, (uint8_t*)&power_quality_log_posite, 26);//�洢����

    DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_power_quality_index); //�洢����

}

//��·�¼��洢
void bypass_over()
{
    //....................��·ʱ�����ݴ洢(fraud detection log)........................................
    DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_power_quality_index); //��������ֵ

    if(MainData.power_quality_index.power_quality_index_sum > 51)
    {
        // ������ˣ� ������ + 1 �� ���˲�ִ��
        MainData.power_quality_index.power_quality_index_sum = 0;
        MainData.power_quality_index.power_quality_index = 0;
    }

    if(MainData.power_quality_index.power_quality_index == 50)
    {
        // ���������50 �� index�ָ�0 �� sum = 51
        MainData.power_quality_index.power_quality_index = 0;
        MainData.power_quality_index.power_quality_index_sum = 51;
    }

    // ��֮ǰ�� index + 1
    MainData.power_quality_index.power_quality_index++;

    if(MainData.power_quality_index.power_quality_index_sum < 51)
    {
        // ���û���� ������ + 1 �� ���˲�ִ��
        MainData.power_quality_index.power_quality_index_sum++;
    }

    // ����Э��ʱ��
    transfer_time_2_str();
    // ����
    power_quality_log_data_t  power_quality_log_posite;
    // ��·����
    uint8_t bypass_evevt_start_date[26] = {tm_year[0], tm_year[1], tm_year[2], tm_year[3], tm_month[0], tm_month[1], tm_day[0], tm_day[1], 0x30, 0xB1,
                                           tm_hour[0], tm_hour[1], tm_minute[0], tm_minute[1], tm_sec[0], tm_sec[1], 0x30, 0x30, 0x30, 0x30, 0xB7, 0xB8, 0x30, 0x30, 0xC5, 0x42
                                          };


    memcpy(power_quality_log_posite.power_quality_log_data, &bypass_evevt_start_date[0], 26); //д



    power_quality_store_data_write_to_eeprom(MainData.power_quality_index.power_quality_index, (uint8_t*)&power_quality_log_posite, 26);//�洢����

    DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_power_quality_index); //�洢����

}



/**********************************************************************
**����ԭ��:	void bypass_detection(void)
**��������:	��·���
**��ڲ���:	��
**���ڲ���:	��
**��    ע:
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
            gui_alert_report_Event &=~FLAG_ALERT_BYPASS;

        }


    }
}









