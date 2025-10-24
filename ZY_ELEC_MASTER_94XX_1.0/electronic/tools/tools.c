#include "main.h"

// 时间字符串
uint8_t tm_year[4];  // 用于存储 ASCII 码的数组
uint8_t tm_month[2];
uint8_t tm_day[2];
uint8_t tm_hour[2];
uint8_t tm_minute[2];
uint8_t tm_sec[2];

uint8_t sts_token[21];	// 最新的token

float_t charge_credit; // 最新的 kwh信用充值数量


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


//计算数组中非零元素个数
uint8_t countNonZeroElements(uint8_t arr[], uint16_t size, uint8_t stopValue)
{
    int nonZeroCount = 0;

    for (int i = 0; i < size; i++)
    {
        if (arr[i] == stopValue)
        {
            break; // 遇到停止值时停止循环
        }

        if (arr[i] != stopValue)
        {
            nonZeroCount++;
        }
    }

    return nonZeroCount;
}




//计算数组中非零元素个数
uint16_t countNonZeroElements1(uint8_t arr[], uint16_t size, uint8_t stopValue)
{
    int nonZeroCount = 0;

    for (int i = 0; i < size; i++)
    {
        if (arr[i] == stopValue)
        {
            break; // 遇到停止值时停止循环
        }

        if (arr[i] != stopValue)
        {
            nonZeroCount++;
        }
    }

    return nonZeroCount;
}


/**********************************************************************
**函数原型:	uint64_t  hextobcd(uint32_t num)
**函数作用:	hex转 bcd码
**入口参数:	uint32_t num
**出口参数:	uint64_t NUM.ulul
**备    注: hex转bcd码
************************************************************************/
uint64_t hextobcd(uint32_t num)
{
//	INT64UBIT NUM;
//	NUM.bytes.uc[0] = num % 10;
//	NUM.bytes.uc[1] = num % 100 / 10;
//	NUM.bytes.uc[2] = num % 1000 / 100;
//	NUM.bytes.uc[3] = num % 10000 / 1000;
//	NUM.bytes.uc[4] = num % 100000 / 10000;
//	NUM.bytes.uc[5] = num % 1000000 / 100000;
//	NUM.bytes.uc[6] = num % 10000000 / 1000000;
//	NUM.bytes.uc[7] = num % 100000000 / 10000000;

    unsigned int bcd = 0;
    unsigned int factor = 1;

    while (num > 0)
    {
        unsigned int digit = num % 10;
        bcd += digit * factor;
        factor *= 16;
        num /= 10;
    }

    return bcd;

}






/*=========================================================================================\n
* @function_name: gCuc_BCD2HEXMap
* @function_file: Api.c
* @描述: BCD2HEX表
*
* @参数:
* @返回:
* @作者:   lwb (2012-02-29)
* @备注:
*-------------------------------------------------------------------------------------------
* @修改人:
* @修改内容:
===========================================================================================*/
const uint8_t   gCuc_BCD2HEXMap[] =
{
    // 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, //0
    0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, //1
    0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, //2
    0x1E, 0x1F, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, //3
    0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0x30, 0x31, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, //4
    0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3A, 0x3B, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, //5
    0x3C, 0x3D, 0x3E, 0x3F, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, //6
    0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x4F, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, //7
    0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, //8
    0x5A, 0x5B, 0x5C, 0x5D, 0x5E, 0x5F, 0x60, 0x61, 0x62, 0x63, //0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, //9
};


uint8_t ByteBCD2HEX(int ucBCD)
{
    if(ucBCD > 0x99)
    {
        return 0xAA;
    }

    return gCuc_BCD2HEXMap[ucBCD];
}




/**********************************************************************
**函数原型:	void FCpyTMem1(char *des, const char *src, uint8_t len)
**函数作用:	将字符串src  数据转移到  字符串 des
**入口参数:
					char *des,
					const char *src,
					uint8_t len
**出口参数:	无
**备    注:
************************************************************************/
void FCpyTMem1(char *des, const char *src, uint8_t len)
{
    while (len--)
    {
        *(des++) = *(src++);
    }
}
/**********************************************************************
**函数原型:	void FCpyTMem1(char *des, const char *src, uint8_t len)
**函数作用:	将8位数组src  数据转移到  8位数组 des
**入口参数:
					uint8_t *des,
					uint8_t *src,
					uint8_t len
**出口参数:	无
**备    注:
************************************************************************/
void FCpyTMem(uint8_t *des, const uint8_t *src, uint8_t len)
{
    while (len--)
    {
        *(des++) = *(src++);
    }
}

//float转化成 字符串
char *float2str(float val, int precision, char *buf)
{
    char *cur, *end;

    sprintf(buf, "%.6f", val);

    if (precision < 6)
    {
        cur = buf + strlen(buf) - 1;
        end = cur - 6 + precision;

        while ((cur > end) && (*cur == '0'))
        {
            *cur = '\0';
            cur--;
        }
    }

    return buf;
}



/**********************************************************************
**函数原型:	int32_t bm_to_ym(int32_t bm)
**函数作用:	补码转原码（绝对值）
**入口参数:	int32_t bm  补码
**出口参数:	int32_t ym  原码
**备    注:	无
************************************************************************/
int32_t bm_to_ym(int32_t bm) // 补码转原码
{
    int32_t ym, res;
    res = (bm & 0x80000000);

    if (res) // 负数
    {
        ym = ~bm; // 符号位不变去绝对值计算
        ym += 1;

    }
    else // 正数
    {
        ym = bm;
    }

    return ym;
}



/**********************************************************************
**函数原型:	void transfer_time_2_str(void)
**函数作用:	将bcd的时间诗句,转化到字符数组中
**入口参数:	int32_t bm  补码
**出口参数:	int32_t ym  原码
**备    注:	无
************************************************************************/
void transfer_time_2_str(void)
{

    //year..............................................................................................
    uint8_t dec_year = MainData.mytmstruct.tm_year;
    uint8_t hex_num1 = 0x20; // 16进制数20
    uint8_t hex_num2 = dec_year; // 16进制数24

    char hex_str1[3]; // 存储转换后的字符串20
    char hex_str2[3]; // 存储转换后的字符串24

    sprintf(hex_str1, "%02X", hex_num1); // 将16进制数20转换为字符串
    sprintf(hex_str2, "%02X", hex_num2); // 将16进制数24转换为字符串

    WDT_Clear();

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
        tm_year[i] = (uint8_t)hex_str[i];
    }

    WDT_Clear();

    //month...........................................................................................
    uint8_t dec_month = MainData.mytmstruct.tm_mon;
    char hex_str10[3]; // 存储转换后的字符串14

    sprintf(hex_str10, "%02X", dec_month); // 将16进制数14转换为字符串'14'

    // 将字符串转换为整数
    int8_t num3 = atoi(hex_str10);

    char hex_str20[3]; // 存储转换后的十六进制字符串
    sprintf(hex_str20, "%02X", num3); // 将十进制数转换为四位十六进制字符串  "14"


    WDT_Clear();

    for (int i = 0; i < strlen(hex_str20); i++)
    {
        // 将十六进制字符转换为对应的 ASCII 码  30 45
        tm_month[i] = (uint8_t)hex_str20[i];
    }

    //uart0_SendBuf(tm_month,2);

    WDT_Clear();

    //day..............................................................................
    uint8_t dec_day = MainData.mytmstruct.tm_mday;
    char hex_str30[3]; // 存储转换后的字符串14

    sprintf(hex_str30, "%02X", dec_day); // 将16进制数14转换为字符串'14'

    // 将字符串转换为整数
    int8_t num4 = atoi(hex_str30);

    char hex_str40[3]; // 存储转换后的十六进制字符串
    sprintf(hex_str40, "%02X", num4); // 将十进制数转换为四位十六进制字符串  "14"

    WDT_Clear();

    for (int i = 0; i < strlen(hex_str40); i++)
    {
        // 将十六进制字符转换为对应的 ASCII 码  30 45
        tm_day[i] = (uint8_t)hex_str40[i];
    }

    WDT_Clear();

    //hour.......................................................................................
    uint8_t dec_hour = MainData.mytmstruct.tm_hour;
    char hex_str50[3]; // 存储转换后的字符串14

    sprintf(hex_str50, "%02X", dec_hour); // 将16进制数14转换为字符串'14'

    // 将字符串转换为整数
    int8_t num5 = atoi(hex_str50);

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
    //minute..............................................................................
    uint8_t dec_minute = MainData.mytmstruct.tm_min;
    char hex_str70[3]; // 存储转换后的字符串14

    sprintf(hex_str70, "%02X", dec_minute); // 将16进制数14转换为字符串'14'

    // 将字符串转换为整数
    int8_t num6 = atoi(hex_str70);

    char hex_str80[3]; // 存储转换后的十六进制字符串
    sprintf(hex_str80, "%02X", num6); // 将十进制数转换为四位十六进制字符串  "14"


    WDT_Clear();

    for (int i = 0; i < strlen(hex_str80); i++)
    {
        // 将十六进制字符转换为对应的 ASCII 码  30 45
        tm_minute[i] = (uint8_t)hex_str80[i];
    }

    //uart0_SendBuf(tm_minute,2);


    //sec
    uint8_t dec_sec = MainData.mytmstruct.tm_sec;
    char hex_str90[3]; // 存储转换后的字符串14

    sprintf(hex_str90, "%02X", dec_sec); // 将16进制数14转换为字符串'14'

    // 将字符串转换为整数
    int8_t num7 = atoi(hex_str90);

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


uint8_t maxdemand_year[4];
uint8_t maxdemand_month[2];
uint8_t maxdemand_day[2];
uint8_t maxdemand_hour[2];
uint8_t maxdemand_minute[2];
uint8_t maxdemand_sec[2];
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
**函数原型:	int float_equals(float a, float b, float epsilon)
**函数作用:	浮点数相等判断
**入口参数:	float a: 判断数 a
						float b: 判断数 b
						float epsilon： 绝对值判断阈值
**出口参数:	1 : 相等  0： 不相等
**备    注:	无
************************************************************************/
int float_equals(float a, float b, float epsilon)
{
    return fabs(a - b) < epsilon;  // fabs 返回浮点数绝对值
}


/**********************************************************************
**函数原型:	bool isWithin10Percent(double value, double reference)
**函数作用:	判断检查值是否在参考值百分之10误差内
**入口参数:	value：需要检查的值
			reference：参考值（基准值）
**出口参数:	1 : 相等  0： 不相等
**备    注:	无
************************************************************************/
bool isWithPercent(double value, double reference)
{
    // 计算允许的误差范围（10%）
    double tolerance = fabs(reference * 0.1);

    // 判断value是否在reference的±10%范围内
    return (fabs(value - reference) <= tolerance);
}

/*****************************************

参数: uint8_t size, 分配空间的大小
return
			0 成功
			-1 失败
******************************************/
uint8_t * heap_buffer = NULL; // 在堆中分配数据空间的地址
uint8_t  malloc_heap_data(uint8_t buffer_size)
{
    // 动态分配内存
    heap_buffer = (uint8_t *)malloc(buffer_size * sizeof(uint8_t));

    if (heap_buffer == NULL)
    {
        // 处理内存分配失败的情况
//				log_print(LL_ALL,"heap init fail");
        return 1;
    }

//		log_print(LL_ALL,"heap init suc");
    return 0;
}


void free_heap_data(void)
{
    // 程序结束前释放内存
    free(heap_buffer);
    heap_buffer = NULL;

//		log_print(LL_ALL,"heap release data");
}


// 将float转化成字节数组
void floatToBytes(float value, uint8_t *bytes)
{
    memcpy(bytes, &value, sizeof(float));
}

// 转化hex数组变成char数组
void hex_to_string(const unsigned char *hex_array, size_t hex_array_size, char *str)
{
    // 将十六进制数组转换为字符串
    for (size_t i = 0; i < hex_array_size; ++i)
    {
        str[i] = (char)hex_array[i];
    }

    // 添加空终止符
    str[hex_array_size] = '\0';
}

// 移除数组中指定位置的数据,后面的数据往前移
void removeElementInArray(uint8_t arr[], int size, int index)
{
    // 检查index是否有效
    if (index < 0 || index >= size)
    {
//        log_print(LL_ALL,"Invalid index\n");
        return;
    }

    // 从index位置开始，将后面的元素向前移动
    for (int i = index; i < size - 1; i++)
    {
        arr[i] = arr[i + 1];
    }

    // 最后一个元素可以忽略，因为它已经移到前面去了，数组的有效长度减少1
}








