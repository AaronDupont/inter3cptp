/*****************************************************************************************************
****公司名称：■无锡中仪智能科技有限公司
****文件名称：■key.c
****摘    要：■按键模块  包含秒级别的按键检测
******************************************************************************************************/
#include "key.h"
#include "main.h"

INT32UBIT key_status; // 各个端口按键动作状态
uint8_t write_role = 0;//编程写权限  0：非编程模式，1：编程模式
uint8_t cover_all_clear = 0;//是否要清除事件

uint8_t lcd_top_open_flag = 0;
uint8_t lcd_terminal_open_flag = 0;
uint8_t terminal_isopen = 0;//尾盖状态
uint8_t top_isopen = 0;//上盖状态
uint8_t clear_wait = 0;//等待检测标识

INT8UBIT	un8_key_BitVar = {0};
uint32_t key_count = 0 ;//按键1按下次数
uint32_t key2_count = 0 ;//按键2按下次数
uint32_t key3_count = 0 ;//按键3按下次数
uint32_t key4_count = 0 ;//按键4按下次数
uint8_t key1_value = 0;//按键2状态
uint8_t key2_value = 0;//按键2状态
extern volatile uint16_t gui_alert_report_Event;

void key_init(void)
{
    //D12 KEY1  D13  KEY1 KEY2
    GPIO_InitType GPIO_InitStruct;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_OUTPUT_CMOS;
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_1;

    GPIOBToF_Init(GPIOE, &GPIO_InitStruct);
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_OUTPUT_CMOS;
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_0;
    GPIOBToF_Init(GPIOB, &GPIO_InitStruct);

    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_OUTPUT_CMOS;
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_6;
    GPIOBToF_Init(GPIOB, &GPIO_InitStruct);

    // A2 COVER1  A6 COVER2  A4  KEY1  A5 KEY2
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_INPUT;
    GPIO_InitStruct.GPIO_Pin = KEY1_PIN | KEY2_PIN | COVER1_UP_PIN | COVER2_DOWN_PIN ;
    GPIOA_Init(GPIOA, &GPIO_InitStruct);

    //工厂模式初始化存储数据
    if(MainData.production_mode != 0 && MainData.production_mode != 1 && MainData.production_mode != 2) //检测值是否合法
    {
        //数据不合法，置默认值
        MainData.production_mode = 0;
    }


}

/**********************************************************************
**函数原型:	void key_scan(void)
**函数作用:	key1按键检测
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void key_scan(void)
{
    if (key1_value != key1_get)
    {
        key1_value = key1_get;
    }

    if (key2_value != key2_get)
    {
        key2_value = key2_get;
    }

    if (key1_value == 0)
    {
        key_count++;

        if (key_count >= KEY_LONGPRESS_MAX_NUM)
        {
            key_count = KEY_LONGPRESS_MAX_NUM;
            KEY_DOWN_MAX_BIT  = 1;
        }

        if (key_count == KEY_LONGPRESS_5S_NUM)
        {
            KEY_DOWN_5S_BIT = 1;
        }

        if (  SLEEP_STATUS == 0 && METER_TEMP_WAKE_UP_FLAG == 0)
        {
            if (key_count == KEY_LONGPRESS_3S_NUM)
            {
                KEY_DOWN_3S_BIT = 1;
            }
        }
        else
        {
            KEY_DOWN_3S_BIT = 0;
        }

        if (  SLEEP_STATUS == 0 && METER_TEMP_WAKE_UP_FLAG == 0)
        {
            if (key_count == KEY_LONGPRESS_2S_NUM)
            {
                KEY_DOWN_2S_BIT = 1;
            }
        }
        else
        {
            KEY_DOWN_2S_BIT = 0;
        }

        if (key_count == KEY_LONGPRESS_1S_NUM)
        {
            KEY_DOWN_1S_BIT = 1;
            //product_process(2,1009,1);//检测状态变更
        }

    }
    else
    {
        if (key_count >= 10  && key_count < 50)
        {
            KEY_DOWN_BIT = 1;
            product_process(2, 1009, 1); //检测状态变更
        }

        key_count = 0;
    }

    //按键2编程键处理
    if(key2_value == 0) //按下按钮，编程按钮
    {
        key2_count++;

    }
    else  //松开按钮
    {
        if(key2_count >= 10 && key2_count < 50) //按钮按下
        {
//			relay_off();
            write_role = write_role == 1 ? 0 : 1; //变更编程按钮状态，变为写状态
            product_process(2, 1010, 1); //检测状态变更
        }

//			else if(key2_count >= KEY_LONGPRESS_MAX_NUM){//长按按键恢复出厂设置
//				MainData.power_up_para_init_flag = 0x00;//写入一个标记值
//				DataLayer_operation(MAINDATA_WRITE,DATALAYER_OPERATION_power_up_para_init_flag);
//			}

        key2_count = 0;
    }

}

/**********************************************************************
**函数原型:	void uncap_scan(void)
**函数作用:	开盖检测
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/





uint8_t terminal_date_time[17];
uint8_t top_date_time[17];





//uint8_t terminal_cover_open_flag = 0;
//uint8_t terminal_cover_close_flag = 0;
//uint8_t top_cover_close_flag = 0;
//uint8_t top_cover_open_flag = 0;


void updateData(uint8_t data[])
{
    static uint8_t up_limit = 0x35;
    static uint8_t upper_limit = 0x39;
    static uint8_t lower_limit = 0x30;
    data[1]++; // 逐渐增加第二个元素的值

    if (data[1] > upper_limit)
    {
        data[1] = lower_limit; // 如果达到上限，重置为下限
        data[0]++; // 增加第一个元素的值

        if (data[0] == up_limit)
        {
            data[0] = lower_limit; // 如果第一个元素也达到上限，重置为下限
        }
    }
}

uint8_t top_first_cover_open_flag = 1;
void top_first_cover_open(void)
{
    if ((top_first_cover_open_flag) && (MainData.cover2_open.top_date_time[0] == 0X00))  	// 首次终端盖开盖时间只保存一次
    {
        KEY_UPCOVER_FIRST_OPEN_FLAG = 1;
        uint8_t Dynamic_top_local_year[2];
        sprintf((char *)Dynamic_top_local_year, "%02d", ByteBCD2HEX(MainData.mytmstruct.tm_year));

        uint8_t Dynamic_top_local_mon[2];
        sprintf((char *)Dynamic_top_local_mon, "%02d", ByteBCD2HEX(MainData.mytmstruct.tm_mon));

        uint8_t Dynamic_top_local_mday[2];
        sprintf((char *)Dynamic_top_local_mday, "%02d", ByteBCD2HEX(MainData.mytmstruct.tm_mday));

        uint8_t Dynamic_top_local_hour[2];
        sprintf((char *)Dynamic_top_local_hour, "%02d", ByteBCD2HEX(MainData.mytmstruct.tm_hour));

        uint8_t Dynamic_top_local_min[2];
        sprintf((char *)Dynamic_top_local_min, "%02d", ByteBCD2HEX(MainData.mytmstruct.tm_min));

        uint8_t Dynamic_top_local_sec[2];
        sprintf((char *)Dynamic_top_local_sec, "%02d", ByteBCD2HEX(MainData.mytmstruct.tm_sec));


        uint8_t top_cover_date[16] = {0xB2, 0x30, Dynamic_top_local_year[0], Dynamic_top_local_year[1], Dynamic_top_local_mon[0], Dynamic_top_local_mon[1],
                                      Dynamic_top_local_mday[0], Dynamic_top_local_mday[1], 0x30, 0xB4, Dynamic_top_local_hour[0], Dynamic_top_local_hour[1], Dynamic_top_local_min[0],
                                      Dynamic_top_local_min[1], Dynamic_top_local_sec[0], Dynamic_top_local_sec[1]
                                     };


        memcpy(&MainData.cover2_open.top_date_time[0], &top_cover_date[0], 16);

        DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_cover2_open);
    }
}
uint8_t terminal_first_open_flag = 1;
void terminal_first_cover_open(void)
{
    if ((terminal_first_open_flag) && (MainData.cover1_open.terminal_date_time[0] == 0X00)) // 首次上盖开盖时间保存 , 只保存1次
    {
        terminal_first_open_flag = 0;
        //...................first cover open record......................................
        uint8_t Dynamic_terminal_local_year[2];
        sprintf((char *)Dynamic_terminal_local_year, "%02d", ByteBCD2HEX(MainData.mytmstruct.tm_year));

        uint8_t Dynamic_terminal_local_mon[2];
        sprintf((char *)Dynamic_terminal_local_mon, "%02d", ByteBCD2HEX(MainData.mytmstruct.tm_mon));

        uint8_t Dynamic_terminal_local_mday[2];
        sprintf((char *)Dynamic_terminal_local_mday, "%02d", ByteBCD2HEX(MainData.mytmstruct.tm_mday));


        uint8_t Dynamic_terminal_local_hour[2];
        sprintf((char *)Dynamic_terminal_local_hour, "%02d", ByteBCD2HEX(MainData.mytmstruct.tm_hour));

        uint8_t Dynamic_terminal_local_min[2];
        sprintf((char *)Dynamic_terminal_local_min, "%02d", ByteBCD2HEX(MainData.mytmstruct.tm_min));

        uint8_t Dynamic_terminal_local_sec[2];
        sprintf((char *)Dynamic_terminal_local_sec, "%02d", ByteBCD2HEX(MainData.mytmstruct.tm_sec));

        uint8_t terminal_cover_date[16] = {0xB2, 0x30, Dynamic_terminal_local_year[0], Dynamic_terminal_local_year[1], Dynamic_terminal_local_mon[0], Dynamic_terminal_local_mon[1],
                                           Dynamic_terminal_local_mday[0], Dynamic_terminal_local_mday[1], 0x30, 0xB4, Dynamic_terminal_local_hour[0], Dynamic_terminal_local_hour[1],
                                           Dynamic_terminal_local_min[0], Dynamic_terminal_local_min[1], Dynamic_terminal_local_sec[0], Dynamic_terminal_local_sec[1]
                                          };


        memcpy(&MainData.cover1_open.terminal_date_time[0], &terminal_cover_date[0], 16);
        DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_cover1_open);
    }
}


// 上盖开盖记录保存
void top_cover_open_event(void)
{
    //..................................开盖次数.........................................................
    if ((MainData.cover_open_numbers.terminal_box_open_number[0] & 0xF0) == 0)
    {
        MainData.cover_open_numbers.terminal_box_open_number[0] = 0x30;
        MainData.cover_open_numbers.terminal_box_open_number[1] = 0x30;
    }

    // 计算协议时间
    transfer_time_2_str();

    updateData(MainData.cover_open_numbers.merter_cover_open_number); //开盖次数增加
    DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_cover_open_numbers);
    //....................开上盖时间数据存储(fraud detection log)........................................
    DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_cover_index); //读出索引值

    if(MainData.fraud_detection_index.cover1_cover2_index_sum > 51)
    {
        // 如果多了， 总条数 + 1 ， 满了不执行
        MainData.fraud_detection_index.cover1_cover2_index_sum = 0;
        MainData.fraud_detection_index.cover1_cover2_index = 0;
    }

    if (MainData.fraud_detection_index.cover1_cover2_index == 50)
    {
        // 如果条数是50 ， index恢复0 ， sum = 51
        MainData.fraud_detection_index.cover1_cover2_index = 0;
        MainData.fraud_detection_index.cover1_cover2_index_sum = 51;
    }

    // 加之前， index + 1
    MainData.fraud_detection_index.cover1_cover2_index++;

    if (MainData.fraud_detection_index.cover1_cover2_index_sum < 51)
    {
        // 如果没满， 总条数 + 1 ， 满了不执行
        MainData.fraud_detection_index.cover1_cover2_index_sum++;
    }



    // 容器
    fraud_detection_log_data_t  fraud_detection_log_posite;
    // cover1数据
    uint8_t fraud_terminal_cover_open_date[26] = {tm_year[0], tm_year[1], tm_year[2], tm_year[3], tm_month[0], tm_month[1], tm_day[0], tm_day[1], 0x30, 0xB4,
                                                  tm_hour[0], tm_hour[1], tm_minute[0], tm_minute[1], tm_sec[0], tm_sec[1], 0x30, 0x30, 0x30, 0x30, 0xB7, 0xB8, 0x30, 0x30, 0xB2, 0xC3
                                                 };
    memcpy(fraud_detection_log_posite.fraud_detection_log_data, &fraud_terminal_cover_open_date[0], 26); //写
    cover_store_data_write_to_eeprom(MainData.fraud_detection_index.cover1_cover2_index,
                                     (uint8_t*)&fraud_detection_log_posite, 26);//存储数据
    DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_cover_index); //存储长度

}

// 上盖关盖记录保存
void top_cover_close(void)
{
    //..................................开盖次数.........................................................
    if ((MainData.cover_open_numbers.terminal_box_open_number[0] & 0xF0) == 0)
    {
        MainData.cover_open_numbers.terminal_box_open_number[0] = 0x30;
        MainData.cover_open_numbers.terminal_box_open_number[1] = 0x30;
    }


    //....................关上盖时间数据存储(fraud detection log)........................................
    DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_cover_index); //读出索引值

    if(MainData.fraud_detection_index.cover1_cover2_index_sum > 51)
    {
        // 如果多了， 总条数 + 1 ， 满了不执行
        MainData.fraud_detection_index.cover1_cover2_index_sum = 0;
        MainData.fraud_detection_index.cover1_cover2_index = 0;
    }

    if (MainData.fraud_detection_index.cover1_cover2_index == 50)
    {
        // 如果条数是50 ， index恢复0 ， sum = 51
        MainData.fraud_detection_index.cover1_cover2_index = 0;
        MainData.fraud_detection_index.cover1_cover2_index_sum = 51;
    }

    // 加之前， index + 1
    MainData.fraud_detection_index.cover1_cover2_index++;

    if (MainData.fraud_detection_index.cover1_cover2_index_sum < 51)
    {
        // 如果没满， 总条数 + 1 ， 满了不执行
        MainData.fraud_detection_index.cover1_cover2_index_sum++;
    }


    // 计算协议时间
    transfer_time_2_str();

    // 容器
    fraud_detection_log_data_t  fraud_detection_log_posite;
    // cover1数据
    uint8_t fraud_terminal_cover_open_date[26] = {tm_year[0], tm_year[1], tm_year[2], tm_year[3], tm_month[0], tm_month[1], tm_day[0], tm_day[1], 0x30, 0xB4,
                                                  tm_hour[0], tm_hour[1], tm_minute[0], tm_minute[1], tm_sec[0], tm_sec[1], 0x30, 0x30, 0x30, 0x30, 0xB7, 0xB8, 0x30, 0x30, 0xB2, 0x44
                                                 };
    memcpy(fraud_detection_log_posite.fraud_detection_log_data, &fraud_terminal_cover_open_date[0], 26); //写
    cover_store_data_write_to_eeprom(MainData.fraud_detection_index.cover1_cover2_index,
                                     (uint8_t*)&fraud_detection_log_posite, 26);//存储数据
    DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_cover_index); //存储长度
}

//终端盖打开事件记录
void terminal_cover_open_event(void)
{
    //..................................开尾盖次数.........................................................
    if ((MainData.cover_open_numbers.merter_cover_open_number[0] & 0xF0) == 0)
    {
        MainData.cover_open_numbers.merter_cover_open_number[0] = 0x30;
        MainData.cover_open_numbers.merter_cover_open_number[1] = 0x30;
    }


    updateData(MainData.cover_open_numbers.terminal_box_open_number); //开尾盖次数
    DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_cover_open_numbers);
    //....................开终端盖时间数据存储(fraud detection log)........................................
    DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_cover_index); //读出索引值

    if (MainData.fraud_detection_index.cover1_cover2_index == 50)
    {
        // 如果条数是50 ， index恢复0 ， sum = 51
        MainData.fraud_detection_index.cover1_cover2_index = 0;
        MainData.fraud_detection_index.cover1_cover2_index_sum = 51;
    }

    // 加之前， index + 1
    MainData.fraud_detection_index.cover1_cover2_index++;

    if (MainData.fraud_detection_index.cover1_cover2_index_sum < 51)
    {
        // 如果没满， 总条数 + 1 ， 满了不执行
        MainData.fraud_detection_index.cover1_cover2_index_sum++;
    }

    // 计算协议时间
    transfer_time_2_str();
    // 容器
    fraud_detection_log_data_t  fraud_detection_log_posite;
    // cover1数据
    uint8_t fraud_terminal_cover_open_date[26] = {tm_year[0], tm_year[1], tm_year[2], tm_year[3], tm_month[0], tm_month[1], tm_day[0], tm_day[1], 0x30, 0xB4,
                                                  tm_hour[0], tm_hour[1], tm_minute[0], tm_minute[1], tm_sec[0], tm_sec[1], 0x30, 0x30, 0x30, 0x30, 0xB7, 0xB8, 0x30, 0x30, 0xB2, 0xB8
                                                 };
    memcpy(fraud_detection_log_posite.fraud_detection_log_data, &fraud_terminal_cover_open_date[0], 26); //写
    cover_store_data_write_to_eeprom(MainData.fraud_detection_index.cover1_cover2_index,
                                     (uint8_t*)&fraud_detection_log_posite, 26);//存储数据
    DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_cover_index); //存储长度
}

//终端盖关闭事件记录
void terminal_cover_close_event(void)
{
    //..................................开盖次数.........................................................
    if ((MainData.cover_open_numbers.terminal_box_open_number[0] & 0xF0) == 0)
    {
        MainData.cover_open_numbers.terminal_box_open_number[0] = 0x30;
        MainData.cover_open_numbers.terminal_box_open_number[1] = 0x30;
    }


    //....................关终端盖盖时间数据存储(fraud detection log)........................................
    DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_cover_index); //读出索引值

    if (MainData.fraud_detection_index.cover1_cover2_index == 50)
    {
        // 如果条数是50 ， index恢复0 ， sum = 51
        MainData.fraud_detection_index.cover1_cover2_index = 0;
        MainData.fraud_detection_index.cover1_cover2_index_sum = 51;
    }

    // 加之前， index + 1
    MainData.fraud_detection_index.cover1_cover2_index++;

    if (MainData.fraud_detection_index.cover1_cover2_index_sum < 51)
    {
        // 如果没满， 总条数 + 1 ， 满了不执行
        MainData.fraud_detection_index.cover1_cover2_index_sum++;
    }

    // 计算协议时间
    transfer_time_2_str();

    // 容器
    fraud_detection_log_data_t  fraud_detection_log_posite;
    // cover1数据
    uint8_t fraud_terminal_cover_open_date[26] = {tm_year[0], tm_year[1], tm_year[2], tm_year[3], tm_month[0], tm_month[1], tm_day[0], tm_day[1], 0x30, 0xB4,
                                                  tm_hour[0], tm_hour[1], tm_minute[0], tm_minute[1], tm_sec[0], tm_sec[1], 0x30, 0x30, 0x30, 0x30, 0xB7, 0xB8, 0x30, 0x30, 0xB2, 0x39
                                                 };
    memcpy(fraud_detection_log_posite.fraud_detection_log_data, &fraud_terminal_cover_open_date[0], 26); //写
    cover_store_data_write_to_eeprom(MainData.fraud_detection_index.cover1_cover2_index,
                                     (uint8_t*)&fraud_detection_log_posite, 26);//存储数据
    DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_cover_index); //存储长度
}


/**********************************************************************
**函数原型:	void uncap_scan(void)
**函数作用:	开盖检测
**入口参数:	无
**出口参数:	无
**备    注:
**作    者：Jay
************************************************************************/
void uncap_scan(void)
{
    //top上盖
    if (cover1_get)   //松开按钮 上盖
    {
        KEY_UPCOVER_CLOSE_FLAG = 0; //上盖关闭标志位打开
        //LCD_UP_OPEN_FLAG = 1;	// lcd 上盖打开屏幕显示标志
        lcd_top_open_flag = 1; // lcd 上盖打开屏幕显示标志
        top_isopen = 1;//记录顶盖状态

        /*  上盖事件保存  */
        if (KEY_UPCOVER_OPEN_FLAG == 0 && METER_IIC_INIT_FLAG == 1)   // 上表盖打开标记为0 , 进行一次保存
        {
            KEY_UPCOVER_OPEN_FLAG = 1;	//  一直打开的情况, 只保存一次
            top_first_cover_open(); ///首次打开时间记录
            top_cover_open_event(); // 每次终端开盖记录保存

            gui_alert_report_Event |= FLAG_ALERT_METER_COVER_OPEN;

        }
    }
    else     //按下按钮
    {
        KEY_UPCOVER_OPEN_FLAG = 0;	// 上盖开盖标记 清除, 意味着关盖
        //lcd_top_open_flag=0;// lcd 上盖打开屏幕显示
        top_isopen = 0;//记录顶盖状态

        if(key3_count == 0 && write_role == 1)
        {
            product_process(2, 1007, 1); //检测状态变更
            key3_count = 1;
        }

        if (KEY_UPCOVER_CLOSE_FLAG == 0 && METER_IIC_INIT_FLAG == 1)  	// 如果上盖关盖标记为0 , 进行一次保存
        {
            KEY_UPCOVER_CLOSE_FLAG = 1;	// 只保存一次
            top_cover_close();
        }
    }

    //terminal终端盖
    if (cover2_get)   //松开按钮 终端盖
    {
        KEY_TERMINALCOVER_CLOSE_FLAG = 0; //终端盖关闭标志位打开
        lcd_terminal_open_flag = 1; // lcd 终端盖打开屏幕显示标志
        terminal_isopen = 1;// 记录尾盖状态
        clear_wait = 0;			//取消等待
        btn_cover_1ms = 0;  //取消检测

        /*  上盖事件保存  */
        if (KEY_TERMINALCOVER_OPEN_FLAG == 0 && METER_IIC_INIT_FLAG == 1)   // 上表盖打开标记为0 , 进行一次保存
        {
            KEY_TERMINALCOVER_OPEN_FLAG = 1;	//  一直打开的情况, 只保存一次
            terminal_first_cover_open(); ///首次打开时间记录
            terminal_cover_open_event(); // 每次终端开盖记录保存

            gui_alert_report_Event |= FLAG_ALERT_METER_TERMINAL_COVER_OPEN;

        }
    }
    else     //按下按钮
    {
        KEY_TERMINALCOVER_OPEN_FLAG = 0;	// 终端盖开盖标记 清除, 意味着关盖
        terminal_isopen = 0;// 记录尾盖状态

        if(key4_count == 0 && write_role == 1)
        {
            product_process(2, 1008, 1); //检测状态变更
            key4_count = 1;
        }

        if (KEY_TERMINALCOVER_CLOSE_FLAG == 0 && METER_IIC_INIT_FLAG == 1)  	// 如果终端盖关盖标记为0 , 进行一次保存
        {
            KEY_TERMINALCOVER_CLOSE_FLAG = 1;	// 只保存一次
            terminal_cover_close_event();
        }
    }


}

/**********************************************************************
**函数原型:	void event_clear(void)
**函数作用:	清除事件及事件存储记录
**入口参数:	无
**出口参数:	无
**备    注:
**作    者：Jay
************************************************************************/
void event_clear(void)
{
    if(cover_all_clear == 1)
    {
        clear_measure_para_show(5);//屏幕刷新
        cover_all_clear = 0;    //重置
        standard_event_reset();//事件清零
        fraud_event_reset();//事件清零
        power_quality_event_reset();//事件清零

        //清除状态标记
        alarm_reset();

        MainData.cover2_open.top_date_time[0] = 0x00;//重置上开盖时间
        MainData.cover1_open.terminal_date_time[0] = 0x00;//重置下盖开盖时间

        //在epprom中存储这个标记，在校完表下表台之前写入标记
        MainData.production_mode = 0; //变更状态
        DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_productmode_configure); //写入epprom

    }

}

/**********************************************************************
**函数原型:	void handle_keystatus_clearance(void)
**函数作用:	用于处理低功耗模式、下盖按钮按下及生产模式下的按钮状态清除逻辑-在生产模式下工作，用于生产
**入口参数:	无
**出口参数:	无
**备    注: 出厂前需要清除事件，尾盖是最后一道工序 ，让尾盖装了时，上盖必须是装好，那么在低功耗模式下且在生产模式则自动清除事件
**作    者：Jay
************************************************************************/
void handle_keystatus_clearance(void)
{
    // 当处于睡眠模式（SLEEP_STATUS为1），终端盖关闭（terminal_isopen为0）且处于生产模式（is_production_mode为1）时，
    // 需要清除相关的屏幕显示状态以及可能涉及的生产模式相关配置等信息
    //if (SLEEP_STATUS == 1 && terminal_isopen == BUTTON_CLOSED && MainData.production_mode == 1) {
    if (terminal_isopen == BUTTON_CLOSED && MainData.production_mode == 1)
    {
        // 清除下盖屏幕显示相关状态（lcd_terminal_open_flag设为0）
        lcd_terminal_open_flag = BUTTON_CLOSED;
        // 清除上盖屏幕显示相关状态（lcd_top_open_flag设为0）
        lcd_top_open_flag = BUTTON_CLOSED;

        cover_all_clear = 1;

        //清除开盖事件记录
        //event_clear();
//				//在epprom中存储这个标记，在校完表下表台之前写入标记
//				MainData.production_mode = 0; //变更状态
//        DataLayer_operation(MAINDATA_WRITE,DATALAYER_OPERATION_productmode_configure);//写入epprom
    }
}

/**********************************************************************
**函数原型:	void key_status_scan(void)
**函数作用:	更新按钮状态处理，处理相关异常情况
**入口参数:	无
**出口参数:	无
**备    注: 尾盖关闭的情况下，上盖应该关闭，如果出现上盖异常，则处理异常消除事件
**作    者：Jay
************************************************************************/
void key_status_scan(void)
{
    if(MainData.production_mode != 1)
    {
        return;
    }

    //log_print2(0X05,"s1:%d,%d,%d,%d,%d",top_isopen,terminal_isopen,MainData.production_mode,SLEEP_STATUS,clear_wait);
    // 判断条件：当上盖打开（top_isopen为1），尾盖关闭（terminal_isopen为0），
    // 按钮检测标识为未触发（btn_cover_1ms为0）且等待检测标识为未开始（clear_wait为0）时，
    // 认为处于一种特定的异常状态，需要开始定时检测上盖状态
    if (top_isopen == BUTTON_OPEN && terminal_isopen == BUTTON_CLOSED && btn_cover_1ms == BUTTON_CLOSED && clear_wait == BUTTON_CLOSED)
    {
        // 启动定时检测，设置持续检测时间为1分钟（60000毫秒），这里表示开始计时
        btn_cover_1ms = ONE_MINUTE_IN_MS;
        // 设置等待检测标识为已开始，表明进入了定时检测的等待阶段
        clear_wait = 1;
    }
    // 当处于等待检测阶段（clear_wait为1），且上盖仍然打开（top_isopen为1），尾盖仍然关闭（terminal_isopen为0）时，
    // 检查定时检测时间是否已到（btn_cover_1ms是否减到0）
    else if (top_isopen == BUTTON_OPEN && terminal_isopen == BUTTON_CLOSED && clear_wait == 1)
    {
        if (btn_cover_1ms == BUTTON_CLOSED)
        {
            // 清除上盖打开状态，将其标记为关闭（top_isopen设为0）
            top_isopen = BUTTON_CLOSED;
            // 清除上盖屏幕显示相关状态（lcd_top_open_flag设为0）
            lcd_top_open_flag = BUTTON_CLOSED;
            //清除事件
            handle_keystatus_clearance();
            // 清除等待检测标识，表明此次定时检测及相关处理已完成
            clear_wait = BUTTON_CLOSED;
        }
    }
    //检测正常通过的项，且在生产模式下，自动清除
    else if (top_isopen == BUTTON_CLOSED && terminal_isopen == BUTTON_CLOSED && btn_cover_1ms == BUTTON_CLOSED && clear_wait == BUTTON_CLOSED)  //上下盖按钮都关上
    {
        // 启动定时检测，设置持续检测时间为1分钟（60000毫秒），这里表示开始计时
        btn_cover_1ms = ONE_MINUTE_IN_MS;
        // 设置等待检测标识为已开始，表明进入了定时检测的等待阶段
        clear_wait = 1;
    }
    else if (top_isopen == BUTTON_CLOSED && terminal_isopen == BUTTON_CLOSED && clear_wait == 1)   //上下盖按钮都关上
    {
        if(btn_cover_1ms == BUTTON_CLOSED)
        {
            clear_wait = BUTTON_CLOSED;
            handle_keystatus_clearance();//处理清除事件
        }
    }

}


