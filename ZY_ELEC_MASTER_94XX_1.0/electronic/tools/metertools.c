#include "main.h"

INT32UBIT meter_status;
uint8_t tm_year[4];  // 用于存储 ASCII 码的数组
uint8_t tm_month[2];
uint8_t tm_day[2];
uint8_t tm_hour[2];
uint8_t tm_minute[2];
uint8_t tm_sec[2];


//// 封装时间转换函数
//void convert_time_unit(uint8_t dec_value, uint8_t *result, int min_val, int max_val) {
//    if (dec_value >= min_val && dec_value <= max_val) {
//        char hex_str[3];
//        sprintf(hex_str, "%02X", dec_value);
//        for (int i = 0; i < strlen(hex_str); i++) {
//            result[i] = (uint8_t)hex_str[i];
//        }
//    }
//}

//void transfer_time_2_str(void) {
//    // 处理年份
//    uint8_t year_part1 = 0x20;
//    uint8_t year_part2 = MainData.mytmstruct.tm_year;
//    int combined_year = year_part1 * 100 + year_part2;
//    char hex_year_str[5];
//    sprintf(hex_year_str, "%04X", combined_year);
//    for (uint8_t i = 0; i < strlen(hex_year_str); i++) {
//        tm_year[i] = (uint8_t)hex_year_str[i];
//    }
//    WDT_Clear();

//    // 处理月、日、时、分、秒
//    convert_time_unit(MainData.mytmstruct.tm_mon, tm_month, 1, 12);
//    WDT_Clear();
//    convert_time_unit(MainData.mytmstruct.tm_mday, tm_day, 1, 31);
//    WDT_Clear();
//    convert_time_unit(MainData.mytmstruct.tm_hour, tm_hour, 0, 23);
//    WDT_Clear();
//    convert_time_unit(MainData.mytmstruct.tm_min, tm_minute, 0, 59);
//    WDT_Clear();
//    convert_time_unit(MainData.mytmstruct.tm_sec, tm_sec, 0, 59);
//    WDT_Clear();
//}


/**********************************************************************
**函数原型:	void transfer_time_2_str(void)
**函数作用:	将bcd的时间诗句,转化到字符数组中
**入口参数:	int32_t bm  补码
**出口参数:	int32_t ym  原码
**备    注:	无
************************************************************************/
void transfer_time_2_str(void)
{
    //更新当前时间参数
    rtc_time_transfer();

    //year..................................................................................
    uint8_t dec_year = MainData.mytmstruct.tm_year;
    uint8_t hex_num1 = 0x20; // 16进制数20
    uint8_t hex_num2 = dec_year; // 16进制数24

    char hex_str1[3]; // 存储转换后的字符串20
    char hex_str2[3]; // 存储转换后的字符串24

    sprintf(hex_str1, "%02X", hex_num1); // 将16进制数20转换为字符串
    sprintf(hex_str2, "%02X", hex_num2); // 将16进制数24转换为字符串


    // 将字符串转换为整数
    int num1 = atoi(hex_str1);
    int num2 = atoi(hex_str2);

    // 合并成一个整数
    int combined_num = num1 * 100 + num2;  //2024
    char hex_str[5]; // 存储转换后的十六进制字符串
    sprintf(hex_str, "%04X", combined_num); // 将十进制数转换为四位十六进制字符串  "07E8"

    WDT_Clear();

    for (uint8_t i = 0; i < strlen(hex_str); i++)
    {
        // 将十六进制字符转换为对应的 ASCII 码
        tm_year[i] = (uint8_t)hex_str[i];
    }

    WDT_Clear();


    //month...........................................................................................
    uint8_t dec_month = MainData.mytmstruct.tm_mon;
    char hex_str10[3]; // 存储转换后的字符串14

    sprintf(hex_str10, "%02X", dec_month); // 将16进制数14转换为字符串'14'

    // 将字符串转换为整数
    int8_t num3 = atoi(hex_str10);

    if(num3 >= 1 && num3 <= 12)
    {
        char hex_str20[3];                // 存储转换后的十六进制字符串
        sprintf(hex_str20, "%02X", num3); // 将十进制数转换为四位十六进制字符串  "14"
        WDT_Clear();

        for (int i = 0; i < strlen(hex_str20); i++)
        {
            // 将十六进制字符转换为对应的 ASCII 码  30 45
            tm_month[i] = (uint8_t)hex_str20[i];
        }

    }

    WDT_Clear();

    //uart0_SendBuf(tm_month,2);


    //day..............................................................................
    uint8_t dec_day = MainData.mytmstruct.tm_mday;
    char hex_str30[3]; // 存储转换后的字符串14

    sprintf(hex_str30, "%02X", dec_day); // 将16进制数14转换为字符串'14'

    // 将字符串转换为整数
    int8_t num4 = atoi(hex_str30);

    if(num4 >= 1 && num4 <= 31)
    {
        char hex_str40[3]; // 存储转换后的十六进制字符串
        sprintf(hex_str40, "%02X", num4); // 将十进制数转换为四位十六进制字符串  "14"

        WDT_Clear();

        for (int i = 0; i < strlen(hex_str40); i++)
        {
            // 将十六进制字符转换为对应的 ASCII 码  30 45
            tm_day[i] = (uint8_t)hex_str40[i];
        }

        //uart0_SendBuf(tm_day,2);
        WDT_Clear();

    }

    //hour.......................................................................................
    uint8_t dec_hour = MainData.mytmstruct.tm_hour;
    char hex_str50[3]; // 存储转换后的字符串14

    sprintf(hex_str50, "%02X", dec_hour); // 将16进制数14转换为字符串'14'

    // 将字符串转换为整数
    int8_t num5 = atoi(hex_str50);

    if(num5 >= 0 && num5 <= 23)
    {
        char hex_str60[3]; // 存储转换后的十六进制字符串
        sprintf(hex_str60, "%02X", num5); // 将十进制数转换为四位十六进制字符串  "14"


        WDT_Clear();

        for (int i = 0; i < strlen(hex_str60); i++)
        {
            // 将十六进制字符转换为对应的 ASCII 码  30 45
            tm_hour[i] = (uint8_t)hex_str60[i];
        }

        //uart0_SendBuf(tm_hour,2);
        WDT_Clear();
    }

    //minute..............................................................................
    uint8_t dec_minute = MainData.mytmstruct.tm_min;
    char hex_str70[3]; // 存储转换后的字符串14

    sprintf(hex_str70, "%02X", dec_minute); // 将16进制数14转换为字符串'14'

    // 将字符串转换为整数
    int8_t num6 = atoi(hex_str70);

    if(num6 >= 0 && num6 <= 59)
    {
        char hex_str80[3]; // 存储转换后的十六进制字符串
        sprintf(hex_str80, "%02X", num6); // 将十进制数转换为四位十六进制字符串  "14"


        WDT_Clear();

        for (int i = 0; i < strlen(hex_str80); i++)
        {
            // 将十六进制字符转换为对应的 ASCII 码  30 45
            tm_minute[i] = (uint8_t)hex_str80[i];
        }

        //uart0_SendBuf(tm_minute,2);
        WDT_Clear();
    }

    //sec
    uint8_t dec_sec = MainData.mytmstruct.tm_sec;
    char hex_str90[3]; // 存储转换后的字符串14

    sprintf(hex_str90, "%02X", dec_sec); // 将16进制数14转换为字符串'14'

    // 将字符串转换为整数
    int8_t num7 = atoi(hex_str90);

    if(num7 >= 0 && num7 <= 59)
    {
        char hex_str100[3]; // 存储转换后的十六进制字符串
        sprintf(hex_str100, "%02X", num7); // 将十进制数转换为四位十六进制字符串  "14"

        WDT_Clear();

        for (int i = 0; i < strlen(hex_str100); i++)
        {
            // 将十六进制字符转换为对应的 ASCII 码  30 45
            tm_sec[i] = (uint8_t)hex_str100[i];
        }

        WDT_Clear();
    }


}

uint8_t maxdemand_year[4];
uint8_t maxdemand_month[2];
uint8_t maxdemand_day[2];
uint8_t maxdemand_hour[2];
uint8_t maxdemand_minute[2];
uint8_t maxdemand_sec[2];

//// 封装一个通用的转换函数，将十进制数转换为十六进制字符串并存储到指定数组
//void decimal_to_hex_string(uint8_t decimal, uint8_t *result, size_t result_size) {
//    char hex_str[3];
//    // 将十进制数转换为两位十六进制字符串
//    sprintf(hex_str, "%02X", decimal);
//    // 复制转换后的字符串到结果数组
//    strncpy((char *)result, hex_str, result_size);
//    // 确保字符串以空字符结尾
//    result[result_size - 1] = '\0';
//}

//// 处理年份转换，将年份与固定的 0x20 组合成四位十六进制字符串
//void process_year(uint8_t year, uint8_t *maxdemand_year) {
//    uint8_t hex_num1 = 0x20;
//    uint8_t hex_num2 = year;
//    int combined_num = hex_num1 * 100 + hex_num2;
//    char hex_str[5];
//    // 将组合后的年份转换为四位十六进制字符串
//    sprintf(hex_str, "%04X", combined_num);
//    // 复制转换后的字符串到结果数组
//    strncpy((char *)maxdemand_year, hex_str, 5);
//}

//void max_demand_transfer_time(uint8_t year, uint8_t month, uint8_t day, uint8_t hour, uint8_t minute, uint8_t sec) {
//    // 处理年份
//    process_year(year, maxdemand_year);

//    // 处理月、日、时、分、秒
//    decimal_to_hex_string(month, maxdemand_month, 3);
//    decimal_to_hex_string(day, maxdemand_day, 3);
//    decimal_to_hex_string(hour, maxdemand_hour, 3);
//    decimal_to_hex_string(minute, maxdemand_minute, 3);
//    decimal_to_hex_string(sec, maxdemand_sec, 3);
//}


void max_demand_transfer_time(uint8_t year, uint8_t month, uint8_t day, uint8_t hour, uint8_t minute, uint8_t sec)
{
    //year..............................................................................................
    uint8_t dec_year = year;
    uint8_t hex_num1 = 0x20; // 16进制数20
    uint8_t hex_num2 = dec_year; // 16进制数24

    char hex_str1[3]; // 存储转换后的字符串20
    char hex_str2[3]; // 存储转换后的字符串24

    sprintf(hex_str1, "%02X", hex_num1); // 将16进制数20转换为字符串
    sprintf(hex_str2, "%02X", hex_num2); // 将16进制数24转换为字符串


    // 将字符串转换为整数
    int num1 = atoi(hex_str1);
    int num2 = atoi(hex_str2);

    // 合并成一个整数
    int combined_num = num1 * 100 + num2;  //2024
    char hex_str[5]; // 存储转换后的十六进制字符串
    sprintf(hex_str, "%04X", combined_num); // 将十进制数转换为四位十六进制字符串  "07E8"



    for (uint8_t i = 0; i < strlen(hex_str); i++)
    {
        // 将十六进制字符转换为对应的 ASCII 码
        maxdemand_year[i] = (uint8_t)hex_str[i];
    }


    //month...........................................................................................
    uint8_t dec_month = month;
    char hex_str10[3]; // 存储转换后的字符串14

    sprintf(hex_str10, "%02X", dec_month); // 将16进制数14转换为字符串'14'

    // 将字符串转换为整数
    int8_t num3 = atoi(hex_str10);

    char hex_str20[3]; // 存储转换后的十六进制字符串
    sprintf(hex_str20, "%02X", num3); // 将十进制数转换为四位十六进制字符串  "14"



    for (int i = 0; i < strlen(hex_str20); i++)
    {
        // 将十六进制字符转换为对应的 ASCII 码  30 45
        maxdemand_month[i] = (uint8_t)hex_str20[i];
    }

    //uart0_SendBuf(tm_month,2);


    //day..............................................................................
    uint8_t dec_day = day;
    char hex_str30[3]; // 存储转换后的字符串14

    sprintf(hex_str30, "%02X", dec_day); // 将16进制数14转换为字符串'14'

    // 将字符串转换为整数
    int8_t num4 = atoi(hex_str30);

    char hex_str40[3]; // 存储转换后的十六进制字符串
    sprintf(hex_str40, "%02X", num4); // 将十进制数转换为四位十六进制字符串  "14"



    for (int i = 0; i < strlen(hex_str40); i++)
    {
        // 将十六进制字符转换为对应的 ASCII 码  30 45
        maxdemand_day[i] = (uint8_t)hex_str40[i];
    }

    //uart0_SendBuf(tm_day,2);


    //hour.......................................................................................
    uint8_t dec_hour = hour;
    char hex_str50[3]; // 存储转换后的字符串14

    sprintf(hex_str50, "%02X", dec_hour); // 将16进制数14转换为字符串'14'

    // 将字符串转换为整数
    int8_t num5 = atoi(hex_str50);

    char hex_str60[3]; // 存储转换后的十六进制字符串
    sprintf(hex_str60, "%02X", num5); // 将十进制数转换为四位十六进制字符串  "14"



    for (int i = 0; i < strlen(hex_str60); i++)
    {
        // 将十六进制字符转换为对应的 ASCII 码  30 45
        maxdemand_hour[i] = (uint8_t)hex_str60[i];
    }

    //uart0_SendBuf(tm_hour,2);


    //minute..............................................................................
    uint8_t dec_minute = minute;
    char hex_str70[3]; // 存储转换后的字符串14

    sprintf(hex_str70, "%02X", dec_minute); // 将16进制数14转换为字符串'14'

    // 将字符串转换为整数
    int8_t num6 = atoi(hex_str70);

    char hex_str80[3]; // 存储转换后的十六进制字符串
    sprintf(hex_str80, "%02X", num6); // 将十进制数转换为四位十六进制字符串  "14"



    for (int i = 0; i < strlen(hex_str80); i++)
    {
        // 将十六进制字符转换为对应的 ASCII 码  30 45
        maxdemand_minute[i] = (uint8_t)hex_str80[i];
    }

    //uart0_SendBuf(tm_minute,2);


    //sec
    uint8_t dec_sec = sec;
    char hex_str90[3]; // 存储转换后的字符串14

    sprintf(hex_str90, "%02X", dec_sec); // 将16进制数14转换为字符串'14'

    // 将字符串转换为整数
    int8_t num7 = atoi(hex_str90);

    char hex_str100[3]; // 存储转换后的十六进制字符串
    sprintf(hex_str100, "%02X", num7); // 将十进制数转换为四位十六进制字符串  "14"



    for (int i = 0; i < strlen(hex_str100); i++)
    {
        // 将十六进制字符转换为对应的 ASCII 码  30 45
        maxdemand_sec[i] = (uint8_t)hex_str100[i];
    }
}


/**********************************************************************
**函数原型:	void getPageData(void *data, int pageIndex, PageConfig config, void **newData, int *newDataSize)
**函数作用:	分页获取数据并存储到新数组的通用函数
**入口参数:	data 需要处理的数组， pageIndex 页码，config：分页配置， newData：分页后得到的数据，newDataSize：新数据的长度
**出口参数:	无
**备    注: 页码从0开始
**作    者：Jay
************************************************************************/
void getPageData(void *data, int pageIndex, PageConfig config, void **newData, int *newDataSize, int *totalPage)
{
    int data_size = strlen((char *)data);

    if((data_size <  config.dataSizePerItem))   //长度不满足
    {
        *newDataSize = -1;
        return;
    }

    WDT_Clear();
    int totalItems = data_size / config.dataSizePerItem;
    int totalPages = totalItems / config.dataItemsPerPage;

    if (totalItems % config.dataItemsPerPage != 0)
    {
        totalPages++;
    }

    // 参数合法性检查
    if (pageIndex < 0 || pageIndex >= totalPages)
    {
        //printf("输入的页码超出范围，请重新输入！\n");
        return;
    }

    *totalPage = totalPages;

    int startIndex = pageIndex * config.dataItemsPerPage * config.dataSizePerItem;
    int numItemsInPage = config.dataItemsPerPage;

    if (pageIndex == totalPages - 1)
    {
        // 最后一页，计算实际的数据条数
        numItemsInPage = totalItems % config.dataItemsPerPage;

        if (numItemsInPage == 0)
        {
            numItemsInPage = config.dataItemsPerPage;
        }
    }

    WDT_Clear();
    // 计算当前页数据在新数组中占用的字节数
    *newDataSize = numItemsInPage * config.dataSizePerItem;
    // 为新数组分配内存空间
    *newData = malloc(*newDataSize);

    if (*newData == NULL)
    {
        //printf("内存分配失败！\n");
        return;
    }

    // 根据数据类型进行内存复制（这里假设数据类型为uint8_t，若为其他类型需修改此部分）
    for (int i = 0; i < numItemsInPage; i++)
    {
        WDT_Clear();

        for (int j = 0; j < config.dataSizePerItem; j++)
        {
            if(((uint8_t *)data)[startIndex + i * config.dataSizePerItem + j] != 0x00)
            {
                ((uint8_t *)*newData)[i * config.dataSizePerItem + j] = ((uint8_t *)data)[startIndex + i * config.dataSizePerItem + j];
            }
            else  //出现0x00则退出,认为是最后一个字节
            {
                break;
            }
        }

    }
}

void time_update_storage()
{
    if(time_update_storage_1ms == 0)
    {
        DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_TIME); //写入epprom
        time_update_storage_1ms = 3600000;
    }
}

/**
 * 为8位数据添加偶校验位（校验位在最高位）
 * @param data 原始8位数据（校验位将覆盖最高位）
 * @return 带校验位的数据（最高位为校验位，低7位为原始数据）
 */
uint8_t add_even_parity(uint8_t data)
{
    // 提取低7位数据
    uint8_t low7 = data & 0x7F;
    
    // 计算低7位中1的个数（模2）
    uint8_t temp = low7;
    temp ^= temp >> 4;  // 将高4位与低4位异或
    temp ^= temp >> 2;  // 将结果的高2位与低2位异或
    temp ^= temp >> 1;  // 将结果的第1位与第0位异或
    
    // 获取奇偶位（1表示奇数个1，0表示偶数个1）
    uint8_t parity_bit = temp & 1;
    
    // 将校验位放置在最高位，与低7位组合
    return (parity_bit << 7) | low7;
}

// 去掉传入数据的最高bit位, 返回出去
uint8_t trans_data_bit8(uint8_t data)
{
	return data & 0x7F;
}

/**
 * @brief 将十六进制数转换为BCD码
 * @param hex 输入的十六进制数（最大支持16位，即0~65535）
 * @return 对应的BCD码（返回值为0xFFFFFFFF表示输入超出范围）
 */
uint32_t hex_to_bcd(uint16_t hex) {
    uint32_t bcd = 0;
    uint8_t shift = 0;
    
    // 检查输入范围（超过65535无法用4位BCD表示）
    if (hex > 65535) {
        return 0xFFFFFFFF; // 错误标识
    }
    
    // 逐位提取十进制数字并转换为BCD
    while (hex > 0) {
        // 取当前十进制的个位数字，存入BCD的对应位
        bcd |= (hex % 10) << shift;
        // 移除已处理的个位，继续处理更高位
        hex /= 10;
        // 移位到下一个BCD位（每4位表示一个十进制数字）
        shift += 4;
    }
    
    return bcd;
}

/**
 * @brief 将BCD码转换为十六进制数（数值）
 * @param bcd 输入的BCD码（每4位代表一个十进制数字）
 * @return 对应的十六进制数值（返回值为0xFFFFFFFF表示输入无效或超出范围）
 */
uint32_t bbb(uint32_t bcd) {
    uint32_t value = 0;
    uint32_t multiplier = 1;

    // 逐个nibble解析，每4位一个BCD十进制数
    while (bcd > 0) {
        uint8_t digit = (uint8_t)(bcd & 0xF);

        // 非法BCD位（只能为0~9）
        if (digit > 9) {
            return 0xFFFFFFFF;
        }

        value += (uint32_t)digit * multiplier;

        // 超过16位无符号范围（与hex_to_bcd的输入上限保持一致）
        if (value > 65535) {
            return 0xFFFFFFFF;
        }

        multiplier *= 10;
        bcd >>= 4;
    }

    return value;
}