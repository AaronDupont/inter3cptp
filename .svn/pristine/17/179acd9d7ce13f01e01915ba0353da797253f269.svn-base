#include "main.h"


/*-------------------------------------------------------
函数名：current_reversal_detection
描  述：反向电流检测函数
输  入：无
输  出：无
返回值：无
创建者：Xiaye
调用例程：无
-------------------------------------------------------*/
void current_reversal_detection(void)
{
    // 功率因数小于0 , 出现反向电流
    if ((EM_VALUE.powerfactor < -0.1) && (METER_REVERSE_IAB_FLAG == 0))
    {
        current_reversal_start();
		EM_SPECIAL.current_reversal = 1;
        METER_REVERSE_IAB_FLAG = 1;
        gui_alert_report_Event |= FLAG_ALERT_REVERSE;//上报反向电流事件标志位
    }

    // 功率因数大于0, 正常
    if ((EM_VALUE.powerfactor > 0.1 ) && (METER_REVERSE_IAB_FLAG == 1))
    {
        current_reversal_over();
		EM_SPECIAL.current_reversal = 0;
        METER_REVERSE_IAB_FLAG = 0;
    }
}



/*-------------------------------------------------------
函数名：current_reversal_start
描  述：反向电流开始事件存储函数
输  入：无
输  出：无
返回值：无
创建者：Xiaye
调用例程：无
-------------------------------------------------------*/
void current_reversal_start(void)
{
    current_reverse_err = 1;

    transfer_time_2_str();	// 实时时间bcd码转化成字符串

    if (MainData.power_quality_date.power_quality_index < 1298)
    {
        uint8_t power_quality_data1[] = {tm_year[0], tm_year[1], tm_year[2], tm_year[3], tm_month[0], tm_month[1], tm_day[0], tm_day[1], 0x30, 0x31,
                                         tm_hour[0], tm_hour[1], tm_minute[0], tm_minute[1], tm_sec[0], tm_sec[1], 0x30, 0x30, 0x30, 0x30, 0x37, 0x38, 0x30, 0x30, 0x44, 0x46
                                        };

        for (int i = 0; i < 26; i++, MainData.power_quality_date.power_quality_index++)
        {
            // 将十六进制字符转换为对应的 ASCII 码  30 45
            MainData.power_quality_date.power_quality_data[MainData.power_quality_date.power_quality_index] =
                power_quality_data1[i];
        }
    }
    else
    {
        //防止索引正常累加，数据出现错误
        uint16_t nonZeroCount1 = countNonZeroElements1(MainData.power_quality_date.power_quality_data, 1300, 0x00);

        if (nonZeroCount1 > 1275)
        {
            // 数据存储满了，从1274开始
            MainData.power_quality_date.power_quality_index = 1274;
        }
        else
        {
            MainData.power_quality_date.power_quality_index = nonZeroCount1 - 26;
        }

        // 删除第一条数据
        for (uint32_t i = 0; i < nonZeroCount1 - 26; i++)
        {
            MainData.power_quality_date.power_quality_data[i] = MainData.power_quality_date.power_quality_data[i + 26];
        }

        uint8_t power_quality_data1[] = {tm_year[0], tm_year[1], tm_year[2], tm_year[3], tm_month[0], tm_month[1], tm_day[0], tm_day[1], 0x30, 0x31,
                                         tm_hour[0], tm_hour[1], tm_minute[0], tm_minute[1], tm_sec[0], tm_sec[1], 0x30, 0x30, 0x30, 0x30, 0x37, 0x38, 0x30, 0x30, 0x44, 0x46
                                        };

        for (int i = 0; i < 26; i++, MainData.power_quality_date.power_quality_index++)
        {
            // 将十六进制字符转换为对应的 ASCII 码  30 45
            MainData.power_quality_date.power_quality_data[MainData.power_quality_date.power_quality_index] =
                power_quality_data1[i];
        }
    }

    DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_power_quality);
}


/*-------------------------------------------------------
函数名：current_reversal_over
描  述：反向电流结束事件存储函数
输  入：无
输  出：无
返回值：无
创建者：Xiaye
调用例程：无
-------------------------------------------------------*/
void current_reversal_over(void)
{
    current_reverse_err = 0;

    if (MainData.power_quality_date.power_quality_index < 1298)
    {
        uint8_t power_quality_data1[] = {tm_year[0], tm_year[1], tm_year[2], tm_year[3], tm_month[0], tm_month[1], tm_day[0], tm_day[1], 0x30, 0x31,
                                         tm_hour[0], tm_hour[1], tm_minute[0], tm_minute[1], tm_sec[0], tm_sec[1], 0x30, 0x30, 0x30, 0x30, 0x37, 0x38, 0x30, 0x30, 0x45, 0x33
                                        };

        for (int i = 0; i < 26; i++, MainData.power_quality_date.power_quality_index++)
        {
            // 将十六进制字符转换为对应的 ASCII 码  30 45
            MainData.power_quality_date.power_quality_data[MainData.power_quality_date.power_quality_index] =
                power_quality_data1[i];
        }
    }
    else
    {
        //防止索引正常累加，数据出现错误
        uint16_t nonZeroCount1 = countNonZeroElements1(MainData.power_quality_date.power_quality_data, 1300, 0x00);

        if (nonZeroCount1 > 1275)
        {
            // 数据存储满了，从1274开始
            MainData.power_quality_date.power_quality_index = 1274;
        }
        else
        {
            MainData.power_quality_date.power_quality_index = nonZeroCount1 - 26;
        }

        // 删除第一条数据
        for (uint32_t i = 0; i < nonZeroCount1 - 26; i++)
        {
            MainData.power_quality_date.power_quality_data[i] = MainData.power_quality_date.power_quality_data[i + 26];
        }

        uint8_t power_quality_data1[] = {tm_year[0], tm_year[1], tm_year[2], tm_year[3], tm_month[0], tm_month[1], tm_day[0], tm_day[1], 0x30, 0x31,
                                         tm_hour[0], tm_hour[1], tm_minute[0], tm_minute[1], tm_sec[0], tm_sec[1], 0x30, 0x30, 0x30, 0x30, 0x37, 0x38, 0x30, 0x30, 0x45, 0x33
                                        };

        for (int i = 0; i < 26; i++, MainData.power_quality_date.power_quality_index++)
        {
            // 将十六进制字符转换为对应的 ASCII 码  30 45
            MainData.power_quality_date.power_quality_data[MainData.power_quality_date.power_quality_index] =
                power_quality_data1[i];
        }
    }

    DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_power_quality);
}
