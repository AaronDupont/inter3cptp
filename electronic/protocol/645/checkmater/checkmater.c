#include "checkmater.h"
#include "three_pha_em.h"
//dlt645_data_t checkmater_dtl645 = {0};
dlt645_data_t checkmater_dlt645 = {0};
dlt645_rx_t dlt645_rx = {0};
check_mater_t check_mater = {0};
uint8_t checkmater_response[100] = {0};

uint8_t three_phase_correct_flag = 1;

uint8_t three_phase_para_flag1 = 0;
uint8_t three_phase_para_count1 = 0;
uint8_t three_phase_para_flag2 = 0;
uint8_t three_phase_para_count2 = 0;
uint8_t three_phase_para_flag3 = 0;
uint8_t three_phase_para_count3 = 0;
uint8_t three_phase_para_flag4 = 0;
uint8_t three_phase_para_count4 = 0;
uint8_t three_phase_para_flag5 = 0;
uint8_t three_phase_para_count5 = 0;




void three_phase_para_init(void)
{
    if(three_phase_para_flag1)
    {
        if(three_phase_para_count1 == 0)
        {
            three_phase_para_init1();//三相电表参数初始化
            three_phase_para_flag1 = 0;
        }
        else
        {
            three_phase_para_count1--;
        }

    }

    if(three_phase_para_flag2)
    {
        if(three_phase_para_count2 == 0)
        {
            three_phase_para_init2();//事件清零
            three_phase_para_flag2 = 0;
        }
        else
        {
            three_phase_para_count2--;
        }

    }

    if(three_phase_para_flag3)
    {
        if(three_phase_para_count3 == 0)
        {
            three_phase_para_init3();
            three_phase_para_flag3 = 0;
        }
        else
        {
            three_phase_para_count3--;
        }

    }

    if(three_phase_para_flag4)
    {
        if(three_phase_para_count4 == 0)
        {
            three_phase_para_init4();
            three_phase_para_flag4 = 0;
        }
        else
        {
            three_phase_para_count4--;
        }

    }

    if(three_phase_para_flag5)
    {
        if(three_phase_para_count5 == 0)
        {
            three_phase_para_init5();
            three_phase_para_flag5 = 0;
        }
        else
        {
            three_phase_para_count5--;
        }

    }

    if(scroll_screen_add_flag)//屏幕轮显增加
    {
        if(scroll_screen_add_count == 0)
        {
            scroll_hex_to_dec();//增加第一个屏幕显示
            scroll_screen_add_flag = 0;
        }
        else
        {
            scroll_screen_add_count--;
        }

    }


}

//事件记录保存
void clear_event_record(void)
{
    if(clear_event_record_flag == 1)
    {
        //		//....................清除事件数据存储(fraud detection log)........................................
        DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_standard_evevt_index); //读出索引值

        if (MainData.standard_event_index.standard_event_index == 50)
        {
            // 如果条数是50 ， index恢复0 ， sum = 51
            MainData.standard_event_index.standard_event_index = 0;
            MainData.standard_event_index.standard_event_index_sum = 51;
        }

        // 加之前， index + 1
        MainData.standard_event_index.standard_event_index++;

        if (MainData.standard_event_index.standard_event_index_sum < 51)
        {
            // 如果没满， 总条数 + 1 ， 满了不执行
            MainData.standard_event_index.standard_event_index_sum++;
        }

        // 容器
        standard_event_log_data_t  standard_event_log_posite;
        transfer_time_2_str();

        // 上电数据
        uint8_t standard_evevt_up_date[26] = {tm_year[0], tm_year[1], tm_year[2], tm_year[3], tm_month[0], tm_month[1], tm_day[0], tm_day[1], 0x30, 0x33,
                                              tm_hour[0], tm_hour[1], tm_minute[0], tm_minute[1], tm_sec[0], tm_sec[1], 0x30, 0x30, 0x30, 0x30, 0xB7, 0xB8, 0x30, 0x30, 0xC6, 0xC6
                                             };
        memcpy(standard_event_log_posite.standard_event_log_data, &standard_evevt_up_date[0], 26); //写
        standard_event_store_data_write_to_eeprom(MainData.standard_event_index.standard_event_index,
                (uint8_t*)&standard_event_log_posite, 26);//存储数据
        DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_standard_evevt_index); //存储长度
        clear_event_record_flag = 0;
    }


}

void standard_event_reset(void)
{
    WDT_Clear();
    // standard
    uint8_t standard_data[50 * STANDARD_STRUCT_SIZE ] = {0};
    eeprom_write(STANDARD_ADDR, standard_data, 50 * STANDARD_STRUCT_SIZE );
    WDT_Clear();
    memset(&MainData.standard_event_index, 0, sizeof(MainData.standard_event_index));
    DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_standard_evevt_index);
    WDT_Clear();
}

void fraud_event_reset(void)
{
    //fraud
    WDT_Clear();
    uint8_t cover_data[50 * COVER_STRUCT_SIZE ] = {0};
    eeprom_write(COVER_ADDR, cover_data, 50 * COVER_STRUCT_SIZE );
    WDT_Clear();
    memset(&MainData.fraud_detection_index, 0, sizeof(MainData.fraud_detection_index));
    DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_cover_index);
    WDT_Clear();
}

void power_quality_event_reset(void)
{
    //power quality
    WDT_Clear();
    uint8_t power_data[50 * POWER_STRUCT_SIZE ] = {0};
    eeprom_write(POWER_ADDR, power_data, 50 * POWER_STRUCT_SIZE );
    WDT_Clear();
    memset(&MainData.power_quality_index, 0, sizeof(MainData.power_quality_index));
    DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_power_quality_index);
    WDT_Clear();
}





uint8_t compareArrays(uint8_t arr1[], uint8_t arr2[], uint8_t size)
{
    for (uint8_t i = 0; i < size; i++)
    {
        if (arr1[i] != arr2[i])
        {
            return 0; // 数组元素不相同
        }
    }

    return 1; // 数组元素相同
}

/*****************************************************************************************************
函数名称：        static uint32_t ultrasonic_bcd_to_dec(uint8_t *buf, uint8_t num, uint8_t dir)
函数功能：        bcd码转十进制数
输入参数：        uint8_t *buf        数据首地址
--------        uint8_t num                数据量(最大值为4)
--------        uint8_t dir                数据是否反向
返回参数：        数据转换结果
******************************************************************************************************/
static uint32_t ul_bx_bcd_to_dec(uint8_t *buf, uint8_t num, uint8_t dir)
{
    uint8_t temp = 0;
    uint32_t ttmp = 0;
    uint8_t i;

    //提取有效数据
    for (i = 0; i < num; i++)
    {

        if (dir)
            temp = *(buf + i) ;
        else
            temp = *(buf + (num - 1) - i);

        temp -= 0x33;		// 10
        temp = (((temp >> 4) & 0x0F) * 10) + (temp & 0x0F);
        switch (i)
        {
            case 0:
                ttmp += ((uint32_t)temp);
                break;

            case 1:
                ttmp += ((uint32_t)temp * 100);
                break;

            case 2:
                ttmp += ((uint32_t)temp * 10000);
                break;

            case 3:
                ttmp += ((uint32_t)temp * 1000000);
                break;

            default:
                break;
        }

    }

    return ttmp;
}


// 处理单个数字的函数
void processNumber(uint8_t num, uint8_t *array, int pos1, int pos2)
{
    // 将每个数字减去3
    uint8_t highNibble = (num >> 4) - 3; // 高四位
    uint8_t lowNibble = (num & 0x0F) - 3; // 低四位

    // 将结果放入指定位置
    array[pos1] = highNibble + '0'; // 转换为字符
    array[pos2] = lowNibble + '0';  // 转换为字符
}


// 主处理函数
void process_meter_num(uint8_t *inputArray, int inputSize, uint8_t *outputArray, int outputSize)
{
    // 初始化输出数组为0
    memset(outputArray, 0, outputSize);

    // 处理每个数
    if (inputSize >= 1)
    {
        processNumber(inputArray[0], outputArray, 8, 9);
    }

    if (inputSize >= 2)
    {
        processNumber(inputArray[1], outputArray, 6, 7);
    }

    if (inputSize >= 3)
    {
        processNumber(inputArray[2], outputArray, 4, 5);
    }

    if (inputSize >= 4)
    {
        processNumber(inputArray[3], outputArray, 2, 3);
    }

    if (inputSize >= 5)
    {
        processNumber(inputArray[4], outputArray, 0, 1);
    }

}


uint8_t add8(uint8_t *buf, uint8_t start, uint8_t end)
{
    uint32_t sum = 0;

    for(int i = start - 1; i < end + 1; i++)
    {
        sum = sum + buf[i];
    }

    sum = sum % 0x100 ;
    return (uint8_t)sum;
}


void  checkmater_process(uint8_t data)
{
    if(EM_SPECIAL.changnei == 0)
    {
        if(0x7E == data)
        {
            data = 0xFE;
        }
        else if(0x96 == data)
        {
            data = 0x16;
        }
        else if(0xBB == data)
        {
            data = 0x3B;
        }
        else if(0x84 == data)
        {
            data = 0x04;
        }
        else if(0x82 == data)
        {
            data = 0x02;
        }
        else if(0xE8 == data)
        {
            data = 0x68;
        }
        else if(0xC3 == data)
        {
            data = 0x43;
        }

    }

    switch(dlt645_rx.len)
    {
        case 0:
        {
            if(data == 0xFE)
            {
                uw_Delay_checkmater_1ms = 1000;
                dlt645_rx.buf[dlt645_rx.len] = data;
                dlt645_rx.len++;
            }
            else
            {
                dlt645_rx_clear();
            }
        }
        break;

        case 1:
        {
            if(data == 0xFE)
            {
                dlt645_rx.buf[dlt645_rx.len] = data;
                dlt645_rx.len++;
            }
            else
            {
                dlt645_rx_clear();
            }
        }
        break;

        case 2:
        {
            if(data == 0xFE)
            {
                dlt645_rx.buf[dlt645_rx.len] = data;
                dlt645_rx.len++;
            }
            else
            {
                dlt645_rx_clear();
            }
        }
        break;

        case 3:
        {
            if(data == 0xFE)
            {
                dlt645_rx.buf[dlt645_rx.len] = data;
                dlt645_rx.len++;
            }
            else
            {
                dlt645_rx_clear();
            }
        }
        break;

        case 4:
        {
            if(data == 0x68)
            {
                dlt645_rx.buf[dlt645_rx.len] = data;
                dlt645_rx.len++;
            }
            else
            {
                dlt645_rx_clear();
            }
        }
        break;

        case 11:
        {
            if(data == 0x68)
            {
                dlt645_rx.buf[dlt645_rx.len] = data;
                dlt645_rx.len++;
            }
            else
            {
                dlt645_rx_clear();
            }
        }
        break;

        case 13:
        {
            if(data > 0x00  &&  data < 0x23)
            {
                dlt645_rx.buf[dlt645_rx.len] = data;
                dlt645_rx.len++;
            }
            else
            {
                dlt645_rx_clear();
            }
        }
        break;

        default:
        {
            dlt645_rx.buf[dlt645_rx.len] = data;

            if(dlt645_rx.len > 13   && (add8(dlt645_rx.buf, 5, dlt645_rx.len - 2) == dlt645_rx.buf[dlt645_rx.len - 1]) && (dlt645_rx.buf[dlt645_rx.len]  == 0x16 ))
            {
                uw_Delay_communicate_1ms = 1000;
                buffer_to_dtl645();
                dlt645_rx_clear();
                return;
            }
            else
            {
                dlt645_rx.len++;
            }

            if(dlt645_rx.len > uart_recvbuf_max - 1)
            {
                dlt645_rx_clear();
            }

        }
        break;
    }
}

uint8_t control_code;
void dtl645checkmeter_analysis()
{
    static uint8_t maternum_1[6] = {0x11, 0x11, 0x11, 0x11, 0x11, 0x11}; //广播地址
    static uint8_t maternum_2[6] = {0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA}; //广播地址
    static uint8_t maternum_3[6] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00}; //广播地址

    if(uw_Delay_checkmater_1ms == 0)
    {
        dlt645_rx_clear();
    }

    if((compareArrays(maternum_1, checkmater_dlt645.mater_num, 6)) || (compareArrays(maternum_2, checkmater_dlt645.mater_num, 6))
            || (compareArrays(maternum_3, checkmater_dlt645.mater_num, 6))) //表号为广播地址
    {
        control_code = checkmater_dlt645.control_code;

        switch(checkmater_dlt645.control_code)
        {
            case 0x02:
            {
                if(checkmater_dlt645.data_len == 0x04)
                {
                    //场内
                    if(checkmater_dlt645.data[0] == 0x44 && checkmater_dlt645.data[1] == 0x44 && checkmater_dlt645.data[2] == 0x44 && checkmater_dlt645.data[3] == 0x3B)
                    {
                        EM_SPECIAL.changnei = 1;
                        DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_EM_SPECIAL);
                        adk_checkmater_response(0, control_code);
                        Delay_ms(200);
                        usart_init();

                    }
                    //退出厂内模式
                    else if(checkmater_dlt645.data[0] == 0x33 && checkmater_dlt645.data[1] == 0xDD && checkmater_dlt645.data[2] == 0x33 && checkmater_dlt645.data[3] == 0x31)
                    {
                        if (EM_SPECIAL.changnei)
                        {
                            EM_SPECIAL.changnei = 0;
                            DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_EM_SPECIAL);
                            adk_checkmater_response(0, control_code);
                            Delay_ms(200);
                            usart_init();
                        }
                    }
                    //电表初始化
                    else if((checkmater_dlt645.data[0] == 0x55 && checkmater_dlt645.data[1] == 0x55 && checkmater_dlt645.data[2] == 0x55 && checkmater_dlt645.data[3] == 0x3B))
                    {
                        three_phase_correct_flag = 0;
                        clear_measure_para_show(0);

                        if (EM_SPECIAL.changnei)
                        {

                            three_phase_para_flag1 = 1;
                            three_phase_para_count1 = 3;
                            three_phase_para_flag2 = 1;
                            three_phase_para_count2 = 6;
                            three_phase_para_flag3 = 1;
                            three_phase_para_count3 = 9;
                            three_phase_para_flag4 = 1;
                            three_phase_para_count4 = 12;
                            three_phase_para_flag5 = 1;
                            three_phase_para_count5 = 15;
                            three_phase_checkmater_init();
                            DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_EM_CHECK); //比差值写入epprom
							Delay_ms(50);
                            DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_EM_CHECK); //比差值写入epprom
                            adk_checkmater_response(0, control_code);
                        }

                        three_phase_correct_flag = 1;
                    }
                    //校表初始化
                    else if((checkmater_dlt645.data[0] == 0x33 && checkmater_dlt645.data[1] == 0x32 && checkmater_dlt645.data[2] == 0x88 && checkmater_dlt645.data[3] == 0x53))
                    {
                        three_phase_correct_flag = 0;
                        measure_para_init();

                        clear_measure_para_show(0);

                        if (EM_SPECIAL.changnei)
                        {
                            adk_checkmater_response(0, control_code);
                        }

                        three_phase_correct_flag = 1;
                    }

                    //电流OFFSET校正
                    else if(checkmater_dlt645.data[0] == 0x37 && checkmater_dlt645.data[1] == 0x33 && checkmater_dlt645.data[2] == 0x85 && checkmater_dlt645.data[3] == 0x82)
                    {
                        if (EM_SPECIAL.changnei)
                        {
                            //adk_checkmater_1();
                            adk_checkmater_response(0, control_code);
                        }
                    }
                }

                else if(checkmater_dlt645.data_len == 0x1C)
                {
                    three_phase_correct_flag = 0;

                    //A通道 ADK自动校表1.0	100%：//大流
                    if(checkmater_dlt645.data[0] == 0x33 && checkmater_dlt645.data[1] == 0x33 && checkmater_dlt645.data[2] == 0x85 && checkmater_dlt645.data[3] == 0x82)
                    {
                        //three_phase_process = three_phase_power_data_correct;
                        three_phase_volt_correct(); //三相电压比差校正
                        three_phase_current_correct();  //三相电流比差校正
                        three_phase_power_correct();  //三相功率比差校正
											
                        DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_EM_CHECK); //比差值写入epprom
											
											
                        DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_EM_CHECK); //比差值读出epprom)
                        UpdateRaccoonPara();
                        adk_checkmater_response(0, control_code);
                    }
                    //A通道ADK自动校表0.5L	100%：//中流
                    else if(checkmater_dlt645.data[0] == 0x34 && checkmater_dlt645.data[1] == 0x33 && checkmater_dlt645.data[2] == 0x85 && checkmater_dlt645.data[3] == 0x82)
                    {
                        three_phase_power_angle_correct(); //三相功率角差校正
											Delay_ms(100);
											//log_print2(LL_ALL ,"before%d", EM_CHECK.A_phase_error_correct.a_angular_deviation);
											//log_print2(LL_ALL ,"before%d", EM_CHECK.B_phase_error_correct.b_angular_deviation);
											//log_print2(LL_ALL ,"before%d", EM_CHECK.C_phase_error_correct.c_angular_deviation);
                        DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_EM_CHECK); //角差值写入epprom
                        DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_EM_CHECK); //比差值读出eppromo
											//log_print2(LL_ALL ,"after%d", EM_CHECK.A_phase_error_correct.a_angular_deviation);
											//log_print2(LL_ALL ,"after%d", EM_CHECK.B_phase_error_correct.b_angular_deviation);
											//log_print2(LL_ALL ,"after%d", EM_CHECK.C_phase_error_correct.c_angular_deviation);
											
                        UpdateRaccoonPara();
                        //em_Set_checksum();	  // 校验值计算写入
                        adk_checkmater_response(0, control_code);
                    }

                    three_phase_correct_flag = 1;
                }
                else if(checkmater_dlt645.data_len == 0x20 ) //A通道ADK自动校表1.0	5%：//小流
                {
                    three_phase_correct_flag = 0;

                    if(checkmater_dlt645.data[0] == 0x35 && checkmater_dlt645.data[1] == 0x33 && checkmater_dlt645.data[2] == 0x85 && checkmater_dlt645.data[3] == 0x82)
                    {
                        three_phase_power_small_correct(); //三相小功率功率校正
                        DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_EM_CHECK); //小信号功率值写入
                        DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_EM_CHECK); //比差值读出epprom
                        UpdateRaccoonPara();
                        adk_checkmater_response(0, control_code);
                        three_phase_correct_flag = 1;
                    }
                }

							else if(checkmater_dlt645.data_len == 0x08)//零线电流校正
							{
								      three_phase_correct_flag=0;
											if (EM_SPECIAL.changnei)
											{
													//adk_checkmater_1();
													phased_current_correct();//零线电流
													//写入EPPROM
													DataLayer_operation(MAINDATA_WRITE,DATALAYER_OPERATION_EM_CHECK);//角差值写入epprom
													DataLayer_operation(MAINDATA_READ,DATALAYER_OPERATION_EM_CHECK);//比差值读出epprom
													UpdateRaccoonPara();//
							            adk_checkmater_response(0,control_code);
											}
											three_phase_correct_flag=1;
							}


            }

            break;

            case 0x15:  //写表号
            {
                if (EM_SPECIAL.changnei)
                {
                    if(checkmater_dlt645.data_len == 0x05)
                    {
                        memset(&MainData.meter_info, 0, 8);

                        for(uint8_t i = 0; i < 5; i++)
                        {
                            MainData.meter_info.meter_num_input[i] = checkmater_dlt645.data[i];
                        }

                        int nonzero_meter_num_count = countNonZeroElements(MainData.meter_info.meter_num_input, 5, 0x00);
                        // 调用主处理函数
                        process_meter_num(MainData.meter_info.meter_num_input, nonzero_meter_num_count, MainData.meter_info.meter_num, 10);

                        DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_METER_INFO);
                        //DataLayer_operation(MAINDATA_READ,DATALAYER_OPERATION_METER_INFO);//读出epprom
                        adk_checkmater_response(0, control_code);
                    }
                }
            }
            break;

            case 0x13:  //读表号 FEFEFEFE68AAAAAAAAAAAA681305E416
            {
                if (EM_SPECIAL.changnei)
                {
                    DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_METER_INFO); //读出epprom
                    adk_readmaternum();

                }
            }
            break;

            case 0x19: //最大需量清零
            {
                clear_measure_para_show(0);

                if (EM_SPECIAL.changnei)
                {
                    static uint8_t databuf[8] = {0x35, 0x33, 0x33, 0x33, 0x34, 0x89, 0x67, 0x45};

                    if((compareArrays(databuf, checkmater_dlt645.data, 8)) && (EM_SPECIAL.changnei == 1))
                    {
                        md_reset(); // 清除需量
                        memset(&flash_MainData.loadprofile_number_of_items, 0, sizeof(flash_MainData.loadprofile_number_of_items));//loadprofile清除索引
                        FLASH_DataLayer_operation(flash_MAINDATA_WRITE, DATALAYER_OPERATION_loadprofile_number_of_items); //读出索引值

                        adk_checkmater_response(0, control_code);
                    }
                }
            }
            break;

            case 0x1A:  //表清零
            {
                clear_measure_para_show(0);

                if (EM_SPECIAL.changnei)
                {
                    static uint8_t databuf[8] = {0x35, 0x33, 0x33, 0x33, 0x34, 0x89, 0x67, 0x45};

                    if((compareArrays(databuf, checkmater_dlt645.data, 8)) && (EM_SPECIAL.changnei == 1))
                    {

                        memset(&EM_DATA, 0, sizeof(EM_DATA));
                        DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_EM_DATA); //写入epprom
                        DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_EM_DATA); //写入epprom
                        MainData.billing_month = 0;// billing初始化清0
                        DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_billing_month); //写入
                        DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_billing_month); //写入

                        adk_checkmater_response(0, control_code);
                    }
                }
            }
            break;

            case 0x1B:  //事件清零
            {
                if (EM_SPECIAL.changnei)
                {
                    clear_measure_para_show(0);
                    static uint8_t databuf[8] = {0x35, 0x33, 0x33, 0x33, 0x34, 0x89, 0x67, 0x45};

                    if((compareArrays(databuf, checkmater_dlt645.data, 8)) && (EM_SPECIAL.changnei == 1))
                    {
                        //event_reset_write();//事件清零
                        //event clear
                        //standard 事件清除
                        standard_event_reset_flag = 1;
                        standard_event_count = 10;

                        //fraud事件清除
                        fraud_event_reset_flag = 1;
                        fraud_event_count = 20;

                        //power_quality 事件清除
                        power_quality_event_reset_flag = 1;
                        power_quality_event_count = 30;

//								//事件记录清除
//								clear_event_record_flag=1;
//								clear_event_record_count=15;

                        //alarm clear
                        alarm_reset();
                        //在epprom中存储这个标记，在校完表下表台之前写入标记

                        MainData.production_mode = 1; //变更为生产模式
                        DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_productmode_configure); //写入epprom
                        DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_productmode_configure); //写入epprom

                        if(MainData.production_mode != 1) //检测写入失败则再写入一次
                        {
                            MainData.production_mode = 1; //变更为生产模式
                            DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_productmode_configure); //写入epprom
                        }

                        MainData.cover2_open.top_date_time[0] = 0x00;//重置上开盖时间
                        MainData.cover1_open.terminal_date_time[0] = 0x00;//重置下盖开盖时间

                        adk_checkmater_response(0, control_code);
                    }
                }
            }
            break;

            case 0x08:  //厂测-获取各模块运行状态，用于生产制具测试，适用厂内模式下
            {
                if (EM_SPECIAL.changnei)
                {
                    product_test_response();
                }
            }
            break;

            case 0x14:
            {
                RTC_TimeTypeDef Time_Struct;
                RTC_GetTime(&Time_Struct);

                if(EM_SPECIAL.changnei)
                {
                    if(checkmater_dlt645.data_len == 0x10)//日期
                    {
                        Time_Struct.Year    = checkmater_dlt645.data[15] - 0x33;
                        Time_Struct.Month   = checkmater_dlt645.data[14] - 0x33;
                        Time_Struct.Date    = checkmater_dlt645.data[13] - 0x33;
                        Time_Struct.WeekDay = checkmater_dlt645.data[12] - 0x33;
                        RTC_SetTime(&Time_Struct);
                        adk_checkmater_response(0, control_code);
                    }
                    else if(checkmater_dlt645.data_len == 0x0F)//时间
                    {
                        Time_Struct.Hours   = checkmater_dlt645.data[14] - 0x33;
                        Time_Struct.Minutes = checkmater_dlt645.data[13] - 0x33;
                        Time_Struct.Seconds = checkmater_dlt645.data[12] - 0x33;

                        RTC_SetTime(&Time_Struct);
                        DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_TIME); //写入epprom
                        adk_checkmater_response(0, control_code);

                    }
                }
            }
            break;
        }
    }

    memset(&checkmater_dlt645, 0, sizeof(checkmater_dlt645));
}



void three_phase_checkmater_init(void)
{
    EM_CHECK.A_phase_error_correct.Ia_value = 0;
    EM_CHECK.B_phase_error_correct.Ib_value = 0;
    EM_CHECK.C_phase_error_correct.Ic_value = 0;
    EM_CHECK.A_phase_error_correct.Va_value = 0;
    EM_CHECK.B_phase_error_correct.Vb_value = 0;
    EM_CHECK.C_phase_error_correct.Vc_value = 0;
    EM_CHECK.A_phase_error_correct.Pa_activepower = 0;
    EM_CHECK.B_phase_error_correct.Pb_activepower = 0;
    EM_CHECK.C_phase_error_correct.Pc_activepower = 0;
//    EM_CHECK.A_phase_error_correct.a_angular_deviation |=  0xffffe00;
//    EM_CHECK.B_phase_error_correct.b_angular_deviation |=  0xffffe00;
//    EM_CHECK.C_phase_error_correct.c_angular_deviation |=  0xffffe00;
		EM_CHECK.A_phase_error_correct.a_angular_deviation 	=  0;
    EM_CHECK.B_phase_error_correct.b_angular_deviation  =  0;
    EM_CHECK.C_phase_error_correct.c_angular_deviation  =  0;
    EM_CHECK.A_phase_error_correct.Pa_activepower_small = 0;
    EM_CHECK.B_phase_error_correct.Pb_activepower_small = 0;
    EM_CHECK.C_phase_error_correct.Pc_activepower_small = 0;
}




void A_phase_voltage_correct(void) //A相电压校正
{
    //log_print2(0X05,"EM_VALUE.Rated_Vn:  %.3f",EM_VALUE.Rated_Vn);
    //log_print2(0X05,"EM_VALUE.Va:  %.3f",EM_VALUE.A_Phase_parameter.Va);
    EM_VALUE.A_Phase_parameter.Va_err = em_error_compute(EM_VALUE.Rated_Vn, EM_VALUE.A_Phase_parameter.Va);
    EM_CHECK.A_phase_error_correct.Va_value = (int32_t)em_ratioerror_compute(EM_VALUE.A_Phase_parameter.Va_err, EM_CHECK.A_phase_error_correct.Va_value);
}

void B_phase_voltage_correct(void) //B相电压校正
{

    EM_VALUE.B_Phase_parameter.Vb_err = em_error_compute(EM_VALUE.Rated_Vn, EM_VALUE.B_Phase_parameter.Vb);
    EM_CHECK.B_phase_error_correct.Vb_value = (int32_t)em_ratioerror_compute(EM_VALUE.B_Phase_parameter.Vb_err, EM_CHECK.B_phase_error_correct.Vb_value);
}

void C_phase_voltage_correct(void)  //C相电压校正
{
    EM_VALUE.C_Phase_parameter.Vc_err = em_error_compute(EM_VALUE.Rated_Vn, EM_VALUE.C_Phase_parameter.Vc);
    EM_CHECK.C_phase_error_correct.Vc_value = (int32_t)em_ratioerror_compute(EM_VALUE.C_Phase_parameter.Vc_err, EM_CHECK.C_phase_error_correct.Vc_value);
}

void D_phase_voltage_correct(void)  //D相电压校正
{
    EM_VALUE.D_Phase_parameter.Vd_err = em_error_compute(EM_VALUE.Rated_Vn, EM_VALUE.D_Phase_parameter.Vd);
    EM_CHECK.D_phase_error_correct.Vd_value = (int32_t)em_ratioerror_compute(EM_VALUE.D_Phase_parameter.Vd_err, EM_CHECK.D_phase_error_correct.Vd_value);
}

/***************************三相电压比差校正**********************************/
void three_phase_volt_correct(void)  //ADK自动校表1.0	100%
{
    uint8_t write_flag = 0;//写入验证
    uint8_t bcd_buf[3] = {0};

    for(int i = 0; i < 3; i++) //三相
    {

        memcpy(bcd_buf, &checkmater_dlt645.data[22 + i * 2], 2);
        EM_VALUE.Rated_Vn = (float_t)ul_bx_bcd_to_dec(bcd_buf, 2, 1) / 10; //额定电压
        log_print2(0X05,"EM_VALUE.Vn=%.2f",EM_VALUE.Rated_Vn);
        memset(bcd_buf, 0, 2);

        switch(i)
        {
            case 0:
                A_phase_voltage_correct();  //A相电压比差校正
                break;

            case 1:
                B_phase_voltage_correct();  //B相电压比差校正
                break;

            case 2:
                C_phase_voltage_correct();  //C相电压比差校正
                break;

            case 3:
                D_phase_voltage_correct();  //C相电压比差校正
                break;

            default:
                break;
        }
    }
}


void A_phase_current_correct(void) //A相电流比差校正
{
    //log_print2(0X05,"EM_VALUE.Rated_In:  %.3f",EM_VALUE.Rated_In);
    //log_print2(0X05,"EM_VALUE.Ia:  %.3f",EM_VALUE.A_Phase_parameter.Ia);
    EM_VALUE.A_Phase_parameter.Ia_err = em_error_compute(EM_VALUE.Rated_In, EM_VALUE.A_Phase_parameter.Ia);
    EM_CHECK.A_phase_error_correct.Ia_value = (int32_t)em_ratioerror_compute(EM_VALUE.A_Phase_parameter.Ia_err, EM_CHECK.A_phase_error_correct.Ia_value);
}

void B_phase_current_correct(void) //B相电流比差校正
{

    EM_VALUE.B_Phase_parameter.Ib_err = em_error_compute(EM_VALUE.Rated_In, EM_VALUE.B_Phase_parameter.Ib);
    EM_CHECK.B_phase_error_correct.Ib_value = (int32_t)em_ratioerror_compute(EM_VALUE.B_Phase_parameter.Ib_err, EM_CHECK.B_phase_error_correct.Ib_value);
}

void C_phase_current_correct(void)  //C相电流比差校正
{
    EM_VALUE.C_Phase_parameter.Ic_err = em_error_compute(EM_VALUE.Rated_In, EM_VALUE.C_Phase_parameter.Ic);
    EM_CHECK.C_phase_error_correct.Ic_value = (int32_t)em_ratioerror_compute(EM_VALUE.C_Phase_parameter.Ic_err, EM_CHECK.C_phase_error_correct.Ic_value);
}

void D_phase_current_correct(void)  //D相电流比差校正
{
    EM_VALUE.D_Phase_parameter.Id_err = em_error_compute(EM_VALUE.Rated_In, EM_VALUE.D_Phase_parameter.Id);
	  //log_print2(LL_ALL, "ID ERR:%.2f", EM_VALUE.D_Phase_parameter.Id_err);
    EM_CHECK.D_phase_error_correct.Id_value = (int32_t)em_ratioerror_compute(EM_VALUE.D_Phase_parameter.Id_err, EM_CHECK.D_phase_error_correct.Id_value);
    //log_print2(0X05,"EM_CHECKD:  %d",EM_CHECK.D_phase_error_correct.Id_value);
}

/***************************三相电流比差校正**********************************/
void three_phase_current_correct(void)  //ADK自动校表1.0	100%
{
    uint8_t bcd_buf[3] = {0};

    for(int i = 0; i < 3; i++) //三相
    {
        memcpy(bcd_buf, &checkmater_dlt645.data[16 + i * 2], 2);
        uint8_t bcd_buf_change[2] = {bcd_buf[0], 0X83};
		

        EM_VALUE.Rated_In = (float_t)ul_bx_bcd_to_dec(bcd_buf, 2, 1); //额定电流
		if ( EM_VALUE.Rated_In == 5000)	// 5A参数
		{
			EM_VALUE.Rated_In = EM_VALUE.Rated_In / 1000;
		}
		else if (EM_VALUE.Rated_In == 1000)	// 10A参数
		{
			EM_VALUE.Rated_In = EM_VALUE.Rated_In / 100;
		}
		else if(EM_VALUE.Rated_In == 150 )  //1.5
		{
			EM_VALUE.Rated_In = EM_VALUE.Rated_In / 100;
		}
		
        memset(bcd_buf, 0, 2);

        log_print2(0X05,"EM_VALUE.Vi=%.2f",EM_VALUE.Rated_In);
        switch(i)
        {
            case 0:
                A_phase_current_correct();  //A相电流比差校正
                break;

            case 1:
                B_phase_current_correct();  //B相电流比差校正
                break;

            case 2:
                C_phase_current_correct();  //C相电流比差校正
                break;

            case 3:
                D_phase_current_correct();  //C相电流比差校正
                break;

            default:
                break;
        }
    }
}

void phased_current_correct(void)  //零线电流
{
		uint8_t bcd_buf[3] = {0};
		memcpy(bcd_buf, &checkmater_dlt645.data[4], 2);
		EM_VALUE.Rated_In = (float_t)ul_bx_bcd_to_dec(bcd_buf, 2, 1) / 100; //额定电流
		log_print2(LL_ALL, "In:%.2f", EM_VALUE.Rated_In);
		memset(bcd_buf, 0, 2);
		D_phase_current_correct();  //D相电流比差校正
}



void A_phase_power_correct(void) //A相功率比差校正
{
    EM_VALUE.A_Phase_parameter.Pa_err = em_error_compute(EM_VALUE.Rated_Pn, EM_VALUE.A_Phase_parameter.Pa);//-54419663
    EM_CHECK.A_phase_error_correct.Pa_activepower = (int32_t)em_ratioerror_compute(EM_VALUE.A_Phase_parameter.Pa_err, EM_CHECK.A_phase_error_correct.Pa_activepower);

}

void B_phase_power_correct(void) //B相功率比差校正
{
    EM_VALUE.B_Phase_parameter.Pb_err = em_error_compute(EM_VALUE.Rated_Pn, EM_VALUE.B_Phase_parameter.Pb);//-54419663
    EM_CHECK.B_phase_error_correct.Pb_activepower = (int32_t)em_ratioerror_compute(EM_VALUE.B_Phase_parameter.Pb_err, EM_CHECK.B_phase_error_correct.Pb_activepower);
}


void C_phase_power_correct(void)  //C相功率比差校正
{
	EM_VALUE.C_Phase_parameter.Pc_err = em_error_compute(EM_VALUE.Rated_Pn, EM_VALUE.C_Phase_parameter.Pc);//-54419663
    EM_CHECK.C_phase_error_correct.Pc_activepower = (int32_t)em_ratioerror_compute(EM_VALUE.C_Phase_parameter.Pc_err, EM_CHECK.C_phase_error_correct.Pc_activepower);
}


void D_phase_power_correct(void)  //D相功率比差校正
{
    EM_VALUE.D_Phase_parameter.Pd_err = em_error_compute(EM_VALUE.Rated_Pn, EM_VALUE.D_Phase_parameter.Pd);//-54419663
    EM_CHECK.D_phase_error_correct.Pd_activepower = (int32_t)em_ratioerror_compute(EM_VALUE.D_Phase_parameter.Pd_err, EM_CHECK.D_phase_error_correct.Pd_activepower);
}


/***************************三相功率比差校正**********************************/
void three_phase_power_correct(void)  //ADK自动校表1.0	100%
{
    uint8_t bcd_buf[4] = {0};

    for(int i = 0; i < 3; i++) //三相
    {
        memcpy(bcd_buf, &checkmater_dlt645.data[4 + i * 4], 4);
        EM_VALUE.Rated_Pn = (float_t)ul_bx_bcd_to_dec(bcd_buf, 4, 1) / 1000; //额定功率
        log_print2(LL_ALL,"bigPn=%.2f",EM_VALUE.Rated_Pn);
        memset(bcd_buf, 0, 4);

        switch(i)
        {
            case 0:
                A_phase_power_correct();  //A相功率比差校正
                break;

            case 1:
                B_phase_power_correct();  //B相功率比差校正
                break;

            case 2:
                C_phase_power_correct();  //C相功率比差校正
                break;

            case 3:
                D_phase_power_correct();  //D相功率比差校正
                break;

            default:
                break;
        }
    }
}


void A_phase_power_angle_correct(void) //A相功率角差校正
{
    EM_CHECK.A_phase_error_correct.a_angular_deviation &= ~0x000001ff  ;
	log_print2(LL_ALL, "PA:%.2f", EM_VALUE.A_Phase_parameter.Pa);
    EM_VALUE.A_Phase_parameter.a_angular_deviation_err = em_error_compute(EM_VALUE.Rated_Pn, EM_VALUE.A_Phase_parameter.Pa);
	log_print2(LL_ALL, "ErrA:%.2f", EM_VALUE.A_Phase_parameter.a_angular_deviation_err );

    if(EM_VALUE.A_Phase_parameter.a_angular_deviation_err >= 0)
    {
//        EM_CHECK.A_phase_error_correct.a_angular_deviation |= (int32_t)round(EM_VALUE.A_Phase_parameter.a_angular_deviation_err * 1505.5) & 0x000001ff;
        EM_CHECK.A_phase_error_correct.a_angular_deviation |= (int32_t)round(EM_VALUE.A_Phase_parameter.a_angular_deviation_err * 6022) & 0x000001ff;

    }
    else
    {
//        EM_CHECK.A_phase_error_correct.a_angular_deviation |= ((int32_t)round(EM_VALUE.A_Phase_parameter.a_angular_deviation_err * 1505.5) & 0x000000ff) | 0x00000100;
        EM_CHECK.A_phase_error_correct.a_angular_deviation |= ((int32_t)round(EM_VALUE.A_Phase_parameter.a_angular_deviation_err * 6022) & 0x000000ff) | 0x00000100;
		
    }
    log_print2(0X05,"%04X", EM_CHECK.A_phase_error_correct.a_angular_deviation);
}

void B_phase_power_angle_correct(void) //B相功率角差校正
{ 
    EM_CHECK.B_phase_error_correct.b_angular_deviation &= ~0x000001ff  ;
	log_print2(LL_ALL, "PB:%.2f", EM_VALUE.B_Phase_parameter.Pb);
    EM_VALUE.B_Phase_parameter.b_angular_deviation_err = em_error_compute(EM_VALUE.Rated_Pn, EM_VALUE.B_Phase_parameter.Pb);
	log_print2(LL_ALL, "ErrB:%.2f", EM_VALUE.B_Phase_parameter.b_angular_deviation_err );

    if(EM_VALUE.B_Phase_parameter.b_angular_deviation_err >= 0)
    {
//        EM_CHECK.B_phase_error_correct.b_angular_deviation |= (int32_t)round(EM_VALUE.B_Phase_parameter.b_angular_deviation_err * 1505.5) & 0x000001ff;
        EM_CHECK.B_phase_error_correct.b_angular_deviation |= (int32_t)round(EM_VALUE.B_Phase_parameter.b_angular_deviation_err * 6022) & 0x000001ff;
    }
    else
    {
//        EM_CHECK.B_phase_error_correct.b_angular_deviation |= ((int32_t)round(EM_VALUE.B_Phase_parameter.b_angular_deviation_err * 1505.5) & 0x000000ff) | 0x00000100;
        EM_CHECK.B_phase_error_correct.b_angular_deviation |= ((int32_t)round(EM_VALUE.B_Phase_parameter.b_angular_deviation_err * 6022) & 0x000000ff) | 0x00000100;
    }
    log_print2(0X05,"%04X", EM_CHECK.B_phase_error_correct.b_angular_deviation);

}

void C_phase_power_angle_correct(void)  //C相功率角差校正
{
    //log_print2(0X05,"EM_VALUE.Rated_Pn:  %.3f",EM_VALUE.Rated_Pn);
    //log_print2(0X05,"EM_VALUE.Pc:  %.3f",EM_VALUE.C_Phase_parameter.Pc);
    EM_CHECK.C_phase_error_correct.c_angular_deviation &= ~0x000001ff;
	log_print2(LL_ALL, "PC:%.2f", EM_VALUE.C_Phase_parameter.Pc);
    EM_VALUE.C_Phase_parameter.c_angular_deviation_err = em_error_compute(EM_VALUE.Rated_Pn, EM_VALUE.C_Phase_parameter.Pc);
  log_print2(LL_ALL, "ErrC:%.2f", EM_VALUE.C_Phase_parameter.c_angular_deviation_err );
    if(EM_VALUE.C_Phase_parameter.c_angular_deviation_err >= 0)
    {
//        EM_CHECK.C_phase_error_correct.c_angular_deviation |= (int32_t)round(EM_VALUE.C_Phase_parameter.c_angular_deviation_err * 1505.5) & 0x000001ff;
        EM_CHECK.C_phase_error_correct.c_angular_deviation |= (int32_t)round(EM_VALUE.C_Phase_parameter.c_angular_deviation_err * 6022) & 0x000001ff;
    }
    else
    {
//        EM_CHECK.C_phase_error_correct.c_angular_deviation |= ((int32_t)round(EM_VALUE.C_Phase_parameter.c_angular_deviation_err * 1505.5) & 0x000000ff) | 0x00000100;
        EM_CHECK.C_phase_error_correct.c_angular_deviation |= ((int32_t)round(EM_VALUE.C_Phase_parameter.c_angular_deviation_err * 6022) & 0x000000ff) | 0x00000100;
    }
    log_print2(0X05,"%04X", EM_CHECK.C_phase_error_correct.c_angular_deviation);
}

void three_phase_power_angle_correct(void) //三相功率角差校正
{
    uint8_t bcd_buf[4] = {0};

    for(int i = 0; i < 3; i++) //三相
    {
        memcpy(bcd_buf, &checkmater_dlt645.data[4 + i * 4], 4);
		
        EM_VALUE.Rated_Pn = (float_t)ul_bx_bcd_to_dec(bcd_buf, 4, 1);// / 1000; //额定功率
		
					log_print2(LL_ALL, "PnBefor:%.2f", EM_VALUE.Rated_Pn);

		if (EM_VALUE.Rated_Pn == 550000)
			EM_VALUE.Rated_Pn = EM_VALUE.Rated_Pn  / 1000;
		else if (EM_VALUE.Rated_Pn == 165000)
			EM_VALUE.Rated_Pn  = EM_VALUE.Rated_Pn / 1000;
		
		
		
        log_print2(LL_ALL,"MiddlePn=%.2f",EM_VALUE.Rated_Pn);
        memset(bcd_buf, 0, 4);

        switch(i)
        {
            case 0:
                A_phase_power_angle_correct();  //A相功率角差校正
                break;

            case 1:
                B_phase_power_angle_correct();  //B相功率角差校正
                break;

            case 2:
                C_phase_power_angle_correct();  //C相功率角差校正
                break;

            default:
                break;
        }
    }

}



void A_phase_power_small_correct(void) //A相小信号功率校正
{
    EM_VALUE.A_Phase_parameter.Pa_small_err = em_error_compute(EM_VALUE.Rated_Pn, EM_VALUE.A_Phase_parameter.Pa);
//    EM_CHECK.A_phase_error_correct.Pa_activepower_small = (-0.05 * EM_VALUE.A_Phase_parameter.Pa_small_err * em_config.intput_v * em_config.intput_Ia * 32 * 709441000);
	EM_CHECK.A_phase_error_correct.Pa_activepower_small = (-0.05 * EM_VALUE.A_Phase_parameter.Pa_small_err * em_config.intput_v * em_config.intput_Ia * 4 * 709441000);
}

void B_phase_power_small_correct(void) //B相小信号功率校正
{
    EM_VALUE.B_Phase_parameter.Pb_small_err = em_error_compute(EM_VALUE.Rated_Pn, EM_VALUE.B_Phase_parameter.Pb);
//    EM_CHECK.B_phase_error_correct.Pb_activepower_small = (-0.05 * EM_VALUE.B_Phase_parameter.Pb_small_err * em_config.intput_v * em_config.intput_Ia * 32 * 709441000);
	EM_CHECK.B_phase_error_correct.Pb_activepower_small = (-0.05 * EM_VALUE.B_Phase_parameter.Pb_small_err * em_config.intput_v * em_config.intput_Ia * 4 * 709441000);
}

void C_phase_power_small_correct(void)  //C相小信号功率校正
{
    EM_VALUE.C_Phase_parameter.Pc_small_err = em_error_compute(EM_VALUE.Rated_Pn, EM_VALUE.C_Phase_parameter.Pc);
//    EM_CHECK.C_phase_error_correct.Pc_activepower_small = (-0.05 * EM_VALUE.C_Phase_parameter.Pc_small_err * em_config.intput_v * em_config.intput_Ia * 32 * 709441000);
	EM_CHECK.C_phase_error_correct.Pc_activepower_small = (-0.05 * EM_VALUE.C_Phase_parameter.Pc_small_err * em_config.intput_v * em_config.intput_Ia * 4 * 709441000);
}

void three_phase_power_small_correct(void) //三相小功率校正
{
    uint8_t bcd_buf[4] = {0};

    for(int i = 0; i < 3; i++) //三相
    {
        memcpy(bcd_buf, &checkmater_dlt645.data[4 + i * 4], 4);
        EM_VALUE.Rated_Pn = (float_t)ul_bx_bcd_to_dec(bcd_buf, 4, 1) / 1000; //额定功率
				if (EM_VALUE.Rated_Pn ==165) EM_VALUE.Rated_Pn /= 10; 
				// 获取额定电流（需要确认数据协议中额定电流的位置）
        memcpy(bcd_buf, &checkmater_dlt645.data[16 + i * 2], 2);
        EM_VALUE.Rated_In = (float_t)ul_bx_bcd_to_dec(bcd_buf, 2, 1);
			  if(EM_VALUE.Rated_In == 7500) EM_VALUE.Rated_In /= 100000;
        else if (EM_VALUE.Rated_In == 5000) EM_VALUE.Rated_In /= 1000;
        else if (EM_VALUE.Rated_In == 1000) EM_VALUE.Rated_In /= 100;
        else if (EM_VALUE.Rated_In == 150) EM_VALUE.Rated_In /= 100;
        log_print2(LL_ALL,"smallPn:  %.2f",EM_VALUE.Rated_Pn);
				log_print2(LL_ALL,"\nsmallIn:  %.4f",EM_VALUE.Rated_In);
        memset(bcd_buf, 0, 4);

        switch(i)
        {
            case 0:
                A_phase_power_small_correct();  //A相功率角差校正
                break;

            case 1:
                B_phase_power_small_correct();  //B相功率角差校正
                break;

            case 2:
                C_phase_power_small_correct();  //C相功率角差校正
                break;

            default:
                break;
        }
				
		// 		switch(i)
        // {
        //     case 0:
        //         A_phase_current_correct();  //A相电流比差校正
        //         break;

        //     case 1:
        //         B_phase_current_correct();  //B相电流比差校正
        //         break;

        //     case 2:
        //         C_phase_current_correct();  //C相电流比差校正
        //         break;

        //     case 3:
        //         D_phase_current_correct();  //D相电流比差校正
        //         break;

        //     default:
        //         break;
        // }
    }

}








void adk_readmaternum(void)
{
    uint8_t checkmater_response[21] = {0};

    for(uint8_t i = 0; i < 4; i++)
    {
        checkmater_response[i] = 0xFE;
    }

    checkmater_response[4] = 0x68;

    for(uint8_t i = 5; i < 11; i++)
    {
        checkmater_response[i] = 0x11;
    }

    checkmater_response[11] = 0x68;

    checkmater_response[12] = 0x93;

    checkmater_response[13] = 0x05;

    memcpy(&checkmater_response[14], &MainData.meter_info.meter_num_input, 5);

    checkmater_response[19] = add8(checkmater_response, 5, 15) ;
    checkmater_response[20] = 0x16;
    uart2_sendbuf(checkmater_response, 21);
    uart0_SendBuf(checkmater_response, 21);
}

//厂测状态回复
void product_test_response(void)
{
    uint8_t checkmater_response[20] = {0};
    uint8_t hex_result[3];
    output_hex(hex_result);

    //protest_open = 1;//打开厂测开关

    for(uint8_t i = 0; i < 4; i++)
    {
        checkmater_response[i] = 0x7E;
    }

    checkmater_response[4] = 0x68;

    for(uint8_t i = 5; i < 11; i++)
    {
        checkmater_response[i] = 0x11;
    }

    checkmater_response[11] = 0x68;

    checkmater_response[12] = 0x08;

    checkmater_response[13] = 0x04;

    //输出对应寄存器状态
    checkmater_response[14] = hex_result[0];
    checkmater_response[15] = hex_result[1];
    checkmater_response[16] = hex_result[2];
    checkmater_response[17] = 0x00;

    checkmater_response[18] = add8(checkmater_response, 5, 17) ;
    checkmater_response[19] = 0x16;
    uart2_sendbuf(checkmater_response, 17);
    uart0_SendBuf(checkmater_response, 17);

}


void adk_checkmater_response(uint8_t result, uint8_t control_code)
{
    uint8_t checkmater_response[17] = {0};

    for(uint8_t i = 0; i < 4; i++)
    {
        checkmater_response[i] = 0x7E;
    }

    checkmater_response[4] = 0x68;

    for(uint8_t i = 5; i < 11; i++)
    {
        checkmater_response[i] = 0x11;
    }

    checkmater_response[11] = 0x68;

    checkmater_response[12] = control_code;

    checkmater_response[13] = 0x05;

    checkmater_response[14] = result;

    checkmater_response[15] = add8(checkmater_response, 5, 14) ;
    checkmater_response[16] = 0x16;
    uart2_sendbuf(checkmater_response, 17);
    uart0_SendBuf(checkmater_response, 17);

}

void meter_rx_clear(void)
{
    memset(&check_mater, 0, sizeof(check_mater));
}

void dlt645_rx_clear(void)
{
    memset(&dlt645_rx, 0, sizeof(dlt645_rx));
}

void buffer_to_dtl645(void)
{
    checkmater_dlt645.header1 = dlt645_rx.buf[4];
    memcpy(&checkmater_dlt645.mater_num, &dlt645_rx.buf[5], 6);
    checkmater_dlt645.header2 = dlt645_rx.buf[11];
    checkmater_dlt645.control_code = dlt645_rx.buf[12];
    checkmater_dlt645.data_len = dlt645_rx.buf[13];
    memcpy(checkmater_dlt645.data, &dlt645_rx.buf[14], checkmater_dlt645.data_len);
    checkmater_dlt645.add8_num = dlt645_rx.buf[14 + checkmater_dlt645.data_len];
    checkmater_dlt645.end = dlt645_rx.buf[15 + checkmater_dlt645.data_len];
}






