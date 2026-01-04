#include "main.h"

INT32UBIT meter_status;  // 电表状态标记
INT32UBIT alarm_status;  // 告警标记
INT32UBIT abuse_status;  // 篡改标记



uint8_t tm_year[4];  // 用于存储 ASCII 码的数组
uint8_t tm_month[2];
uint8_t tm_day[2];
uint8_t tm_hour[2];
uint8_t tm_minute[2];
uint8_t tm_sec[2];




// 将带符号浮点数转化成补码
uint32_t trans_float_2_bm(float_t  float_data) 
{ 
    // 直接输出补码的十六进制表示
	int32_t result = (int32_t)float_data;
        
    return (uint32_t)result;
}

/**********************************************************************
**函数原型:	float_t em_error_compute(float_t value_n,float_t value)
**函数作用:	计算误差值
**入口参数:	float_t value_n  额定值
						float_t value    有效值
**出口参数:	float_t E        误差值
**备    注:
************************************************************************/
float_t em_error_compute(float_t value_n, float_t value)
{
    float_t E = 0;
    E = (value - value_n) / value_n;
    return E;
}

/**********************************************************************
**函数原型:	float_t em_ratioerror_compute(float_t E, float_t em_check)
**函数作用:	计算校正寄存器值
**入口参数:	float_t E           误差值
						float_t em_check    历史校正寄存器补码
**出口参数:	float_t S           校正寄存器补码
**备    注:
************************************************************************/
float_t em_ratioerror_compute(float_t E, float_t em_check) // 计算比差值
{
    float_t S = 0;
    S = (2147483648 * ((1 / (1 + E)) - 1)) + (em_check * (1 / (1 + E)));
    return S;
}

// 将字符串转换为整数
int string_to_int(const char* str)
{
    char temp_str[100];
    strcpy(temp_str, str);

    // 移除所有点号
    for (int i = 0, j = 0; temp_str[i] != '\0'; i++)
    {
        if (temp_str[i] != '.')
        {
            temp_str[j++] = temp_str[i];
        }
    }

    temp_str[strlen(temp_str)] = '\0';
    // 将字符串转换为整数
    return atoi(temp_str);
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
    if (ucBCD > 0x99)
    {
        return 0xAA;
    }

    return gCuc_BCD2HEXMap[ucBCD];
}



// 检查字节第n位是否为1（从0开始计数）
int check_bit(unsigned char byte, int n)
{
    return (byte >> n) & 1;
}


/**
 * @brief 将十进制整数转换为BCD编码
 * @param num 要转换的十进制整数（有效范围0-9999）
 * @return 对应的BCD编码（32位存储，实际使用低16位）
 *
 * 示例：
 * 输入：123   → 输出：0x010203（实际存储0x0123）
 * 输入：9876  → 输出：0x9876
 * 输入：42    → 输出：0x42
 */
uint32_t hex_to_bcd(unsigned int num)
{
    uint32_t bcd = 0;
    int shift = 0;

    /* 特殊处理0值 */
    if (num == 0)
    {
        return 0x0;
    }

    /* 支持最多4位数的转换 */
    while (num > 0 && shift < 8)   // 每个BCD码占4位，8*4=32位
    {
        bcd |= (num % 10) << (shift * 4); // 取个位数存入BCD码
        num /= 10;      // 移除已处理的个位
        shift++;        // 移位计数器+1
    }

    return bcd;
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
**函数原型:	uint32_t bm_to_ym(uint32_t bm)
**函数作用:	补码转原码（绝对值）
**入口参数:	int32_t bm  补码
**出口参数:	int32_t ym  原码
**备    注:	无
************************************************************************/
uint32_t bm_to_ym(uint32_t bm) // 补码转原码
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



/*=========================================================================================\n
* @function_name: CrcTab
* @function_file: Api.c
* @描述: X16+X12+X5+1 余式表
*
* @参数:
* @返回:
* @作者:   lwb (2012-02-29)
* @备注:
*-------------------------------------------------------------------------------------------
* @修改人:
* @修改内容:
===========================================================================================*/

const uint16_t CrcTab[256] = // X16+X12+X5+1 余式表
{
    0x0000, 0x1021, 0x2042, 0x3063, 0x4084, 0x50a5, 0x60c6, 0x70e7,
    0x8108, 0x9129, 0xa14a, 0xb16b, 0xc18c, 0xd1ad, 0xe1ce, 0xf1ef,
    0x1231, 0x0210, 0x3273, 0x2252, 0x52b5, 0x4294, 0x72f7, 0x62d6,
    0x9339, 0x8318, 0xb37b, 0xa35a, 0xd3bd, 0xc39c, 0xf3ff, 0xe3de,
    0x2462, 0x3443, 0x0420, 0x1401, 0x64e6, 0x74c7, 0x44a4, 0x5485,
    0xa56a, 0xb54b, 0x8528, 0x9509, 0xe5ee, 0xf5cf, 0xc5ac, 0xd58d,
    0x3653, 0x2672, 0x1611, 0x0630, 0x76d7, 0x66f6, 0x5695, 0x46b4,
    0xb75b, 0xa77a, 0x9719, 0x8738, 0xf7df, 0xe7fe, 0xd79d, 0xc7bc,
    0x48c4, 0x58e5, 0x6886, 0x78a7, 0x0840, 0x1861, 0x2802, 0x3823,
    0xc9cc, 0xd9ed, 0xe98e, 0xf9af, 0x8948, 0x9969, 0xa90a, 0xb92b,
    0x5af5, 0x4ad4, 0x7ab7, 0x6a96, 0x1a71, 0x0a50, 0x3a33, 0x2a12,
    0xdbfd, 0xcbdc, 0xfbbf, 0xeb9e, 0x9b79, 0x8b58, 0xbb3b, 0xab1a,
    0x6ca6, 0x7c87, 0x4ce4, 0x5cc5, 0x2c22, 0x3c03, 0x0c60, 0x1c41,
    0xedae, 0xfd8f, 0xcdec, 0xddcd, 0xad2a, 0xbd0b, 0x8d68, 0x9d49,
    0x7e97, 0x6eb6, 0x5ed5, 0x4ef4, 0x3e13, 0x2e32, 0x1e51, 0x0e70,
    0xff9f, 0xefbe, 0xdfdd, 0xcffc, 0xbf1b, 0xaf3a, 0x9f59, 0x8f78,
    0x9188, 0x81a9, 0xb1ca, 0xa1eb, 0xd10c, 0xc12d, 0xf14e, 0xe16f,
    0x1080, 0x00a1, 0x30c2, 0x20e3, 0x5004, 0x4025, 0x7046, 0x6067,
    0x83b9, 0x9398, 0xa3fb, 0xb3da, 0xc33d, 0xd31c, 0xe37f, 0xf35e,
    0x02b1, 0x1290, 0x22f3, 0x32d2, 0x4235, 0x5214, 0x6277, 0x7256,
    0xb5ea, 0xa5cb, 0x95a8, 0x8589, 0xf56e, 0xe54f, 0xd52c, 0xc50d,
    0x34e2, 0x24c3, 0x14a0, 0x0481, 0x7466, 0x6447, 0x5424, 0x4405,
    0xa7db, 0xb7fa, 0x8799, 0x97b8, 0xe75f, 0xf77e, 0xc71d, 0xd73c,
    0x26d3, 0x36f2, 0x0691, 0x16b0, 0x6657, 0x7676, 0x4615, 0x5634,
    0xd94c, 0xc96d, 0xf90e, 0xe92f, 0x99c8, 0x89e9, 0xb98a, 0xa9ab,
    0x5844, 0x4865, 0x7806, 0x6827, 0x18c0, 0x08e1, 0x3882, 0x28a3,
    0xcb7d, 0xdb5c, 0xeb3f, 0xfb1e, 0x8bf9, 0x9bd8, 0xabbb, 0xbb9a,
    0x4a75, 0x5a54, 0x6a37, 0x7a16, 0x0af1, 0x1ad0, 0x2ab3, 0x3a92,
    0xfd2e, 0xed0f, 0xdd6c, 0xcd4d, 0xbdaa, 0xad8b, 0x9de8, 0x8dc9,
    0x7c26, 0x6c07, 0x5c64, 0x4c45, 0x3ca2, 0x2c83, 0x1ce0, 0x0cc1,
    0xef1f, 0xff3e, 0xcf5d, 0xdf7c, 0xaf9b, 0xbfba, 0x8fd9, 0x9ff8,
    0x6e17, 0x7e36, 0x4e55, 0x5e74, 0x2e93, 0x3eb2, 0x0ed1, 0x1ef0
};

/*=========================================================================================\n
* @function_name: do_CRC
* @function_file: Api.c
* @描述: 做CRC校验
*
*
* @参数:
* @param:data  数据地址
* @param:len  数据长度
*
* @返回:
* @return: uint16 CRC校验值
* @作者:   lwb (2012-02-29)
* @备注:
*-------------------------------------------------------------------------------------------
* @修改人:
* @修改内容:
===========================================================================================*/
uint16_t do_CRC(uint8_t *str, uint8_t len)
{
    /*  Word16 CrcCode;
        CrcCode.word=0;
        while(len--)
        {
            CrcCode.word = (CrcCode.word >> 8) ^ CrcTab[(CrcCode.word ^(*(str++))) & 0xff];
        }
        return CrcCode.word;
    */
    uint8_t ucData;
    uint16_t crc;

    crc = 0x5555;

    for( ; len > 0; len--)
    {
        ucData = (uint8_t) (crc / 0x100);    //暂存crc高8位
        crc <<= 8;
        crc ^= CrcTab[ucData ^ (*str)];     //高字节和当前数据XOR再查表
        str++;
    }

    return crc;
}

// 判断float是否为0
bool isZero(float num)
{
    const float epsilon = 1e-6f; // 根据需求调整阈值
    return fabsf(num) < epsilon;
}





/*****************************************

参数: uint8_t size, 分配空间的大小
return
			0 成功
			-1 失败
******************************************/
uint8_t  malloc_heap_data( uint8_t *  heap_buffer, uint8_t buffer_size)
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


void free_heap_data(uint8_t *  heap_buffer)
{
    // 程序结束前释放内存
    free(heap_buffer);
    heap_buffer = NULL;

//		log_print(LL_ALL,"heap release data");
}



// OTA升级
void ota_enter(uint8_t data)
{

    static uint8_t ota_proc = OTA_WAIT;
    static uint8_t tmp_ota_buf[6] = {0};
    static uint8_t rece_len = 0;

    switch(ota_proc)
    {
        case OTA_WAIT:
            if(data == OTA_START)
            {
                ota_proc = OTA_RECE;
                memset(tmp_ota_buf, 0, 6);
                rece_len = 0;
                tmp_ota_buf[rece_len] = data;
                rece_len  += 1;
            }

            break;

        case OTA_RECE:

            tmp_ota_buf[rece_len] = data;
            rece_len  += 1;

            if( rece_len >= 6)
            {
                if(data == OTA_END )
                {
                    uint8_t right_daraArr[6] = OTA_START_DATA;

                    if( memcmp(tmp_ota_buf, right_daraArr, 6) == 0  )
                    {
                        gui_system_Event |= FLAG_ET_IAP_JUMP ;
                    }
                }
                else
                {
                    ota_proc = OTA_WAIT;
                    memset(tmp_ota_buf, 0, 6);
                    rece_len = 0;

                }
            }
            break;
    }

}

/**********************************************************************
**函数原型:	uint16_t Alog_CalcChksum(uint8_t *pucBuff, uint16_t usLen)
**函数作用:	计量芯片V9203计算校验和
**入口参数:	uint8_t *pucBuff 需要校验数据的指针
			uint16_t usLen 需要校验数据的长度
**出口参数:	校验和
**备    注:
************************************************************************/
uint16_t Alog_CalcChksum(uint8_t *pucBuff, uint16_t usLen)
{
    uint16_t usChksum;
    
    usChksum = 0;
    while(usLen--)
    {
        usChksum += *pucBuff;
        pucBuff += 1;
    }
    usChksum = (usChksum >> 8) + (usChksum & 0xFF);
    
    return (~usChksum);
}

/**********************************************************************
**函数原型:	int32_t Compare_Freqmax(uint32_t Freq1, uint32_t Freq2, uint32_t Freq3)
**函数作用:	比较最大值
**入口参数:	int32_t TempA	A相
			int32_t TempB	B相
			int32_t TempC	C相
**出口参数:	比较出的最大值
**备    注:
************************************************************************/
int32_t Compare_Max(int32_t TempA, int32_t TempB, int32_t TempC)
{
	int32_t temp;
	temp = (TempA > TempB) ? TempA : TempB;
	return ((temp > TempC) ? temp : TempC);
}

/**********************************************************************
**函数原型:	iuint32_t DLMS_Convert_data(uint32_t value)
**函数作用:	DLMS协议数据转换
**入口参数:	uint32_t value		要转换的数据
**出口参数:	转换好的数据
**备    注:
************************************************************************/
uint32_t DLMS_Convert_data(uint32_t value)
{
	uint32_t convert = 0;
	// 例如 1B 01 03 AB 转换为 AB 03 01 1B
	convert = ( (value & 0x000000FF) << 24 ) |  // 最低字节移到最高位		AB000000
			  ( (value & 0x0000FF00) << 8  ) |  // 次低字节移到次高位		30000
			  ( (value & 0x00FF0000) >> 8  ) |  // 次高字节移到次低位		100
			  ( (value & 0xFF000000) >> 24 );	// 最高字节移到最低位		1B
	
	return convert;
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



///**********************************************************************
//**函数原型:	void timestampToDateTime(uint32_t timestamp, DateTime *dt) 
//**函数作用:	时间戳转换
//**入口参数:	
//**出口参数:	
//**备    注:
//************************************************************************/
//// 判断是否为闰年
//static uint8_t isLeapYear(uint16_t year) {
//    if (year % 4 != 0) return 0;
//    if (year % 100 != 0) return 1;
//    if (year % 400 == 0) return 1;
//    return 0;
//}

//// 获取某年某月的天数
//static uint8_t getDaysInMonth(uint16_t year, uint8_t month) {
//    switch (month) {
//        case 1: return 31;
//        case 2: return isLeapYear(year) ? 29 : 28;
//        case 3: return 31;
//        case 4: return 30;
//        case 5: return 31;
//        case 6: return 30;
//        case 7: return 31;
//        case 8: return 31;
//        case 9: return 30;
//        case 10: return 31;
//        case 11: return 30;
//        case 12: return 31;
//        default: return 0;
//    }
//}

//// 将Unix时间戳转换为日期时间
//void timestampToDateTime(uint32_t timestamp, DateTime *dt) 
//{
//    // 计算总秒数对应的天数和剩余秒数
//    uint32_t totalSeconds = timestamp;
//    uint32_t days = totalSeconds / 86400;  // 86400秒 = 1天
//    uint32_t seconds = totalSeconds % 86400;
//    
//    // 计算时分秒
//    dt->hour = seconds / 3600;
//    seconds %= 3600;
//    dt->minute = seconds / 60;
//    dt->second = seconds % 60;
//    
//    // 计算年月日 (从1970年1月1日开始)
//    dt->year = 1970;
//    dt->month = 1;
//    dt->day = 1;
//    
//    // 计算年份
//    while (1) {
//        uint16_t yearDays = isLeapYear(dt->year) ? 366 : 365;
//        if (days < yearDays) {
//            break;
//        }
//        days -= yearDays;
//        dt->year++;
//    }
//    
//    // 计算月份和日期
//    while (1) {
//        uint8_t monthDays = getDaysInMonth(dt->year, dt->month);
//        if (days < monthDays) {
//            break;
//        }
//        days -= monthDays;
//        dt->month++;
//    }
//    
//    // 计算日期 (加1是因为days从0开始)
//    dt->day += days;
//}

/**********************************************************************
**函数原型: void float_transform_unround(float value, char* buff)
**函数作用:	不四舍五入的保留一位小数,截断处理
**入口参数:	float value		要四舍五入的值
			char* buff 		输出缓冲区
**出口参数:	
**备    注:
************************************************************************/
void float_transform_unround(float value, char* buff)
{
	// 截断处理：保留1位小数（不四舍五入）
    // 原理：放大10倍后取整数部分（自动截断），再缩小10倍
	float change;
	if (MainData.em_special.screen_mode == 1)
	{
		change = 10;
	}
	else if (MainData.em_special.screen_mode == 2)
	{
		change = 100;
	}
	else if (MainData.em_special.screen_mode  == 3)
	{
		change = 1000;
	}
	else 
	{
		change = 10000;
	}
	float transform = (float)((int)(value * change)) / change;
	
	//  根据配置设置显示小数位数
	screen_transform();
	sprintf(buff, screen_point_cnt, transform);
}
/**********************************************************************
**函数原型: void byte_to_hex(unsigned char byte, char *hex)
**函数作用:	将一个字节的数据拆成两个ASCII码
**入口参数:	unsigned char byte	要转换的字节
			char *hex			存放的地址
**出口参数:	
**备    注: 用于STS接收Token	例如接收到0x30 转换为 3 和 0的ASCII码
************************************************************************/
void byte_to_hex(unsigned char byte, char *hex)
{
    hex[0] = (byte >> 4) < 10 ? (byte >> 4) + '0' : (byte >> 4) + 'A' - 10;
    hex[1] = (byte & 0x0F) < 10 ? (byte & 0x0F) + '0' : (byte & 0x0F) + 'A' - 10;
}
/**********************************************************************
**函数原型: void array_to_hexstr(const unsigned char *arr, int len, char *str)
**函数作用:	将接收到的数据转换为token
**入口参数:	const unsigned char *arr	要转换的数据地址
			int len						转换个数
**出口参数:	char *str					存放地址
**备    注: 用于STS接收Token	例如接收到0x30 转换为 3 和 0的ASCII码
************************************************************************/
void array_to_hexstr(const unsigned char *arr, int len, char *str)
{
    for(int i = 0; i < len; i++)
    {
        byte_to_hex(arr[i], str + i * 2);
    }

}
// 判断数组中, tm_hour不为0 的数组个数
int countNonZeroHour(gxDayProfileAction arr[], int arrLen)
{
    int count = 0;  // 初始化计数器
    // 遍历数组所有元素
    for (int i = 0; i < arrLen; i++) {
        // 判断当前元素的tm_hour是否不等于0
        if (arr[i].startTime.value.tm_hour != 0) {
            count++;  // 满足条件则计数器+1
        }
    }
    return count;  // 返回最终统计结果
}

// 自定义比较函数：按tm_hour从小到大排序
// 参数a/b是qsort传入的数组元素指针，需强制转换为目标结构体指针
int compareByHour(const void *a, const void *b) 
{
    // 转换指针类型，获取tm_hour值
    int hourA = ((gxDayProfileAction*)a)->startTime.value.tm_hour;
    int hourB = ((gxDayProfileAction*)b)->startTime.value.tm_hour;
    
    // 升序排序规则：
    // 返回<0：a排在b前；返回0：顺序不变；返回>0：b排在a前
    return (hourA - hourB);
}







///*******************测试*******************/
///**
// * @brief RTC时间循环自增函数（每次+10分钟，+8时区，BCD码格式）
// * @param init_year：初始时间-年（十进制，如2024）
// * @param init_month：初始时间-月（十进制，1~12）
// * @param init_date：初始时间-日（十进制，1~31）
// * @param init_utc_hour：初始时间-UTC小时（十进制，0~23）
// * @param init_minute：初始时间-分（十进制，0~59）
// * @param init_second：初始时间-秒（十进制，0~59）
// * @param loop_count：循环次数（需自增的10分钟周期数）
// */
//void RTC_Time_Increment_10min(	uint32_t init_year,
//								uint32_t init_month,
//								uint32_t init_date,
//								uint32_t init_utc_hour,
//								uint32_t init_minute,
//								uint32_t init_second,
//								uint32_t loop_count) 
//{
//    // 1. 初始化当前时间（十进制，非BCD，基于UTC时区）
//    uint32_t curr_year    = init_year;
//    uint32_t curr_month   = init_month;
//    uint32_t curr_date    = init_date;
//    uint32_t curr_utc_h   = init_utc_hour;
//    uint32_t curr_min     = init_minute;
//    uint32_t curr_sec     = init_second;

//    // 2. 循环自增（每次+10分钟）
//    for (uint32_t i = 0; i < loop_count; i++) 
//	{
//        /************************** 第一步：累加10分钟并处理时间进位 **************************/
//        // ① 累加10分钟
//        curr_min += 10;

//        // ② 处理“分→时”进位（分钟≥60则进1小时，分钟取余）
//        if (curr_min >= 60) {
//            curr_min -= 60;  // 分钟归零（如65→5）
//            curr_utc_h += 1; // 小时+1
//        }

//        // ③ 处理“时→日”进位（UTC小时≥24则进1天，小时取余）
//        if (curr_utc_h >= 24) {
//            curr_utc_h -= 24; // 小时归零（如25→1）
//            curr_date += 1;   // 日期+1
//        }

//        // ④ 处理“日→月”进位（需先判断当月最大天数）
//        // 辅助：获取当月最大天数（考虑闰年2月）
//        uint32_t max_day = 31; // 默认大月（1/3/5/7/8/10/12）
//        if (curr_month == 4 || curr_month == 6 || curr_month == 9 || curr_month == 11) {
//            max_day = 30; // 小月（4/6/9/11）
//        } else if (curr_month == 2) {
//            // 闰年判断：能被4整除且不能被100整除，或能被400整除
//            if ((curr_year % 4 == 0 && curr_year % 100 != 0) || (curr_year % 400 == 0)) {
//                max_day = 29; // 闰年2月
//            } else {
//                max_day = 28; // 平年2月
//            }
//        }

//        // 日期超过当月最大天数，进1月，日期归零
//        if (curr_date > max_day) {
//            curr_date -= max_day; // 日期归零（如32→1，29→1（平年2月））
//            curr_month += 1;      // 月份+1
//        }

//        // ⑤ 处理“月→年”进位（月份≥13则进1年，月份取余）
//        if (curr_month >= 13) {
//            curr_month -= 12; // 月份归零（如13→1）
//            curr_year += 1;   // 年份+1
//        }

//        /************************** 第二步：UTC时间转+8时区 **************************/
//        uint32_t gmt8_h = curr_utc_h + 8; // UTC+8小时
//        uint32_t gmt8_date = curr_date;   // +8时区日期（初始与UTC一致）
//        uint32_t gmt8_month = curr_month; // +8时区月份
//        uint32_t gmt8_year = curr_year;   // +8时区年份

//        // 处理+8时区“时→日”进位（如UTC 16→16+8=24→0时，日期+1）
//        if (gmt8_h >= 24) 
//		{
//            gmt8_h -= 24;      // 小时归零（24→0，25→1）
//            gmt8_date += 1;    // 日期+1

//            // 重新计算+8时区日期对应的当月最大天数（避免跨月）
//            uint32_t gmt8_max_day = 31;
//            if (gmt8_month == 4 || gmt8_month == 6 || gmt8_month == 9 || gmt8_month == 11) {
//                gmt8_max_day = 30;
//            } else if (gmt8_month == 2) {
//                if ((gmt8_year % 4 == 0 && gmt8_year % 100 != 0) || (gmt8_year % 400 == 0)) {
//                    gmt8_max_day = 29;
//                } else {
//                    gmt8_max_day = 28;
//                }
//            }

//            // +8时区日期进位（如12月31日→1月1日）
//            if (gmt8_date > gmt8_max_day) {
//                gmt8_date -= gmt8_max_day;
//                gmt8_month += 1;
//                if (gmt8_month >= 13) {
//                    gmt8_month -= 12;
//                    gmt8_year += 1;
//                }
//            }
//        }

//        /************************** 第三步：十进制转BCD码并设置RTC **************************/
//        // 年：4位BCD（如2024→0x2024）
//        rTime.Year = hex_to_bcd(gmt8_year);
//        // 月：2位BCD（如1→0x01，12→0x12）
//        rTime.Month = hex_to_bcd(gmt8_month);
//        // 日：2位BCD（如5→0x05，31→0x31）
//        rTime.Date = hex_to_bcd(gmt8_date);
//        // 时（+8时区）：2位BCD（如8→0x08，23→0x23）
//        rTime.Hours = hex_to_bcd(gmt8_h);
//        // 分：2位BCD（如5→0x05，59→0x59）
//        rTime.Minutes = hex_to_bcd(curr_min);
//        // 秒：2位BCD（固定初始秒值，若需自增可补充逻辑）
//        rTime.Seconds = hex_to_bcd(curr_sec);

//        // 设置RTC时间（RTC_INACCURATE：非精确模式，按实际需求调整）
//        RTC_SetTime(&rTime, RTC_INACCURATE);
//        // 读取RTC时间（验证设置结果，可选）
//        RTC_GetTime(&rTime, RTC_INACCURATE);
//        // RTC时间转GUIX时钟（用户自定义函数）
//        rtime_to_gxclock();
//		
//		log_print(LL_ALL,
//		"%02d-%02d-%02d  %02d:%02d:%02d",
//		clock1.time.value.tm_year - 100, 
//		clock1.time.value.tm_mon + 1, 
//		clock1.time.value.tm_mday,
//		clock1.time.value.tm_hour, 
//		clock1.time.value.tm_min, 
//		clock1.time.value.tm_sec);	

//		log_print(LL_ALL, "CNT:%d", i + 1);
//		loadprofile_generate();
//		log_print(LL_ALL, "loadprofile create");
//		Delay_ms(500);
//    }
//}

///**
// * @brief RTC时间循环自增函数（每次+10分钟，+8时区，BCD码格式）
// * @param init_year：初始时间-年（十进制，如2024）
// * @param init_month：初始时间-月（十进制，1~12）
// * @param init_date：初始时间-日（十进制，1~31）
// * @param init_utc_hour：初始时间-UTC小时（十进制，0~23）
// * @param init_minute：初始时间-分（十进制，0~59）
// * @param init_second：初始时间-秒（十进制，0~59）
// * @param loop_count：循环次数（需自增的10分钟周期数）
// */
//void RTC_Time_Set_Test(	uint32_t init_year,
//								uint32_t init_month,
//								uint32_t init_date,
//								uint32_t init_utc_hour,
//								uint32_t init_minute,
//								uint32_t init_second) 
//{
//    // 1. 初始化当前时间（十进制，非BCD，基于UTC时区）
//    uint32_t curr_year    = init_year;
//    uint32_t curr_month   = init_month;
//    uint32_t curr_date    = init_date;
//    uint32_t curr_utc_h   = init_utc_hour;
//    uint32_t curr_min     = init_minute;
//    uint32_t curr_sec     = init_second;
//        // ② 处理“分→时”进位（分钟≥60则进1小时，分钟取余）
//        if (curr_min >= 60) {
//            curr_min -= 60;  // 分钟归零（如65→5）
//            curr_utc_h += 1; // 小时+1
//        }

//        // ③ 处理“时→日”进位（UTC小时≥24则进1天，小时取余）
//        if (curr_utc_h >= 24) {
//            curr_utc_h -= 24; // 小时归零（如25→1）
//            curr_date += 1;   // 日期+1
//        }

//        // ④ 处理“日→月”进位（需先判断当月最大天数）
//        // 辅助：获取当月最大天数（考虑闰年2月）
//        uint32_t max_day = 31; // 默认大月（1/3/5/7/8/10/12）
//        if (curr_month == 4 || curr_month == 6 || curr_month == 9 || curr_month == 11) {
//            max_day = 30; // 小月（4/6/9/11）
//        } else if (curr_month == 2) {
//            // 闰年判断：能被4整除且不能被100整除，或能被400整除
//            if ((curr_year % 4 == 0 && curr_year % 100 != 0) || (curr_year % 400 == 0)) {
//                max_day = 29; // 闰年2月
//            } else {
//                max_day = 28; // 平年2月
//            }
//        }

//        // 日期超过当月最大天数，进1月，日期归零
//        if (curr_date > max_day) {
//            curr_date -= max_day; // 日期归零（如32→1，29→1（平年2月））
//            curr_month += 1;      // 月份+1
//        }

//        // ⑤ 处理“月→年”进位（月份≥13则进1年，月份取余）
//        if (curr_month >= 13) {
//            curr_month -= 12; // 月份归零（如13→1）
//            curr_year += 1;   // 年份+1
//        }

//        /************************** 第二步：UTC时间转+8时区 **************************/
//        uint32_t gmt8_h = curr_utc_h + 8; // UTC+8小时
//        uint32_t gmt8_date = curr_date;   // +8时区日期（初始与UTC一致）
//        uint32_t gmt8_month = curr_month; // +8时区月份
//        uint32_t gmt8_year = curr_year;   // +8时区年份

//        // 处理+8时区“时→日”进位（如UTC 16→16+8=24→0时，日期+1）
//        if (gmt8_h >= 24) 
//		{
//            gmt8_h -= 24;      // 小时归零（24→0，25→1）
//            gmt8_date += 1;    // 日期+1

//            // 重新计算+8时区日期对应的当月最大天数（避免跨月）
//            uint32_t gmt8_max_day = 31;
//            if (gmt8_month == 4 || gmt8_month == 6 || gmt8_month == 9 || gmt8_month == 11) {
//                gmt8_max_day = 30;
//            } else if (gmt8_month == 2) {
//                if ((gmt8_year % 4 == 0 && gmt8_year % 100 != 0) || (gmt8_year % 400 == 0)) {
//                    gmt8_max_day = 29;
//                } else {
//                    gmt8_max_day = 28;
//                }
//            }

//            // +8时区日期进位（如12月31日→1月1日）
//            if (gmt8_date > gmt8_max_day) {
//                gmt8_date -= gmt8_max_day;
//                gmt8_month += 1;
//                if (gmt8_month >= 13) {
//                    gmt8_month -= 12;
//                    gmt8_year += 1;
//                }
//            }
//        }

//        /************************** 第三步：十进制转BCD码并设置RTC **************************/
//        // 年：4位BCD（如2024→0x2024）
//        rTime.Year = hex_to_bcd(gmt8_year);
//        // 月：2位BCD（如1→0x01，12→0x12）
//        rTime.Month = hex_to_bcd(gmt8_month);
//        // 日：2位BCD（如5→0x05，31→0x31）
//        rTime.Date = hex_to_bcd(gmt8_date);
//        // 时（+8时区）：2位BCD（如8→0x08，23→0x23）
//        rTime.Hours = hex_to_bcd(gmt8_h);
//        // 分：2位BCD（如5→0x05，59→0x59）
//        rTime.Minutes = hex_to_bcd(curr_min);
//        // 秒：2位BCD（固定初始秒值，若需自增可补充逻辑）
//        rTime.Seconds = hex_to_bcd(curr_sec);

//        // 设置RTC时间（RTC_INACCURATE：非精确模式，按实际需求调整）
//        RTC_SetTime(&rTime, RTC_INACCURATE);
//        // 读取RTC时间（验证设置结果，可选）
//        RTC_GetTime(&rTime, RTC_INACCURATE);
//        // RTC时间转GUIX时钟（用户自定义函数）
//        rtime_to_gxclock();
//		
//		log_print(LL_ALL,
//		"%02d-%02d-%02d  %02d:%02d:%02d",
//		clock1.time.value.tm_year - 100, 
//		clock1.time.value.tm_mon + 1, 
//		clock1.time.value.tm_mday,
//		clock1.time.value.tm_hour, 
//		clock1.time.value.tm_min, 
//		clock1.time.value.tm_sec);	
//}






