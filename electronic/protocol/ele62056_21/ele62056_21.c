#include "ele62056_21.h"
#include "usart.h"
#include "timer.h"
#include "main.h"
#include "debug.h"
#include "datalayer.h"
#include <ctype.h>



DLMS62056_rx_t DLMS62056_rx = {0};  //临时接收数据初始化
uint8_t DLMS62056_response[2] = {0}; //应答数据初始化
DLMS62056_data_read_t DLMS62056_data_read = {0}; //读数据初始化
DLMS62056_data_write_t DLMS62056_data_write = {0}; //写数据初始化
password_write_t password_write = {0}; //密码数据初始化
uint8_t DLMS62056_USART_RX_BUF[DLMS62056_USART_REC_LEN] = {0x00}; //接收缓存数组
uint16_t DLMS62056_USART_RX_STA = 0; //接收数据个数初始化
DLMS62056_process_t DLMS62056_process = DLMS62056_PROCESS_NULL; //62056协议过程状态
DLMS62056_demand_register_t DLMS62056_demand_register = DLMS62056_demand_NULL; //demand_register执行状态
LINK_STA_t LINK_STA = LINK_STA0; //建立连接状态


int load_profile_remain_items = 0; //load_profile写入前的个数
uint8_t first_scroll_flag = 0; //第一屏滚动屏幕设置标志
uint8_t first_manual_flag = 0; //第二屏非滚动屏幕设置标志
extern volatile uint16_t gui_alert_report_Event;



void secret_init_setting(void)
{
    memset(&MainData.password_setting, 0, sizeof(MainData.password_setting));
    uint8_t password_init[8] = {0xB1, 0xB2, 0x33, 0xB4, 0x35, 0x36, 0xB7, 0xB8};
    memcpy(&MainData.password_setting.password_level1, &password_init[0], 8);
    memcpy(&MainData.password_setting.password_level2, &password_init[0], 8);
    memcpy(&MainData.password_setting.password_level3, &password_init[0], 8);
    DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_SECRET_SETTING);
    //DataLayer_operation(MAINDATA_READ,DATALAYER_OPERATION_SECRET_SETTING);


}


bool calendar_init_setting(void)
{
    //周期费率
    //name
    memset(&MainData.calendar_setting, 0, sizeof(MainData.calendar_setting));
    WDT_Clear();
    uint8_t season_name_init[2] = {0x30, 0x33};
    memcpy(&MainData.calendar_setting.calendar_setting_name, &season_name_init[0], 2);

    uint8_t season_init[32] = {0x33, 0x30, 0x33, 0xB1, 0xC6, 0xC6, 0xC6, 0xC6, 0x30, 0x35, 0xB1, 0xB4, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xB8, 0x30, 0x30, 0x30, 0x30, 0x30, 0x33, 0x30, 0x33, 0xB1};
    memcpy(&MainData.calendar_setting.calendar_setting_season, &season_init[0], 32);

    //week
    uint8_t week_init[18] = {0x33, 0x30, 0x33, 0xB1, 0x30, 0xB1, 0x30, 0xB1, 0x30, 0xB1, 0x30, 0xB1, 0x30, 0xB1, 0x30, 0xB1, 0x30, 0xB1};
    memcpy(&MainData.calendar_setting.calendar_setting_week, &week_init[0], 18);
    WDT_Clear();
    //day
    uint8_t day_init[38] = {0x30, 0xB1, 0x30, 0xB7, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0xB1, 0xB1, 0xB1, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0xB2, 0xB1, 0x36, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x33};
    memcpy(&MainData.calendar_setting.calendar_setting_day1, &day_init[0], 38);

    //end
    memset(MainData.calendar_setting.calendar_setting_end, 0, 24);
    uint8_t calendar_end_init[24] = {0x30, 0xB7, 0xC5, 0xB1, 0x30, 0xB1, 0xB1, 0x33, 0x30, 0xB4, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0xB8, 0x30, 0x30, 0x30, 0xC6, 0xC6};
    memcpy(&MainData.calendar_setting.calendar_setting_end, &calendar_end_init[0], 24);
    DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_calendar_setting);
    DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_calendar_setting);

    if(MainData.calendar_setting.calendar_setting_name[1] == 0x33
            && MainData.calendar_setting.calendar_setting_season[0] == 0x33
            && MainData.calendar_setting.calendar_setting_season[31] == 0xB1
            && MainData.calendar_setting.calendar_setting_week[0] == 0x33
            && MainData.calendar_setting.calendar_setting_week[17] == 0xB1
            && MainData.calendar_setting.calendar_setting_day1[0] == 0x30
            && MainData.calendar_setting.calendar_setting_day1[37] == 0x33
            && MainData.calendar_setting.calendar_setting_end[0] == 0x30
            && MainData.calendar_setting.calendar_setting_end[23] == 0xC6)
    {

        return true;
    }
    else
    {
        return false;
    }
}

bool demand_init_setting(void)
{
    memset(&MainData.demad_register, 0, sizeof(MainData.demad_register));
    uint8_t demad_register_init[2] = {0xB1, 0x35};
    memcpy(&MainData.demad_register.period_data, &demad_register_init[0], 2);
    WDT_Clear();

    uint8_t number_register_init[1] = {0xB1};
    memcpy(&MainData.demad_register.number_of_period_data, &number_register_init[0], 1);
    DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_DEMAND_REGISTER);
    DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_DEMAND_REGISTER);

    if(MainData.demad_register.number_of_period_data[0] == 0xB1
            && MainData.demad_register.period_data[1] == 0x35)
    {
        return true;
    }
    else
    {
        return false;
    }

}


bool end_of_billing_init_setting(void)
{
    memset(MainData.end_of_billing.end_of_billing_data, 0, 24);
    uint8_t end_of_billing_init[24] = {0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0x30, 0xB1, 0xC6, 0xC6, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x30};
    memcpy(&MainData.end_of_billing.end_of_billing_data, &end_of_billing_init[0], 24);
    DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_end_of_billing);
    DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_end_of_billing);

    //初始化验证
    if(MainData.end_of_billing.end_of_billing_data[0] == 0xC6
            && MainData.end_of_billing.end_of_billing_data[23] == 0x30 )
    {

        return true;
    }
    else
    {
        return false;
    }

}

bool clock_init_setting(void)
{
    //clock
    WDT_Clear();
    memset(&MainData.time_clock.clock_data, 0, sizeof(MainData.time_clock.clock_data));
    uint8_t Dynamic_local_year[2];
    sprintf((char *)Dynamic_local_year, "%02d", ByteBCD2HEX(MainData.mytmstruct.tm_year));

    uint8_t Dynamic_local_mon[2];
    sprintf((char *)Dynamic_local_mon, "%02d", ByteBCD2HEX(MainData.mytmstruct.tm_mon));

    uint8_t Dynamic_local_mday[2];
    sprintf((char *)Dynamic_local_mday, "%02d", ByteBCD2HEX(MainData.mytmstruct.tm_mday));

    uint8_t Dynamic_local_hour[2];
    sprintf((char *)Dynamic_local_hour, "%02d", ByteBCD2HEX(MainData.mytmstruct.tm_hour));

    uint8_t Dynamic_local_min[2];
    sprintf((char *)Dynamic_local_min, "%02d", ByteBCD2HEX(MainData.mytmstruct.tm_min));

    uint8_t Dynamic_local_sec[2];
    sprintf((char *)Dynamic_local_sec, "%02d", ByteBCD2HEX(MainData.mytmstruct.tm_sec));
    uint8_t time_init_clock[24] = {0xB2, 0x30, Dynamic_local_year[0], Dynamic_local_year[1], Dynamic_local_mon[0], Dynamic_local_mon[1], Dynamic_local_mday[0], Dynamic_local_mday[1], 0x30, 0xB2,
                                   Dynamic_local_hour[0], Dynamic_local_hour[1], Dynamic_local_min[0], Dynamic_local_min[1], Dynamic_local_sec[0], Dynamic_local_sec[1],
                                   0x30, 0x30, 0x30, 0xB1, 0xB2, 0x30, 0x30, 0x30
                                  };
    memcpy(&MainData.time_clock.clock_data, &time_init_clock[0], 24);
    DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_CLOCK);
    DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_CLOCK);

    if(MainData.time_clock.clock_data[0] == 0xB2
            && MainData.time_clock.clock_data[23] == 0x30 )
    {

        return true;
    }
    else
    {

        return false;
    }
}

void cover_init_setting(void)
{
    //上下盖
    memset(&MainData.cover_open_numbers, 0, sizeof(MainData.cover_open_numbers));
    uint8_t terminal_top_cover_close_init[2] = {0x30, 0x30};
    memcpy(&MainData.cover_open_numbers.terminal_box_open_number, terminal_top_cover_close_init, 2); //终端盖开盖次数初始化
    memcpy(&MainData.cover_open_numbers.merter_cover_open_number, terminal_top_cover_close_init, 2); //top开盖次数初始化
    DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_cover_open_numbers);
    memset(&MainData.cover1_open.terminal_date_time, 0x00, 16); //主盖第一次开盖时间清零
    memset(&MainData.cover2_open.top_date_time, 0x00, 16); //尾盖第一次开盖时间清零
    DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_cover1_open);
    DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_cover2_open);
}

void three_phase_para_init1(void)
{
    WDT_Clear();
    demand_init_setting();
    calendar_init_setting(); //周期费率初始化设置
    WDT_Clear();
    end_of_billing_init_setting();
    WDT_Clear();

}

void three_phase_para_init2(void)
{

    WDT_Clear();
    clock_init_setting();
    //上下盖
    cover_init_setting();
    load_profile_period = 60;		//load_profile时间设置初始化
    WDT_Clear();
    secret_init_setting();


}


void three_phase_para_init3(void)
{
    WDT_Clear();
    billing_default_config_init();//初始化为默认bill_config
}



void three_phase_para_init4(void)
{
    WDT_Clear();
    loadprofile_configure_init_setting();
}
void three_phase_para_init5(void)
{
    WDT_Clear();
    menu_scroll_default_init();//屏幕自动滚屏初始化
    WDT_Clear();
    menu_display_default_init();//屏幕菜单初始化
}




uint8_t init_process = 0;

void dlms62056_para_power_on_init(void)
{
    for(int i = 0; i < 3; i++) //连续读三次验证
    {
        DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_power_up_para_init_flag);
    }


    if(MainData.power_up_para_init_flag != 0x88 )
    {
        if(init_process == 0)
        {
            //第一次初始化
            clear_measure_para_show(1);					//上电初始化中
            init_process = 1;//锁定状态
            uint8_t is_succ;

            MainData.billing_month = 0;//初始billing月份
            DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_billing_month);
            MainData.production_mode = 0;//初始化生成模式
            DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_productmode_configure);

            WDT_Clear();

            if(demand_init_setting() == false) //需量初始化
            {
                is_succ = 0;
            }

            WDT_Clear();

            if(calendar_init_setting() == false) //周期费率初始化设置
            {
                is_succ = 0;
            }

            WDT_Clear();

            if(end_of_billing_init_setting() == false) //结算时间
            {
                is_succ = 0;
            }

            WDT_Clear();

            if(clock_init_setting() == false) //时钟
            {
                is_succ = 0;
            }

            WDT_Clear();
            cover_init_setting();//开关盖
            WDT_Clear();
            secret_init_setting();//密码
            WDT_Clear();

            if(billing_default_config_init() == false) //初始化为默认bill_config
            {
                is_succ = 0;
            }

            WDT_Clear();

            while (loadprofile_configure_init_setting() == false)// loadprofile初始化
            {
                is_succ = 0;
                WDT_Clear();
            }


            while (menu_scroll_default_init() == false)// 屏幕自动滚屏初始化
            {
                is_succ = 0;
                WDT_Clear();
            }


            while (menu_display_default_init() == false)// 屏幕菜单初始化
            {
                is_succ = 0;
                WDT_Clear();
            }

            is_succ = 1;//参数初始化成功


            //第一次初始化上电时间
            RTC_TimeTypeDef Time_Struct;
            RTC_GetTime(&Time_Struct);

            Time_Struct.Year    = 0x25;
            Time_Struct.Month   = 0x01;
            Time_Struct.Date    = 0x01;
            Time_Struct.Hours   = 0x00;
            Time_Struct.Minutes = 0x00;
            Time_Struct.Seconds = 0x00;
            Time_Struct.WeekDay = 0x03;
            RTC_SetTime(&Time_Struct);


            WDT_Clear();

            if(MainData.em_data.reactive_energy_QI_total_power < 0.01)
            {
                MainData.em_data.reactive_energy_QI_total_power = 0;
                MainData.em_data.reactive_energy_QI_rate1_power = 0;
                MainData.em_data.reactive_energy_QI_rate2_power = 0;
                MainData.em_data.reactive_energy_QI_rate3_power = 0;
                MainData.em_data.reactive_energy_QI_rate4_power = 0;
            }

            if(MainData.em_data.reactive_energy_QII_total_power < 0.01)
            {
                MainData.em_data.reactive_energy_QII_total_power = 0;
                MainData.em_data.reactive_energy_QII_rate1_power = 0;
                MainData.em_data.reactive_energy_QII_rate2_power = 0;
                MainData.em_data.reactive_energy_QII_rate3_power = 0;
                MainData.em_data.reactive_energy_QII_rate4_power = 0;
            }

            if(MainData.em_data.reactive_energy_QIII_total_power < 0.01)
            {
                MainData.em_data.reactive_energy_QIII_total_power = 0;
                MainData.em_data.reactive_energy_QIII_rate1_power = 0;
                MainData.em_data.reactive_energy_QIII_rate2_power = 0;
                MainData.em_data.reactive_energy_QIII_rate3_power = 0;
                MainData.em_data.reactive_energy_QIII_rate4_power = 0;
            }

            if(MainData.em_data.reactive_energy_QIV_total_power < 0.01)
            {
                MainData.em_data.reactive_energy_QIV_total_power = 0;
                MainData.em_data.reactive_energy_QIV_rate2_power = 0;
                MainData.em_data.reactive_energy_QIV_rate3_power = 0;
                MainData.em_data.reactive_energy_QIV_rate4_power = 0;
            }


            if(MainData.em_data.positive_active_total_power < 0.01)
            {
                MainData.em_data.positive_active_total_power = 0;
                MainData.em_data.positive_active_rate1_power = 0;
                MainData.em_data.positive_active_rate2_power = 0;
                MainData.em_data.positive_active_rate3_power = 0;
                MainData.em_data.positive_active_rate4_power = 0;
            }

            if(MainData.em_data.opositive_active_total_power < 0.01)
            {
                MainData.em_data.opositive_active_total_power = 0;
                MainData.em_data.opositive_active_rate1_power = 0;
                MainData.em_data.opositive_active_rate2_power = 0;
                MainData.em_data.opositive_active_rate3_power = 0;
                MainData.em_data.opositive_active_rate4_power = 0;
            }

            if(MainData.em_data.positive_reactive_total_power < 0.01)
            {
                MainData.em_data.positive_reactive_total_power = 0;
                MainData.em_data.positive_reactive_rate1_power = 0;
                MainData.em_data.positive_reactive_rate2_power = 0;
                MainData.em_data.positive_reactive_rate3_power = 0;
                MainData.em_data.positive_reactive_rate4_power = 0;
            }

            if(MainData.em_data.opositive_reactive_total_power < 0.01)
            {
                MainData.em_data.opositive_reactive_total_power = 0;
                MainData.em_data.opositive_reactive_rate1_power = 0;
                MainData.em_data.opositive_reactive_rate2_power = 0;
                MainData.em_data.opositive_reactive_rate3_power = 0;
                MainData.em_data.opositive_reactive_rate4_power = 0;
            }

            WDT_Clear();

            if(is_succ == 1) //初始化成功
            {
                MainData.power_up_para_init_flag = 0x88;//写入一个标记值
                DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_power_up_para_init_flag);
                DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_power_up_para_init_flag);

                if(MainData.power_up_para_init_flag != 0x88) //写入失败则再写入一次
                {
                    MainData.power_up_para_init_flag = 0x88;//写入一个标记值
                    DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_power_up_para_init_flag);
                }

                init_process = 1;
                NVIC_SystemReset();//重新启动
            }
            else
            {
                init_process = 0;
            }
        }
    }

}

void change_setting_event(void)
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
    uint8_t bypass_evevt_start_date[26] = {tm_year[0], tm_year[1], tm_year[2], tm_year[3], tm_month[0], tm_month[1], tm_day[0], tm_day[1], 0x30, 0x35,
                                           tm_hour[0], tm_hour[1], tm_minute[0], tm_minute[1], tm_sec[0], tm_sec[1], 0x30, 0x30, 0x30, 0x30, 0xB7, 0xB8, 0x30, 0x30, 0x30, 0x35
                                          };

    memcpy(power_quality_log_posite.power_quality_log_data, &bypass_evevt_start_date[0], 26); //写

    power_quality_store_data_write_to_eeprom(MainData.power_quality_index.power_quality_index, (uint8_t*)&power_quality_log_posite, 26);//存储数据
    DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_power_quality_index); //存储长度

}



void dlms62056_event_clear(void)
{
    if(standard_event_reset_flag)
    {
        if(standard_event_count == 0)
        {
            standard_event_reset();//事件清零
            standard_event_reset_flag = 0;
        }
        else
        {
            standard_event_count--;
        }

    }


    if(fraud_event_reset_flag)
    {
        if(fraud_event_count == 0)
        {
            fraud_event_reset();//事件清零
            fraud_event_reset_flag = 0;
        }
        else
        {
            fraud_event_count--;
        }

    }

    if(power_quality_event_reset_flag)
    {
        if(power_quality_event_count == 0)
        {
            power_quality_event_reset();//事件清零
            power_quality_event_reset_flag = 0;
        }
        else
        {
            power_quality_event_count--;
        }

    }

    if(clear_event_record_flag)
    {
        if(clear_event_record_count == 0)
        {
            clear_event_record();//清除事件记录
            clear_event_record_flag = 0;
        }
        else
        {
            clear_event_record_count--;
        }

    }



}


// 合并两个ASCII码为一个16进制数
unsigned char mergeToHex(char char1, char char2)
{
    // 将字符 '1' 到 '9' 转换为对应的数字值，左移4位
    unsigned char hex = (char1 - '0') << 4;

    // 将字符 'A' 到 'F' 转换为对应的数字值，并与上一步结果进行按位或操作
    if (char2 >= 'A' && char2 <= 'F')
    {
        hex |= char2 - 'A' + 10;
    }
    // 将字符 '0' 到 '9' 转换为对应的数字值，并与上一步结果进行按位或操作
    else if (char2 >= '0' && char2 <= '9')
    {
        hex |= char2 - '0';
    }

    return hex;
}

// 将十六进制转换为二进制
void hexToBinary(int hex, char *binary)
{
    int i = 0;

    while (hex > 0)
    {
        binary[i++] = hex % 2 + '0';
        hex /= 2;
    }

    // 补齐到8位
    while (i < 8)
    {
        binary[i++] = '0';
    }

    binary[i] = '\0';
    // 翻转字符串
    int start = 0, end = i - 1;

    while (start < end)
    {
        char temp = binary[start];
        binary[start] = binary[end];
        binary[end] = temp;
        start++;
        end--;
    }
}

// 修改二进制的第一个位
void modifyFirstBit(char *binary)
{
    binary[0] = '0';
}

// 将二进制转换为ASCII
char binaryToAscii(char *binary)
{
    int decimal = 0;

    for (int i = 0; i < 8; i++)
    {
        decimal = decimal * 2 + (binary[i] - '0');
    }

    return (char)decimal;
}


//uint8_t HEX_ToBinary_ToAscii_strtol_TOHEX(uint8_t hex1, uint8_t hex2)
//{
//    char binary1[9], binary2[9];
//    hexToBinary(hex1, binary1);
//    hexToBinary(hex2, binary2);
//    modifyFirstBit(binary1);
//    modifyFirstBit(binary2);
//    char ascii1 = binaryToAscii(binary1);  //ascii1  1
//    char ascii2 = binaryToAscii(binary2);  //ascii1  A    printf("ASCII of Binary 1: %c\n", ascii1);
//    char char1 = ascii1;
//    char char2 = ascii2;
//    // 合并为16进制数
//    unsigned char mergedHex = mergeToHex(char1, char2);   // 1A  //printf("%X", mergedHex); 输出十六进制数
//    char hexString[3]; // 2 个字符用来存储十六进制数，再加一个终止符
//    // 使用 sprintf 将十六进制数转换为字符串
//    sprintf(hexString, "%02X",
//            mergedHex); // %02X 表示至少使用两位十六进制表示，不足补 0  printf("转换后的字符串为: %s\n", hexString);
//    char *hex = hexString; // 十六进制字符串 "1A"
//    long decimal;
//    decimal = strtol(hex, NULL,
//                     16); // 使用 strtol 将十六进制数转换为十进制数  printf("转换后的十进制数为: %ld\n", decimal); 结果是：26
//    char decimalString[3]; // 存储十进制数的字符串
//    sprintf(decimalString, "%ld", decimal);  // 将十进制数转换为字符串
//    sprintf(hexString, "0x%s", decimalString);  //将十进制字符串添加前缀0x  printf("转换后的字符串为: %s\n", hexString);
//    int hexValue; // 存储转换后的十六进制数
//    sscanf(hexString, "%x", &hexValue); // 将十六进制字符串转换为十六进制数
//    return hexValue;
//}


//元素替换
void replaceElements(uint8_t array[], uint8_t size, uint8_t oldValue, uint8_t newValue)
{
    for (int i = 0; i < size; i++)
    {
        if (array[i] == oldValue)
        {
            array[i] = newValue;
        }
    }
}


void outputVariable(uint8_t *data, uint8_t length, uint8_t type)
{
    uint8_t sendbuff[300] = {START_BYTE1, START_BYTE2}; // 输出起始字节
    uint8_t BCCbuff[300];
    int i = 0;

    WDT_Clear();

    for (int j = 2; j < FIXED_DATA_LENGTH; j++)   // 输出固定长度的数据
    {
        sendbuff[j] = 0x30;
    }

    sendbuff[FIXED_DATA_LENGTH] = START_VARIABLE_DATA; // 寻找不定长数据的起始位置

    WDT_Clear();

    for (i = 0; i < length; i++)   // 输出不固定长度的数据
    {
        sendbuff[i  + FIXED_DATA_LENGTH + 1] = data[i];
    }

    sendbuff[FIXED_DATA_LENGTH + length + 1] = END_BYTE3;

    if(type == 0)
    {
        sendbuff[FIXED_DATA_LENGTH + length + 2] = END_BYTE2;
    }
    else
    {
        sendbuff[FIXED_DATA_LENGTH + length + 2] = END_BYTE1;
    }


    WDT_Clear();

    for (int j = 2, k = 0; j < (FIXED_DATA_LENGTH + length + 3); j++, k++)
    {
        BCCbuff[k] = sendbuff[j];
    }

    WDT_Clear();
    sendbuff[FIXED_DATA_LENGTH + length + 3] = tra_or(BCCbuff, (1 + FIXED_DATA_LENGTH + length));
    //sendbuff[FIXED_DATA_LENGTH + length + 4] = '\0';
    uart0_SendBuf(sendbuff, (1 + FIXED_DATA_LENGTH + length + 3));
    uart1_sendbuf(sendbuff, (1 + FIXED_DATA_LENGTH + length + 3));
    uart2_sendbuf(sendbuff, (1 + FIXED_DATA_LENGTH + length + 3));
    memset(sendbuff, 0, sizeof(sendbuff) / sizeof(sendbuff[0]));
    memset(BCCbuff, 0, sizeof(BCCbuff) / sizeof(BCCbuff[0]));

}


//0x03
void outputVariableData(uint8_t *data, uint8_t length)
{
//    uint8_t sendbuff[300] = {START_BYTE1, START_BYTE2}; // 输出起始字节
//    uint8_t BCCbuff[300];
//    int i = 0;
//
//		WDT_Clear();
//    for (int j = 2; j < FIXED_DATA_LENGTH; j++) { // 输出固定长度的数据
//        sendbuff[j] = 0x30;
//    }

//    sendbuff[FIXED_DATA_LENGTH] = START_VARIABLE_DATA; // 寻找不定长数据的起始位置
//
//		WDT_Clear();
//    for (i = 0; i < length; i++) { // 输出不固定长度的数据
//        sendbuff[i  + FIXED_DATA_LENGTH + 1] = data[i];
//    }
//
//		WDT_Clear();
//    sendbuff[FIXED_DATA_LENGTH + length + 1] = END_BYTE3;
//    sendbuff[FIXED_DATA_LENGTH + length + 2] = END_BYTE2;
//
//		WDT_Clear();
//    for (int j = 2, k = 0; j < (FIXED_DATA_LENGTH + length + 3); j++, k++) {
//        BCCbuff[k] = sendbuff[j];
//    }
//
//		WDT_Clear();
//    sendbuff[FIXED_DATA_LENGTH + length + 3] = tra_or(BCCbuff, (1 + FIXED_DATA_LENGTH + length));
//		//sendbuff[FIXED_DATA_LENGTH + length + 4] = '\0';
//    uart0_SendBuf(sendbuff, (1 + FIXED_DATA_LENGTH + length + 3));
//    uart1_sendbuf(sendbuff, (1 + FIXED_DATA_LENGTH + length + 3));
//		memset(sendbuff,0,sizeof(sendbuff)/sizeof(sendbuff[0]));
//		memset(BCCbuff,0,sizeof(BCCbuff)/sizeof(BCCbuff[0]));
    outputVariable(data, length, 0);
}

//0x84
void outputVariableData1(uint8_t *data, uint8_t length)
{
//    uint8_t sendbuff[300] = {START_BYTE1, START_BYTE2}; // 输出起始字节
//    uint8_t BCCbuff[300];
//    int i = 0;

//    for (int j = 2; j < FIXED_DATA_LENGTH; j++) { // 输出固定长度的数据
//        sendbuff[j] = 0x30;
//    }

//    sendbuff[FIXED_DATA_LENGTH] = START_VARIABLE_DATA; // 寻找不定长数据的起始位置

//    for (i = 0; i < length; i++) { // 输出不固定长度的数据
//        sendbuff[i  + FIXED_DATA_LENGTH + 1] = data[i];
//    }

//    sendbuff[FIXED_DATA_LENGTH + length + 1] = END_BYTE3;
//    sendbuff[FIXED_DATA_LENGTH + length + 2] = END_BYTE1;

//    for (int j = 2, k = 0; j < (FIXED_DATA_LENGTH + length + 3); j++, k++) {
//        BCCbuff[k] = sendbuff[j];
//    }
//
//    sendbuff[FIXED_DATA_LENGTH + length + 3] = tra_or(BCCbuff, (1 + FIXED_DATA_LENGTH + length));
//		//sendbuff[FIXED_DATA_LENGTH + length + 4] = '\0';
//    uart0_SendBuf(sendbuff, (1 + FIXED_DATA_LENGTH + length + 3));
//    uart1_sendbuf(sendbuff, (1 + FIXED_DATA_LENGTH + length + 3));
//		memset(sendbuff,0,sizeof(sendbuff)/sizeof(sendbuff[0]));
//		memset(BCCbuff,0,sizeof(BCCbuff)/sizeof(BCCbuff[0]));
    outputVariable(data, length, 1);
}



//0x03
void outputVariable2(uint8_t *data, uint8_t length, uint8_t type)
{
    uint8_t sendbuff[300] = {START_BYTE1, START_BYTE2, START_VARIABLE_DATA}; // 输出起始字节
    uint8_t BCCbuff[300];

    for (int i = 0; i < length; i++)   // 输出不固定长度的数据
    {
        sendbuff[i + 3] = data[i];
    }

    sendbuff[length + 3] = END_BYTE3;

    if(type == 0)
    {
        sendbuff[length + 4] = END_BYTE2;
    }
    else if(type == 1)
    {
        sendbuff[length + 4] = END_BYTE1;
    }


    for (int j = 2, k = 0; j < (length + 5); j++, k++)
    {
        BCCbuff[k] = sendbuff[j];
    }

    sendbuff[length + 5] = tra_or(BCCbuff, (3 + length));
    //sendbuff[length + 6] = '\0';
    uart0_SendBuf(sendbuff, (length + 6));
    uart1_sendbuf(sendbuff, (length + 6));
    uart2_sendbuf(sendbuff, (length + 6));
    memset(sendbuff, 0, sizeof(sendbuff) / sizeof(sendbuff[0]));
    memset(BCCbuff, 0, sizeof(BCCbuff) / sizeof(BCCbuff[0]));
}

//0x03
void outputVariableData2(uint8_t *data, uint8_t length)
{
//    uint8_t sendbuff[300] = {START_BYTE1, START_BYTE2, START_VARIABLE_DATA}; // 输出起始字节
//    uint8_t BCCbuff[300];

//    for (int i = 0; i < length; i++) { // 输出不固定长度的数据
//        sendbuff[i + 3] = data[i];
//    }

//    sendbuff[length + 3] = END_BYTE3;
//    sendbuff[length + 4] = END_BYTE2;

//    for (int j = 2, k = 0; j < (length + 5); j++, k++) {
//        BCCbuff[k] = sendbuff[j];
//    }

//    sendbuff[length + 5] = tra_or(BCCbuff, (3 + length));
//		//sendbuff[length + 6] = '\0';
//    uart0_SendBuf(sendbuff, (length + 6));
//    uart1_sendbuf(sendbuff, (length + 6));
//		memset(sendbuff,0,sizeof(sendbuff)/sizeof(sendbuff[0]));
//		memset(BCCbuff,0,sizeof(BCCbuff)/sizeof(BCCbuff[0]));
    outputVariable2(data, length, 0);
}

//0x84
void outputVariableData3(uint8_t *data, uint8_t length)
{
//    uint8_t sendbuff[300] = {START_BYTE1, START_BYTE2, START_VARIABLE_DATA}; // 输出起始字节
//    uint8_t BCCbuff[300];
//
//		WDT_Clear();
//    for (int i = 0; i < length; i++) { // 输出不固定长度的数据
//        sendbuff[i + 3] = data[i];
//    }

//    sendbuff[length + 3] = END_BYTE3;
//    sendbuff[length + 4] = END_BYTE1;
//
//		WDT_Clear();
//    for (int j = 2, k = 0; j < (length + 5); j++, k++) {
//        BCCbuff[k] = sendbuff[j];
//    }

//		WDT_Clear();
//    sendbuff[length + 5] = tra_or(BCCbuff, (3 + length));
//		//sendbuff[length + 6] = '\0';
//    uart0_SendBuf(sendbuff, (length + 6));
//    uart1_sendbuf(sendbuff, (length + 6));
//		memset(sendbuff,0,sizeof(sendbuff)/sizeof(sendbuff[0]));
//		memset(BCCbuff,0,sizeof(BCCbuff)/sizeof(BCCbuff[0]));
    outputVariable2(data, length, 1);

}

//两个指定元素之间元素的个数
int countElementsBetweenValues(uint8_t array[], uint8_t startValue, uint8_t endValue, uint8_t arraySize)
{
    int startIdx = -1;
    int endIdx = -1;
    int start_to_end_count = 0;

    // Find the index of the startValue
    for (int i = 0; i < arraySize; i++)
    {
        if (array[i] == startValue)
        {
            startIdx = i;
            break;
        }
    }

    // Find the index of the endValue
    for (int i = startIdx + 1; i < arraySize; i++)
    {
        if (array[i] == endValue)
        {
            endIdx = i;
            break;
        }
    }

    // Calculate the count of elements between startValue and endValue
    if (startIdx != -1 && endIdx != -1)
    {
        start_to_end_count = endIdx - startIdx - 1;
    }

    return start_to_end_count;
}

void DLMS62056_write_response()
{
    uint8_t DLMS62056_response[3] = {0xFF, 0x06};
    uart0_SendBuf(DLMS62056_response, 2);
    uart2_sendbuf(DLMS62056_response, 2);
    uart1_sendbuf(DLMS62056_response, 2);
}


//计算数组中非零元素个数
int countNonZeroElements(uint8_t arr[], int size, uint8_t stopValue)
{
    int non_zero_count = 0;

    for (int i = 0; i < size; i++)
    {
        //Delay_ms(5);
        if (arr[i] == stopValue)
        {
            break; // 遇到停止值时停止循环
        }

        if (arr[i] != stopValue)
        {
            non_zero_count++;
        }
    }

    return non_zero_count;
}



//对billing_config数据进行分页获取
// action:执行动作 0：不发送数据 只获取数据 ，1：获取数据且发送数据,2:回复06数据
void get_billing_config_pagedata(int page, int *totalpage, int action)
{

    // 构建分页参数结构体实例
    PageConfig bill_page_config =
    {
        .dataSizePerItem = 22,
        .dataItemsPerPage = 10,
        .maxTotalItems = 36
    };

    void *newData;
    int newDataSize;
    int totalPages = 0;

    if(action == 0) //计算总页数
    {
        int data_size = strlen((char *)MainData.billing_configure.billing_configure_data);

        if(( data_size < bill_page_config.dataSizePerItem))   //长度不满足
        {
            *totalpage = -1;
            return;
        }
        else
        {
            int totalItems = data_size / bill_page_config.dataSizePerItem;
            int totalPages = totalItems / bill_page_config.dataItemsPerPage;

            if (totalItems % bill_page_config.dataItemsPerPage != 0)
            {
                totalPages++;
            }

            *totalpage = totalPages;
        }

        return;
    }

    getPageData(MainData.billing_configure.billing_configure_data, page, bill_page_config, &newData, &newDataSize, &totalPages);

    *totalpage = totalPages;//得到总页数

    if(newDataSize == -1) //数量不满足
    {
        *totalpage = -1;
    }

    if (newData != NULL)
    {
        if(action == 1) //发送数据动作
        {
            outputVariableData(newData, newDataSize);//向串口回复第一条数据
        }
        else if(action == 2)
        {
            outputVariableData3(newData, newDataSize);//回复06数据
        }

        free(newData);
    }
}


//对menu scroll数据进行分页获取
// action:执行动作 0：不发送数据 只获取数据 ，1：获取数据且发送数据,2:回复06数据 type:0,1,2,3
//void get_menu_scroll_config_pagedata(int page,int *totalpage,int action,int type) {
//
//    // 构建分页参数结构体实例
//    PageConfig menu_scroll_page_config = {
//      .dataSizePerItem = 22,
//      .dataItemsPerPage = 10,
//      .maxTotalItems = 10
//    };
//
//    void *newData = NULL;
//    int newDataSize = 0;
//		int totalPages = 0;
//		int data_size;
//
//		if(action == 0){//计算总页数
//			if(type == 0){
//				data_size = strlen((char *)MainData.scroll_display_configure.scroll_display_configure_data);
//			}else if(type == 1){
//				data_size = strlen((char *)MainData.scroll_display_configure.scroll_display_configure_data1);
//			}else if(type == 2){
//				data_size = strlen((char *)MainData.scroll_display_configure.scroll_display_configure_data2);
//			}else if(type == 3){
//				data_size = strlen((char *)MainData.scroll_display_configure.scroll_display_configure_data3);
//			}
//
//
//
//			if(( data_size < menu_scroll_page_config.dataSizePerItem))  {//长度不满足
//				*totalpage = -1;
//				return;
//			}else{
//				int totalItems = data_size / menu_scroll_page_config.dataSizePerItem;
//				int totalPages = totalItems / menu_scroll_page_config.dataItemsPerPage;
//				if (totalItems % menu_scroll_page_config.dataItemsPerPage!= 0) {
//						totalPages++;
//				}
//				*totalpage = totalPages;
//			}
//			return;
//		}
//
//		if(type == 0){
//			getPageData(MainData.scroll_display_configure.scroll_display_configure_data, page, menu_scroll_page_config, &newData, &newDataSize,&totalPages);
//		}else if(type == 1){
//			getPageData(MainData.scroll_display_configure.scroll_display_configure_data1, page, menu_scroll_page_config, &newData, &newDataSize,&totalPages);
//		}else if(type == 2){
//			getPageData(MainData.scroll_display_configure.scroll_display_configure_data2, page, menu_scroll_page_config, &newData, &newDataSize,&totalPages);
//		}else if(type == 3){
//			getPageData(MainData.scroll_display_configure.scroll_display_configure_data3, page, menu_scroll_page_config, &newData, &newDataSize,&totalPages);
//		}
//
//
//		*totalpage = totalPages;//得到总页数
//
//		if(newDataSize == -1){//数量不满足
//			*totalpage = -1;
//		}

//    if (newData!= NULL) {
//				if(action == 1){//发送数据动作
//					outputVariableData(newData, newDataSize);//向串口回复第一条数据
//				}else if(action ==2){
//					outputVariableData3(newData, newDataSize);//回复06数据
//				}
//        free(newData);
//    }
//}



// 定义存储十进制数的数组
int Dec_Obs[7];
int Dec_Obs_End[1];
void hex_to_dec_read(void)
{
    // 掩码
    unsigned char mask = 0x7F;
    uint8_t read_control_code[16];

    for (int i = 2; i < 18; i++)
    {
        read_control_code[i - 2] = DLMS62056_data_read.control_code[i]  & mask; // 将最高位置为0
    }

    int num_values = sizeof(read_control_code) / sizeof(read_control_code[0]);
    // 创建字符数组以存储 ASCII 文本
    char text[num_values + 1];

    // 将十六进制数转换为对应的 ASCII 字符
    for (int i = 0; i < num_values; i++)
    {
        sprintf(&text[i], "%c", read_control_code[i]);
    }

    text[num_values] = '\0'; // 在字符串末尾添加终止符
    // 将 ASCII 文本中的每两个字符组合成一个新的16进制数
    uint8_t new_hex_values[num_values / 2];

    for (int i = 0; i < num_values; i += 2)
    {
        char sub_str[3] = {text[i], text[i + 1], '\0'}; // 直接构造字符串
        sscanf(sub_str, "%2hhx", &new_hex_values[i / 2]); // 读取为十六进制数
    }

    // 将十六进制数转换为十进制数并存储在数组 a 中
    for (int i = 0; i < 7; i++)
    {
        Dec_Obs[i] = new_hex_values[i]; // 直接赋值，十六进制数对应的十进制数
    }

    Dec_Obs_End[0] = new_hex_values[7];
    //					     log_print(0X05,"Dec_Obs:  %d",Dec_Obs[0]);
    //log_print(0X05,"Dec_Obs:  %d",Dec_Obs[1]);
    //log_print(0X05,"Dec_Obs:  %d",Dec_Obs[2]);
    //log_print(0X05,"Dec_Obs:  %d",Dec_Obs[3]);
    //log_print(0X05,"Dec_Obs:  %d",Dec_Obs[4]);
    //log_print(0X05,"Dec_Obs:  %d",Dec_Obs[5]);
    //log_print(0X05,"Dec_Obs:  %d",Dec_Obs[6]);
    //log_print(0X05,"Dec_Obs_End:  %d",Dec_Obs_End[0]);
}

void hex_to_dec_write(void)
{
    // 掩码
    unsigned char mask = 0x7F;
    uint8_t write_control_code[16];

    for (int i = 2; i < 18; i++)
    {
        write_control_code[i - 2] = DLMS62056_data_write.control_code[i]  & mask; // 将最高位置为0
    }

    int num_values = sizeof(write_control_code) / sizeof(write_control_code[0]);
    // 创建字符数组以存储 ASCII 文本
    char text[num_values + 1];

    // 将十六进制数转换为对应的 ASCII 字符
    for (int i = 0; i < num_values; i++)
    {
        sprintf(&text[i], "%c", write_control_code[i]);
    }

    text[num_values] = '\0'; // 在字符串末尾添加终止符
    // 将 ASCII 文本中的每两个字符组合成一个新的16进制数
    uint8_t new_hex_values[num_values / 2];

    for (int i = 0; i < num_values; i += 2)
    {
        char sub_str[3] = {text[i], text[i + 1], '\0'}; // 直接构造字符串
        sscanf(sub_str, "%2hhx", &new_hex_values[i / 2]); // 读取为十六进制数
    }

    // 将十六进制数转换为十进制数并存储在数组 a 中
    for (int i = 0; i < 7; i++)
    {
        Dec_Obs[i] = new_hex_values[i]; // 直接赋值，十六进制数对应的十进制数
    }

    Dec_Obs_End[0] = new_hex_values[7];
    //					     log_print(0X05,"Dec_Obs:  %d",Dec_Obs[0]);
    //log_print(0X05,"Dec_Obs:  %d",Dec_Obs[1]);
    //log_print(0X05,"Dec_Obs:  %d",Dec_Obs[2]);
    //log_print(0X05,"Dec_Obs:  %d",Dec_Obs[3]);
    //log_print(0X05,"Dec_Obs:  %d",Dec_Obs[4]);
    //log_print(0X05,"Dec_Obs:  %d",Dec_Obs[5]);
    //log_print(0X05,"Dec_Obs:  %d",Dec_Obs[6]);
    //log_print(0X05,"Dec_Obs_End:  %d",Dec_Obs_End[0]);
}




void meter_serial_number(void)
{
    int meter_info_nonZeroCount = countNonZeroElements(MainData.meter_info.meter_num, 10, 0x00);

    //int meter_info_nonZeroCount = strlen((char *)MainData.meter_info.meter_num);
    if(meter_info_nonZeroCount < 10)
    {
        uint8_t meter_info_init[10] = {0xB2, 0x35, 0x35, 0xB3, 0x30, 0x30, 0x30, 0x30, 0x30, 0xB1};
        outputVariableData(meter_info_init, 0);
    }
    else
    {
        uint8_t nuberData[] = {MainData.meter_info.meter_num[0], MainData.meter_info.meter_num[1], MainData.meter_info.meter_num[2], MainData.meter_info.meter_num[3],
                               MainData.meter_info.meter_num[4], MainData.meter_info.meter_num[5], MainData.meter_info.meter_num[6], MainData.meter_info.meter_num[7],
                               MainData.meter_info.meter_num[8], MainData.meter_info.meter_num[9]
                              };
        uint8_t nuberDataLength = sizeof(nuberData) / sizeof(nuberData[0]);
        outputVariableData(nuberData, nuberDataLength);
    }

}



void firmware_version(void)
{
    uint8_t firmvare_versionData[] = {0x56, 0x31, 0x2e, 0x31, 0x2e, 0x30};//V1.1.0
		    //uint8_t firmvare_versionData[] = {0x56, 0x31, 0x2e, 0x30, 0x2e,0x31,0x30};//V1.0.10


    uint8_t firmvare_versionDataLength = sizeof(firmvare_versionData) / sizeof(firmvare_versionData[0]);
    outputVariableData(firmvare_versionData, firmvare_versionDataLength);
}


void currently_active_tarriff(void)
{
    uint8_t active_tarriff[1] = {0};

    if (Tariff == 1)
    {
        active_tarriff[0] = 0xB1;
    }
    else if (Tariff == 2)
    {
        active_tarriff[0] = 0xB2;
    }
    else if (Tariff == 3)
    {
        active_tarriff[0] = 0x33;
    }
    else if (Tariff == 4)
    {
        active_tarriff[0] = 0xB4;
    }
    else
    {
        active_tarriff[0] = 0xB1;
    }

    uint8_t tariffData[] = {active_tarriff[0]};
    outputVariableData(tariffData, 1);
}


void local_time(void)
{
    transfer_time_2_str();
    uint8_t local_time[8] = {tm_hour[0], tm_hour[1], tm_minute[0], tm_minute[1], tm_sec[0], tm_sec[1],
                             0x30, 0x30
                            };
    outputVariableData(local_time, 8);
}

void local_date(void)
{
    transfer_time_2_str();
    uint8_t local_date[10] = {tm_year[0], tm_year[1], tm_year[2], tm_year[3], tm_month[0], tm_month[1], tm_day[0], tm_day[1],
                              0x30, 0x36
                             };
    outputVariableData(local_date, 10);
}

void terminal_cover_open_number(void)
{
    int terminal_cover_open_nonZeroCount = countNonZeroElements(MainData.cover_open_numbers.merter_cover_open_number, 2, 0x00);

    //int terminal_cover_open_nonZeroCount = strlen((char *)MainData.cover_open_numbers.merter_cover_open_number);
    if(terminal_cover_open_nonZeroCount < 2)
    {
        uint8_t terminal_cover_open_init[] = {0x30};
        outputVariableData(terminal_cover_open_init, 1);
    }
    else
    {
        if (MainData.cover_open_numbers.terminal_box_open_number[0] == 0x30)
        {
            uint8_t box_open_Data[] = {MainData.cover_open_numbers.terminal_box_open_number[1]};
            outputVariableData(box_open_Data, 1);
        }
        else
        {
            uint8_t box_open_Data[] = {MainData.cover_open_numbers.terminal_box_open_number[0], MainData.cover_open_numbers.terminal_box_open_number[1]};
            outputVariableData(box_open_Data, 2);
        }
    }
}

void magnetic_field_detected(void)
{
    uint8_t magnetic_field_detected_data[] = {0x30};
    outputVariableData(magnetic_field_detected_data, 0);
}

void meter_cover_open_number(void)
{
    int meter_cover_open_nonZeroCount = countNonZeroElements(MainData.cover_open_numbers.merter_cover_open_number, 2, 0x00);

    //int meter_cover_open_nonZeroCount = strlen((char *)MainData.cover_open_numbers.merter_cover_open_number);
    if(meter_cover_open_nonZeroCount < 2)
    {
        uint8_t cover_open_Data_init[] = {0x30};
        outputVariableData(cover_open_Data_init, 1);
    }
    else
    {
        if (MainData.cover_open_numbers.merter_cover_open_number[0] == 0x30)
        {
            uint8_t cover_open_Data[] = {MainData.cover_open_numbers.merter_cover_open_number[1]};
            outputVariableData(cover_open_Data, 1);
        }
        else
        {
            uint8_t cover_open_Data[] = {MainData.cover_open_numbers.merter_cover_open_number[0], MainData.cover_open_numbers.merter_cover_open_number[1]};
            outputVariableData(cover_open_Data, 2);
        }
    }


}


void first_terminal_cover_open(void)
{
    uint8_t First_cover_open1_Data[] = {MainData.cover1_open.terminal_date_time[0], MainData.cover1_open.terminal_date_time[1], MainData.cover1_open.terminal_date_time[2], MainData.cover1_open.terminal_date_time[3], MainData.cover1_open.terminal_date_time[4], MainData.cover1_open.terminal_date_time[5],
                                        MainData.cover1_open.terminal_date_time[6], MainData.cover1_open.terminal_date_time[7], MainData.cover1_open.terminal_date_time[8], MainData.cover1_open.terminal_date_time[9], MainData.cover1_open.terminal_date_time[10], MainData.cover1_open.terminal_date_time[11],
                                        MainData.cover1_open.terminal_date_time[12], MainData.cover1_open.terminal_date_time[13], MainData.cover1_open.terminal_date_time[14], MainData.cover1_open.terminal_date_time[15], 0x30, 0x30, 0x30, 0xB1, 0XB2, 0x30, 0x30, 0x30
                                       };   //

    uint8_t First_cover_open1_DataLength = sizeof(First_cover_open1_Data) / sizeof(First_cover_open1_Data[0]);
    outputVariableData(First_cover_open1_Data, First_cover_open1_DataLength);



}


void first_top_cover_open(void)
{

    uint8_t First_cover_open2_Data[] = {MainData.cover2_open.top_date_time[0], MainData.cover2_open.top_date_time[1], MainData.cover2_open.top_date_time[2], MainData.cover2_open.top_date_time[3], MainData.cover2_open.top_date_time[4], MainData.cover2_open.top_date_time[5], MainData.cover2_open.top_date_time[6], MainData.cover2_open.top_date_time[7],
                                        MainData.cover2_open.top_date_time[8], MainData.cover2_open.top_date_time[9], MainData.cover2_open.top_date_time[10], MainData.cover2_open.top_date_time[11], MainData.cover2_open.top_date_time[12], MainData.cover2_open.top_date_time[13], MainData.cover2_open.top_date_time[14], MainData.cover2_open.top_date_time[15],
                                        0x30, 0x30, 0x30, 0xB1, 0XB2, 0x30, 0x30, 0x30
                                       };   //
    uint8_t First_cover_open2_DataLength = sizeof(First_cover_open2_Data) / sizeof(First_cover_open2_Data[0]);
    outputVariableData(First_cover_open2_Data, First_cover_open2_DataLength);


}


void nominal_voltage(void)
{
    uint8_t voltage_Data[] = {0xB2, 0xB2, 0x30, 0x2E, 0x30, 0x30, 0x30, 0xAA, 0x56};
    uint8_t voltage_DataLength = sizeof(voltage_Data) / sizeof(voltage_Data[0]);
    outputVariableData(voltage_Data, voltage_DataLength);
}

void nominal_current(void)
{
    uint8_t current_Data[] = {0x35, 0x2E, 0x30, 0x30, 0x30, 0xAA, 0x41};
    uint8_t current_DataLength = sizeof(current_Data) / sizeof(current_Data[0]);
    outputVariableData(current_Data, current_DataLength);
}

void meter_frequency(void)
{
    uint8_t frequency_Data[] = {0x35, 0x30, 0xAA, 0x48, 0xFA};
    uint8_t frequency_DataLength = sizeof(frequency_Data) / sizeof(frequency_Data[0]);
    outputVariableData(frequency_Data, frequency_DataLength);
}

void max_current(void)
{
    uint8_t Max_current_Data[] = {0x36, 0x30, 0x2E, 0x30, 0x30, 0x30, 0xAA, 0x41};
    uint8_t Max_current_DataLength = sizeof(Max_current_Data) / sizeof(Max_current_Data[0]);
    outputVariableData(Max_current_Data, Max_current_DataLength);
}

void meter_constant_active(void)
{
    uint8_t metrological_led_current_Data[] = {0xB4, 0x30, 0x30};
    uint8_t metrological_led_current_DataLength = sizeof(metrological_led_current_Data) / sizeof(
            metrological_led_current_Data[0]);
    outputVariableData(metrological_led_current_Data, metrological_led_current_DataLength);
}

void meter_constant_reactive(void)
{
    uint8_t metrological_led_current_Data[] = {0xB4, 0x30, 0x30};
    uint8_t metrological_led_current_DataLength = sizeof(metrological_led_current_Data) / sizeof(
            metrological_led_current_Data[0]);
    outputVariableData(metrological_led_current_Data, metrological_led_current_DataLength);
}


void max_demand1(void)
{
    uint8_t Max_demand1[12] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x2E, 0x30, 0x30, 0x30, 0xAA, 0x4B, 0xD7};
    uint8_t Max_demand_date[24] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
                                   0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30
                                  };

    switch (Dec_Obs_End[0])
    {
        case 02:
            outputVariableData(Max_demand1, 12);
            break;

        case 05:
            outputVariableData(Max_demand_date, 24);
            break;
    }
}


void max_demand1_rate1(void)
{
    uint8_t Max_demand1[12] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x2E, 0x30, 0x30, 0x30, 0xAA, 0x4B, 0xD7};
    uint8_t Max_demand_date[24] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
                                   0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30
                                  };

    switch (Dec_Obs_End[0])
    {
        case 02:
            outputVariableData(Max_demand1, 12);
            break;

        case 05:
            outputVariableData(Max_demand_date, 24);
            break;
    }
}

void max_demand1_rate2(void)
{
    uint8_t Max_demand1[12] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x2E, 0x30, 0x30, 0x30, 0xAA, 0x4B, 0xD7};
    uint8_t Max_demand_date[24] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
                                   0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30
                                  };

    switch (Dec_Obs_End[0])
    {
        case 02:
            outputVariableData(Max_demand1, 12);
            break;

        case 05:
            outputVariableData(Max_demand_date, 24);
            break;
    }
}

void max_demand1_rate3(void)
{
    uint8_t Max_demand1[12] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x2E, 0x30, 0x30, 0x30, 0xAA, 0x4B, 0xD7};
    uint8_t Max_demand_date[24] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
                                   0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30
                                  };

    switch (Dec_Obs_End[0])
    {
        case 02:
            outputVariableData(Max_demand1, 12);
            break;

        case 05:
            outputVariableData(Max_demand_date, 24);
            break;
    }
}

void max_demand1_rate4(void)
{
    uint8_t Max_demand1[12] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x2E, 0x30, 0x30, 0x30, 0xAA, 0x4B, 0xD7};
    uint8_t Max_demand_date[24] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
                                   0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30
                                  };

    switch (Dec_Obs_End[0])
    {
        case 02:
            outputVariableData(Max_demand1, 12);
            break;

        case 05:
            outputVariableData(Max_demand_date, 24);
            break;
    }
}


void max_demand2(void)
{
    uint8_t Max_demand1[12] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x2E, 0x30, 0x30, 0x30, 0xAA, 0x4B, 0xD7};
    uint8_t Max_demand_date[24] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
                                   0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30
                                  };

    switch (Dec_Obs_End[0])
    {
        case 02:
            outputVariableData(Max_demand1, 12);
            break;

        case 05:
            outputVariableData(Max_demand_date, 24);
            break;
    }
}


void max_demand2_rate1(void)
{
    uint8_t Max_demand1[12] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x2E, 0x30, 0x30, 0x30, 0xAA, 0x4B, 0xD7};
    uint8_t Max_demand_date[24] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
                                   0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30
                                  };

    switch (Dec_Obs_End[0])
    {
        case 02:
            outputVariableData(Max_demand1, 12);
            break;

        case 05:
            outputVariableData(Max_demand_date, 24);
            break;
    }
}

void max_demand2_rate2(void)
{
    uint8_t Max_demand1[12] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x2E, 0x30, 0x30, 0x30, 0xAA, 0x4B, 0xD7};
    uint8_t Max_demand_date[24] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
                                   0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30
                                  };

    switch (Dec_Obs_End[0])
    {
        case 02:
            outputVariableData(Max_demand1, 12);
            break;

        case 05:
            outputVariableData(Max_demand_date, 24);
            break;
    }
}

void max_demand2_rate3(void)
{
    uint8_t Max_demand1[12] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x2E, 0x30, 0x30, 0x30, 0xAA, 0x4B, 0xD7};
    uint8_t Max_demand_date[24] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
                                   0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30
                                  };

    switch (Dec_Obs_End[0])
    {
        case 02:
            outputVariableData(Max_demand1, 12);
            break;

        case 05:
            outputVariableData(Max_demand_date, 24);
            break;
    }
}

void max_demand2_rate4(void)
{
    uint8_t Max_demand1[12] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x2E, 0x30, 0x30, 0x30, 0xAA, 0x4B, 0xD7};
    uint8_t Max_demand_date[24] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
                                   0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30
                                  };

    switch (Dec_Obs_End[0])
    {
        case 02:
            outputVariableData(Max_demand1, 12);
            break;

        case 05:
            outputVariableData(Max_demand_date, 24);
            break;
    }
}


void max_demand3(void)
{
    uint8_t Max_demand1[12] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x2E, 0x30, 0x30, 0x30, 0xAA, 0x4B, 0xD7};
    uint8_t Max_demand_date[24] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
                                   0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30
                                  };

    switch (Dec_Obs_End[0])
    {
        case 02:
            outputVariableData(Max_demand1, 12);
            break;

        case 05:
            outputVariableData(Max_demand_date, 24);
            break;
    }
}


void max_demand3_rate1(void)
{
    uint8_t Max_demand1[12] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x2E, 0x30, 0x30, 0x30, 0xAA, 0x4B, 0xD7};
    uint8_t Max_demand_date[24] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
                                   0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30
                                  };

    switch (Dec_Obs_End[0])
    {
        case 02:
            outputVariableData(Max_demand1, 12);
            break;

        case 05:
            outputVariableData(Max_demand_date, 24);
            break;
    }
}

void max_demand3_rate2(void)
{
    uint8_t Max_demand1[12] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x2E, 0x30, 0x30, 0x30, 0xAA, 0x4B, 0xD7};
    uint8_t Max_demand_date[24] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
                                   0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30
                                  };

    switch (Dec_Obs_End[0])
    {
        case 02:
            outputVariableData(Max_demand1, 12);
            break;

        case 05:
            outputVariableData(Max_demand_date, 24);
            break;
    }
}

void max_demand3_rate3(void)
{
    uint8_t Max_demand1[12] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x2E, 0x30, 0x30, 0x30, 0xAA, 0x4B, 0xD7};
    uint8_t Max_demand_date[24] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
                                   0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30
                                  };

    switch (Dec_Obs_End[0])
    {
        case 02:
            outputVariableData(Max_demand1, 12);
            break;

        case 05:
            outputVariableData(Max_demand_date, 24);
            break;
    }
}

void max_demand3_rate4(void)
{
    uint8_t Max_demand1[12] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x2E, 0x30, 0x30, 0x30, 0xAA, 0x4B, 0xD7};
    uint8_t Max_demand_date[24] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
                                   0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30
                                  };

    switch (Dec_Obs_End[0])
    {
        case 02:
            outputVariableData(Max_demand1, 12);
            break;

        case 05:
            outputVariableData(Max_demand_date, 24);
            break;
    }
}


void max_demand4(void)
{
    uint8_t Max_demand1[12] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x2E, 0x30, 0x30, 0x30, 0xAA, 0x4B, 0xD7};
    uint8_t Max_demand_date[24] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
                                   0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30
                                  };

    switch (Dec_Obs_End[0])
    {
        case 02:
            outputVariableData(Max_demand1, 12);
            break;

        case 05:
            outputVariableData(Max_demand_date, 24);
            break;
    }
}


void max_demand4_rate1(void)
{
    uint8_t Max_demand1[12] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x2E, 0x30, 0x30, 0x30, 0xAA, 0x4B, 0xD7};
    uint8_t Max_demand_date[24] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
                                   0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30
                                  };

    switch (Dec_Obs_End[0])
    {
        case 02:
            outputVariableData(Max_demand1, 12);
            break;

        case 05:
            outputVariableData(Max_demand_date, 24);
            break;
    }
}

void max_demand4_rate2(void)
{
    uint8_t Max_demand1[12] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x2E, 0x30, 0x30, 0x30, 0xAA, 0x4B, 0xD7};
    uint8_t Max_demand_date[24] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
                                   0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30
                                  };

    switch (Dec_Obs_End[0])
    {
        case 02:
            outputVariableData(Max_demand1, 12);
            break;

        case 05:
            outputVariableData(Max_demand_date, 24);
            break;
    }
}

void max_demand4_rate3(void)
{
    uint8_t Max_demand1[12] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x2E, 0x30, 0x30, 0x30, 0xAA, 0x4B, 0xD7};
    uint8_t Max_demand_date[24] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
                                   0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30
                                  };

    switch (Dec_Obs_End[0])
    {
        case 02:
            outputVariableData(Max_demand1, 12);
            break;

        case 05:
            outputVariableData(Max_demand_date, 24);
            break;
    }
}

void max_demand4_rate4(void)
{
    uint8_t Max_demand1[12] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x2E, 0x30, 0x30, 0x30, 0xAA, 0x4B, 0xD7};
    uint8_t Max_demand_date[24] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
                                   0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30
                                  };

    switch (Dec_Obs_End[0])
    {
        case 02:
            outputVariableData(Max_demand1, 12);
            break;

        case 05:
            outputVariableData(Max_demand_date, 24);
            break;
    }
}

void pre_1st_max_demand1(void)    //previous 1st max demand
{
    uint8_t Max_demand1[12] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x2E, 0x30, 0x30, 0x30, 0xAA, 0x4B, 0xD7};
    uint8_t Max_demand_date[24] = {0x35, 0x30, 0xB2, 0xB2, 0x30, 0x30, 0xB2, 0x30, 0x35, 0xB2, 0x30, 0xB2, 0x30, 0x30, 0xB2, 0x30, 0xC6, 0x39, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6};

    switch (Dec_Obs_End[0])
    {
        case 02:
            outputVariableData(Max_demand1, 12);
            break;

        case 03:
            outputVariableData(Max_demand1, 12);
            break;

        case 05:
            outputVariableData(Max_demand_date, 24);
            break;
    }
}

void pre_1st_max_demand1_rate1(void)    //previous 1st max demand
{
    uint8_t Max_demand1[12] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x2E, 0x30, 0x30, 0x30, 0xAA, 0x4B, 0xD7};
    uint8_t Max_demand_date[24] = {0x35, 0x30, 0xB2, 0xB2, 0x30, 0x30, 0xB2, 0x30, 0x35, 0xB2, 0x30, 0xB2, 0x30, 0x30, 0xB2, 0x30, 0xC6, 0x39, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6};

    switch (Dec_Obs_End[0])
    {
        case 02:
            outputVariableData(Max_demand1, 12);
            break;

        case 03:
            outputVariableData(Max_demand1, 12);
            break;

        case 05:
            outputVariableData(Max_demand_date, 24);
            break;
    }
}

void pre_1st_max_demand1_rate2(void)    //previous 1st max demand
{
    uint8_t Max_demand1[12] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x2E, 0x30, 0x30, 0x30, 0xAA, 0x4B, 0xD7};
    uint8_t Max_demand_date[24] = {0x35, 0x30, 0xB2, 0xB2, 0x30, 0x30, 0xB2, 0x30, 0x35, 0xB2, 0x30, 0xB2, 0x30, 0x30, 0xB2, 0x30, 0xC6, 0x39, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6};

    switch (Dec_Obs_End[0])
    {
        case 02:
            outputVariableData(Max_demand1, 12);
            break;

        case 03:
            outputVariableData(Max_demand1, 12);
            break;

        case 05:
            outputVariableData(Max_demand_date, 24);
            break;
    }
}

void pre_1st_max_demand1_rate3(void)    //previous 1st max demand
{
    uint8_t Max_demand1[12] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x2E, 0x30, 0x30, 0x30, 0xAA, 0x4B, 0xD7};
    uint8_t Max_demand_date[24] = {0x35, 0x30, 0xB2, 0xB2, 0x30, 0x30, 0xB2, 0x30, 0x35, 0xB2, 0x30, 0xB2, 0x30, 0x30, 0xB2, 0x30, 0xC6, 0x39, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6};

    switch (Dec_Obs_End[0])
    {
        case 02:
            outputVariableData(Max_demand1, 12);
            break;

        case 03:
            outputVariableData(Max_demand1, 12);
            break;

        case 05:
            outputVariableData(Max_demand_date, 24);
            break;
    }
}

void pre_1st_max_demand1_rate4(void)    //previous 1st max demand
{
    uint8_t Max_demand1[12] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x2E, 0x30, 0x30, 0x30, 0xAA, 0x4B, 0xD7};
    uint8_t Max_demand_date[24] = {0x35, 0x30, 0xB2, 0xB2, 0x30, 0x30, 0xB2, 0x30, 0x35, 0xB2, 0x30, 0xB2, 0x30, 0x30, 0xB2, 0x30, 0xC6, 0x39, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6};

    switch (Dec_Obs_End[0])
    {
        case 02:
            outputVariableData(Max_demand1, 12);
            break;

        case 03:
            outputVariableData(Max_demand1, 12);
            break;

        case 05:
            outputVariableData(Max_demand_date, 24);
            break;
    }
}

void active_energy1(void)
{
    uint8_t active_energy1[] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x2E, 0x30, 0x30, 0xAA, 0x4B, 0xD7, 0xE8};
    outputVariableData(active_energy1, 13);
}

void active_energy1_rate1(void)
{
    uint8_t active_energy1[] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x2E, 0x30, 0x30, 0xAA, 0x4B, 0xD7, 0xE8};
    outputVariableData(active_energy1, 13);
}

void active_energy1_rate2(void)
{
    uint8_t active_energy1[] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x2E, 0x30, 0x30, 0xAA, 0x4B, 0xD7, 0xE8};
    outputVariableData(active_energy1, 13);
}

void active_energy1_rate3(void)
{
    uint8_t active_energy1[] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x2E, 0x30, 0x30, 0xAA, 0x4B, 0xD7, 0xE8};
    outputVariableData(active_energy1, 13);
}

void active_energy1_rate4(void)
{
    uint8_t active_energy1[] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x2E, 0x30, 0x30, 0xAA, 0x4B, 0xD7, 0xE8};
    outputVariableData(active_energy1, 13);
}


void voltage_L1(void)
{
    uint8_t Dynamic_voltage_L1[8];
    sprintf((char *)Dynamic_voltage_L1, "%.3f", EM_VALUE.A_Phase_parameter.Va);
    uint8_t Dynamic_voltage_data_L1[9] = {Dynamic_voltage_L1[0], Dynamic_voltage_L1[1], Dynamic_voltage_L1[2], Dynamic_voltage_L1[3],
                                          Dynamic_voltage_L1[4], Dynamic_voltage_L1[5], Dynamic_voltage_L1[6], 0xAA, 0x56
                                         };
    outputVariableData(Dynamic_voltage_data_L1, 9);
}

void voltage_L2(void)
{
    uint8_t Dynamic_voltage_L2[8];
    sprintf((char *)Dynamic_voltage_L2, "%.3f", EM_VALUE.B_Phase_parameter.Vb);
    uint8_t Dynamic_voltage_data_L2[9] = {Dynamic_voltage_L2[0], Dynamic_voltage_L2[1], Dynamic_voltage_L2[2], Dynamic_voltage_L2[3],
                                          Dynamic_voltage_L2[4], Dynamic_voltage_L2[5], Dynamic_voltage_L2[6], 0xAA, 0x56
                                         };
    outputVariableData(Dynamic_voltage_data_L2, 9);
}

void voltage_L3(void)
{
    uint8_t Dynamic_voltage_L3[8];
    sprintf((char *)Dynamic_voltage_L3, "%.3f", EM_VALUE.C_Phase_parameter.Vc);
    uint8_t Dynamic_voltage_data_L3[9] = {Dynamic_voltage_L3[0], Dynamic_voltage_L3[1], Dynamic_voltage_L3[2], Dynamic_voltage_L3[3],
                                          Dynamic_voltage_L3[4], Dynamic_voltage_L3[5], Dynamic_voltage_L3[6], 0xAA, 0x56
                                         };
    outputVariableData(Dynamic_voltage_data_L3, 9);
}

void current_L1(void)
{
    uint8_t Dynamic_current_L1[6];
    sprintf((char *)Dynamic_current_L1, "%.3f", EM_VALUE.A_Phase_parameter.Ia);
    uint8_t Dynamic_current_L1_data[9] = {Dynamic_current_L1[0], Dynamic_current_L1[1], Dynamic_current_L1[2], Dynamic_current_L1[3],
                                          Dynamic_current_L1[4], 0xAA, 0x41
                                         };
    outputVariableData(Dynamic_current_L1_data, 7);
}

void current_L2(void)
{
    uint8_t Dynamic_current_L2[6];
    sprintf((char *)Dynamic_current_L2, "%.3f", EM_VALUE.B_Phase_parameter.Ib);
    uint8_t Dynamic_current_L2_data[9] = {Dynamic_current_L2[0], Dynamic_current_L2[1], Dynamic_current_L2[2], Dynamic_current_L2[3],
                                          Dynamic_current_L2[4], 0xAA, 0x41
                                         };
    outputVariableData(Dynamic_current_L2_data, 7);
}

void current_L3(void)
{
    uint8_t Dynamic_current_L3[6];
    sprintf((char *)Dynamic_current_L3, "%.3f", EM_VALUE.C_Phase_parameter.Ic);
    uint8_t Dynamic_current_L3_data[9] = {Dynamic_current_L3[0], Dynamic_current_L3[1], Dynamic_current_L3[2], Dynamic_current_L3[3],
                                          Dynamic_current_L3[4], 0xAA, 0x41
                                         };
    outputVariableData(Dynamic_current_L3_data, 7);
}

void total_active_power(void)
{
    char float_str[10]; // 存储浮点数的字符串表示
    // 将浮点数转换为字符串
    snprintf(float_str, sizeof(float_str), "%.3f", ((EM_VALUE.A_Phase_parameter.Pa + EM_VALUE.B_Phase_parameter.Pb + EM_VALUE.C_Phase_parameter.Pc) / 1000));
    // 定义一个 uint8_t 数组来存储 ASCII 值，并初始化为 0x30
    uint8_t Dynamic_active_total_power[6] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30};

    // 获取字符串长度
    int len = strlen(float_str);

    // 确保字符串长度不超过5
    if (len > 6)
    {
        len = 6;
    }

    // 将字符串中的每个字符转换为 ASCII 值，并右移到合适的位置
    for (int i = 0; i < len; i++)
    {
        Dynamic_active_total_power[6 - len + i] = (uint8_t)float_str[i];
    }

    uint8_t Dynamic_active_total_power_data[9] = {Dynamic_active_total_power[0], Dynamic_active_total_power[1], Dynamic_active_total_power[2],
                                                  Dynamic_active_total_power[3], Dynamic_active_total_power[4], Dynamic_active_total_power[5], 0xAA, 0x4B, 0xD7
                                                 };
    outputVariableData(Dynamic_active_total_power_data, 9);

}

void active_power_L1(void)
{
    char float_str[10]; // 存储浮点数的字符串表示
    // 将浮点数转换为字符串
    snprintf(float_str, sizeof(float_str), "%.3f", EM_VALUE.A_Phase_parameter.Pa / 1000);
    // 定义一个 uint8_t 数组来存储 ASCII 值，并初始化为 0x30
    uint8_t Dynamic_active_power_L1[6] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30};

    // 获取字符串长度
    int len = strlen(float_str);

    // 确保字符串长度不超过5
    if (len > 6)
    {
        len = 6;
    }

    // 将字符串中的每个字符转换为 ASCII 值，并右移到合适的位置
    for (int i = 0; i < len; i++)
    {
        Dynamic_active_power_L1[6 - len + i] = (uint8_t)float_str[i];
    }

    uint8_t Dynamic_active_power_L1_data[9] = {Dynamic_active_power_L1[0], Dynamic_active_power_L1[1], Dynamic_active_power_L1[2],
                                               Dynamic_active_power_L1[3], Dynamic_active_power_L1[4], Dynamic_active_power_L1[5], 0xAA, 0x4B, 0xD7
                                              };
    outputVariableData(Dynamic_active_power_L1_data, 9);
}

void active_power_L2(void)
{
    char float_str[10]; // 存储浮点数的字符串表示
    // 将浮点数转换为字符串
    snprintf(float_str, sizeof(float_str), "%.3f", EM_VALUE.B_Phase_parameter.Pb / 1000);
    // 定义一个 uint8_t 数组来存储 ASCII 值，并初始化为 0x30
    uint8_t Dynamic_active_power_L2[6] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30};

    // 获取字符串长度
    int len = strlen(float_str);

    // 确保字符串长度不超过5
    if (len > 6)
    {
        len = 6;
    }

    // 将字符串中的每个字符转换为 ASCII 值，并右移到合适的位置
    for (int i = 0; i < len; i++)
    {
        Dynamic_active_power_L2[6 - len + i] = (uint8_t)float_str[i];
    }

    uint8_t Dynamic_active_power_L2_data[9] = {Dynamic_active_power_L2[0], Dynamic_active_power_L2[1], Dynamic_active_power_L2[2],
                                               Dynamic_active_power_L2[3], Dynamic_active_power_L2[4], Dynamic_active_power_L2[5], 0xAA, 0x4B, 0xD7
                                              };
    outputVariableData(Dynamic_active_power_L2_data, 9);
}

void active_power_L3(void)
{
    char float_str[10]; // 存储浮点数的字符串表示
    // 将浮点数转换为字符串
    snprintf(float_str, sizeof(float_str), "%.3f", EM_VALUE.C_Phase_parameter.Pc / 1000);
    // 定义一个 uint8_t 数组来存储 ASCII 值，并初始化为 0x30
    uint8_t Dynamic_active_power_L3[6] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30};

    // 获取字符串长度
    int len = strlen(float_str);

    // 确保字符串长度不超过5
    if (len > 6)
    {
        len = 6;
    }

    // 将字符串中的每个字符转换为 ASCII 值，并右移到合适的位置
    for (int i = 0; i < len; i++)
    {
        Dynamic_active_power_L3[6 - len + i] = (uint8_t)float_str[i];
    }

    uint8_t Dynamic_active_power_L3_data[9] = {Dynamic_active_power_L3[0], Dynamic_active_power_L3[1], Dynamic_active_power_L3[2],
                                               Dynamic_active_power_L3[3], Dynamic_active_power_L3[4], Dynamic_active_power_L3[5], 0xAA, 0x4B, 0xD7
                                              };
    outputVariableData(Dynamic_active_power_L3_data, 9);
}

void frequency(void)
{

    uint8_t Dynamic_Frequency_Data[6];
    float_t frequency;

    if (EM_VALUE.A_Phase_parameter.a_frequency >= EM_VALUE.B_Phase_parameter.b_frequency && EM_VALUE.A_Phase_parameter.a_frequency >= EM_VALUE.C_Phase_parameter.c_frequency)
    {
        frequency = EM_VALUE.A_Phase_parameter.a_frequency;
    }
    else if (EM_VALUE.B_Phase_parameter.b_frequency >= EM_VALUE.A_Phase_parameter.a_frequency && EM_VALUE.B_Phase_parameter.b_frequency >= EM_VALUE.C_Phase_parameter.c_frequency)
    {
        frequency = EM_VALUE.B_Phase_parameter.b_frequency;
    }
    else
    {
        frequency = EM_VALUE.C_Phase_parameter.c_frequency;
    }

    sprintf((char *)Dynamic_Frequency_Data, "%.2f", frequency);
    uint8_t Frequency_Data[8] = {Dynamic_Frequency_Data[0], Dynamic_Frequency_Data[1], Dynamic_Frequency_Data[2], Dynamic_Frequency_Data[3], Dynamic_Frequency_Data[4], 0xAA, 0x48, 0xFA};
    outputVariableData(Frequency_Data, 8);
}

void power_factor(void)
{
    uint8_t factor_Data[5];
    float a_b_c_powerfactor_max = (fabs(EM_VALUE.A_Phase_parameter.a_active_powerfactor) > fabs(EM_VALUE.B_Phase_parameter.b_active_powerfactor)) ?
                                  ((fabs(EM_VALUE.A_Phase_parameter.a_active_powerfactor) > fabs(EM_VALUE.C_Phase_parameter.c_active_powerfactor)) ?
                                   EM_VALUE.A_Phase_parameter.a_active_powerfactor : EM_VALUE.C_Phase_parameter.c_active_powerfactor) :
                                  ((fabs(EM_VALUE.B_Phase_parameter.b_active_powerfactor) > fabs(EM_VALUE.C_Phase_parameter.c_active_powerfactor)) ? EM_VALUE.B_Phase_parameter.b_active_powerfactor : EM_VALUE.C_Phase_parameter.c_active_powerfactor);

    sprintf((char *)factor_Data, "%.2f", a_b_c_powerfactor_max);
    uint8_t factor_DataLength = strlen((char *)factor_Data);
    outputVariableData((uint8_t*)factor_Data, factor_DataLength);

}

void power_factor_L1(void)
{
    uint8_t factor_Data_L1[5];
    sprintf((char *)factor_Data_L1, "%.2f", EM_VALUE.A_Phase_parameter.a_active_powerfactor);
    uint8_t factor_DataLength = strlen((char *)factor_Data_L1);
    outputVariableData((uint8_t*)factor_Data_L1, factor_DataLength);
}

void power_factor_L2(void)
{
    uint8_t factor_Data_L2[5];
    sprintf((char *)factor_Data_L2, "%.2f", EM_VALUE.B_Phase_parameter.b_active_powerfactor);
    uint8_t factor_DataLength = strlen((char *)factor_Data_L2);
    outputVariableData((uint8_t*)factor_Data_L2, factor_DataLength);
}

void power_factor_L3(void)
{
    uint8_t factor_Data_L3[5];
    sprintf((char *)factor_Data_L3, "%.2f", EM_VALUE.C_Phase_parameter.c_active_powerfactor);
    uint8_t factor_DataLength = strlen((char *)factor_Data_L3);
    outputVariableData((uint8_t*)factor_Data_L3, factor_DataLength);
}



void battery_volt(void)
{
    uint8_t Dynamic_voltage_Data[] = {battery_voltage[0], battery_voltage[1], battery_voltage[2], battery_voltage[3], battery_voltage[4], 0xAA, 0x56};
    uint8_t Dynamic_voltage_DataLength = sizeof(Dynamic_voltage_Data) / sizeof(Dynamic_voltage_Data[0]);
    outputVariableData(Dynamic_voltage_Data, Dynamic_voltage_DataLength);
}

void Angle_L1_L1(void)
{
    float a_angle = 0;

    if(EM_VALUE.A_Phase_parameter.a_angle >= 0)
    {
        a_angle = EM_VALUE.A_Phase_parameter.a_angle;
    }
    else
    {
        a_angle = 360 + EM_VALUE.A_Phase_parameter.a_angle;
    }

    char float_str[10]; // 存储浮点数的字符串表示
    // 将浮点数转换为字符串
    snprintf(float_str, sizeof(float_str), "%.1f", a_angle);
    // 定义一个 uint8_t 数组来存储 ASCII 值，并初始化为 0x30
    uint8_t Angle_L1_data[5] = {0x30, 0x30, 0x30, 0x30, 0x30};

    // 获取字符串长度
    int len = strlen(float_str);

    // 确保字符串长度不超过5
    if (len > 5)
    {
        len = 5;
    }

    // 将字符串中的每个字符转换为 ASCII 值，并右移到合适的位置
    for (int i = 0; i < len; i++)
    {
        Angle_L1_data[5 - len + i] = (uint8_t)float_str[i];
    }

    uint8_t Angle_L1_L1_data[] = {Angle_L1_data[0], Angle_L1_data[1], Angle_L1_data[2], Angle_L1_data[3], 0x30};
    outputVariableData(Angle_L1_L1_data, 5);

}

void Angle_L2_L2(void)
{
    float b_angle = 0;

    if(EM_VALUE.B_Phase_parameter.b_angle >= 0)
    {
        b_angle = EM_VALUE.B_Phase_parameter.b_angle;
    }
    else
    {
        b_angle = 360 + EM_VALUE.B_Phase_parameter.b_angle;
    }

    char float_str[10]; // 存储浮点数的字符串表示
    // 将浮点数转换为字符串
    snprintf(float_str, sizeof(float_str), "%.1f", b_angle);
    // 定义一个 uint8_t 数组来存储 ASCII 值，并初始化为 0x30
    uint8_t Angle_L2_data[5] = {0x30, 0x30, 0x30, 0x30, 0x30};

    // 获取字符串长度
    int len = strlen(float_str);

    // 确保字符串长度不超过5
    if (len > 5)
    {
        len = 5;
    }

    // 将字符串中的每个字符转换为 ASCII 值，并右移到合适的位置
    for (int i = 0; i < len; i++)
    {
        Angle_L2_data[5 - len + i] = (uint8_t)float_str[i];
    }

    uint8_t Angle_L2_L2_data[] = {Angle_L2_data[0], Angle_L2_data[1], Angle_L2_data[2], Angle_L2_data[3], 0X30};
    outputVariableData(Angle_L2_L2_data, 5);
}

void Angle_L3_L3(void)
{
    float c_angle = 0;

    if(EM_VALUE.C_Phase_parameter.c_angle >= 0)
    {
        c_angle = EM_VALUE.C_Phase_parameter.c_angle;
    }
    else
    {
        c_angle = 360 + EM_VALUE.C_Phase_parameter.c_angle;
    }

    char float_str[10]; // 存储浮点数的字符串表示
    // 将浮点数转换为字符串
    snprintf(float_str, sizeof(float_str), "%.1f", c_angle);
    // 定义一个 uint8_t 数组来存储 ASCII 值，并初始化为 0x30
    uint8_t Angle_L3_data[5] = {0x30, 0x30, 0x30, 0x30, 0x30};

    // 获取字符串长度
    int len = strlen(float_str);

    // 确保字符串长度不超过5
    if (len > 5)
    {
        len = 5;
    }

    // 将字符串中的每个字符转换为 ASCII 值，并右移到合适的位置
    for (int i = 0; i < len; i++)
    {
        Angle_L3_data[5 - len + i] = (uint8_t)float_str[i];
    }

    uint8_t Angle_L3_L3_data[] = {Angle_L3_data[0], Angle_L3_data[1], Angle_L3_data[2], Angle_L3_data[3], 0X30};
    outputVariableData(Angle_L3_L3_data, 5);
}


void event_prefix(void)
{
    uint8_t event_prefix_data[] = {0xFF, 0x82, 0x30, 0x30, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x30, 0x36, 0x30, 0x33, 0x33, 0x30, 0xB7, 0xC6, 0xC6, 0x30,
                                   0xB2, 0x28, 0xB1, 0xA9, 0x03, 0xB1
                                  };
    uart0_SendBuf(event_prefix_data, sizeof(event_prefix_data) / sizeof(event_prefix_data[0]));
    uart2_sendbuf(event_prefix_data, sizeof(event_prefix_data) / sizeof(event_prefix_data[0]));
}


// 存储数据到 EEPROM
void standard_event_store_data_write_to_eeprom(uint8_t num, uint8_t *data, uint8_t data_len)
{
    uint16_t eeprom_address = STANDARD_ADDR + (num - 1) * STANDARD_STRUCT_SIZE;
    //WDT_Clear();
    DataLayer_storage_write(eeprom_address, (uint8_t *)data, data_len);
}


void get_standard_event_read_multiple_data(int * i, standard_event_log_data_t * standard_event_log_read)
{
    DataLayer_storage_read(STANDARD_ADDR + (*i) * 26, standard_event_log_read->standard_event_log_data,  26);    //
    outputVariableData3(standard_event_log_read->standard_event_log_data, 26);
}


void get_standard_event_read_once_data(int * i, standard_event_log_data_t * standard_event_log_read)
{

    DataLayer_storage_read(STANDARD_ADDR + (*i) * 26, standard_event_log_read->standard_event_log_data,  26);    //
    outputVariableData2(standard_event_log_read->standard_event_log_data, 26);

}


uint8_t handle_single_standard_event(int * i, standard_event_log_data_t * standard_event_log_read)
{
    if (wait_for_uart_response(0x06))
    {
        WDT_Clear();
        get_standard_event_read_once_data(i, standard_event_log_read);
        return 1;
        //Delay_ms(100);
    }
    else
    {

        return 0;
        //flag = 0; // 处理正常协议
    }
}


uint8_t handle_multiple_standard_event(int * i, standard_event_log_data_t * standard_event_log_read)
{
    if (wait_for_uart_response(0x06))
    {
        WDT_Clear();
        get_standard_event_read_multiple_data(i, standard_event_log_read);
        WDT_Clear();
        return 1;

    }
    else
    {
        return 0;
        // flag = 0; // 处理正常协议
    }
}

void standard_event_log(void)
{
    //1
    uint8_t standard_event_log_data3[] = {0xFF, 0x82, 0x30, 0x30, 0x30, 0xB7, 0x30, 0x30, 0x30, 0x30, 0x36, 0x33, 0x36, 0xB2, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0x33, 0x28,
                                          0x30, 0x30, 0x30, 0xB8, 0x30, 0x30, 0x30, 0x30, 0x30, 0xB1, 0x30, 0x30, 0x30,
                                          0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0xB1,
                                          0x30, 0x30, 0x30, 0x30, 0x36, 0x30, 0x30, 0x42, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, 0xA9, 0x03, 0x7B, '\0'
                                         };

    switch (Dec_Obs_End[0])
    {

        case 2:
        {
            // 接收容器
            standard_event_log_data_t  standard_event_log_read;
            // 读取条数
            DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_standard_evevt_index); //存储长度
            uint8_t standard_event_index = MainData.standard_event_index.standard_event_index;
            uint8_t standard_event_index_sum = MainData.standard_event_index.standard_event_index_sum;
            uint8_t standard_event_remain_index = 0;
            flag = 1; // 串口打开发06

            // 数据容器
            if (standard_event_index_sum < 51)
            {
                // 从起始位置读取发送
                if(standard_event_index == 1 || standard_event_index >= 2)
                {
                    if (standard_event_index == 1)  //只有一条
                    {
                        DataLayer_storage_read(STANDARD_ADDR + 0 * 26, standard_event_log_read.standard_event_log_data,  26 );
                        outputVariableData2(standard_event_log_read.standard_event_log_data, 26);
                    }
                    else if (standard_event_index >= 2)
                    {
                        DataLayer_storage_read(STANDARD_ADDR + 0 * 26, standard_event_log_read.standard_event_log_data,  26 );   //
                        outputVariableData3(standard_event_log_read.standard_event_log_data, 26);
                    }

                    uint8_t time_out_cout = 0;

                    for (int i = 1; i < standard_event_index; i++)
                    {
                        WDT_Clear();
                        standard_event_remain_index = standard_event_index - i;

                        if(standard_event_remain_index == 1 || standard_event_remain_index >= 2)
                        {
                            if (standard_event_remain_index == 1)
                            {
                                if((handle_single_standard_event(&i, &standard_event_log_read)) == 1)
                                {
                                    time_out_cout = 0;
                                }
                                else
                                {
                                    if(time_out_cout >= 5)
                                    {
                                        break;
                                    }
                                    else
                                    {
                                        i--;
                                        time_out_cout++;
                                    }

                                }

                            }
                            else if (standard_event_remain_index >= 2)
                            {
                                if((handle_multiple_standard_event(&i, &standard_event_log_read)) == 1)
                                {
                                    time_out_cout = 0;
                                }
                                else
                                {
                                    if(time_out_cout >= 5)
                                    {
                                        break;
                                    }
                                    else
                                    {
                                        i--;
                                        time_out_cout++;
                                    }

                                }

                            }
                        }
                        else
                        {
                            break;
                        }
                    }
                }

                flag = 0;
            }//满了
            else
            {
                if(standard_event_index < standard_event_index_sum - 1)
                {
                    DataLayer_storage_read(STANDARD_ADDR + standard_event_index * 26, standard_event_log_read.standard_event_log_data,  26 );   //
                    outputVariableData3(standard_event_log_read.standard_event_log_data, 26);
                    uint8_t time_out_cout = 0;

                    for(int i = standard_event_index + 1; i < standard_event_index_sum - 1; i++)
                    {
                        WDT_Clear();

                        if(handle_multiple_standard_event(&i, &standard_event_log_read) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i--;
                                time_out_cout++;
                            }

                        }

                    }

                    time_out_cout = 0;

                    for(int i = 0; i < standard_event_index; i++)
                    {
                        WDT_Clear();
                        standard_event_remain_index = standard_event_index - i;

                        if(standard_event_remain_index == 1 || standard_event_remain_index >= 2)
                        {
                            if (standard_event_remain_index == 1)
                            {
                                if((handle_single_standard_event(&i, &standard_event_log_read)) == 1)
                                {
                                    time_out_cout = 0;
                                }
                                else
                                {
                                    if(time_out_cout >= 5)
                                    {
                                        break;
                                    }
                                    else
                                    {
                                        i--;
                                        time_out_cout++;
                                    }

                                }

                            }
                            else if (standard_event_remain_index >= 2)
                            {
                                if((handle_multiple_standard_event(&i, &standard_event_log_read)) == 1)
                                {
                                    time_out_cout = 0;
                                }
                                else
                                {
                                    if(time_out_cout >= 5)
                                    {
                                        break;
                                    }
                                    else
                                    {
                                        i--;
                                        time_out_cout++;
                                    }

                                }

                            }
                        }
                        else
                        {
                            break;
                        }

                    }

                    flag = 0;
                }
                else if(standard_event_index == standard_event_index_sum - 1)
                {
                    DataLayer_storage_read(STANDARD_ADDR + 0 * 26, standard_event_log_read.standard_event_log_data,  26 );   //
                    outputVariableData3(standard_event_log_read.standard_event_log_data, 26);
                    uint8_t time_out_cout = 0;

                    for(int i = 1; i < standard_event_index_sum - 1; i++)
                    {
                        WDT_Clear();
                        standard_event_remain_index = standard_event_index - i;

                        if(standard_event_remain_index == 1 || standard_event_remain_index >= 2)
                        {
                            if (standard_event_remain_index == 1)
                            {
                                if((handle_single_standard_event(&i, &standard_event_log_read)) == 1)
                                {
                                    time_out_cout = 0;
                                }
                                else
                                {
                                    if(time_out_cout >= 5)
                                    {
                                        break;
                                    }
                                    else
                                    {
                                        i--;
                                        time_out_cout++;
                                    }

                                }

                            }
                            else if (standard_event_remain_index >= 2)
                            {
                                if((handle_multiple_standard_event(&i, &standard_event_log_read)) == 1)
                                {
                                    time_out_cout = 0;
                                }
                                else
                                {
                                    if(time_out_cout >= 5)
                                    {
                                        break;
                                    }
                                    else
                                    {
                                        i--;
                                        time_out_cout++;
                                    }

                                }
                            }
                        }
                        else
                        {
                            break;
                        }

                    }

                    flag = 0;
                }
            }
        }
        break;


        case 3:
        {
            uart0_SendBuf(standard_event_log_data3, sizeof(standard_event_log_data3) / sizeof(standard_event_log_data3[0]));
            uart2_sendbuf(standard_event_log_data3, sizeof(standard_event_log_data3) / sizeof(standard_event_log_data3[0]));
        }
        break;
    }
}

// 存储数据到 EEPROM
void cover_store_data_write_to_eeprom(uint8_t num, uint8_t *data, uint8_t data_len)
{
    uint16_t eeprom_address = COVER_ADDR + (num - 1) * COVER_STRUCT_SIZE;
    //WDT_Clear();
    DataLayer_storage_write(eeprom_address, (uint8_t *)data, data_len);
}


void get_cover1_cover2_event_read_multiple_data(int * i, fraud_detection_log_data_t * fraud_detection_log_read)
{
    DataLayer_storage_read(COVER_ADDR + (*i) * 26, fraud_detection_log_read->fraud_detection_log_data,  26);    //
    outputVariableData3(fraud_detection_log_read->fraud_detection_log_data, 26);
}


void get_cover1_cover2_event_read_once_data(int * i, fraud_detection_log_data_t * fraud_detection_log_read)
{

    DataLayer_storage_read(COVER_ADDR + (*i) * 26, fraud_detection_log_read->fraud_detection_log_data,  26);    //
    outputVariableData2(fraud_detection_log_read->fraud_detection_log_data, 26);

}


uint8_t handle_single_cover1_cover2_event(int * i, fraud_detection_log_data_t * fraud_detection_log_read)
{
    if (wait_for_uart_response(0x06))
    {
        WDT_Clear();
        get_cover1_cover2_event_read_once_data(i, fraud_detection_log_read);
        //Delay_ms(100);
        return 1;
    }
    else
    {

        return 0;
        //flag = 0; // 处理正常协议
    }
}


uint8_t handle_multiple_cover1_cover2_event(int * i, fraud_detection_log_data_t * fraud_detection_log_read)
{
    if (wait_for_uart_response(0x06))
    {
        WDT_Clear();
        get_cover1_cover2_event_read_multiple_data(i, fraud_detection_log_read);
        WDT_Clear();

        return 1;
    }
    else
    {
        return 0;
        // flag = 0; // 处理正常协议
    }
}


void fraud_detection_log(void)
{
    // 固定写死的发送字节
    uint8_t Fraud_detection_Log_data2[] = {0xFF, 0x82, 0x30, 0x30, 0x30, 0xB7, 0x30, 0x30, 0x30, 0x30, 0x36, 0x33, 0x36, 0xB2, 0x30, 0xB1, 0xC6,
                                           0xC6, 0x30, 0x33, 0x28, 0x30, 0x30, 0x30, 0xB8, 0x30, 0x30, 0x30, 0x30, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2,
                                           0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x30, 0x36, 0x30, 0x30, 0x42, 0x30, 0xB1, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, 0xA9, 0x03, 0x7B, '\0'
                                          };

    switch(Dec_Obs_End[0])
    {
        case 2:
        {
            // 接收容器
            fraud_detection_log_data_t  fraud_detection_log_read;
            // 读取条数
            DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_cover_index); //存储长度
            uint8_t cover1_cover2_index = MainData.fraud_detection_index.cover1_cover2_index;
            uint8_t cover1_cover2_index_sum = MainData.fraud_detection_index.cover1_cover2_index_sum;
            uint8_t cover1_cover2_remain_index = 0;
            flag = 1; // 串口打开发06

            // 数据容器
            if (cover1_cover2_index_sum < 51)
            {
                // 从起始位置读取发送
                if(cover1_cover2_index == 1 || cover1_cover2_index >= 2)
                {
                    if (cover1_cover2_index == 1)  //只有一条
                    {
                        DataLayer_storage_read(COVER_ADDR + 0 * 26, fraud_detection_log_read.fraud_detection_log_data,  26 );
                        outputVariableData2(fraud_detection_log_read.fraud_detection_log_data, 26);
                    }
                    else if (cover1_cover2_index >= 2)
                    {
                        DataLayer_storage_read(COVER_ADDR + 0 * 26, fraud_detection_log_read.fraud_detection_log_data,  26 );   //
                        outputVariableData3(fraud_detection_log_read.fraud_detection_log_data, 26);
                    }

                    uint8_t time_out_cout = 0;

                    for (int i = 1; i < cover1_cover2_index; i++)
                    {
                        WDT_Clear();
                        cover1_cover2_remain_index = cover1_cover2_index - i;

                        if(cover1_cover2_remain_index == 1 || cover1_cover2_remain_index >= 2)
                        {
                            if (cover1_cover2_remain_index == 1)
                            {
                                if((handle_single_cover1_cover2_event(&i, &fraud_detection_log_read)) == 1)
                                {
                                    time_out_cout = 0;
                                }
                                else
                                {
                                    if(time_out_cout >= 5)
                                    {
                                        break;
                                    }
                                    else
                                    {
                                        i--;
                                        time_out_cout++;
                                    }

                                }


                            }
                            else if (cover1_cover2_remain_index >= 2)
                            {
                                if((handle_multiple_cover1_cover2_event(&i, &fraud_detection_log_read)) == 1)
                                {
                                    time_out_cout = 0;
                                }
                                else
                                {
                                    if(time_out_cout >= 5)
                                    {
                                        break;
                                    }
                                    else
                                    {
                                        i--;
                                        time_out_cout++;
                                    }

                                }

                                WDT_Clear();
                            }
                        }
                        else
                        {
                            break;
                        }
                    }
                }

                flag = 0;
            }//满了
            else
            {
                if(cover1_cover2_index < cover1_cover2_index_sum - 1)
                {
                    DataLayer_storage_read(COVER_ADDR + cover1_cover2_index * 26, fraud_detection_log_read.fraud_detection_log_data,  26 );   //
                    outputVariableData3(fraud_detection_log_read.fraud_detection_log_data, 26);
                    uint8_t time_out_cout = 0;

                    for(int i = cover1_cover2_index + 1; i < cover1_cover2_index_sum - 1; i++)
                    {
                        WDT_Clear();

                        if(handle_multiple_cover1_cover2_event(&i, &fraud_detection_log_read) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i--;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();

                    }

                    time_out_cout = 0;

                    for(int i = 0; i < cover1_cover2_index; i++)
                    {
                        WDT_Clear();
                        cover1_cover2_remain_index = cover1_cover2_index - i;

                        if(cover1_cover2_remain_index == 1 || cover1_cover2_remain_index >= 2)
                        {
                            if (cover1_cover2_remain_index == 1)
                            {
                                if(handle_single_cover1_cover2_event(&i, &fraud_detection_log_read) == 1)
                                {
                                    time_out_cout = 0;
                                }
                                else
                                {
                                    if(time_out_cout >= 5)
                                    {
                                        break;
                                    }
                                    else
                                    {
                                        i--;
                                        time_out_cout++;
                                    }
                                }
                            }
                            else if (cover1_cover2_remain_index >= 2)
                            {
                                if(handle_multiple_cover1_cover2_event(&i, &fraud_detection_log_read) == 1)
                                {
                                    time_out_cout = 0;
                                }
                                else
                                {
                                    if(time_out_cout >= 5)
                                    {
                                        break;
                                    }
                                    else
                                    {
                                        i--;
                                        time_out_cout++;
                                    }
                                }
                            }
                        }
                        else
                        {
                            break;
                        }

                        WDT_Clear();
                    }

                    flag = 0;
                }
                else if(cover1_cover2_index == cover1_cover2_index_sum - 1)
                {
                    DataLayer_storage_read(COVER_ADDR + 0 * 26, fraud_detection_log_read.fraud_detection_log_data,  26 );   //
                    outputVariableData3(fraud_detection_log_read.fraud_detection_log_data, 26);
                    uint8_t time_out_cout = 0;

                    for(int i = 1; i < cover1_cover2_index_sum - 1; i++)
                    {
                        cover1_cover2_remain_index = cover1_cover2_index - i;

                        if(cover1_cover2_remain_index == 1 || cover1_cover2_remain_index >= 2)
                        {
                            if (cover1_cover2_remain_index == 1)
                            {
                                if((handle_single_cover1_cover2_event(&i, &fraud_detection_log_read)) == 1)
                                {
                                    time_out_cout = 0;
                                }
                                else
                                {
                                    if(time_out_cout >= 5)
                                    {
                                        break;
                                    }
                                    else
                                    {
                                        i--;
                                        time_out_cout++;
                                    }

                                }

                                WDT_Clear();
                            }
                            else if (cover1_cover2_remain_index >= 2)
                            {
                                if((handle_multiple_cover1_cover2_event(&i, &fraud_detection_log_read)) == 1)
                                {
                                    time_out_cout = 0;
                                }
                                else
                                {
                                    if(time_out_cout >= 5)
                                    {
                                        break;
                                    }
                                    else
                                    {
                                        i--;
                                        time_out_cout++;
                                    }

                                }

                                WDT_Clear();
                            }
                        }
                        else
                        {
                            break;
                        }

                    }

                    flag = 0;
                }
            }
        }
        break;




        case 3:
        {
            uart0_SendBuf(Fraud_detection_Log_data2, sizeof(Fraud_detection_Log_data2) / sizeof(Fraud_detection_Log_data2[0]));
            uart2_sendbuf(Fraud_detection_Log_data2, sizeof(Fraud_detection_Log_data2) / sizeof(Fraud_detection_Log_data2[0]));
        }
        break;

    }
}

// 存储数据到 EEPROM
void power_quality_store_data_write_to_eeprom(uint8_t num, uint8_t *data, uint8_t data_len)
{
    uint16_t eeprom_address = POWER_ADDR +  (num - 1) * POWER_STRUCT_SIZE;
    //WDT_Clear();
    DataLayer_storage_write(eeprom_address, (uint8_t *)data, data_len);

}


void get_power_quality_event_read_multiple_data(int * i, power_quality_log_data_t * power_quality_log_read)
{
    DataLayer_storage_read(POWER_ADDR + (*i) * 26, power_quality_log_read->power_quality_log_data,  26);    //
    outputVariableData3(power_quality_log_read->power_quality_log_data, 26);
}


void get_power_quality_event_read_once_data(int * i, power_quality_log_data_t * power_quality_log_read)
{

    DataLayer_storage_read(POWER_ADDR + (*i) * 26, power_quality_log_read->power_quality_log_data,  26);    //
    outputVariableData2(power_quality_log_read->power_quality_log_data, 26);

}


uint8_t handle_single_power_quality_event(int * i, power_quality_log_data_t * power_quality_log_read)
{
    if (wait_for_uart_response(0x06))
    {
        WDT_Clear();
        get_power_quality_event_read_once_data(i, power_quality_log_read);
        //Delay_ms(100);
        return 1;
    }
    else
    {

        return 0;
        //flag = 0; // 处理正常协议
    }
}


uint8_t handle_multiple_power_quality_event(int * i, power_quality_log_data_t * power_quality_log_read)
{
    if (wait_for_uart_response(0x06))
    {
        WDT_Clear();
        get_power_quality_event_read_multiple_data(i, power_quality_log_read);
        WDT_Clear();
        return 1;

    }
    else
    {
        return 0;
        // flag = 0; // 处理正常协议
    }
}

void power_quality_log(void)
{
    //1
    uint8_t Power_quality_log_data2[] = {0xFF, 0x82, 0x30, 0x30, 0x30, 0xB7, 0x30, 0x30, 0x30, 0x30, 0x36, 0x33, 0x36, 0xB2, 0x30, 0xB4, 0xC6, 0xC6, 0x30, 0x33, 0x28,
                                         0x30, 0x30, 0x30, 0xB8, 0x30, 0x30, 0x30, 0x30, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
                                         0x30, 0xB1, 0x30, 0x30, 0x30, 0x30, 0x36, 0x30, 0x30, 0x42, 0x30, 0xB4, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, 0xA9, 0x03, 0x7B, '\0'
                                        };


    switch(Dec_Obs_End[0])
    {

        case 2:
        {
            // 接收容器
            power_quality_log_data_t  power_quality_log_read;
            // 读取条数
            DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_power_quality_index); //存储长度
            uint8_t power_quality_index = MainData.power_quality_index.power_quality_index;
            uint8_t power_quality_index_sum = MainData.power_quality_index.power_quality_index_sum;
            uint8_t power_quality_remain_index = 0;
            flag = 1; // 串口打开发06

            // 数据容器
            if (power_quality_index_sum < 51)
            {
                // 从起始位置读取发送
                if(power_quality_index == 1 || power_quality_index >= 2)
                {
                    if (power_quality_index == 1)  //只有一条
                    {
                        DataLayer_storage_read(POWER_ADDR + 0 * 26, power_quality_log_read.power_quality_log_data,  26 );
                        outputVariableData2(power_quality_log_read.power_quality_log_data, 26);
                    }
                    else if (power_quality_index >= 2)
                    {
                        DataLayer_storage_read(POWER_ADDR + 0 * 26, power_quality_log_read.power_quality_log_data,  26 );   //
                        outputVariableData3(power_quality_log_read.power_quality_log_data, 26);
                    }

                    uint8_t time_out_cout = 0;

                    for (int i = 1; i < power_quality_index; i++)
                    {
                        WDT_Clear();
                        power_quality_remain_index = power_quality_index - i;

                        if(power_quality_remain_index == 1 || power_quality_remain_index >= 2)
                        {
                            if (power_quality_remain_index == 1)
                            {
                                if((handle_single_power_quality_event(&i, &power_quality_log_read)) == 1)
                                {
                                    time_out_cout = 0;
                                }
                                else
                                {
                                    if(time_out_cout >= 5)
                                    {
                                        break;
                                    }
                                    else
                                    {
                                        i--;
                                        time_out_cout++;
                                    }

                                }

                                WDT_Clear();
                            }
                            else if (power_quality_remain_index >= 2)
                            {
                                if((handle_multiple_power_quality_event(&i, &power_quality_log_read)) == 1)
                                {
                                    time_out_cout = 0;
                                }
                                else
                                {
                                    if(time_out_cout >= 5)
                                    {
                                        break;
                                    }
                                    else
                                    {
                                        i--;
                                        time_out_cout++;
                                    }

                                }

                                WDT_Clear();
                            }
                        }
                        else
                        {
                            break;
                        }
                    }
                }

                flag = 0;
            }//满了
            else
            {
                if(power_quality_index < power_quality_index_sum - 1)
                {
                    DataLayer_storage_read(POWER_ADDR + power_quality_index * 26, power_quality_log_read.power_quality_log_data,  26 );  //
                    outputVariableData3(power_quality_log_read.power_quality_log_data, 26);
                    uint8_t time_out_cout = 0;

                    for(int i = power_quality_index + 1; i < power_quality_index_sum - 1; i++)
                    {
                        WDT_Clear();

                        if((handle_multiple_power_quality_event(&i, &power_quality_log_read)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i--;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();

                    }

                    time_out_cout = 0;

                    for(int i = 0; i < power_quality_index; i++)
                    {
                        WDT_Clear();
                        power_quality_remain_index = power_quality_index - i;

                        if(power_quality_remain_index == 1 || power_quality_remain_index >= 2)
                        {
                            if (power_quality_remain_index == 1)
                            {
                                if((handle_single_power_quality_event(&i, &power_quality_log_read)) == 1)
                                {
                                    time_out_cout = 0;
                                }
                                else
                                {
                                    if(time_out_cout >= 5)
                                    {
                                        break;
                                    }
                                    else
                                    {
                                        i--;
                                        time_out_cout++;
                                    }

                                }

                                WDT_Clear();
                            }
                            else if (power_quality_remain_index >= 2)
                            {
                                if((handle_multiple_power_quality_event(&i, &power_quality_log_read)) == 1)
                                {
                                    time_out_cout = 0;
                                }
                                else
                                {
                                    if(time_out_cout >= 5)
                                    {
                                        break;
                                    }
                                    else
                                    {
                                        i--;
                                        time_out_cout++;
                                    }

                                }

                                WDT_Clear();
                            }
                        }
                        else
                        {
                            break;
                        }

                    }

                    flag = 0;
                }
                else if(power_quality_index == power_quality_index_sum - 1)
                {
                    DataLayer_storage_read(POWER_ADDR + 0 * 26, power_quality_log_read.power_quality_log_data,  26 );   //
                    outputVariableData3(power_quality_log_read.power_quality_log_data, 26);
                    uint8_t time_out_cout = 0;

                    for(int i = 1; i < power_quality_index_sum - 1; i++)
                    {
                        WDT_Clear();
                        power_quality_remain_index = power_quality_index - i;

                        if(power_quality_remain_index == 1 || power_quality_remain_index >= 2)
                        {
                            if (power_quality_remain_index == 1)
                            {
                                if((handle_single_power_quality_event(&i, &power_quality_log_read)) == 1)
                                {
                                    time_out_cout = 0;
                                }
                                else
                                {
                                    if(time_out_cout >= 5)
                                    {
                                        break;
                                    }
                                    else
                                    {
                                        i--;
                                        time_out_cout++;
                                    }

                                }

                                WDT_Clear();
                            }
                            else if (power_quality_remain_index >= 2)
                            {
                                if((handle_multiple_power_quality_event(&i, &power_quality_log_read)) == 1)
                                {
                                    time_out_cout = 0;
                                }
                                else
                                {
                                    if(time_out_cout >= 5)
                                    {
                                        break;
                                    }
                                    else
                                    {
                                        i--;
                                        time_out_cout++;
                                    }

                                }

                                WDT_Clear();
                            }
                        }
                        else
                        {
                            break;
                        }

                    }

                    flag = 0;
                }
            }
        }
        break;


        case 3:
        {
            uart0_SendBuf(Power_quality_log_data2, sizeof(Power_quality_log_data2) / sizeof(Power_quality_log_data2[0]));
            uart2_sendbuf(Power_quality_log_data2, sizeof(Power_quality_log_data2) / sizeof(Power_quality_log_data2[0]));
        }
        break;

    }
}

//写后读
void demand_configure_read(void)
{
    switch (DLMS62056_demand_register)
    {

        case DLMS62056_demand_NULL:
        {
            DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_DEMAND_REGISTER);
            int period_nonZeroCount = countNonZeroElements(MainData.demad_register.period_data, 2, 0x00);//数组中非零元素个数

            if(period_nonZeroCount < 1)
            {
                uint8_t demad_register_init[1] = {0x35};
                memcpy(&MainData.demad_register.period_data, &demad_register_init[0], 1);
                outputVariableData(MainData.demad_register.period_data, 1);

            }
            else
            {
                if(MainData.demad_register.period_data[1] != 0x00)
                {

                    outputVariableData(MainData.demad_register.period_data, 2);
                }
                else
                {
                    outputVariableData(MainData.demad_register.period_data, 1);
                }

            }

            DLMS62056_demand_register = DLMS62056_demand_next;
        }
        break;


        case DLMS62056_demand_next:
        {
            if(DLMS62056_data_read.control_code[3] == 0x35 && DLMS62056_data_read.control_code[5] == 0xB1 && DLMS62056_data_read.control_code[9] == 0xB1 && DLMS62056_data_read.control_code[11] == 0xB4)
            {
                int number_nonZeroCount = countNonZeroElements(MainData.demad_register.number_of_period_data, 2, 0x00);//数组中非零元素个数

                if(number_nonZeroCount < 1)
                {
                    uint8_t number_register_init[1] = {0xB1};
                    memcpy(&MainData.demad_register.number_of_period_data, &number_register_init[0], 1);
                    outputVariableData(MainData.demad_register.number_of_period_data, 1);
                }
                else
                {

                    if(MainData.demad_register.number_of_period_data[1] != 0x00)
                    {
                        outputVariableData(MainData.demad_register.number_of_period_data, 2);
                    }
                    else
                    {
                        outputVariableData(MainData.demad_register.number_of_period_data, 1);
                    }

                }

                DLMS62056_demand_register = DLMS62056_demand_NULL;
            }
        }
        break;
    }
}


// 从 EEPROM 读取指定月份的数据
void read_monthly_data_from_eeprom(uint16_t month, uint16_t eeprom_base_addr, uint16_t subregion_size, uint8_t *buffer, uint16_t buffer_index)
{
    uint16_t eeprom_address = eeprom_base_addr + (month - 1) * subregion_size;
    uint8_t data[subregion_size];

    // 从 EEPROM 读取数据
    DataLayer_storage_read(eeprom_address, data, subregion_size);
    //uart0_SendBuf(data,subregion_size);
    // 将读取的数据复制到缓冲区
    memcpy(buffer + buffer_index, data, subregion_size);
}





// 读取指定数据项的数据
void read_selected_data_from_eeprom(uint8_t month, uint8_t *buffer, uint16_t *buffer_index)
{
    int nonZeroCount = countNonZeroElements(MainData.billing_configure.billing_configure_data, 286, 0x00);//数组中非零元素个数
    int num_functions =  nonZeroCount / 22;
    uint8_t billing_configure_data[22];
    int group_size = 22; // 每组的元素个数
    billing_data_t billing_store_data_t;
    // 重置缓冲区索引
    *buffer_index = 0;

    for (int j = 0; j < num_functions; j++)    // 要读取的数据项的个数
    {
        WDT_Clear();
        int start_index = j * group_size;  // 计算当前组的起始索引

        // 检查索引是否越界
        if (start_index + 22 <= nonZeroCount)
        {
            // 取出对应22个元素
            for (int j = 0; j < 22; j++)
            {
                billing_configure_data[j] = MainData.billing_configure.billing_configure_data[start_index + j];
            }
        }


        // 提取低四位
        uint8_t low_nibble1 = billing_configure_data[9] & 0x0F; // 0x02
        uint8_t low_nibble2 = billing_configure_data[11] & 0x0F; // 0x02
        uint8_t low_nibble3 = billing_configure_data[13] & 0x0F; // 0x05
        uint8_t low_nibble4 = billing_configure_data[17] & 0x0F; // 0x06
        // 拼接低四位
        uint16_t billing_configure_combined = (low_nibble1 << 12) | (low_nibble2 << 8) | (low_nibble3 << 4) | low_nibble4;


        switch(billing_configure_combined)
        {
            case 0x1002:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 15000, 24, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 24;


            }
            break;

            case 0x1602:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 15288, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;


            }
            break;

            case 0x1605:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 15384, 24, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 24;


            }
            break;

            case 0x1612:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 15672, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x1615:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 15768, 24, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 24;
            }
            break;

            case 0x1622:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 16056, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x1625:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 16152, 24, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 24;
            }
            break;

            case 0x1632:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 16440, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x1635:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 16536, 24, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 24;
            }
            break;

            case 0x1642:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 16824, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x1645:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 16920, 24, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 24;
            }
            break;

            case 0x2602:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 17208, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x2605:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 17304, 24, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 24;
            }
            break;

            case 0x2612:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 17592, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x2615:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 17688, 24, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 24;
            }
            break;

            case 0x2622:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 17976, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x2625:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 18072, 24, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 24;
            }
            break;

            case 0x2632:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 18360, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x2635:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 18456, 24, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 24;
            }
            break;

            case 0x2642:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 18744, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x2645:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 18840, 24, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 24;
            }
            break;

            case 0x3602:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 19128, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x3605:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 18840, 24, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 24;
            }
            break;

            case 0x3612:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 19512, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x3615:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 19608, 24, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 24;
            }
            break;

            case 0x3622:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 19896, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x3625:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 19992, 24, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 24;
            }
            break;

            case 0x3632:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 20280, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x3635:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 20376, 24, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 24;
            }
            break;

            case 0x3642:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 20568, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x3645:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 20664, 24, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 24;
            }
            break;

            case 0x4602:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 20952, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x4605:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 21048, 24, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 24;
            }
            break;

            case 0x4612:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 21336, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x4615:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 21432, 24, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 24;
            }
            break;

            case 0x4622:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 21720, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x4625:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 21816, 24, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 24;
            }
            break;

            case 0x4632:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 22104, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x4635:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 22200, 24, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 24;
            }
            break;

            case 0x4642:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 22488, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x4645:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 22584, 24, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 24;
            }
            break;

            case 0x1802:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 22872, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x1812:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 22968, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x1822:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 23064, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x1832:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 23160, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x1842:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 23256, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x2802:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 23352, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x2812:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 23448, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x2822:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 23544, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x2832:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 23640, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x2842:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 23736, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x3802:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 23832, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x3812:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 23928, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x3822:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 24024, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x3832:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 24120, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x3842:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 24216, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x4802:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 24312, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x4812:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 24408, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x4822:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 24504, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x4832:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 24600, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

            case 0x4842:
            {
                // 读取该数据项在当前月份的数据
                read_monthly_data_from_eeprom(month, 24696, 8, buffer, *buffer_index);
                // 更新缓冲区索引
                *buffer_index += 8;
            }
            break;

        }
    }
}




void get_billing_read_once_data(int * i, uint8_t billing_read_buffer[], uint16_t * buffer_index)
{

    read_selected_data_from_eeprom((*i), billing_read_buffer, buffer_index);// 读取数据
    outputVariableData3(billing_read_buffer, (*buffer_index));
    memset(billing_read_buffer, 0, sizeof(&billing_read_buffer));

}


uint8_t handle_single_billing(int * i, uint8_t billing_read_buffer[], uint16_t * buffer_index)
{
    if (wait_for_uart_response(0x06))
    {
        WDT_Clear();
        get_billing_read_once_data(i, billing_read_buffer, buffer_index);
        //Delay_ms(100);
        return 1;
    }
    else
    {

        return 0;
        //flag = 0; // 处理正常协议
    }
}


void billing_read(void)
{

    switch(Dec_Obs_End[0])
    {

        case 2:
        {
            uint8_t billing_read_buffer[300] = {0x00};
            uint16_t buffer_index = 0;

            // 数据容器
            if (MainData.billing_index.billing_month_total_index < 13)
            {
                // 从起始位置读取发送
                if (MainData.billing_index.billing_month_index >= 1)
                {
                    flag = 1; // 串口打开发06
                    read_selected_data_from_eeprom(1, billing_read_buffer, &buffer_index);// 读取数据
                    outputVariableData3(billing_read_buffer, buffer_index);
                    memset(billing_read_buffer, 0, sizeof(billing_read_buffer));
                }

                uint8_t time_out_cout = 0;

                for (int i = 2; i < MainData.billing_index.billing_month_index + 1; i++)
                {
                    WDT_Clear();

                    if((handle_single_billing(&i, billing_read_buffer, &buffer_index)) == 1)
                    {
                        time_out_cout = 0;
                    }
                    else
                    {
                        if(time_out_cout >= 5)
                        {
                            break;
                        }
                        else
                        {
                            i--;
                            time_out_cout++;
                        }

                    }

                    WDT_Clear();
                }


            }//满了
            else
            {
                uint8_t time_out_cout = 0;
                flag = 1; // 串口打开发06

                if(MainData.billing_index.billing_month_index < MainData.billing_index.billing_month_total_index - 1)
                {
                    read_selected_data_from_eeprom(MainData.billing_index.billing_month_index + 1, billing_read_buffer, &buffer_index); // 读取数据
                    outputVariableData3(billing_read_buffer, buffer_index);
                    memset(billing_read_buffer, 0, sizeof(billing_read_buffer));

                    for(int i = MainData.billing_index.billing_month_index + 1; i < MainData.billing_index.billing_month_total_index - 1; i++)
                    {
                        WDT_Clear();
                        int current_posite = i + 1;

                        if((handle_single_billing(&current_posite, billing_read_buffer, &buffer_index)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i--;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();

                    }

                    time_out_cout = 0;

                    for(int i = 1; i < MainData.billing_index.billing_month_index + 1; i++)
                    {
                        WDT_Clear();

                        if((handle_single_billing(&i, billing_read_buffer, &buffer_index)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i--;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();

                    }
                }
                else if(MainData.billing_index.billing_month_index == MainData.billing_index.billing_month_total_index - 1)
                {
                    read_selected_data_from_eeprom(1, billing_read_buffer, &buffer_index);// 读取数据
                    outputVariableData3(billing_read_buffer, buffer_index);
                    memset(billing_read_buffer, 0, sizeof(billing_read_buffer));

                    for(int i = 2; i < MainData.billing_index.billing_month_total_index; i++)
                    {
                        WDT_Clear();

                        if((handle_single_billing(&i, billing_read_buffer, &buffer_index)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i--;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();


                    }


                }

            }

            uw_Delay_wait_06_ms = 600;

            while ( uw_Delay_wait_06_ms )
            {
                WDT_Clear();

                // 13
                if(uart_buf1[0] == 0x06)
                {
                    memset(uart_buf1, 0, sizeof(uart_buf1));
                    uint8_t billing_end[6] = {0xFF, 0x82, 0x28, 0xA9, 0x03, 0x82};
                    uart0_SendBuf(billing_end, 6);
                    uart2_sendbuf(billing_end, 6);
                    break;
                }

            }

            if(flag == 0)
            {
                uint8_t billing_fix[24] = {0xFF, 0x82, 0x30, 0x30, 0x30, 0xB7, 0x30, 0xB1, 0x30, 0x30, 0x36, 0xB2, 0x30, 0xB1, 0x30,
                                           0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x28, 0xA9, 0x03, 0x03
                                          };
                uart0_SendBuf(billing_fix, 24);
                uart2_sendbuf(billing_fix, 24);

            }

            flag = 0;
        }

        break;


        case 3:
        {
            //获取总页数
            int totalpage = 0;
            int timeout_count = 0;
            int page_index = 0;
            get_billing_config_pagedata(0, &totalpage, 0);

            if(totalpage == -1) //数据异常
            {
                //重新初始化默认数据
                billing_default_config_init();
                break;
            }

            flag = 1;

            //分页获取，每次10条
            for(int i = 0; i < totalpage; i++)
            {
                page_index = 0;

                if(i == 0) //第一页
                {
                    if(i == totalpage - 1) //最后一条
                    {
                        get_billing_config_pagedata(i, &page_index, 1); //发送数据
                    }
                    else
                    {
                        get_billing_config_pagedata(i, &page_index, 2); //发送数据
                    }
                }
                else
                {
                    //等待06接收
                    if (wait_for_uart_response(0x06) == 1)
                    {
                        WDT_Clear();

                        if(i == totalpage - 1) //最后一条
                        {
                            get_billing_config_pagedata(i, &page_index, 1); //发送数据
                        }
                        else
                        {
                            get_billing_config_pagedata(i, &page_index, 2); //发送数据
                        }

                    }
                    else
                    {
                        timeout_count++;

                        if(timeout_count >= 3) //超时
                        {
                            flag = 0;
                            break;
                        }
                        else
                        {
                            i--;
                        }

                    }

                }

            }

            flag = 0;

//											int nonZeroCount = countNonZeroElements(MainData.billing_configure.billing_configure_data, 220, 0x00);//数组中非零元素个数
//							        if(nonZeroCount<22)
//											{
//												  uint8_t billing_configure_data_init[22]={0x30,0x30,0x30,0xB8,0x30,0x30,0x30,0x30,0x30,0xB1,0x30,0x30,0x30,0x30,0xC6,0xC6,0x30,0xB2,0x30,0x30,0x30,0x30};
//											    outputVariableData(billing_configure_data_init, 22);
//                      }
//                      else
//                      {
//
//												  outputVariableData(MainData.billing_configure.billing_configure_data, nonZeroCount);
//											}


        }
        break;


    }
}



//读取自动滚屏配置项
void scrol_display_configure_read(void)
{
    int totalpage = 0;
    int pagesize  = 0;
    int pagesize1 = 0;
    int pagesize2 = 0;
    int pagesize3 = 0;
    int pagesize4 = 0;
    int pagesize5 = 0;
    int pagesize6 = 0;
    int pagesize7 = 0;
    uint8_t scroll_display_data [Menu_max_data_size - 1];

    for(int j = 0; j < 7; j++) //计算总页数
    {
        if(j == 0)
        {
            pagesize = strlen((char *)MainData.scroll_display_configure.scroll_display_configure_data);
            pagesize1 = pagesize;
        }
        else if(j == 1)
        {
            pagesize = strlen((char *)MainData.scroll_display_configure.scroll_display_configure_data1);
            pagesize2 = pagesize;
        }
        else if(j == 2)
        {
            pagesize = strlen((char *)MainData.scroll_display_configure.scroll_display_configure_data2);
            pagesize3 = pagesize;
        }
        else if(j == 3)
        {
            pagesize = strlen((char *)MainData.scroll_display_configure.scroll_display_configure_data3);
            pagesize4 = pagesize;
        }
        else if(j == 4)
        {
            pagesize = strlen((char *)MainData.scroll_display_configure.scroll_display_configure_data4);
            pagesize5 = pagesize;
        }
        else if(j == 5)
        {
            pagesize = strlen((char *)MainData.scroll_display_configure.scroll_display_configure_data5);
            pagesize6 = pagesize;
        }
        else if(j == 6)
        {
            pagesize = strlen((char *)MainData.scroll_display_configure.scroll_display_configure_data6);
            pagesize7 = pagesize;
        }

        if(pagesize > 0)
        {
            totalpage++;
        }
    }



    flag = 1;
    int timeout_count = 0;

    for(int i = 0; i < totalpage; i++)
    {
        WDT_Clear();

        if(i == 0)
        {
            pagesize = pagesize1;
            memcpy(scroll_display_data, &MainData.scroll_display_configure.scroll_display_configure_data[0], pagesize == 220 ? Menu_max_data_size - 1 : pagesize);

        }
        else if(i == 1)
        {
            pagesize =  pagesize2;
            memcpy(scroll_display_data, &MainData.scroll_display_configure.scroll_display_configure_data1[0], pagesize == 220 ? Menu_max_data_size - 1 : pagesize);

        }
        else if(i == 2)
        {
            pagesize = pagesize3;
            memcpy(scroll_display_data, &MainData.scroll_display_configure.scroll_display_configure_data2[0], pagesize == 220 ? Menu_max_data_size - 1 : pagesize);

        }
        else if(i == 3)
        {
            pagesize = pagesize4;
            memcpy(scroll_display_data, &MainData.scroll_display_configure.scroll_display_configure_data3[0], pagesize == 220 ? Menu_max_data_size - 1 : pagesize);

        }
        else if(i == 4)
        {
            pagesize = pagesize5;
            memcpy(scroll_display_data, &MainData.scroll_display_configure.scroll_display_configure_data4[0], pagesize == 220 ? Menu_max_data_size - 1 : pagesize);

        }
        else if(i == 5)
        {
            pagesize = pagesize6;
            memcpy(scroll_display_data, &MainData.scroll_display_configure.scroll_display_configure_data5[0], pagesize == 220 ? Menu_max_data_size - 1 : pagesize);

        }
        else if(i == 6)
        {
            pagesize = pagesize7;
            memcpy(scroll_display_data, &MainData.scroll_display_configure.scroll_display_configure_data6[0], pagesize == 220 ? Menu_max_data_size - 1 : pagesize);

        }

        //log_print(0X05,"i-0:%d,p:%d,tp:%d",i,pagesize,totalpage);

        if(i == 0)
        {
            if(i == (totalpage - 1)) //最后一页，直接回复结束包
            {
                outputVariableData(scroll_display_data, pagesize);//回复结束数据
                break;
            }
            else
            {
                outputVariableData3(scroll_display_data, pagesize);//回复数据，等待06
            }

        }
        else
        {
            //等待06接收
            if (wait_for_uart_response(0x06) == 1)
            {
                WDT_Clear();

                if(i == (totalpage - 1)) //最后一页，直接回复结束包
                {
                    outputVariableData(scroll_display_data, pagesize);//回复结束数据
                    break;
                }
                else
                {
                    outputVariableData3(scroll_display_data, pagesize);//回复数据，等待06
                }
            }
            else
            {
                timeout_count++;

                if(timeout_count >= 3) //超时
                {
                    flag = 0;
                    break;
                }
                else
                {
                    i--;
                }

            }

        }


        WDT_Clear();
    }

    flag = 0;

}

void manual_display_configure_read(void)
{
    int totalpage = 0;
    int pagesize  = 0;
    int pagesize1 = 0;
    int pagesize2 = 0;
    int pagesize3 = 0;
    int pagesize4 = 0;
    int pagesize5 = 0;
    int pagesize6 = 0;
    int pagesize7 = 0;
    uint8_t scroll_display_data [Menu_max_data_size - 1];

    for(int j = 0; j < 7; j++) //计算总页数
    {
        if(j == 0)
        {
            pagesize = strlen((char *)MainData.manual_display_configure.manual_display_configure_data);
            pagesize1 = pagesize;
        }
        else if(j == 1)
        {
            pagesize =  strlen((char *)MainData.manual_display_configure.manual_display_configure_data1);
            pagesize2 = pagesize;
        }
        else if(j == 2)
        {
            pagesize = strlen((char *)MainData.manual_display_configure.manual_display_configure_data2);
            pagesize3 = pagesize;
        }
        else if(j == 3)
        {
            pagesize = strlen((char *)MainData.manual_display_configure.manual_display_configure_data3);
            pagesize4 = pagesize;
        }
        else if(j == 4)
        {
            pagesize = strlen((char *)MainData.manual_display_configure.manual_display_configure_data4);
            pagesize5 = pagesize;
        }
        else if(j == 5)
        {
            pagesize = strlen((char *)MainData.manual_display_configure.manual_display_configure_data5);
            pagesize6 = pagesize;
        }
        else if(j == 6)
        {
            pagesize = strlen((char *)MainData.manual_display_configure.manual_display_configure_data6);
            pagesize7 = pagesize;
        }

        if(pagesize > 0)
        {
            totalpage++;
        }
    }


    flag = 1;
    int timeout_count = 0;

    for(int i = 0; i < totalpage; i++)
    {
        WDT_Clear();

        if(i == 0)
        {
            pagesize = pagesize1;
            memcpy(scroll_display_data, &MainData.manual_display_configure.manual_display_configure_data[0], pagesize == 220 ? Menu_max_data_size - 1 : pagesize);

        }
        else if(i == 1)
        {
            pagesize =  pagesize2;
            memcpy(scroll_display_data, &MainData.manual_display_configure.manual_display_configure_data1[0], pagesize == 220 ? Menu_max_data_size - 1 : pagesize);

        }
        else if(i == 2)
        {
            pagesize = pagesize3;
            memcpy(scroll_display_data, &MainData.manual_display_configure.manual_display_configure_data2[0], pagesize == 220 ? Menu_max_data_size - 1 : pagesize);

        }
        else if(i == 3)
        {
            pagesize = pagesize4;
            memcpy(scroll_display_data, &MainData.manual_display_configure.manual_display_configure_data3[0], pagesize == 220 ? Menu_max_data_size - 1 : pagesize);

        }
        else if(i == 4)
        {
            pagesize = pagesize5;
            memcpy(scroll_display_data, &MainData.manual_display_configure.manual_display_configure_data4[0], pagesize == 220 ? Menu_max_data_size - 1 : pagesize);

        }
        else if(i == 5)
        {
            pagesize = pagesize6;
            memcpy(scroll_display_data, &MainData.manual_display_configure.manual_display_configure_data5[0], pagesize == 220 ? Menu_max_data_size - 1 : pagesize);

        }
        else if(i == 6)
        {
            pagesize = pagesize7;
            memcpy(scroll_display_data, &MainData.manual_display_configure.manual_display_configure_data6[0], pagesize == 220 ? Menu_max_data_size - 1 : pagesize);

        }


        if(i == 0)
        {
            if(i == totalpage - 1) //最后一页，直接回复结束包
            {
                outputVariableData(scroll_display_data, pagesize);//回复结束数据
                break;
            }
            else
            {
                outputVariableData3(scroll_display_data, pagesize);//回复数据，等待06
            }

        }
        else
        {
            //等待06接收
            if (wait_for_uart_response(0x06) == 1)
            {
                WDT_Clear();

                if(i == totalpage - 1) //最后一页，直接回复结束包
                {
                    outputVariableData(scroll_display_data, pagesize);//回复结束数据
                    break;
                }
                else
                {
                    outputVariableData3(scroll_display_data, pagesize);//回复数据，等待06
                }
            }
            else
            {
                timeout_count++;

                if(timeout_count >= 3) //超时
                {
                    flag = 0;
                    break;
                }
                else
                {
                    i--;
                }

            }

        }


        WDT_Clear();
    }

    flag = 0;

}


void end_of_billing_read(void)
{
    DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_end_of_billing);
    int nonZeroCount = countNonZeroElements(MainData.end_of_billing.end_of_billing_data, 100, 0x00);//数组中非零元素个数

    if(nonZeroCount < 24)
    {
        uint8_t end_init[24] = {0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0x30, 0xB1, 0xC6, 0xC6, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x30};
        memcpy(&MainData.end_of_billing.end_of_billing_data, &end_init[0], 24);
        outputVariableData(MainData.end_of_billing.end_of_billing_data, 24);
    }

    else
    {
        outputVariableData(MainData.end_of_billing.end_of_billing_data, 24);
    }
}


uint8_t calendar_setting_day1_flag = 1;
uint8_t calendar_setting_day2_flag = 1;
uint8_t calendar_setting_day3_flag = 1;
uint8_t calendar_setting_day4_flag = 1;
uint8_t calendar_setting_day5_flag = 1;
uint8_t calendar_setting_day6_flag = 1;
uint8_t calendar_setting_day7_flag = 1;
uint8_t calendar_setting_day8_flag = 1;

void back_calendar_setting_day_data_outputVariableData(void)
{
    if((MainData.calendar_setting.calendar_setting_day1[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day1[1] == 0xB1) && (calendar_setting_day1_flag))
    {
        int calendar_day1_nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_day1, 50, 0x00);//数组中非零元素个数
        outputVariableData(MainData.calendar_setting.calendar_setting_day1, calendar_day1_nonZeroCount);
        calendar_setting_day1_flag = 0;
    }
    else if((MainData.calendar_setting.calendar_setting_day2[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day2[1] == 0xB2) && (calendar_setting_day2_flag))
    {
        int calendar_day2_nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_day2, 50, 0x00);//数组中非零元素个数
        outputVariableData(MainData.calendar_setting.calendar_setting_day2, calendar_day2_nonZeroCount);
        calendar_setting_day2_flag = 0;
    }
    else if((MainData.calendar_setting.calendar_setting_day3[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day3[1] == 0x33) && (calendar_setting_day3_flag))
    {
        int calendar_day3_nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_day3, 50, 0x00);//数组中非零元素个数
        outputVariableData(MainData.calendar_setting.calendar_setting_day3, calendar_day3_nonZeroCount);
        calendar_setting_day3_flag = 0;
    }
    else if((MainData.calendar_setting.calendar_setting_day4[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day4[1] == 0xB4) && (calendar_setting_day4_flag))
    {
        int calendar_day4_nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_day4, 50, 0x00);//数组中非零元素个数
        outputVariableData(MainData.calendar_setting.calendar_setting_day4, calendar_day4_nonZeroCount);
        calendar_setting_day4_flag = 0;
    }
    else if((MainData.calendar_setting.calendar_setting_day5[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day5[1] == 0x35) && (calendar_setting_day5_flag))
    {
        int calendar_day5_nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_day5, 50, 0x00);//数组中非零元素个数
        outputVariableData(MainData.calendar_setting.calendar_setting_day5, calendar_day5_nonZeroCount);
        calendar_setting_day5_flag = 0;
    }
    else if((MainData.calendar_setting.calendar_setting_day6[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day6[1] == 0x36) && (calendar_setting_day6_flag))
    {
        int calendar_day6_nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_day6, 50, 0x00);//数组中非零元素个数
        outputVariableData(MainData.calendar_setting.calendar_setting_day6, calendar_day6_nonZeroCount);
        calendar_setting_day6_flag = 0;
    }
    else if((MainData.calendar_setting.calendar_setting_day7[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day7[1] == 0xB7) && (calendar_setting_day7_flag))
    {
        int calendar_day7_nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_day7, 50, 0x00);//数组中非零元素个数
        outputVariableData(MainData.calendar_setting.calendar_setting_day7, calendar_day7_nonZeroCount);
        calendar_setting_day7_flag = 0;
    }
    else if((MainData.calendar_setting.calendar_setting_day8[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day8[1] == 0xB8) && (calendar_setting_day8_flag))
    {
        int calendar_day8_nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_day8, 50, 0x00);//数组中非零元素个数
        outputVariableData(MainData.calendar_setting.calendar_setting_day8, calendar_day8_nonZeroCount);
        calendar_setting_day8_flag = 0;
    }

}


void back_calendar_setting_day_data_outputVariableData1(void)
{
    if((MainData.calendar_setting.calendar_setting_day1[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day1[1] == 0xB1) && (calendar_setting_day1_flag))
    {
        int calendar_day1_nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_day1, 50, 0x00);//数组中非零元素个数
        outputVariableData1(MainData.calendar_setting.calendar_setting_day1, calendar_day1_nonZeroCount);
        calendar_setting_day1_flag = 0;
    }
    else if((MainData.calendar_setting.calendar_setting_day2[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day2[1] == 0xB2) && (calendar_setting_day2_flag))
    {
        int calendar_day2_nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_day2, 50, 0x00);//数组中非零元素个数
        outputVariableData1(MainData.calendar_setting.calendar_setting_day2, calendar_day2_nonZeroCount);
        calendar_setting_day2_flag = 0;
    }
    else if((MainData.calendar_setting.calendar_setting_day3[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day3[1] == 0x33) && (calendar_setting_day3_flag))
    {
        int calendar_day3_nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_day3, 50, 0x00);//数组中非零元素个数
        outputVariableData1(MainData.calendar_setting.calendar_setting_day3, calendar_day3_nonZeroCount);
        calendar_setting_day3_flag = 0;
    }
    else if((MainData.calendar_setting.calendar_setting_day4[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day4[1] == 0xB4) && (calendar_setting_day4_flag))
    {
        int calendar_day4_nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_day4, 50, 0x00);//数组中非零元素个数
        outputVariableData1(MainData.calendar_setting.calendar_setting_day4, calendar_day4_nonZeroCount);
        calendar_setting_day4_flag = 0;
    }
    else if((MainData.calendar_setting.calendar_setting_day5[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day5[1] == 0x35) && (calendar_setting_day5_flag))
    {
        int calendar_day5_nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_day5, 50, 0x00);//数组中非零元素个数
        outputVariableData1(MainData.calendar_setting.calendar_setting_day5, calendar_day5_nonZeroCount);
        calendar_setting_day5_flag = 0;
    }
    else if((MainData.calendar_setting.calendar_setting_day6[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day6[1] == 0x36) && (calendar_setting_day6_flag))
    {
        int calendar_day6_nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_day6, 50, 0x00);//数组中非零元素个数
        outputVariableData1(MainData.calendar_setting.calendar_setting_day6, calendar_day6_nonZeroCount);
        calendar_setting_day6_flag = 0;
    }
    else if((MainData.calendar_setting.calendar_setting_day7[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day7[1] == 0xB7) && (calendar_setting_day7_flag))
    {
        int calendar_day7_nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_day7, 50, 0x00);//数组中非零元素个数
        outputVariableData1(MainData.calendar_setting.calendar_setting_day7, calendar_day7_nonZeroCount);
        calendar_setting_day7_flag = 0;
    }
    else if((MainData.calendar_setting.calendar_setting_day8[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day8[1] == 0xB8) && (calendar_setting_day8_flag))
    {
        int calendar_day8_nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_day8, 50, 0x00);//数组中非零元素个数
        outputVariableData1(MainData.calendar_setting.calendar_setting_day8, calendar_day8_nonZeroCount);
        calendar_setting_day8_flag = 0;
    }

}

void back_calendar_setting_day_data_outputVariableData2(void)
{
    if((MainData.calendar_setting.calendar_setting_day1[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day1[1] == 0xB1) && (calendar_setting_day1_flag))
    {
        int calendar_day1_nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_day1, 50, 0x00);//数组中非零元素个数
        outputVariableData2(MainData.calendar_setting.calendar_setting_day1, calendar_day1_nonZeroCount);
        calendar_setting_day1_flag = 0;
    }
    else if((MainData.calendar_setting.calendar_setting_day2[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day2[1] == 0xB2) && (calendar_setting_day2_flag))
    {
        int calendar_day2_nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_day2, 50, 0x00);//数组中非零元素个数
        outputVariableData2(MainData.calendar_setting.calendar_setting_day2, calendar_day2_nonZeroCount);
        calendar_setting_day2_flag = 0;
    }
    else if((MainData.calendar_setting.calendar_setting_day3[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day3[1] == 0x33) && (calendar_setting_day3_flag))
    {
        int calendar_day3_nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_day3, 50, 0x00);//数组中非零元素个数
        outputVariableData2(MainData.calendar_setting.calendar_setting_day3, calendar_day3_nonZeroCount);
        calendar_setting_day3_flag = 0;
    }
    else if((MainData.calendar_setting.calendar_setting_day4[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day4[1] == 0xB4) && (calendar_setting_day4_flag))
    {
        int calendar_day4_nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_day4, 50, 0x00);//数组中非零元素个数
        outputVariableData2(MainData.calendar_setting.calendar_setting_day4, calendar_day4_nonZeroCount);
        calendar_setting_day4_flag = 0;
    }
    else if((MainData.calendar_setting.calendar_setting_day5[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day5[1] == 0x35) && (calendar_setting_day5_flag))
    {
        int calendar_day5_nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_day5, 50, 0x00);//数组中非零元素个数
        outputVariableData2(MainData.calendar_setting.calendar_setting_day5, calendar_day5_nonZeroCount);
        calendar_setting_day5_flag = 0;
    }
    else if((MainData.calendar_setting.calendar_setting_day6[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day6[1] == 0x36) && (calendar_setting_day6_flag))
    {
        int calendar_day6_nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_day6, 50, 0x00);//数组中非零元素个数
        outputVariableData2(MainData.calendar_setting.calendar_setting_day6, calendar_day6_nonZeroCount);
        calendar_setting_day6_flag = 0;
    }
    else if((MainData.calendar_setting.calendar_setting_day7[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day7[1] == 0xB7) && (calendar_setting_day7_flag))
    {
        int calendar_day7_nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_day7, 50, 0x00);//数组中非零元素个数
        outputVariableData2(MainData.calendar_setting.calendar_setting_day7, calendar_day7_nonZeroCount);
        calendar_setting_day7_flag = 0;
    }
    else if((MainData.calendar_setting.calendar_setting_day8[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day8[1] == 0xB8) && (calendar_setting_day8_flag))
    {
        int calendar_day8_nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_day8, 50, 0x00);//数组中非零元素个数
        outputVariableData2(MainData.calendar_setting.calendar_setting_day8, calendar_day8_nonZeroCount);
        calendar_setting_day8_flag = 0;
    }

}

void back_calendar_setting_day_data_outputVariableData3(void)
{
    if((MainData.calendar_setting.calendar_setting_day1[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day1[1] == 0xB1) && (calendar_setting_day1_flag))
    {
        int calendar_day1_nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_day1, 50, 0x00);//数组中非零元素个数
        outputVariableData3(MainData.calendar_setting.calendar_setting_day1, calendar_day1_nonZeroCount);
        calendar_setting_day1_flag = 0;
    }
    else if((MainData.calendar_setting.calendar_setting_day2[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day2[1] == 0xB2) && (calendar_setting_day2_flag))
    {
        int calendar_day2_nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_day2, 50, 0x00);//数组中非零元素个数
        outputVariableData3(MainData.calendar_setting.calendar_setting_day2, calendar_day2_nonZeroCount);
        calendar_setting_day2_flag = 0;
    }
    else if((MainData.calendar_setting.calendar_setting_day3[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day3[1] == 0x33) && (calendar_setting_day3_flag))
    {
        int calendar_day3_nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_day3, 50, 0x00);//数组中非零元素个数
        outputVariableData3(MainData.calendar_setting.calendar_setting_day3, calendar_day3_nonZeroCount);
        calendar_setting_day3_flag = 0;
    }
    else if((MainData.calendar_setting.calendar_setting_day4[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day4[1] == 0xB4) && (calendar_setting_day4_flag))
    {
        int calendar_day4_nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_day4, 50, 0x00);//数组中非零元素个数
        outputVariableData3(MainData.calendar_setting.calendar_setting_day4, calendar_day4_nonZeroCount);
        calendar_setting_day4_flag = 0;
    }
    else if((MainData.calendar_setting.calendar_setting_day5[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day5[1] == 0x35) && (calendar_setting_day5_flag))
    {
        int calendar_day5_nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_day5, 50, 0x00);//数组中非零元素个数
        outputVariableData3(MainData.calendar_setting.calendar_setting_day5, calendar_day5_nonZeroCount);
        calendar_setting_day5_flag = 0;
    }
    else if((MainData.calendar_setting.calendar_setting_day6[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day6[1] == 0x36) && (calendar_setting_day6_flag))
    {
        int calendar_day6_nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_day6, 50, 0x00);//数组中非零元素个数
        outputVariableData3(MainData.calendar_setting.calendar_setting_day6, calendar_day6_nonZeroCount);
        calendar_setting_day6_flag = 0;
    }
    else if((MainData.calendar_setting.calendar_setting_day7[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day7[1] == 0xB7) && (calendar_setting_day7_flag))
    {
        int calendar_day7_nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_day7, 50, 0x00);//数组中非零元素个数
        outputVariableData3(MainData.calendar_setting.calendar_setting_day7, calendar_day7_nonZeroCount);
        calendar_setting_day7_flag = 0;
    }
    else if((MainData.calendar_setting.calendar_setting_day8[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day8[1] == 0xB8) && (calendar_setting_day8_flag))
    {
        int calendar_day8_nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_day8, 50, 0x00);//数组中非零元素个数
        outputVariableData3(MainData.calendar_setting.calendar_setting_day8, calendar_day8_nonZeroCount);
        calendar_setting_day8_flag = 0;
    }

}


//season
void get_calendar_season_read_multiple_data(int * calendar_setting_season_start)
{
    uint8_t calendar_setting_season_buff[32] = {0x00};

    for (uint8_t i = (*calendar_setting_season_start), j = 0; i < (*calendar_setting_season_start) + 32; i++, j++)
    {
        calendar_setting_season_buff[j] = MainData.calendar_setting.calendar_setting_season[i];
    }

    (*calendar_setting_season_start) += 32;

    outputVariableData3(calendar_setting_season_buff, 32);
}


void get_calendar_season_read_once_data(int * calendar_setting_season_start)
{
    uint8_t calendar_setting_season_buff[32] = {0x00};

    for (int i = (*calendar_setting_season_start), j = 0; i < (*calendar_setting_season_start) + 32; i++, j++)
    {
        calendar_setting_season_buff[j] = MainData.calendar_setting.calendar_setting_season[i];
    }

    (*calendar_setting_season_start) += 32;
    outputVariableData2(calendar_setting_season_buff, 32);

}


void handle_single_calendar_season(int * calendar_setting_season_start)
{
    if (wait_for_uart_response(0x06))
    {
        WDT_Clear();
        get_calendar_season_read_once_data(calendar_setting_season_start);
        //Delay_ms(100);
    }
    else
    {

        return;
        //flag = 0; // 处理正常协议
    }
}


void handle_multiple_calendar_season(int * calendar_setting_season_start)
{
    if (wait_for_uart_response(0x06))
    {
        WDT_Clear();
        get_calendar_season_read_multiple_data(calendar_setting_season_start);
        WDT_Clear();

    }
    else
    {
        return;
        // flag = 0; // 处理正常协议
    }
}


//week
void get_calendar_week_read_multiple_data(int * calendar_setting_week_start)
{
    uint8_t calendar_setting_week_buff[18] = {0x00};

    for (uint8_t i = (*calendar_setting_week_start), j = 0; i < (*calendar_setting_week_start) + 18; i++, j++)
    {
        calendar_setting_week_buff[j] = MainData.calendar_setting.calendar_setting_week[i];
    }

    (*calendar_setting_week_start) += 18;

    outputVariableData3(calendar_setting_week_buff, 18);
}


void get_calendar_week_read_once_data(int * calendar_setting_week_start)
{
    uint8_t calendar_setting_week_buff[18] = {0x00};

    for (int i = (*calendar_setting_week_start), j = 0; i < (*calendar_setting_week_start) + 18; i++, j++)
    {
        calendar_setting_week_buff[j] = MainData.calendar_setting.calendar_setting_week[i];
    }

    (*calendar_setting_week_start) += 18;
    outputVariableData2(calendar_setting_week_buff, 18);

}


void handle_single_calendar_week(int * calendar_setting_week_start)
{
    if (wait_for_uart_response(0x06))
    {
        WDT_Clear();
        get_calendar_week_read_once_data(calendar_setting_week_start);
        //Delay_ms(100);
    }
    else
    {

        return;
        //flag = 0; // 处理正常协议
    }
}


void handle_multiple_calendar_week(int * calendar_setting_week_start)
{
    if (wait_for_uart_response(0x06))
    {
        WDT_Clear();
        get_calendar_week_read_multiple_data(calendar_setting_week_start);
        WDT_Clear();

    }
    else
    {
        return;
        // flag = 0; // 处理正常协议
    }
}

//day
void get_calendar_day_read_multiple_data()
{
    back_calendar_setting_day_data_outputVariableData3();
}


void get_calendar_day_read_once_data()
{

    back_calendar_setting_day_data_outputVariableData2();

}


void handle_single_calendar_day()
{
    if (wait_for_uart_response(0x06))
    {
        WDT_Clear();
        get_calendar_day_read_once_data();
        //Delay_ms(100);
    }
    else
    {

        return;
        //flag = 0; // 处理正常协议
    }
}


void handle_multiple_calendar_day()
{
    if (wait_for_uart_response(0x06))
    {
        WDT_Clear();
        get_calendar_day_read_multiple_data();
        WDT_Clear();

    }
    else
    {
        return;
        // flag = 0; // 处理正常协议
    }
}


unsigned char map_high_nibble(unsigned char nibble)
{
    switch (nibble)
    {
        case 0:
            return 0xB1;

        case 1:
            return 0xB1;

        case 2:
            return 0xB2;

        case 3:
            return 0x33;

        case 4:
            return 0xB4;

        case 5:
            return 0x35;

        case 6:
            return 0x36;

        case 7:
            return 0xB7;

        case 8:
            return 0xB8;

        case 9:
            return 0x39;

        default:
            return 0; // For A-F, set to 0 or any other default value
    }
}

// Function to convert an integer to mapped hex bytes and store them in an array
int int_to_specific_mapped_hex_bytes(int number, uint8_t* resultArray)
{
    int index = 0;
    int original_number = number;
    int num_digits = 0;

    // Count the number of digits in decimal representation
    while (original_number > 0)
    {
        original_number /= 10;
        num_digits++;
    }

    // Process each digit from most significant to least significant
    for (int i = num_digits - 1; i >= 0; i--)
    {
        int digit = (number / (int)pow(10, i)) % 10;
        resultArray[index++] = map_high_nibble(digit);
    }

    return index;
}

void activity_calendar_read(void)
{
    switch(Dec_Obs_End[0])
    {

        case 2:
        {
            calendar_setting_day1_flag = 1;
            calendar_setting_day2_flag = 1;
            calendar_setting_day3_flag = 1;
            calendar_setting_day4_flag = 1;
            calendar_setting_day5_flag = 1;
            calendar_setting_day6_flag = 1;
            calendar_setting_day7_flag = 1;
            calendar_setting_day8_flag = 1;
            uint8_t calendar_response[2] = {0x30, 0xB2};
            outputVariableData(calendar_response, 2);

        }
        break;


        case 3:
        {
            int calendar_season_nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_season, 128, 0x00);//数组中非零元素个数
            int calendar_setting_season_items = calendar_season_nonZeroCount / 32;
            int calendar_setting_season_remain_items = 0;
            flag = 1;

            if(calendar_setting_season_items == 1 || calendar_setting_season_items >= 2)
            {
                if (calendar_setting_season_items == 1)  //只有一条
                {
                    outputVariableData(MainData.calendar_setting.calendar_setting_season, 32);
                }
                else if (calendar_setting_season_items >= 2)
                {
                    outputVariableData1(MainData.calendar_setting.calendar_setting_season, 32);
                }

                int calendar_setting_season_start = 32;

                for (int i = 0; i < calendar_setting_season_items - 1; i++)
                {
                    calendar_setting_season_remain_items = calendar_setting_season_items - 1 - i; //比如现在第5条，则load_profile_remain_items=5-2=3，需要再写三条，3，4，5

                    if(calendar_setting_season_remain_items == 1 || calendar_setting_season_remain_items >= 2)
                    {

                        if (calendar_setting_season_remain_items == 1)
                        {
                            handle_single_calendar_season(&calendar_setting_season_start);
                        }
                        else if (calendar_setting_season_remain_items >= 2)
                        {
                            //log_print(0X05,"Tariff: %d",calendar_setting_season_start);
                            handle_multiple_calendar_season(&calendar_setting_season_start);
                        }
                    }
                    else
                    {
                        break;
                    }
                }


            }
            else
            {
                uint8_t season_init[32] = {0x33, 0x30, 0x33, 0xB1, 0xC6, 0xC6, 0xC6, 0xC6, 0x30, 0x35, 0xB1, 0xB4, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xB8, 0x30, 0x30, 0x30, 0x30, 0x30, 0x33, 0x30, 0x33, 0xB2};
                memcpy(&MainData.calendar_setting.calendar_setting_season, &season_init[0], 32);
                outputVariableData(MainData.calendar_setting.calendar_setting_season, 32);
            }

            flag = 0;

        }
        break;

        case 4:
        {
            int calendar_week_nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_week, 72, 0x00);//数组中非零元素个数
            int calendar_setting_week_items = calendar_week_nonZeroCount / 18;
            int calendar_setting_week_remain_items = 0;
            flag = 1;

            if(calendar_setting_week_items == 1 || calendar_setting_week_items >= 2)
            {
                if (calendar_setting_week_items == 1)  //只有一条
                {
                    outputVariableData(MainData.calendar_setting.calendar_setting_week, 18);
                }
                else if (calendar_setting_week_items >= 2)
                {
                    outputVariableData1(MainData.calendar_setting.calendar_setting_week, 18);
                }

                int calendar_setting_week_start = 18;

                for (int i = 0; i < calendar_setting_week_items - 1; i++)
                {
                    calendar_setting_week_remain_items = calendar_setting_week_items - 1 - i; //比如现在第5条，则load_profile_remain_items=5-2=3，需要再写三条，3，4，5

                    if(calendar_setting_week_remain_items == 1 || calendar_setting_week_remain_items >= 2)
                    {

                        if (calendar_setting_week_remain_items == 1)
                        {
                            handle_single_calendar_week(&calendar_setting_week_start);
                        }
                        else if (calendar_setting_week_remain_items >= 2)
                        {
                            handle_multiple_calendar_week(&calendar_setting_week_start);
                        }
                    }
                    else
                    {
                        break;
                    }
                }


            }
            else
            {
                uint8_t week_init[18] = {0x33, 0x30, 0x33, 0xB1, 0x30, 0xB1, 0x30, 0xB1, 0x30, 0xB1, 0x30, 0xB1, 0x30, 0xB1, 0x30, 0xB1, 0x30, 0xB1};
                memcpy(&MainData.calendar_setting.calendar_setting_week, &week_init[0], 18);
                outputVariableData(MainData.calendar_setting.calendar_setting_week, 18);
            }

            flag = 0;




        }
        break;

        case 5:
        {
            int calendar_setting_day_items = 0;
            int calendar_setting_day_remain_items = 0;

            if((MainData.calendar_setting.calendar_setting_day1[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day1[1] == 0xB1))
            {
                calendar_setting_day_items++;
            }

            if((MainData.calendar_setting.calendar_setting_day2[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day2[1] == 0xB2))
            {
                calendar_setting_day_items++;
            }

            if((MainData.calendar_setting.calendar_setting_day3[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day3[1] == 0x33))
            {
                calendar_setting_day_items++;
            }

            if((MainData.calendar_setting.calendar_setting_day4[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day4[1] == 0xB4))
            {
                calendar_setting_day_items++;
            }

            if((MainData.calendar_setting.calendar_setting_day5[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day5[1] == 0x35))
            {
                calendar_setting_day_items++;
            }

            if((MainData.calendar_setting.calendar_setting_day6[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day6[1] == 0x36))
            {
                calendar_setting_day_items++;
            }

            if((MainData.calendar_setting.calendar_setting_day7[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day7[1] == 0xB7))
            {
                calendar_setting_day_items++;
            }

            if((MainData.calendar_setting.calendar_setting_day8[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day8[1] == 0xB8))
            {
                calendar_setting_day_items++;
            }


            flag = 1;

            if(calendar_setting_day_items == 1 || calendar_setting_day_items >= 2)
            {
                if (calendar_setting_day_items == 1)  //只有一条
                {
                    back_calendar_setting_day_data_outputVariableData();
                }
                else if (calendar_setting_day_items >= 2)
                {
                    back_calendar_setting_day_data_outputVariableData1();
                }

                for (int i = 0; i < calendar_setting_day_items - 1; i++)
                {
                    calendar_setting_day_remain_items = calendar_setting_day_items - 1 - i; //比如现在第5条，则load_profile_remain_items=5-2=3，需要再写三条，3，4，5

                    if(calendar_setting_day_remain_items == 1 || calendar_setting_day_remain_items >= 2)
                    {
                        if (calendar_setting_day_remain_items == 1)
                        {
                            handle_single_calendar_day();
                        }
                        else if (calendar_setting_day_remain_items >= 2)
                        {
                            handle_multiple_calendar_day();
                        }
                    }
                    else
                    {
                        break;
                    }
                }


            }
            else
            {
                uint8_t day_init[14] = {0x30, 0xB1, 0x30, 0xB2, 0x30, 0x39, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0xB1};
                memcpy(&MainData.calendar_setting.calendar_setting_day1, &day_init[0], 14);
                outputVariableData(MainData.calendar_setting.calendar_setting_day1, 14);
            }

            flag = 0;

        }
        break;

        case 6:
        {
            int nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_name, 2, 0x00);//数组中非零元素个数

            if(nonZeroCount < 2)
            {

                uint8_t season_name_init[32] = {0x30, 0xB2};
                memcpy(&MainData.calendar_setting.calendar_setting_name, &season_name_init[0], 2);
                outputVariableData(MainData.calendar_setting.calendar_setting_name, 2);
            }
            else
            {
                outputVariableData(MainData.calendar_setting.calendar_setting_name, 2);
            }
        }
        break;

        case 7:
        {
            int calendar_season_nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_season, 128, 0x00);//数组中非零元素个数
            int calendar_setting_season_items = calendar_season_nonZeroCount / 32;
            int calendar_setting_season_remain_items = 0;
            flag = 1;

            if(calendar_setting_season_items == 1 || calendar_setting_season_items >= 2)
            {
                if (calendar_setting_season_items == 1)  //只有一条
                {
                    outputVariableData(MainData.calendar_setting.calendar_setting_season, 32);
                }
                else if (calendar_setting_season_items >= 2)
                {
                    outputVariableData1(MainData.calendar_setting.calendar_setting_season, 32);
                }

                int calendar_setting_season_start = 32;

                for (int i = 0; i < calendar_setting_season_items - 1; i++)
                {
                    calendar_setting_season_remain_items = calendar_setting_season_items - 1 - i; //比如现在第5条，则load_profile_remain_items=5-2=3，需要再写三条，3，4，5

                    if(calendar_setting_season_remain_items == 1 || calendar_setting_season_remain_items >= 2)
                    {

                        if (calendar_setting_season_remain_items == 1)
                        {
                            handle_single_calendar_season(&calendar_setting_season_start);
                        }
                        else if (calendar_setting_season_remain_items >= 2)
                        {
                            //log_print(0X05,"Tariff: %d",calendar_setting_season_start);
                            handle_multiple_calendar_season(&calendar_setting_season_start);
                        }
                    }
                    else
                    {
                        break;
                    }
                }


            }
            else
            {
                uint8_t season_init[32] = {0x33, 0x30, 0x33, 0xB1, 0xC6, 0xC6, 0xC6, 0xC6, 0x30, 0x35, 0xB1, 0xB4, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xB8, 0x30, 0x30, 0x30, 0x30, 0x30, 0x33, 0x30, 0x33, 0xB2};
                memcpy(&MainData.calendar_setting.calendar_setting_season, &season_init[0], 32);
                outputVariableData(MainData.calendar_setting.calendar_setting_season, 32);
            }

            flag = 0;


            break;
        }


        case 8:
        {
            int calendar_week_nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_week, 72, 0x00);//数组中非零元素个数
            int calendar_setting_week_items = calendar_week_nonZeroCount / 18;
            int calendar_setting_week_remain_items = 0;
            flag = 1;

            if(calendar_setting_week_items == 1 || calendar_setting_week_items >= 2)
            {
                if (calendar_setting_week_items == 1)  //只有一条
                {
                    outputVariableData(MainData.calendar_setting.calendar_setting_week, 18);
                }
                else if (calendar_setting_week_items >= 2)
                {
                    outputVariableData1(MainData.calendar_setting.calendar_setting_week, 18);
                }

                int calendar_setting_week_start = 18;

                for (int i = 0; i < calendar_setting_week_items - 1; i++)
                {
                    calendar_setting_week_remain_items = calendar_setting_week_items - 1 - i; //比如现在第5条，则load_profile_remain_items=5-2=3，需要再写三条，3，4，5

                    if(calendar_setting_week_remain_items == 1 || calendar_setting_week_remain_items >= 2)
                    {

                        if (calendar_setting_week_remain_items == 1)
                        {
                            handle_single_calendar_week(&calendar_setting_week_start);
                        }
                        else if (calendar_setting_week_remain_items >= 2)
                        {
                            handle_multiple_calendar_week(&calendar_setting_week_start);
                        }
                    }
                    else
                    {
                        break;
                    }
                }


            }
            else
            {
                uint8_t week_init[18] = {0x33, 0x30, 0x33, 0xB1, 0x30, 0xB1, 0x30, 0xB1, 0x30, 0xB1, 0x30, 0xB1, 0x30, 0xB1, 0x30, 0xB1, 0x30, 0xB1};
                memcpy(&MainData.calendar_setting.calendar_setting_week, &week_init[0], 18);
                outputVariableData(MainData.calendar_setting.calendar_setting_week, 18);
            }

            flag = 0;


            break;


        }

        case 9:
        {
            calendar_setting_day1_flag = 1;
            calendar_setting_day2_flag = 1;
            calendar_setting_day3_flag = 1;
            calendar_setting_day4_flag = 1;
            calendar_setting_day5_flag = 1;
            calendar_setting_day6_flag = 1;
            calendar_setting_day7_flag = 1;
            calendar_setting_day8_flag = 1;
            int calendar_setting_day_items = 0;
            int calendar_setting_day_remain_items = 0;

            if((MainData.calendar_setting.calendar_setting_day1[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day1[1] == 0xB1))
            {
                calendar_setting_day_items++;
            }

            if((MainData.calendar_setting.calendar_setting_day2[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day2[1] == 0xB2))
            {
                calendar_setting_day_items++;
            }

            if((MainData.calendar_setting.calendar_setting_day3[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day3[1] == 0x33))
            {
                calendar_setting_day_items++;
            }

            if((MainData.calendar_setting.calendar_setting_day4[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day4[1] == 0xB4))
            {
                calendar_setting_day_items++;
            }

            if((MainData.calendar_setting.calendar_setting_day5[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day5[1] == 0x35))
            {
                calendar_setting_day_items++;
            }

            if((MainData.calendar_setting.calendar_setting_day6[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day6[1] == 0x36))
            {
                calendar_setting_day_items++;
            }

            if((MainData.calendar_setting.calendar_setting_day7[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day7[1] == 0xB7))
            {
                calendar_setting_day_items++;
            }

            if((MainData.calendar_setting.calendar_setting_day8[0] == 0x30) && (MainData.calendar_setting.calendar_setting_day8[1] == 0xB8))
            {
                calendar_setting_day_items++;
            }


            flag = 1;

            if(calendar_setting_day_items == 1 || calendar_setting_day_items >= 2)
            {
                if (calendar_setting_day_items == 1)  //只有一条
                {
                    back_calendar_setting_day_data_outputVariableData();
                }
                else if (calendar_setting_day_items >= 2)
                {
                    back_calendar_setting_day_data_outputVariableData1();
                }

                for (int i = 0; i < calendar_setting_day_items - 1; i++)
                {
                    calendar_setting_day_remain_items = calendar_setting_day_items - 1 - i; //比如现在第5条，则load_profile_remain_items=5-2=3，需要再写三条，3，4，5

                    if(calendar_setting_day_remain_items == 1 || calendar_setting_day_remain_items >= 2)
                    {
                        if (calendar_setting_day_remain_items == 1)
                        {
                            handle_single_calendar_day();
                        }
                        else if (calendar_setting_day_remain_items >= 2)
                        {
                            handle_multiple_calendar_day();
                        }
                    }
                    else
                    {
                        break;
                    }
                }


            }
            else
            {
                uint8_t day_init[14] = {0x30, 0xB1, 0x30, 0xB2, 0x30, 0x39, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0xB1};
                memcpy(&MainData.calendar_setting.calendar_setting_day1, &day_init[0], 14);
                outputVariableData(MainData.calendar_setting.calendar_setting_day1, 14);
            }

            flag = 0;

        }
        break;

        case 10:
        {
            int nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_end, 24, 0x00);//数组中非零元素个数

            if(nonZeroCount < 24)
            {

                uint8_t end_init[24] = {0x30, 0xB7, 0xC5, 0xB1, 0x30, 0xB1, 0xB1, 0x33, 0x30, 0xB4, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0xB8, 0x30, 0x30, 0x30, 0xC6, 0xC6};
                memcpy(&MainData.calendar_setting.calendar_setting_end, &end_init[0], 24);
                outputVariableData(MainData.calendar_setting.calendar_setting_end, 24);
            }
            else
            {

                outputVariableData(MainData.calendar_setting.calendar_setting_end, nonZeroCount);
            }

        }
        break;

    }
}



void clock_read(void)
{
    DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_CLOCK);
    int nonZeroCount = countNonZeroElements(MainData.time_clock.clock_data, 24, 0x00);//数组中非零元素个数

    if (nonZeroCount < 24)
    {
        uint8_t Dynamic_local_year[2];
        sprintf((char *)Dynamic_local_year, "%02d", ByteBCD2HEX(MainData.mytmstruct.tm_year));
        uint8_t Dynamic_local_mon[2];
        sprintf((char *)Dynamic_local_mon, "%02d", ByteBCD2HEX(MainData.mytmstruct.tm_mon));
        uint8_t Dynamic_local_mday[2];
        sprintf((char *)Dynamic_local_mday, "%02d", ByteBCD2HEX(MainData.mytmstruct.tm_mday));
        uint8_t Dynamic_local_hour[2];
        sprintf((char *)Dynamic_local_hour, "%02d", ByteBCD2HEX(MainData.mytmstruct.tm_hour));
        uint8_t Dynamic_local_min[2];
        sprintf((char *)Dynamic_local_min, "%02d", ByteBCD2HEX(MainData.mytmstruct.tm_min));
        uint8_t Dynamic_local_sec[2];
        sprintf((char *)Dynamic_local_sec, "%02d", ByteBCD2HEX(MainData.mytmstruct.tm_sec));
        uint8_t time_init_clock[24] = {0xB2, 0x30, Dynamic_local_year[0], Dynamic_local_year[1], Dynamic_local_mon[0], Dynamic_local_mon[1], Dynamic_local_mday[0], Dynamic_local_mday[1], 0x30, 0xB2,
                                       Dynamic_local_hour[0], Dynamic_local_hour[1], Dynamic_local_min[0], Dynamic_local_min[1], Dynamic_local_sec[0], Dynamic_local_sec[1],
                                       0x30, 0x30, 0x30, 0xB1, 0xB2, 0x30, 0x30, 0x30
                                      };
        memcpy(&MainData.time_clock.clock_data, &time_init_clock[0], 24);
        outputVariableData(MainData.time_clock.clock_data, 24);
    }
    else
    {
        outputVariableData(MainData.time_clock.clock_data, 24);
    }


}

void password_setup_read(void)
{

    switch(Dec_Obs_End[0])
    {
        case 7:
        {
            outputVariableData(MainData.password_setting.password_level1, 8);

        }
        break;

        case 8:
        {
            outputVariableData(MainData.password_setting.password_level2, 8);


        }
        break;

        case 9:
        {
            outputVariableData(MainData.password_setting.password_level3, 8);

        }
        break;
    }


}


void profile_configure_read1(void)
{
    switch(Dec_Obs_End[0])
    {

        case 2:
        {

            if(DLMS62056_data_read.len == 0x18)	//读所有条
            {
                get_load_profile_all_items1();
            }
            else if(DLMS62056_data_read.len == 0x22) //读指定条
            {
                get_load_profile_specify_items1();

            }
            else if(DLMS62056_data_read.len == 0x48)
            {
                get_load_profile_specify_time1();


            }
        }
        break;

        case 3:
        {
            FLASH_DataLayer_operation(flash_MAINDATA_READ, DATALAYER_OPERATION_loadprofile_configure);

            int nonZeroCount = strlen((char *)flash_MainData.flash_loadprofile_configure.loadprofile_configure_data1);
            outputVariableData(flash_MainData.flash_loadprofile_configure.loadprofile_configure_data1, nonZeroCount);

        }
        break;

        case 4:
        {
            uint8_t load_profile_time[] = {flash_MainData.loadprofile_capture_period.capture_period[4], flash_MainData.loadprofile_capture_period.capture_period[5], flash_MainData.loadprofile_capture_period.capture_period[6], flash_MainData.loadprofile_capture_period.capture_period[7]};
            outputVariableData(load_profile_time, 4);
        }
        break;

        case 7:
        {
            uint8_t load_profile_start_index_data[10] = {0}; // Assuming a maximum of 10 bytes for demonstration
            int num_bytes = int_to_specific_mapped_hex_bytes(load_profile_start_index, load_profile_start_index_data);
            outputVariableData(load_profile_start_index_data, num_bytes);
        }
        break;

        case 8:
        {
            uint8_t load_profile_end_index_data[20] = {0}; // Assuming a maximum of 10 bytes for demonstration
            int num_bytes = int_to_specific_mapped_hex_bytes(load_profile_end_index, load_profile_end_index_data);
            outputVariableData(load_profile_end_index_data, num_bytes);

        }
        break;

    }
}


void profile_configure_read2(void)
{
    switch(Dec_Obs_End[0])
    {

        case 2:
        {

            if(DLMS62056_data_read.len == 0x18)	//读所有条
            {
                get_load_profile_all_items2();
            }
            else if(DLMS62056_data_read.len == 0x22) //读指定条
            {
                get_load_profile_specify_items2();

            }
            else if(DLMS62056_data_read.len == 0x48)
            {
                get_load_profile_specify_time2();


            }
        }
        break;

        case 3:
        {
            FLASH_DataLayer_operation(flash_MAINDATA_READ, DATALAYER_OPERATION_loadprofile_configure);
            int nonZeroCount = countNonZeroElements(flash_MainData.flash_loadprofile_configure.loadprofile_configure_data2, 198, 0x00);//数组中非零元素个数
            outputVariableData(flash_MainData.flash_loadprofile_configure.loadprofile_configure_data2, nonZeroCount);

        }
        break;

        case 4:
        {
            uint8_t load_profile_time[] = {flash_MainData.loadprofile_capture_period.capture_period[4], flash_MainData.loadprofile_capture_period.capture_period[5], flash_MainData.loadprofile_capture_period.capture_period[6], flash_MainData.loadprofile_capture_period.capture_period[7]};
            outputVariableData(load_profile_time, 4);
        }
        break;

        case 7:
        {

            uint8_t load_profile_start_index_data[10] = {0}; // Assuming a maximum of 10 bytes for demonstration
            int num_bytes = int_to_specific_mapped_hex_bytes(load_profile_start_index, load_profile_start_index_data);
            outputVariableData(load_profile_start_index_data, num_bytes);
        }
        break;

        case 8:
        {
            uint8_t load_profile_end_index_data[20] = {0}; // Assuming a maximum of 10 bytes for demonstration
            int num_bytes = int_to_specific_mapped_hex_bytes(load_profile_end_index, load_profile_end_index_data);
            outputVariableData(load_profile_end_index_data, num_bytes);

        }
        break;

    }
}


void profile_configure_read3(void)
{
    switch(Dec_Obs_End[0])
    {

        case 2:
        {

            if(DLMS62056_data_read.len == 0x18)	//读所有条
            {
                get_load_profile_all_items3();
            }
            else if(DLMS62056_data_read.len == 0x22) //读指定条
            {
                get_load_profile_specify_items3();

            }
            else if(DLMS62056_data_read.len == 0x48)
            {
                get_load_profile_specify_time3();


            }
        }
        break;

        case 3:
        {
            FLASH_DataLayer_operation(flash_MAINDATA_READ, DATALAYER_OPERATION_loadprofile_configure);
            int nonZeroCount = countNonZeroElements(flash_MainData.flash_loadprofile_configure.loadprofile_configure_data3, 198, 0x00);//数组中非零元素个数
            outputVariableData(flash_MainData.flash_loadprofile_configure.loadprofile_configure_data3, nonZeroCount);

        }
        break;

        case 4:
        {
            uint8_t load_profile_time[] = {flash_MainData.loadprofile_capture_period.capture_period[4], flash_MainData.loadprofile_capture_period.capture_period[5], flash_MainData.loadprofile_capture_period.capture_period[6], flash_MainData.loadprofile_capture_period.capture_period[7]};
            outputVariableData(load_profile_time, 4);
        }
        break;

        case 7:
        {
            uint8_t load_profile_start_index_data[10] = {0}; // Assuming a maximum of 10 bytes for demonstration
            int num_bytes = int_to_specific_mapped_hex_bytes(load_profile_start_index, load_profile_start_index_data);
            outputVariableData(load_profile_start_index_data, num_bytes);
        }
        break;

        case 8:
        {
            uint8_t load_profile_end_index_data[20] = {0}; // Assuming a maximum of 10 bytes for demonstration
            int num_bytes = int_to_specific_mapped_hex_bytes(load_profile_end_index, load_profile_end_index_data);
            outputVariableData(load_profile_end_index_data, num_bytes);

        }
        break;

    }
}



void profile_configure_read4(void)
{
    switch(Dec_Obs_End[0])
    {

        case 2:
        {

            if(DLMS62056_data_read.len == 0x18)	//读所有条
            {
                get_load_profile_all_items4();
            }
            else if(DLMS62056_data_read.len == 0x22) //读指定条
            {
                get_load_profile_specify_items4();

            }
            else if(DLMS62056_data_read.len == 0x48)
            {
                get_load_profile_specify_time4();


            }
        }
        break;

        case 3:
        {
            FLASH_DataLayer_operation(flash_MAINDATA_READ, DATALAYER_OPERATION_loadprofile_configure);
            int nonZeroCount = countNonZeroElements(flash_MainData.flash_loadprofile_configure.loadprofile_configure_data4, 198, 0x00);//数组中非零元素个数
            outputVariableData(flash_MainData.flash_loadprofile_configure.loadprofile_configure_data4, nonZeroCount);

        }
        break;

        case 4:
        {
            uint8_t load_profile_time[] = {flash_MainData.loadprofile_capture_period.capture_period[4], flash_MainData.loadprofile_capture_period.capture_period[5], flash_MainData.loadprofile_capture_period.capture_period[6], flash_MainData.loadprofile_capture_period.capture_period[7]};
            outputVariableData(load_profile_time, 4);
        }
        break;

        case 7:
        {
            uint8_t load_profile_start_index_data[10] = {0}; // Assuming a maximum of 10 bytes for demonstration
            int num_bytes = int_to_specific_mapped_hex_bytes(load_profile_start_index, load_profile_start_index_data);
            outputVariableData(load_profile_start_index_data, num_bytes);
        }
        break;

        case 8:
        {
            uint8_t load_profile_end_index_data[20] = {0}; // Assuming a maximum of 10 bytes for demonstration
            int num_bytes = int_to_specific_mapped_hex_bytes(load_profile_end_index, load_profile_end_index_data);
            outputVariableData(load_profile_end_index_data, num_bytes);

        }
        break;

    }
}



//写
void demand_configure_write(void)
{
    switch(Dec_Obs_End[0])
    {
        case 8:
            memcpy(&MainData.demad_register.period_data, &DLMS62056_data_write.data[0], 2);
            memset(&DLMS62056_data_write, 0, sizeof(DLMS62056_data_write));
            DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_DEMAND_REGISTER);
            //uart0_SendBuf(MainData.demad_register.period_data,2);

            DLMS62056_write_response();
            break;

        case 9:
            memcpy(&MainData.demad_register.number_of_period_data, &DLMS62056_data_write.data[0], 2);
            memset(&DLMS62056_data_write, 0, sizeof(DLMS62056_data_write));
            DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_DEMAND_REGISTER);
            DLMS62056_write_response();
            change_setting_event();
            break;//如果在break后面，由于break直接跳出了，不会执行后面的



    }
}

uint8_t calendar_setting_season_size = 0;
uint8_t calendar_setting_week_size = 0;
uint8_t calendar_setting_day_size = 0;
uint8_t calendar_setting_season_flag = 0;
uint8_t calendar_setting_week_flag = 0;
uint8_t calendar_setting_day_flag = 0;
void activity_calendar_write(void)
{
    switch(Dec_Obs_End[0])
    {

        case 6://name
        {
            memset(&MainData.calendar_setting, 0, sizeof(MainData.calendar_setting));
            int nonZeroCount = countNonZeroElements(DLMS62056_data_write.data, 2, 0x00);//数组中非零元素个数
            //int nonZeroCount = strlen((char *)DLMS62056_data_write.data);
            memcpy(&MainData.calendar_setting.calendar_setting_name, &DLMS62056_data_write.data[0], nonZeroCount);
            memset(&DLMS62056_data_write, 0, sizeof(DLMS62056_data_write));
            DLMS62056_write_response();
        }
        break;


        case 7: //season
        {
            calendar_setting_week_flag = 0;
            calendar_setting_day_flag = 0;
            //int nonZeroCount = strlen((char *)DLMS62056_data_write.data);
            int nonZeroCount = countNonZeroElements(DLMS62056_data_write.data, 32, 0x00);//数组中非零元素个数
            memcpy(&MainData.calendar_setting.calendar_setting_season, &DLMS62056_data_write.data[0], nonZeroCount);
            memset(&DLMS62056_data_write, 0, sizeof(DLMS62056_data_write));
            calendar_setting_season_flag = 1;
            calendar_setting_season_size = 32;
            DLMS62056_write_response();
        }
        break;


        case 8:  //week
        {
            calendar_setting_season_flag = 0;
            calendar_setting_day_flag = 0;
            //int nonZeroCount = strlen((char *)DLMS62056_data_write.data);
            int nonZeroCount = countNonZeroElements(DLMS62056_data_write.data, 18, 0x00);//数组中非零元素个数
            memcpy(&MainData.calendar_setting.calendar_setting_week, &DLMS62056_data_write.data[0], nonZeroCount);
            memset(&DLMS62056_data_write, 0, sizeof(DLMS62056_data_write));
            calendar_setting_week_flag = 1;
            calendar_setting_week_size = 18;
            DLMS62056_write_response();


        }
        break;


        case 9:  //day
        {
            calendar_setting_season_flag = 0;
            calendar_setting_week_flag = 0;
            //int nonZeroCount = strlen((char *)DLMS62056_data_write.data);
            int nonZeroCount = countNonZeroElements(DLMS62056_data_write.data, 50, 0x00);//数组中非零元素个数

            if((DLMS62056_data_write.data[0] == 0x30) && (DLMS62056_data_write.data[1] == 0xB1))
            {
                memcpy(&MainData.calendar_setting.calendar_setting_day1, &DLMS62056_data_write.data[0], nonZeroCount);
            }
            else if((DLMS62056_data_write.data[0] == 0x30) && (DLMS62056_data_write.data[1] == 0xB2))
            {
                memcpy(&MainData.calendar_setting.calendar_setting_day2, &DLMS62056_data_write.data[0], nonZeroCount);
            }
            else if((DLMS62056_data_write.data[0] == 0x30) && (DLMS62056_data_write.data[1] == 0x33))
            {
                memcpy(&MainData.calendar_setting.calendar_setting_day3, &DLMS62056_data_write.data[0], nonZeroCount);
            }
            else if((DLMS62056_data_write.data[0] == 0x30) && (DLMS62056_data_write.data[1] == 0xB4))
            {
                memcpy(&MainData.calendar_setting.calendar_setting_day4, &DLMS62056_data_write.data[0], nonZeroCount);
            }
            else if((DLMS62056_data_write.data[0] == 0x30) && (DLMS62056_data_write.data[1] == 0x35))
            {
                memcpy(&MainData.calendar_setting.calendar_setting_day5, &DLMS62056_data_write.data[0], nonZeroCount);
            }
            else if((DLMS62056_data_write.data[0] == 0x30) && (DLMS62056_data_write.data[1] == 0x36))
            {
                memcpy(&MainData.calendar_setting.calendar_setting_day6, &DLMS62056_data_write.data[0], nonZeroCount);
            }
            else if((DLMS62056_data_write.data[0] == 0x30) && (DLMS62056_data_write.data[1] == 0xB7))
            {
                memcpy(&MainData.calendar_setting.calendar_setting_day7, &DLMS62056_data_write.data[0], nonZeroCount);
            }
            else if((DLMS62056_data_write.data[0] == 0x30) && (DLMS62056_data_write.data[1] == 0xB8))
            {
                memcpy(&MainData.calendar_setting.calendar_setting_day8, &DLMS62056_data_write.data[0], nonZeroCount);
            }

            memset(&DLMS62056_data_write, 0, sizeof(DLMS62056_data_write));
            calendar_setting_day_flag = 1;
            DLMS62056_write_response();
        }
        break;

        case 10:
        {
            calendar_setting_season_flag = 0;
            calendar_setting_week_flag = 0;
            calendar_setting_day_flag = 0;
            setting_day_flag = 1;
            memset(&MainData.calendar_setting.calendar_setting_end, 0, sizeof(MainData.calendar_setting.calendar_setting_name) / sizeof(MainData.calendar_setting.calendar_setting_end[0]));
            int nonZeroCount = countNonZeroElements(DLMS62056_data_write.data, 24, 0x00);//数组中非零元素个数
            //int nonZeroCount = strlen((char *)DLMS62056_data_write.data);
            memcpy(&MainData.calendar_setting.calendar_setting_end, &DLMS62056_data_write.data[0], nonZeroCount);
            memset(&DLMS62056_data_write, 0, sizeof(DLMS62056_data_write));
            DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_calendar_setting);
            //memset(&password_write.password,0,sizeof(password_write.password));	//清除密码
            DLMS62056_write_response();
        }
        break;



    }
}

uint32_t billing_configure_size = 0;
uint8_t billing_configure_flag = 0;
void billing_configure_write(void)
{

    memset(&MainData.billing_configure, 0, sizeof(MainData.billing_configure));
    //write_setting_flag = 1;
    int nonZeroCount = countNonZeroElements(DLMS62056_data_write.data, 22, 0x00);
    //int nonZeroCount = strlen((char *)DLMS62056_data_write.data);
    memcpy(&MainData.billing_configure.billing_configure_data, &DLMS62056_data_write.data[0], nonZeroCount);
    //uart0_SendBuf(MainData.billing_configure.billing_configure_data,22);
    memset(&DLMS62056_data_write, 0, sizeof(DLMS62056_data_write));
    billing_configure_size = 22;
    billing_configure_flag = 1;
    DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_Billing_configure);
    DLMS62056_write_response();


}

void end_of_billing_write(void)
{
    memset(&MainData.end_of_billing.end_of_billing_data, 0, sizeof(MainData.end_of_billing.end_of_billing_data));
    int nonZeroCount = countNonZeroElements(DLMS62056_data_write.data, 24, 0x00);//数组中非零元素个数

    //int nonZeroCount = strlen((char *)DLMS62056_data_write.data);
    for (int i = 0; i < nonZeroCount; i++)
    {
        // 将最高位置 0
        DLMS62056_data_write.data[i] &= 0x7F;
        // 将结果赋值给原数组元素
        DLMS62056_data_write.data[i] =  DLMS62056_data_write.data[i];
    }

    memcpy(&MainData.end_of_billing.end_of_billing_data, &DLMS62056_data_write.data[0], nonZeroCount);
    memset(&DLMS62056_data_write, 0, sizeof(DLMS62056_data_write));
    DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_end_of_billing);
    //billing_configure_flag=1;
    //billing_iscreate = 0;//重置生成状态
    DLMS62056_write_response();
    change_setting_event();
}

void meter_number_write(void)
{
    memset(&MainData.meter_info.meter_num, 0, sizeof(MainData.meter_info.meter_num));
    int nonZeroCount = countNonZeroElements(DLMS62056_data_write.data, 10, 0x00);//数组中非零元素个数

    //int nonZeroCount = strlen((char *)DLMS62056_data_write.data);
    // 遍历数组，将每个元素的最高位从1变成0
    for (int i = 0; i < nonZeroCount; i++)
    {
        DLMS62056_data_write.data[i] &= 0x7F;  // 使用掩码 0x7F 清除最高位
    }

    memcpy(&MainData.meter_info.meter_num, &DLMS62056_data_write.data[0], nonZeroCount);
    memset(&DLMS62056_data_write, 0, sizeof(DLMS62056_data_write));
    DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_METER_INFO);
    //memset(&password_write.password,0,sizeof(password_write.password));	//清除密码
    DLMS62056_write_response();
}



uint8_t clock_change_flag = 0;
void clock_write(void)
{
    switch(Dec_Obs_End[0])
    {
        case 2:
        {
            memcpy(&MainData.time_clock.clock_data, &DLMS62056_data_write.data[0], 24);
            memset(&DLMS62056_data_write, 0, sizeof(DLMS62056_data_write));
            DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_CLOCK);
            rtc_write_chage();
            clock_change_flag = 1;
            gui_alert_report_Event |= FLAG_ALERT_TIME_SET;  //时钟设置事件上报  
            //memset(&password_write.password,0,sizeof(password_write.password));	//清除密码
            //uart0_SendBuf(MainData.demad_register.period_data,2);
            DLMS62056_write_response();
        }

        case 3:
        {
            memset(&DLMS62056_data_write, 0, sizeof(DLMS62056_data_write));
            DLMS62056_write_response();
        }

        case 5:
        {
            memset(&DLMS62056_data_write, 0, sizeof(DLMS62056_data_write));
            DLMS62056_write_response();
        }

        case 6:
        {
            memset(&DLMS62056_data_write, 0, sizeof(DLMS62056_data_write));
            DLMS62056_write_response();
        }

        case 7:
        {
            memset(&DLMS62056_data_write, 0, sizeof(DLMS62056_data_write));
            DLMS62056_write_response();
        }

        case 8:
        {
            memset(&DLMS62056_data_write, 0, sizeof(DLMS62056_data_write));
            DLMS62056_write_response();

        }

        if(clock_change_flag)
        {
            //时钟更新事件
            change_setting_event();
            clock_change_flag = 0;
        }
    }
}



uint16_t loadprofile_configure1_size = 0;
uint8_t loadprofile_configure1_flag = 0;
uint16_t loadprofile_configure2_size = 0;
uint8_t loadprofile_configure2_flag = 0;
uint16_t loadprofile_configure3_size = 0;
uint8_t loadprofile_configure3_flag = 0;
uint16_t loadprofile_configure4_size = 0;
uint8_t loadprofile_configure4_flag = 0;
void load_profile_write1(void)
{
//			 Delay_ms(5);
//			 log_print(0X05,"%d",Dec_Obs_End[0]);
    switch(Dec_Obs_End[0])
    {
        case 3:
        {

//										Delay_ms(5);
//										log_print(0X05,"write1");
            WDT_Clear();
            memset(&flash_MainData.flash_loadprofile_configure.loadprofile_configure_data1, 0, sizeof(flash_MainData.flash_loadprofile_configure.loadprofile_configure_data1));
            int nonZeroCount = countNonZeroElements(DLMS62056_data_write.data, 22, 0x00);
            //int nonZeroCount = strlen((char *)DLMS62056_data_write.data);
            memcpy(flash_MainData.flash_loadprofile_configure.loadprofile_configure_data1, &DLMS62056_data_write.data[0], nonZeroCount);
            memset(&DLMS62056_data_write, 0, sizeof(DLMS62056_data_write));
            loadprofile_configure1_size = 22;
            loadprofile_configure1_flag = 1;
            FLASH_DataLayer_operation(flash_MAINDATA_WRITE, DATALAYER_OPERATION_loadprofile_configure);
            DLMS62056_write_response();

        }
        break;

        case 4:
        {
            WDT_Clear();
            //loadprofile_configure1_flag=0;
            memset(&flash_MainData.loadprofile_capture_period.capture_period, 0, sizeof(flash_MainData.loadprofile_capture_period.capture_period));
            memcpy(flash_MainData.loadprofile_capture_period.capture_period, &DLMS62056_data_write.data[0], 8);
            memset(&DLMS62056_data_write, 0, sizeof(DLMS62056_data_write));
            FLASH_DataLayer_operation(flash_MAINDATA_WRITE, DATALAYER_OPERATION_loadprofile_capture_period);

            uint8_t load_profile_setting_time[4] = {flash_MainData.loadprofile_capture_period.capture_period[4], flash_MainData.loadprofile_capture_period.capture_period[5],
                                                    flash_MainData.loadprofile_capture_period.capture_period[6], flash_MainData.loadprofile_capture_period.capture_period[7]
                                                   };
            load_profile_period = ((load_profile_setting_time[0] & 0x7F - 0x30) * 1000) + ((load_profile_setting_time[1] & 0x7F - 0x30) * 100) + ((load_profile_setting_time[2] & 0x7F - 0x30) * 10) + (load_profile_setting_time[3] & 0x7F - 0x30);

            DLMS62056_write_response();
            change_setting_event();

        }
        break;
    }


}


void load_profile_write2(void)
{

    switch(Dec_Obs_End[0])
    {
        case 3:
        {
            WDT_Clear();
            memset(&flash_MainData.flash_loadprofile_configure.loadprofile_configure_data2, 0, sizeof(flash_MainData.flash_loadprofile_configure.loadprofile_configure_data2));
            int nonZeroCount = countNonZeroElements(DLMS62056_data_write.data, 22, 0x00);
            //int nonZeroCount = strlen((char *)DLMS62056_data_write.data);
            memcpy(flash_MainData.flash_loadprofile_configure.loadprofile_configure_data2, &DLMS62056_data_write.data[0], nonZeroCount);
            memset(&DLMS62056_data_write, 0, sizeof(DLMS62056_data_write));
            loadprofile_configure2_size = 22;
            loadprofile_configure2_flag = 1;
            FLASH_DataLayer_operation(flash_MAINDATA_WRITE, DATALAYER_OPERATION_loadprofile_configure);
            DLMS62056_write_response();

        }
        break;

        case 4:
        {
            WDT_Clear();
            //loadprofile_configure2_flag=0;
            memset(&flash_MainData.loadprofile_capture_period.capture_period, 0, sizeof(flash_MainData.loadprofile_capture_period.capture_period));
            memcpy(flash_MainData.loadprofile_capture_period.capture_period, &DLMS62056_data_write.data[0], 8);
            memset(&DLMS62056_data_write, 0, sizeof(DLMS62056_data_write));
            FLASH_DataLayer_operation(flash_MAINDATA_WRITE, DATALAYER_OPERATION_loadprofile_capture_period);
            uint8_t load_profile_setting_time[4] = {flash_MainData.loadprofile_capture_period.capture_period[4], flash_MainData.loadprofile_capture_period.capture_period[5],
                                                    flash_MainData.loadprofile_capture_period.capture_period[6], flash_MainData.loadprofile_capture_period.capture_period[7]
                                                   };
            load_profile_period = ((load_profile_setting_time[0] & 0x7F - 0x30) * 1000) + ((load_profile_setting_time[1] & 0x7F - 0x30) * 100) + ((load_profile_setting_time[2] & 0x7F - 0x30) * 10) + (load_profile_setting_time[3] & 0x7F - 0x30);

            DLMS62056_write_response();
            change_setting_event();

        }
        break;
    }


}


void load_profile_write3(void)
{

    switch(Dec_Obs_End[0])
    {
        case 3:
        {
            WDT_Clear();
            memset(&flash_MainData.flash_loadprofile_configure.loadprofile_configure_data3, 0, sizeof(flash_MainData.flash_loadprofile_configure.loadprofile_configure_data3));
            int nonZeroCount = countNonZeroElements(DLMS62056_data_write.data, 22, 0x00);
            //int nonZeroCount = strlen((char *)DLMS62056_data_write.data);
            memcpy(flash_MainData.flash_loadprofile_configure.loadprofile_configure_data3, &DLMS62056_data_write.data[0], nonZeroCount);
            memset(&DLMS62056_data_write, 0, sizeof(DLMS62056_data_write));
            loadprofile_configure3_size = 22;
            loadprofile_configure3_flag = 1;
            FLASH_DataLayer_operation(flash_MAINDATA_WRITE, DATALAYER_OPERATION_loadprofile_configure);
            DLMS62056_write_response();

        }
        break;

        case 4:
        {
            WDT_Clear();
            //loadprofile_configure3_flag=0;
            memset(&flash_MainData.loadprofile_capture_period.capture_period, 0, sizeof(flash_MainData.loadprofile_capture_period.capture_period));
            memcpy(flash_MainData.loadprofile_capture_period.capture_period, &DLMS62056_data_write.data[0], 8);
            memset(&DLMS62056_data_write, 0, sizeof(DLMS62056_data_write));
            FLASH_DataLayer_operation(flash_MAINDATA_WRITE, DATALAYER_OPERATION_loadprofile_capture_period);
            uint8_t load_profile_setting_time[4] = {flash_MainData.loadprofile_capture_period.capture_period[4], flash_MainData.loadprofile_capture_period.capture_period[5],
                                                    flash_MainData.loadprofile_capture_period.capture_period[6], flash_MainData.loadprofile_capture_period.capture_period[7]
                                                   };
            load_profile_period = ((load_profile_setting_time[0] & 0x7F - 0x30) * 1000) + ((load_profile_setting_time[1] & 0x7F - 0x30) * 100) + ((load_profile_setting_time[2] & 0x7F - 0x30) * 10) + (load_profile_setting_time[3] & 0x7F - 0x30);

            DLMS62056_write_response();
            change_setting_event();

        }
        break;
    }


}



void load_profile_write4(void)
{

    switch(Dec_Obs_End[0])
    {
        case 3:
        {
            WDT_Clear();
            memset(&flash_MainData.flash_loadprofile_configure.loadprofile_configure_data4, 0, sizeof(flash_MainData.flash_loadprofile_configure.loadprofile_configure_data4));
            int nonZeroCount = countNonZeroElements(DLMS62056_data_write.data, 22, 0x00);
            //int nonZeroCount = strlen((char *)DLMS62056_data_write.data);
            memcpy(flash_MainData.flash_loadprofile_configure.loadprofile_configure_data4, &DLMS62056_data_write.data[0], nonZeroCount);
            memset(&DLMS62056_data_write, 0, sizeof(DLMS62056_data_write));
            loadprofile_configure4_size = 22;
            loadprofile_configure4_flag = 1;
            FLASH_DataLayer_operation(flash_MAINDATA_WRITE, DATALAYER_OPERATION_loadprofile_configure);
            DLMS62056_write_response();

        }
        break;

        case 4:
        {
            WDT_Clear();
            //loadprofile_configure4_flag=0;
            memset(&flash_MainData.loadprofile_capture_period.capture_period, 0, sizeof(flash_MainData.loadprofile_capture_period.capture_period));
            memcpy(flash_MainData.loadprofile_capture_period.capture_period, &DLMS62056_data_write.data[0], 8);
            memset(&DLMS62056_data_write, 0, sizeof(DLMS62056_data_write));
            FLASH_DataLayer_operation(flash_MAINDATA_WRITE, DATALAYER_OPERATION_loadprofile_capture_period);
            uint8_t load_profile_setting_time[4] = {flash_MainData.loadprofile_capture_period.capture_period[4], flash_MainData.loadprofile_capture_period.capture_period[5],
                                                    flash_MainData.loadprofile_capture_period.capture_period[6], flash_MainData.loadprofile_capture_period.capture_period[7]
                                                   };
            load_profile_period = ((load_profile_setting_time[0] & 0x7F - 0x30) * 1000) + ((load_profile_setting_time[1] & 0x7F - 0x30) * 100) + ((load_profile_setting_time[2] & 0x7F - 0x30) * 10) + (load_profile_setting_time[3] & 0x7F - 0x30);

            DLMS62056_write_response();
            change_setting_event();

        }
        break;
    }


}

uint16_t scroll_dispaly_configure_size = 0;
uint8_t scroll_dispaly_configure_flag = 0;
uint16_t manual_display_configure_size = 0;
uint8_t manual_display_configure_flag = 0;
uint8_t scroll_display_config_flag = 0;
uint8_t manual_display_config_flag = 0;
void scroll_dispaly_configure_write(void)
{

    memset(&MainData.scroll_display_configure, 0, sizeof(MainData.scroll_display_configure));
    int nonZeroCount = countNonZeroElements(DLMS62056_data_write.data, 22, 0x00);
    //int nonZeroCount = strlen((char *)DLMS62056_data_write.data);
    memcpy(&MainData.scroll_display_configure.scroll_display_configure_data, &DLMS62056_data_write.data[0], nonZeroCount);
    memset(&DLMS62056_data_write, 0, sizeof(DLMS62056_data_write));
    scroll_dispaly_configure_size = 22;
    scroll_dispaly_configure_flag = 1;
    scroll_display_config_flag = 0;
    DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_scroll_display_configure);
    first_scroll_flag = 1;
    DLMS62056_write_response();

}

void manual_dispaly_configure_write(void)
{
    memset(&MainData.manual_display_configure, 0, sizeof(MainData.manual_display_configure));
    int nonZeroCount = countNonZeroElements(DLMS62056_data_write.data, 22, 0x00);
    //int nonZeroCount = strlen((char *)DLMS62056_data_write.data);
    memcpy(&MainData.manual_display_configure.manual_display_configure_data, &DLMS62056_data_write.data[0], nonZeroCount);
    memset(&DLMS62056_data_write, 0, sizeof(DLMS62056_data_write));
    manual_display_configure_size = 22;
    manual_display_configure_flag = 1;
    manual_display_config_flag = 0;
    DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_manual_display_configure);
    first_manual_flag = 1;
    DLMS62056_write_response();
}

//copyDataAndHandle(&MainData, &DLMS62056_rx, MainData.scroll_display_configure.scroll_display_configure_data,
//&scroll_dispaly_configure_size, 10, &scroll_display_config_flag);
// 提取公共的复制数据逻辑到函数
// 	屏幕配置公共处理
// Jay
void copyDataAndHandle(MainData_t *MainData, DLMS62056_rx_t *DLMS62056_rx, uint8_t *targetArray,
                       uint16_t *configSize, uint8_t groupSize, uint8_t *targetFlag)
{
    for (uint16_t i = 0; i < 22; i++)
    {
        targetArray[(*configSize)++] = DLMS62056_rx->buf[i + 5];
    }

    uint32_t now_item = *configSize / 22;

    if ((now_item == groupSize && *targetFlag < 6) || (now_item == 4 && *targetFlag == 6))
    {
        targetArray[(*configSize)++] = 0x00;

        if (*targetFlag < 6)
        {
            // 更新标志位
            (*targetFlag)++;
        }

        *configSize = 0;
    }
}



uint8_t standard_event_reset_flag = 0;
uint8_t standard_event_count = 0;
uint8_t fraud_event_reset_flag = 0;
uint8_t fraud_event_count = 0;
uint8_t power_quality_event_reset_flag = 0;
uint8_t power_quality_event_count = 0;
uint8_t clear_event_record_flag = 0;
uint8_t clear_event_record_count = 0;

uint8_t md_reset_flag = 0;
uint8_t md_reset_count = 0;


void event_reset_write(void)
{
    standard_event_reset_flag = 1;
    standard_event_count = 10;

    fraud_event_reset_flag = 1;
    fraud_event_count = 20;

    power_quality_event_reset_flag = 1;
    power_quality_event_count = 30;

    clear_event_record_flag = 1;
    clear_event_record_count = 15;

    DLMS62056_write_response();
}


void md_reset_write(void)
{
    md_reset_flag = 1;
    md_reset_count = 40;
    DLMS62056_write_response();
}





void alarm_reset(void)//标志位清零
{
    bypass_detection_flag = 0;
    lcd_terminal_open_flag = 0;
    lcd_top_open_flag = 0;
}

void alarm_reset_write(void)
{
    alarm_reset();//标志位清零
    DLMS62056_write_response();
}

void active_billing_reset_write(void)
{
    DLMS62056_write_response();
}


void password_setup_write(void)
{
    switch(Dec_Obs_End[0])
    {
        case 7:
        {
            memset(&MainData.password_setting.password_level1, 0, sizeof(MainData.password_setting.password_level1));
            int nonZeroCount = countNonZeroElements(DLMS62056_data_write.data, 8, 0x00);

            //int nonZeroCount = strlen((char *)DLMS62056_data_write.data);
            if(nonZeroCount != 8)
            {
                uint8_t password_init[8] = {0xB1, 0xB2, 0x33, 0xB4, 0x35, 0x36, 0xB7, 0xB8};
                memcpy(&MainData.password_setting.password_level1, &password_init[0], 8);
            }
            else
            {
                memcpy(&MainData.password_setting.password_level1, &DLMS62056_data_write.data[0], 8);
            }

            memset(&DLMS62056_data_write, 0, sizeof(DLMS62056_data_write));
            DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_SECRET_SETTING);
            DLMS62056_write_response();

        }
        break;

        case 8:
        {
            memset(&MainData.password_setting.password_level2, 0, sizeof(MainData.password_setting.password_level2));
            int nonZeroCount = countNonZeroElements(DLMS62056_data_write.data, 8, 0x00);

            //int nonZeroCount = strlen((char *)DLMS62056_data_write.data);
            if(nonZeroCount != 8)
            {
                uint8_t password_init[8] = {0xB1, 0xB2, 0x33, 0xB4, 0x35, 0x36, 0xB7, 0xB8};
                memcpy(&MainData.password_setting.password_level2, &password_init[0], 8);
            }
            else
            {
                memcpy(&MainData.password_setting.password_level2, &DLMS62056_data_write.data[0], 8);
            }

            memset(&DLMS62056_data_write, 0, sizeof(DLMS62056_data_write));
            DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_SECRET_SETTING);
            DLMS62056_write_response();


        }
        break;

        case 9:
        {
            memset(&MainData.password_setting.password_level3, 0, sizeof(MainData.password_setting.password_level3));
            int nonZeroCount = countNonZeroElements(DLMS62056_data_write.data, 8, 0x00);

            //int nonZeroCount = strlen((char *)DLMS62056_data_write.data);
            if(nonZeroCount != 8)
            {
                uint8_t password_init[8] = {0xB1, 0xB2, 0x33, 0xB4, 0x35, 0x36, 0xB7, 0xB8};
                memcpy(&MainData.password_setting.password_level3, &password_init[0], 8);
            }
            else
            {
                memcpy(&MainData.password_setting.password_level3, &DLMS62056_data_write.data[0], 8);
            }

            memset(&DLMS62056_data_write, 0, sizeof(DLMS62056_data_write));
            DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_SECRET_SETTING);
            DLMS62056_write_response();

        }
        break;
    }
}

uint8_t scroll_screen_add_flag = 0;
uint8_t	scroll_screen_add_count = 0;
void configure_data_storage(void)
{
    if(billing_configure_flag == 1)
    {
        WDT_Clear();
        DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_Billing_configure);
        billing_configure_flag = 0;
    }
    else if(scroll_dispaly_configure_flag == 1)
    {
        WDT_Clear();
        DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_scroll_display_configure);
        WDT_Clear();
        scroll_screen_add_flag = 1;
        scroll_screen_add_count = 2;

        scroll_dispaly_configure_flag = 0;

    }
    else if(manual_display_configure_flag == 1)
    {
        WDT_Clear();
        DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_manual_display_configure);
        scroll_screen_add_flag = 1;
        scroll_screen_add_count = 2;
        manual_display_configure_flag = 0;
    }
    else if(loadprofile_configure1_flag == 1)
    {
        WDT_Clear();

        FLASH_DataLayer_operation(flash_MAINDATA_WRITE, DATALAYER_OPERATION_loadprofile_configure);
        //log_print(0X05,"11223344");
        loadprofile_configure1_flag = 0;
    }
    else if(loadprofile_configure2_flag == 1)
    {
        WDT_Clear();
        FLASH_DataLayer_operation(flash_MAINDATA_WRITE, DATALAYER_OPERATION_loadprofile_configure);
        loadprofile_configure2_flag = 0;
    }
    else if(loadprofile_configure3_flag == 1)
    {
        WDT_Clear();
        FLASH_DataLayer_operation(flash_MAINDATA_WRITE, DATALAYER_OPERATION_loadprofile_configure);
        loadprofile_configure3_flag = 0;
    }
    else if(loadprofile_configure4_flag == 1)
    {
        WDT_Clear();
        FLASH_DataLayer_operation(flash_MAINDATA_WRITE, DATALAYER_OPERATION_loadprofile_configure);
        loadprofile_configure4_flag = 0;
    }



}


/**********************************************************************
**函数原型:	void process_read_function_map(dlms62056_bcs_read_fun_t* function_map, int map_size)
**函数作用:	读功能函数obs码映射
**入口参数:
**出口参数:
**备    注:	无
************************************************************************/
void process_read_function_map(dlms62056_bcs_read_fun_t* function_map, int map_size)
{
    for (int i = 0; i < map_size; i++)
    {
        if (memcmp(function_map[i].coding, Dec_Obs, sizeof(Dec_Obs)) == 0)
        {
            function_map[i].read_store_function();
        }
    }

    memset(Dec_Obs, 0, sizeof(Dec_Obs) / sizeof(Dec_Obs[0]));
    memset(Dec_Obs_End, 0, sizeof(Dec_Obs_End) / sizeof(Dec_Obs_End[0]));
}
uint8_t password_rank_P1_P2_FALG = 0;
uint8_t password_rank_P1_FALG = 0;
/**********************************************************************
**函数原型:	void DLMS62056_DATA_analysis(void)
**函数作用:	62056协议密码、读、写、结束协议分析及应答
**入口参数:	无
**出口参数:	无
**备    注:	无
************************************************************************/
void DLMS62056_DATA_analysis()  //协议分析
{
    //密码
    if((DLMS62056_data_read.password_rank[0] == 0x50) && ((DLMS62056_data_read.password_rank[1] == 0x33) || (DLMS62056_data_read.password_rank[1] == 0xB2) || (DLMS62056_data_read.password_rank[1] == 0xB1)))
    {
        uint8_t DLMS62056_password_response[3] = {0xFF, 0x06};
        uart0_SendBuf(DLMS62056_password_response, 2);
        uart1_sendbuf(DLMS62056_password_response, 2);
        uart2_sendbuf(DLMS62056_password_response, 2);
    }
    //读
    else if(DLMS62056_data_read.read[0] == 0xD2 && (DLMS62056_data_read.read[1] == 0xB1 || DLMS62056_data_read.read[1] == 0x33))
    {

        hex_to_dec_read();

        if(DLMS62056_data_read.control_code[3] == 0xB1 || DLMS62056_data_read.control_code[3] == 0xB8) //单条
        {
            dlms62056_bcs_read_fun_t sin_read_function_map[] = {single_read_fun_map};
            process_read_function_map(sin_read_function_map, sizeof(sin_read_function_map) / sizeof(sin_read_function_map[0]));

        }

        else if(DLMS62056_data_read.control_code[3] == 0x33) //两条
        {
            if((Dec_Obs[3] == 0) && ((Dec_Obs[4] == 6) || (Dec_Obs[4] == 3)) && (Dec_Obs[6] == 255)) // nominal_parameters
            {
                dlms62056_bcs_read_fun_t double_read_function_map[] = {double_nominal_parameters_map};
                process_read_function_map(double_read_function_map, sizeof(double_read_function_map) / sizeof(double_read_function_map[0]));

            }
            else if(Dec_Obs[4] == 8) //energy_register
            {
                switch(Dec_Obs[6])
                {
                    case 255:
                    {
                        dlms62056_bcs_read_fun_t double_read_function_map[] = {double_energy_register_map};
                        process_read_function_map(double_read_function_map, sizeof(double_read_function_map) / sizeof(double_read_function_map[0]));
                    }
                    break;

                    case 101:
                    {
                        dlms62056_bcs_read_fun_t double_read_function_map[] = {double_history_energy_101_map};
                        process_read_function_map(double_read_function_map, sizeof(double_read_function_map) / sizeof(double_read_function_map[0]));
                    }
                    break;

                    case 102:
                    {
                        dlms62056_bcs_read_fun_t double_read_function_map[] = {double_history_energy_102_map};
                        process_read_function_map(double_read_function_map, sizeof(double_read_function_map) / sizeof(double_read_function_map[0]));
                    }
                    break;

                    case 103:
                    {
                        dlms62056_bcs_read_fun_t double_read_function_map[] = {double_history_energy_103_map};
                        process_read_function_map(double_read_function_map, sizeof(double_read_function_map) / sizeof(double_read_function_map[0]));
                    }
                    break;

                    case 104:
                    {
                        dlms62056_bcs_read_fun_t double_read_function_map[] = {double_history_energy_104_map};
                        process_read_function_map(double_read_function_map, sizeof(double_read_function_map) / sizeof(double_read_function_map[0]));
                    }
                    break;

                    case 105:
                    {
                        dlms62056_bcs_read_fun_t double_read_function_map[] = {double_history_energy_105_map};
                        process_read_function_map(double_read_function_map, sizeof(double_read_function_map) / sizeof(double_read_function_map[0]));
                    }
                    break;

                    case 106:
                    {
                        dlms62056_bcs_read_fun_t double_read_function_map[] = {double_history_energy_106_map};
                        process_read_function_map(double_read_function_map, sizeof(double_read_function_map) / sizeof(double_read_function_map[0]));
                    }
                    break;

                    case 107:
                    {
                        dlms62056_bcs_read_fun_t double_read_function_map[] = {double_history_energy_107_map};
                        process_read_function_map(double_read_function_map, sizeof(double_read_function_map) / sizeof(double_read_function_map[0]));
                    }
                    break;

                    case 108:
                    {
                        dlms62056_bcs_read_fun_t double_read_function_map[] = {double_history_energy_108_map};
                        process_read_function_map(double_read_function_map, sizeof(double_read_function_map) / sizeof(double_read_function_map[0]));
                    }
                    break;

                    case 109:
                    {
                        dlms62056_bcs_read_fun_t double_read_function_map[] = {double_history_energy_109_map};
                        process_read_function_map(double_read_function_map, sizeof(double_read_function_map) / sizeof(double_read_function_map[0]));
                    }
                    break;

                    case 110:
                    {
                        dlms62056_bcs_read_fun_t double_read_function_map[] = {double_history_energy_110_map};
                        process_read_function_map(double_read_function_map, sizeof(double_read_function_map) / sizeof(double_read_function_map[0]));
                    }
                    break;

                    case 111:
                    {
                        dlms62056_bcs_read_fun_t double_read_function_map[] = {double_history_energy_111_map};
                        process_read_function_map(double_read_function_map, sizeof(double_read_function_map) / sizeof(double_read_function_map[0]));
                    }
                    break;

                    case 112:
                    {
                        dlms62056_bcs_read_fun_t double_read_function_map[] = {double_history_energy_112_map};
                        process_read_function_map(double_read_function_map, sizeof(double_read_function_map) / sizeof(double_read_function_map[0]));
                    }
                    break;

                }

            }

            else if((Dec_Obs[4] == 9) && (Dec_Obs[6] == 255)) //energy_consumption
            {
                dlms62056_bcs_read_fun_t double_read_function_map[] = {double_energy_consumption_map};
                process_read_function_map(double_read_function_map, sizeof(double_read_function_map) / sizeof(double_read_function_map[0]));

            }
            else if((Dec_Obs[4] == 9) && ((Dec_Obs[6] == 101) || (Dec_Obs[6] == 102) || (Dec_Obs[6] == 103) || (Dec_Obs[6] == 104))) //history energy consumption
            {
                dlms62056_bcs_read_fun_t double_read_function_map[] = {double_history_energy_consumption101_104_map};
                process_read_function_map(double_read_function_map, sizeof(double_read_function_map) / sizeof(double_read_function_map[0]));

            }
            else if((Dec_Obs[4] == 9) && ((Dec_Obs[6] == 105) || (Dec_Obs[6] == 106) || (Dec_Obs[6] == 107) || (Dec_Obs[6] == 108)))
            {
                dlms62056_bcs_read_fun_t double_read_function_map[] = {double_history_energy_consumption105_108_map};
                process_read_function_map(double_read_function_map, sizeof(double_read_function_map) / sizeof(double_read_function_map[0]));

            }
            else if((Dec_Obs[4] == 9) && ((Dec_Obs[6] == 109) || (Dec_Obs[6] == 110) || (Dec_Obs[6] == 111) || (Dec_Obs[6] == 112)))
            {
                dlms62056_bcs_read_fun_t double_read_function_map[] = {double_history_energy_consumption109_112_map};
                process_read_function_map(double_read_function_map, sizeof(double_read_function_map) / sizeof(double_read_function_map[0]));

            }
            //variable_parameters
            else if(((Dec_Obs[3] == 32) || (Dec_Obs[3] == 52) || (Dec_Obs[3] == 72) || (Dec_Obs[3] == 31) || (Dec_Obs[3] == 51) || (Dec_Obs[3] == 71) || (Dec_Obs[3] == 15) || (Dec_Obs[3] == 35) || (Dec_Obs[3] == 55) ||
                     (Dec_Obs[3] == 75) || (Dec_Obs[3] == 14) || (Dec_Obs[3] == 13) || (Dec_Obs[3] == 33) || (Dec_Obs[3] == 53) || (Dec_Obs[3] == 73) || (Dec_Obs[3] == 81) || (Dec_Obs[3] == 96)) && ((Dec_Obs[4] == 7) || ((Dec_Obs[4] == 6))) && (Dec_Obs[6] == 255))
            {
                dlms62056_bcs_read_fun_t double_read_function_map[] = {double_variable_parameters_map};
                process_read_function_map(double_read_function_map, sizeof(double_read_function_map) / sizeof(double_read_function_map[0]));

            }


        }

        else if((DLMS62056_data_read.control_code[2] == 0x30) && (DLMS62056_data_read.control_code[3] == 0xB4)) //两条 //max_demand
        {
            if(Dec_Obs[6] == 255)
            {
                dlms62056_bcs_read_fun_t double_read_function_map[] = {double_max_demand_map};
                process_read_function_map(double_read_function_map, sizeof(double_read_function_map) / sizeof(double_read_function_map[0]));
            }
            else if((Dec_Obs[6] == 101) || (Dec_Obs[6] == 102) || (Dec_Obs[6] == 103) || (Dec_Obs[6] == 104))	 //history_max_demand
            {

                dlms62056_bcs_read_fun_t double_read_function_map[] = {double_history_max_demand101_104_map};
                process_read_function_map(double_read_function_map, sizeof(double_read_function_map) / sizeof(double_read_function_map[0]));
            }
            else if((Dec_Obs[6] == 105) || (Dec_Obs[6] == 106) || (Dec_Obs[6] == 107) || (Dec_Obs[6] == 108))
            {

                dlms62056_bcs_read_fun_t double_read_function_map[] = {double_history_max_demand105_108_map};
                process_read_function_map(double_read_function_map, sizeof(double_read_function_map) / sizeof(double_read_function_map[0]));
            }
            else if((Dec_Obs[6] == 109) || (Dec_Obs[6] == 110) || (Dec_Obs[6] == 111) || (Dec_Obs[6] == 112))
            {
                dlms62056_bcs_read_fun_t double_read_function_map[] = {double_history_max_demand109_112_map};
                process_read_function_map(double_read_function_map, sizeof(double_read_function_map) / sizeof(double_read_function_map[0]));

            }

        }

        else if(DLMS62056_data_read.control_code[3] == 0x35) //写后读（两条）  //demand_configure_read
        {
            dlms62056_bcs_read_fun_t double_read_function_map[] = {write_to_read_map};
            process_read_function_map(double_read_function_map, sizeof(double_read_function_map) / sizeof(double_read_function_map[0]));
        }


        else if((DLMS62056_data_read.control_code[2] == 0xB1) && (DLMS62056_data_read.control_code[3] == 0xB4)) //activity_calendar_read
        {
            dlms62056_bcs_read_fun_t double_read_function_map[] = {write_to_read_map};
            process_read_function_map(double_read_function_map, sizeof(double_read_function_map) / sizeof(double_read_function_map[0]));
        }


        else if((DLMS62056_data_read.control_code[3] == 0xB7) && ((DLMS62056_data_read.control_code[5] == 0x30) || (DLMS62056_data_read.control_code[5] == 0xB1))) //多条
        {
            if(Dec_Obs[6] == 255)
            {
                dlms62056_bcs_read_fun_t double_read_function_map[] = {write_to_read_map};
                process_read_function_map(double_read_function_map, sizeof(double_read_function_map) / sizeof(double_read_function_map[0]));
            }
        }
    }
    //写
    else if(((DLMS62056_data_write.write[0] == 0xD7) || (DLMS62056_data_write.write[0] == 0xC5)) && (DLMS62056_data_write.write[1] == 0xB1 || DLMS62056_data_write.write[1] == 0x33))
    {

        hex_to_dec_write();

        if(DLMS62056_data_write.control_code[3] == 0xB1) //单条  end_of_billing_write  meter_number_write
        {
            dlms62056_bcs_read_fun_t double_read_function_map[] = {write_map};
            process_read_function_map(double_read_function_map, sizeof(double_read_function_map) / sizeof(double_read_function_map[0]));
        }
        else if((DLMS62056_data_write.control_code[3] == 0x39) && (password_rank_P1_FALG == 1)) //单条  end_of_billing_write  meter_number_write
        {
            dlms62056_bcs_read_fun_t double_read_function_map[] = {write_map};
            process_read_function_map(double_read_function_map, sizeof(double_read_function_map) / sizeof(double_read_function_map[0]));
        }
        else if((DLMS62056_data_write.control_code[3] == 0x33) && (password_rank_P1_FALG == 1)) //单条  end_of_billing_write  meter_number_write
        {
            dlms62056_bcs_read_fun_t double_read_function_map[] = {write_map};
            process_read_function_map(double_read_function_map, sizeof(double_read_function_map) / sizeof(double_read_function_map[0]));
        }
        else if(DLMS62056_data_write.control_code[3] == 0x35 || DLMS62056_data_write.control_code[3] == 0xB8) //两条  demand_configure_write  clock
        {
            dlms62056_bcs_read_fun_t double_read_function_map[] = {write_map};
            process_read_function_map(double_read_function_map, sizeof(double_read_function_map) / sizeof(double_read_function_map[0]));
        }

        else if(DLMS62056_data_write.control_code[3] == 0xB4 || DLMS62056_data_write.control_code[3] == 0xB7) //多条
        {
            dlms62056_bcs_read_fun_t double_read_function_map[] = {write_map};
            process_read_function_map(double_read_function_map, sizeof(double_read_function_map) / sizeof(double_read_function_map[0]));
        }

    }
    //结束
    else if(DLMS62056_data_read.end[0] == 0x42 && DLMS62056_data_read.end[1] == 0x30)
    {
//					Delay_ms(5);
//			log_print(0X05,"tttttttttttttt:%d\r\n",loadprofile_configure1_flag);
        configure_data_storage(); //configure数据存储

        DLMS62056_process = DLMS62056_PROCESS_NULL;
        LINK_STA = LINK_STA0;

        DLMS62056_rx_clear();
        memset(&DLMS62056_data_read, 0, sizeof(DLMS62056_data_read));
        memset(&DLMS62056_data_write, 0, sizeof(DLMS62056_data_write_t));	//清除写
        memset(&DLMS62056_rx, 0, sizeof(DLMS62056_rx));
        DLMS62056_data_rxflag = 0;
        memset(&password_write.password, 0, sizeof(password_write.password));
        calendar_setting_season_flag = 0;
        calendar_setting_week_flag = 0;

        //uint8_t a[3] = {0x11,0x12,0x13};
        //uart0_SendBuf(a,3);

    }

}

/**********************************************************************
**函数原型:	void request_response(void)
**函数作用:	请求响应
**入口参数:	无
**出口参数:	无
**备    注:	无
************************************************************************/
void request_response()
{
    uint8_t DLMS_request[] = {0xFF, 0xAF, 0x41, 0x55, 0xD8, 0x35, 0x4E, 0xB1, 0xB2, 0x55, 0x30, 0xB2, 0xA0, 0x53, 0x30,
                              0xB1, 0x2E, 0x59, 0xB1, 0x2E, 0xCA, 0x30, 0x0D, 0x0A
                             };

    uart0_SendBuf(DLMS_request, sizeof(DLMS_request) / sizeof(DLMS_request[0]));
    uart1_sendbuf(DLMS_request, sizeof(DLMS_request) / sizeof(DLMS_request[0]));
    uart2_sendbuf(DLMS_request, sizeof(DLMS_request) / sizeof(DLMS_request[0]));


}

void program_mode_response()
{
    uint8_t DLMS_program_mode[] = {0xFF, 0x81, 0x50, 0x30, 0x82, 0x28, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                   0x00, 0x00, 0xA9, 0x03, 0x60
                                  };

    uart0_SendBuf(DLMS_program_mode, sizeof(DLMS_program_mode) / sizeof(DLMS_program_mode[0]));
    uart1_sendbuf(DLMS_program_mode, sizeof(DLMS_program_mode) / sizeof(DLMS_program_mode[0]));
    uart2_sendbuf(DLMS_program_mode, sizeof(DLMS_program_mode) / sizeof(DLMS_program_mode[0]));
}



void DLMS62056_rx_clear(void)
{
    memset(&DLMS62056_USART_RX_BUF, 0, sizeof(DLMS62056_USART_RX_BUF));
    DLMS62056_USART_RX_STA = 0;
}


uint8_t tra_or(uint8_t *buff1, uint8_t len)
{
    uint8_t Temp, Temp1;
    Temp1 = buff1[0];

    for(int i = 1; i < len; i++)
    {
        Temp = Temp1 ^ buff1[i];
        Temp1 = Temp;
    }

    return Temp1;
}


uint8_t DLMS62056_request(void)
{
    static uint8_t databuf[10] = {0xFF, 0xFF, 0xFF, 0xFF, 0xAF, 0x3F, 0x21, 0x8D, 0x0A, '\0'};

    if(compareArrays(databuf, DLMS62056_USART_RX_BUF, 10))
    {
        return 1;
    }
    else
    {
        return 0;
    }
}





uint8_t DLMS62056_mode(void)
{
    static uint8_t databuf[7] = {0x06, 0x30, 0x35, 0xB1, 0x8D, 0x0A, '\0'};

    if(compareArrays(databuf, DLMS62056_USART_RX_BUF, 7))
    {
        return 1;
    }
    else
    {
        return 0;
    }

}

void DLMS62056_REV(uint8_t data)
{
    if(DLMS62056_process == DLMS62056_PROCESS_NULL)
    {
        DLMS62056_LINK_REV(data);
    }
    else if(DLMS62056_process == DLMS62056_LINK_OK)
    {
        DLMS62056_DATA_REV(data);
    }
}

//uint8_t A[8];
void  DLMS62056_LINK_REV(uint8_t data)
{
    if ((DLMS62056_USART_RX_STA & 0x8000) == 0) //接收未完成
    {
        if (DLMS62056_USART_RX_STA & 0x4000) //接收到了'\r'
        {
            if (data != 0X0A)
            {
                DLMS62056_rx_clear();  //接收数据错误,重新开始接收

            }
            else
            {
                DLMS62056_USART_RX_STA |= 0x8000;
                DLMS62056_USART_RX_BUF[DLMS62056_USART_RX_STA & 0X3FFF] = data;
//						  memcpy(&A,&DLMS62056_USART_RX_BUF[0],8);   //数据(0X28,0XA9)


            }
        }
        else //还没收到'\r'
        {
            if (data == 0X8D)
            {
                DLMS62056_USART_RX_STA |= 0x4000;
                DLMS62056_USART_RX_BUF[DLMS62056_USART_RX_STA & 0X3FFF] = data;
                DLMS62056_USART_RX_STA++;
            }
            else
            {
                DLMS62056_USART_RX_BUF[DLMS62056_USART_RX_STA & 0X3FFF] = data;

                DLMS62056_USART_RX_STA++;

                if (DLMS62056_USART_RX_STA > (DLMS62056_USART_REC_LEN - 1))
                {
                    DLMS62056_rx_clear();  //接收数据错误,重新开始接收
                }
            }
        }
    }
}

void  DLMS62056_DATA_REV(uint8_t data)
{
    switch(DLMS62056_rx.len)
    {
        case 0:
        {
            if(data == 0x81)
            {
                DLMS62056_rx.buf[DLMS62056_rx.len] = data;
                DLMS62056_rx.len++;

            }
            else
            {
                memset(&DLMS62056_rx, 0, sizeof(DLMS62056_rx));
            }
        }
        break;

        default:
        {
            DLMS62056_rx.buf[DLMS62056_rx.len] = data;

            if(DLMS62056_rx.buf[DLMS62056_rx.len - 1] == 0x03 || DLMS62056_rx.buf[DLMS62056_rx.len - 1] == 0x84)
            {
                uint8_t BCCbuff[100] = {0};

                for(int i = 1; i < DLMS62056_rx.len; i++)
                {
                    BCCbuff[i - 1] = DLMS62056_rx.buf[i];
                }

                //uart0_SendBuf(BCCbuff,DLMS62056_rx.len-1);
                if(DLMS62056_rx.buf[DLMS62056_rx.len]  == tra_or(BCCbuff, DLMS62056_rx.len - 1))
                {
                    //uart0_SendBuf(DLMS62056_rx.buf,DLMS62056_rx.len+1);
                    buffer_to_data_DLMS62056();
                    memset(&DLMS62056_rx, 0, sizeof(DLMS62056_rx)); // 接收缓存清零
                    DLMS62056_data_rxflag = 1;
                }
                else
                {
                    memset(&DLMS62056_rx, 0, sizeof(DLMS62056_rx));
                }
            }

            else
            {

                DLMS62056_rx.len++;
            }

            if(DLMS62056_rx.len > uart_recvbuf_max - 1)
            {
                memset(&DLMS62056_rx, 0, sizeof(DLMS62056_rx));
            }
        }
        break;
    }
}

uint32_t timeout_counter = 0; // 超时计数器
uint8_t DLMS62056_data_rxflag = 0;
void DLMS62056_request_success_clear()
{
    DLMS62056_rx_clear();  //清除/r/n判断缓存及标志
    memset(&DLMS62056_rx, 0, sizeof(DLMS62056_rx_t)); //清除0x81开头缓存及标志
    DLMS62056_process = DLMS62056_PROCESS_NULL;  //状态初始化
    //第2步有可能已经开始，不可以清除第二步数据
    memset(&DLMS62056_data_read, 0, sizeof(DLMS62056_data_read));  //清除读
    memset(&password_write, 0, sizeof(password_write));	//清除密码设置
    timeout_counter = 0;
    DLMS62056_data_rxflag = 0; //标志位初始化
}


void DLMS62056_request_fail_clear()
{
    DLMS62056_rx_clear();  //清除/r/n判断缓存及标志
    memset(&DLMS62056_rx, 0, sizeof(DLMS62056_rx_t)); //清除0x81开头缓存及标志
    DLMS62056_process = DLMS62056_PROCESS_NULL;  //状态初始化
    LINK_STA = LINK_STA0;
    memset(&DLMS62056_data_read, 0, sizeof(DLMS62056_data_read));  //清除读
    memset(&password_write, 0, sizeof(password_write));	//清除密码设置
    timeout_counter = 0;
    DLMS62056_data_rxflag = 0; //标志位初始化

}

void DLMS62056_mode_sucess_clear()
{
    DLMS62056_rx_clear();  //清除/r/n判断缓存及标志
    memset(&DLMS62056_rx, 0, sizeof(DLMS62056_rx_t)); //清除0x81开头缓存及标志
    LINK_STA = LINK_STA0;  //状态初始化

    memset(&DLMS62056_data_read, 0, sizeof(DLMS62056_data_read));  //清除读
    memset(&password_write, 0, sizeof(password_write));	//清除密码设置
    DLMS62056_data_rxflag = 0; //标志位初始化
    timeout_counter = 0;
}

void DLMS62056_mode_fail_clear()
{
    DLMS62056_rx_clear();  //清除/r/n判断缓存及标志
    memset(&DLMS62056_rx, 0, sizeof(DLMS62056_rx_t)); //清除0x81开头缓存及标志
    DLMS62056_process = DLMS62056_PROCESS_NULL;  //状态初始化
    LINK_STA = LINK_STA0;
    memset(&DLMS62056_data_read, 0, sizeof(DLMS62056_data_read));  //清除读
    memset(&password_write, 0, sizeof(password_write));	//清除密码设置
    timeout_counter = 0;
    DLMS62056_data_rxflag = 0; //标志位初始化
}



void DLMS62056_link_sucess_clear()
{
//	DLMS62056_demand_register = DLMS62056_demand_NULL; //demand_register执行状态(读最大需量检测时间失败的话，周期和次数的时间会显示对调)
    DLMS62056_rx_clear();  //清除/r/n判断缓存及标志
    memset(&DLMS62056_rx, 0, sizeof(DLMS62056_rx_t)); //清除0x81开头缓存及标志
    LINK_STA = LINK_STA0;  //状态初始化
    memset(&DLMS62056_data_read, 0, sizeof(DLMS62056_data_read));  //清除读
    memset(&DLMS62056_data_write, 0, sizeof(DLMS62056_data_write_t));	//清除写
    DLMS62056_data_rxflag = 0; //标志位初始化
    timeout_counter = 0;
}

void DLMS62056_link_fail_clear()
{
    DLMS62056_rx_clear();  //清除/r/n判断缓存及标志
    memset(&DLMS62056_rx, 0, sizeof(DLMS62056_rx_t)); //清除0x81开头缓存及标志
    DLMS62056_process = DLMS62056_PROCESS_NULL;  //状态初始化
    LINK_STA = LINK_STA0;  //状态初始化

    memset(&DLMS62056_data_read, 0, sizeof(DLMS62056_data_read));  //清除读
    memset(&DLMS62056_data_write, 0, sizeof(DLMS62056_data_write_t));	//清除写
    memset(&password_write, 0, sizeof(password_write));	//清除密码设置

    DLMS62056_data_rxflag = 0; //标志位初始化
    timeout_counter = 0;
}


void DLMS62056_check_timeout()
{
    //Delay_ms(5);
    //log_print(0X05,"bbbbbbbbbbbb\r\n");
    DLMS62056_rx_clear();  //清除/r/n判断缓存及标志
    memset(&DLMS62056_rx, 0, sizeof(DLMS62056_rx_t)); //清除0x81开头缓存及标志
    DLMS62056_process = DLMS62056_PROCESS_NULL;  //状态初始化
    LINK_STA = LINK_STA0;  //状态初始化

    memset(&DLMS62056_data_read, 0, sizeof(DLMS62056_data_read));  //清除读
    memset(&DLMS62056_data_write, 0, sizeof(DLMS62056_data_write_t));	//清除写
    memset(&password_write, 0, sizeof(password_write));	//清除密码设置
    DLMS62056_data_rxflag = 0; //标志位初始化
    timeout_counter = 0;

    billing_configure_flag = 0;
    calendar_setting_season_flag = 0;
    calendar_setting_week_flag = 0;
    manual_display_configure_flag = 0;
    scroll_dispaly_configure_flag = 0;
    loadprofile_configure1_flag = 0;
    loadprofile_configure2_flag = 0;
    loadprofile_configure3_flag = 0;
    loadprofile_configure4_flag = 0;

    password_rank_P1_FALG = 0;
    password_rank_P1_P2_FALG = 0;

}


/**********************************************************************
**函数原型:	void DLMS62056_PROCESS(void)
**函数作用:	62056协议流程
**入口参数:	无
**出口参数:	无
**备    注:	无
************************************************************************/

void DLMS62056_PROCESS()
{

    switch (DLMS62056_process)
    {
        case DLMS62056_PROCESS_NULL:
        {
            switch (LINK_STA)
            {
                case LINK_STA0:  //状态0
                {
                    if (DLMS62056_USART_RX_STA & 0x8000)
                    {
                        //uart0_SendBuf(DLMS62056_USART_RX_BUF,DLMS62056_USART_RX_STA & 0X3FFF);

                        if(DLMS62056_request())
                        {
                            LINK_STA = LINK_STA1;
                            request_response();
                            DLMS62056_request_success_clear();

                        }
                        else
                        {
                            DLMS62056_request_fail_clear();
                        }

                    }
                    else
                    {
                        // 检查超时并返回到 LINK_STA0 状态
                        if (timeout_counter >= TIMEOUT_COUNT)
                        {
                            DLMS62056_check_timeout();

                        }

                    }

                }
                break;

                case LINK_STA1:  //状态1
                {

                    if (DLMS62056_USART_RX_STA & 0x8000)
                    {

                        if(DLMS62056_mode())
                        {
                            //uart0_SendBuf(DLMS62056_USART_RX_BUF,DLMS62056_USART_RX_STA & 0X3FFF);
                            DLMS62056_process = DLMS62056_LINK_OK;
                            program_mode_response();
                            DLMS62056_mode_sucess_clear();

                        }
                        else
                        {
                            DLMS62056_mode_fail_clear();

                        }
                    }
                    else
                    {
                        // 检查超时并返回到 LINK_STA0 状态
                        if (timeout_counter >= TIMEOUT_COUNT)
                        {
                            DLMS62056_check_timeout();
                        }
                    }
                }
                break;
            }
        }
        break;

        case DLMS62056_LINK_OK:
        {
            if (DLMS62056_data_rxflag)
            {
                //密码
                if((DLMS62056_data_read.password_rank[0] == 0x50) && ((DLMS62056_data_read.password_rank[1] == 0x33) || (DLMS62056_data_read.password_rank[1] == 0xB2)
                        || (DLMS62056_data_read.password_rank[1] == 0xB1)))
                {
                    if((DLMS62056_data_read.password_rank[1] == 0xB2) || (DLMS62056_data_read.password_rank[1] == 0xB1))
                    {
                        password_rank_P1_P2_FALG = 1;
                    }
                    else
                    {
                        password_rank_P1_P2_FALG = 0;
                    }

                    if(DLMS62056_data_read.password_rank[1] == 0xB1)
                    {
                        password_rank_P1_FALG = 1;
                    }
                    else
                    {
                        password_rank_P1_FALG = 0;
                    }

                    DLMS62056_DATA_analysis();
                    DLMS62056_link_sucess_clear();


                }

                //读
                else if ((DLMS62056_data_read.read[0] == 0xD2) && ((DLMS62056_data_read.read[1] == 0xB1) || (DLMS62056_data_read.read[1] == 0x33)))
                {

                    DLMS62056_DATA_analysis();
                    DLMS62056_link_sucess_clear();


                }
                //写
                else if(((DLMS62056_data_write.write[0] == 0xD7) || (DLMS62056_data_write.write[0] == 0xC5)) && ((DLMS62056_data_write.write[1] == 0xB1)
                        || (DLMS62056_data_write.write[1] == 0x33)) && (password_rank_P1_P2_FALG == 1) && (write_role == 1))
                {

                    WDT_Clear();

                    if(DLMS62056_data_write.bracket == 0x28)
                    {

                        DLMS62056_write_response();
                        DLMS62056_link_sucess_clear();

                    }
                    else
                    {
                        if(((password_write.password[0] == MainData.password_setting.password_level1[0]) || (password_write.password[0] == MainData.password_setting.password_level2[0])) &&
                                ((password_write.password[1] == MainData.password_setting.password_level1[1]) || (password_write.password[1] == MainData.password_setting.password_level2[1])) &&
                                ((password_write.password[2] == MainData.password_setting.password_level1[2]) || (password_write.password[2] == MainData.password_setting.password_level2[2])) &&
                                ((password_write.password[3] == MainData.password_setting.password_level1[3]) || (password_write.password[3] == MainData.password_setting.password_level2[3])) &&
                                ((password_write.password[4] == MainData.password_setting.password_level1[4]) || (password_write.password[4] == MainData.password_setting.password_level2[4])) &&
                                ((password_write.password[5] == MainData.password_setting.password_level1[5]) || (password_write.password[5] == MainData.password_setting.password_level2[5])) &&
                                ((password_write.password[6] == MainData.password_setting.password_level1[6]) || (password_write.password[6] == MainData.password_setting.password_level2[6])) &&
                                ((password_write.password[7] == MainData.password_setting.password_level1[7]) || (password_write.password[7] == MainData.password_setting.password_level2[7])))
                        {
                            DLMS62056_DATA_analysis();
                            DLMS62056_link_sucess_clear();
                        }
                        else
                        {
                            DLMS62056_link_fail_clear();
                        }
                    }


                }
                //结束
                else if((DLMS62056_data_read.end[0] == 0x42) && (DLMS62056_data_read.end[1] == 0x30))
                {
                    DLMS62056_DATA_analysis();
                    DLMS62056_link_sucess_clear();
                }

                else
                {
                    DLMS62056_link_fail_clear();
                }

            }
            else
            {
                // 检查超时并返回到 LINK_STA0 状态
                if (timeout_counter >= TIMEOUT_COUNT)
                {

                    DLMS62056_check_timeout();
                }

//									else
//									{
//											timeout_counter++; // 计数器递增
//									}
            }
        }

        break;
    }

}



void buffer_to_data_DLMS62056(void)
{
    if(DLMS62056_rx.buf[1] == 0x50 && ((DLMS62056_rx.buf[2] == 0x33) || (DLMS62056_rx.buf[2] == 0xB2) || (DLMS62056_rx.buf[2] == 0xB1)))
    {
        DLMS62056_data_read.header = DLMS62056_rx.buf[0]; //标题开始
        memcpy(&DLMS62056_data_read.password_rank, &DLMS62056_rx.buf[1], 2); //密码等级
        memcpy(&password_write.password, &DLMS62056_rx.buf[5], 8); //密码


    }

    else if(DLMS62056_rx.buf[1] == 0x42 && DLMS62056_rx.buf[2] == 0x30)
    {
        DLMS62056_data_read.header = DLMS62056_rx.buf[0]; //标题开始
        memcpy(&DLMS62056_data_read.end, &DLMS62056_rx.buf[1], 2); //结束
    }

    else if(DLMS62056_rx.buf[1] == 0xD2 && (DLMS62056_rx.buf[2] == 0xB1 || DLMS62056_rx.buf[2] == 0x33)) //读
    {
        DLMS62056_data_read.header = DLMS62056_rx.buf[0]; //标题开始
        memcpy(&DLMS62056_data_read.read, &DLMS62056_rx.buf[1], 2); //读
        memcpy(&DLMS62056_data_read.control_code, &DLMS62056_rx.buf[4], 18); //OBIS码
        DLMS62056_data_read.len = DLMS62056_rx.len - 1;
        memcpy(&DLMS62056_data_read.loadprofile_item_data, &DLMS62056_rx.buf[23], 10); //flash读数据 读取一定条数
        memcpy(&DLMS62056_data_read.loadprofile_date_data, &DLMS62056_rx.buf[23], 48); //flash读数据 按照日期筛选


    }
    else if(((DLMS62056_rx.buf[1] == 0xD7) || (DLMS62056_rx.buf[1] == 0xC5)) && ((DLMS62056_rx.buf[2] == 0xB1) || (DLMS62056_rx.buf[2] == 0x33))) //写
    {

        memset(&DLMS62056_data_write, 0, sizeof(DLMS62056_data_write_t));
        //billing_configure_flag=1;
        uint8_t startValue = 0x28;
        uint8_t endValue = 0xA9;
        int data_start_end_count = countElementsBetweenValues(DLMS62056_rx.buf, startValue, endValue, DLMS62056_rx.len + 1);
        memcpy(&DLMS62056_data_write.write, &DLMS62056_rx.buf[1], 2); //写
        DLMS62056_data_write.bracket = DLMS62056_rx.buf[4];

        if(DLMS62056_rx.buf[4] != 0x28)
        {

            memcpy(&DLMS62056_data_write.control_code, &DLMS62056_rx.buf[4], 18); //功能码
            memcpy(&DLMS62056_data_write.data, &DLMS62056_rx.buf[23], data_start_end_count); //数据(0X28,0XA9)
            memcpy(&DLMS62056_data_write.end, &DLMS62056_rx.buf[DLMS62056_rx.len - 1], 1); //数据(0X28,0XA9)
        }
        else if(DLMS62056_rx.buf[4] == 0x28)
        {
            WDT_Clear();

            if((billing_configure_flag == 1) && (billing_configure_size < billing_data_max_size))
            {
//													 uint8_t A[3] = {0x11,0x22,0x33};
//													 uart1_sendbuf(A,3);

                for(uint16_t i = 0; i < 22; i++)
                {
                    MainData.billing_configure.billing_configure_data[billing_configure_size++] = DLMS62056_rx.buf[i + 5];
                }

                //uart0_SendBuf(MainData.billing_configure.billing_configure_data,44);

            }
            else if((calendar_setting_season_flag == 1) && (calendar_setting_season_size < 127)) //calendar_season
            {

                for(uint16_t i = 0; i < 32; i++)
                {
                    MainData.calendar_setting.calendar_setting_season[calendar_setting_season_size++] = DLMS62056_rx.buf[i + 5];
                }


            }
            else if((calendar_setting_week_flag == 1) && (calendar_setting_week_size < 71)) //calendar_week
            {

                for(uint16_t i = 0; i < 18; i++)
                {
                    MainData.calendar_setting.calendar_setting_week[calendar_setting_week_size++] = DLMS62056_rx.buf[i + 5];
                }


            }
            else if(calendar_setting_day_flag == 1) //calendar_week
            {
                if(DLMS62056_rx.buf[5] == 0x30 && DLMS62056_rx.buf[6] == 0xB1)
                {
                    memcpy(&MainData.calendar_setting.calendar_setting_day1, &DLMS62056_rx.buf[5], data_start_end_count); //数据(0X28,0XA9)
                }
                else if(DLMS62056_rx.buf[5] == 0x30 && DLMS62056_rx.buf[6] == 0xB2)
                {
                    memcpy(&MainData.calendar_setting.calendar_setting_day2, &DLMS62056_rx.buf[5], data_start_end_count); //数据(0X28,0XA9)
                }
                else if(DLMS62056_rx.buf[5] == 0x30 && DLMS62056_rx.buf[6] == 0x33)
                {
                    memcpy(&MainData.calendar_setting.calendar_setting_day3, &DLMS62056_rx.buf[5], data_start_end_count); //数据(0X28,0XA9)
                }
                else if(DLMS62056_rx.buf[5] == 0x30 && DLMS62056_rx.buf[6] == 0xB4)
                {
                    memcpy(&MainData.calendar_setting.calendar_setting_day4, &DLMS62056_rx.buf[5], data_start_end_count); //数据(0X28,0XA9)
                }
                else if(DLMS62056_rx.buf[5] == 0x30 && DLMS62056_rx.buf[6] == 0x35)
                {
                    memcpy(&MainData.calendar_setting.calendar_setting_day5, &DLMS62056_rx.buf[5], data_start_end_count); //数据(0X28,0XA9)
                }
                else if(DLMS62056_rx.buf[5] == 0x30 && DLMS62056_rx.buf[6] == 0x36)
                {
                    memcpy(&MainData.calendar_setting.calendar_setting_day6, &DLMS62056_rx.buf[5], data_start_end_count); //数据(0X28,0XA9)
                }
                else if(DLMS62056_rx.buf[5] == 0x30 && DLMS62056_rx.buf[6] == 0xB7)
                {
                    memcpy(&MainData.calendar_setting.calendar_setting_day7, &DLMS62056_rx.buf[5], data_start_end_count); //数据(0X28,0XA9)
                }
                else if(DLMS62056_rx.buf[5] == 0x30 && DLMS62056_rx.buf[6] == 0xB8)
                {
                    memcpy(&MainData.calendar_setting.calendar_setting_day8, &DLMS62056_rx.buf[5], data_start_end_count); //数据(0X28,0XA9)
                }


            }
            else if((scroll_dispaly_configure_flag == 1) && (scroll_dispaly_configure_size < 221))
            {

                switch (scroll_display_config_flag)
                {
                    case 0:
                        copyDataAndHandle(&MainData, &DLMS62056_rx, MainData.scroll_display_configure.scroll_display_configure_data,
                                          &scroll_dispaly_configure_size, 10, &scroll_display_config_flag);
                        break;

                    case 1:
                        copyDataAndHandle(&MainData, &DLMS62056_rx, MainData.scroll_display_configure.scroll_display_configure_data1,
                                          &scroll_dispaly_configure_size, 10, &scroll_display_config_flag);
                        break;

                    case 2:
                        copyDataAndHandle(&MainData, &DLMS62056_rx, MainData.scroll_display_configure.scroll_display_configure_data2,
                                          &scroll_dispaly_configure_size, 10, &scroll_display_config_flag);
                        break;

                    case 3:
                        copyDataAndHandle(&MainData, &DLMS62056_rx, MainData.scroll_display_configure.scroll_display_configure_data3,
                                          &scroll_dispaly_configure_size, 10, &scroll_display_config_flag);
                        break;

                    case 4:
                        copyDataAndHandle(&MainData, &DLMS62056_rx, MainData.scroll_display_configure.scroll_display_configure_data4,
                                          &scroll_dispaly_configure_size, 10, &scroll_display_config_flag);
                        break;

                    case 5:
                        copyDataAndHandle(&MainData, &DLMS62056_rx, MainData.scroll_display_configure.scroll_display_configure_data5,
                                          &scroll_dispaly_configure_size, 10, &scroll_display_config_flag);
                        break;

                    case 6:
                        copyDataAndHandle(&MainData, &DLMS62056_rx, MainData.scroll_display_configure.scroll_display_configure_data6,
                                          &scroll_dispaly_configure_size, 10, &scroll_display_config_flag);
                        break;
                }


            }
            else if((manual_display_configure_flag == 1) && (manual_display_configure_size < 221))
            {
                uint32_t now_item;

                switch (manual_display_config_flag)
                {
                    case 0:
                        copyDataAndHandle(&MainData, &DLMS62056_rx, MainData.manual_display_configure.manual_display_configure_data,
                                          &manual_display_configure_size, 10, &manual_display_config_flag);
                        break;

                    case 1:
                        copyDataAndHandle(&MainData, &DLMS62056_rx, MainData.manual_display_configure.manual_display_configure_data1,
                                          &manual_display_configure_size, 10, &manual_display_config_flag);
                        break;

                    case 2:
                        copyDataAndHandle(&MainData, &DLMS62056_rx, MainData.manual_display_configure.manual_display_configure_data2,
                                          &manual_display_configure_size, 10, &manual_display_config_flag);
                        break;

                    case 3:
                        copyDataAndHandle(&MainData, &DLMS62056_rx, MainData.manual_display_configure.manual_display_configure_data3,
                                          &manual_display_configure_size, 10, &manual_display_config_flag);
                        break;

                    case 4:
                        copyDataAndHandle(&MainData, &DLMS62056_rx, MainData.manual_display_configure.manual_display_configure_data4,
                                          &manual_display_configure_size, 10, &manual_display_config_flag);
                        break;

                    case 5:
                        copyDataAndHandle(&MainData, &DLMS62056_rx, MainData.manual_display_configure.manual_display_configure_data5,
                                          &manual_display_configure_size, 10, &manual_display_config_flag);
                        break;

                    case 6:
                        copyDataAndHandle(&MainData, &DLMS62056_rx, MainData.manual_display_configure.manual_display_configure_data6,
                                          &manual_display_configure_size, 4, &manual_display_config_flag);
                        break;
                }



            }
            else if((loadprofile_configure1_flag == 1) && (loadprofile_configure1_size < 197))
            {
                //Delay_ms(2);
                //log_print(0X05,"aaaaaaaa:%d\r\n",loadprofile_configure1_size);
                for(uint16_t i = 0; i < 22; i++)
                {
                    flash_MainData.flash_loadprofile_configure.loadprofile_configure_data1[loadprofile_configure1_size++] = DLMS62056_rx.buf[i + 5];
                }

                //uart0_SendBuf(flash_MainData.flash_billing_configure.loadprofile_configure_data,44);
            }
            else if((loadprofile_configure2_flag == 1) && (loadprofile_configure2_size < 197))
            {

                for(uint16_t i = 0; i < 22; i++)
                {
                    flash_MainData.flash_loadprofile_configure.loadprofile_configure_data2[loadprofile_configure2_size++] = DLMS62056_rx.buf[i + 5];
                }

                //uart0_SendBuf(flash_MainData.flash_loadprofile_configure.loadprofile_configure_data2,175);
            }
            else if((loadprofile_configure3_flag == 1) && (loadprofile_configure3_size < 197))
            {

                for(uint16_t i = 0; i < 22; i++)
                {
                    flash_MainData.flash_loadprofile_configure.loadprofile_configure_data3[loadprofile_configure3_size++] = DLMS62056_rx.buf[i + 5];
                }

                //uart0_SendBuf(flash_MainData.flash_billing_configure.loadprofile_configure_data,44);
            }
            else if((loadprofile_configure4_flag == 1) && (loadprofile_configure4_size < 197))
            {

                for(uint16_t i = 0; i < 22; i++)
                {
                    flash_MainData.flash_loadprofile_configure.loadprofile_configure_data4[loadprofile_configure4_size++] = DLMS62056_rx.buf[i + 5];
                }

                //uart0_SendBuf(flash_MainData.flash_billing_configure.loadprofile_configure_data,44);
            }

        }

    }



}

