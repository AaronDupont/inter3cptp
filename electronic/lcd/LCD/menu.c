#include "menu.h"

uint16_t Menu_page = 0;
uint16_t Menu_Index = 0;


int YEAR = 32;
uint8_t screen_flag = 1;		//
time_t main_data = {0};
char lcd_displaybuf[15] = {0};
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


LCD_Data_t LCD_Data =
{

    .TestBuf = {0},
    .TestBuf1 = {0},
    .Unit = {0},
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
//char *float2str(float val, int precision, char *buf)
//{
//    char *cur, *end;

//    sprintf(buf, "%.6f", val);

//    if (precision < 6)
//    {
//        cur = buf + strlen(buf) - 1;
//        end = cur - 6 + precision;

//        while ((cur > end) && (*cur == '0'))
//        {
//            *cur = '\0';
//            cur--;
//        }
//    }

//    return buf;
//}

/*****************************************************************************************************
 **** @brief   : LCD界面分配表
 ******************************************************************************************************/
const lcd_page_fun_t LCD_PAGE_COLLECTIONS[347] =
{

    //energy register
    // 一级菜单
    {.page = LCD_PAGE_LIST1_M, .coding = "1.8.0", .page_display = lcd_page_LIST1_positive_active_M},
    {.page = LCD_PAGE_LIST1_T1_POSI, .coding = "1.8.1", .page_display = lcd_page_LIST1_T1_positive_active_POSI},
    {.page = LCD_PAGE_LIST1_T2_POSI, .coding = "1.8.2", .page_display = lcd_page_LIST1_T2_positive_active_POSI},
    {.page = LCD_PAGE_LIST1_T3_POSI, .coding = "1.8.3", .page_display = lcd_page_LIST1_T3_positive_active_POSI},
    {.page = LCD_PAGE_LIST1_T4_POSI, .coding = "1.8.4", .page_display = lcd_page_LIST1_T4_positive_active_POSI},
    
	{.page = LCD_PAGE_LIST1_M, .coding = "2.8.0", .page_display = lcd_page_LIST1_opositive_active_M},
    {.page = LCD_PAGE_LIST1_T1_POSI, .coding = "2.8.1", .page_display = lcd_page_LIST1_T1_opositive_active_POSI},
    {.page = LCD_PAGE_LIST1_T2_POSI, .coding = "2.8.2", .page_display = lcd_page_LIST1_T2_opositive_active_POSI},
    {.page = LCD_PAGE_LIST1_T3_POSI, .coding = "2.8.3", .page_display = lcd_page_LIST1_T3_opositive_active_POSI},
    {.page = LCD_PAGE_LIST1_T4_POSI, .coding = "2.8.4", .page_display = lcd_page_LIST1_T4_opositive_active_POSI},

    {.page = LCD_PAGE_LIST1_M, .coding = "3.8.0", .page_display = lcd_page_LIST1_positive_reactive_M},
    {.page = LCD_PAGE_LIST1_T1_POSI, .coding = "3.8.1", .page_display = lcd_page_LIST1_T1_positive_reactive_POSI},
    {.page = LCD_PAGE_LIST1_T2_POSI, .coding = "3.8.2", .page_display = lcd_page_LIST1_T2_positive_reactive_POSI},
    {.page = LCD_PAGE_LIST1_T3_POSI, .coding = "3.8.3", .page_display = lcd_page_LIST1_T3_positive_reactive_POSI},
    {.page = LCD_PAGE_LIST1_T4_POSI, .coding = "3.8.4", .page_display = lcd_page_LIST1_T4_positive_reactive_POSI},
    {
	.page = LCD_PAGE_LIST1_M, .coding = "4.8.0", .page_display = lcd_page_LIST1_opositive_reactive_M},
    {.page = LCD_PAGE_LIST1_T1_POSI, .coding = "4.8.1", .page_display = lcd_page_LIST1_T1_opositive_reactive_POSI},
    {.page = LCD_PAGE_LIST1_T2_POSI, .coding = "4.8.2", .page_display = lcd_page_LIST1_T2_opositive_reactive_POSI},
    {.page = LCD_PAGE_LIST1_T3_POSI, .coding = "4.8.3", .page_display = lcd_page_LIST1_T3_positive_reactive_POSI},
    {.page = LCD_PAGE_LIST1_T4_POSI, .coding = "4.8.4", .page_display = lcd_page_LIST1_T4_positive_reactive_POSI},
    {.page = LCD_PAGE_LIST1_M, .coding = "15.8.0", .page_display = lcd_page_LIST1_total_positive_opositive_M},

    //max demand
    {.page = LCD_PAGE_LIST1_MD, .coding = "1.6.0", .page_display = lcd_page_positive_active_MD_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "1.6.0", .page_display = lcd_page_positive_active_MD_DATE},
    {.page = LCD_PAGE_LIST1_MD, .coding = "1.6.1", .page_display = lcd_page_LIST2_T1_positive_active_MD_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "1.6.1", .page_display = lcd_page_LIST2_T1_positive_active_MD_DATE},
    {.page = LCD_PAGE_LIST1_MD, .coding = "1.6.2", .page_display = lcd_page_LIST2_T2_positive_active_MD_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "1.6.2", .page_display = lcd_page_LIST2_T2_positive_active_MD_DATE},
    {.page = LCD_PAGE_LIST1_MD, .coding = "1.6.3", .page_display = lcd_page_LIST2_T3_positive_active_MD_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "1.6.3", .page_display = lcd_page_LIST2_T3_positive_active_MD_DATE},
    {.page = LCD_PAGE_LIST1_MD, .coding = "1.6.4", .page_display = lcd_page_LIST2_T4_positive_active_MD_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "1.6.4", .page_display = lcd_page_LIST2_T4_positive_active_MD_DATE},

    {.page = LCD_PAGE_LIST1_MD, .coding = "2.6.0", .page_display = lcd_page_opositive_active_MD_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "2.6.0", .page_display = lcd_page_opositive_active_MD_DATE},
    {.page = LCD_PAGE_LIST1_MD, .coding = "2.6.1", .page_display = lcd_page_LIST2_T1_opositive_active_MD_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "2.6.1", .page_display = lcd_page_LIST2_T1_opositive_active_MD_DATE},
    {.page = LCD_PAGE_LIST1_MD, .coding = "2.6.2", .page_display = lcd_page_LIST2_T2_opositive_active_MD_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "2.6.2", .page_display = lcd_page_LIST2_T2_opositive_active_MD_DATE},
    {.page = LCD_PAGE_LIST1_MD, .coding = "2.6.3", .page_display = lcd_page_LIST2_T3_opositive_active_MD_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "2.6.3", .page_display = lcd_page_LIST2_T3_opositive_active_MD_DATE},
    {.page = LCD_PAGE_LIST1_MD, .coding = "2.6.4", .page_display = lcd_page_LIST2_T4_opositive_active_MD_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "2.6.4", .page_display = lcd_page_LIST2_T4_opositive_active_MD_DATE},

    {.page = LCD_PAGE_LIST1_MD, .coding = "3.6.0", .page_display = lcd_page_positive_reactive_MD_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "3.6.0", .page_display = lcd_page_positive_reactive_MD_DATE},
    {.page = LCD_PAGE_LIST1_MD, .coding = "3.6.1", .page_display = lcd_page_LIST2_T1_positive_reactive_MD_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "3.6.1", .page_display = lcd_page_LIST2_T1_positive_reactive_MD_DATE},
    {.page = LCD_PAGE_LIST1_MD, .coding = "3.6.2", .page_display = lcd_page_LIST2_T2_positive_reactive_MD_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "3.6.2", .page_display = lcd_page_LIST2_T2_positive_reactive_MD_DATE},
    {.page = LCD_PAGE_LIST1_MD, .coding = "3.6.3", .page_display = lcd_page_LIST2_T3_positive_reactive_MD_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "3.6.3", .page_display = lcd_page_LIST2_T3_positive_reactive_MD_DATE},
    {.page = LCD_PAGE_LIST1_MD, .coding = "3.6.4", .page_display = lcd_page_LIST2_T4_positive_reactive_MD_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "3.6.4", .page_display = lcd_page_LIST2_T4_positive_reactive_MD_DATE},

    {.page = LCD_PAGE_LIST1_MD, .coding = "4.6.0", .page_display = lcd_page_opositive_reactive_MD_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "4.6.0", .page_display = lcd_page_opositive_reactive_MD_DATE},
    {.page = LCD_PAGE_LIST1_MD, .coding = "4.6.1", .page_display = lcd_page_LIST2_T1_opositive_reactive_MD_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "4.6.1", .page_display = lcd_page_LIST2_T1_opositive_reactive_MD_DATE},
    {.page = LCD_PAGE_LIST1_MD, .coding = "4.6.2", .page_display = lcd_page_LIST2_T2_opositive_reactive_MD_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "4.6.2", .page_display = lcd_page_LIST2_T2_opositive_reactive_MD_DATE},
    {.page = LCD_PAGE_LIST1_MD, .coding = "4.6.3", .page_display = lcd_page_LIST2_T3_opositive_reactive_MD_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "4.6.3", .page_display = lcd_page_LIST2_T3_opositive_reactive_MD_DATE},
    {.page = LCD_PAGE_LIST1_MD, .coding = "4.6.4", .page_display = lcd_page_LIST2_T4_opositive_reactive_MD_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "4.6.4", .page_display = lcd_page_LIST2_T4_opositive_reactive_MD_DATE},
    //ID
    {.page = LCD_PAGE_LIST1_MET_NUM1, .coding = "0.2.0", .page_display = lcd_page_MET_VERSION_NUM},
    {.page = LCD_PAGE_LIST1_MET_NUM1, .coding = "96.1.0", .page_display = lcd_page_MET_NUM1},
    {.page = LCD_PAGE_LIST1_MET_NUM2, .coding = "96.2.0", .page_display = lcd_page_MET_NUM2},
    //time
    {.page = LCD_PAGE_LIST1_TIME, .coding = "0.9.1", .page_display = lcd_page_LIST1_TIME},
    {.page = LCD_PAGE_LIST1_DATA, .coding = "0.9.2", .page_display = lcd_page_LIST1_DATA},



    //instantaneous
    {.page = LCD_PAGE_LIST2_POW_FAC, .coding = "13.7.0", .page_display = lcd_page_LIST_POW_FAC},
    {.page = LCD_PAGE_LIST2_F, .coding = "14.7.0", .page_display = lcd_page_LIST_F},
    {.page = LCD_PAGE_LIST2_PHASE_C, .coding = "31.7.0", .page_display = lcd_page_LIST_L1_C},
    {.page = LCD_PAGE_LIST2_PHASE_C, .coding = "51.7.0", .page_display = lcd_page_LIST_L2_C},
    {.page = LCD_PAGE_LIST2_PHASE_C, .coding = "71.7.0", .page_display = lcd_page_LIST_L3_C},
    {.page = LCD_PAGE_LIST2_V, .coding = "32.7.0", .page_display = lcd_page_LIST_L1_V},
    {.page = LCD_PAGE_LIST2_V, .coding = "52.7.0", .page_display = lcd_page_LIST_L2_V},
    {.page = LCD_PAGE_LIST2_V, .coding = "72.7.0", .page_display = lcd_page_LIST_L3_V},
    // 校准系数
    {.page = LCD_PAGE_LIST2_VCOEF, .coding = "90.7.1", .page_display = lcd_page_LIST_VCOEF},
    {.page = LCD_PAGE_LIST2_ICOEF, .coding = "90.7.2", .page_display = lcd_page_LIST_ICOEF},

    {.page = LCD_PAGE_LIST2_POW_FAC, .coding = "33.7.0", .page_display = lcd_page_LIST_L1_POW_FAC},
    {.page = LCD_PAGE_LIST2_POW_FAC, .coding = "53.7.0", .page_display = lcd_page_LIST_L2_POW_FAC},
    {.page = LCD_PAGE_LIST2_POW_FAC, .coding = "73.7.0", .page_display = lcd_page_LIST_L3_POW_FAC},
    {.page = LCD_PAGE_LIST1_M, .coding = "15.7.0", .page_display = lcd_page_LIST_TOTAL_POWER},
    {.page = LCD_PAGE_LIST1_M, .coding = "1.7.0", .page_display = lcd_page_LIST_POSITIVE_ACTIVE_POWER},
    {.page = LCD_PAGE_LIST1_M, .coding = "2.7.0", .page_display = lcd_page_LIST_OPOSITIVE_ACTIVE_POWER},
    {.page = LCD_PAGE_LIST1_M, .coding = "3.7.0", .page_display = lcd_page_LIST_POSITIVE_REACTIVE_POWER},
    {.page = LCD_PAGE_LIST1_M, .coding = "4.7.0", .page_display = lcd_page_LIST_OPOSITIVE_REACTIVE_POWER},
    {.page = LCD_PAGE_LIST2_V, .coding = "96.6.3", .page_display = lcd_page_LIST_BATTERY_V},
    
    

    //history energy
    {.page = LCD_PAGE_LIST1_M, .coding = "1.8.0.1", .page_display = lcd_page_LIST1_positive_ACTIVE_PRE_1ST_energy},
    {.page = LCD_PAGE_LIST1_T1_POSI, .coding = "1.8.1.1", .page_display = lcd_page_LIST1_T1_positive_ACTIVE_PRE_1ST_energy},
    {.page = LCD_PAGE_LIST1_T2_POSI, .coding = "1.8.2.1", .page_display = lcd_page_LIST1_T2_positive_ACTIVE_PRE_1ST_energy},
    {.page = LCD_PAGE_LIST1_T3_POSI, .coding = "1.8.3.1", .page_display = lcd_page_LIST1_T3_positive_ACTIVE_PRE_1ST_energy},
    {.page = LCD_PAGE_LIST1_T4_POSI, .coding = "1.8.4.1", .page_display = lcd_page_LIST1_T4_positive_ACTIVE_PRE_1ST_energy},
    {.page = LCD_PAGE_LIST1_M, .coding = "2.8.0.1", .page_display = lcd_page_LIST1_opositive_ACTIVE_PRE_1ST_energy},
    {.page = LCD_PAGE_LIST1_T1_POSI, .coding = "2.8.1.1", .page_display = lcd_page_LIST1_T1_opositive_ACTIVE_PRE_1ST_energy},
    {.page = LCD_PAGE_LIST1_T2_POSI, .coding = "2.8.2.1", .page_display = lcd_page_LIST1_T2_opositive_ACTIVE_PRE_1ST_energy},
    {.page = LCD_PAGE_LIST1_T3_POSI, .coding = "2.8.3.1", .page_display = lcd_page_LIST1_T3_opositive_ACTIVE_PRE_1ST_energy},
    {.page = LCD_PAGE_LIST1_T4_POSI, .coding = "2.8.4.1", .page_display = lcd_page_LIST1_T4_opositive_ACTIVE_PRE_1ST_energy},
    {.page = LCD_PAGE_LIST1_M, .coding = "3.8.0.1", .page_display = lcd_page_LIST1_positive_REACTIVE_PRE_1ST_energy},
    {.page = LCD_PAGE_LIST1_T1_POSI, .coding = "3.8.1.1", .page_display = lcd_page_LIST1_T1_positive_REACTIVE_PRE_1ST_energy},
    {.page = LCD_PAGE_LIST1_T2_POSI, .coding = "3.8.2.1", .page_display = lcd_page_LIST1_T2_positive_REACTIVE_PRE_1ST_energy},
    {.page = LCD_PAGE_LIST1_T3_POSI, .coding = "3.8.3.1", .page_display = lcd_page_LIST1_T3_positive_REACTIVE_PRE_1ST_energy},
    {.page = LCD_PAGE_LIST1_T4_POSI, .coding = "3.8.4.1", .page_display = lcd_page_LIST1_T4_positive_REACTIVE_PRE_1ST_energy},
    {.page = LCD_PAGE_LIST1_M, .coding = "4.8.0.1", .page_display = lcd_page_LIST1_opositive_REACTIVE_PRE_1ST_energy},
    {.page = LCD_PAGE_LIST1_T1_POSI, .coding = "4.8.1.1", .page_display = lcd_page_LIST1_T1_opositive_REACTIVE_PRE_1ST_energy},
    {.page = LCD_PAGE_LIST1_T2_POSI, .coding = "4.8.2.1", .page_display = lcd_page_LIST1_T1_opositive_REACTIVE_PRE_1ST_energy},
    {.page = LCD_PAGE_LIST1_T3_POSI, .coding = "4.8.3.1", .page_display = lcd_page_LIST1_T1_opositive_REACTIVE_PRE_1ST_energy},
    {.page = LCD_PAGE_LIST1_T4_POSI, .coding = "4.8.4.1", .page_display = lcd_page_LIST1_T1_opositive_REACTIVE_PRE_1ST_energy},
    {.page = LCD_PAGE_LIST1_M, .coding = "1.8.0.2", .page_display = lcd_page_LIST1_positive_ACTIVE_PRE_2ST_energy},
    {.page = LCD_PAGE_LIST1_T1_POSI, .coding = "1.8.1.2", .page_display = lcd_page_LIST1_T1_positive_ACTIVE_PRE_2ST_energy},
    {.page = LCD_PAGE_LIST1_T2_POSI, .coding = "1.8.2.2", .page_display = lcd_page_LIST1_T2_positive_ACTIVE_PRE_2ST_energy},
    {.page = LCD_PAGE_LIST1_T3_POSI, .coding = "1.8.3.2", .page_display = lcd_page_LIST1_T3_positive_ACTIVE_PRE_2ST_energy},
    {.page = LCD_PAGE_LIST1_T4_POSI, .coding = "1.8.4.2", .page_display = lcd_page_LIST1_T4_positive_ACTIVE_PRE_2ST_energy},
    {.page = LCD_PAGE_LIST1_M, .coding = "2.8.0.2", .page_display = lcd_page_LIST1_opositive_ACTIVE_PRE_2ST_energy},
    {.page = LCD_PAGE_LIST1_T1_POSI, .coding = "2.8.1.2", .page_display = lcd_page_LIST1_T1_opositive_ACTIVE_PRE_2ST_energy},
    {.page = LCD_PAGE_LIST1_T2_POSI, .coding = "2.8.2.2", .page_display = lcd_page_LIST1_T2_opositive_ACTIVE_PRE_2ST_energy},
    {.page = LCD_PAGE_LIST1_T3_POSI, .coding = "2.8.3.2", .page_display = lcd_page_LIST1_T3_opositive_ACTIVE_PRE_2ST_energy},
    {.page = LCD_PAGE_LIST1_T4_POSI, .coding = "2.8.4.2", .page_display = lcd_page_LIST1_T4_opositive_ACTIVE_PRE_2ST_energy},
    {.page = LCD_PAGE_LIST1_M, .coding = "3.8.0.2", .page_display = lcd_page_LIST1_positive_REACTIVE_PRE_2ST_energy},
    {.page = LCD_PAGE_LIST1_T1_POSI, .coding = "3.8.1.2", .page_display = lcd_page_LIST1_T1_positive_REACTIVE_PRE_2ST_energy},
    {.page = LCD_PAGE_LIST1_T2_POSI, .coding = "3.8.2.2", .page_display = lcd_page_LIST1_T2_positive_REACTIVE_PRE_2ST_energy},
    {.page = LCD_PAGE_LIST1_T3_POSI, .coding = "3.8.3.2", .page_display = lcd_page_LIST1_T3_positive_REACTIVE_PRE_2ST_energy},
    {.page = LCD_PAGE_LIST1_T4_POSI, .coding = "3.8.4.2", .page_display = lcd_page_LIST1_T4_positive_REACTIVE_PRE_2ST_energy},
    {.page = LCD_PAGE_LIST1_M, .coding = "4.8.0.2", .page_display = lcd_page_LIST1_opositive_REACTIVE_PRE_2ST_energy},
    {.page = LCD_PAGE_LIST1_T1_POSI, .coding = "4.8.1.2", .page_display = lcd_page_LIST1_T1_opositive_REACTIVE_PRE_2ST_energy},
    {.page = LCD_PAGE_LIST1_T2_POSI, .coding = "4.8.2.2", .page_display = lcd_page_LIST1_T2_opositive_REACTIVE_PRE_2ST_energy},
    {.page = LCD_PAGE_LIST1_T3_POSI, .coding = "4.8.3.2", .page_display = lcd_page_LIST1_T3_opositive_REACTIVE_PRE_2ST_energy},
    {.page = LCD_PAGE_LIST1_T4_POSI, .coding = "4.8.4.2", .page_display = lcd_page_LIST1_T4_opositive_REACTIVE_PRE_2ST_energy},

    {.page = LCD_PAGE_LIST1_M, .coding = "1.8.0.3", .page_display = lcd_page_LIST1_positive_ACTIVE_PRE_3ST_energy},
    {.page = LCD_PAGE_LIST1_T1_POSI, .coding = "1.8.1.3", .page_display = lcd_page_LIST1_T1_positive_ACTIVE_PRE_3ST_energy},
    {.page = LCD_PAGE_LIST1_T2_POSI, .coding = "1.8.2.3", .page_display = lcd_page_LIST1_T2_positive_ACTIVE_PRE_3ST_energy},
    {.page = LCD_PAGE_LIST1_T3_POSI, .coding = "1.8.3.3", .page_display = lcd_page_LIST1_T3_positive_ACTIVE_PRE_3ST_energy},
    {.page = LCD_PAGE_LIST1_T4_POSI, .coding = "1.8.4.3", .page_display = lcd_page_LIST1_T4_positive_ACTIVE_PRE_3ST_energy},
    {.page = LCD_PAGE_LIST1_M, .coding = "2.8.0.3", .page_display = lcd_page_LIST1_opositive_ACTIVE_PRE_3ST_energy},
    {.page = LCD_PAGE_LIST1_T1_POSI, .coding = "2.8.1.3", .page_display = lcd_page_LIST1_T1_opositive_ACTIVE_PRE_3ST_energy},
    {.page = LCD_PAGE_LIST1_T2_POSI, .coding = "2.8.2.3", .page_display = lcd_page_LIST1_T2_opositive_ACTIVE_PRE_3ST_energy},
    {.page = LCD_PAGE_LIST1_T3_POSI, .coding = "2.8.3.3", .page_display = lcd_page_LIST1_T3_opositive_ACTIVE_PRE_3ST_energy},
    {.page = LCD_PAGE_LIST1_T4_POSI, .coding = "2.8.4.3", .page_display = lcd_page_LIST1_T4_opositive_ACTIVE_PRE_3ST_energy},
    {.page = LCD_PAGE_LIST1_M, .coding = "3.8.0.3", .page_display = lcd_page_LIST1_positive_REACTIVE_PRE_3ST_energy},
    {.page = LCD_PAGE_LIST1_T1_POSI, .coding = "3.8.1.3", .page_display = lcd_page_LIST1_T1_positive_REACTIVE_PRE_3ST_energy},
    {.page = LCD_PAGE_LIST1_T2_POSI, .coding = "3.8.2.3", .page_display = lcd_page_LIST1_T2_positive_REACTIVE_PRE_3ST_energy},
    {.page = LCD_PAGE_LIST1_T3_POSI, .coding = "3.8.3.3", .page_display = lcd_page_LIST1_T3_positive_REACTIVE_PRE_3ST_energy},
    {.page = LCD_PAGE_LIST1_T4_POSI, .coding = "3.8.4.3", .page_display = lcd_page_LIST1_T4_positive_REACTIVE_PRE_3ST_energy},
    {.page = LCD_PAGE_LIST1_M, .coding = "4.8.0.3", .page_display = lcd_page_LIST1_opositive_REACTIVE_PRE_3ST_energy},
    {.page = LCD_PAGE_LIST1_T1_POSI, .coding = "4.8.1.3", .page_display = lcd_page_LIST1_T1_opositive_REACTIVE_PRE_3ST_energy},
    {.page = LCD_PAGE_LIST1_T2_POSI, .coding = "4.8.2.3", .page_display = lcd_page_LIST1_T2_opositive_REACTIVE_PRE_3ST_energy},
    {.page = LCD_PAGE_LIST1_T3_POSI, .coding = "4.8.3.3", .page_display = lcd_page_LIST1_T3_opositive_REACTIVE_PRE_3ST_energy},
    {.page = LCD_PAGE_LIST1_T4_POSI, .coding = "4.8.4.3", .page_display = lcd_page_LIST1_T4_opositive_REACTIVE_PRE_3ST_energy},

    {.page = LCD_PAGE_LIST1_M, .coding = "1.8.0.4", .page_display = lcd_page_LIST1_positive_ACTIVE_PRE_4ST_energy},
    {.page = LCD_PAGE_LIST1_T1_POSI, .coding = "1.8.1.4", .page_display = lcd_page_LIST1_T1_positive_ACTIVE_PRE_4ST_energy},
    {.page = LCD_PAGE_LIST1_T2_POSI, .coding = "1.8.2.4", .page_display = lcd_page_LIST1_T2_positive_ACTIVE_PRE_4ST_energy},
    {.page = LCD_PAGE_LIST1_T3_POSI, .coding = "1.8.3.4", .page_display = lcd_page_LIST1_T3_positive_ACTIVE_PRE_4ST_energy},
    {.page = LCD_PAGE_LIST1_T4_POSI, .coding = "1.8.4.4", .page_display = lcd_page_LIST1_T4_positive_ACTIVE_PRE_4ST_energy},
    {.page = LCD_PAGE_LIST1_M, .coding = "2.8.0.4", .page_display = lcd_page_LIST1_opositive_ACTIVE_PRE_4ST_energy},
    {.page = LCD_PAGE_LIST1_T1_POSI, .coding = "2.8.1.4", .page_display = lcd_page_LIST1_T1_opositive_ACTIVE_PRE_4ST_energy},
    {.page = LCD_PAGE_LIST1_T2_POSI, .coding = "2.8.2.4", .page_display = lcd_page_LIST1_T2_opositive_ACTIVE_PRE_4ST_energy},
    {.page = LCD_PAGE_LIST1_T3_POSI, .coding = "2.8.3.4", .page_display = lcd_page_LIST1_T3_opositive_ACTIVE_PRE_4ST_energy},
    {.page = LCD_PAGE_LIST1_T4_POSI, .coding = "2.8.4.4", .page_display = lcd_page_LIST1_T4_opositive_ACTIVE_PRE_4ST_energy},
    {.page = LCD_PAGE_LIST1_M, .coding = "3.8.0.4", .page_display = lcd_page_LIST1_positive_REACTIVE_PRE_4ST_energy},
    {.page = LCD_PAGE_LIST1_T1_POSI, .coding = "3.8.1.4", .page_display = lcd_page_LIST1_T1_positive_REACTIVE_PRE_4ST_energy},
    {.page = LCD_PAGE_LIST1_T2_POSI, .coding = "3.8.2.4", .page_display = lcd_page_LIST1_T2_positive_REACTIVE_PRE_4ST_energy},
    {.page = LCD_PAGE_LIST1_T3_POSI, .coding = "3.8.3.4", .page_display = lcd_page_LIST1_T3_positive_REACTIVE_PRE_4ST_energy},
    {.page = LCD_PAGE_LIST1_T4_POSI, .coding = "3.8.4.4", .page_display = lcd_page_LIST1_T4_positive_REACTIVE_PRE_4ST_energy},
    {.page = LCD_PAGE_LIST1_M, .coding = "4.8.0.4", .page_display = lcd_page_LIST1_opositive_REACTIVE_PRE_4ST_energy},
    {.page = LCD_PAGE_LIST1_T1_POSI, .coding = "4.8.1.4", .page_display = lcd_page_LIST1_T1_opositive_REACTIVE_PRE_4ST_energy},
    {.page = LCD_PAGE_LIST1_T2_POSI, .coding = "4.8.2.4", .page_display = lcd_page_LIST1_T2_opositive_REACTIVE_PRE_4ST_energy},
    {.page = LCD_PAGE_LIST1_T3_POSI, .coding = "4.8.3.4", .page_display = lcd_page_LIST1_T3_opositive_REACTIVE_PRE_4ST_energy},
    {.page = LCD_PAGE_LIST1_T4_POSI, .coding = "4.8.4.4", .page_display = lcd_page_LIST1_T4_opositive_REACTIVE_PRE_4ST_energy},

    {.page = LCD_PAGE_LIST1_M, .coding = "1.8.0.5", .page_display = lcd_page_LIST1_positive_ACTIVE_PRE_5ST_energy},
    {.page = LCD_PAGE_LIST1_T1_POSI, .coding = "1.8.1.5", .page_display = lcd_page_LIST1_T1_positive_ACTIVE_PRE_5ST_energy},
    {.page = LCD_PAGE_LIST1_T2_POSI, .coding = "1.8.2.5", .page_display = lcd_page_LIST1_T2_positive_ACTIVE_PRE_5ST_energy},
    {.page = LCD_PAGE_LIST1_T3_POSI, .coding = "1.8.3.5", .page_display = lcd_page_LIST1_T3_positive_ACTIVE_PRE_5ST_energy},
    {.page = LCD_PAGE_LIST1_T4_POSI, .coding = "1.8.4.5", .page_display = lcd_page_LIST1_T4_positive_ACTIVE_PRE_5ST_energy},
    {.page = LCD_PAGE_LIST1_M, .coding = "2.8.0.5", .page_display = lcd_page_LIST1_opositive_ACTIVE_PRE_4ST_energy},
    {.page = LCD_PAGE_LIST1_T1_POSI, .coding = "2.8.1.5", .page_display = lcd_page_LIST1_T1_opositive_ACTIVE_PRE_5ST_energy},
    {.page = LCD_PAGE_LIST1_T2_POSI, .coding = "2.8.2.5", .page_display = lcd_page_LIST1_T2_opositive_ACTIVE_PRE_5ST_energy},
    {.page = LCD_PAGE_LIST1_T3_POSI, .coding = "2.8.3.5", .page_display = lcd_page_LIST1_T3_opositive_ACTIVE_PRE_5ST_energy},
    {.page = LCD_PAGE_LIST1_T4_POSI, .coding = "2.8.4.5", .page_display = lcd_page_LIST1_T4_opositive_ACTIVE_PRE_5ST_energy},
    {.page = LCD_PAGE_LIST1_M, .coding = "3.8.0.5", .page_display = lcd_page_LIST1_positive_REACTIVE_PRE_5ST_energy},
    {.page = LCD_PAGE_LIST1_T1_POSI, .coding = "3.8.1.5", .page_display = lcd_page_LIST1_T1_positive_REACTIVE_PRE_5ST_energy},
    {.page = LCD_PAGE_LIST1_T2_POSI, .coding = "3.8.2.5", .page_display = lcd_page_LIST1_T2_positive_REACTIVE_PRE_5ST_energy},
    {.page = LCD_PAGE_LIST1_T3_POSI, .coding = "3.8.3.5", .page_display = lcd_page_LIST1_T3_positive_REACTIVE_PRE_5ST_energy},
    {.page = LCD_PAGE_LIST1_T4_POSI, .coding = "3.8.4.5", .page_display = lcd_page_LIST1_T4_positive_REACTIVE_PRE_5ST_energy},
    {.page = LCD_PAGE_LIST1_M, .coding = "4.8.0.5", .page_display = lcd_page_LIST1_opositive_REACTIVE_PRE_5ST_energy},
    {.page = LCD_PAGE_LIST1_T1_POSI, .coding = "4.8.1.5", .page_display = lcd_page_LIST1_T1_opositive_REACTIVE_PRE_5ST_energy},
    {.page = LCD_PAGE_LIST1_T2_POSI, .coding = "4.8.2.5", .page_display = lcd_page_LIST1_T2_opositive_REACTIVE_PRE_5ST_energy},
    {.page = LCD_PAGE_LIST1_T3_POSI, .coding = "4.8.3.5", .page_display = lcd_page_LIST1_T3_opositive_REACTIVE_PRE_5ST_energy},
    {.page = LCD_PAGE_LIST1_T4_POSI, .coding = "4.8.4.5", .page_display = lcd_page_LIST1_T4_opositive_REACTIVE_PRE_5ST_energy},

    {.page = LCD_PAGE_LIST1_M, .coding = "1.8.0.6", .page_display = lcd_page_LIST1_positive_ACTIVE_PRE_6ST_energy},
    {.page = LCD_PAGE_LIST1_T1_POSI, .coding = "1.8.1.6", .page_display = lcd_page_LIST1_T1_positive_ACTIVE_PRE_6ST_energy},
    {.page = LCD_PAGE_LIST1_T2_POSI, .coding = "1.8.2.6", .page_display = lcd_page_LIST1_T2_positive_ACTIVE_PRE_6ST_energy},
    {.page = LCD_PAGE_LIST1_T3_POSI, .coding = "1.8.3.6", .page_display = lcd_page_LIST1_T3_positive_ACTIVE_PRE_6ST_energy},
    {.page = LCD_PAGE_LIST1_T4_POSI, .coding = "1.8.4.6", .page_display = lcd_page_LIST1_T4_positive_ACTIVE_PRE_6ST_energy},
    {.page = LCD_PAGE_LIST1_M, .coding = "2.8.0.6", .page_display = lcd_page_LIST1_opositive_ACTIVE_PRE_6ST_energy},
    {.page = LCD_PAGE_LIST1_T1_POSI, .coding = "2.8.1.6", .page_display = lcd_page_LIST1_T1_opositive_ACTIVE_PRE_6ST_energy},
    {.page = LCD_PAGE_LIST1_T2_POSI, .coding = "2.8.2.6", .page_display = lcd_page_LIST1_T2_opositive_ACTIVE_PRE_6ST_energy},
    {.page = LCD_PAGE_LIST1_T3_POSI, .coding = "2.8.3.6", .page_display = lcd_page_LIST1_T3_opositive_ACTIVE_PRE_6ST_energy},
    {.page = LCD_PAGE_LIST1_T4_POSI, .coding = "2.8.4.6", .page_display = lcd_page_LIST1_T4_opositive_ACTIVE_PRE_6ST_energy},
    {.page = LCD_PAGE_LIST1_M, .coding = "3.8.0.6", .page_display = lcd_page_LIST1_positive_REACTIVE_PRE_6ST_energy},
    {.page = LCD_PAGE_LIST1_T1_POSI, .coding = "3.8.1.6", .page_display = lcd_page_LIST1_T1_positive_REACTIVE_PRE_6ST_energy},
    {.page = LCD_PAGE_LIST1_T2_POSI, .coding = "3.8.2.6", .page_display = lcd_page_LIST1_T2_positive_REACTIVE_PRE_6ST_energy},
    {.page = LCD_PAGE_LIST1_T3_POSI, .coding = "3.8.3.6", .page_display = lcd_page_LIST1_T3_positive_REACTIVE_PRE_6ST_energy},
    {.page = LCD_PAGE_LIST1_T4_POSI, .coding = "3.8.4.6", .page_display = lcd_page_LIST1_T4_positive_REACTIVE_PRE_6ST_energy},
    {.page = LCD_PAGE_LIST1_M, .coding = "4.8.0.6", .page_display = lcd_page_LIST1_opositive_REACTIVE_PRE_6ST_energy},
    {.page = LCD_PAGE_LIST1_T1_POSI, .coding = "4.8.1.6", .page_display = lcd_page_LIST1_T1_opositive_REACTIVE_PRE_6ST_energy},
    {.page = LCD_PAGE_LIST1_T2_POSI, .coding = "4.8.2.6", .page_display = lcd_page_LIST1_T2_opositive_REACTIVE_PRE_6ST_energy},
    {.page = LCD_PAGE_LIST1_T3_POSI, .coding = "4.8.3.6", .page_display = lcd_page_LIST1_T3_opositive_REACTIVE_PRE_6ST_energy},
    {.page = LCD_PAGE_LIST1_T4_POSI, .coding = "4.8.4.6", .page_display = lcd_page_LIST1_T4_opositive_REACTIVE_PRE_6ST_energy},



    //history max demand
    {.page = LCD_PAGE_LIST1_MD, .coding = "1.6.0.1", .page_display = lcd_page_positive_active_MD_PRE_1ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "1.6.0.1", .page_display = lcd_page_positive_active_MD_PRE_1ST_DATE},
    {.page = LCD_PAGE_LIST1_MD, .coding = "1.6.1.1", .page_display = lcd_page_LIST2_T1_positive_active_MD_PRE_1ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "1.6.1.1", .page_display = lcd_page_LIST2_T1_positive_active_MD_PRE_1ST_DATE},
    {.page = LCD_PAGE_LIST1_MD, .coding = "1.6.2.1", .page_display = lcd_page_LIST2_T2_positive_active_MD_PRE_1ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "1.6.2.1", .page_display = lcd_page_LIST2_T2_positive_active_MD_PRE_1ST_DATE},
    {.page = LCD_PAGE_LIST1_MD, .coding = "1.6.3.1", .page_display = lcd_page_LIST2_T3_positive_active_MD_PRE_1ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "1.6.3.1", .page_display = lcd_page_LIST2_T3_positive_active_MD_PRE_1ST_DATE},
    {.page = LCD_PAGE_LIST1_MD, .coding = "1.6.4.1", .page_display = lcd_page_LIST2_T4_positive_active_MD_PRE_1ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "1.6.4.1", .page_display = lcd_page_LIST2_T4_positive_active_MD_PRE_1ST_DATE},

    {.page = LCD_PAGE_LIST1_MD, .coding = "2.6.0.1", .page_display = lcd_page_opositive_active_MD_PRE_1ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "2.6.0.1", .page_display = lcd_page_opositive_active_MD_PRE_1ST_DATE},
    {.page = LCD_PAGE_LIST1_MD, .coding = "2.6.1.1", .page_display = lcd_page_LIST2_T1_opositive_active_MD_PRE_1ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "2.6.1.1", .page_display = lcd_page_LIST2_T1_opositive_active_MD_PRE_1ST_DATE},
    {.page = LCD_PAGE_LIST1_MD, .coding = "2.6.2.1", .page_display = lcd_page_LIST2_T2_opositive_active_MD_PRE_1ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "2.6.2.1", .page_display = lcd_page_LIST2_T2_opositive_active_MD_PRE_1ST_DATE},
    {.page = LCD_PAGE_LIST1_MD, .coding = "2.6.3.1", .page_display = lcd_page_LIST2_T3_opositive_active_MD_PRE_1ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "2.6.3.1", .page_display = lcd_page_LIST2_T3_opositive_active_MD_PRE_1ST_DATE},
    {.page = LCD_PAGE_LIST1_MD, .coding = "2.6.4.1", .page_display = lcd_page_LIST2_T4_opositive_active_MD_PRE_1ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "2.6.4.1", .page_display = lcd_page_LIST2_T4_opositive_active_MD_PRE_1ST_DATE},


    {.page = LCD_PAGE_LIST1_MD, .coding = "3.6.0.1", .page_display = lcd_page_positive_reactive_MD_PRE_1ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "3.6.0.1", .page_display = lcd_page_positive_reactive_MD_PRE_1ST_DATE},
    {.page = LCD_PAGE_LIST1_MD, .coding = "3.6.1.1", .page_display = lcd_page_LIST2_T1_positive_reactive_MD_PRE_1ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "3.6.1.1", .page_display = lcd_page_LIST2_T1_positive_reactive_MD_PRE_1ST_DATE},
    {.page = LCD_PAGE_LIST1_MD, .coding = "3.6.2.1", .page_display = lcd_page_LIST2_T2_positive_reactive_MD_PRE_1ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "3.6.2.1", .page_display = lcd_page_LIST2_T2_positive_reactive_MD_PRE_1ST_DATE},
    {.page = LCD_PAGE_LIST1_MD, .coding = "3.6.3.1", .page_display = lcd_page_LIST2_T3_positive_reactive_MD_PRE_1ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "3.6.3.1", .page_display = lcd_page_LIST2_T3_positive_reactive_MD_PRE_1ST_DATE},
    {.page = LCD_PAGE_LIST1_MD, .coding = "3.6.4.1", .page_display = lcd_page_LIST2_T4_positive_reactive_MD_PRE_1ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "3.6.4.1", .page_display = lcd_page_LIST2_T4_positive_reactive_MD_PRE_1ST_DATE},


    {.page = LCD_PAGE_LIST1_MD, .coding = "4.6.0.1", .page_display = lcd_page_opositive_reactive_MD_PRE_1ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "4.6.0.1", .page_display = lcd_page_opositive_reactive_MD_PRE_1ST_DATE},
    {.page = LCD_PAGE_LIST1_MD, .coding = "4.6.1.1", .page_display = lcd_page_LIST2_T1_opositive_reactive_MD_PRE_1ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "4.6.1.1", .page_display = lcd_page_LIST2_T1_opositive_reactive_MD_PRE_1ST_DATE},
    {.page = LCD_PAGE_LIST1_MD, .coding = "4.6.2.1", .page_display = lcd_page_LIST2_T2_opositive_reactive_MD_PRE_1ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "4.6.2.1", .page_display = lcd_page_LIST2_T2_opositive_reactive_MD_PRE_1ST_DATE},
    {.page = LCD_PAGE_LIST1_MD, .coding = "4.6.3.1", .page_display = lcd_page_LIST2_T3_opositive_reactive_MD_PRE_1ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "4.6.3.1", .page_display = lcd_page_LIST2_T3_opositive_reactive_MD_PRE_1ST_DATE},
    {.page = LCD_PAGE_LIST1_MD, .coding = "4.6.4.1", .page_display = lcd_page_LIST2_T4_opositive_reactive_MD_PRE_1ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "4.6.4.1", .page_display = lcd_page_LIST2_T4_opositive_reactive_MD_PRE_1ST_DATE},

    {.page = LCD_PAGE_LIST1_MD, .coding = "1.6.0.2", .page_display = lcd_page_positive_active_MD_PRE_2ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "1.6.0.2", .page_display = lcd_page_positive_active_MD_PRE_2ST_TIME},
    {.page = LCD_PAGE_LIST1_MD, .coding = "1.6.1.2", .page_display = lcd_page_LIST2_T1_positive_active_MD_PRE_2ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "1.6.1.2", .page_display = lcd_page_LIST2_T1_positive_active_MD_PRE_2ST_TIME},
    {.page = LCD_PAGE_LIST1_MD, .coding = "1.6.2.2", .page_display = lcd_page_LIST2_T2_positive_active_MD_PRE_2ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "1.6.2.2", .page_display = lcd_page_LIST2_T2_positive_active_MD_PRE_2ST_TIME},
    {.page = LCD_PAGE_LIST1_MD, .coding = "1.6.3.2", .page_display = lcd_page_LIST2_T3_positive_active_MD_PRE_2ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "1.6.3.2", .page_display = lcd_page_LIST2_T3_positive_active_MD_PRE_2ST_TIME},
    {.page = LCD_PAGE_LIST1_MD, .coding = "1.6.4.2", .page_display = lcd_page_LIST2_T4_positive_active_MD_PRE_2ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "1.6.4.2", .page_display = lcd_page_LIST2_T4_positive_active_MD_PRE_2ST_TIME},

    {.page = LCD_PAGE_LIST1_MD, .coding = "2.6.0.2", .page_display = lcd_page_opositive_active_MD_PRE_2ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "2.6.0.2", .page_display = lcd_page_opositive_active_MD_PRE_2ST_TIME},
    {.page = LCD_PAGE_LIST1_MD, .coding = "2.6.1.2", .page_display = lcd_page_LIST2_T1_opositive_active_MD_PRE_2ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "2.6.1.2", .page_display = lcd_page_LIST2_T1_opositive_active_MD_PRE_2ST_TIME},
    {.page = LCD_PAGE_LIST1_MD, .coding = "2.6.2.2", .page_display = lcd_page_LIST2_T2_opositive_active_MD_PRE_2ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "2.6.2.2", .page_display = lcd_page_LIST2_T2_opositive_active_MD_PRE_2ST_TIME},
    {.page = LCD_PAGE_LIST1_MD, .coding = "2.6.3.2", .page_display = lcd_page_LIST2_T3_opositive_active_MD_PRE_2ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "2.6.3.2", .page_display = lcd_page_LIST2_T3_opositive_active_MD_PRE_2ST_TIME},
    {.page = LCD_PAGE_LIST1_MD, .coding = "2.6.4.2", .page_display = lcd_page_LIST2_T4_opositive_active_MD_PRE_2ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "2.6.4.2", .page_display = lcd_page_LIST2_T4_opositive_active_MD_PRE_2ST_TIME},


    {.page = LCD_PAGE_LIST1_MD, .coding = "3.6.0.2", .page_display = lcd_page_positive_reactive_MD_PRE_2ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "3.6.0.2", .page_display = lcd_page_positive_reactive_MD_PRE_2ST_TIME},
    {.page = LCD_PAGE_LIST1_MD, .coding = "3.6.1.2", .page_display = lcd_page_LIST2_T1_positive_reactive_MD_PRE_2ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "3.6.1.2", .page_display = lcd_page_LIST2_T1_positive_reactive_MD_PRE_2ST_TIME},
    {.page = LCD_PAGE_LIST1_MD, .coding = "3.6.2.2", .page_display = lcd_page_LIST2_T2_positive_reactive_MD_PRE_2ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "3.6.2.2", .page_display = lcd_page_LIST2_T2_positive_reactive_MD_PRE_2ST_TIME},
    {.page = LCD_PAGE_LIST1_MD, .coding = "3.6.3.2", .page_display = lcd_page_LIST2_T3_positive_reactive_MD_PRE_2ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "3.6.3.2", .page_display = lcd_page_LIST2_T3_positive_reactive_MD_PRE_2ST_TIME},
    {.page = LCD_PAGE_LIST1_MD, .coding = "3.6.4.2", .page_display = lcd_page_LIST2_T4_positive_reactive_MD_PRE_2ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "3.6.4.2", .page_display = lcd_page_LIST2_T4_positive_reactive_MD_PRE_2ST_TIME},

    {.page = LCD_PAGE_LIST1_MD, .coding = "4.6.0.2", .page_display = lcd_page_opositive_reactive_MD_PRE_2ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "4.6.0.2", .page_display = lcd_page_opositive_reactive_MD_PRE_2ST_TIME},
    {.page = LCD_PAGE_LIST1_MD, .coding = "4.6.1.2", .page_display = lcd_page_LIST2_T1_opositive_reactive_MD_PRE_2ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "4.6.1.2", .page_display = lcd_page_LIST2_T1_opositive_reactive_MD_PRE_2ST_TIME},
    {.page = LCD_PAGE_LIST1_MD, .coding = "4.6.2.2", .page_display = lcd_page_LIST2_T2_opositive_reactive_MD_PRE_2ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "4.6.2.2", .page_display = lcd_page_LIST2_T2_opositive_reactive_MD_PRE_2ST_TIME},
    {.page = LCD_PAGE_LIST1_MD, .coding = "4.6.3.2", .page_display = lcd_page_LIST2_T3_opositive_reactive_MD_PRE_2ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "4.6.3.2", .page_display = lcd_page_LIST2_T3_opositive_reactive_MD_PRE_2ST_TIME},
    {.page = LCD_PAGE_LIST1_MD, .coding = "4.6.4.2", .page_display = lcd_page_LIST2_T4_opositive_reactive_MD_PRE_2ST_DATA},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "4.6.4.2", .page_display = lcd_page_LIST2_T4_opositive_reactive_MD_PRE_2ST_TIME},

    {.page = LCD_PAGE_LIST1_M, .coding = "15.8.1", .page_display = lcd_page_LIST1_TOTAL_energy_rate1},
    {.page = LCD_PAGE_LIST1_M, .coding = "15.8.2", .page_display = lcd_page_LIST1_TOTAL_energy_rate2},
    {.page = LCD_PAGE_LIST1_M, .coding = "15.8.3", .page_display = lcd_page_LIST1_TOTAL_energy_rate3},
    //{.page = LCD_PAGE_LIST1_M, .coding = "15.8.4", .page_display = lcd_page_LIST1_TOTAL_energy_rate4},


    {.page = LCD_PAGE_LIST1_M, .coding = "5.8.0", .page_display = lcd_page_LIST1_energy_QI},
    {.page = LCD_PAGE_LIST1_T1_POSI, .coding = "5.8.1", .page_display = lcd_page_LIST1_energy_rate1_QI},
    {.page = LCD_PAGE_LIST1_T2_POSI, .coding = "5.8.2", .page_display = lcd_page_LIST1_energy_rate2_QI},
    {.page = LCD_PAGE_LIST1_T3_POSI, .coding = "5.8.3", .page_display = lcd_page_LIST1_energy_rate3_QI},
    //{.page = LCD_PAGE_LIST1_T4_POSI, .coding = "5.8.4", .page_display = lcd_page_LIST1_energy_rate4_QI},

    {.page = LCD_PAGE_LIST1_M, .coding = "6.8.0", .page_display = lcd_page_LIST1_energy_QII},
    {.page = LCD_PAGE_LIST1_T1_POSI, .coding = "6.8.1", .page_display = lcd_page_LIST1_energy_rate1_QII},
    {.page = LCD_PAGE_LIST1_T2_POSI, .coding = "6.8.2", .page_display = lcd_page_LIST1_energy_rate2_QII},
    {.page = LCD_PAGE_LIST1_T3_POSI, .coding = "6.8.3", .page_display = lcd_page_LIST1_energy_rate3_QII},
    //{.page = LCD_PAGE_LIST1_T4_POSI, .coding = "6.8.4", .page_display = lcd_page_LIST1_energy_rate4_QII},

    {.page = LCD_PAGE_LIST1_M, .coding = "7.8.0", .page_display = lcd_page_LIST1_energy_QIII},
    {.page = LCD_PAGE_LIST1_T1_POSI, .coding = "7.8.1", .page_display = lcd_page_LIST1_energy_rate1_QIII},
    {.page = LCD_PAGE_LIST1_T2_POSI, .coding = "7.8.2", .page_display = lcd_page_LIST1_energy_rate2_QIII},
    {.page = LCD_PAGE_LIST1_T3_POSI, .coding = "7.8.3", .page_display = lcd_page_LIST1_energy_rate3_QIII},
    //{.page = LCD_PAGE_LIST1_T4_POSI, .coding = "7.8.4", .page_display = lcd_page_LIST1_energy_rate4_QIII},

    {.page = LCD_PAGE_LIST1_M, .coding = "8.8.0", .page_display = lcd_page_LIST1_energy_QIV},
    {.page = LCD_PAGE_LIST1_T1_POSI, .coding = "8.8.1", .page_display = lcd_page_LIST1_energy_rate1_QIV},
    {.page = LCD_PAGE_LIST1_T2_POSI, .coding = "8.8.2", .page_display = lcd_page_LIST1_energy_rate2_QIV},
    {.page = LCD_PAGE_LIST1_T3_POSI, .coding = "8.8.3", .page_display = lcd_page_LIST1_energy_rate3_QIV},

    {.page = LCD_PAGE_LIST1_T4_POSI, .coding = "15.8.0.1", .page_display = lcd_page_LIST1_PRE_HISTORY_TOTAL_energy},

    {.page = LCD_PAGE_LIST1_T1_POSI, .coding = "5.8.0.1", .page_display = lcd_page_LIST1_histoty_1ST_energy_QI},
    {.page = LCD_PAGE_LIST1_T2_POSI, .coding = "6.8.0.1", .page_display = lcd_page_LIST1_histoty_1ST_energy_QII},
    {.page = LCD_PAGE_LIST1_T3_POSI, .coding = "7.8.0.1", .page_display = lcd_page_LIST1_histoty_1ST_energy_QIII},
    {.page = LCD_PAGE_LIST1_T4_POSI, .coding = "8.8.0.1", .page_display = lcd_page_LIST1_histoty_1ST_energy_QIV},

    {.page = LCD_PAGE_LIST1_T4_POSI, .coding = "1.6.0", .page_display = lcd_page_positive_active_MD_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "1.6.1", .page_display = lcd_page_LIST2_T1_positive_active_MD_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "1.6.2", .page_display = lcd_page_LIST2_T2_positive_active_MD_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "1.6.3", .page_display = lcd_page_LIST2_T3_positive_active_MD_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "1.6.4", .page_display = lcd_page_LIST2_T4_positive_active_MD_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "2.6.0", .page_display = lcd_page_opositive_active_MD_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "2.6.1", .page_display = lcd_page_LIST2_T1_opositive_active_MD_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "2.6.2", .page_display = lcd_page_LIST2_T2_opositive_active_MD_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "2.6.3", .page_display = lcd_page_LIST2_T3_opositive_active_MD_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "2.6.4", .page_display = lcd_page_LIST2_T4_opositive_active_MD_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "3.6.0", .page_display = lcd_page_positive_reactive_MD_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "3.6.1", .page_display = lcd_page_LIST2_T1_positive_reactive_MD_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "3.6.2", .page_display = lcd_page_LIST2_T2_positive_reactive_MD_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "3.6.3", .page_display = lcd_page_LIST2_T3_positive_reactive_MD_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "3.6.4", .page_display = lcd_page_LIST2_T4_positive_reactive_MD_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "4.6.0", .page_display = lcd_page_opositive_reactive_MD_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "4.6.1", .page_display = lcd_page_LIST2_T1_opositive_reactive_MD_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "4.6.2", .page_display = lcd_page_LIST2_T2_opositive_reactive_MD_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "4.6.3", .page_display = lcd_page_LIST2_T3_opositive_reactive_MD_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "4.6.4", .page_display = lcd_page_LIST2_T4_opositive_reactive_MD_TIME},


    //history max demand_TIME
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "1.6.0.1", .page_display = lcd_page_positive_active_MD_PRE_1ST_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "1.6.1.1", .page_display = lcd_page_LIST2_T1_positive_active_MD_PRE_1ST_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "1.6.2.1", .page_display = lcd_page_LIST2_T2_positive_active_MD_PRE_1ST_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "1.6.3.1", .page_display = lcd_page_LIST2_T3_positive_active_MD_PRE_1ST_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "1.6.4.1", .page_display = lcd_page_LIST2_T4_positive_active_MD_PRE_1ST_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "2.6.0.1", .page_display = lcd_page_opositive_active_MD_PRE_1ST_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "2.6.1.1", .page_display = lcd_page_LIST2_T1_opositive_active_MD_PRE_1ST_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "2.6.2.1", .page_display = lcd_page_LIST2_T2_opositive_active_MD_PRE_1ST_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "2.6.3.1", .page_display = lcd_page_LIST2_T3_opositive_active_MD_PRE_1ST_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "2.6.4.1", .page_display = lcd_page_LIST2_T4_opositive_active_MD_PRE_1ST_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "3.6.0.1", .page_display = lcd_page_positive_reactive_MD_PRE_1ST_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "3.6.1.1", .page_display = lcd_page_LIST2_T1_positive_reactive_MD_PRE_1ST_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "3.6.2.1", .page_display = lcd_page_LIST2_T2_positive_reactive_MD_PRE_1ST_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "3.6.3.1", .page_display = lcd_page_LIST2_T3_positive_reactive_MD_PRE_1ST_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "3.6.4.1", .page_display = lcd_page_LIST2_T4_positive_reactive_MD_PRE_1ST_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "4.6.0.1", .page_display = lcd_page_opositive_reactive_MD_PRE_1ST_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "4.6.1.1", .page_display = lcd_page_LIST2_T1_opositive_reactive_MD_PRE_1ST_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "4.6.2.1", .page_display = lcd_page_LIST2_T2_opositive_reactive_MD_PRE_1ST_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "4.6.3.1", .page_display = lcd_page_LIST2_T3_opositive_reactive_MD_PRE_1ST_TIME},
    {.page = LCD_PAGE_LIST1_MD_TIME, .coding = "4.6.4.1", .page_display = lcd_page_LIST2_T4_opositive_reactive_MD_PRE_1ST_TIME},


};

const lcd_page_fun_t NEW_LCD_PAGE_COLLECTIONS[347];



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





//const char* lcd_target_coding_values[100] = {0};
//void screen_page_code_add(int* code_index, uint8_t *configure_data)
//{

//    WDT_Clear();
//    // 提取低四位
//    uint8_t low_nibble0 = configure_data[8] & 0x0F; // 0x05
//    uint8_t low_nibble1 = (configure_data[9] & 0xF0) >> 4; // 0x02
//    uint8_t low_nibble2 = configure_data[9] & 0x0F; // 0x02
//    uint8_t low_nibble3 = configure_data[11] & 0x0F; // 0x02
//    uint8_t low_nibble4 = configure_data[13] & 0x0F; // 0x05
//    uint8_t low_nibble5 = (configure_data[15] & 0xF0) >> 4; // 0x05
//    uint8_t low_nibble6 = configure_data[15] & 0x0F; // 0x05
//    uint8_t low_nibble7 = configure_data[17] & 0x0F; // 0x05

//    // 拼接低四位
//    uint32_t scroll_configure_combined = (low_nibble0 << 28) | (low_nibble1 << 24) | (low_nibble2 << 20) | (low_nibble3 << 16) | (low_nibble4 << 12) | (low_nibble5 << 8) | (low_nibble6 << 4) | low_nibble7;

//    switch(scroll_configure_combined)
//    {
//        case 0x0B180C62:
//        {
//            target_coding_values[(* code_index)] = "1.8.0";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B181C62:
//        {
//            target_coding_values[(* code_index)] = "1.8.1";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B182C62:
//        {
//            target_coding_values[(* code_index)] = "1.8.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B183C62:
//        {
//            target_coding_values[(* code_index)] = "1.8.3";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B184C62:
//        {
//            target_coding_values[(* code_index)] = "1.8.4";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B280C62:
//        {
//            target_coding_values[(* code_index)] = "2.8.0";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B281C62:
//        {
//            target_coding_values[(* code_index)] = "2.8.1";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B282C62:
//        {
//            target_coding_values[(* code_index)] = "2.8.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B283C62:
//        {
//            target_coding_values[(* code_index)] = "2.8.3";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B284C62:
//        {
//            target_coding_values[(* code_index)] = "2.8.4";
//            (* code_index)++;

//        }
//        break;

//        case 0x03380C62:
//        {
//            target_coding_values[(* code_index)] = "3.8.0";
//            (* code_index)++;

//        }
//        break;

//        case 0x03381C62:
//        {
//            target_coding_values[(* code_index)] = "3.8.1";
//            (* code_index)++;

//        }
//        break;

//        case 0x03382C62:
//        {
//            target_coding_values[(* code_index)] = "3.8.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x03383C62:
//        {
//            target_coding_values[(* code_index)] = "3.8.3";
//            (* code_index)++;

//        }
//        break;

//        case 0x03384C62:
//        {
//            target_coding_values[(* code_index)] = "3.8.4";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B480C62:
//        {
//            target_coding_values[(* code_index)] = "4.8.0";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B481C62:
//        {
//            target_coding_values[(* code_index)] = "4.8.1";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B482C62:
//        {
//            target_coding_values[(* code_index)] = "4.8.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B483C62:
//        {
//            target_coding_values[(* code_index)] = "4.8.3";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B484C62:
//        {
//            target_coding_values[(* code_index)] = "4.8.4";
//            (* code_index)++;

//        }
//        break;

//        case 0x0C680C62:
//        {
//            target_coding_values[(* code_index)] = "15.8.0";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B160C62:
//        {
//            target_coding_values[(* code_index)] = "1.6.0.45.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B160C65:
//        {
//            target_coding_values[(* code_index)] = "1.6.0.45.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B161C62:
//        {
//            target_coding_values[(* code_index)] = "1.6.1.45.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B161C65:
//        {
//            target_coding_values[(* code_index)] = "1.6.1.45.5";
//            (* code_index)++;

//        }

//        break;

//        case 0x0B162C62:
//        {
//            target_coding_values[(* code_index)] = "1.6.2.45.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B162C65:
//        {
//            target_coding_values[(* code_index)] = "1.6.2.45.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B163C62:
//        {
//            target_coding_values[(* code_index)] = "1.6.3.45.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B163C65:
//        {
//            target_coding_values[(* code_index)] = "1.6.3.45.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B164C62:
//        {
//            target_coding_values[(* code_index)] = "1.6.4.45.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B164C65:
//        {
//            target_coding_values[(* code_index)] = "1.6.4.45.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B260C62:
//        {
//            target_coding_values[(* code_index)] = "2.6.0.45.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B260C65:
//        {
//            target_coding_values[(* code_index)] = "2.6.0.45.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B261C62:
//        {
//            target_coding_values[(* code_index)] = "2.6.1.45.2";
//            (* code_index)++;

//        }

//        break;

//        case 0x0B261C65:
//        {
//            target_coding_values[(* code_index)] = "2.6.1.45.5";
//            (* code_index)++;

//        }

//        break;

//        case 0x0B262C62:
//        {
//            target_coding_values[(* code_index)] = "2.6.2.45.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B262C65:
//        {
//            target_coding_values[(* code_index)] = "2.6.2.45.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B263C62:
//        {
//            target_coding_values[(* code_index)] = "2.6.3.45.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B263C65:
//        {
//            target_coding_values[(* code_index)] = "2.6.3.45.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B264C62:
//        {
//            target_coding_values[(* code_index)] = "2.6.4.45.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B264C65:
//        {
//            target_coding_values[(* code_index)] = "2.6.4.45.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x03360C62:
//        {
//            target_coding_values[(* code_index)] = "3.6.0.45.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x03360C65:
//        {
//            target_coding_values[(* code_index)] = "3.6.0.45.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x03361C62:
//        {
//            target_coding_values[(* code_index)] = "3.6.1.45.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x03361C65:
//        {
//            target_coding_values[(* code_index)] = "3.6.1.45.5";
//            (* code_index)++;

//        }

//        break;

//        case 0x03362C62:
//        {
//            target_coding_values[(* code_index)] = "3.6.2.45.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x03362C65:
//        {
//            target_coding_values[(* code_index)] = "3.6.2.45.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x03363C62:
//        {
//            target_coding_values[(* code_index)] = "3.6.3.45.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x03363C65:
//        {
//            target_coding_values[(* code_index)] = "3.6.3.45.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x03364C62:
//        {
//            target_coding_values[(* code_index)] = "3.6.4.45.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x03364C65:
//        {
//            target_coding_values[(* code_index)] = "3.6.4.45.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B460C62:
//        {
//            target_coding_values[(* code_index)] = "4.6.0.45.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B460C65:
//        {
//            target_coding_values[(* code_index)] = "4.6.0.45.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B461C62:
//        {
//            target_coding_values[(* code_index)] = "4.6.1.45.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B461C65:
//        {
//            target_coding_values[(* code_index)] = "4.6.1.45.5";
//            (* code_index)++;

//        }

//        break;

//        case 0x0B462C62:
//        {
//            target_coding_values[(* code_index)] = "4.6.2.45.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B462C65:
//        {
//            target_coding_values[(* code_index)] = "4.6.2.45.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B463C62:
//        {
//            target_coding_values[(* code_index)] = "4.6.3.45.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B463C65:
//        {
//            target_coding_values[(* code_index)] = "4.6.3.45.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B464C62:
//        {
//            target_coding_values[(* code_index)] = "4.6.4.45.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B464C65:
//        {
//            target_coding_values[(* code_index)] = "4.6.4.45.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x03020C62:
//        {
//            target_coding_values[(* code_index)] = "0.2.0";
//            (* code_index)++;

//        }
//        break;

//        case 0x63010C62:
//        {
//            target_coding_values[(* code_index)] = "96.1.0";
//            (* code_index)++;

//        }
//        break;

//        case 0x63020C62:
//        {
//            target_coding_values[(* code_index)] = "96.2.0";
//            (* code_index)++;

//        }
//        break;

//        case 0x03091C62:
//        {
//            target_coding_values[(* code_index)] = "0.9.1";
//            (* code_index)++;

//        }
//        break;

//        case 0x03092C62:
//        {
//            target_coding_values[(* code_index)] = "0.9.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x04470C62:
//        {
//            target_coding_values[(* code_index)] = "13.7.0";
//            (* code_index)++;

//        }
//        break;

//        case 0x0C570C62:
//        {
//            target_coding_values[(* code_index)] = "14.7.0";
//            (* code_index)++;

//        }
//        break;

//        case 0x1C670C62:
//        {
//            target_coding_values[(* code_index)] = "31.7.0";
//            (* code_index)++;

//        }
//        break;

//        case 0x33370C62:
//        {
//            target_coding_values[(* code_index)] = "51.7.0";
//            (* code_index)++;

//        }
//        break;

//        case 0x4B770C62:
//        {
//            target_coding_values[(* code_index)] = "71.7.0";
//            (* code_index)++;

//        }
//        break;

//        case 0x23070C62:
//        {
//            target_coding_values[(* code_index)] = "32.7.0";
//            (* code_index)++;

//        }
//        break;

//        case 0x3B470C62:
//        {
//            target_coding_values[(* code_index)] = "52.7.0";
//            (* code_index)++;

//        }
//        break;

//        case 0x4B870C62:
//        {
//            target_coding_values[(* code_index)] = "72.7.0";
//            (* code_index)++;

//        }
//        break;

//        case 0x2B170C62:
//        {
//            target_coding_values[(* code_index)] = "33.7.0";
//            (* code_index)++;

//        }
//        break;

//        case 0x33570C62:
//        {
//            target_coding_values[(* code_index)] = "53.7.0";
//            (* code_index)++;

//        }
//        break;

//        case 0x43970C62:
//        {
//            target_coding_values[(* code_index)] = "73.7.0";
//            (* code_index)++;

//        }
//        break;

//        case 0x0C670C62:
//        {
//            target_coding_values[(* code_index)] = "15.7.0";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B170C62:
//        {
//            target_coding_values[(* code_index)] = "1.7.0";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B270C62:
//        {
//            target_coding_values[(* code_index)] = "2.7.0";
//            (* code_index)++;

//        }
//        break;

//        case 0x03370C62:
//        {
//            target_coding_values[(* code_index)] = "3.7.0";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B470C62:
//        {
//            target_coding_values[(* code_index)] = "4.7.0";
//            (* code_index)++;

//        }
//        break;

//        case 0x63063C62:
//        {
//            target_coding_values[(* code_index)] = "96.6.3";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B180352:
//        {
//            target_coding_values[(* code_index)] = "1.8.0.1";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B181352:
//        {
//            target_coding_values[(* code_index)] = "1.8.1.1";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B182352:
//        {
//            target_coding_values[(* code_index)] = "1.8.2.1";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B183352:
//        {
//            target_coding_values[(* code_index)] = "1.8.3.1";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B184352:
//        {
//            target_coding_values[(* code_index)] = "1.8.4.1";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B280352:
//        {
//            target_coding_values[(* code_index)] = "2.8.0.1";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B281352:
//        {
//            target_coding_values[(* code_index)] = "2.8.1.1";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B282352:
//        {
//            target_coding_values[(* code_index)] = "2.8.2.1";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B283352:
//        {
//            target_coding_values[(* code_index)] = "2.8.3.1";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B284352:
//        {
//            target_coding_values[(* code_index)] = "2.8.4.1";
//            (* code_index)++;

//        }
//        break;

//        case 0x03380352:
//        {
//            target_coding_values[(* code_index)] = "3.8.0.1";
//            (* code_index)++;

//        }
//        break;

//        case 0x03381352:
//        {
//            target_coding_values[(* code_index)] = "3.8.1.1";
//            (* code_index)++;

//        }
//        break;

//        case 0x03382352:
//        {
//            target_coding_values[(* code_index)] = "3.8.2.1";
//            (* code_index)++;

//        }
//        break;

//        case 0x03383352:
//        {
//            target_coding_values[(* code_index)] = "3.8.3.1";
//            (* code_index)++;

//        }
//        break;

//        case 0x03384352:
//        {
//            target_coding_values[(* code_index)] = "3.8.4.1";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B480352:
//        {
//            target_coding_values[(* code_index)] = "4.8.0.1";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B481352:
//        {
//            target_coding_values[(* code_index)] = "4.8.1.1";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B482352:
//        {
//            target_coding_values[(* code_index)] = "4.8.2.1";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B483352:
//        {
//            target_coding_values[(* code_index)] = "4.8.3.1";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B484352:
//        {
//            target_coding_values[(* code_index)] = "4.8.4.1";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B180362:
//        {
//            target_coding_values[(* code_index)] = "1.8.0.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B181362:
//        {
//            target_coding_values[(* code_index)] = "1.8.1.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B182362:
//        {
//            target_coding_values[(* code_index)] = "1.8.2.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B183362:
//        {
//            target_coding_values[(* code_index)] = "1.8.3.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B184362:
//        {
//            target_coding_values[(* code_index)] = "1.8.4.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B280362:
//        {
//            target_coding_values[(* code_index)] = "2.8.0.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B281362:
//        {
//            target_coding_values[(* code_index)] = "2.8.1.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B282362:
//        {
//            target_coding_values[(* code_index)] = "2.8.2.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B283362:
//        {
//            target_coding_values[(* code_index)] = "2.8.3.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B284362:
//        {
//            target_coding_values[(* code_index)] = "2.8.4.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x03380362:
//        {
//            target_coding_values[(* code_index)] = "3.8.0.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x03381362:
//        {
//            target_coding_values[(* code_index)] = "3.8.1.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x03382362:
//        {
//            target_coding_values[(* code_index)] = "3.8.2.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x03383362:
//        {
//            target_coding_values[(* code_index)] = "3.8.3.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x03384362:
//        {
//            target_coding_values[(* code_index)] = "3.8.4.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B480362:
//        {
//            target_coding_values[(* code_index)] = "4.8.0.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B481362:
//        {
//            target_coding_values[(* code_index)] = "4.8.1.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B482362:
//        {
//            target_coding_values[(* code_index)] = "4.8.2.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B483362:
//        {
//            target_coding_values[(* code_index)] = "4.8.3.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B484362:
//        {
//            target_coding_values[(* code_index)] = "4.8.4.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B180372:
//        {
//            target_coding_values[(* code_index)] = "1.8.0.3";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B181372:
//        {
//            target_coding_values[(* code_index)] = "1.8.1.3";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B182372:
//        {
//            target_coding_values[(* code_index)] = "1.8.2.3";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B183372:
//        {
//            target_coding_values[(* code_index)] = "1.8.3.3";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B184372:
//        {
//            target_coding_values[(* code_index)] = "1.8.4.3";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B280372:
//        {
//            target_coding_values[(* code_index)] = "2.8.0.3";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B281372:
//        {
//            target_coding_values[(* code_index)] = "2.8.1.3";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B282372:
//        {
//            target_coding_values[(* code_index)] = "2.8.2.3";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B283372:
//        {
//            target_coding_values[(* code_index)] = "2.8.3.3";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B284372:
//        {
//            target_coding_values[(* code_index)] = "2.8.4.3";
//            (* code_index)++;

//        }
//        break;

//        case 0x03380372:
//        {
//            target_coding_values[(* code_index)] = "3.8.0.3";
//            (* code_index)++;

//        }
//        break;

//        case 0x03381372:
//        {
//            target_coding_values[(* code_index)] = "3.8.1.3";
//            (* code_index)++;

//        }
//        break;

//        case 0x03382372:
//        {
//            target_coding_values[(* code_index)] = "3.8.2.3";
//            (* code_index)++;

//        }
//        break;

//        case 0x03383372:
//        {
//            target_coding_values[(* code_index)] = "3.8.3.3";
//            (* code_index)++;

//        }
//        break;

//        case 0x03384372:
//        {
//            target_coding_values[(* code_index)] = "3.8.4.3";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B480372:
//        {
//            target_coding_values[(* code_index)] = "4.8.0.3";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B481372:
//        {
//            target_coding_values[(* code_index)] = "4.8.1.3";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B482372:
//        {
//            target_coding_values[(* code_index)] = "4.8.2.3";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B483372:
//        {
//            target_coding_values[(* code_index)] = "4.8.3.3";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B484372:
//        {
//            target_coding_values[(* code_index)] = "4.8.4.3";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B180382:
//        {
//            target_coding_values[(* code_index)] = "1.8.0.4";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B181382:
//        {
//            target_coding_values[(* code_index)] = "1.8.1.4";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B182382:
//        {
//            target_coding_values[(* code_index)] = "1.8.2.4";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B183382:
//        {
//            target_coding_values[(* code_index)] = "1.8.3.4";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B184382:
//        {
//            target_coding_values[(* code_index)] = "1.8.4.4";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B280382:
//        {
//            target_coding_values[(* code_index)] = "2.8.0.4";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B281382:
//        {
//            target_coding_values[(* code_index)] = "2.8.1.4";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B282382:
//        {
//            target_coding_values[(* code_index)] = "2.8.2.4";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B283382:
//        {
//            target_coding_values[(* code_index)] = "2.8.3.4";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B284382:
//        {
//            target_coding_values[(* code_index)] = "2.8.4.4";
//            (* code_index)++;

//        }
//        break;

//        case 0x03380382:
//        {
//            target_coding_values[(* code_index)] = "3.8.0.4";
//            (* code_index)++;

//        }
//        break;

//        case 0x03381382:
//        {
//            target_coding_values[(* code_index)] = "3.8.1.4";
//            (* code_index)++;

//        }
//        break;

//        case 0x03382382:
//        {
//            target_coding_values[(* code_index)] = "3.8.2.4";
//            (* code_index)++;

//        }
//        break;

//        case 0x03383382:
//        {
//            target_coding_values[(* code_index)] = "3.8.3.4";
//            (* code_index)++;

//        }
//        break;

//        case 0x03384382:
//        {
//            target_coding_values[(* code_index)] = "3.8.4.4";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B480382:
//        {
//            target_coding_values[(* code_index)] = "4.8.0.4";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B481382:
//        {
//            target_coding_values[(* code_index)] = "4.8.1.4";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B482382:
//        {
//            target_coding_values[(* code_index)] = "4.8.2.4";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B483382:
//        {
//            target_coding_values[(* code_index)] = "4.8.3.4";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B484382:
//        {
//            target_coding_values[(* code_index)] = "4.8.4.4";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B180392:
//        {
//            target_coding_values[(* code_index)] = "1.8.0.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B181392:
//        {
//            target_coding_values[(* code_index)] = "1.8.1.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B182392:
//        {
//            target_coding_values[(* code_index)] = "1.8.2.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B183392:
//        {
//            target_coding_values[(* code_index)] = "1.8.3.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B184392:
//        {
//            target_coding_values[(* code_index)] = "1.8.4.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B280392:
//        {
//            target_coding_values[(* code_index)] = "2.8.0.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B281392:
//        {
//            target_coding_values[(* code_index)] = "2.8.1.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B282392:
//        {
//            target_coding_values[(* code_index)] = "2.8.2.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B283392:
//        {
//            target_coding_values[(* code_index)] = "2.8.3.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B284392:
//        {
//            target_coding_values[(* code_index)] = "2.8.4.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x03380392:
//        {
//            target_coding_values[(* code_index)] = "3.8.0.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x03381392:
//        {
//            target_coding_values[(* code_index)] = "3.8.1.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x03382392:
//        {
//            target_coding_values[(* code_index)] = "3.8.2.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x03383392:
//        {
//            target_coding_values[(* code_index)] = "3.8.3.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x03384392:
//        {
//            target_coding_values[(* code_index)] = "3.8.4.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B480392:
//        {
//            target_coding_values[(* code_index)] = "4.8.0.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B481392:
//        {
//            target_coding_values[(* code_index)] = "4.8.1.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B482392:
//        {
//            target_coding_values[(* code_index)] = "4.8.2.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B483392:
//        {
//            target_coding_values[(* code_index)] = "4.8.3.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B484392:
//        {
//            target_coding_values[(* code_index)] = "4.8.4.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B1803A2:
//        {
//            target_coding_values[(* code_index)] = "1.8.0.6";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B1813A2:
//        {
//            target_coding_values[(* code_index)] = "1.8.1.6";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B1823A2:
//        {
//            target_coding_values[(* code_index)] = "1.8.2.6";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B1833A2:
//        {
//            target_coding_values[(* code_index)] = "1.8.3.6";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B1843A2:
//        {
//            target_coding_values[(* code_index)] = "1.8.4.6";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B2803A2:
//        {
//            target_coding_values[(* code_index)] = "2.8.0.6";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B2813A2:
//        {
//            target_coding_values[(* code_index)] = "2.8.1.6";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B2823A2:
//        {
//            target_coding_values[(* code_index)] = "2.8.2.6";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B2833A2:
//        {
//            target_coding_values[(* code_index)] = "2.8.3.6";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B2843A2:
//        {
//            target_coding_values[(* code_index)] = "2.8.4.6";
//            (* code_index)++;

//        }
//        break;

//        case 0x033803A2:
//        {
//            target_coding_values[(* code_index)] = "3.8.0.6";
//            (* code_index)++;

//        }
//        break;

//        case 0x033813A2:
//        {
//            target_coding_values[(* code_index)] = "3.8.1.6";
//            (* code_index)++;

//        }
//        break;

//        case 0x033823A2:
//        {
//            target_coding_values[(* code_index)] = "3.8.2.6";
//            (* code_index)++;

//        }
//        break;

//        case 0x033833A2:
//        {
//            target_coding_values[(* code_index)] = "3.8.3.6";
//            (* code_index)++;

//        }
//        break;

//        case 0x033843A2:
//        {
//            target_coding_values[(* code_index)] = "3.8.4.6";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B4803A2:
//        {
//            target_coding_values[(* code_index)] = "4.8.0.6";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B4813A2:
//        {
//            target_coding_values[(* code_index)] = "4.8.1.6";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B4823A2:
//        {
//            target_coding_values[(* code_index)] = "4.8.2.6";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B4833A2:
//        {
//            target_coding_values[(* code_index)] = "4.8.3.6";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B4843A2:
//        {
//            target_coding_values[(* code_index)] = "4.8.4.6";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B160352:
//        {
//            target_coding_values[(* code_index)] = "1.6.0.35.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B160355:
//        {
//            target_coding_values[(* code_index)] = "1.6.0.35.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B161352:
//        {
//            target_coding_values[(* code_index)] = "1.6.1.35.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B161355:
//        {
//            target_coding_values[(* code_index)] = "1.6.1.35.5";
//            (* code_index)++;

//        }

//        break;

//        case 0x0B162352:
//        {
//            target_coding_values[(* code_index)] = "1.6.2.35.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B162355:
//        {
//            target_coding_values[(* code_index)] = "1.6.2.35.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B163352:
//        {
//            target_coding_values[(* code_index)] = "1.6.3.35.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B163355:
//        {
//            target_coding_values[(* code_index)] = "1.6.3.35.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B164352:
//        {
//            target_coding_values[(* code_index)] = "1.6.4.35.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B164355:
//        {
//            target_coding_values[(* code_index)] = "1.6.4.35.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B260352:
//        {
//            target_coding_values[(* code_index)] = "2.6.0.35.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B260355:
//        {
//            target_coding_values[(* code_index)] = "2.6.0.35.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B261352:
//        {
//            target_coding_values[(* code_index)] = "2.6.1.35.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B261355:
//        {
//            target_coding_values[(* code_index)] = "2.6.1.35.5";
//            (* code_index)++;

//        }

//        break;

//        case 0x0B262352:
//        {
//            target_coding_values[(* code_index)] = "2.6.2.35.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B262355:
//        {
//            target_coding_values[(* code_index)] = "2.6.2.35.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B263352:
//        {
//            target_coding_values[(* code_index)] = "2.6.3.35.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B263355:
//        {
//            target_coding_values[(* code_index)] = "2.6.3.35.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B264352:
//        {
//            target_coding_values[(* code_index)] = "2.6.4.35.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B264355:
//        {
//            target_coding_values[(* code_index)] = "2.6.4.35.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x03360352:
//        {
//            target_coding_values[(* code_index)] = "3.6.0.35.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x03360355:
//        {
//            target_coding_values[(* code_index)] = "3.6.0.35.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x03361352:
//        {
//            target_coding_values[(* code_index)] = "3.6.1.35.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x03361355:
//        {
//            target_coding_values[(* code_index)] = "3.6.1.35.5";
//            (* code_index)++;

//        }

//        break;

//        case 0x03362352:
//        {
//            target_coding_values[(* code_index)] = "3.6.2.35.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x03362355:
//        {
//            target_coding_values[(* code_index)] = "3.6.2.35.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x03363352:
//        {
//            target_coding_values[(* code_index)] = "3.6.3.35.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x03363355:
//        {
//            target_coding_values[(* code_index)] = "3.6.3.35.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x03364352:
//        {
//            target_coding_values[(* code_index)] = "3.6.4.35.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x03364355:
//        {
//            target_coding_values[(* code_index)] = "3.6.4.35.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B460352:
//        {
//            target_coding_values[(* code_index)] = "4.6.0.35.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B460355:
//        {
//            target_coding_values[(* code_index)] = "4.6.0.35.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B461352:
//        {
//            target_coding_values[(* code_index)] = "4.6.1.35.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B461355:
//        {
//            target_coding_values[(* code_index)] = "4.6.1.35.5";
//            (* code_index)++;

//        }

//        break;

//        case 0x0B462352:
//        {
//            target_coding_values[(* code_index)] = "4.6.2.35.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B462355:
//        {
//            target_coding_values[(* code_index)] = "4.6.2.35.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B463352:
//        {
//            target_coding_values[(* code_index)] = "4.6.3.35.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B463355:
//        {
//            target_coding_values[(* code_index)] = "4.6.3.35.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B464352:
//        {
//            target_coding_values[(* code_index)] = "4.6.4.35.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B464355:
//        {
//            target_coding_values[(* code_index)] = "4.6.4.35.5";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B160362:
//        {
//            target_coding_values[(* code_index)] = "1.6.0.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B160365:
//        {
//            target_coding_values[(* code_index)] = "1.6.0.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B161362:
//        {
//            target_coding_values[(* code_index)] = "1.6.1.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B161365:
//        {
//            target_coding_values[(* code_index)] = "1.6.1.2";
//            (* code_index)++;

//        }

//        break;

//        case 0x0B162362:
//        {
//            target_coding_values[(* code_index)] = "1.6.2.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B162365:
//        {
//            target_coding_values[(* code_index)] = "1.6.2.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B163362:
//        {
//            target_coding_values[(* code_index)] = "1.6.3.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B163365:
//        {
//            target_coding_values[(* code_index)] = "1.6.3.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B164362:
//        {
//            target_coding_values[(* code_index)] = "1.6.4.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B164365:
//        {
//            target_coding_values[(* code_index)] = "1.6.4.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B260362:
//        {
//            target_coding_values[(* code_index)] = "2.6.0.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B260365:
//        {
//            target_coding_values[(* code_index)] = "2.6.0.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B261362:
//        {
//            target_coding_values[(* code_index)] = "2.6.1.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B261365:
//        {
//            target_coding_values[(* code_index)] = "2.6.1.2";
//            (* code_index)++;

//        }

//        break;

//        case 0x0B262362:
//        {
//            target_coding_values[(* code_index)] = "2.6.2.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B262365:
//        {
//            target_coding_values[(* code_index)] = "2.6.2.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B263362:
//        {
//            target_coding_values[(* code_index)] = "2.6.3.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B263365:
//        {
//            target_coding_values[(* code_index)] = "2.6.3.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B264362:
//        {
//            target_coding_values[(* code_index)] = "2.6.4.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B264365:
//        {
//            target_coding_values[(* code_index)] = "2.6.4.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x03360362:
//        {
//            target_coding_values[(* code_index)] = "3.6.0.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x03360365:
//        {
//            target_coding_values[(* code_index)] = "3.6.0.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x03361362:
//        {
//            target_coding_values[(* code_index)] = "3.6.1.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x03361365:
//        {
//            target_coding_values[(* code_index)] = "3.6.1.2";
//            (* code_index)++;

//        }

//        break;

//        case 0x03362362:
//        {
//            target_coding_values[(* code_index)] = "3.6.2.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x03362365:
//        {
//            target_coding_values[(* code_index)] = "3.6.2.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x03363362:
//        {
//            target_coding_values[(* code_index)] = "3.6.3.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x03363365:
//        {
//            target_coding_values[(* code_index)] = "3.6.3.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x03364362:
//        {
//            target_coding_values[(* code_index)] = "3.6.4.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x03364365:
//        {
//            target_coding_values[(* code_index)] = "3.6.4.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B460362:
//        {
//            target_coding_values[(* code_index)] = "4.6.0.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B460365:
//        {
//            target_coding_values[(* code_index)] = "4.6.0.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B461362:
//        {
//            target_coding_values[(* code_index)] = "4.6.1.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B461365:
//        {
//            target_coding_values[(* code_index)] = "4.6.1.2";
//            (* code_index)++;

//        }

//        break;

//        case 0x0B462362:
//        {
//            target_coding_values[(* code_index)] = "4.6.2.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B462365:
//        {
//            target_coding_values[(* code_index)] = "4.6.2.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B463362:
//        {
//            target_coding_values[(* code_index)] = "4.6.3.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B463365:
//        {
//            target_coding_values[(* code_index)] = "4.6.3.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B464362:
//        {
//            target_coding_values[(* code_index)] = "4.6.4.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B464365:
//        {
//            target_coding_values[(* code_index)] = "4.6.4.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0C681C62:
//        {
//            target_coding_values[(* code_index)] = "15.8.1";
//            (* code_index)++;

//        }
//        break;

//        case 0x0C682C62:
//        {
//            target_coding_values[(* code_index)] = "15.8.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0C683C62:
//        {
//            target_coding_values[(* code_index)] = "15.8.3";
//            (* code_index)++;

//        }
//        break;

//        case 0x03580C62:
//        {
//            target_coding_values[(* code_index)] = "5.8.0";
//            (* code_index)++;

//        }
//        break;

//        case 0x03581C62:
//        {
//            target_coding_values[(* code_index)] = "5.8.1";
//            (* code_index)++;

//        }
//        break;

//        case 0x03582C62:
//        {
//            target_coding_values[(* code_index)] = "5.8.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x03583C62:
//        {
//            target_coding_values[(* code_index)] = "5.8.3";
//            (* code_index)++;

//        }
//        break;

//        case 0x03680C62:
//        {
//            target_coding_values[(* code_index)] = "6.8.0";
//            (* code_index)++;

//        }
//        break;

//        case 0x03681C62:
//        {
//            target_coding_values[(* code_index)] = "6.8.1";
//            (* code_index)++;

//        }
//        break;

//        case 0x03682C62:
//        {
//            target_coding_values[(* code_index)] = "6.8.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x03683C62:
//        {
//            target_coding_values[(* code_index)] = "6.8.3";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B780C62:
//        {
//            target_coding_values[(* code_index)] = "7.8.0";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B781C62:
//        {
//            target_coding_values[(* code_index)] = "7.8.1";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B782C62:
//        {
//            target_coding_values[(* code_index)] = "7.8.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B783C62:
//        {
//            target_coding_values[(* code_index)] = "7.8.3";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B880C62:
//        {
//            target_coding_values[(* code_index)] = "8.8.0";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B881C62:
//        {
//            target_coding_values[(* code_index)] = "8.8.1";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B882C62:
//        {
//            target_coding_values[(* code_index)] = "8.8.2";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B883C62:
//        {
//            target_coding_values[(* code_index)] = "8.8.3";
//            (* code_index)++;

//        }
//        break;

//        case 0x0C680352:
//        {
//            target_coding_values[(* code_index)] = "15.8.0.1";
//            (* code_index)++;

//        }
//        break;

//        case 0x03580352:
//        {
//            target_coding_values[(* code_index)] = "5.8.0.1";
//            (* code_index)++;

//        }
//        break;

//        case 0x03680352:
//        {
//            target_coding_values[(* code_index)] = "6.8.0.1";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B780352:
//        {
//            target_coding_values[(* code_index)] = "7.8.0.1";
//            (* code_index)++;

//        }
//        break;

//        case 0x0B880352:
//        {
//            target_coding_values[(* code_index)] = "8.8.0.1";
//            (* code_index)++;

//        }
//        break;

//    }
//}

// 按键切屏显示映射表
const static keypress_page_map_T keypress_page_map[] = 
{
	{0x0B180C62, "1.8.0"},
	{0x0B181C62, "1.8.1"},
	{0x0B182C62, "1.8.2"},
	{0x0B183C62, "1.8.3"},
	{0x0B184C62, "1.8.4"},
	{0x0B280C62, "2.8.0"},
	{0x0B281C62, "2.8.1"},
	{0x0B282C62, "2.8.2"},
	{0x0B283C62, "2.8.3"},
	{0x0B284C62, "2.8.4"},
	{0x03380C62, "3.8.0"},
	{0x03381C62, "3.8.1"},
	{0x03382C62, "3.8.2"},
	{0x03383C62, "3.8.3"},
	{0x03384C62, "3.8.4"},
	{0x0B480C62, "4.8.0"},
	{0x0B481C62, "4.8.1"},
	{0x0B482C62, "4.8.2"},
	{0x0B483C62, "4.8.3"},
	{0x0B484C62, "4.8.4"},
	{0x0C680C62, "15.8.0"},
	{0x0B160C62, "1.6.0.45.2"},
	{0x0B160C65, "1.6.0.45.5"},
	{0x0B161C62, "1.6.1.45.2"},
	{0x0B161C65, "1.6.1.45.5"},
	{0x0B162C62, "1.6.2.45.2"},
	{0x0B162C65, "1.6.2.45.5"},
	{0x0B163C62, "1.6.3.45.2"},
	{0x0B163C65, "1.6.3.45.5"},
	{0x0B164C62, "1.6.4.45.2"},
	{0x0B164C65, "1.6.4.45.5"},
	{0x0B260C62, "2.6.0.45.2"},
	{0x0B260C65, "2.6.0.45.5"},
	{0x0B261C62, "2.6.1.45.2"},
	{0x0B261C65, "2.6.1.45.5"},
	{0x0B262C62, "2.6.2.45.2"},
	{0x0B262C65, "2.6.2.45.5"},
	{0x0B263C62, "2.6.3.45.2"},
	{0x0B263C65, "2.6.3.45.5"},
	{0x0B264C62, "2.6.4.45.2"},
	{0x0B264C65, "2.6.4.45.5"},
	{0x03360C62, "3.6.0.45.2"},
	{0x03360C65, "3.6.0.45.5"},
	{0x03361C62, "3.6.1.45.2"},
	{0x03361C65, "3.6.1.45.5"},
	{0x03362C62, "3.6.2.45.2"},
	{0x03362C65, "3.6.2.45.5"},
	{0x03363C62, "3.6.3.45.2"},
	{0x03363C65, "3.6.3.45.5"},
	{0x03364C62, "3.6.4.45.2"},
	{0x03364C65, "3.6.4.45.5"},
	{0x0B460C62, "4.6.0.45.2"},
	{0x0B460C65, "4.6.0.45.5"},
	{0x0B461C62, "4.6.1.45.2"},
	{0x0B461C65, "4.6.1.45.5"},
	{0x0B462C62, "4.6.2.45.2"},
	{0x0B462C65, "4.6.2.45.5"},
	{0x0B463C62, "4.6.3.45.2"},
	{0x0B463C65, "4.6.3.45.5"},
	{0x0B464C62, "4.6.4.45.2"},
	{0x0B464C65, "4.6.4.45.5"},
	{0x03020C62, "0.2.0"},
	{0x63010C62, "96.1.0"},
	{0x63020C62, "96.2.0"},
	{0x03091C62, "0.9.1"},
	{0x03092C62, "0.9.2"},
	{0x04470C62, "13.7.0"},
	{0x0C570C62, "14.7.0"},
	{0x1C670C62, "31.7.0"},
	{0x33370C62, "51.7.0"},
	{0x4B770C62, "71.7.0"},
	{0x23070C62, "32.7.0"},
	{0x3B470C62, "52.7.0"},
	{0x4B870C62, "72.7.0"},
	{0x2B170C62, "33.7.0"},
	{0x33570C62, "53.7.0"},
	{0x43970C62, "73.7.0"},
	{0x0C670C62, "15.7.0"},
	{0x0B170C62, "1.7.0"},
	{0x0B270C62, "2.7.0"},
	{0x03370C62, "3.7.0"},
	{0x0B470C62, "4.7.0"},
	{0x63063C62, "96.6.3"},
	{0x09071C62, "90.7.1"},
	{0x09072C62, "90.7.2"},
	{0x0B180352, "1.8.0.1"},
	{0x0B181352, "1.8.1.1"},
	{0x0B182352, "1.8.2.1"},
	{0x0B183352, "1.8.3.1"},
	{0x0B184352, "1.8.4.1"},
	{0x0B280352, "2.8.0.1"},
	{0x0B281352, "2.8.1.1"},
	{0x0B282352, "2.8.2.1"},
	{0x0B283352, "2.8.3.1"},
	{0x0B284352, "2.8.4.1"},
	{0x03380352, "3.8.0.1"},
	{0x03381352, "3.8.1.1"},
	{0x03382352, "3.8.2.1"},
	{0x03383352, "3.8.3.1"},
	{0x03384352, "3.8.4.1"},
	{0x0B480352, "4.8.0.1"},
	{0x0B481352, "4.8.1.1"},
	{0x0B482352, "4.8.2.1"},
	{0x0B483352, "4.8.3.1"},
	{0x0B484352, "4.8.4.1"},
	{0x0B180362, "1.8.0.2"},
	{0x0B181362, "1.8.1.2"},
	{0x0B182362, "1.8.2.2"},
	{0x0B183362, "1.8.3.2"},
	{0x0B184362, "1.8.4.2"},
	{0x0B280362, "2.8.0.2"},
	{0x0B281362, "2.8.1.2"},
	{0x0B282362, "2.8.2.2"},
	{0x0B283362, "2.8.3.2"},
	{0x0B284362, "2.8.4.2"},
	{0x03380362, "3.8.0.2"},
	{0x03381362, "3.8.1.2"},
	{0x03382362, "3.8.2.2"},
	{0x03383362, "3.8.3.2"},
	{0x03384362, "3.8.4.2"},
	{0x0B480362, "4.8.0.2"},
	{0x0B481362, "4.8.1.2"},
	{0x0B482362, "4.8.2.2"},
	{0x0B483362, "4.8.3.2"},
	{0x0B484362, "4.8.4.2"},
	{0x0B180372, "1.8.0.3"},
	{0x0B181372, "1.8.1.3"},
	{0x0B182372, "1.8.2.3"},
	{0x0B183372, "1.8.3.3"},
	{0x0B184372, "1.8.4.3"},
	{0x0B280372, "2.8.0.3"},
	{0x0B281372, "2.8.1.3"},
	{0x0B282372, "2.8.2.3"},
	{0x0B283372, "2.8.3.3"},
	{0x0B284372, "2.8.4.3"},
	{0x03380372, "3.8.0.3"},
	{0x03381372, "3.8.1.3"},
	{0x03382372, "3.8.2.3"},
	{0x03383372, "3.8.3.3"},
	{0x03384372, "3.8.4.3"},
	{0x0B480372, "4.8.0.3"},
	{0x0B481372, "4.8.1.3"},
	{0x0B482372, "4.8.2.3"},
	{0x0B483372, "4.8.3.3"},
	{0x0B484372, "4.8.4.3"},
	{0x0B180382, "1.8.0.4"},
	{0x0B181382, "1.8.1.4"},
	{0x0B182382, "1.8.2.4"},
	{0x0B183382, "1.8.3.4"},
	{0x0B184382, "1.8.4.4"},
	{0x0B280382, "2.8.0.4"},
	{0x0B281382, "2.8.1.4"},
	{0x0B282382, "2.8.2.4"},
	{0x0B283382, "2.8.3.4"},
	{0x0B284382, "2.8.4.4"},
	{0x03380382, "3.8.0.4"},
	{0x03381382, "3.8.1.4"},
	{0x03382382, "3.8.2.4"},
	{0x03383382, "3.8.3.4"},
	{0x03384382, "3.8.4.4"},
	{0x0B480382, "4.8.0.4"},
	{0x0B481382, "4.8.1.4"},
	{0x0B482382, "4.8.2.4"},
	{0x0B483382, "4.8.3.4"},
	{0x0B484382, "4.8.4.4"},
	{0x0B180392, "1.8.0.5"},
	{0x0B181392, "1.8.1.5"},
	{0x0B182392, "1.8.2.5"},
	{0x0B183392, "1.8.3.5"},
	{0x0B184392, "1.8.4.5"},
	{0x0B280392, "2.8.0.5"},
	{0x0B281392, "2.8.1.5"},
	{0x0B282392, "2.8.2.5"},
	{0x0B283392, "2.8.3.5"},
	{0x0B284392, "2.8.4.5"},
	{0x03380392, "3.8.0.5"},
	{0x03381392, "3.8.1.5"},
	{0x03382392, "3.8.2.5"},
	{0x03383392, "3.8.3.5"},
	{0x03384392, "3.8.4.5"},
	{0x0B480392, "4.8.0.5"},
	{0x0B481392, "4.8.1.5"},
	{0x0B482392, "4.8.2.5"},
	{0x0B483392, "4.8.3.5"},
	{0x0B484392, "4.8.4.5"},
	{0x0B1803A2, "1.8.0.6"},
	{0x0B1813A2, "1.8.1.6"},
	{0x0B1823A2, "1.8.2.6"},
	{0x0B1833A2, "1.8.3.6"},
	{0x0B1843A2, "1.8.4.6"},
	{0x0B2803A2, "2.8.0.6"},
	{0x0B2813A2, "2.8.1.6"},
	{0x0B2823A2, "2.8.2.6"},
	{0x0B2833A2, "2.8.3.6"},
	{0x0B2843A2, "2.8.4.6"},
	{0x033803A2, "3.8.0.6"},
	{0x033813A2, "3.8.1.6"},
	{0x033823A2, "3.8.2.6"},
	{0x033833A2, "3.8.3.6"},
	{0x033843A2, "3.8.4.6"},
	{0x0B4803A2, "4.8.0.6"},
	{0x0B4813A2, "4.8.1.6"},
	{0x0B4823A2, "4.8.2.6"},
	{0x0B4833A2, "4.8.3.6"},
	{0x0B4843A2, "4.8.4.6"},
	{0x0B160352, "1.6.0.35.2"},
	{0x0B160355, "1.6.0.35.5"},
	{0x0B161352, "1.6.1.35.2"},
	{0x0B161355, "1.6.1.35.5"},
	{0x0B162352, "1.6.2.35.2"},
	{0x0B162355, "1.6.2.35.5"},
	{0x0B163352, "1.6.3.35.2"},
	{0x0B163355, "1.6.3.35.5"},
	{0x0B164352, "1.6.4.35.2"},
	{0x0B164355, "1.6.4.35.5"},
	{0x0B260352, "2.6.0.35.2"},
	{0x0B260355, "2.6.0.35.5"},
	{0x0B261352, "2.6.1.35.2"},
	{0x0B162355, "1.6.2.35.5"},
	{0x0B163352, "1.6.3.35.2"},
	{0x0B163355, "1.6.3.35.5"},
	{0x0B164352, "1.6.4.35.2"},
	{0x0B164355, "1.6.4.35.5"},
	{0x0B260352, "2.6.0.35.2"},
	{0x0B260355, "2.6.0.35.5"},
	{0x0B261352, "2.6.1.35.2"},
	{0x0B261355, "2.6.1.35.5"},
	{0x0B262352, "2.6.2.35.2"},
	{0x0B262355, "2.6.2.35.5"},
	{0x0B263352, "2.6.3.35.2"},
	{0x0B263355, "2.6.3.35.5"},
	{0x0B264352, "2.6.4.35.2"},
	{0x0B264355, "2.6.4.35.5"},
	{0x03360352, "3.6.0.35.2"},
	{0x03360355, "3.6.0.35.5"},
	{0x03361352, "3.6.1.35.2"},
	{0x03361355, "3.6.1.35.5"},
	{0x03362352, "3.6.2.35.2"},
	{0x03362355, "3.6.2.35.5"},
	{0x03363352, "3.6.3.35.2"},
	{0x03363355, "3.6.3.35.5"},
	{0x03364352, "3.6.4.35.2"},
	{0x03364355, "3.6.4.35.5"},
	{0x0B460352, "4.6.0.35.2"},
	{0x0B460355, "4.6.0.35.5"},
	{0x0B461352, "4.6.1.35.2"},
	{0x0B461355, "4.6.1.35.5"},
	{0x0B462352, "4.6.2.35.2"},
	{0x0B462355, "4.6.2.35.5"},
	{0x0B463352, "4.6.3.35.2"},
	{0x0B463355, "4.6.3.35.5"},
	{0x0B464352, "4.6.4.35.2"},
	{0x0B464355, "4.6.4.35.5"},
	{0x0B160362, "1.6.0.2"},
	{0x0B160365, "1.6.0.2"},
	{0x0B161362, "1.6.1.2"},
	{0x0B161365, "1.6.1.2"},
	{0x0B162362, "1.6.2.2"},
	{0x0B162365, "1.6.2.2"},
	{0x0B163362, "1.6.3.2"},
	{0x0B163365, "1.6.3.2"},
	{0x0B164362, "1.6.4.2"},
	{0x0B164365, "1.6.4.2"},
	{0x0B260362, "2.6.0.2"},
	{0x0B260365, "2.6.0.2"},
	{0x0B261362, "2.6.1.2"},
	{0x0B261365, "2.6.1.2"},
	{0x0B262362, "2.6.2.2"},
	{0x0B262365, "2.6.2.2"},
	{0x0B263362, "2.6.3.2"},
	{0x0B263365, "2.6.3.2"},
	{0x0B264362, "2.6.4.2"},
	{0x0B264365, "2.6.4.2"},
	{0x03360362, "3.6.0.2"},
	{0x03360365, "3.6.0.2"},
	{0x03361362, "3.6.1.2"},
	{0x03361365, "3.6.1.2"},
	{0x03362362, "3.6.2.2"},
	{0x03362365, "3.6.2.2"},
	{0x03363362, "3.6.3.2"},
	{0x03363365, "3.6.3.2"},
	{0x03364362, "3.6.4.2"},
	{0x03364365, "3.6.4.2"},
	{0x0B460362, "4.6.0.2"},
	{0x0B460365, "4.6.0.2"},
	{0x0B461362, "4.6.1.2"},
	{0x0B461365, "4.6.1.2"},
	{0x0B462362, "4.6.2.2"},
	{0x0B462365, "4.6.2.2"},
	{0x0B463362, "4.6.3.2"},
	{0x0B463365, "4.6.3.2"},
	{0x0B464362, "4.6.4.2"},
	{0x0B464365, "4.6.4.2"},
	{0x0C681C62, "15.8.1"},
	{0x0C682C62, "15.8.2"},
	{0x0C683C62, "15.8.3"},
	{0x03580C62, "5.8.0"},
	{0x03581C62, "5.8.1"},
	{0x03582C62, "5.8.2"},
	{0x03583C62, "5.8.3"},
	{0x03680C62, "6.8.0"},
	{0x03681C62, "6.8.1"},
	{0x03682C62, "6.8.2"},
	{0x03683C62, "6.8.3"},
	{0x0B780C62, "7.8.0"},
	{0x0B781C62, "7.8.1"},
	{0x0B782C62, "7.8.2"},
	{0x0B783C62, "7.8.3"},
	{0x0B880C62, "8.8.0"},
	{0x0B881C62, "8.8.1"},
	{0x0B882C62, "8.8.2"},
	{0x0B883C62, "8.8.3"},
	{0x0C680352, "15.8.0.1"},
	{0x03580352, "5.8.0.1"},
	{0x03680352, "6.8.0.1"},
	{0x0B780352, "7.8.0.1"},
	{0x0B880352, "8.8.0.1"},
};

// 映射表大小
static const uint16_t keypress_map_size = sizeof(keypress_page_map) / sizeof(keypress_page_map[0]);

const char* target_coding_values[100] = {0};

// 提取并组合低四位
uint32_t extract_and_combine_bits(const uint8_t *configure_data)
{
	WDT_Clear();
	// 提取低四位并组合
    uint32_t combined = 0;
    combined |= ((uint32_t)(configure_data[8] & 0x0F)) << 28;
    combined |= ((uint32_t)((configure_data[9] & 0xF0) >> 4)) << 24;
    combined |= ((uint32_t)(configure_data[9] & 0x0F)) << 20;
    combined |= ((uint32_t)(configure_data[11] & 0x0F)) << 16;
    combined |= ((uint32_t)(configure_data[13] & 0x0F)) << 12;
    combined |= ((uint32_t)((configure_data[15] & 0xF0) >> 4)) << 8;
    combined |= ((uint32_t)(configure_data[15] & 0x0F)) << 4;
    combined |= (uint32_t)(configure_data[17] & 0x0F);
    
    return combined;	
}

void screen_page_code_add(int* code_index, uint8_t *configure_data)
{
	if (code_index == NULL || configure_data == NULL)
		return;
	
	WDT_Clear();
	uint32_t screen_configure_combined = extract_and_combine_bits(configure_data);
	
	for (uint16_t i = 0; i < keypress_map_size; i ++)
	{
		if (keypress_page_map[i].value == screen_configure_combined)
		{
			target_coding_values[(*code_index)] = keypress_page_map[i].coding;
			(* code_index)++;
			return;
		}
	}
}


// 滚屏显示映射表
const static screen_page_map_T screen_page_map[] = 
{
	{180, 0}, {181, 1}, {182, 2}, {183, 3}, {184, 4},{280, 5}, 
	{281, 6}, {282, 7}, {283, 8}, {284, 9},{380, 10}, 
	{381, 11}, {382, 12}, {383, 13}, {384, 14},{480, 15}, 
	{481, 16}, {482, 17}, {483, 18}, {484, 19},{1580, 20},
	{16045245, 21}, {16045545, 22}, {16145245, 23}, {16145545, 24},{16245245, 25}, 
	{16245545, 26}, {16345245, 27}, {16345545, 28},{16445245, 29}, {16445545, 30}, 
	{26045245, 31}, {26045545, 32},{26145245, 33}, {26145545, 34}, {26245245, 35}, 
	{26245545, 36},{26345245, 37}, {26345545, 38}, {26445245, 39}, {26445545, 40},
	{36045245, 41}, {36045545, 42}, {36145245, 43}, {36145545, 44},{36245245, 45}, 
	{36245545, 46}, {36345245, 47}, {36345545, 48},{36445245, 49}, {36445545 ,50}, 
	{46045245, 51}, {46045545, 52}, {46145245, 53}, {46145545, 54},{46245245, 55}, 
	{46245545, 56}, {46345245, 57}, {46345545, 58},{46445245, 59}, {46445545, 60}, 
	{20, 61}, {9610, 62}, {9620, 63}, {91, 64}, {92, 65},
	{1370, 66}, {1470, 67}, {3170, 68}, {5170, 69}, {7170, 70},
	{3270 ,71}, {5270, 72}, {7270, 73}, {9071, 74}, {9072, 75},
	{3370, 76}, {5370, 77}, {7370, 78}, {1570, 79}, {170, 80}, 
	{270, 81}, {370, 82}, {470, 83}, {9663, 84},{18010, 85}, {18111, 86}, {18212, 87}, 
	{18313, 88}, {18414, 89}, {28010, 90}, {28111, 91}, {28212, 92},
	{28313, 93}, {28414, 94}, {38010, 95}, {38111, 96},{38212, 97}, 
	{38313, 98}, {38414, 99}, {48010, 100}, {48111, 101}, {48212, 102}, 
	{48313, 103}, {48414, 104}, {18020, 105}, {18121, 106}, {18222, 107},
	{18323, 108}, {18424, 109}, {28020, 110}, {28121, 111}, {28222, 112},
	{28323, 113}, {28424, 114}, {38020, 115}, {38121, 116}, {38222, 117},
	{38323, 118}, {38424, 119}, {48020, 120}, {48121, 121}, {48222, 122},
	{48323, 123}, {48424, 124}, {18030, 125}, {18131, 126}, {18232, 127},
	{18333, 128}, {18434, 129}, {28030, 130}, {28131, 131}, {28232, 132},
	{28333, 133}, {28434, 134}, {38030, 135}, {38131, 136}, {38232, 137},
	{38333, 138}, {38434, 139}, {48030, 140}, {48131, 141}, {48232, 142},
	{48333, 143}, {48434, 144}, {18040, 145}, {18141, 146}, {18242, 147},
	{18343, 148}, {18444, 149}, {28040, 150}, {28141, 151}, {28242, 152},
	{28343, 153}, {28444, 154}, {38040, 155}, {38141, 156}, {38242, 157},
	{38343, 158}, {38444, 159}, {48040, 160}, {48141, 161}, {48242, 162},
	{48343, 163}, {48444, 164}, {18050, 165}, {18151, 166}, {18252, 167},
	{18353, 168}, {18454, 169}, {28050, 170}, {28151, 171}, {28252, 172},
	{28353, 173}, {28454, 174}, {38050, 175}, {38151, 176}, {38252, 177},
	{38353, 178}, {38454, 179}, {48050, 180}, {48151, 181}, {48252, 182},
	{48353, 183}, {48454, 184}, {18060, 185}, {18161, 186}, {18262, 187},
	{18363, 188}, {18464, 189}, {28060, 190}, {28161, 191}, {28262, 192},
	{28363, 193}, {28464, 194}, {38060, 195}, {38161, 196}, {38262, 197},
	{38363, 198}, {38464, 199}, {48060, 200}, {48161, 201}, {48262, 202},
	{48363, 203}, {48464, 204}, {16035235, 205}, {16035535, 206}, {16135235, 207},
	{16135535, 208}, {16235235, 209}, {16235535, 210}, {16335235, 211}, {16335535, 212},
	{16435235, 213}, {16435535, 214}, {26035235, 215}, {26035535, 216}, {26135235, 217},
	{26135535, 218}, {26235235, 219}, {26235535, 220}, {26335235, 221}, {26335535, 222},
	{26435235, 223}, {26435535, 224}, {36035235, 225}, {36035535, 226}, {36135235, 227},
	{36135535, 228}, {36235235, 229}, {36235535, 230}, {36335235, 231}, {36335535, 232},
	{36435235, 233}, {36435535, 234}, {46035235, 235}, {46035535, 236}, {46135235, 237},
	{46135535, 238}, {46235235, 239}, {46235535, 240}, {46335235, 241}, {46335535, 242},
	{46435235, 243}, {46435535, 244}, {1602, 245}, {16021, 246}, {161211, 247},
	{16121, 248}, {162211, 249}, {16221, 250}, {163211, 251}, {16321, 252},
	{164211, 253}, {16421, 254}, {2602, 255}, {26021, 256}, {261211, 257},
	{26121, 258}, {262211, 259}, {26221, 260}, {263211, 261}, {26321, 262},
	{264211, 263}, {26421, 264}, {3602, 265}, {36021, 266}, {361211, 267},
	{36121, 268}, {362211, 269}, {36221, 270}, {363211, 271}, {36321, 272},
	{364211, 273}, {36421, 274}, {4602, 275}, {46021, 276}, {461211, 277},
	{46121, 278}, {462211, 279}, {46221, 280}, {463211, 281}, {46321, 282},
	{464211, 283}, {46421, 284}, {1581, 285}, {1582, 286}, {1583, 287},
	{580, 288}, {581, 289}, {582, 290}, {583, 291}, {680, 292},
	{681, 293}, {682, 294}, {683, 295}, {780, 296}, {781, 297},
	{782, 298}, {783, 299}, {880, 300}, {881, 301}, {882, 302},
	{883, 303}, {158010, 304}, {58010, 305}, {68010, 306}, {78010, 307},
	{88010, 308}, {16045546, 309}, {16145546, 310}, {16245546, 311}, {16345546, 312},
	{16445546, 313}, {26045546, 314}, {26145546, 315}, {26245546, 316}, {26345546, 317},
	{26445546, 318}, {36045546, 319}, {36145546, 320}, {36245546, 321}, {36345546, 322},
	{36445546, 323}, {46045546, 324}, {46145546, 325}, {46245546, 326}, {46345546, 327},
	{46445546, 328}, {16035536, 329}, {16135536, 330}, {16235536, 331}, {16335536, 332}, 
	{16435536, 333}, {26035536, 334}, {26135536, 335}, {26235536, 336}, {26335536, 337},
	{26435536, 338}, {36035536, 339}, {36135536, 340}, {36235536, 341}, {36335536, 342},
	{36435536, 343}, {46035536, 344}, {46135536, 345}, {46235536, 346}, {46335536, 347},
	{46435536, 348}	
};

// 映射表大小
static const uint16_t screen_map_size = sizeof(screen_page_map) / sizeof(screen_page_map[0]);

void screen_page_content_add(int target_coding_values, int* index)
{
    WDT_Clear();
    // 遍历整个映射表
    for (int i = 0; i < screen_map_size; i++) 
	{
        if (screen_page_map[i].code == target_coding_values) 
		{
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[*index], 
//                   &LCD_PAGE_COLLECTIONS[screen_page_map[i].index], 
//                   sizeof(LCD_PAGE_COLLECTIONS[0]));
            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[*index], 
                   &LCD_PAGE_COLLECTIONS[i], 
                   sizeof(LCD_PAGE_COLLECTIONS[i]));			
			
            (*index)++;
            return;
        }
    }
    	
}
//	log_print2(LL_ALL, "coding%d,index%d", target_coding_values, *index);
//    WDT_Clear();
//	int left = 0, rigth = screen_map_size - 1;
//	while (left <= rigth)
//	{
//		int mid = left + (rigth - left) / 2;
//		if (screen_page_map[mid].code == target_coding_values)
//		{
//			memcpy( (void *)&NEW_LCD_PAGE_COLLECTIONS[*index], &LCD_PAGE_COLLECTIONS[screen_page_map[mid].index], sizeof(LCD_PAGE_COLLECTIONS[0]) );
//            (* index)++;
//			return;
//		}
//		else if (screen_page_map[mid].code < target_coding_values)
//		{
//			left = mid + 1;
//		}
//		else
//		{
//			rigth = mid - 1;
//		}
//	}
//	log_print2(LL_ALL, "error");

	
//    switch (target_coding_values)
//    {
//        case 180:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[* index], &LCD_PAGE_COLLECTIONS[0], sizeof(LCD_PAGE_COLLECTIONS[0]));
//            (* index)++;
//            break;

//        case 181:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[1], sizeof(LCD_PAGE_COLLECTIONS[1]));
//            (* index)++;
//            break;

//        case 182:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[2], sizeof(LCD_PAGE_COLLECTIONS[2]));
//            (* index)++;
//            break;

//        case 183:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[3], sizeof(LCD_PAGE_COLLECTIONS[3]));
//            (* index)++;
//            break;

//        case 184:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[4], sizeof(LCD_PAGE_COLLECTIONS[4]));
//            (* index)++;
//            break;

//        case 280:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[5], sizeof(LCD_PAGE_COLLECTIONS[5]));
//            (* index)++;
//            break;

//        case 281:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[6], sizeof(LCD_PAGE_COLLECTIONS[6]));
//            (* index)++;
//            break;

//        case 282:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[7], sizeof(LCD_PAGE_COLLECTIONS[7]));
//            (* index)++;
//            break;

//        case 283:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[8], sizeof(LCD_PAGE_COLLECTIONS[8]));
//            (* index)++;
//            break;

//        case 284:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[9], sizeof(LCD_PAGE_COLLECTIONS[9]));
//            (* index)++;
//            break;

//        case 380:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[10], sizeof(LCD_PAGE_COLLECTIONS[10]));
//            (* index)++;
//            break;

//        case 381:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[11], sizeof(LCD_PAGE_COLLECTIONS[11]));
//            (* index)++;
//            break;

//        case 382:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[12], sizeof(LCD_PAGE_COLLECTIONS[12]));
//            (* index)++;
//            break;

//        case 383:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[13], sizeof(LCD_PAGE_COLLECTIONS[13]));
//            (* index)++;
//            break;

//        case 384:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[14], sizeof(LCD_PAGE_COLLECTIONS[14]));
//            (* index)++;
//            break;

//        case 480:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[15], sizeof(LCD_PAGE_COLLECTIONS[15]));
//            (* index)++;
//            break;

//        case 481:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[16], sizeof(LCD_PAGE_COLLECTIONS[16]));
//            (* index)++;
//            break;

//        case 482:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[17], sizeof(LCD_PAGE_COLLECTIONS[17]));
//            (* index)++;
//            break;

//        case 483:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[18], sizeof(LCD_PAGE_COLLECTIONS[18]));
//            (* index)++;
//            break;

//        case 484:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[19], sizeof(LCD_PAGE_COLLECTIONS[19]));
//            (* index)++;
//            break;

//        case 1580:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[20], sizeof(LCD_PAGE_COLLECTIONS[20]));
//            (* index)++;
//            break;

//        case 16045245:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[21], sizeof(LCD_PAGE_COLLECTIONS[21]));
//            (* index)++;
//            break;

//        case 16045545:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[22], sizeof(LCD_PAGE_COLLECTIONS[22]));
//            (* index)++;
//            break;

//        case 16145245:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[23], sizeof(LCD_PAGE_COLLECTIONS[23]));
//            (* index)++;
//            break;

//        case 16145545:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[24], sizeof(LCD_PAGE_COLLECTIONS[24]));
//            (* index)++;
//            break;

//        case 16245245:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[25], sizeof(LCD_PAGE_COLLECTIONS[25]));
//            (* index)++;
//            break;

//        case 16245545:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[26], sizeof(LCD_PAGE_COLLECTIONS[26]));
//            (* index)++;
//            break;

//        case 16345245:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[27], sizeof(LCD_PAGE_COLLECTIONS[27]));
//            (* index)++;
//            break;

//        case 16345545:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[28], sizeof(LCD_PAGE_COLLECTIONS[28]));
//            (* index)++;
//            break;

//        case 16445245:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[29], sizeof(LCD_PAGE_COLLECTIONS[29]));
//            (* index)++;
//            break;

//        case 16445545:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[30], sizeof(LCD_PAGE_COLLECTIONS[30]));
//            (* index)++;
//            break;

//        case 26045245:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[31], sizeof(LCD_PAGE_COLLECTIONS[31]));
//            (* index)++;
//            break;

//        case 26045545:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[32], sizeof(LCD_PAGE_COLLECTIONS[32]));
//            (* index)++;
//            break;

//        case 26145245:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[33], sizeof(LCD_PAGE_COLLECTIONS[33]));
//            (* index)++;
//            break;

//        case 26145545:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[34], sizeof(LCD_PAGE_COLLECTIONS[34]));
//            (* index)++;
//            break;

//        case 26245245:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[35], sizeof(LCD_PAGE_COLLECTIONS[35]));
//            (* index)++;
//            break;

//        case 26245545:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[36], sizeof(LCD_PAGE_COLLECTIONS[36]));
//            (* index)++;
//            break;

//        case 26345245:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[37], sizeof(LCD_PAGE_COLLECTIONS[37]));
//            (* index)++;
//            break;

//        case 26345545:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[38], sizeof(LCD_PAGE_COLLECTIONS[38]));
//            (* index)++;
//            break;

//        case 26445245:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[39], sizeof(LCD_PAGE_COLLECTIONS[39]));
//            (* index)++;
//            break;

//        case 26445545:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[40], sizeof(LCD_PAGE_COLLECTIONS[40]));
//            (* index)++;
//            break;

//        case 36045245:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[41], sizeof(LCD_PAGE_COLLECTIONS[41]));
//            (* index)++;
//            break;

//        case 36045545:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[42], sizeof(LCD_PAGE_COLLECTIONS[42]));
//            (* index)++;
//            break;

//        case 36145245:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[43], sizeof(LCD_PAGE_COLLECTIONS[43]));
//            (* index)++;
//            break;

//        case 36145545:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[44], sizeof(LCD_PAGE_COLLECTIONS[44]));
//            (* index)++;
//            break;

//        case 36245245:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[45], sizeof(LCD_PAGE_COLLECTIONS[45]));
//            (* index)++;
//            break;

//        case 36245545:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[46], sizeof(LCD_PAGE_COLLECTIONS[46]));
//            (* index)++;
//            break;

//        case 36345245:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[47], sizeof(LCD_PAGE_COLLECTIONS[47]));
//            (* index)++;
//            break;

//        case 36345545:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[48], sizeof(LCD_PAGE_COLLECTIONS[48]));
//            (* index)++;
//            break;

//        case 36445245:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[49], sizeof(LCD_PAGE_COLLECTIONS[49]));
//            (* index)++;
//            break;

//        case 36445545:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[50], sizeof(LCD_PAGE_COLLECTIONS[50]));
//            (* index)++;
//            break;

//        case 46045245:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[51], sizeof(LCD_PAGE_COLLECTIONS[51]));
//            (* index)++;
//            break;

//        case 46045545:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[52], sizeof(LCD_PAGE_COLLECTIONS[52]));
//            (* index)++;
//            break;

//        case 46145245:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[53], sizeof(LCD_PAGE_COLLECTIONS[53]));
//            (* index)++;
//            break;

//        case 46145545:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[54], sizeof(LCD_PAGE_COLLECTIONS[54]));
//            (* index)++;
//            break;

//        case 46245245:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[55], sizeof(LCD_PAGE_COLLECTIONS[55]));
//            (* index)++;
//            break;

//        case 46245545:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[56], sizeof(LCD_PAGE_COLLECTIONS[56]));
//            (* index)++;
//            break;

//        case 46345245:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[57], sizeof(LCD_PAGE_COLLECTIONS[57]));
//            (* index)++;
//            break;

//        case 46345545:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[58], sizeof(LCD_PAGE_COLLECTIONS[58]));
//            (* index)++;
//            break;

//        case 46445245:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[59], sizeof(LCD_PAGE_COLLECTIONS[59]));
//            (* index)++;
//            break;

//        case 46445545:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[60], sizeof(LCD_PAGE_COLLECTIONS[60]));
//            (* index)++;
//            break;

//        case 20:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[61], sizeof(LCD_PAGE_COLLECTIONS[61]));
//            (* index)++;
//            break;

//        case 9610:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[62], sizeof(LCD_PAGE_COLLECTIONS[62]));
//            (* index)++;
//            break;


//        case 9620:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[63], sizeof(LCD_PAGE_COLLECTIONS[63]));
//            (* index)++;
//            break;

//        case 91:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[64], sizeof(LCD_PAGE_COLLECTIONS[64]));
//            (* index)++;
//            break;

//        case 92:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[65], sizeof(LCD_PAGE_COLLECTIONS[65]));
//            (* index)++;
//            break;

//        case 1370:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[66], sizeof(LCD_PAGE_COLLECTIONS[66]));
//            (* index)++;
//            break;

//        case 1470:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[67], sizeof(LCD_PAGE_COLLECTIONS[67]));
//            (* index)++;
//            break;

//        case 3170:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[68], sizeof(LCD_PAGE_COLLECTIONS[68]));
//            (* index)++;
//            break;

//        case 5170:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[69], sizeof(LCD_PAGE_COLLECTIONS[69]));
//            (* index)++;
//            break;

//        case 7170:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[70], sizeof(LCD_PAGE_COLLECTIONS[70]));
//            (* index)++;
//            break;

//        case 3270:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[71], sizeof(LCD_PAGE_COLLECTIONS[71]));
//            (* index)++;
//            break;

//        case 5270:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[72], sizeof(LCD_PAGE_COLLECTIONS[72]));
//            (* index)++;
//            break;

//        case 7270:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[73], sizeof(LCD_PAGE_COLLECTIONS[73]));
//            (* index)++;
//            break;

//        case 3370:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[74], sizeof(LCD_PAGE_COLLECTIONS[74]));
//            (* index)++;
//            break;

//        case 5370:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[75], sizeof(LCD_PAGE_COLLECTIONS[75]));
//            (* index)++;
//            break;

//        case 7370:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[76], sizeof(LCD_PAGE_COLLECTIONS[76]));
//            (* index)++;
//            break;

//        case 1570:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[77], sizeof(LCD_PAGE_COLLECTIONS[77]));
//            (* index)++;
//            break;

//        case 170:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[78], sizeof(LCD_PAGE_COLLECTIONS[78]));
//            (* index)++;
//            break;

//        case 270:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[79], sizeof(LCD_PAGE_COLLECTIONS[79]));
//            (* index)++;
//            break;

//        case 370:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[80], sizeof(LCD_PAGE_COLLECTIONS[80]));
//            (* index)++;
//            break;

//        case 470:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[81], sizeof(LCD_PAGE_COLLECTIONS[81]));
//            (* index)++;
//            break;

//        case 9663:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[82], sizeof(LCD_PAGE_COLLECTIONS[82]));
//            (* index)++;
//            break;

//        case 18010:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[83], sizeof(LCD_PAGE_COLLECTIONS[83]));
//            (* index)++;
//            break;

//        case 18111:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[84], sizeof(LCD_PAGE_COLLECTIONS[84]));
//            (* index)++;
//            break;

//        case 18212:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[85], sizeof(LCD_PAGE_COLLECTIONS[85]));
//            (* index)++;
//            break;

//        case 18313:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[86], sizeof(LCD_PAGE_COLLECTIONS[86]));
//            (* index)++;
//            break;

//        case 18414:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[87], sizeof(LCD_PAGE_COLLECTIONS[87]));
//            (* index)++;
//            break;

//        case 28010:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[88], sizeof(LCD_PAGE_COLLECTIONS[88]));
//            (* index)++;
//            break;

//        case 28111:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[89], sizeof(LCD_PAGE_COLLECTIONS[89]));
//            (* index)++;
//            break;

//        case 28212:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[90], sizeof(LCD_PAGE_COLLECTIONS[90]));
//            (* index)++;
//            break;

//        case 28313:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[91], sizeof(LCD_PAGE_COLLECTIONS[91]));
//            (* index)++;
//            break;

//        case 28414:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[92], sizeof(LCD_PAGE_COLLECTIONS[92]));
//            (* index)++;
//            break;

//        case 38010:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[93], sizeof(LCD_PAGE_COLLECTIONS[93]));
//            (* index)++;
//            break;

//        case 38111:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[94], sizeof(LCD_PAGE_COLLECTIONS[94]));
//            (* index)++;
//            break;

//        case 38212:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[95], sizeof(LCD_PAGE_COLLECTIONS[95]));
//            (* index)++;
//            break;

//        case 38313:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[96], sizeof(LCD_PAGE_COLLECTIONS[96]));
//            (* index)++;
//            break;

//        case 38414:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[97], sizeof(LCD_PAGE_COLLECTIONS[97]));
//            (* index)++;
//            break;

//        case 48010:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[98], sizeof(LCD_PAGE_COLLECTIONS[98]));
//            (* index)++;
//            break;

//        case 48111:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[99], sizeof(LCD_PAGE_COLLECTIONS[99]));
//            (* index)++;
//            break;

//        case 48212:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[100], sizeof(LCD_PAGE_COLLECTIONS[100]));
//            (* index)++;
//            break;

//        case 48313:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[101], sizeof(LCD_PAGE_COLLECTIONS[101]));
//            (* index)++;
//            break;

//        case 48414:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[102], sizeof(LCD_PAGE_COLLECTIONS[102]));
//            (* index)++;
//            break;

//        case 18020:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[103], sizeof(LCD_PAGE_COLLECTIONS[103]));
//            (* index)++;
//            break;

//        case 18121:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[104], sizeof(LCD_PAGE_COLLECTIONS[104]));
//            (* index)++;
//            break;

//        case 18222:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[105], sizeof(LCD_PAGE_COLLECTIONS[105]));
//            (* index)++;
//            break;

//        case 18323:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[106], sizeof(LCD_PAGE_COLLECTIONS[106]));
//            (* index)++;
//            break;

//        case 18424:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[107], sizeof(LCD_PAGE_COLLECTIONS[107]));
//            (* index)++;
//            break;

//        case 28020:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[108], sizeof(LCD_PAGE_COLLECTIONS[108]));
//            (* index)++;
//            break;

//        case 28121:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[109], sizeof(LCD_PAGE_COLLECTIONS[109]));
//            (* index)++;
//            break;

//        case 28222:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[110], sizeof(LCD_PAGE_COLLECTIONS[110]));
//            (* index)++;
//            break;

//        case 28323:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[111], sizeof(LCD_PAGE_COLLECTIONS[111]));
//            (* index)++;
//            break;

//        case 28424:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[112], sizeof(LCD_PAGE_COLLECTIONS[112]));
//            (* index)++;
//            break;

//        case 38020:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[113], sizeof(LCD_PAGE_COLLECTIONS[113]));
//            (* index)++;
//            break;

//        case 38121:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[114], sizeof(LCD_PAGE_COLLECTIONS[114]));
//            (* index)++;
//            break;

//        case 38222:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[115], sizeof(LCD_PAGE_COLLECTIONS[115]));
//            (* index)++;
//            break;

//        case 38323:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[116], sizeof(LCD_PAGE_COLLECTIONS[116]));
//            (* index)++;
//            break;

//        case 38424:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[117], sizeof(LCD_PAGE_COLLECTIONS[117]));
//            (* index)++;
//            break;

//        case 48020:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[118], sizeof(LCD_PAGE_COLLECTIONS[118]));
//            (* index)++;
//            break;

//        case 48121:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[119], sizeof(LCD_PAGE_COLLECTIONS[119]));
//            (* index)++;
//            break;

//        case 48222:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[120], sizeof(LCD_PAGE_COLLECTIONS[120]));
//            (* index)++;
//            break;

//        case 48323:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[121], sizeof(LCD_PAGE_COLLECTIONS[121]));
//            (* index)++;
//            break;

//        case 48424:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[122], sizeof(LCD_PAGE_COLLECTIONS[122]));
//            (* index)++;
//            break;

//        case 18030:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[123], sizeof(LCD_PAGE_COLLECTIONS[123]));
//            (* index)++;
//            break;

//        case 18131:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[124], sizeof(LCD_PAGE_COLLECTIONS[124]));
//            (* index)++;
//            break;

//        case 18232:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[125], sizeof(LCD_PAGE_COLLECTIONS[125]));
//            (* index)++;
//            break;

//        case 18333:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[126], sizeof(LCD_PAGE_COLLECTIONS[126]));
//            (* index)++;
//            break;

//        case 18434:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[127], sizeof(LCD_PAGE_COLLECTIONS[127]));
//            (* index)++;
//            break;

//        case 28030:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[128], sizeof(LCD_PAGE_COLLECTIONS[128]));
//            (* index)++;
//            break;

//        case 28131:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[129], sizeof(LCD_PAGE_COLLECTIONS[129]));
//            (* index)++;
//            break;

//        case 28232:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[130], sizeof(LCD_PAGE_COLLECTIONS[130]));
//            (* index)++;
//            break;

//        case 28333:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[131], sizeof(LCD_PAGE_COLLECTIONS[131]));
//            (* index)++;
//            break;

//        case 28434:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[132], sizeof(LCD_PAGE_COLLECTIONS[132]));
//            (* index)++;
//            break;

//        case 38030:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[133], sizeof(LCD_PAGE_COLLECTIONS[133]));
//            (* index)++;
//            break;

//        case 38131:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[134], sizeof(LCD_PAGE_COLLECTIONS[134]));
//            (* index)++;
//            break;

//        case 38232:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[135], sizeof(LCD_PAGE_COLLECTIONS[135]));
//            (* index)++;
//            break;

//        case 38333:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[136], sizeof(LCD_PAGE_COLLECTIONS[136]));
//            (* index)++;
//            break;

//        case 38434:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[137], sizeof(LCD_PAGE_COLLECTIONS[137]));
//            (* index)++;
//            break;

//        case 48030:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[138], sizeof(LCD_PAGE_COLLECTIONS[138]));
//            (* index)++;
//            break;

//        case 48131:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[139], sizeof(LCD_PAGE_COLLECTIONS[139]));
//            (* index)++;
//            break;

//        case 48232:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[140], sizeof(LCD_PAGE_COLLECTIONS[140]));
//            (* index)++;
//            break;

//        case 48333:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[141], sizeof(LCD_PAGE_COLLECTIONS[141]));
//            (* index)++;
//            break;

//        case 48434:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[142], sizeof(LCD_PAGE_COLLECTIONS[142]));
//            (* index)++;
//            break;

//        case 18040:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[143], sizeof(LCD_PAGE_COLLECTIONS[143]));
//            (* index)++;
//            break;

//        case 18141:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[144], sizeof(LCD_PAGE_COLLECTIONS[144]));
//            (* index)++;
//            break;

//        case 18242:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[145], sizeof(LCD_PAGE_COLLECTIONS[145]));
//            (* index)++;
//            break;

//        case 18343:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[146], sizeof(LCD_PAGE_COLLECTIONS[146]));
//            (* index)++;
//            break;

//        case 18444:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[147], sizeof(LCD_PAGE_COLLECTIONS[147]));
//            (* index)++;
//            break;

//        case 28040:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[148], sizeof(LCD_PAGE_COLLECTIONS[148]));
//            (* index)++;
//            break;

//        case 28141:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[149], sizeof(LCD_PAGE_COLLECTIONS[149]));
//            (* index)++;
//            break;

//        case 28242:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[150], sizeof(LCD_PAGE_COLLECTIONS[150]));
//            (* index)++;
//            break;

//        case 28343:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[151], sizeof(LCD_PAGE_COLLECTIONS[151]));
//            (* index)++;
//            break;

//        case 28444:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[152], sizeof(LCD_PAGE_COLLECTIONS[152]));
//            (* index)++;
//            break;

//        case 38040:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[153], sizeof(LCD_PAGE_COLLECTIONS[153]));
//            (* index)++;
//            break;

//        case 38141:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[154], sizeof(LCD_PAGE_COLLECTIONS[154]));
//            (* index)++;
//            break;

//        case 38242:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[155], sizeof(LCD_PAGE_COLLECTIONS[155]));
//            (* index)++;
//            break;

//        case 38343:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[156], sizeof(LCD_PAGE_COLLECTIONS[156]));
//            (* index)++;
//            break;

//        case 38444:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[157], sizeof(LCD_PAGE_COLLECTIONS[157]));
//            (* index)++;
//            break;

//        case 48040:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[158], sizeof(LCD_PAGE_COLLECTIONS[158]));
//            (* index)++;
//            break;

//        case 48141:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[159], sizeof(LCD_PAGE_COLLECTIONS[159]));
//            (* index)++;
//            break;

//        case 48242:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[160], sizeof(LCD_PAGE_COLLECTIONS[160]));
//            (* index)++;
//            break;

//        case 48343:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[161], sizeof(LCD_PAGE_COLLECTIONS[161]));
//            (* index)++;
//            break;

//        case 48444:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[162], sizeof(LCD_PAGE_COLLECTIONS[162]));
//            (* index)++;
//            break;

//        case 18050:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[163], sizeof(LCD_PAGE_COLLECTIONS[163]));
//            (* index)++;
//            break;

//        case 18151:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[164], sizeof(LCD_PAGE_COLLECTIONS[164]));
//            (* index)++;
//            break;

//        case 18252:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[165], sizeof(LCD_PAGE_COLLECTIONS[165]));
//            (* index)++;
//            break;

//        case 18353:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[166], sizeof(LCD_PAGE_COLLECTIONS[166]));
//            (* index)++;
//            break;

//        case 18454:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[167], sizeof(LCD_PAGE_COLLECTIONS[167]));
//            (* index)++;
//            break;

//        case 28050:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[168], sizeof(LCD_PAGE_COLLECTIONS[168]));
//            (* index)++;
//            break;

//        case 28151:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[169], sizeof(LCD_PAGE_COLLECTIONS[169]));
//            (* index)++;
//            break;

//        case 28252:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[170], sizeof(LCD_PAGE_COLLECTIONS[170]));
//            (* index)++;
//            break;

//        case 28353:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[171], sizeof(LCD_PAGE_COLLECTIONS[171]));
//            (* index)++;
//            break;

//        case 28454:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[172], sizeof(LCD_PAGE_COLLECTIONS[172]));
//            (* index)++;
//            break;

//        case 38050:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[173], sizeof(LCD_PAGE_COLLECTIONS[173]));
//            (* index)++;
//            break;

//        case 38151:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[174], sizeof(LCD_PAGE_COLLECTIONS[174]));
//            (* index)++;
//            break;

//        case 38252:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[175], sizeof(LCD_PAGE_COLLECTIONS[175]));
//            (* index)++;
//            break;

//        case 38353:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[176], sizeof(LCD_PAGE_COLLECTIONS[176]));
//            (* index)++;
//            break;

//        case 38454:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[177], sizeof(LCD_PAGE_COLLECTIONS[177]));
//            (* index)++;
//            break;

//        case 48050:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[178], sizeof(LCD_PAGE_COLLECTIONS[178]));
//            (* index)++;
//            break;

//        case 48151:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[179], sizeof(LCD_PAGE_COLLECTIONS[179]));
//            (* index)++;
//            break;

//        case 48252:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[180], sizeof(LCD_PAGE_COLLECTIONS[180]));
//            (* index)++;
//            break;

//        case 48353:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[181], sizeof(LCD_PAGE_COLLECTIONS[181]));
//            (* index)++;
//            break;

//        case 48454:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[182], sizeof(LCD_PAGE_COLLECTIONS[182]));
//            (* index)++;
//            break;

//        case 18060:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[183], sizeof(LCD_PAGE_COLLECTIONS[183]));
//            (* index)++;
//            break;

//        case 18161:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[184], sizeof(LCD_PAGE_COLLECTIONS[184]));
//            (* index)++;
//            break;

//        case 18262:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[185], sizeof(LCD_PAGE_COLLECTIONS[185]));
//            (* index)++;
//            break;

//        case 18363:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[186], sizeof(LCD_PAGE_COLLECTIONS[186]));
//            (* index)++;
//            break;

//        case 18464:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[187], sizeof(LCD_PAGE_COLLECTIONS[187]));
//            (* index)++;
//            break;

//        case 28060:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[188], sizeof(LCD_PAGE_COLLECTIONS[188]));
//            (* index)++;
//            break;

//        case 28161:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[189], sizeof(LCD_PAGE_COLLECTIONS[189]));
//            (* index)++;
//            break;

//        case 28262:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[190], sizeof(LCD_PAGE_COLLECTIONS[190]));
//            (* index)++;
//            break;

//        case 28363:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[191], sizeof(LCD_PAGE_COLLECTIONS[191]));
//            (* index)++;
//            break;

//        case 28464:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[192], sizeof(LCD_PAGE_COLLECTIONS[192]));
//            (* index)++;
//            break;

//        case 38060:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[193], sizeof(LCD_PAGE_COLLECTIONS[193]));
//            (* index)++;
//            break;

//        case 38161:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[194], sizeof(LCD_PAGE_COLLECTIONS[194]));
//            (* index)++;
//            break;

//        case 38262:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[195], sizeof(LCD_PAGE_COLLECTIONS[195]));
//            (* index)++;
//            break;

//        case 38363:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[196], sizeof(LCD_PAGE_COLLECTIONS[196]));
//            (* index)++;
//            break;

//        case 38464:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[197], sizeof(LCD_PAGE_COLLECTIONS[197]));
//            (* index)++;
//            break;

//        case 48060:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[198], sizeof(LCD_PAGE_COLLECTIONS[198]));
//            (* index)++;
//            break;

//        case 48161:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[199], sizeof(LCD_PAGE_COLLECTIONS[199]));
//            (* index)++;
//            break;

//        case 48262:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[200], sizeof(LCD_PAGE_COLLECTIONS[200]));
//            (* index)++;
//            break;

//        case 48363:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[201], sizeof(LCD_PAGE_COLLECTIONS[201]));
//            (* index)++;
//            break;

//        case 48464:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[202], sizeof(LCD_PAGE_COLLECTIONS[202]));
//            (* index)++;
//            break;

//        case 16035235:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[203], sizeof(LCD_PAGE_COLLECTIONS[203]));
//            (* index)++;
//            break;

//        case 16035535:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[204], sizeof(LCD_PAGE_COLLECTIONS[204]));
//            (* index)++;
//            break;

//        case 16135235:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[205], sizeof(LCD_PAGE_COLLECTIONS[205]));
//            (* index)++;
//            break;

//        case 16135535:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[206], sizeof(LCD_PAGE_COLLECTIONS[206]));
//            (* index)++;
//            break;

//        case 16235235:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[207], sizeof(LCD_PAGE_COLLECTIONS[207]));
//            (* index)++;
//            break;

//        case 16235535:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[208], sizeof(LCD_PAGE_COLLECTIONS[208]));
//            (* index)++;
//            break;

//        case 16335235:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[209], sizeof(LCD_PAGE_COLLECTIONS[209]));
//            (* index)++;
//            break;

//        case 16335535:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[210], sizeof(LCD_PAGE_COLLECTIONS[210]));
//            (* index)++;
//            break;

//        case 16435235:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[211], sizeof(LCD_PAGE_COLLECTIONS[211]));
//            (* index)++;
//            break;

//        case 16435535:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[212], sizeof(LCD_PAGE_COLLECTIONS[212]));
//            (* index)++;
//            break;

//        case 26035235:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[213], sizeof(LCD_PAGE_COLLECTIONS[213]));
//            (* index)++;
//            break;

//        case 26035535:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[214], sizeof(LCD_PAGE_COLLECTIONS[214]));
//            (* index)++;
//            break;

//        case 26135235:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[215], sizeof(LCD_PAGE_COLLECTIONS[215]));
//            (* index)++;
//            break;

//        case 26135535:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[216], sizeof(LCD_PAGE_COLLECTIONS[216]));
//            (* index)++;
//            break;

//        case 26235235:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[217], sizeof(LCD_PAGE_COLLECTIONS[217]));
//            (* index)++;
//            break;

//        case 26235535:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[218], sizeof(LCD_PAGE_COLLECTIONS[218]));
//            (* index)++;
//            break;

//        case 26335235:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[219], sizeof(LCD_PAGE_COLLECTIONS[219]));
//            (* index)++;
//            break;

//        case 26335535:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[220], sizeof(LCD_PAGE_COLLECTIONS[220]));
//            (* index)++;
//            break;

//        case 26435235:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[221], sizeof(LCD_PAGE_COLLECTIONS[221]));
//            (* index)++;
//            break;

//        case 26435535:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[222], sizeof(LCD_PAGE_COLLECTIONS[222]));
//            (* index)++;
//            break;

//        case 36035235:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[223], sizeof(LCD_PAGE_COLLECTIONS[223]));
//            (* index)++;
//            break;

//        case 36035535:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[224], sizeof(LCD_PAGE_COLLECTIONS[224]));
//            (* index)++;
//            break;

//        case 36135235:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[225], sizeof(LCD_PAGE_COLLECTIONS[225]));
//            (* index)++;
//            break;

//        case 36135535:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[226], sizeof(LCD_PAGE_COLLECTIONS[226]));
//            (* index)++;
//            break;

//        case 36235235:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[227], sizeof(LCD_PAGE_COLLECTIONS[227]));
//            (* index)++;
//            break;

//        case 36235535:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[228], sizeof(LCD_PAGE_COLLECTIONS[228]));
//            (* index)++;
//            break;

//        case 36335235:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[229], sizeof(LCD_PAGE_COLLECTIONS[229]));
//            (* index)++;
//            break;

//        case 36335535:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[230], sizeof(LCD_PAGE_COLLECTIONS[230]));
//            (* index)++;
//            break;

//        case 36435235:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[231], sizeof(LCD_PAGE_COLLECTIONS[231]));
//            (* index)++;
//            break;

//        case 36435535:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[232], sizeof(LCD_PAGE_COLLECTIONS[232]));
//            (* index)++;
//            break;

//        case 46035235:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[233], sizeof(LCD_PAGE_COLLECTIONS[233]));
//            (* index)++;
//            break;

//        case 46035535:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[234], sizeof(LCD_PAGE_COLLECTIONS[234]));
//            (* index)++;
//            break;

//        case 46135235:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[235], sizeof(LCD_PAGE_COLLECTIONS[235]));
//            (* index)++;
//            break;

//        case 46135535:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[236], sizeof(LCD_PAGE_COLLECTIONS[236]));
//            (* index)++;
//            break;

//        case 46235235:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[237], sizeof(LCD_PAGE_COLLECTIONS[237]));
//            (* index)++;
//            break;

//        case 46235535:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[238], sizeof(LCD_PAGE_COLLECTIONS[238]));
//            (* index)++;
//            break;

//        case 46335235:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[239], sizeof(LCD_PAGE_COLLECTIONS[239]));
//            (* index)++;
//            break;

//        case 46335535:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[240], sizeof(LCD_PAGE_COLLECTIONS[240]));
//            (* index)++;
//            break;

//        case 46435235:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[241], sizeof(LCD_PAGE_COLLECTIONS[241]));
//            (* index)++;
//            break;

//        case 46435535:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[242], sizeof(LCD_PAGE_COLLECTIONS[242]));
//            (* index)++;
//            break;

//        case 1602:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[243], sizeof(LCD_PAGE_COLLECTIONS[243]));
//            (* index)++;
//            break;

//        case 16021:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[244], sizeof(LCD_PAGE_COLLECTIONS[244]));
//            (* index)++;
//            break;

//        case 161211:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[245], sizeof(LCD_PAGE_COLLECTIONS[245]));
//            (* index)++;
//            break;

//        case 16121:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[246], sizeof(LCD_PAGE_COLLECTIONS[246]));
//            (* index)++;
//            break;

//        case 162211:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[247], sizeof(LCD_PAGE_COLLECTIONS[247]));
//            (* index)++;
//            break;

//        case 16221:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[248], sizeof(LCD_PAGE_COLLECTIONS[248]));
//            (* index)++;
//            break;

//        case 163211:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[249], sizeof(LCD_PAGE_COLLECTIONS[249]));
//            (* index)++;
//            break;

//        case 16321:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[250], sizeof(LCD_PAGE_COLLECTIONS[250]));
//            (* index)++;
//            break;

//        case 164211:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[251], sizeof(LCD_PAGE_COLLECTIONS[251]));
//            (* index)++;
//            break;

//        case 16421:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[252], sizeof(LCD_PAGE_COLLECTIONS[252]));
//            (* index)++;
//            break;

//        case 2602:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[253], sizeof(LCD_PAGE_COLLECTIONS[253]));
//            (* index)++;
//            break;

//        case 26021:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[254], sizeof(LCD_PAGE_COLLECTIONS[254]));
//            (* index)++;
//            break;

//        case 261211:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[255], sizeof(LCD_PAGE_COLLECTIONS[255]));
//            (* index)++;
//            break;

//        case 26121:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[256], sizeof(LCD_PAGE_COLLECTIONS[256]));
//            (* index)++;
//            break;

//        case 262211:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[257], sizeof(LCD_PAGE_COLLECTIONS[257]));
//            (* index)++;
//            break;

//        case 26221:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[258], sizeof(LCD_PAGE_COLLECTIONS[258]));
//            (* index)++;
//            break;

//        case 263211:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[259], sizeof(LCD_PAGE_COLLECTIONS[259]));
//            (* index)++;
//            break;

//        case 26321:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[260], sizeof(LCD_PAGE_COLLECTIONS[260]));
//            (* index)++;
//            break;

//        case 264211:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[261], sizeof(LCD_PAGE_COLLECTIONS[261]));
//            (* index)++;
//            break;

//        case 26421:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[262], sizeof(LCD_PAGE_COLLECTIONS[262]));
//            (* index)++;
//            break;

//        case 3602:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[263], sizeof(LCD_PAGE_COLLECTIONS[263]));
//            (* index)++;
//            break;

//        case 36021:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[264], sizeof(LCD_PAGE_COLLECTIONS[264]));
//            (* index)++;
//            break;

//        case 361211:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[265], sizeof(LCD_PAGE_COLLECTIONS[265]));
//            (* index)++;
//            break;

//        case 36121:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[266], sizeof(LCD_PAGE_COLLECTIONS[266]));
//            (* index)++;
//            break;

//        case 362211:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[267], sizeof(LCD_PAGE_COLLECTIONS[267]));
//            (* index)++;
//            break;

//        case 36221:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[268], sizeof(LCD_PAGE_COLLECTIONS[268]));
//            (* index)++;
//            break;

//        case 363211:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[269], sizeof(LCD_PAGE_COLLECTIONS[269]));
//            (* index)++;
//            break;

//        case 36321:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[270], sizeof(LCD_PAGE_COLLECTIONS[270]));
//            (* index)++;
//            break;

//        case 364211:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[271], sizeof(LCD_PAGE_COLLECTIONS[271]));
//            (* index)++;
//            break;

//        case 36421:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[272], sizeof(LCD_PAGE_COLLECTIONS[272]));
//            (* index)++;
//            break;

//        case 4602:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[273], sizeof(LCD_PAGE_COLLECTIONS[273]));
//            (* index)++;
//            break;

//        case 46021:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[274], sizeof(LCD_PAGE_COLLECTIONS[274]));
//            (* index)++;
//            break;

//        case 461211:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[275], sizeof(LCD_PAGE_COLLECTIONS[275]));
//            (* index)++;
//            break;

//        case 46121:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[276], sizeof(LCD_PAGE_COLLECTIONS[276]));
//            (* index)++;
//            break;

//        case 462211:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[277], sizeof(LCD_PAGE_COLLECTIONS[277]));
//            (* index)++;
//            break;

//        case 46221:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[278], sizeof(LCD_PAGE_COLLECTIONS[278]));
//            (* index)++;
//            break;

//        case 463211:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[279], sizeof(LCD_PAGE_COLLECTIONS[279]));
//            (* index)++;
//            break;

//        case 46321:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[280], sizeof(LCD_PAGE_COLLECTIONS[280]));
//            (* index)++;
//            break;

//        case 464211:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[281], sizeof(LCD_PAGE_COLLECTIONS[281]));
//            (* index)++;
//            break;

//        case 46421:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[282], sizeof(LCD_PAGE_COLLECTIONS[282]));
//            (* index)++;
//            break;

//        case 1581:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[283], sizeof(LCD_PAGE_COLLECTIONS[283]));
//            (* index)++;
//            break;

//        case 1582:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[284], sizeof(LCD_PAGE_COLLECTIONS[284]));
//            (* index)++;
//            break;

//        case 1583:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[285], sizeof(LCD_PAGE_COLLECTIONS[285]));
//            (* index)++;
//            break;

//        case 580:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[286], sizeof(LCD_PAGE_COLLECTIONS[286]));
//            (* index)++;
//            break;

//        case 581:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[287], sizeof(LCD_PAGE_COLLECTIONS[287]));
//            (* index)++;
//            break;

//        case 582:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[288], sizeof(LCD_PAGE_COLLECTIONS[288]));
//            (* index)++;
//            break;

//        case 583:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[289], sizeof(LCD_PAGE_COLLECTIONS[289]));
//            (* index)++;
//            break;

//        case 680:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[290], sizeof(LCD_PAGE_COLLECTIONS[290]));
//            (* index)++;
//            break;

//        case 681:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[291], sizeof(LCD_PAGE_COLLECTIONS[291]));
//            (* index)++;
//            break;

//        case 682:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[292], sizeof(LCD_PAGE_COLLECTIONS[292]));
//            (* index)++;
//            break;

//        case 683:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[293], sizeof(LCD_PAGE_COLLECTIONS[293]));
//            (* index)++;
//            break;

//        case 780:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[294], sizeof(LCD_PAGE_COLLECTIONS[294]));
//            (* index)++;
//            break;

//        case 781:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[295], sizeof(LCD_PAGE_COLLECTIONS[295]));
//            (* index)++;
//            break;

//        case 782:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[296], sizeof(LCD_PAGE_COLLECTIONS[296]));
//            (* index)++;
//            break;

//        case 783:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[297], sizeof(LCD_PAGE_COLLECTIONS[297]));
//            (* index)++;
//            break;

//        case 880:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[298], sizeof(LCD_PAGE_COLLECTIONS[298]));
//            (* index)++;
//            break;

//        case 881:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[299], sizeof(LCD_PAGE_COLLECTIONS[299]));
//            (* index)++;
//            break;

//        case 882:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[300], sizeof(LCD_PAGE_COLLECTIONS[300]));
//            (* index)++;
//            break;

//        case 883:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[301], sizeof(LCD_PAGE_COLLECTIONS[301]));
//            (* index)++;
//            break;

//        case 158010:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[302], sizeof(LCD_PAGE_COLLECTIONS[302]));
//            (* index)++;
//            break;

//        case 58010:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[303], sizeof(LCD_PAGE_COLLECTIONS[303]));
//            (* index)++;
//            break;

//        case 68010:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[304], sizeof(LCD_PAGE_COLLECTIONS[304]));
//            (* index)++;
//            break;

//        case 78010:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[305], sizeof(LCD_PAGE_COLLECTIONS[305]));
//            (* index)++;
//            break;

//        case 88010:
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[306], sizeof(LCD_PAGE_COLLECTIONS[306]));
//            (* index)++;
//            break;

//        case 16045546: //1.6.0时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[307], sizeof(LCD_PAGE_COLLECTIONS[307]));
//            (* index)++;
//            break;

//        case 16145546: //1.6.0时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[308], sizeof(LCD_PAGE_COLLECTIONS[308]));
//            (* index)++;
//            break;

//        case 16245546: //1.6.0时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[309], sizeof(LCD_PAGE_COLLECTIONS[309]));
//            (* index)++;
//            break;

//        case 16345546: //1.6.0时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[310], sizeof(LCD_PAGE_COLLECTIONS[310]));
//            (* index)++;
//            break;

//        case 16445546: //1.6.0时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[311], sizeof(LCD_PAGE_COLLECTIONS[311]));
//            (* index)++;
//            break;


//        case 26045546: //1.6.0时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[312], sizeof(LCD_PAGE_COLLECTIONS[312]));
//            (* index)++;
//            break;

//        case 26145546: //1.6.0时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[313], sizeof(LCD_PAGE_COLLECTIONS[313]));
//            (* index)++;
//            break;

//        case 26245546: //1.6.0时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[314], sizeof(LCD_PAGE_COLLECTIONS[314]));
//            (* index)++;
//            break;

//        case 26345546: //1.6.0时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[315], sizeof(LCD_PAGE_COLLECTIONS[315]));
//            (* index)++;
//            break;

//        case 26445546: //1.6.0时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[316], sizeof(LCD_PAGE_COLLECTIONS[316]));
//            (* index)++;
//            break;

//        case 36045546: //1.6.0时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[317], sizeof(LCD_PAGE_COLLECTIONS[317]));
//            (* index)++;
//            break;

//        case 36145546: //1.6.0时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[318], sizeof(LCD_PAGE_COLLECTIONS[318]));
//            (* index)++;
//            break;

//        case 36245546: //1.6.0时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[319], sizeof(LCD_PAGE_COLLECTIONS[319]));
//            (* index)++;
//            break;

//        case 36345546: //1.6.0时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[320], sizeof(LCD_PAGE_COLLECTIONS[320]));
//            (* index)++;
//            break;

//        case 36445546: //1.6.0时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[321], sizeof(LCD_PAGE_COLLECTIONS[321]));
//            (* index)++;
//            break;

//        case 46045546: //1.6.0时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[322], sizeof(LCD_PAGE_COLLECTIONS[322]));
//            (* index)++;
//            break;

//        case 46145546: //1.6.0时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[323], sizeof(LCD_PAGE_COLLECTIONS[323]));
//            (* index)++;
//            break;

//        case 46245546: //1.6.0时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[324], sizeof(LCD_PAGE_COLLECTIONS[324]));
//            (* index)++;
//            break;

//        case 46345546: //1.6.0时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[325], sizeof(LCD_PAGE_COLLECTIONS[325]));
//            (* index)++;
//            break;

//        case 46445546: //1.6.0时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[326], sizeof(LCD_PAGE_COLLECTIONS[326]));
//            (* index)++;
//            break;


//        case 16035536: //1.6.0.1时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[327], sizeof(LCD_PAGE_COLLECTIONS[327]));
//            (* index)++;
//            break;

//        case 16135536: //1.6.1.1时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[328], sizeof(LCD_PAGE_COLLECTIONS[328]));
//            (* index)++;
//            break;

//        case 16235536: //1.6.2.1时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[329], sizeof(LCD_PAGE_COLLECTIONS[329]));
//            (* index)++;
//            break;

//        case 16335536: //1.6.0时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[330], sizeof(LCD_PAGE_COLLECTIONS[330]));
//            (* index)++;
//            break;

//        case 16435536: //1.6.0时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[331], sizeof(LCD_PAGE_COLLECTIONS[331]));
//            (* index)++;
//            break;


//        case 26035536: //1.6.0时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[332], sizeof(LCD_PAGE_COLLECTIONS[332]));
//            (* index)++;
//            break;

//        case 26135536: //1.6.0时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[333], sizeof(LCD_PAGE_COLLECTIONS[333]));
//            (* index)++;
//            break;

//        case 26235536: //1.6.0时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[334], sizeof(LCD_PAGE_COLLECTIONS[334]));
//            (* index)++;
//            break;

//        case 26335536: //1.6.0时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[335], sizeof(LCD_PAGE_COLLECTIONS[335]));
//            (* index)++;
//            break;

//        case 26435536: //1.6.0时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[336], sizeof(LCD_PAGE_COLLECTIONS[336]));
//            (* index)++;
//            break;

//        case 36035536: //1.6.0时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[337], sizeof(LCD_PAGE_COLLECTIONS[337]));
//            (* index)++;
//            break;

//        case 36135536: //1.6.0时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[338], sizeof(LCD_PAGE_COLLECTIONS[338]));
//            (* index)++;
//            break;

//        case 36235536: //1.6.0时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[339], sizeof(LCD_PAGE_COLLECTIONS[339]));
//            (* index)++;
//            break;

//        case 36335536: //1.6.0时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[340], sizeof(LCD_PAGE_COLLECTIONS[340]));
//            (* index)++;
//            break;

//        case 36435536: //1.6.0时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[341], sizeof(LCD_PAGE_COLLECTIONS[341]));
//            (* index)++;
//            break;

//        case 46035536: //1.6.0时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[342], sizeof(LCD_PAGE_COLLECTIONS[342]));
//            (* index)++;
//            break;

//        case 46135536: //1.6.0时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[343], sizeof(LCD_PAGE_COLLECTIONS[343]));
//            (* index)++;
//            break;

//        case 46235536: //1.6.0时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[344], sizeof(LCD_PAGE_COLLECTIONS[344]));
//            (* index)++;
//            break;

//        case 46335536: //1.6.0时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[345], sizeof(LCD_PAGE_COLLECTIONS[345]));
//            (* index)++;
//            break;

//        case 46435536: //1.6.0时间
//            memcpy((void *)&NEW_LCD_PAGE_COLLECTIONS[(* index)], &LCD_PAGE_COLLECTIONS[346], sizeof(LCD_PAGE_COLLECTIONS[346]));
//            (* index)++;
//            break;



//    }




void screen_page_add(const char* screen_coding_values, int* index)
{
    int target_coding_values = string_to_int(screen_coding_values);

    if(target_coding_values == 16045545 || target_coding_values == 16145545 || target_coding_values == 16245545 || target_coding_values == 16345545 || target_coding_values == 16445545
            || target_coding_values == 26045545 || target_coding_values == 26145545 || target_coding_values == 26245545 || target_coding_values == 26345545 || target_coding_values == 26445545
            || target_coding_values == 36045545 || target_coding_values == 36145545 || target_coding_values == 36245545 || target_coding_values == 36345545 || target_coding_values == 36445545
            || target_coding_values == 46045545 || target_coding_values == 46145545 || target_coding_values == 46245545 || target_coding_values == 46345545 || target_coding_values == 46445545
            || target_coding_values == 16035535 || target_coding_values == 16135535 || target_coding_values == 16235535 || target_coding_values == 16335535 || target_coding_values == 16345535
            || target_coding_values == 26035535 || target_coding_values == 26135535 || target_coding_values == 26235535 || target_coding_values == 26335535 || target_coding_values == 26345535
            || target_coding_values == 36035535 || target_coding_values == 36135535 || target_coding_values == 36235535 || target_coding_values == 36335535 || target_coding_values == 36345535
            || target_coding_values == 46035535 || target_coding_values == 46135535 || target_coding_values == 46235535 || target_coding_values == 46335535 || target_coding_values == 46345535)
    {
//					    for(int i=0;i<2;i++)
//					    {
//					        screen_page_content_add(target_coding_values, index);
//								  target_coding_values+=1;
//							}
        screen_page_content_add(target_coding_values, index);
        screen_page_content_add(target_coding_values + 1, index);
    }
    else
    {
        screen_page_content_add(target_coding_values, index);

    }




}

int scroll_code_index = 0; //写入第一页屏幕（轮显）累计索引次数
int new_scroll_index = 0;   //通过scroll_index查找属于第一页屏幕显示的分屏数
int manual_code_index = 0; //写入第二页屏幕（轮显）累计索引次数
int new_manual_index = 0; //通过manual_index 查找属于第二页屏幕显示的分屏数
int third_screen_index = 0;
int four_screen_index = 0;
int low_power_screen_index = 0;

void current_scroll_screen_page(int item, uint8_t arr[])
{
    for (int i = 0; i < item; i++)
    {
        WDT_Clear();
        uint8_t scroll_configure_data[22] = {0x00};
        memcpy(scroll_configure_data, &arr[i * 22], 22);
        screen_page_code_add(&scroll_code_index, scroll_configure_data);
    }
}

void current_munual_screen_page(int item, uint8_t arr[])
{
    for (int i = 0; i < item; i++)
    {
        WDT_Clear();
        uint8_t manual_configure_data[22] = {0x00};
        memcpy(manual_configure_data, &arr[i * 22], 22);
        screen_page_code_add(&manual_code_index, manual_configure_data);
//										if(manual_code_index > 20){
//											log_print2(0X05,"I%d:%d",i,manual_code_index);
//										}

    }

}

/**********************************************************************
**函数原型:	void screen_page_init_add(void *display_configure, bool is_scroll)
**函数作用:	屏幕初始化添加
**入口参数:	*display_configure 指针对象   is_scroll：1：屏幕滚动 0：菜单
**出口参数:	无
************************************************************************/
void screen_page_init_add(bool is_scroll)
{
    int totalpage = 0;
    int pagesize[7] = {0};
    int item;


//    scroll_display_configure_t *scroll_config = (scroll_display_configure_t *)display_configure;
//    manual_display_configure_t *manual_config = (manual_display_configure_t *)display_configure;


    for (int j = 0; j < 7; j++)
    {
        uint8_t *data;

        if (j == 0)
        {
            data = (is_scroll) ? MainData.scroll_display_configure.scroll_display_configure_data : MainData.manual_display_configure.manual_display_configure_data;
        }
        else if (j == 1)
        {
            data = (is_scroll) ? MainData.scroll_display_configure.scroll_display_configure_data1 : MainData.manual_display_configure.manual_display_configure_data1;
        }
        else if (j == 2)
        {
            data = (is_scroll) ? MainData.scroll_display_configure.scroll_display_configure_data2 : MainData.manual_display_configure.manual_display_configure_data2;
        }
        else if (j == 3)
        {
            data = (is_scroll) ? MainData.scroll_display_configure.scroll_display_configure_data3 : MainData.manual_display_configure.manual_display_configure_data3;
        }
        else if (j == 4)
        {
            data = (is_scroll) ? MainData.scroll_display_configure.scroll_display_configure_data4 : MainData.manual_display_configure.manual_display_configure_data4;
        }
        else if (j == 5)
        {
            data = (is_scroll) ? MainData.scroll_display_configure.scroll_display_configure_data5 : MainData.manual_display_configure.manual_display_configure_data5;
        }
        else if (j == 6)
        {
            data = (is_scroll) ? MainData.scroll_display_configure.scroll_display_configure_data6 : MainData.manual_display_configure.manual_display_configure_data6;
        }


        pagesize[j] = strlen((char *)data);

        if (pagesize[j] > 0)
        {
            totalpage++;
        }
    }


    memset(target_coding_values, 0, sizeof(target_coding_values));

    if(is_scroll == 1)
    {
        scroll_code_index = 0;
    }
    else
    {
        manual_code_index = 0;
    }


    for (int i = 0; i < totalpage; i++)
    {
        WDT_Clear();


        item = pagesize[i] / 22;

        if (is_scroll)
        {

            switch (i)
            {
                case 0:
                    current_scroll_screen_page(item, MainData.scroll_display_configure.scroll_display_configure_data);
                    break;

                case 1:
                    current_scroll_screen_page(item, MainData.scroll_display_configure.scroll_display_configure_data1);
                    break;

                case 2:
                    current_scroll_screen_page(item, MainData.scroll_display_configure.scroll_display_configure_data2);
                    break;

                case 3:
                    current_scroll_screen_page(item, MainData.scroll_display_configure.scroll_display_configure_data3);
                    break;

                case 4:
                    current_scroll_screen_page(item, MainData.scroll_display_configure.scroll_display_configure_data4);
                    break;

                case 5:
                    current_scroll_screen_page(item, MainData.scroll_display_configure.scroll_display_configure_data5);
                    break;

                case 6:
                    current_scroll_screen_page(item, MainData.scroll_display_configure.scroll_display_configure_data6);
                    break;
            }
        }
        else
        {

            switch (i)
            {
                case 0:
                    current_munual_screen_page(item, MainData.manual_display_configure.manual_display_configure_data);
                    break;

                case 1:
                    current_munual_screen_page(item, MainData.manual_display_configure.manual_display_configure_data1);
                    break;

                case 2:
                    current_munual_screen_page(item, MainData.manual_display_configure.manual_display_configure_data2);
                    break;

                case 3:
                    current_munual_screen_page(item, MainData.manual_display_configure.manual_display_configure_data3);
                    break;

                case 4:
                    current_munual_screen_page(item, MainData.manual_display_configure.manual_display_configure_data4);
                    break;

                case 5:
                    current_munual_screen_page(item, MainData.manual_display_configure.manual_display_configure_data5);
                    break;

                case 6:
                    current_munual_screen_page(item, MainData.manual_display_configure.manual_display_configure_data6);
                    break;
            }
        }
    }


    if (is_scroll)
    {
//				if(scroll_code_index==0){
//					WDT_Clear();
//					menu_scroll_default_init();//屏幕自动滚屏初始化
//					lcd_page_flag = 1;
//					return;
//				}
        new_scroll_index = 0;
    }
    else
    {
//				if(new_manual_index == 0){
//					WDT_Clear();
//					menu_display_default_init();//屏幕菜单初始化
//					lcd_page_flag = 1;
//
//					return;
//				}
        new_manual_index = Menu_TWO_PAGE_Index;
    }


    for (int j = 0; j < ((is_scroll) ? scroll_code_index : manual_code_index); j++)
    {
        WDT_Clear();
        screen_page_add(target_coding_values[j], (is_scroll) ? &new_scroll_index : &new_manual_index);
    }
}



// 正常上电轮显菜单栏初始化
void scroll_screen_page_init_add(void)
{

    screen_page_init_add(1);

//	                  int totalpage = 0;
//										int pagesize  = 0;
//										int pagesize1 = 0;
//										int pagesize2 = 0;
//										int pagesize3 = 0;
//										int pagesize4 = 0;
//										int pagesize5 = 0;
//										int pagesize6 = 0;
//										int pagesize7 = 0;
//										uint8_t scroll_display_data [Menu_max_data_size -1];
//										for(int j =0;j < 7;j++){//计算总页数
//											if(j==0){
//												pagesize = strlen((char *)MainData.scroll_display_configure.scroll_display_configure_data);
//												pagesize1 = pagesize;
//											}else if(j==1){
//												pagesize =  strlen((char *)MainData.scroll_display_configure.scroll_display_configure_data1);
//												pagesize2 = pagesize;
//											}else if(j==2){
//												pagesize = strlen((char *)MainData.scroll_display_configure.scroll_display_configure_data2);
//												pagesize3 = pagesize;
//											}else if(j==3){
//												pagesize = strlen((char *)MainData.scroll_display_configure.scroll_display_configure_data3);
//												pagesize4 = pagesize;
//											}else if(j==4){
//												pagesize = strlen((char *)MainData.scroll_display_configure.scroll_display_configure_data4);
//												pagesize5 = pagesize;
//											}else if(j==5){
//												pagesize = strlen((char *)MainData.scroll_display_configure.scroll_display_configure_data5);
//												pagesize6 = pagesize;
//											}else if(j==6){
//												pagesize = strlen((char *)MainData.scroll_display_configure.scroll_display_configure_data6);
//												pagesize7 = pagesize;
//											}
//
//											if(pagesize > 0){
//													totalpage++;
//											}
//										}
//										scroll_code_index=0;
//										 new_scroll_index = 0;
//						         memset(target_coding_values,0,sizeof(target_coding_values)/sizeof(target_coding_values[0]));
//
//
//
//										for(int i =0;i < totalpage;i++){
//											WDT_Clear();
//
//											if(i==0){
//															pagesize = pagesize1;
//															int item = pagesize/22;
//												      current_scroll_screen_page(item, MainData.scroll_display_configure.scroll_display_configure_data);
//
//
//											}else if(i==1){
//												       pagesize =  pagesize2;
//															 int item = pagesize/22;
//															 current_scroll_screen_page(item, MainData.scroll_display_configure.scroll_display_configure_data1);
//
//											}else if(i==2){
//												      pagesize = pagesize3;
//															int item = pagesize/22;
//															current_scroll_screen_page(item, MainData.scroll_display_configure.scroll_display_configure_data2);
//
//
//											}else if(i==3){
//												      pagesize = pagesize4;
//												      int item = pagesize/22;
//															current_scroll_screen_page(item, MainData.scroll_display_configure.scroll_display_configure_data3);
//
//
//											}else if(i==4){
//												    pagesize = pagesize5;
//												    int item = pagesize/22;
//														current_scroll_screen_page(item, MainData.scroll_display_configure.scroll_display_configure_data4);
//
//											}else if(i==5){
//												    pagesize = pagesize6;
//												    int item = pagesize/22;
//														current_scroll_screen_page(item, MainData.scroll_display_configure.scroll_display_configure_data5);
//
//											}else if(i==6){
//												    pagesize = pagesize7;
//												    int item = pagesize/22;
//														 current_scroll_screen_page(item, MainData.scroll_display_configure.scroll_display_configure_data6);
//
//											}
//										}
//
//											  // 页码增加
//											 for (int j = 0; j < scroll_code_index; j++) {
//												  WDT_Clear();
//                       screen_page_add(target_coding_values[j],&new_scroll_index); // 调用 scroll_screen_page_add 并传入整个字符串
//                       }
}



void manual_screen_page_init_add(void)
{
    screen_page_init_add(0);

//	                  int totalpage = 0;
//										int pagesize  = 0;
//										int pagesize1 = 0;
//										int pagesize2 = 0;
//										int pagesize3 = 0;
//										int pagesize4 = 0;
//										int pagesize5 = 0;
//										int pagesize6 = 0;
//										int pagesize7 = 0;
//										uint8_t manual_display_data [Menu_max_data_size -1];
//										for(int j =0;j < 7;j++){//计算总页数
//											if(j==0){
//												pagesize = strlen((char *)MainData.manual_display_configure.manual_display_configure_data);
//												pagesize1 = pagesize;
//											}else if(j==1){
//												pagesize =  strlen((char *)MainData.manual_display_configure.manual_display_configure_data1);
//												pagesize2 = pagesize;
//											}else if(j==2){
//												pagesize = strlen((char *)MainData.manual_display_configure.manual_display_configure_data2);
//												pagesize3 = pagesize;
//											}else if(j==3){
//												pagesize = strlen((char *)MainData.manual_display_configure.manual_display_configure_data3);
//												pagesize4 = pagesize;
//											}else if(j==4){
//												pagesize = strlen((char *)MainData.manual_display_configure.manual_display_configure_data4);
//												pagesize5 = pagesize;
//											}else if(j==5){
//												pagesize = strlen((char *)MainData.manual_display_configure.manual_display_configure_data5);
//												pagesize6 = pagesize;
//											}else if(j==6){
//												pagesize = strlen((char *)MainData.manual_display_configure.manual_display_configure_data6);
//												pagesize7 = pagesize;
//											}
//
//											if(pagesize > 0){
//													totalpage++;
//											}
//										}
//
//										new_manual_index = Menu_TWO_PAGE_Index;
//									  memset(target_coding_values,0,sizeof(target_coding_values)/sizeof(target_coding_values[0]));
//										manual_code_index=0;
//										//log_print2(0X05,"T:%d",totalpage);
//										for(int i =0;i < totalpage;i++){
//											WDT_Clear();
//
//											if(i==0){
//															pagesize = pagesize1;
//															int item = pagesize/22;
//															//log_print2(0X05,"I1:%d",item);
//												      current_munual_screen_page(item, MainData.manual_display_configure.manual_display_configure_data);
//															//log_print2(0X05,"I1:%d",manual_code_index);
//
//											}else if(i==1){
//												       pagesize =  pagesize2;
//															 int item = pagesize/22;
//															//log_print2(0X05,"I2:%d",item);
//															 current_munual_screen_page(item, MainData.manual_display_configure.manual_display_configure_data1);
//																//log_print2(0X05,"I2:%d",manual_code_index);
//											}else if(i==2){
//												      pagesize = pagesize3;
//															int item = pagesize/22;
//												      //log_print2(0X05,"I3:%d",item);
//															current_munual_screen_page(item, MainData.manual_display_configure.manual_display_configure_data2);
//															//log_print2(0X05,"I3:%d,%d",manual_code_index,item);
//
//											}else if(i==3){
//												      pagesize = pagesize4;
//												      int item = pagesize/22;
//												      //log_print2(0X05,"I4:%d",item);
//															current_munual_screen_page(item, MainData.manual_display_configure.manual_display_configure_data3);
//															//log_print2(0X05,"I4:%d,%d",manual_code_index,item);
//
//											}else if(i==4){
//												    pagesize = pagesize5;
//												    int item = pagesize/22;
//														current_munual_screen_page(item, MainData.manual_display_configure.manual_display_configure_data4);
//
//											}else if(i==5){
//												    pagesize = pagesize6;
//												    int item = pagesize/22;
//														current_munual_screen_page(item, MainData.manual_display_configure.manual_display_configure_data5);
//
//											}else if(i==6){
//												    pagesize = pagesize7;
//												    int item = pagesize/22;
//														 current_munual_screen_page(item, MainData.manual_display_configure.manual_display_configure_data6);
//
//											}
//										}
//
//										//log_print2(0X05,"I:%d",manual_code_index);
//										// 页码增加
//									 for (int j = 0; j < manual_code_index; j++) {
//											WDT_Clear();
//										 //Delay_ms(5);
//										 //log_print2(0X05,"%02X",target_coding_values[j]);
//										 screen_page_add(target_coding_values[j],&new_manual_index); // 调用 scroll_screen_page_add 并传入整个字符串
//									 }


}

// 合并后的函数
void all_screen_page_init_add(const char* code_init[], int code_init_count, int *index)
{
    for (int j = 0; j < code_init_count; j++)
    {
        screen_page_add(code_init[j], index);
    }
}

void third_screen_page_init_add(void)
{
    third_screen_index = Menu_THREE_PAGE_Index;
    const char* third_screen_code_init[] = {"32.7.0", "52.7.0", "72.7.0","90.7.1", "90.7.2","31.7.0", "51.7.0", "71.7.0", "15.7.0",
                                            "3.7.0", "13.7.0", "14.7.0", "96.6.3", 
                                            
                                           };

    int third_screen_code_init_count = sizeof(third_screen_code_init) / sizeof(third_screen_code_init[0]);
    all_screen_page_init_add(third_screen_code_init, third_screen_code_init_count, &third_screen_index);
//						for (int j = 0; j < third_screen_code_init_count; j++) {
//                    screen_page_add(third_screen_code_init[j],&third_screen_index); // 调用 scroll_screen_page_add 并传入整个字符串
//            }
}

void four_screen_page_init_add(void)
{
    four_screen_index = Menu_FOUR_PAGE_Index;
    const char* four_screen_code_init[] = {"1.8.0", "1.8.1", "1.8.2", "1.8.3", "2.8.0", "2.8.1", "2.8.2", "2.8.3", "3.8.0", "3.8.1", "3.8.2", "3.8.3",
                                           "4.8.0", "4.8.1", "4.8.2", "4.8.3", "1.8.0.1", "1.8.1.1", "1.8.2.1", "1.8.3.1", "2.8.0.1", "2.8.1.1",
                                           "2.8.2.1", "2.8.3.1", "3.8.0.1", "3.8.1.1", "3.8.2.1", "3.8.3.1", "4.8.0.1", "4.8.1.1", "4.8.2.1", "4.8.3.1",
                                           "1.8.0.2", "1.8.1.2", "1.8.2.2", "1.8.3.2", "2.8.0.2", "2.8.1.2", "2.8.2.2", "2.8.3.2", "3.8.0.2",
                                           "3.8.1.2", "3.8.2.2", "3.8.3.2", "4.8.0.2", "4.8.1.2", "4.8.2.2", "4.8.3.2",
                                           "1.8.0.3", "1.8.1.3", "1.8.2.3", "1.8.3.3", "2.8.0.3", "2.8.1.3", "2.8.2.3", "2.8.3.3", "3.8.0.3",
                                           "3.8.1.3", "3.8.2.3", "3.8.3.3", "4.8.0.3", "4.8.1.3", "4.8.2.3", "4.8.3.3",
                                           "1.8.0.4", "1.8.1.4", "1.8.2.4", "1.8.3.4", "2.8.0.4", "2.8.1.4", "2.8.2.4", "2.8.3.4", "3.8.0.4",
                                           "3.8.1.4", "3.8.2.4", "3.8.3.4", "4.8.0.4", "4.8.1.4", "4.8.2.4", "4.8.3.4",
                                           "1.8.0.5", "1.8.1.5", "1.8.2.5", "1.8.3.5", "2.8.0.5", "2.8.1.5", "2.8.2.5", "2.8.3.5", "3.8.0.5",
                                           "3.8.1.5", "3.8.2.5", "3.8.3.5", "4.8.0.5", "4.8.1.5", "4.8.2.5", "4.8.3.5",
                                           "1.8.0.6", "1.8.1.6", "1.8.2.6", "1.8.3.6", "2.8.0.6", "2.8.1.6", "2.8.2.6", "2.8.3.6", "3.8.0.6",
                                           "3.8.1.6", "3.8.2.6", "3.8.3.6", "4.8.0.6", "4.8.1.6", "4.8.2.6", "4.8.3.6"
                                          };

    int four_screen_code_init_count = sizeof(four_screen_code_init) / sizeof(four_screen_code_init[0]);
    all_screen_page_init_add(four_screen_code_init, four_screen_code_init_count, &four_screen_index);
//								for (int j = 0; j < four_screen_code_init_count; j++) {
//                    screen_page_add(four_screen_code_init[j],&four_screen_index); // 调用 scroll_screen_page_add 并传入整个字符串
//								}
}

void low_power_screen_page_init_add(void)
{
    low_power_screen_index = 0;
    // 定义要查找的 coding 值数组
    const char* low_power_screen_code_init[] = {"15.8.0", "1.8.0", "2.8.0", "3.8.0", "4.8.0", "5.8.0", "7.8.0"}; // 添加您需要查找的所有 coding 值																			                                                                                                       无功KW
    int low_power_screen_code_init_count = sizeof(low_power_screen_code_init) / sizeof(low_power_screen_code_init[0]);
    all_screen_page_init_add(low_power_screen_code_init, low_power_screen_code_init_count, &low_power_screen_index);
//						for (int j = 0; j < low_power_screen_code_init_count; j++) {
//                    screen_page_add(low_power_screen_code_init[j],&low_power_screen_index); // 调用 scroll_screen_page_add 并传入整个字符串
//             }
}


/**********************************************************************
**函数原型:	void scroll_hex_to_dec(void)
**函数作用:	第一页屏幕（轮显）与第二页屏幕（非轮显）的增删
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void scroll_hex_to_dec(void)
{
    //初始化屏幕滚动流程
    if(first_scroll_flag)
    {
        screen_page_init_add(1);	//屏幕滚屏初始化添加
        first_scroll_flag = 0;
    }

    //初始化屏幕菜单流程
    if(first_manual_flag)
    {
        screen_page_init_add(0);  //屏幕菜单初始化添加
        first_manual_flag = 0;
    }

}

//全显处理
bool full_screen_show(void)
{

    /************************* 全显处理  *******************************/
    if (uw_Delay_full_disp_1ms == 0)  	// 全显时间结束,退出全显状态
    {
        METER_FULL_DISP_STAT = 0;				//置状态位

        if (METER_LCD_FULL_FLAG == 1)  			// 全显处理
        {
            METER_LCD_FULL_FLAG = 0;
            LCD_FULL();
            METER_FULL_DISP_STAT = 1;
            uw_Delay_full_disp_1ms = 1000;
        }

        if (METER_FULL_DISP_STAT == 1)  	// 如果是全显, 不往下执行
        {
            return true;
        }
    }

    return false;
}



/*
Char *Data		要显示的数据地址
Char *Coding	要显示的OBIS码数据地址
*/
void Menu_LoadData(char *lcd_display, const char *coding)
{
    char displaybuf[15];
    char codingbuf[16];
    memcpy(displaybuf, lcd_display, 15);
    memcpy(codingbuf, coding, 16);

    if (clock_icon_flag != 1)
        Down_Character_Reload_up(displaybuf);
	else
		Down_Character_TIME_Reload_up(displaybuf);

    Down_Character_Reload_down(codingbuf);
	clock_icon_flag = 0;
}

uint8_t lcd_page_flag = 1;//上电初始化屏幕标志位
bool isFirs_t_pow_down_KEY_DOWN = true; // 低功耗未按键状态
bool isFirstRound = true; //是否第一次轮显
bool isFirs_t_KEY_DOWN_BITRound = true; // 是否是第一次轮显， 轮显时候是false
/**********************************************************************
**函数原型:	void menu_process(void)
**函数作用:	显示处理函数
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void menu_process(void)
{
    key_process();										//按钮流程

    if(full_screen_show() == true)    //全显处理流程
    {
        return;
    }

    screen_display_lowpower_icon(1);	//屏幕低功耗显示

    // 刷新寄存器显示
    if(uw_Delay_lcd_1ms == 0)
    {
        uw_Delay_lcd_1ms = 20;
        LCD_DISPLAY();
    }

    //屏幕显示处理
    if(uw_Delay_page_1ms == 0)
    {
        // 计算数组元素的个数
        size_t num_elements = sizeof(NEW_LCD_PAGE_COLLECTIONS) / sizeof(NEW_LCD_PAGE_COLLECTIONS[0]);

        if(num_elements > 0) //元素个数满足显示要求
        {
            const lcd_page_fun_t *page_fun = (const lcd_page_fun_t *)&NEW_LCD_PAGE_COLLECTIONS[(uint16_t)Menu_Index];
            page_fun->page_display();
            Menu_LoadData(lcd_displaybuf, NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
        }
        else  //不满足
        {
            clear_measure_para_show(3);//错误显示
        }

    }

}

/**********************************************************************
**函数原型:	void menu_poweron_process(void)
**函数作用:	显示处理函数-非低功耗模式
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void menu_poweron_process(void)
{

    if(lcd_page_flag != 0) //未初始化完成，不执行
    {
        return;
    }

    /**********************************************************************
    作用:	返回首页
    ************************************************************************/
    if(uw_Delay_first_page_lcd_1ms == 0)
    {

        screen_flag = 1;
        Menu_page = 0;
        Menu_Index = LCD_PAGE_LIST1_M;
        isFirs_t_KEY_DOWN_BITRound = false;
        //log_print2(0X05,"e:%d",sizeof(NEW_LCD_PAGE_COLLECTIONS)/sizeof(NEW_LCD_PAGE_COLLECTIONS[0]));
        const lcd_page_fun_t *page_fun = (const lcd_page_fun_t *)&NEW_LCD_PAGE_COLLECTIONS[(uint16_t)Menu_Index];
        page_fun->page_display();

        isFirstRound = true; // 确保返回首页后，首次轮显不自增Menu_Index

    }

    /**********************************************************************
    作用:	轮显
    ************************************************************************/
    if((uw_Delay_screen_scroll_1ms == 0) && (screen_flag == 1))
    {

        uw_Delay_first_page_lcd_1ms = 60000;  //返回首页
        uw_Delay_screen_scroll_1ms = 20000;   // 轮显20s切屏
        isFirs_t_KEY_DOWN_BITRound = false;

        if (isFirstRound)
        {
            isFirstRound = false;   // 第一次执行轮显时，不自增Menu_Index
        }
        else
        {
            if (Menu_page == 0)
            {
                Menu_Index++;

                if (Menu_Index > new_scroll_index - 1)
                {
                    Menu_Index = LCD_PAGE_LIST1_M;
                }
            }

        }

        const lcd_page_fun_t *page_fun = (const lcd_page_fun_t *)&NEW_LCD_PAGE_COLLECTIONS[(uint16_t)Menu_Index];
        page_fun->page_display();
        LCD_Clean();

    }

}

/**********************************************************************
**函数原型:	void key_process(void)
**函数作用:	按键处理函数
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void key_process(void)
{
    if (KEY_DOWN_3S_BIT)
    {
        screen_flag = 0;
        uw_Delay_first_page_lcd_1ms = 60000;
        KEY_DOWN_3S_BIT = 0;
        LCD_Clean();
        Menu_page = 0;
        Menu_Index = Menu_TWO_PAGE_Index;
        uw_Delay_page_1ms = 2000;
        Down_Character_Reload_up("bAC1NG");
    }
    else if (KEY_DOWN_2S_BIT)
    {
        screen_flag = 0;
        uw_Delay_first_page_lcd_1ms = 60000;
        KEY_DOWN_2S_BIT = 0;
        LCD_Clean();
        Menu_page++;

        if (Menu_page == 0)
        {
            Menu_Index = Menu_TWO_PAGE_Index;
        }
        else if (Menu_page == 1)
        {
            Menu_Index = Menu_THREE_PAGE_Index;
            uw_Delay_page_1ms = 2000;
            Down_Character_Reload_up("page-2");
        }
        else if (Menu_page == 2)
        {
            Menu_Index = Menu_FOUR_PAGE_Index;
            uw_Delay_page_1ms = 2000;
            Down_Character_Reload_up("page-3");
        }

    }
    else if (KEY_DOWN_BIT)
    {
        if (  SLEEP_STATUS == 0 && METER_TEMP_WAKE_UP_FLAG == 0)
        {
					log_print2(LL_ALL, "current_reversal_end_flag:%d",current_reversal_end_flag);
					log_print2(LL_ALL, "bypass_detection_flag:%d", bypass_detection_flag);
					log_print2(LL_ALL, "Id:%.2f", EM_VALUE.D_Phase_parameter.Id);
					
					
					
//			relay_on();
            if(isFirs_t_KEY_DOWN_BITRound)
            {
                screen_flag = 0;
                uw_Delay_first_page_lcd_1ms = 60000;
                KEY_DOWN_BIT = 0;
                LCD_Clean();
                Menu_Index++;

                if (Menu_page == 0)
                {

                    if (Menu_Index > new_manual_index - 1)
                    {
                        Menu_Index = Menu_TWO_PAGE_Index;
                    }
                }
                else if (Menu_page == 1)
                {
                    if (Menu_Index > third_screen_index - 1)
                    {
                        Menu_Index = Menu_THREE_PAGE_Index;
                    }
                }
                else if (Menu_page == 2)
                {
                    if (Menu_Index > four_screen_index - 1)
                    {
                        Menu_Index = Menu_FOUR_PAGE_Index;
                    }
                }
            }
            else
            {

                if (Menu_page == 0)
                {
                    isFirs_t_KEY_DOWN_BITRound = true;
                    screen_flag = 0;
                    uw_Delay_first_page_lcd_1ms = 60000;
                    KEY_DOWN_BIT = 0;
                    LCD_Clean();
                    Menu_Index = Menu_TWO_PAGE_Index;
                    Menu_page = 0;
                }

                if (Menu_page == 1)
                {
                    isFirs_t_KEY_DOWN_BITRound = true;
                }

                if (Menu_page == 2)
                {
                    isFirs_t_KEY_DOWN_BITRound = true;
                }

            }
        }
        else
        {

            KEY_DOWN_BIT = 0;
            LCD_Clean();

            if(isFirs_t_pow_down_KEY_DOWN)
            {
                Menu_Index = 0;
                isFirs_t_pow_down_KEY_DOWN = false;
            }
            else
            {
                Menu_Index++;
            }

            uw_Delay_sleep_1ms = 20000;

            if (Menu_page == 0)
            {

                if (Menu_Index > low_power_screen_index - 1)
                {
                    Menu_Index = LCD_PAGE_LIST1_M;
                }
            }
        }

    }
}




/**********************************************************************
**函数原型:	static void lcd_page_LIST1_M(void)
**函数作用:	单个菜单显示函数
**入口参数:	无
**出口参数:	无
**备    注:

************************************************************************/
char new_coding[16];
INT32UBIT lcd_fb7;
float  am = 0;
uint8_t clock_icon_flag = 0;
uint8_t clock_icon_data_flag = 0;
uint8_t battery_icon_flag = 0;
uint8_t power_factor_icon_flag = 0;

static void lcd_page_LIST1_positive_active_M(void) // 正向总功显示 1.8.0
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;
    //sprintf(lcd_displaybuf, "%.1f",(float_t)(0.01));
    sprintf(lcd_displaybuf, "%.1f", (EM_DATA.positive_active_total_power));
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}


static void lcd_page_LIST1_T1_positive_active_POSI(void) // 正向T1功率 1.8.1
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;
    lcd_fb7.bits.bit29 = 0;   //S6
    sprintf(lcd_displaybuf, "%.1f", EM_DATA.positive_active_rate1_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}
static void lcd_page_LIST1_T2_positive_active_POSI(void) // 正向T2功率 1.8.2
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;
    sprintf(lcd_displaybuf, "%.1f", EM_DATA.positive_active_rate2_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}

static void lcd_page_LIST1_T3_positive_active_POSI(void) // 正向T3功率 1.8.3
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;
    sprintf(lcd_displaybuf, "%.1f", EM_DATA.positive_active_rate3_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}
static void lcd_page_LIST1_T4_positive_active_POSI(void) // 正向T4功率 1.8.4
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;
    sprintf(lcd_displaybuf, "%.1f", EM_DATA.positive_active_rate4_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}


static void lcd_page_LIST1_opositive_active_M(void) // 反向总功显示 2.8.0
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;
    sprintf(lcd_displaybuf, "%.1f", (EM_DATA.opositive_active_total_power));
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}


static void lcd_page_LIST1_T1_opositive_active_POSI(void) // 反向T1功率 2.8.1
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;
    sprintf(lcd_displaybuf, "%.1f", EM_DATA.opositive_active_rate1_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}
static void lcd_page_LIST1_T2_opositive_active_POSI(void) // 反向T2功率 2.8.2
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;
    sprintf(lcd_displaybuf, "%.1f",  EM_DATA.opositive_active_rate2_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}

static void lcd_page_LIST1_T3_opositive_active_POSI(void) // 反向T3功率 2.8.3
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;
    sprintf(lcd_displaybuf, "%.1f",  EM_DATA.opositive_active_rate3_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}
static void lcd_page_LIST1_T4_opositive_active_POSI(void) // 反向T4功率 2.8.4
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;
    sprintf(lcd_displaybuf, "%.1f",  EM_DATA.opositive_active_rate4_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}


static void lcd_page_LIST1_positive_reactive_M(void) // 正向无功显示 3.8.0
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;
    sprintf(lcd_displaybuf, "%.1f", (EM_DATA.positive_reactive_total_power));
//    //Down_Character_Reload_up(lcd_displaybuf);
//    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//	Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");
}


static void lcd_page_LIST1_T1_positive_reactive_POSI(void) // 正向T1无功率 3.8.1
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;
    sprintf(lcd_displaybuf, "%.1f", EM_DATA.positive_reactive_rate1_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("KVArh");
//	Down_kvArh_Reload_uint("KVArh");
}
static void lcd_page_LIST1_T2_positive_reactive_POSI(void) // 正向T2无功率 3.8.2
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;
    sprintf(lcd_displaybuf, "%.1f", EM_DATA.positive_reactive_rate2_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("KVArh");
//	Down_kvArh_Reload_uint("KVArh");
}

static void lcd_page_LIST1_T3_positive_reactive_POSI(void) // 正向T3无功率 3.8.3
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;
    sprintf(lcd_displaybuf, "%.1f", EM_DATA.positive_reactive_rate3_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
    Down_Character_Reload_uint("KVArh");

}
static void lcd_page_LIST1_T4_positive_reactive_POSI(void) // 正向T4无功率 3.8.4
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;
    sprintf(lcd_displaybuf, "%.1f", EM_DATA.positive_reactive_rate4_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
    Down_Character_Reload_uint("KVArh");

}


static void lcd_page_LIST1_opositive_reactive_M(void) // 反向无功显示 4.8.0
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;

    if(EM_DATA.opositive_reactive_total_power < 0.01)
    {
        EM_DATA.opositive_reactive_total_power = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", (EM_DATA.opositive_reactive_total_power));
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
    Down_Character_Reload_uint("KVArh");

}


static void lcd_page_LIST1_T1_opositive_reactive_POSI(void) // 正向T1无功率 4.8.1
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    if(EM_DATA.opositive_reactive_rate1_power < 0.01)
    {
        EM_DATA.opositive_reactive_rate1_power = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", EM_DATA.opositive_reactive_rate1_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
    Down_Character_Reload_uint("KVArh");

}
static void lcd_page_LIST1_T2_opositive_reactive_POSI(void) // 反向T2无功率 4.8.2
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    if(EM_DATA.opositive_reactive_rate2_power < 0.01)
    {
        EM_DATA.opositive_reactive_rate2_power = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", EM_DATA.opositive_reactive_rate2_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
    Down_Character_Reload_uint("KVArh");

}

static void lcd_page_LIST1_T3_opositive_reactive_POSI(void) // 反向T3无功率 4.8.3
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    if(EM_DATA.opositive_reactive_rate3_power < 0.01)
    {
        EM_DATA.opositive_reactive_rate3_power = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", EM_DATA.opositive_reactive_rate3_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
    Down_Character_Reload_uint("KVArh");

}
static void lcd_page_LIST1_T4_opositive_reactive_POSI(void) // 反向T4无功率 4.8.4
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    if(EM_DATA.opositive_reactive_rate4_power < 0.01)
    {
        EM_DATA.opositive_reactive_rate4_power = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", EM_DATA.opositive_reactive_rate4_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
    Down_Character_Reload_uint("KVArh");

}


static void lcd_page_LIST1_energy_QI(void) // T2 5.8.0
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;

    if(EM_DATA.reactive_energy_QI_total_power < 0.01)
    {
        EM_DATA.reactive_energy_QI_total_power = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", EM_DATA.reactive_energy_QI_total_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("KVArh");
}

static void lcd_page_LIST1_energy_rate1_QI(void) // T2 5.8.1
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;

    if(EM_DATA.reactive_energy_QI_rate1_power < 0.01)
    {
        EM_DATA.reactive_energy_QI_rate1_power = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", EM_DATA.reactive_energy_QI_rate1_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("KVArh");
}

static void lcd_page_LIST1_energy_rate2_QI(void) // T2 5.8.2
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;

    if(EM_DATA.reactive_energy_QI_rate2_power < 0.01)
    {
        EM_DATA.reactive_energy_QI_rate2_power = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", EM_DATA.reactive_energy_QI_rate2_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("KVArh");
}

static void lcd_page_LIST1_energy_rate3_QI(void) // T2 5.8.3
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;

    if(EM_DATA.reactive_energy_QI_rate3_power < 0.01)
    {
        EM_DATA.reactive_energy_QI_rate3_power = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", EM_DATA.reactive_energy_QI_rate3_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("KVArh");
}


//static void lcd_page_LIST1_energy_rate4_QI(void) // T2 5.8.4
//{
//	clock_icon_flag =0;
//	power_factor_icon_flag=0;
//
//			/*************** 读取eeprom 的需量数据 *****************/
//	energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
//	DataLayer_operation_use_param(MAINDATA_READ, REACTIVE_ENERGY_QI, &energy_data);
//	sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r4);
//	//Down_Character_Reload_up(lcd_displaybuf);
//	//Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//	Down_Character_Reload_uint("KVArh");
//}


static void lcd_page_LIST1_energy_QII(void) // T2 6.8.0
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;

    if(EM_DATA.reactive_energy_QII_total_power < 0.01)
    {
        EM_DATA.reactive_energy_QII_total_power = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", EM_DATA.reactive_energy_QII_total_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("KVArh");
}

static void lcd_page_LIST1_energy_rate1_QII(void) // T2 6.8.1
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;

    if(EM_DATA.reactive_energy_QII_rate1_power < 0.01)
    {
        EM_DATA.reactive_energy_QII_rate1_power = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", EM_DATA.reactive_energy_QII_rate1_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("KVArh");
}

static void lcd_page_LIST1_energy_rate2_QII(void) // T2 6.8.2
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;

    if(EM_DATA.reactive_energy_QII_rate2_power < 0.01)
    {
        EM_DATA.reactive_energy_QII_rate2_power = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", EM_DATA.reactive_energy_QII_rate2_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("KVArh");
}

static void lcd_page_LIST1_energy_rate3_QII(void) // T2 6.8.3
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;

    if(EM_DATA.reactive_energy_QII_rate3_power < 0.01)
    {
        EM_DATA.reactive_energy_QII_rate3_power = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", EM_DATA.reactive_energy_QII_rate3_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("KVArh");
}


//static void lcd_page_LIST1_energy_rate4_QII(void) // T2 6.8.4
//{
//	clock_icon_flag =0;
//	power_factor_icon_flag=0;
//
//			/*************** 读取eeprom 的需量数据 *****************/
//	energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
//	DataLayer_operation_use_param(MAINDATA_READ, REACTIVE_ENERGY_QII, &energy_data);
//	sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r4);
//	Down_Character_Reload_up(lcd_displaybuf);
//	Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//	Down_Character_Reload_uint("KVArh");
//}



static void lcd_page_LIST1_energy_QIII(void) // T2 7.8.0
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;

    sprintf(lcd_displaybuf, "%.1f", EM_DATA.reactive_energy_QIII_total_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("KVArh");
}

static void lcd_page_LIST1_energy_rate1_QIII(void) // T2 7.8.1
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;


    sprintf(lcd_displaybuf, "%.1f", EM_DATA.reactive_energy_QIII_rate1_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("KVArh");
}

static void lcd_page_LIST1_energy_rate2_QIII(void) // T2 7.8.2
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;


    sprintf(lcd_displaybuf, "%.1f", EM_DATA.reactive_energy_QIII_rate2_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("KVArh");
}

static void lcd_page_LIST1_energy_rate3_QIII(void) // T2 7.8.3
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;


    sprintf(lcd_displaybuf, "%.1f", EM_DATA.reactive_energy_QIII_rate3_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("KVArh");
}


//static void lcd_page_LIST1_energy_rate4_QIII(void) // T2 7.8.4
//{
//	clock_icon_flag =0;
//	power_factor_icon_flag=0;
//
//			/*************** 读取eeprom 的需量数据 *****************/
//	energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
//	DataLayer_operation_use_param(MAINDATA_READ, REACTIVE_ENERGY_QIII, &energy_data);
//	sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r4);
//	Down_Character_Reload_up(lcd_displaybuf);
//	Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//	Down_Character_Reload_uint("KVArh");
//}


static void lcd_page_LIST1_energy_QIV(void) // T2 8.8.0
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;


    sprintf(lcd_displaybuf, "%.1f", EM_DATA.reactive_energy_QIV_total_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("KVArh");
}

static void lcd_page_LIST1_energy_rate1_QIV(void) // T2 8.8.1
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;

    sprintf(lcd_displaybuf, "%.1f", EM_DATA.reactive_energy_QIV_rate1_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("KVArh");
}

static void lcd_page_LIST1_energy_rate2_QIV(void) // T2 8.8.2
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;


    sprintf(lcd_displaybuf, "%.1f", EM_DATA.reactive_energy_QIV_rate2_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("KVArh");
}

static void lcd_page_LIST1_energy_rate3_QIV(void) // T2 8.8.3
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;

    sprintf(lcd_displaybuf, "%.1f", EM_DATA.reactive_energy_QIV_rate3_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("KVArh");
}


static void lcd_page_LIST1_energy_rate4_QIV(void) // T2 8.8.4
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;

    sprintf(lcd_displaybuf, "%.1f", EM_DATA.reactive_energy_QIV_rate4_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("KVArh");
}


//总功
static void lcd_page_LIST1_total_positive_opositive_M(void) // 正反向有功累加总功 15.8.0
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    if(EM_DATA.positive_active_total_power < 0.01)
    {
        EM_DATA.positive_active_total_power = 0;
    }

    if(EM_DATA.opositive_active_total_power < 0.01)
    {
        EM_DATA.opositive_active_total_power = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", EM_DATA.positive_active_total_power + EM_DATA.opositive_active_total_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}

static void lcd_page_LIST1_TOTAL_energy_rate1(void) // T2 15.8.1
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;
    sprintf(lcd_displaybuf, "%.1f", EM_DATA.positive_active_rate1_power + EM_DATA.opositive_active_rate1_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}

static void lcd_page_LIST1_TOTAL_energy_rate2(void) // T2 15.8.2
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;
    sprintf(lcd_displaybuf, "%.1f", EM_DATA.positive_active_rate2_power + EM_DATA.opositive_active_rate2_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}

static void lcd_page_LIST1_TOTAL_energy_rate3(void) // T2 15.8.3
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;

    sprintf(lcd_displaybuf, "%.1f", EM_DATA.positive_active_rate3_power + EM_DATA.opositive_active_rate3_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}


static void lcd_page_LIST1_TOTAL_energy_rate4(void) // T2 15.8.4
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/


    sprintf(lcd_displaybuf, "%.1f", EM_DATA.positive_active_rate4_power + EM_DATA.opositive_active_rate4_power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}

static void lcd_page_LIST1_histoty_1ST_energy_QI(void) // T2 5.8.0.1
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_REACTIVE_ENERGY_QI, &energy_data);

    if(energy_data.total_energy < 0.01)
    {
        energy_data.total_energy = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.total_energy);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("KVArh");
}

static void lcd_page_LIST1_histoty_1ST_energy_QII(void) // T2 6.8.0.1
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_REACTIVE_ENERGY_QII, &energy_data);

    if(energy_data.total_energy < 0.01)
    {
        energy_data.total_energy = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.total_energy);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("KVArh");
}

static void lcd_page_LIST1_histoty_1ST_energy_QIII(void) // T2 7.8.0.1
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_REACTIVE_ENERGY_QIII, &energy_data);

    if(energy_data.total_energy < 0.01)
    {
        energy_data.total_energy = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.total_energy);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("KVArh");
}


static void lcd_page_LIST1_histoty_1ST_energy_QIV(void) // T2 8.8.0.1
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_REACTIVE_ENERGY_QIV, &energy_data);

    if(energy_data.total_energy < 0.01)
    {
        energy_data.total_energy = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.total_energy);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("KVArh");
}


static void lcd_page_LIST1_PRE_HISTORY_TOTAL_energy(void) // T2 15.8.0.1
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_FOR_ACTIVE_ENERGY, &energy_data);
    float positive_active_energy = energy_data.total_energy;

    if(positive_active_energy < 0.01)
    {
        positive_active_energy = 0;
    }

    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_REVE_ACTIVE_ENERGY, &energy_data);
    float opositive_active_energy = energy_data.total_energy;

    if(opositive_active_energy < 0.01)
    {
        opositive_active_energy = 0;
    }

    float positive_opositive_active_energy = positive_active_energy + opositive_active_energy;

    if(positive_opositive_active_energy < 0.01)
    {
        positive_opositive_active_energy = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", positive_opositive_active_energy);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}





/******************************* 最大需量 ****************************************/
//最大需量 正向
static void lcd_page_positive_active_MD_DATA(void) // 最大需量  1.6.0
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;


    if (max_demand_screen_scroll_data.maximum_demand_160__power_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_screen_scroll_data.maximum_demand_160__power_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kw");
}


static void lcd_page_positive_active_MD_DATE(void) // 最大需量日期 //1.6.0
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    if(max_demand_screen_scroll_data.maximum_demand_160__power_year < 37)
    {
        sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(0), ByteBCD2HEX(0), ByteBCD2HEX(0), ByteBCD2HEX(0));
    }
    else
    {
        sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(max_demand_screen_scroll_data.maximum_demand_160__power_year),
                ByteBCD2HEX(max_demand_screen_scroll_data.maximum_demand_160__power_month),
                ByteBCD2HEX(max_demand_screen_scroll_data.maximum_demand_160__power_day));
    }

//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_positive_active_MD_TIME(void) // 最大需量时间 //1.6.0
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;

    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(max_demand_screen_scroll_data.maximum_demand_160__power_hour),
            ByteBCD2HEX(max_demand_screen_scroll_data.maximum_demand_160__power_minute),
            ByteBCD2HEX(max_demand_screen_scroll_data.maximum_demand_160__power_second));
//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}



static void lcd_page_LIST2_T1_positive_active_MD_DATA(void) // B1最大需量功率 //1.6.1
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;
    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_ACTIVE_POWER, &maximum_demand_power_data);
    max_demand_data = maximum_demand_power_data.total_power_r1.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kw");

}


static void lcd_page_LIST2_T1_positive_active_MD_DATE(void) // 1.6.1 最大需量日期
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;
    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_ACTIVE_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r1.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T1_positive_active_MD_TIME(void) // 最大需量时间 //1.6.1
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;
    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_ACTIVE_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power_r1.hour),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.minute),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.second));
//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T2_positive_active_MD_DATA(void)  //1.6.2
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_ACTIVE_POWER, &maximum_demand_power_data);
    max_demand_data = maximum_demand_power_data.total_power_r2.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kw");

}


static void lcd_page_LIST2_T2_positive_active_MD_DATE(void) // B1最大需量日期
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;
    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_ACTIVE_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r2.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.day));

//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}

static void lcd_page_LIST2_T2_positive_active_MD_TIME(void) // B1最大需量时间
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;
    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_ACTIVE_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power_r2.hour),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.minute),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.second));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}




static void lcd_page_LIST2_T3_positive_active_MD_DATA(void) // B1最大需量功率 //1.6.3
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;
    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_ACTIVE_POWER, &maximum_demand_power_data);
    max_demand_data = maximum_demand_power_data.total_power_r3.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kw");

}



static void lcd_page_LIST2_T3_positive_active_MD_DATE(void) // 最大需量日期
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;
    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_ACTIVE_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r3.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.day));
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}

static void lcd_page_LIST2_T3_positive_active_MD_TIME(void) // 最大需量时间
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;
    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_ACTIVE_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power_r3.hour),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.minute),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.second));
//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}




static void lcd_page_LIST2_T4_positive_active_MD_DATA(void) // 最大需量
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;
    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_ACTIVE_POWER, &maximum_demand_power_data);
    max_demand_data = maximum_demand_power_data.total_power_r4.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kw");
}

static void lcd_page_LIST2_T4_positive_active_MD_DATE(void) // B1最大需量日期
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_ACTIVE_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r4.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r4.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r4.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}

static void lcd_page_LIST2_T4_positive_active_MD_TIME(void) // B1最大需量时间
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_ACTIVE_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power_r4.hour),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r4.minute),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r4.second));

//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}



//最大需量 反向有功
static void lcd_page_opositive_active_MD_DATA(void)  //2.6.0
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_ACTIVE_POWER, &maximum_demand_power_data);
    max_demand_data = maximum_demand_power_data.total_power.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kw");
}

static void lcd_page_opositive_active_MD_DATE(void) // 最大需量日期 //2.6.0
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_ACTIVE_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_opositive_active_MD_TIME(void) // 最大需量时间 //2.6.0
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_ACTIVE_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power.hour),
            ByteBCD2HEX(maximum_demand_power_data.total_power.minute),
            ByteBCD2HEX(maximum_demand_power_data.total_power.second));

//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}



static void lcd_page_LIST2_T1_opositive_active_MD_DATA(void) // 2.6.1 最大需量数据
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_ACTIVE_POWER, &maximum_demand_power_data);
    max_demand_data = maximum_demand_power_data.total_power_r1.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kw");
}
static void lcd_page_LIST2_T1_opositive_active_MD_DATE(void) //2.6.1  最大需量日期
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_ACTIVE_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r1.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}

static void lcd_page_LIST2_T1_opositive_active_MD_TIME(void) //2.6.1  最大需量时间
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_ACTIVE_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power_r1.hour),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.minute),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.second));

//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}

static void lcd_page_LIST2_T2_opositive_active_MD_DATA(void) // 2.6.2
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_ACTIVE_POWER, &maximum_demand_power_data);
    max_demand_data = maximum_demand_power_data.total_power_r2.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kw");
}


static void lcd_page_LIST2_T2_opositive_active_MD_DATE(void) // 最大需量功率日期 2.6.2
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_ACTIVE_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r2.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");

}

static void lcd_page_LIST2_T2_opositive_active_MD_TIME(void) //
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_ACTIVE_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power_r2.hour),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.minute),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.second));

//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");

}





static void lcd_page_LIST2_T3_opositive_active_MD_DATA(void) //
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;
    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_ACTIVE_POWER, &maximum_demand_power_data);
    max_demand_data = maximum_demand_power_data.total_power_r3.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kw");
}
static void lcd_page_LIST2_T3_opositive_active_MD_DATE(void) // B1最大需量日期
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;
    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_ACTIVE_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r3.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T3_opositive_active_MD_TIME(void) // B1最大需量时间
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;
    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_ACTIVE_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power_r3.hour),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.minute),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.second));

//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}

static void lcd_page_LIST2_T4_opositive_active_MD_DATA(void) //
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;
    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_ACTIVE_POWER, &maximum_demand_power_data);
    max_demand_data = maximum_demand_power_data.total_power_r4.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kw");
}

static void lcd_page_LIST2_T4_opositive_active_MD_DATE(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;
    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_ACTIVE_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r4.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r4.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r4.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}

static void lcd_page_LIST2_T4_opositive_active_MD_TIME(void) // B1最大需量时间
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;
    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_ACTIVE_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power_r4.hour),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r4.minute),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r4.second));

//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}



//最大需量 正向无功
static void lcd_page_positive_reactive_MD_DATA(void) // 最大需量数据 //3.6.0
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;


    if (max_demand_screen_scroll_data.maximum_demand_360__power_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_screen_scroll_data.maximum_demand_360__power_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVAr");
	Down_Character_Reload_uint("KVAr");
}

uint8_t flag111 = 1;
static void lcd_page_positive_reactive_MD_DATE(void) // 最大需量时间 //3.6.0
{
    clock_icon_data_flag = 1;
    power_factor_icon_flag = 0;

    if(max_demand_screen_scroll_data.maximum_demand_360__power_year < 37)
    {
        sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(0), ByteBCD2HEX(0), ByteBCD2HEX(0), ByteBCD2HEX(0));
		
    }
    else
    {
        sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(max_demand_screen_scroll_data.maximum_demand_360__power_year),
                ByteBCD2HEX(max_demand_screen_scroll_data.maximum_demand_360__power_month),
                ByteBCD2HEX(max_demand_screen_scroll_data.maximum_demand_360__power_day));
    }

    //Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
	
}


static void lcd_page_positive_reactive_MD_TIME(void) // 最大需量时间 //3.6.0
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;

    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(max_demand_screen_scroll_data.maximum_demand_360__power_hour),
            ByteBCD2HEX(max_demand_screen_scroll_data.maximum_demand_360__power_minute),
            ByteBCD2HEX(max_demand_screen_scroll_data.maximum_demand_360__power_second));

//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}




static void lcd_page_LIST2_T1_positive_reactive_MD_DATA(void) // 3.6.1 最大需量数据
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;


    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_REACTIVE_POWER, &maximum_demand_power_data);
    max_demand_data = maximum_demand_power_data.total_power_r1.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVAr");
	Down_Character_Reload_uint("KVAr");
}

static void lcd_page_LIST2_T1_positive_reactive_MD_DATE(void) // 最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_REACTIVE_POWER, &maximum_demand_power_data);
//    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r1.hour),
//            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.minute),
//            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.second));
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r1.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.day));
	
	
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}

static void lcd_page_LIST2_T1_positive_reactive_MD_TIME(void) // 最大需量日期
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_REACTIVE_POWER, &maximum_demand_power_data);
//    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power_r1.year),
//            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.month),
//            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.day));

	sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power_r1.hour),
	ByteBCD2HEX(maximum_demand_power_data.total_power_r1.minute),
	ByteBCD2HEX(maximum_demand_power_data.total_power_r1.second));

	
//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T2_positive_reactive_MD_DATA(void) //
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_REACTIVE_POWER, &maximum_demand_power_data);
    max_demand_data = maximum_demand_power_data.total_power_r2.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }


    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVAr");
	Down_Character_Reload_uint("KVAr");
}

static void lcd_page_LIST2_T2_positive_reactive_MD_DATE(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;
    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_REACTIVE_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r2.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}

static void lcd_page_LIST2_T2_positive_reactive_MD_TIME(void) // B1最大需量时间
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;
    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_REACTIVE_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power_r2.hour),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.minute),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.second));

//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T3_positive_reactive_MD_DATA(void) // B1最大需量功率 //3.6.3
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_REACTIVE_POWER, &maximum_demand_power_data);
    max_demand_data = maximum_demand_power_data.total_power_r3.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVAr");
	Down_Character_Reload_uint("KVAr");
}


static void lcd_page_LIST2_T3_positive_reactive_MD_DATE(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_REACTIVE_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r3.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}

static void lcd_page_LIST2_T3_positive_reactive_MD_TIME(void) // B1最大需量时间
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_REACTIVE_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power_r3.hour),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.minute),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.second));

//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}




static void lcd_page_LIST2_T4_positive_reactive_MD_DATA(void) // B1最大需量功率 //3.6.4
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_REACTIVE_POWER, &maximum_demand_power_data);
    max_demand_data = maximum_demand_power_data.total_power_r4.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVAr");
	Down_Character_Reload_uint("KVAr");

}


static void lcd_page_LIST2_T4_positive_reactive_MD_DATE(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_REACTIVE_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r4.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r4.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r4.day));
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}

static void lcd_page_LIST2_T4_positive_reactive_MD_TIME(void) // B1最大需量时间
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_REACTIVE_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power_r4.hour),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r4.minute),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r4.second));
//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}



//最大需量 反向无功
static void lcd_page_opositive_reactive_MD_DATA(void) // 最大需量  //4.6.0
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_REACTIVE_POWER, &maximum_demand_power_data);
    max_demand_data = maximum_demand_power_data.total_power.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }


    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVAr");
	Down_Character_Reload_uint("KVAr");

}


static void lcd_page_opositive_reactive_MD_DATE(void) // 最大需量时间 //4.6.0
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_REACTIVE_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_opositive_reactive_MD_TIME(void) // 最大需量时间 //4.6.0
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_REACTIVE_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power.hour),
            ByteBCD2HEX(maximum_demand_power_data.total_power.minute),
            ByteBCD2HEX(maximum_demand_power_data.total_power.second));

//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}

static void lcd_page_LIST2_T1_opositive_reactive_MD_DATA(void) // B1最大需量功率 //4.6.1
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_REACTIVE_POWER, &maximum_demand_power_data);
    max_demand_data = maximum_demand_power_data.total_power_r1.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVAr");
	Down_Character_Reload_uint("KVAr");

}


static void lcd_page_LIST2_T1_opositive_reactive_MD_DATE(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_REACTIVE_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r1.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.day));
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}

static void lcd_page_LIST2_T1_opositive_reactive_MD_TIME(void) // B1最大需量时间
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_REACTIVE_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power_r1.hour),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.minute),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.second));
//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T2_opositive_reactive_MD_DATA(void) // B1最大需量功率 //4.6.2
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_REACTIVE_POWER, &maximum_demand_power_data);
    max_demand_data = maximum_demand_power_data.total_power_r2.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVAr");
	Down_Character_Reload_uint("KVAr");

}

static void lcd_page_LIST2_T2_opositive_reactive_MD_DATE(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_REACTIVE_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r2.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.day));
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}

static void lcd_page_LIST2_T2_opositive_reactive_MD_TIME(void) // B1最大需量时间
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_REACTIVE_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power_r2.hour),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.minute),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.second));
//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T3_opositive_reactive_MD_DATA(void) // B1最大需量功率 //4.6.3
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_REACTIVE_POWER, &maximum_demand_power_data);
    max_demand_data = maximum_demand_power_data.total_power_r3.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVAr");
	Down_Character_Reload_uint("KVAr");

}


static void lcd_page_LIST2_T3_opositive_reactive_MD_DATE(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_REACTIVE_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r3.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.day));
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T3_opositive_reactive_MD_TIME(void) // B1最大需量时间
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_REACTIVE_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power_r3.hour),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.minute),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.second));
//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}

static void lcd_page_LIST2_T4_opositive_reactive_MD_DATA(void) // B1最大需量功率 //4.6.4
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_REACTIVE_POWER, &maximum_demand_power_data);
    max_demand_data = maximum_demand_power_data.total_power_r4.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVAr");
	Down_Character_Reload_uint("KVAr");

}


static void lcd_page_LIST2_T4_opositive_reactive_MD_DATE(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_REACTIVE_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r4.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r4.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r4.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}

static void lcd_page_LIST2_T4_opositive_reactive_MD_TIME(void) // B1最大需量时间
{
    clock_icon_flag = 1;
    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_REACTIVE_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power_r4.hour),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r4.minute),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r4.second));

//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}

//版本号
static void lcd_page_MET_VERSION_NUM(void) // 版本号 0.2.0
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;


    FCpyTMem((uint8_t*)lcd_displaybuf, MainData.meter_info.meter_num, 8);
    //Down_Character_Reload_up((char *)lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}

//表号
static void lcd_page_MET_NUM1(void) // 表号 96.1.0
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;
    FCpyTMem((uint8_t*)lcd_displaybuf, MainData.meter_info.meter_num, 8);
    //Down_Character_Reload_up((char *)lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_MET_NUM2(void) // 表号
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;
    memset(lcd_displaybuf, ' ', sizeof(lcd_displaybuf));
    lcd_displaybuf[0] = MainData.meter_info.meter_num[8];
    lcd_displaybuf[1] = MainData.meter_info.meter_num[9];
    //Down_Character_Reload_up((char *)lcd_displaybuf);
    //Down_Character_Reload_down("96.1.0");
    Down_Character_Reload_uint(" ");
}

static void lcd_page_LIST1_DATA(void) // 日期 0.9.1
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR),
            ByteBCD2HEX(MainData.mytmstruct.tm_year),
            ByteBCD2HEX(MainData.mytmstruct.tm_mon),
            ByteBCD2HEX(MainData.mytmstruct.tm_mday));
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}
static void lcd_page_LIST1_TIME(void) // 时间  0.9.2
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;

    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(MainData.mytmstruct.tm_hour),
            ByteBCD2HEX(MainData.mytmstruct.tm_min),
            ByteBCD2HEX(MainData.mytmstruct.tm_sec));
//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}

//A V
static void lcd_page_LIST_POW_FAC(void) // 功率因数 13.7.0
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 1;
    float a_b_c_powerfactor_max = 0;
    a_b_c_powerfactor_max = (fabs(EM_VALUE.A_Phase_parameter.a_active_powerfactor) > fabs(EM_VALUE.B_Phase_parameter.b_active_powerfactor)) ?
                            ((fabs(EM_VALUE.A_Phase_parameter.a_active_powerfactor) > fabs(EM_VALUE.C_Phase_parameter.c_active_powerfactor)) ?
                             EM_VALUE.A_Phase_parameter.a_active_powerfactor : EM_VALUE.C_Phase_parameter.c_active_powerfactor) :
                            ((fabs(EM_VALUE.B_Phase_parameter.b_active_powerfactor) > fabs(EM_VALUE.C_Phase_parameter.c_active_powerfactor)) ? EM_VALUE.B_Phase_parameter.b_active_powerfactor : EM_VALUE.C_Phase_parameter.c_active_powerfactor);

    sprintf(lcd_displaybuf, "%.2f", 	a_b_c_powerfactor_max);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");


}


static void lcd_page_LIST_F(void) // 频率 14.7.0
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;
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

//	 if (EM_VALUE.A_Phase_parameter.a_frequency > 45) {
//				frequency=EM_VALUE.A_Phase_parameter.a_frequency;
//		} else if (EM_VALUE.B_Phase_parameter.b_frequency > 45) {
//				frequency=EM_VALUE.B_Phase_parameter.b_frequency;
//		} else {
//				frequency=EM_VALUE.C_Phase_parameter.c_frequency;
//		}
    sprintf(lcd_displaybuf, "%.2f", frequency);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("Hz");
}


static void lcd_page_LIST_L1_C(void) // 电流 31.7.0
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    sprintf(lcd_displaybuf, "%.4f", EM_VALUE.A_Phase_parameter.Ia);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("A");
}


static void lcd_page_LIST_L2_C(void) // 电流  51.7.0
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    sprintf(lcd_displaybuf, "%.4f", EM_VALUE.B_Phase_parameter.Ib);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("A");
}


static void lcd_page_LIST_L3_C(void) // 电流 71.7.0
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    sprintf(lcd_displaybuf, "%.4f", EM_VALUE.C_Phase_parameter.Ic);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("A");
}


static void lcd_page_LIST_L1_V(void) // A相电压  32.7.0
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    sprintf(lcd_displaybuf, "%.2f", EM_VALUE.A_Phase_parameter.Va);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("V");
}


static void lcd_page_LIST_L2_V(void) // B相电压 52.7.0
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    sprintf(lcd_displaybuf, "%.2f", EM_VALUE.B_Phase_parameter.Vb);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("V");
}


static void lcd_page_LIST_L3_V(void) // C相电压 72.7.0
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    sprintf(lcd_displaybuf, "%.2f", EM_VALUE.C_Phase_parameter.Vc);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("V");
}


static void lcd_page_LIST_L1_POW_FAC(void) // 功率因数 33.7.0
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 1;

    sprintf(lcd_displaybuf, "%.2f", 	EM_VALUE.A_Phase_parameter.a_active_powerfactor);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
}

static void lcd_page_LIST_L2_POW_FAC(void) // 功率因数 53.7.0
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 1;

    sprintf(lcd_displaybuf, "%.2f", 	EM_VALUE.B_Phase_parameter.b_active_powerfactor);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
}

static void lcd_page_LIST_L3_POW_FAC(void) // 功率因数 73.7.0
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 1;

    sprintf(lcd_displaybuf, "%.2f", 	EM_VALUE.C_Phase_parameter.c_active_powerfactor);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
}


static void lcd_page_LIST_TOTAL_POWER(void) // 总功 15.7.0
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    float  power = 0;
    power = ((EM_VALUE.A_Phase_parameter.Pa + EM_VALUE.B_Phase_parameter.Pb + EM_VALUE.C_Phase_parameter.Pc) / 1000);
    sprintf(lcd_displaybuf, "%.4f", power);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kw");
}

static void lcd_page_LIST_POSITIVE_ACTIVE_POWER(void) // 功率 1.7.0
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    float  power = 0;
    power = EM_VALUE.A_Phase_parameter.Pa;
    sprintf(lcd_displaybuf, "%.4f", power / 1000);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kw");
}

static void lcd_page_LIST_OPOSITIVE_ACTIVE_POWER(void) // 功率 2.7.0
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    float  power = 0;
    power = EM_VALUE.B_Phase_parameter.Pb;
    sprintf(lcd_displaybuf, "%.4f", power / 1000);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kw");
}

static void lcd_page_LIST_POSITIVE_REACTIVE_POWER(void) // 功率 3.7.0
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    float  power = 0;
    //power = EM_VALUE.C_Phase_parameter.Pc;
	
	
	power = EM_VALUE.A_Phase_parameter.Qa + EM_VALUE.B_Phase_parameter.Qb + EM_VALUE.C_Phase_parameter.Qc;
    sprintf(lcd_displaybuf, "%.4f", power / 1000);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kVAr");
}

static void lcd_page_LIST_OPOSITIVE_REACTIVE_POWER(void) // 功率 4.7.0
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    float  power = 0;
    power = EM_VALUE.A_Phase_parameter.Pa + EM_VALUE.B_Phase_parameter.Pb + EM_VALUE.C_Phase_parameter.Pc;
    sprintf(lcd_displaybuf, "%.4f", power / 1000);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kVAr");
}

static void lcd_page_LIST_BATTERY_V(void) // 电池电压  96.6.3
{
    clock_icon_flag = 0;
    battery_icon_flag = 1;
    power_factor_icon_flag = 0;

    sprintf(lcd_displaybuf, "%.2f", bat2_vdd);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("V");
}

/**************************** 校准系数 ******************************/
static void lcd_page_LIST_VCOEF(void) // 电压校准系数  90.7.1
{
    clock_icon_flag = 0;
    battery_icon_flag = 0;
    power_factor_icon_flag = 0;

    sprintf(lcd_displaybuf, "PT-%.2f", em_config.voltage_coefficient);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("");
}

static void lcd_page_LIST_ICOEF(void) // 电流校准系数  90.7.2
{
    clock_icon_flag = 0;
    battery_icon_flag = 0;
    power_factor_icon_flag = 0;

    sprintf(lcd_displaybuf, "CT-%.2f", em_config.current_coefficient);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("");
}

/**************************** history energy ******************************/
//第一阶段
static void lcd_page_LIST1_positive_ACTIVE_PRE_1ST_energy(void) // 正向总功显示 1.8.0.101
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_FOR_ACTIVE_ENERGY, &energy_data);

    if(energy_data.total_energy < 0.01)
    {
        energy_data.total_energy = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.total_energy);

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}

static void lcd_page_LIST1_T1_positive_ACTIVE_PRE_1ST_energy(void) // T1 1.8.1.101
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_FOR_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r1 < 0.01)
    {
        energy_data.energy_r1 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r1);

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}

static void lcd_page_LIST1_T2_positive_ACTIVE_PRE_1ST_energy(void) // T2 1.8.2.101
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_FOR_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r2 < 0.01)
    {
        energy_data.energy_r2 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r2);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}


static void lcd_page_LIST1_T3_positive_ACTIVE_PRE_1ST_energy(void) // T3 1.8.3.101
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_FOR_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r3 < 0.01)
    {
        energy_data.energy_r3 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r3);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}

static void lcd_page_LIST1_T4_positive_ACTIVE_PRE_1ST_energy(void) // T4 1.8.4.101
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_FOR_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r4 < 0.01)
    {
        energy_data.energy_r4 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r4);

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}


static void lcd_page_LIST1_opositive_ACTIVE_PRE_1ST_energy(void) // 正向总功显示 2.8.0.101
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_REVE_ACTIVE_ENERGY, &energy_data);

    if(energy_data.total_energy < 0.01)
    {
        energy_data.total_energy = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.total_energy);

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}

static void lcd_page_LIST1_T1_opositive_ACTIVE_PRE_1ST_energy(void) // T1 2.8.1.101
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_REVE_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r1 < 0.01)
    {
        energy_data.energy_r1 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r1);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}

static void lcd_page_LIST1_T2_opositive_ACTIVE_PRE_1ST_energy(void) // T2 2.8.2.101
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_REVE_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r2 < 0.01)
    {
        energy_data.energy_r2 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r2);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}


static void lcd_page_LIST1_T3_opositive_ACTIVE_PRE_1ST_energy(void) // T3 2.8.3.101
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_REVE_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r3 < 0.01)
    {
        energy_data.energy_r3 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r3);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}

static void lcd_page_LIST1_T4_opositive_ACTIVE_PRE_1ST_energy(void) // T4 2.8.4.101
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_REVE_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r4 < 0.01)
    {
        energy_data.energy_r4 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r4);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}



static void lcd_page_LIST1_positive_REACTIVE_PRE_1ST_energy(void) // 正向无功总功显示 3.8.0.101
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_FOR_REACTIVE_ENERGY, &energy_data);

    if(energy_data.total_energy < 0.01)
    {
        energy_data.total_energy = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.total_energy);

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");

}

static void lcd_page_LIST1_T1_positive_REACTIVE_PRE_1ST_energy(void) // T1 3.8.1.101
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_FOR_REACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r1 < 0.01)
    {
        energy_data.energy_r1 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r1);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");

}

static void lcd_page_LIST1_T2_positive_REACTIVE_PRE_1ST_energy(void) // T2 3.8.2.101
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_FOR_REACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r2 < 0.01)
    {
        energy_data.energy_r2 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r2);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");

}


static void lcd_page_LIST1_T3_positive_REACTIVE_PRE_1ST_energy(void) // T3 3.8.3.101
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_FOR_REACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r3 < 0.01)
    {
        energy_data.energy_r3 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r3);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");

}

static void lcd_page_LIST1_T4_positive_REACTIVE_PRE_1ST_energy(void) // T4 3.8.4.101
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_FOR_REACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r4 < 0.01)
    {
        energy_data.energy_r4 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r4);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");

}


static void lcd_page_LIST1_opositive_REACTIVE_PRE_1ST_energy(void) // 正向总功显示 4.8.0.101
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_REVE_REACTIVE_ENERGY, &energy_data);

    if(energy_data.total_energy < 0.01)
    {
        energy_data.total_energy = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.total_energy);

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");

}

static void lcd_page_LIST1_T1_opositive_REACTIVE_PRE_1ST_energy(void) // T1 4.8.1.101
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;
    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_REVE_REACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r1 < 0.01)
    {
        energy_data.energy_r1 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r1);

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");

}

static void lcd_page_LIST1_T2_opositive_REACTIVE_PRE_1ST_energy(void) // T2 4.8.2.101
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_REVE_REACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r2 < 0.01)
    {
        energy_data.energy_r2 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r2);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");

}


static void lcd_page_LIST1_T3_opositive_REACTIVE_PRE_1ST_energy(void) // T3 4.8.3.101
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;
    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_REVE_REACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r3 < 0.01)
    {
        energy_data.energy_r3 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r3);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");

}

static void lcd_page_LIST1_T4_opositive_REACTIVE_PRE_1ST_energy(void) // T4 4.8.4.101
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;
    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_REVE_REACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r4 < 0.01)
    {
        energy_data.energy_r4 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r4);

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");

}

//第二阶段
static void lcd_page_LIST1_positive_ACTIVE_PRE_2ST_energy(void) // 正向总功显示 1.8.0.102
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_FOR_ACTIVE_ENERGY, &energy_data);

    if(energy_data.total_energy < 0.01)
    {
        energy_data.total_energy = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.total_energy);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("kwh");
	Down_Character_Reload_uint("kwh");

}

static void lcd_page_LIST1_T1_positive_ACTIVE_PRE_2ST_energy(void) // T1 1.8.1.102
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_FOR_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r1 < 0.01)
    {
        energy_data.energy_r1 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r1);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("kwh");
	Down_Character_Reload_uint("kwh");

}

static void lcd_page_LIST1_T2_positive_ACTIVE_PRE_2ST_energy(void) // T2 1.8.2.102
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_FOR_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r2 < 0.01)
    {
        energy_data.energy_r2 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r2);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_Character_Reload_uint("kwh");
	Down_Character_Reload_uint("kwh");

}


static void lcd_page_LIST1_T3_positive_ACTIVE_PRE_2ST_energy(void) // T3 1.8.3.102
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_FOR_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r3 < 0.01)
    {
        energy_data.energy_r3 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r3);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_Character_Reload_uint("kwh");
	Down_Character_Reload_uint("kwh");

}

static void lcd_page_LIST1_T4_positive_ACTIVE_PRE_2ST_energy(void) // T4 1.8.4.102
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_FOR_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r4 < 0.01)
    {
        energy_data.energy_r4 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r4);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}


static void lcd_page_LIST1_opositive_ACTIVE_PRE_2ST_energy(void) // 反向有功总功显示 2.8.0.102
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;
    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_REVE_ACTIVE_ENERGY, &energy_data);

    if(energy_data.total_energy < 0.01)
    {
        energy_data.total_energy = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.total_energy);

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}

static void lcd_page_LIST1_T1_opositive_ACTIVE_PRE_2ST_energy(void) // T1 2.8.1.102
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_REVE_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r1 < 0.01)
    {
        energy_data.energy_r1 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r1);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}

static void lcd_page_LIST1_T2_opositive_ACTIVE_PRE_2ST_energy(void) // T2 2.8.2.102
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_REVE_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r2 < 0.01)
    {
        energy_data.energy_r2 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r2);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}


static void lcd_page_LIST1_T3_opositive_ACTIVE_PRE_2ST_energy(void) // T3 2.8.3.102
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_REVE_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r3 < 0.01)
    {
        energy_data.energy_r3 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r3);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}

static void lcd_page_LIST1_T4_opositive_ACTIVE_PRE_2ST_energy(void) // T4 2.8.4.102
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_REVE_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r4 < 0.01)
    {
        energy_data.energy_r4 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r4);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}



static void lcd_page_LIST1_positive_REACTIVE_PRE_2ST_energy(void) // 正向总功显示 3.8.0.102
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_FOR_REACTIVE_ENERGY, &energy_data);

    if(energy_data.total_energy < 0.01)
    {
        energy_data.total_energy = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.total_energy);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");

}

static void lcd_page_LIST1_T1_positive_REACTIVE_PRE_2ST_energy(void) // T1 3.8.1.102
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_FOR_REACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r1 < 0.01)
    {
        energy_data.energy_r1 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r1);

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");

}

static void lcd_page_LIST1_T2_positive_REACTIVE_PRE_2ST_energy(void) // T2 3.8.2.102
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_FOR_REACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r2 < 0.01)
    {
        energy_data.energy_r2 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r2);

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");

}


static void lcd_page_LIST1_T3_positive_REACTIVE_PRE_2ST_energy(void) // T3 3.8.3.102
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_FOR_REACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r3 < 0.01)
    {
        energy_data.energy_r3 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r3);

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");

}

static void lcd_page_LIST1_T4_positive_REACTIVE_PRE_2ST_energy(void) // T4 3.8.4.102
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_FOR_REACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r4 < 0.01)
    {
        energy_data.energy_r4 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r4);

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");

}


static void lcd_page_LIST1_opositive_REACTIVE_PRE_2ST_energy(void) // 正向总功显示 4.8.0.102
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_REVE_REACTIVE_ENERGY, &energy_data);

    if(energy_data.total_energy < 0.01)
    {
        energy_data.total_energy = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.total_energy);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");
}


static void lcd_page_LIST1_T1_opositive_REACTIVE_PRE_2ST_energy(void) // T1 4.8.1.102
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;
    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_REVE_REACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r1 < 0.01)
    {
        energy_data.energy_r1 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r1);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");
}

static void lcd_page_LIST1_T2_opositive_REACTIVE_PRE_2ST_energy(void) // T2 4.8.2.102
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_REVE_REACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r2 < 0.01)
    {
        energy_data.energy_r2 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r2);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");
}


static void lcd_page_LIST1_T3_opositive_REACTIVE_PRE_2ST_energy(void) // T3 4.8.3.102
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_REVE_REACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r3 < 0.01)
    {
        energy_data.energy_r3 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r3);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");
}

static void lcd_page_LIST1_T4_opositive_REACTIVE_PRE_2ST_energy(void) // T4 4.8.4.102
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_REVE_REACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r4 < 0.01)
    {
        energy_data.energy_r4 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r4);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");
}

//第三阶段
static void lcd_page_LIST1_positive_ACTIVE_PRE_3ST_energy(void) // 正向总功显示 1.8.0.103
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE3_FOR_ACTIVE_ENERGY, &energy_data);

    if(energy_data.total_energy < 0.01)
    {
        energy_data.total_energy = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.total_energy);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("kwh");
	Down_Character_Reload_uint("kwh");
}

static void lcd_page_LIST1_T1_positive_ACTIVE_PRE_3ST_energy(void) // T1 1.8.1.103
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE3_FOR_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r1 < 0.01)
    {
        energy_data.energy_r1 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r1);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("kwh");
	Down_Character_Reload_uint("kwh");
}

static void lcd_page_LIST1_T2_positive_ACTIVE_PRE_3ST_energy(void) // T2 1.8.2.103
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE3_FOR_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r2 < 0.01)
    {
        energy_data.energy_r2 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r2);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}


static void lcd_page_LIST1_T3_positive_ACTIVE_PRE_3ST_energy(void) // T3 1.8.3.103
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE3_FOR_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r3 < 0.01)
    {
        energy_data.energy_r3 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r3);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}

static void lcd_page_LIST1_T4_positive_ACTIVE_PRE_3ST_energy(void) // T3 1.8.4.103
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE3_FOR_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r4 < 0.01)
    {
        energy_data.energy_r4 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r4);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}


static void lcd_page_LIST1_opositive_ACTIVE_PRE_3ST_energy(void) // 反向有功总功显示 2.8.0.103
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;
    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE3_REVE_ACTIVE_ENERGY, &energy_data);

    if(energy_data.total_energy < 0.01)
    {
        energy_data.total_energy = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.total_energy);

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}

static void lcd_page_LIST1_T1_opositive_ACTIVE_PRE_3ST_energy(void) // T1 2.8.1.103
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE3_REVE_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r1 < 0.01)
    {
        energy_data.energy_r1 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r1);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}

static void lcd_page_LIST1_T2_opositive_ACTIVE_PRE_3ST_energy(void) // T2 2.8.2.103
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE3_REVE_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r2 < 0.01)
    {
        energy_data.energy_r2 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r2);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}


static void lcd_page_LIST1_T3_opositive_ACTIVE_PRE_3ST_energy(void) // T3 2.8.3.103
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE3_REVE_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r3 < 0.01)
    {
        energy_data.energy_r3 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r3);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}


static void lcd_page_LIST1_T4_opositive_ACTIVE_PRE_3ST_energy(void) // T3 2.8.4.103
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE3_REVE_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r4 < 0.01)
    {
        energy_data.energy_r4 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r4);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}




static void lcd_page_LIST1_positive_REACTIVE_PRE_3ST_energy(void) // 正向总功显示 3.8.0.103
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE3_FOR_REACTIVE_ENERGY, &energy_data);

    if(energy_data.total_energy < 0.01)
    {
        energy_data.total_energy = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.total_energy);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");
}

static void lcd_page_LIST1_T1_positive_REACTIVE_PRE_3ST_energy(void) // T1 3.8.1.103
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE3_FOR_REACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r1 < 0.01)
    {
        energy_data.energy_r1 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r1);

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");
}

static void lcd_page_LIST1_T2_positive_REACTIVE_PRE_3ST_energy(void) // T2 3.8.2.103
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE3_FOR_REACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r2 < 0.01)
    {
        energy_data.energy_r2 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r2);

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");
}


static void lcd_page_LIST1_T3_positive_REACTIVE_PRE_3ST_energy(void) // T3 3.8.3.103
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE3_FOR_REACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r3 < 0.01)
    {
        energy_data.energy_r3 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r3);

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");
}

static void lcd_page_LIST1_T4_positive_REACTIVE_PRE_3ST_energy(void) // T3 3.8.4.103
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE3_FOR_REACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r4 < 0.01)
    {
        energy_data.energy_r4 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r4);

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");
}

//4.8.0.103 ,T1 ~ T4
static void lcd_page_LIST1_TALL_opositive_REACTIVE_PRE_3ST_energy(EnergyType energyType, uint8_t type) // 4.8.0.103 ~ T4 4.8.4.103
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;

    // 读取 eeprom 的需量数据
    energy_total_4rate_data_t energy_data = {0};    // 读取结构体

    if(type == 0)
    {
        DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE3_REVE_REACTIVE_ENERGY, &energy_data);

    }
    else if(type == 1)
    {
        DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE4_FOR_ACTIVE_ENERGY, &energy_data);

    }
    else if(type == 2)
    {
        DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE4_REVE_ACTIVE_ENERGY, &energy_data);

    }
    else if(type == 3)
    {
        DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE4_FOR_REACTIVE_ENERGY, &energy_data);

    }
    else if(type == 4)
    {
        DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE4_REVE_REACTIVE_ENERGY, &energy_data);
    }

    float* energyPtr = NULL;

    switch (energyType)
    {
        case ENERGY_RA:
            energyPtr = &energy_data.total_energy;
            break;

        case ENERGY_R1:
            energyPtr = &energy_data.energy_r1;
            break;

        case ENERGY_R2:
            energyPtr = &energy_data.energy_r2;
            break;

        case ENERGY_R3:
            energyPtr = &energy_data.energy_r3;
            break;

        case ENERGY_R4:
            energyPtr = &energy_data.energy_r4;
            break;

        default:
            // 处理错误情况，例如添加日志或打印错误信息
            return;
    }

    if (*energyPtr < 0.01)
    {
        *energyPtr = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", *energyPtr);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);

    if(type == 0 || type == 3 || type == 4)
    {
		Down_Character_Reload_uint("KVArh");
//        Down_kvArh_Reload_uint("KVArh");
    }
    else if(type == 1 || type == 2)
    {
		Down_Character_Reload_uint("kwh");
//        Down_kvArh_Reload_uint("kwh");
    }
}

static void lcd_page_LIST1_opositive_REACTIVE_PRE_3ST_energy(void) // 正向总功显示 4.8.0.103
{
//	clock_icon_flag =0;
//
//	power_factor_icon_flag=0;
//
//				/*************** 读取eeprom 的需量数据 *****************/
//	energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
//	DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE3_REVE_REACTIVE_ENERGY, &energy_data);
//	if(energy_data.total_energy<0.01)
//	{
//		energy_data.total_energy=0;
//	}
//	sprintf(lcd_displaybuf, "%.1f", energy_data.total_energy);
//	Down_Character_Reload_up(lcd_displaybuf);
//	Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//	Down_kvArh_Reload_uint("KVArh");
    lcd_page_LIST1_TALL_opositive_REACTIVE_PRE_3ST_energy(ENERGY_RA, 0);
}



static void lcd_page_LIST1_T1_opositive_REACTIVE_PRE_3ST_energy(void) // T1 4.8.1.103
{
//	clock_icon_flag =0;
//
//	power_factor_icon_flag=0;
//				/*************** 读取eeprom 的需量数据 *****************/
//	energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
//	DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE3_REVE_REACTIVE_ENERGY, &energy_data);
//	if(energy_data.energy_r1<0.01)
//	{
//		energy_data.energy_r1=0;
//	}
//	sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r1);
//	Down_Character_Reload_up(lcd_displaybuf);
//	Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//	Down_kvArh_Reload_uint("KVArh");
    lcd_page_LIST1_TALL_opositive_REACTIVE_PRE_3ST_energy(ENERGY_R1, 0);
}

static void lcd_page_LIST1_T2_opositive_REACTIVE_PRE_3ST_energy(void) // T2 4.8.2.103
{
//	clock_icon_flag =0;
//	power_factor_icon_flag=0;
//
//				/*************** 读取eeprom 的需量数据 *****************/
//	energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
//	DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE3_REVE_REACTIVE_ENERGY, &energy_data);
//	if(energy_data.energy_r2<0.01)
//	{
//		energy_data.energy_r2=0;
//	}
//	sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r2);
//	Down_Character_Reload_up(lcd_displaybuf);
//	Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//	Down_kvArh_Reload_uint("KVArh");
    lcd_page_LIST1_TALL_opositive_REACTIVE_PRE_3ST_energy(ENERGY_R2, 0);
}


static void lcd_page_LIST1_T3_opositive_REACTIVE_PRE_3ST_energy(void) // T3 4.8.3.103
{
//	clock_icon_flag =0;
//
//	power_factor_icon_flag=0;
//
//				/*************** 读取eeprom 的需量数据 *****************/
//	energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
//	DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE3_REVE_REACTIVE_ENERGY, &energy_data);
//	if(energy_data.energy_r3<0.01)
//	{
//		energy_data.energy_r3=0;
//	}
//	sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r3);
//	Down_Character_Reload_up(lcd_displaybuf);
//	Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//	Down_kvArh_Reload_uint("KVArh");

    lcd_page_LIST1_TALL_opositive_REACTIVE_PRE_3ST_energy(ENERGY_R3, 0);
}


static void lcd_page_LIST1_T4_opositive_REACTIVE_PRE_3ST_energy(void) // T4 4.8.4.103
{
//	clock_icon_flag =0;
//
//	power_factor_icon_flag=0;
//
//				/*************** 读取eeprom 的需量数据 *****************/
//	energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
//	DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE3_REVE_REACTIVE_ENERGY, &energy_data);
//	if(energy_data.energy_r4<0.01)
//	{
//		energy_data.energy_r4=0;
//	}
//	sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r4);
//	Down_Character_Reload_up(lcd_displaybuf);
//	Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//	Down_kvArh_Reload_uint("KVArh");
    lcd_page_LIST1_TALL_opositive_REACTIVE_PRE_3ST_energy(ENERGY_R4, 0);
}

//第四阶段
static void lcd_page_LIST1_positive_ACTIVE_PRE_4ST_energy(void) // 正向总功显示 1.8.0.104
{
//	clock_icon_flag =0;
//	power_factor_icon_flag=0;
//
//		/*************** 读取eeprom 的需量数据 *****************/
//	energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
//	DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE4_FOR_ACTIVE_ENERGY, &energy_data);
//	if(energy_data.total_energy<0.01)
//	{
//		energy_data.total_energy=0;
//	}
//	sprintf(lcd_displaybuf, "%.1f", energy_data.total_energy);
//	Down_Character_Reload_up(lcd_displaybuf);
//	Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//	Down_kvArh_Reload_uint("kwh");
    lcd_page_LIST1_TALL_opositive_REACTIVE_PRE_3ST_energy(ENERGY_RA, 1);
}

static void lcd_page_LIST1_T1_positive_ACTIVE_PRE_4ST_energy(void) // T1 1.8.1.104
{
//	clock_icon_flag =0;
//	power_factor_icon_flag=0;
//
//			/*************** 读取eeprom 的需量数据 *****************/
//	energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
//	DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE4_FOR_ACTIVE_ENERGY, &energy_data);
//	if(energy_data.energy_r1<0.01)
//	{
//		energy_data.energy_r1=0;
//	}
//	sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r1);
//	Down_Character_Reload_up(lcd_displaybuf);
//	Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//	Down_kvArh_Reload_uint("kwh");
    lcd_page_LIST1_TALL_opositive_REACTIVE_PRE_3ST_energy(ENERGY_R1, 1);
}

static void lcd_page_LIST1_T2_positive_ACTIVE_PRE_4ST_energy(void) // T2 1.8.2.104
{
//	clock_icon_flag =0;
//
//	power_factor_icon_flag=0;
//
//			/*************** 读取eeprom 的需量数据 *****************/
//	energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
//	DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE4_FOR_ACTIVE_ENERGY, &energy_data);
//	if(energy_data.energy_r2<0.01)
//	{
//		energy_data.energy_r2=0;
//	}
//	sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r2);
//	Down_Character_Reload_up(lcd_displaybuf);
//	Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//	Down_Character_Reload_uint("kwh");
    lcd_page_LIST1_TALL_opositive_REACTIVE_PRE_3ST_energy(ENERGY_R2, 1);
}


static void lcd_page_LIST1_T3_positive_ACTIVE_PRE_4ST_energy(void) // T3 1.8.3.104
{
//	clock_icon_flag =0;
//
//	power_factor_icon_flag=0;
//
//			/*************** 读取eeprom 的需量数据 *****************/
//	energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
//	DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE4_FOR_ACTIVE_ENERGY, &energy_data);
//	if(energy_data.energy_r3<0.01)
//	{
//		energy_data.energy_r3=0;
//	}
//	sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r3);
//	Down_Character_Reload_up(lcd_displaybuf);
//	Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//	Down_Character_Reload_uint("kwh");
    lcd_page_LIST1_TALL_opositive_REACTIVE_PRE_3ST_energy(ENERGY_R3, 1);
}


static void lcd_page_LIST1_T4_positive_ACTIVE_PRE_4ST_energy(void) // T3 1.8.4.104
{
//	clock_icon_flag =0;
//
//	power_factor_icon_flag=0;
//
//			/*************** 读取eeprom 的需量数据 *****************/
//	energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
//	DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE4_FOR_ACTIVE_ENERGY, &energy_data);
//	if(energy_data.energy_r4<0.01)
//	{
//		energy_data.energy_r4=0;
//	}
//	sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r4);
//	Down_Character_Reload_up(lcd_displaybuf);
//	Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//	Down_Character_Reload_uint("kwh");
    lcd_page_LIST1_TALL_opositive_REACTIVE_PRE_3ST_energy(ENERGY_R4, 1);
}

static void lcd_page_LIST1_opositive_ACTIVE_PRE_4ST_energy(void) // 反向有功总功显示 2.8.0.104
{
//	clock_icon_flag =0;
//
//	power_factor_icon_flag=0;
//			/*************** 读取eeprom 的需量数据 *****************/
//	energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
//	DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE4_REVE_ACTIVE_ENERGY, &energy_data);
//	if(energy_data.total_energy<0.01)
//	{
//		energy_data.total_energy=0;
//	}
//	sprintf(lcd_displaybuf, "%.1f", energy_data.total_energy);
//
//	Down_Character_Reload_up(lcd_displaybuf);
//	Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//	Down_Character_Reload_uint("kwh");
    lcd_page_LIST1_TALL_opositive_REACTIVE_PRE_3ST_energy(ENERGY_RA, 2);
}

static void lcd_page_LIST1_T1_opositive_ACTIVE_PRE_4ST_energy(void) // T1 2.8.1.104
{
//	clock_icon_flag =0;
//
//	power_factor_icon_flag=0;
//
//			/*************** 读取eeprom 的需量数据 *****************/
//	energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
//	DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE4_REVE_ACTIVE_ENERGY, &energy_data);
//	if(energy_data.energy_r1<0.01)
//	{
//		energy_data.energy_r1=0;
//	}
//	sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r1);
//	Down_Character_Reload_up(lcd_displaybuf);
//	Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//	Down_Character_Reload_uint("kwh");
    lcd_page_LIST1_TALL_opositive_REACTIVE_PRE_3ST_energy(ENERGY_R1, 2);
}

static void lcd_page_LIST1_T2_opositive_ACTIVE_PRE_4ST_energy(void) // T2 2.8.2.104
{
//	clock_icon_flag =0;
//
//	power_factor_icon_flag=0;
//
//			/*************** 读取eeprom 的需量数据 *****************/
//	energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
//	DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE4_REVE_ACTIVE_ENERGY, &energy_data);
//	if(energy_data.energy_r2<0.01)
//	{
//		energy_data.energy_r2=0;
//	}
//	sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r2);
//	Down_Character_Reload_up(lcd_displaybuf);
//	Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//	Down_Character_Reload_uint("kwh");
    lcd_page_LIST1_TALL_opositive_REACTIVE_PRE_3ST_energy(ENERGY_R2, 2);
}


static void lcd_page_LIST1_T3_opositive_ACTIVE_PRE_4ST_energy(void) // T3 2.8.3.104
{
//	clock_icon_flag =0;
//
//	power_factor_icon_flag=0;
//
//			/*************** 读取eeprom 的需量数据 *****************/
//	energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
//	DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE4_REVE_ACTIVE_ENERGY, &energy_data);
//	if(energy_data.energy_r3<0.01)
//	{
//		energy_data.energy_r3=0;
//	}
//	sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r3);
//	Down_Character_Reload_up(lcd_displaybuf);
//	Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//	Down_Character_Reload_uint("kwh");
    lcd_page_LIST1_TALL_opositive_REACTIVE_PRE_3ST_energy(ENERGY_R3, 2);
}


static void lcd_page_LIST1_T4_opositive_ACTIVE_PRE_4ST_energy(void) // T3 2.8.4.104
{
//	clock_icon_flag =0;
//
//	power_factor_icon_flag=0;
//
//			/*************** 读取eeprom 的需量数据 *****************/
//	energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
//	DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE4_REVE_ACTIVE_ENERGY, &energy_data);
//	if(energy_data.energy_r4<0.01)
//	{
//		energy_data.energy_r4=0;
//	}
//	sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r4);
//	Down_Character_Reload_up(lcd_displaybuf);
//	Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//	Down_Character_Reload_uint("kwh");
    lcd_page_LIST1_TALL_opositive_REACTIVE_PRE_3ST_energy(ENERGY_R4, 2);
}


static void lcd_page_LIST1_positive_REACTIVE_PRE_4ST_energy(void) // 正向总功显示 3.8.0.104
{
//	clock_icon_flag =0;
//
//	power_factor_icon_flag=0;
//
//				/*************** 读取eeprom 的需量数据 *****************/
//	energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
//	DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE4_FOR_REACTIVE_ENERGY, &energy_data);
//	if(energy_data.total_energy<0.01)
//	{
//		energy_data.total_energy=0;
//	}
//	sprintf(lcd_displaybuf, "%.1f", energy_data.total_energy);
//	Down_Character_Reload_up(lcd_displaybuf);
//	Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//	Down_kvArh_Reload_uint("KVArh");
    lcd_page_LIST1_TALL_opositive_REACTIVE_PRE_3ST_energy(ENERGY_RA, 3);
}

static void lcd_page_LIST1_T1_positive_REACTIVE_PRE_4ST_energy(void) // T1 3.8.1.104
{
//	clock_icon_flag =0;
//
//	power_factor_icon_flag=0;
//
//				/*************** 读取eeprom 的需量数据 *****************/
//	energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
//	DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE4_FOR_REACTIVE_ENERGY, &energy_data);
//	if(energy_data.energy_r1<0.01)
//	{
//		energy_data.energy_r1=0;
//	}
//	sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r1);
//
//	Down_Character_Reload_up(lcd_displaybuf);
//	Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//	Down_kvArh_Reload_uint("KVArh");
    lcd_page_LIST1_TALL_opositive_REACTIVE_PRE_3ST_energy(ENERGY_R1, 3);
}

static void lcd_page_LIST1_T2_positive_REACTIVE_PRE_4ST_energy(void) // T2 3.8.2.104
{
//	clock_icon_flag =0;
//
//	power_factor_icon_flag=0;
//
//				/*************** 读取eeprom 的需量数据 *****************/
//	energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
//	DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE4_FOR_REACTIVE_ENERGY, &energy_data);
//	if(energy_data.energy_r2<0.01)
//	{
//		energy_data.energy_r2=0;
//	}
//	sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r2);
//
//	Down_Character_Reload_up(lcd_displaybuf);
//	Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//	Down_kvArh_Reload_uint("KVArh");
    lcd_page_LIST1_TALL_opositive_REACTIVE_PRE_3ST_energy(ENERGY_R2, 3);
}


static void lcd_page_LIST1_T3_positive_REACTIVE_PRE_4ST_energy(void) // T3 3.8.3.104
{
//	clock_icon_flag =0;
//
//	power_factor_icon_flag=0;
//
//				/*************** 读取eeprom 的需量数据 *****************/
//	energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
//	DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE4_FOR_REACTIVE_ENERGY, &energy_data);
//	if(energy_data.energy_r3<0.01)
//	{
//		energy_data.energy_r3=0;
//	}
//	sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r3);
//
//	Down_Character_Reload_up(lcd_displaybuf);
//	Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//	Down_kvArh_Reload_uint("KVArh");
    lcd_page_LIST1_TALL_opositive_REACTIVE_PRE_3ST_energy(ENERGY_R3, 3);
}


static void lcd_page_LIST1_T4_positive_REACTIVE_PRE_4ST_energy(void) // T3 3.8.3.104
{
//	clock_icon_flag =0;
//
//	power_factor_icon_flag=0;
//
//				/*************** 读取eeprom 的需量数据 *****************/
//	energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
//	DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE4_FOR_REACTIVE_ENERGY, &energy_data);
//	if(energy_data.energy_r4<0.01)
//	{
//		energy_data.energy_r4=0;
//	}
//	sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r4);
//
//	Down_Character_Reload_up(lcd_displaybuf);
//	Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//	Down_kvArh_Reload_uint("KVArh");
    lcd_page_LIST1_TALL_opositive_REACTIVE_PRE_3ST_energy(ENERGY_R4, 3);
}

static void lcd_page_LIST1_opositive_REACTIVE_PRE_4ST_energy(void) // 正向总功显示 4.8.0.104
{
//	clock_icon_flag =0;
//
//	power_factor_icon_flag=0;
//
//				/*************** 读取eeprom 的需量数据 *****************/
//	energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
//	DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE4_REVE_REACTIVE_ENERGY, &energy_data);
//	if(energy_data.total_energy<0.01)
//	{
//		energy_data.total_energy=0;
//	}
//	sprintf(lcd_displaybuf, "%.1f", energy_data.total_energy);
//	Down_Character_Reload_up(lcd_displaybuf);
//	Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//	Down_kvArh_Reload_uint("KVArh");
    lcd_page_LIST1_TALL_opositive_REACTIVE_PRE_3ST_energy(ENERGY_RA, 4);
}

static void lcd_page_LIST1_T1_opositive_REACTIVE_PRE_4ST_energy(void) // T1 4.8.1.104
{
//	clock_icon_flag =0;
//
//	power_factor_icon_flag=0;
//				/*************** 读取eeprom 的需量数据 *****************/
//	energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
//	DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE4_REVE_REACTIVE_ENERGY, &energy_data);
//	if(energy_data.energy_r1<0.01)
//	{
//		energy_data.energy_r1=0;
//	}
//	sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r1);
//	Down_Character_Reload_up(lcd_displaybuf);
//	Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//	Down_kvArh_Reload_uint("KVArh");
    lcd_page_LIST1_TALL_opositive_REACTIVE_PRE_3ST_energy(ENERGY_R1, 4);
}

static void lcd_page_LIST1_T2_opositive_REACTIVE_PRE_4ST_energy(void) // T2 4.8.2.104
{
//	clock_icon_flag =0;
//	power_factor_icon_flag=0;
//
//				/*************** 读取eeprom 的需量数据 *****************/
//	energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
//	DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE4_REVE_REACTIVE_ENERGY, &energy_data);
//	if(energy_data.energy_r2<0.01)
//	{
//		energy_data.energy_r2=0;
//	}
//	sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r2);
//	Down_Character_Reload_up(lcd_displaybuf);
//	Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//	Down_kvArh_Reload_uint("KVArh");
    lcd_page_LIST1_TALL_opositive_REACTIVE_PRE_3ST_energy(ENERGY_R2, 4);
}


static void lcd_page_LIST1_T3_opositive_REACTIVE_PRE_4ST_energy(void) // T3 4.8.3.104
{
//	clock_icon_flag =0;
//
//	power_factor_icon_flag=0;
//
//				/*************** 读取eeprom 的需量数据 *****************/
//	energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
//	DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE4_REVE_REACTIVE_ENERGY, &energy_data);
//	if(energy_data.energy_r3<0.01)
//	{
//		energy_data.energy_r3=0;
//	}
//	sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r3);
//	Down_Character_Reload_up(lcd_displaybuf);
//	Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//	Down_kvArh_Reload_uint("KVArh");
    lcd_page_LIST1_TALL_opositive_REACTIVE_PRE_3ST_energy(ENERGY_R3, 4);
}


static void lcd_page_LIST1_T4_opositive_REACTIVE_PRE_4ST_energy(void) // T3 4.8.4.104
{
//	clock_icon_flag =0;
//
//	power_factor_icon_flag=0;
//
//				/*************** 读取eeprom 的需量数据 *****************/
//	energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
//	DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE4_REVE_REACTIVE_ENERGY, &energy_data);
//	if(energy_data.energy_r4<0.01)
//	{
//		energy_data.energy_r4=0;
//	}
//	sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r4);
//	Down_Character_Reload_up(lcd_displaybuf);
//	Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//	Down_kvArh_Reload_uint("KVArh");
    lcd_page_LIST1_TALL_opositive_REACTIVE_PRE_3ST_energy(ENERGY_R4, 4);
}

//第五阶段
static void lcd_page_LIST1_positive_ACTIVE_PRE_5ST_energy(void) // 正向总功显示 1.8.0.105
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE5_FOR_ACTIVE_ENERGY, &energy_data);

    if(energy_data.total_energy < 0.01)
    {
        energy_data.total_energy = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.total_energy);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("kwh");
	Down_Character_Reload_uint("kwh");	
}

static void lcd_page_LIST1_T1_positive_ACTIVE_PRE_5ST_energy(void) // T1 1.8.1.105
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE5_FOR_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r1 < 0.01)
    {
        energy_data.energy_r1 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r1);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("kwh");
	Down_Character_Reload_uint("kwh");	
}

static void lcd_page_LIST1_T2_positive_ACTIVE_PRE_5ST_energy(void) // T2 1.8.2.105
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE5_FOR_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r2 < 0.01)
    {
        energy_data.energy_r2 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r2);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}


static void lcd_page_LIST1_T3_positive_ACTIVE_PRE_5ST_energy(void) // T3 1.8.3.105
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE5_FOR_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r3 < 0.01)
    {
        energy_data.energy_r3 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r3);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}


static void lcd_page_LIST1_T4_positive_ACTIVE_PRE_5ST_energy(void) // T3 1.8.4.105
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE5_FOR_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r4 < 0.01)
    {
        energy_data.energy_r4 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r4);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}

static void lcd_page_LIST1_opositive_ACTIVE_PRE_5ST_energy(void) // 反向有功总功显示 2.8.0.105
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;
    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE5_REVE_ACTIVE_ENERGY, &energy_data);

    if(energy_data.total_energy < 0.01)
    {
        energy_data.total_energy = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.total_energy);

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}

static void lcd_page_LIST1_T1_opositive_ACTIVE_PRE_5ST_energy(void) // T1 2.8.1.105
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE5_REVE_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r1 < 0.01)
    {
        energy_data.energy_r1 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r1);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}

static void lcd_page_LIST1_T2_opositive_ACTIVE_PRE_5ST_energy(void) // T2 2.8.2.105
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE5_REVE_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r2 < 0.01)
    {
        energy_data.energy_r2 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r2);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}


static void lcd_page_LIST1_T3_opositive_ACTIVE_PRE_5ST_energy(void) // T3 2.8.3.105
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE5_REVE_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r3 < 0.01)
    {
        energy_data.energy_r3 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r3);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}


static void lcd_page_LIST1_T4_opositive_ACTIVE_PRE_5ST_energy(void) // T3 2.8.3.105
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE5_REVE_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r4 < 0.01)
    {
        energy_data.energy_r4 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r4);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}


static void lcd_page_LIST1_positive_REACTIVE_PRE_5ST_energy(void) // 正向总功显示 3.8.0.105
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE5_FOR_REACTIVE_ENERGY, &energy_data);

    if(energy_data.total_energy < 0.01)
    {
        energy_data.total_energy = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.total_energy);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");	
}

static void lcd_page_LIST1_T1_positive_REACTIVE_PRE_5ST_energy(void) // T1 3.8.1.105
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE5_FOR_REACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r1 < 0.01)
    {
        energy_data.energy_r1 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r1);

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");
}

static void lcd_page_LIST1_T2_positive_REACTIVE_PRE_5ST_energy(void) // T2 3.8.2.105
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE5_FOR_REACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r2 < 0.01)
    {
        energy_data.energy_r2 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r2);

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");
}


static void lcd_page_LIST1_T3_positive_REACTIVE_PRE_5ST_energy(void) // T3 3.8.3.105
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE5_FOR_REACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r3 < 0.01)
    {
        energy_data.energy_r3 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r3);

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");
}


static void lcd_page_LIST1_T4_positive_REACTIVE_PRE_5ST_energy(void) // T3 3.8.4.105
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE5_FOR_REACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r4 < 0.01)
    {
        energy_data.energy_r4 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r4);

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");
}


static void lcd_page_LIST1_opositive_REACTIVE_PRE_5ST_energy(void) // 正向总功显示 4.8.0.105
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE5_REVE_REACTIVE_ENERGY, &energy_data);

    if(energy_data.total_energy < 0.01)
    {
        energy_data.total_energy = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.total_energy);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");
}

static void lcd_page_LIST1_T1_opositive_REACTIVE_PRE_5ST_energy(void) // T1 4.8.1.105
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;
    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE5_REVE_REACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r1 < 0.01)
    {
        energy_data.energy_r1 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r1);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");
}

static void lcd_page_LIST1_T2_opositive_REACTIVE_PRE_5ST_energy(void) // T2 4.8.2.105
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE5_REVE_REACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r2 < 0.01)
    {
        energy_data.energy_r2 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r2);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");
}


static void lcd_page_LIST1_T3_opositive_REACTIVE_PRE_5ST_energy(void) // T3 4.8.3.105
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE5_REVE_REACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r3 < 0.01)
    {
        energy_data.energy_r3 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r3);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");
}

static void lcd_page_LIST1_T4_opositive_REACTIVE_PRE_5ST_energy(void) // T3 4.8.4.105
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE5_REVE_REACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r4 < 0.01)
    {
        energy_data.energy_r4 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r4);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");
}


//第六阶段
static void lcd_page_LIST1_positive_ACTIVE_PRE_6ST_energy(void) // 正向总功显示 1.8.0.106
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE6_FOR_ACTIVE_ENERGY, &energy_data);

    if(energy_data.total_energy < 0.01)
    {
        energy_data.total_energy = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.total_energy);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("kwh");
	Down_Character_Reload_uint("kwh");
}

static void lcd_page_LIST1_T1_positive_ACTIVE_PRE_6ST_energy(void) // T1 1.8.1.106
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE6_FOR_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r1 < 0.01)
    {
        energy_data.energy_r1 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r1);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("kwh");
	Down_Character_Reload_uint("kwh");
}

static void lcd_page_LIST1_T2_positive_ACTIVE_PRE_6ST_energy(void) // T2 1.8.2.106
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE6_FOR_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r2 < 0.01)
    {
        energy_data.energy_r2 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r2);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}


static void lcd_page_LIST1_T3_positive_ACTIVE_PRE_6ST_energy(void) // T3 1.8.3.106
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE6_FOR_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r3 < 0.01)
    {
        energy_data.energy_r3 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r3);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}

static void lcd_page_LIST1_T4_positive_ACTIVE_PRE_6ST_energy(void) // T3 1.8.4.106
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE6_FOR_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r4 < 0.01)
    {
        energy_data.energy_r4 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r4);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}


static void lcd_page_LIST1_opositive_ACTIVE_PRE_6ST_energy(void) // 反向有功总功显示 2.8.0.106
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;
    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE6_REVE_ACTIVE_ENERGY, &energy_data);

    if(energy_data.total_energy < 0.01)
    {
        energy_data.total_energy = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.total_energy);

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}

static void lcd_page_LIST1_T1_opositive_ACTIVE_PRE_6ST_energy(void) // T1 2.8.1.106
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE6_REVE_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r1 < 0.01)
    {
        energy_data.energy_r1 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r1);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}

static void lcd_page_LIST1_T2_opositive_ACTIVE_PRE_6ST_energy(void) // T2 2.8.2.106
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE6_REVE_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r2 < 0.01)
    {
        energy_data.energy_r2 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r2);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}


static void lcd_page_LIST1_T3_opositive_ACTIVE_PRE_6ST_energy(void) // T3 2.8.3.106
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE6_REVE_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r3 < 0.01)
    {
        energy_data.energy_r3 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r3);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}


static void lcd_page_LIST1_T4_opositive_ACTIVE_PRE_6ST_energy(void) // T3 2.8.4.106
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE6_REVE_ACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r4 < 0.01)
    {
        energy_data.energy_r4 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r4);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kwh");
}


static void lcd_page_LIST1_positive_REACTIVE_PRE_6ST_energy(void) // 正向总功显示 3.8.0.106
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE6_FOR_REACTIVE_ENERGY, &energy_data);

    if(energy_data.total_energy < 0.01)
    {
        energy_data.total_energy = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.total_energy);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");
}

static void lcd_page_LIST1_T1_positive_REACTIVE_PRE_6ST_energy(void) // T1 3.8.1.106
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE6_FOR_REACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r1 < 0.01)
    {
        energy_data.energy_r1 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r1);

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");
}

static void lcd_page_LIST1_T2_positive_REACTIVE_PRE_6ST_energy(void) // T2 3.8.2.106
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE6_FOR_REACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r2 < 0.01)
    {
        energy_data.energy_r2 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r2);

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");
}


static void lcd_page_LIST1_T3_positive_REACTIVE_PRE_6ST_energy(void) // T3 3.8.3.106
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE6_FOR_REACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r3 < 0.01)
    {
        energy_data.energy_r3 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r3);

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");
}


static void lcd_page_LIST1_T4_positive_REACTIVE_PRE_6ST_energy(void) // T3 3.8.4.106
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE6_FOR_REACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r4 < 0.01)
    {
        energy_data.energy_r4 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r4);

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");
}

static void lcd_page_LIST1_opositive_REACTIVE_PRE_6ST_energy(void) // 正向总功显示 4.8.0.106
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE6_REVE_REACTIVE_ENERGY, &energy_data);

    if(energy_data.total_energy < 0.01)
    {
        energy_data.total_energy = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.total_energy);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");
}

static void lcd_page_LIST1_T1_opositive_REACTIVE_PRE_6ST_energy(void) // T1 4.8.1.106
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;
    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE6_REVE_REACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r1 < 0.01)
    {
        energy_data.energy_r1 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r1);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");
}

static void lcd_page_LIST1_T2_opositive_REACTIVE_PRE_6ST_energy(void) // T2 4.8.2.106
{
    clock_icon_flag = 0;
    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE6_REVE_REACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r2 < 0.01)
    {
        energy_data.energy_r2 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r2);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");
}


static void lcd_page_LIST1_T3_opositive_REACTIVE_PRE_6ST_energy(void) // T3 4.8.3.106
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE6_REVE_REACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r3 < 0.01)
    {
        energy_data.energy_r3 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r3);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");
}

static void lcd_page_LIST1_T4_opositive_REACTIVE_PRE_6ST_energy(void) // T3 4.8.4.106
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    energy_total_4rate_data_t  energy_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE6_REVE_REACTIVE_ENERGY, &energy_data);

    if(energy_data.energy_r4 < 0.01)
    {
        energy_data.energy_r4 = 0;
    }

    sprintf(lcd_displaybuf, "%.1f", energy_data.energy_r4);
    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVArh");
	Down_Character_Reload_uint("KVArh");
}



/****************************** his max demand ********************************/
//最大需量 正向 第一阶段
static void lcd_page_positive_active_MD_PRE_1ST_DATA(void) // 最大需量日期 //1.6.0.101
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_FOR_ACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }


    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("KW");
}
static void lcd_page_positive_active_MD_PRE_1ST_DATE(void) // 最大需量时间 //1.6.0.101
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_FOR_ACT_POWER, &maximum_demand_power_data);

    if(maximum_demand_power_data.total_power.year < 37)
    {
        sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(0), ByteBCD2HEX(0), ByteBCD2HEX(0), ByteBCD2HEX(0));
    }
    else
    {
        sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power.year),
                ByteBCD2HEX(maximum_demand_power_data.total_power.month),
                ByteBCD2HEX(maximum_demand_power_data.total_power.day));
    }

    //Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_positive_active_MD_PRE_1ST_TIME(void) // 最大需量时间 //1.6.0.101
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_FOR_ACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power.hour),
            ByteBCD2HEX(maximum_demand_power_data.total_power.minute),
            ByteBCD2HEX(maximum_demand_power_data.total_power.second));

//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}

static void lcd_page_LIST2_T1_positive_active_MD_PRE_1ST_DATA(void) // B1最大需量功率 //1.6.1
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_FOR_ACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power_r1.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kw");

}

static void lcd_page_LIST2_T1_positive_active_MD_PRE_1ST_DATE(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_FOR_ACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r1.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}

static void lcd_page_LIST2_T1_positive_active_MD_PRE_1ST_TIME(void) // B1最大需量时间
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_FOR_ACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power_r1.hour),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.minute),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.second));

//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T2_positive_active_MD_PRE_1ST_DATA(void) // B1最大需量功率 //1.6.2
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_FOR_ACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power_r2.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kw");

}



static void lcd_page_LIST2_T2_positive_active_MD_PRE_1ST_DATE(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_FOR_ACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r2.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}

static void lcd_page_LIST2_T2_positive_active_MD_PRE_1ST_TIME(void) // B1最大需量时间
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_FOR_ACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power_r2.hour),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.minute),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.second));

//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T3_positive_active_MD_PRE_1ST_DATA(void) // B1最大需量功率 //1.6.3
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_FOR_ACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power_r3.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kw");

}


static void lcd_page_LIST2_T3_positive_active_MD_PRE_1ST_DATE(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_FOR_ACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r3.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T3_positive_active_MD_PRE_1ST_TIME(void) // B1最大需量时间
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_FOR_ACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power_r3.hour),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.minute),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.second));

//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}

static void lcd_page_LIST2_T4_positive_active_MD_PRE_1ST_DATA(void) // B1最大需量功率 //1.6.4
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_FOR_ACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power_r4.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kw");

}

static void lcd_page_LIST2_T4_positive_active_MD_PRE_1ST_DATE(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_FOR_ACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r4.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r4.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r4.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T4_positive_active_MD_PRE_1ST_TIME(void) // B1最大需量时间
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_FOR_ACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power_r4.hour),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r4.minute),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r4.second));

//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}

//最大需量 反向有功
static void lcd_page_opositive_active_MD_PRE_1ST_DATA(void) // 最大需量  //2.6.0.101
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_REVE_ACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kw");
}


static void lcd_page_opositive_active_MD_PRE_1ST_DATE(void) // 最大需量日期 //2.6.0.101
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_REVE_ACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power.day));


    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}

static void lcd_page_opositive_active_MD_PRE_1ST_TIME(void) // 最大需量日期 //2.6.0.101
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_REVE_ACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power.hour),
            ByteBCD2HEX(maximum_demand_power_data.total_power.minute),
            ByteBCD2HEX(maximum_demand_power_data.total_power.second));


//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}

static void lcd_page_LIST2_T1_opositive_active_MD_PRE_1ST_DATA(void) // B1最大需量功率 //2.6.1.101
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_REVE_ACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power_r1.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kw");

}


static void lcd_page_LIST2_T1_opositive_active_MD_PRE_1ST_DATE(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_REVE_ACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r1.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T1_opositive_active_MD_PRE_1ST_TIME(void) // B1最大需量时间
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_REVE_ACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power_r1.hour),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.minute),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.second));

//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}

static void lcd_page_LIST2_T2_opositive_active_MD_PRE_1ST_DATA(void) // B1最大需量功率 //2.6.2
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_REVE_ACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power_r2.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kw");

}


static void lcd_page_LIST2_T2_opositive_active_MD_PRE_1ST_DATE(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_REVE_ACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r2.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T2_opositive_active_MD_PRE_1ST_TIME(void) // B1最大需量时间
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_REVE_ACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power_r2.hour),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.minute),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.second));

//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}

static void lcd_page_LIST2_T3_opositive_active_MD_PRE_1ST_DATA(void) // B1最大需量功率 //2.6.3
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_REVE_ACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power_r3.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kw");

}


static void lcd_page_LIST2_T3_opositive_active_MD_PRE_1ST_DATE(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_REVE_ACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r3.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T3_opositive_active_MD_PRE_1ST_TIME(void) // B1最大需量时间
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_REVE_ACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power_r3.hour),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.minute),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.second));

//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T4_opositive_active_MD_PRE_1ST_DATA(void) // B1最大需量功率 //2.6.4
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_REVE_ACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power_r4.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kw");
}


static void lcd_page_LIST2_T4_opositive_active_MD_PRE_1ST_DATE(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_REVE_ACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r4.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r4.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r4.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}

static void lcd_page_LIST2_T4_opositive_active_MD_PRE_1ST_TIME(void) // B1最大需量时间
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_REVE_ACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power_r4.hour),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r4.minute),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r4.second));

//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}

//最大需量 正向无功
static void lcd_page_positive_reactive_MD_PRE_1ST_DATA(void) // 最大需量  //3.6.0.101
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_FOR_REACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVAr");
	Down_Character_Reload_uint("KVAr");
}


static void lcd_page_positive_reactive_MD_PRE_1ST_DATE(void) // 最大需量日期 //3.6.0.101
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_FOR_REACT_POWER, &maximum_demand_power_data);

    if(maximum_demand_power_data.total_power.year < 37)
    {
        sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(0), ByteBCD2HEX(0), ByteBCD2HEX(0), ByteBCD2HEX(0));
    }
    else
    {
        sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power.year),
                ByteBCD2HEX(maximum_demand_power_data.total_power.month),
                ByteBCD2HEX(maximum_demand_power_data.total_power.day));
    }

    //Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}

static void lcd_page_positive_reactive_MD_PRE_1ST_TIME(void) // 最大需量日期 //3.6.0.101
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_FOR_REACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power.hour),
            ByteBCD2HEX(maximum_demand_power_data.total_power.minute),
            ByteBCD2HEX(maximum_demand_power_data.total_power.second));


//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}



static void lcd_page_LIST2_T1_positive_reactive_MD_PRE_1ST_DATA(void) // B1最大需量功率 //3.6.1.101
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_FOR_REACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power_r1.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVAr");
	Down_Character_Reload_uint("KVAr");

}


static void lcd_page_LIST2_T1_positive_reactive_MD_PRE_1ST_DATE(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_FOR_REACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r1.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}

static void lcd_page_LIST2_T1_positive_reactive_MD_PRE_1ST_TIME(void) // B1最大需量时间
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_FOR_REACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power_r1.hour),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.minute),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.second));

//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T2_positive_reactive_MD_PRE_1ST_DATA(void) // B1最大需量功率 //3.6.2
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_FOR_REACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power_r2.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVAr");
	Down_Character_Reload_uint("KVAr");

}


static void lcd_page_LIST2_T2_positive_reactive_MD_PRE_1ST_DATE(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_FOR_REACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r2.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}

static void lcd_page_LIST2_T2_positive_reactive_MD_PRE_1ST_TIME(void) // B1最大需量时间
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_FOR_REACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power_r2.hour),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.minute),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.second));

//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T3_positive_reactive_MD_PRE_1ST_DATA(void) // B1最大需量功率 //3.6.3
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_FOR_REACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power_r3.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVAr");
	Down_Character_Reload_uint("KVAr");
}


static void lcd_page_LIST2_T3_positive_reactive_MD_PRE_1ST_DATE(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_FOR_REACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r3.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T3_positive_reactive_MD_PRE_1ST_TIME(void) // B1最大需量时间
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_FOR_REACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power_r3.hour),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.minute),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.second));

//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T4_positive_reactive_MD_PRE_1ST_DATA(void) // B1最大需量功率 //3.6.4
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_FOR_REACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power_r4.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVAr");
	Down_Character_Reload_uint("KVAr");
}


static void lcd_page_LIST2_T4_positive_reactive_MD_PRE_1ST_DATE(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_FOR_REACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r3.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T4_positive_reactive_MD_PRE_1ST_TIME(void) // B1最大需量时间
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_FOR_REACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power_r3.hour),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.minute),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.second));

//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}





//最大需量 反向无功
static void lcd_page_opositive_reactive_MD_PRE_1ST_DATA(void) // 最大需量  //4.6.0.101
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_REVE_REACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVAr");
	Down_Character_Reload_uint("KVAr");
}


static void lcd_page_opositive_reactive_MD_PRE_1ST_DATE(void) // 最大需量日期 //4.6.0.101
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_REVE_REACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power.day));


    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_opositive_reactive_MD_PRE_1ST_TIME(void) // 最大需量日期 //4.6.0.101
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_REVE_REACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power.hour),
            ByteBCD2HEX(maximum_demand_power_data.total_power.minute),
            ByteBCD2HEX(maximum_demand_power_data.total_power.second));


//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T1_opositive_reactive_MD_PRE_1ST_DATA(void) // B1最大需量功率 //4.6.1.101
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_REVE_REACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power_r1.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVAr");
	Down_Character_Reload_uint("KVAr");

}


static void lcd_page_LIST2_T1_opositive_reactive_MD_PRE_1ST_DATE(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_REVE_REACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r1.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T1_opositive_reactive_MD_PRE_1ST_TIME(void) // B1最大需量时间
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_REVE_REACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power_r1.hour),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.minute),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.second));

//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}

static void lcd_page_LIST2_T2_opositive_reactive_MD_PRE_1ST_DATA(void) // B1最大需量功率 //4.6.2
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_REVE_REACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power_r2.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVAr");
	Down_Character_Reload_uint("KVAr");

}


static void lcd_page_LIST2_T2_opositive_reactive_MD_PRE_1ST_DATE(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_REVE_REACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r2.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}

static void lcd_page_LIST2_T2_opositive_reactive_MD_PRE_1ST_TIME(void) // B1最大需量时间
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_REVE_REACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power_r2.hour),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.minute),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.second));

//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T3_opositive_reactive_MD_PRE_1ST_DATA(void) // B1最大需量功率 //4.6.3
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_REVE_REACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power_r3.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVAr");
	Down_Character_Reload_uint("KVAr");

}


static void lcd_page_LIST2_T3_opositive_reactive_MD_PRE_1ST_DATE(void) // B1最大需量时间
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_REVE_REACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r3.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T3_opositive_reactive_MD_PRE_1ST_TIME(void) // B1最大需量时间
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_REVE_REACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power_r3.hour),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.minute),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.second));

//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}



static void lcd_page_LIST2_T4_opositive_reactive_MD_PRE_1ST_DATA(void) // B1最大需量功率 //4.6.4
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_REVE_REACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power_r4.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVAr");
	Down_Character_Reload_uint("KVAr");
}


static void lcd_page_LIST2_T4_opositive_reactive_MD_PRE_1ST_DATE(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_REVE_REACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r3.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}

static void lcd_page_LIST2_T4_opositive_reactive_MD_PRE_1ST_TIME(void) // B1最大需量时间
{
    clock_icon_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE1_MAX_REVE_REACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d:%02d:%02d", ByteBCD2HEX(maximum_demand_power_data.total_power_r3.hour),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.minute),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.second));

//    Down_Character_TIME_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}




//最大需量 正向 第二阶段

static void lcd_page_positive_active_MD_PRE_2ST_DATA(void) // 最大需量日期 //1.6.0.102
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_FOR_ACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }


    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kw");
}
static void lcd_page_positive_active_MD_PRE_2ST_TIME(void) // 最大需量时间 //1.6.0.102
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_FOR_ACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T1_positive_active_MD_PRE_2ST_DATA(void) // B1最大需量功率 //1.6.1
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_FOR_ACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power_r1.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kw");

}

static void lcd_page_LIST2_T1_positive_active_MD_PRE_2ST_TIME(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_FOR_ACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r1.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T2_positive_active_MD_PRE_2ST_DATA(void) // B1最大需量功率 //1.6.2
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_FOR_ACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power_r2.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kw");

}



static void lcd_page_LIST2_T2_positive_active_MD_PRE_2ST_TIME(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_FOR_ACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r2.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T3_positive_active_MD_PRE_2ST_DATA(void) // B1最大需量功率 //1.6.3
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_FOR_ACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power_r3.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kw");

}


static void lcd_page_LIST2_T3_positive_active_MD_PRE_2ST_TIME(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_FOR_ACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r3.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T4_positive_active_MD_PRE_2ST_DATA(void) // B1最大需量功率 //1.6.4
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_FOR_ACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power_r4.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kw");

}

static void lcd_page_LIST2_T4_positive_active_MD_PRE_2ST_TIME(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_FOR_ACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r4.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r4.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r4.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


//最大需量 反向有功
static void lcd_page_opositive_active_MD_PRE_2ST_DATA(void) // 最大需量  //2.6.0.102
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_REVE_ACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kw");
}


static void lcd_page_opositive_active_MD_PRE_2ST_TIME(void) // 最大需量日期 //2.6.0.102
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_REVE_ACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power.day));


    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}



static void lcd_page_LIST2_T1_opositive_active_MD_PRE_2ST_DATA(void) // B1最大需量功率 //2.6.1.102
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_REVE_ACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power_r1.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kw");

}


static void lcd_page_LIST2_T1_opositive_active_MD_PRE_2ST_TIME(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_REVE_ACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r1.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T2_opositive_active_MD_PRE_2ST_DATA(void) // B1最大需量功率 //2.6.2
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_REVE_ACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power_r2.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kw");

}


static void lcd_page_LIST2_T2_opositive_active_MD_PRE_2ST_TIME(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_REVE_ACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r2.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T3_opositive_active_MD_PRE_2ST_DATA(void) // B1最大需量功率 //2.6.3
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_REVE_ACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power_r3.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kw");

}


static void lcd_page_LIST2_T3_opositive_active_MD_PRE_2ST_TIME(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_REVE_ACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r3.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T4_opositive_active_MD_PRE_2ST_DATA(void) // B1最大需量功率 //2.6.4
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_REVE_ACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power_r4.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint("kw");
}


static void lcd_page_LIST2_T4_opositive_active_MD_PRE_2ST_TIME(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_REVE_ACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r4.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r4.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r4.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}



//最大需量 正向无功
static void lcd_page_positive_reactive_MD_PRE_2ST_DATA(void) // 最大需量  //3.6.0.102
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_FOR_REACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVAr");
	Down_Character_Reload_uint("KVAr");
}


static void lcd_page_positive_reactive_MD_PRE_2ST_TIME(void) // 最大需量日期 //3.6.0.102
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_FOR_REACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power.day));


    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}



static void lcd_page_LIST2_T1_positive_reactive_MD_PRE_2ST_DATA(void) // B1最大需量功率 //3.6.1.102
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_FOR_REACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power_r1.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVAr");
	Down_Character_Reload_uint("KVAr");

}


static void lcd_page_LIST2_T1_positive_reactive_MD_PRE_2ST_TIME(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_FOR_REACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r1.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T2_positive_reactive_MD_PRE_2ST_DATA(void) // B1最大需量功率 //3.6.2
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_FOR_REACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power_r2.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVAr");
	Down_Character_Reload_uint("KVAr");
}


static void lcd_page_LIST2_T2_positive_reactive_MD_PRE_2ST_TIME(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_FOR_REACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r2.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T3_positive_reactive_MD_PRE_2ST_DATA(void) // B1最大需量功率 //3.6.3
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_FOR_REACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power_r3.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVAr");
	Down_Character_Reload_uint("KVAr");
}


static void lcd_page_LIST2_T3_positive_reactive_MD_PRE_2ST_TIME(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_FOR_REACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r3.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T4_positive_reactive_MD_PRE_2ST_DATA(void) // B1最大需量功率 //3.6.4
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_FOR_REACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power_r4.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVAr");
	Down_Character_Reload_uint("KVAr");
}


static void lcd_page_LIST2_T4_positive_reactive_MD_PRE_2ST_TIME(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_FOR_REACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r3.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}





//最大需量 反向无功
static void lcd_page_opositive_reactive_MD_PRE_2ST_DATA(void) // 最大需量  //4.6.0.102
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_REVE_REACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVAr");
	Down_Character_Reload_uint("KVAr");
}


static void lcd_page_opositive_reactive_MD_PRE_2ST_TIME(void) // 最大需量日期 //4.6.0.102
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_REVE_REACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power.day));


    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}



static void lcd_page_LIST2_T1_opositive_reactive_MD_PRE_2ST_DATA(void) // B1最大需量功率 //4.6.1.101
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_REVE_REACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power_r1.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVAr");
	Down_Character_Reload_uint("KVAr");
}


static void lcd_page_LIST2_T1_opositive_reactive_MD_PRE_2ST_TIME(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_REVE_REACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r1.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r1.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T2_opositive_reactive_MD_PRE_2ST_DATA(void) // B1最大需量功率 //4.6.2
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_REVE_REACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power_r2.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVAr");
	Down_Character_Reload_uint("KVAr");
}


static void lcd_page_LIST2_T2_opositive_reactive_MD_PRE_2ST_TIME(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_REVE_REACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r2.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r2.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T3_opositive_reactive_MD_PRE_2ST_DATA(void) // B1最大需量功率 //4.6.3
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_REVE_REACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power_r3.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVAr");
	Down_Character_Reload_uint("KVAr");
}


static void lcd_page_LIST2_T3_opositive_reactive_MD_PRE_2ST_TIME(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_REVE_REACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r3.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}


static void lcd_page_LIST2_T4_opositive_reactive_MD_PRE_2ST_DATA(void) // B1最大需量功率 //4.6.4
{
    clock_icon_flag = 0;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  his_md_power_data = {0};	// 读取结构体
    float max_demand_data = 0.0; // 要处理的功率数据
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_REVE_REACT_POWER, &his_md_power_data);
    max_demand_data = his_md_power_data.total_power_r4.MD;

    if (max_demand_data < 99999999)
    {
        sprintf(lcd_displaybuf, "%.2f", max_demand_data / 1000);
    }
    else
    {
        sprintf(lcd_displaybuf, "0.00");
    }

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
//    Down_kvArh_Reload_uint("KVAr");
	Down_Character_Reload_uint("KVAr");
}


static void lcd_page_LIST2_T4_opositive_reactive_MD_PRE_2ST_TIME(void) // B1最大需量时间
{
    clock_icon_data_flag = 1;

    power_factor_icon_flag = 0;

    /*************** 读取eeprom 的需量数据 *****************/
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE2_MAX_REVE_REACT_POWER, &maximum_demand_power_data);
    sprintf(lcd_displaybuf, "%02d%02d.%02d.%02d", ByteBCD2HEX(YEAR), ByteBCD2HEX(maximum_demand_power_data.total_power_r3.year),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.month),
            ByteBCD2HEX(maximum_demand_power_data.total_power_r3.day));

    //Down_Character_Reload_up(lcd_displaybuf);
    //Down_Character_Reload_down(NEW_LCD_PAGE_COLLECTIONS[Menu_Index].coding);
    Down_Character_Reload_uint(" ");
}

uint8_t scroll_init_flag = 0;
//屏幕自动滚屏初始化
bool menu_scroll_default_init(void)
{
	// 第一组
	if (scroll_init_flag == 0)
	{
		memset(&MainData.scroll_display_configure.scroll_display_configure_data, 0, sizeof(MainData.scroll_display_configure.scroll_display_configure_data));
		uint8_t menu_scroll_init[Menu_max_data_size] =
		{
			0x30, 0x30, 0x30, 0xB1, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x30, 0x30, 0x39, 0x30, 0xB2, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0xB1, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x30, 0x30, 0x39, 0x30, 0xB1, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x30, 0x36, 0x30, 0x30, 0xB1, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x30, 0x36, 0x30, 0x30, 0xB2, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x44, 0x30, 0xB7, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xC6, 0x30, 0xB8, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xC6, 0x30, 0xB8, 0x30, 0xB1, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xC6, 0x30, 0xB8, 0x30, 0xB2, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xC6, 0x30, 0xB8, 0x30, 0x33, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x33, 0x30, 0xB8, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, '\0'
		};
		memcpy(MainData.scroll_display_configure.scroll_display_configure_data, &menu_scroll_init[0], Menu_max_data_size);
		scroll_init_flag ++;
		return false;
	}
	// 第二组
	else if (scroll_init_flag == 1)
	{
		memset(&MainData.scroll_display_configure.scroll_display_configure_data1, 0, sizeof(MainData.scroll_display_configure.scroll_display_configure_data1));
		uint8_t menu_scroll_init1[Menu_max_data_size] =
		{
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x35, 0x30, 0xB8, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x35, 0x30, 0xB8, 0x30, 0xB1, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x35, 0x30, 0xB8, 0x30, 0xB2, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x35, 0x30, 0xB8, 0x30, 0x33, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x36, 0x30, 0xB8, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x36, 0x30, 0xB8, 0x30, 0xB1, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x36, 0x30, 0xB8, 0x30, 0xB2, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x36, 0x30, 0xB8, 0x30, 0x33, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB4, 0x30, 0xB8, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB7, 0x30, 0xB8, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, '\0'
		};
		memcpy(MainData.scroll_display_configure.scroll_display_configure_data1, &menu_scroll_init1[0], Menu_max_data_size);
		scroll_init_flag ++;
		return false;
	}
	// 第三组
	else if (scroll_init_flag == 2)
	{
		memset(&MainData.scroll_display_configure.scroll_display_configure_data2, 0, sizeof(MainData.scroll_display_configure.scroll_display_configure_data2));
		uint8_t menu_scroll_init2[Menu_max_data_size] =
		{
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB7, 0x30, 0xB8, 0x30, 0xB1, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB7, 0x30, 0xB8, 0x30, 0xB2, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, //21
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB7, 0x30, 0xB8, 0x30, 0x33, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, //43
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB8, 0x30, 0xB8, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, //65
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB8, 0x30, 0xB8, 0x30, 0xB1, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, //87
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB8, 0x30, 0xB8, 0x30, 0xB2, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, //109
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB8, 0x30, 0xB8, 0x30, 0x33, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, //131
			0x30, 0x30, 0x30, 0xB4, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB1, 0x30, 0x36, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, //153
			0x30, 0x30, 0x30, 0xB4, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB1, 0x30, 0x36, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0x35, 0x30, 0x30, 0x30, 0x30, //175
			0x30, 0x30, 0x30, 0xB4, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x33, 0x30, 0x36, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, '\0'
		};
		memcpy(MainData.scroll_display_configure.scroll_display_configure_data2, &menu_scroll_init2[0], Menu_max_data_size);
		scroll_init_flag ++;
		return false;
	}
	// 第四组
	else if (scroll_init_flag == 3)
	{
		memset(&MainData.scroll_display_configure.scroll_display_configure_data3, 0, sizeof(MainData.scroll_display_configure.scroll_display_configure_data3));
		uint8_t menu_scroll_init3[23] = {0x30, 0x30, 0x30, 0xB4, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x33, 0x30, 0x36, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0x35, 0x30, 0x30, 0x30, 0x30, '\0'};
		memcpy(MainData.scroll_display_configure.scroll_display_configure_data3, &menu_scroll_init3[0], 23);
	}
	
    if(MainData.scroll_display_configure.scroll_display_configure_data2[0] == 0x30 &&
       MainData.scroll_display_configure.scroll_display_configure_data2[219] == 0x30 &&
       MainData.scroll_display_configure.scroll_display_configure_data[0] == 0x30 &&
       MainData.scroll_display_configure.scroll_display_configure_data[219] == 0x30 &&
       MainData.scroll_display_configure.scroll_display_configure_data1[0] == 0x30 &&
       MainData.scroll_display_configure.scroll_display_configure_data1[219] == 0x30 &&
       MainData.scroll_display_configure.scroll_display_configure_data3[0] == 0x30 &&
       MainData.scroll_display_configure.scroll_display_configure_data3[21] == 0x30)
    {
		DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_scroll_display_configure);
		DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_scroll_display_configure);
        return true;
    }
    else
    {
		scroll_init_flag = 0;
        return false;
    }
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
//    //第一组10个  0x63010C62:0x63020C62:
//    memset(&MainData.scroll_display_configure.scroll_display_configure_data, 0, sizeof(MainData.scroll_display_configure.scroll_display_configure_data));
//    uint8_t menu_scroll_init[Menu_max_data_size] =
//    {
//        0x30, 0x30, 0x30, 0xB1, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x30, 0x30, 0x39, 0x30, 0xB2, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0xB1, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x30, 0x30, 0x39, 0x30, 0xB1, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x30, 0x36, 0x30, 0x30, 0xB1, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x30, 0x36, 0x30, 0x30, 0xB2, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x44, 0x30, 0xB7, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xC6, 0x30, 0xB8, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xC6, 0x30, 0xB8, 0x30, 0xB1, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xC6, 0x30, 0xB8, 0x30, 0xB2, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xC6, 0x30, 0xB8, 0x30, 0x33, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x33, 0x30, 0xB8, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, '\0'
//    };
//    memcpy(MainData.scroll_display_configure.scroll_display_configure_data, &menu_scroll_init[0], Menu_max_data_size);
//    free(menu_scroll_init);//释放
//	Delay_ms(10);
//    //第一组10个
//    memset(&MainData.scroll_display_configure.scroll_display_configure_data1, 0, sizeof(MainData.scroll_display_configure.scroll_display_configure_data1));
//    uint8_t menu_scroll_init1[Menu_max_data_size] =
//    {
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x35, 0x30, 0xB8, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x35, 0x30, 0xB8, 0x30, 0xB1, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x35, 0x30, 0xB8, 0x30, 0xB2, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x35, 0x30, 0xB8, 0x30, 0x33, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x36, 0x30, 0xB8, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x36, 0x30, 0xB8, 0x30, 0xB1, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x36, 0x30, 0xB8, 0x30, 0xB2, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x36, 0x30, 0xB8, 0x30, 0x33, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB4, 0x30, 0xB8, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB7, 0x30, 0xB8, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, '\0'
//    };
//    memcpy(MainData.scroll_display_configure.scroll_display_configure_data1, &menu_scroll_init1[0], Menu_max_data_size);
//    free(menu_scroll_init1);//释放
//	Delay_ms(10);
//    //第三组10个
//    memset(&MainData.scroll_display_configure.scroll_display_configure_data2, 0, sizeof(MainData.scroll_display_configure.scroll_display_configure_data2));
//    uint8_t menu_scroll_init2[Menu_max_data_size] =
//    {
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB7, 0x30, 0xB8, 0x30, 0xB1, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB7, 0x30, 0xB8, 0x30, 0xB2, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, //21
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB7, 0x30, 0xB8, 0x30, 0x33, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, //43
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB8, 0x30, 0xB8, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, //65
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB8, 0x30, 0xB8, 0x30, 0xB1, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, //87
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB8, 0x30, 0xB8, 0x30, 0xB2, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, //109
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB8, 0x30, 0xB8, 0x30, 0x33, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, //131
//        0x30, 0x30, 0x30, 0xB4, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB1, 0x30, 0x36, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, //153
//        0x30, 0x30, 0x30, 0xB4, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB1, 0x30, 0x36, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0x35, 0x30, 0x30, 0x30, 0x30, //175
//        0x30, 0x30, 0x30, 0xB4, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x33, 0x30, 0x36, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, '\0'
//    };
//    memcpy(MainData.scroll_display_configure.scroll_display_configure_data2, &menu_scroll_init2[0], Menu_max_data_size);


//    free(menu_scroll_init2);//释放
//	Delay_ms(10);
//    //第四组1个
//    memset(&MainData.scroll_display_configure.scroll_display_configure_data3, 0, sizeof(MainData.scroll_display_configure.scroll_display_configure_data3));
//    uint8_t menu_scroll_init3[23] = {0x30, 0x30, 0x30, 0xB4, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x33, 0x30, 0x36, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0x35, 0x30, 0x30, 0x30, 0x30, '\0'};
//    memcpy(MainData.scroll_display_configure.scroll_display_configure_data3, &menu_scroll_init3[0], 23);

//    free(menu_scroll_init3);//释放
//	Delay_ms(10);		
////		//第三组16个
////		memset(&MainData.scroll_display_configure.scroll_display_configure_data3,0,sizeof(MainData.scroll_display_configure.scroll_display_configure_data3));
////		uint8_t menu_scroll_init3[Menu_max_data_size+1] = {0x30,'\0'};
////		memcpy(MainData.scroll_display_configure.scroll_display_configure_data3,&menu_scroll_init3[0],Menu_max_data_size);
////		DataLayer_operation(MAINDATA_WRITE,DATALAYER_OPERATION_scroll_display_configure3);
////		DataLayer_operation(MAINDATA_READ,DATALAYER_OPERATION_scroll_display_configure3);
////		free(menu_scroll_init3);//释放
//    DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_scroll_display_configure);
//    DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_scroll_display_configure);

//    if(MainData.scroll_display_configure.scroll_display_configure_data2[0] == 0x30
//            && MainData.scroll_display_configure.scroll_display_configure_data2[219] == 0x30
//            && MainData.scroll_display_configure.scroll_display_configure_data[0] == 0x30
//            && MainData.scroll_display_configure.scroll_display_configure_data[219] == 0x30
//            && MainData.scroll_display_configure.scroll_display_configure_data1[0] == 0x30
//            && MainData.scroll_display_configure.scroll_display_configure_data1[219] == 0x30
//            && MainData.scroll_display_configure.scroll_display_configure_data3[0] == 0x30
//            && MainData.scroll_display_configure.scroll_display_configure_data3[21] == 0x30)
//    {
//        return true;
//    }
//    else
//    {
//        return false;
//    }
}

uint8_t display_init_flag = 0;
//屏幕菜单初始化
bool menu_display_default_init(void)
{
	// 第一组
	if (display_init_flag == 0)
	{
		memset(&MainData.manual_display_configure.manual_display_configure_data, 0, sizeof(MainData.manual_display_configure.manual_display_configure_data));
		uint8_t menu_display_init[Menu_max_data_size] =
		{
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xC6, 0x30, 0xB8, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xC6, 0x30, 0xB8, 0x30, 0xB1, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xC6, 0x30, 0xB8, 0x30, 0xB2, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xC6, 0x30, 0xB8, 0x30, 0x33, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x35, 0x30, 0xB8, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x35, 0x30, 0xB8, 0x30, 0xB1, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x35, 0x30, 0xB8, 0x30, 0xB2, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x35, 0x30, 0xB8, 0x30, 0x33, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x36, 0x30, 0xB8, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x36, 0x30, 0xB8, 0x30, 0xB1, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, '\0'
		};
		memcpy(MainData.manual_display_configure.manual_display_configure_data, &menu_display_init[0], Menu_max_data_size);
		display_init_flag ++;
		return false;
	}
	// 第二组
	else if (display_init_flag == 1)
	{
		memset(&MainData.manual_display_configure.manual_display_configure_data1, 0, sizeof(MainData.manual_display_configure.manual_display_configure_data1));
		uint8_t menu_display_init1[Menu_max_data_size] =
		{
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x36, 0x30, 0xB8, 0x30, 0xB2, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x36, 0x30, 0xB8, 0x30, 0x33, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB7, 0x30, 0xB8, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB7, 0x30, 0xB8, 0x30, 0xB1, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB7, 0x30, 0xB8, 0x30, 0xB2, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB7, 0x30, 0xB8, 0x30, 0x33, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB8, 0x30, 0xB8, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB8, 0x30, 0xB8, 0x30, 0xB1, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB8, 0x30, 0xB8, 0x30, 0xB2, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB8, 0x30, 0xB8, 0x30, 0x33, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, '\0'
		};
		memcpy(MainData.manual_display_configure.manual_display_configure_data1, &menu_display_init1[0], Menu_max_data_size);
		display_init_flag ++;
		return false;
	}
	// 第三组
	else if (display_init_flag == 2)
	{
		memset(&MainData.manual_display_configure.manual_display_configure_data2, 0, sizeof(MainData.manual_display_configure.manual_display_configure_data2));
		uint8_t menu_display_init2[Menu_max_data_size] =
		{
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xC6, 0x30, 0xB8, 0x30, 0x30, 0x36, 0x35, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x35, 0x30, 0xB8, 0x30, 0x30, 0x36, 0x35, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x36, 0x30, 0xB8, 0x30, 0x30, 0x36, 0x35, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB7, 0x30, 0xB8, 0x30, 0x30, 0x36, 0x35, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB8, 0x30, 0xB8, 0x30, 0x30, 0x36, 0x35, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0xB4, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB1, 0x30, 0x36, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0xB4, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB1, 0x30, 0x36, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0x35, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0xB4, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x33, 0x30, 0x36, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0xB4, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x33, 0x30, 0x36, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0x35, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0xB4, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB1, 0x30, 0x36, 0x30, 0x30, 0x36, 0x35, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, '\0'
		};
		memcpy(MainData.manual_display_configure.manual_display_configure_data2, &menu_display_init2[0], Menu_max_data_size);
		display_init_flag ++;
		return false;
	}
	// 第四组
	else if (display_init_flag == 3)
	{
		memset(&MainData.manual_display_configure.manual_display_configure_data3, 0, sizeof(MainData.manual_display_configure.manual_display_configure_data3));
		uint8_t menu_display_init3[67] =
		{
			0x30, 0x30, 0x30, 0xB4, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB1, 0x30, 0x36, 0x30, 0x30, 0x36, 0x35, 0x30, 0x35, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0xB4, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x33, 0x30, 0x36, 0x30, 0x30, 0x36, 0x35, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
			0x30, 0x30, 0x30, 0xB4, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x33, 0x30, 0x36, 0x30, 0x30, 0x36, 0x35, 0x30, 0x35, 0x30, 0x30, 0x30, 0x30, '\0'
		};
		memcpy(MainData.manual_display_configure.manual_display_configure_data3, &menu_display_init3[0], Menu_max_data_size);
	}
	
	if(MainData.manual_display_configure.manual_display_configure_data3[0] == 0x30 &&
	   MainData.manual_display_configure.manual_display_configure_data3[65] == 0x30 &&
	   MainData.manual_display_configure.manual_display_configure_data[0] == 0x30 &&
	   MainData.manual_display_configure.manual_display_configure_data[219] == 0x30 &&
	   MainData.manual_display_configure.manual_display_configure_data1[0] == 0x30 &&
	   MainData.manual_display_configure.manual_display_configure_data1[219] == 0x30)
	{
		DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_manual_display_configure);
		DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_manual_display_configure);
		return true;
	}
    else 
	{
		display_init_flag = 0;
		return false;
	}
	
	
	
//    //第一组10个
//    memset(&MainData.manual_display_configure.manual_display_configure_data, 0, sizeof(MainData.manual_display_configure.manual_display_configure_data));
//    uint8_t menu_display_init[Menu_max_data_size] =
//    {
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xC6, 0x30, 0xB8, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xC6, 0x30, 0xB8, 0x30, 0xB1, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xC6, 0x30, 0xB8, 0x30, 0xB2, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xC6, 0x30, 0xB8, 0x30, 0x33, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x35, 0x30, 0xB8, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x35, 0x30, 0xB8, 0x30, 0xB1, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x35, 0x30, 0xB8, 0x30, 0xB2, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x35, 0x30, 0xB8, 0x30, 0x33, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x36, 0x30, 0xB8, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x36, 0x30, 0xB8, 0x30, 0xB1, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, '\0'
//    };
//    memcpy(MainData.manual_display_configure.manual_display_configure_data, &menu_display_init[0], Menu_max_data_size);
//    free(menu_display_init);//释放

//    //第二组10个
//    memset(&MainData.manual_display_configure.manual_display_configure_data1, 0, sizeof(MainData.manual_display_configure.manual_display_configure_data1));
//    uint8_t menu_display_init1[Menu_max_data_size] =
//    {
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x36, 0x30, 0xB8, 0x30, 0xB2, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x36, 0x30, 0xB8, 0x30, 0x33, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB7, 0x30, 0xB8, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB7, 0x30, 0xB8, 0x30, 0xB1, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB7, 0x30, 0xB8, 0x30, 0xB2, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB7, 0x30, 0xB8, 0x30, 0x33, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB8, 0x30, 0xB8, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB8, 0x30, 0xB8, 0x30, 0xB1, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB8, 0x30, 0xB8, 0x30, 0xB2, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB8, 0x30, 0xB8, 0x30, 0x33, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, '\0'
//    };
//    memcpy(MainData.manual_display_configure.manual_display_configure_data1, &menu_display_init1[0], Menu_max_data_size);
//    free(menu_display_init1);//释放

//    //第三组10个
//    memset(&MainData.manual_display_configure.manual_display_configure_data2, 0, sizeof(MainData.manual_display_configure.manual_display_configure_data2));
//    uint8_t menu_display_init2[Menu_max_data_size] =
//    {
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xC6, 0x30, 0xB8, 0x30, 0x30, 0x36, 0x35, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x35, 0x30, 0xB8, 0x30, 0x30, 0x36, 0x35, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x36, 0x30, 0xB8, 0x30, 0x30, 0x36, 0x35, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB7, 0x30, 0xB8, 0x30, 0x30, 0x36, 0x35, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB8, 0x30, 0xB8, 0x30, 0x30, 0x36, 0x35, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0xB4, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB1, 0x30, 0x36, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0xB4, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB1, 0x30, 0x36, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0x35, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0xB4, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x33, 0x30, 0x36, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0xB4, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x33, 0x30, 0x36, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0x35, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0xB4, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB1, 0x30, 0x36, 0x30, 0x30, 0x36, 0x35, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, '\0'
//    };
//    memcpy(MainData.manual_display_configure.manual_display_configure_data2, &menu_display_init2[0], Menu_max_data_size);
//    free(menu_display_init2);//释放

//    //第四组3个
//    memset(&MainData.manual_display_configure.manual_display_configure_data3, 0, sizeof(MainData.manual_display_configure.manual_display_configure_data3));
//    uint8_t menu_display_init3[67] =
//    {
//        0x30, 0x30, 0x30, 0xB4, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB1, 0x30, 0x36, 0x30, 0x30, 0x36, 0x35, 0x30, 0x35, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0xB4, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x33, 0x30, 0x36, 0x30, 0x30, 0x36, 0x35, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//        0x30, 0x30, 0x30, 0xB4, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x33, 0x30, 0x36, 0x30, 0x30, 0x36, 0x35, 0x30, 0x35, 0x30, 0x30, 0x30, 0x30, '\0'
//    };
//    memcpy(MainData.manual_display_configure.manual_display_configure_data3, &menu_display_init3[0], Menu_max_data_size);
//    free(menu_display_init3);//释放

//    DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_manual_display_configure);
//    DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_manual_display_configure);

//    if(MainData.manual_display_configure.manual_display_configure_data3[0] == 0x30
//            && MainData.manual_display_configure.manual_display_configure_data3[65] == 0x30
//            && MainData.manual_display_configure.manual_display_configure_data[0] == 0x30
//            && MainData.manual_display_configure.manual_display_configure_data[219] == 0x30
//            && MainData.manual_display_configure.manual_display_configure_data1[0] == 0x30
//            && MainData.manual_display_configure.manual_display_configure_data1[219] == 0x30)
//    {
//        return true;
//    }
//    else
//    {
//        return false;
//    }
}




//轮显
//0.9.2   0.9.1  96.1.0  13.7.0  15.8.0KWH  15.8.1KWH   15.8.2KWH  15.8.3KWH  3.8.0KVARH  5.8.0KVARH   5.8.1KVARH
//  5.8.2KVARH  5.8.3KVARH    6.8.0KVARH
//  6.8.1KVARH  6.8.2KVARH    6.8.3KVARH   4.8.0KVARH  7.8.0KVARH  7.8.1KVARH 7.8.2KVARH  7.8.3KVARH
//8.8.0KVARH   8.8.1KVARH  8.8.2KVARH   8.8.3KVARH  1.6.0（最大需量）KW  1.6.0（日期）00.00.00 1.6.0（时间）00:00:00
//3.6.0 3.6.0 3.6.0



//低功耗
//15.8.0  1.8.0  2.8.0 3.8.0 4.8.0 5.8.0 7.8.0

