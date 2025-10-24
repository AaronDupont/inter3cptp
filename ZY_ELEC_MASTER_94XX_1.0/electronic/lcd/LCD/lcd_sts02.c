/*****************************************************************************************************
****公司名称：■无锡中仪智能科技有限公司
****文件名称：■lcd.c
****摘    要：■显示模块
******************************************************************************************************/
#include "main.h"
static INT32UBIT STS_lcd_fb0 = {0};
static INT32UBIT STS_lcd_fb1 = {0};
static INT32UBIT STS_lcd_fb2 = {0};
static INT32UBIT STS_lcd_fb5 = {0};
static INT32UBIT STS_lcd_fb6 = {0};
static INT32UBIT STS_lcd_fb7 = {0};
static INT32UBIT STS_lcd_fb8 = {0};
static INT32UBIT STS_lcd_fb9 = {0};
static INT32UBIT STS_lcd_fb18 = {0};
static INT32UBIT STS_lcd_fb19 = {0};
INT32UBIT STS_lcd_icon = {0}; // 屏幕图标

uint8_t STS_lcd_num_up[8] = {0}; // 上排两个短号码
uint16_t STS_lcd_num_down[6] = {0};	// 下排 8个 米字码

uint32_t STS_test_full_led_time = 5000; // 全显时间

int STS_short_code = -1;

uint32_t STS_lcd_rotation_time = 0;

uint8_t STS_load_service_level = 0;  // 负载水平

INT16UBIT STS_meter_lcd_flag = {0};



/*************************字库********************************/
const uint8_t STS_ziku_lib[] =
{
    /****************** 0  ~   9*************************/
    0x3f, 0x06, 0x5b, 0x4f, 0x66, 0x6d, 0x7d, 0x07, 0x7f, 0x6f,
    /****************** A  ~   Z*************************/
    0x77, 0x7c, 0x39, 0x5e, 0x79, 0x71, 0x3d, 0x76, 0x0f, 0x0e,
    0x75, 0x38, 0x37, 0x54, 0x5c, 0x73, 0x67, 0x31, 0x49, 0x78,
    0x3e, 0x1c, 0x7e, 0x64, 0x6e, 0x59,
    0x40 //"-"
};

const uint8_t STS_bit7_short_num_ziku_lib[] =
{
    /****************** 0  ~   9*************************/
    0x3f, 0x06, 0x5b, 0x4f, 0x66, 0x6d, 0x7d, 0x07, 0x7f, 0x6f
};



/* COMx IO */
const LCD_SEGIO STS_lcd_com[] =
{
    /**************************/
    /*  COM  |  GPIO  |  Pin  */
    {&GPIOD->OEN, GPIO_Pin_0},  /*   0       D        0   */
    {&GPIOD->OEN, GPIO_Pin_1},	/*   1       D        1   */
    {&GPIOD->OEN, GPIO_Pin_2},	/*   2       D        2   */
    {&GPIOD->OEN, GPIO_Pin_3},  /*   3       D        3   */
    {&GPIOD->OEN, GPIO_Pin_4},  /*   4       D        4   */
    {&GPIOD->OEN, GPIO_Pin_5},  /*   5       D        5   */


};
/* segx IO */
const LCD_SEGIO STS_lcd_seg[] =
{
    /**************************/
    /*  SEG  	  GPIO     Pin    */
    {&GPIOB->OEN, GPIO_Pin_9},	/*   35         B       8     */
    {&GPIOB->OEN, GPIO_Pin_8},	/*   36         B       9     */

    {&GPIOE->OEN, GPIO_Pin_1},	/*   75         E       1     */
    {&GPIOE->OEN, GPIO_Pin_2},	/*   76         E       2     */
    {&GPIOE->OEN, GPIO_Pin_3},  /*   77         E       3     */
    {&GPIOE->OEN, GPIO_Pin_10}, /*   32         E       10    */
    {&GPIOE->OEN, GPIO_Pin_11},	/*   33         E       11    */
    {&GPIOE->OEN, GPIO_Pin_12},	/*   34         E       12    */


    {&GPIOC->OEN, GPIO_Pin_6},	/*   22         C       6     */
    {&GPIOC->OEN, GPIO_Pin_7},	/*   23         C       7     */
    {&GPIOC->OEN, GPIO_Pin_8},  /*   24         C       8     */
    {&GPIOC->OEN, GPIO_Pin_9},  /*   25         C       9     */
    {&GPIOC->OEN, GPIO_Pin_10}, /*   26         C       10    */
    {&GPIOC->OEN, GPIO_Pin_11}, /*   27         C       11    */
    {&GPIOC->OEN, GPIO_Pin_12}, /*   28         C       12    */
    {&GPIOC->OEN, GPIO_Pin_13}, /*   29         C       13    */
    {&GPIOC->OEN, GPIO_Pin_14}, /*   30         C       14    */
    {&GPIOC->OEN, GPIO_Pin_15}, /*   31         C       15    */


    {&GPIOD->OEN, GPIO_Pin_10},	/*   6          D       10    */
    {&GPIOD->OEN, GPIO_Pin_12},	/*   8          D       12    */
    {&GPIOD->OEN, GPIO_Pin_13},	/*   9          D       13    */
    {&GPIOD->OEN, GPIO_Pin_14},	/*   10         D       14    */

};

void STS_VERSION_NUMBER()
{
    //3
    LCD->FB[5] = 0x08100000 | 0x08200000;
    LCD->FB[6] = 0x00000028;
    //4
    LCD->FB[6] = 0x08180028 | 0x00000028;
    //5
    LCD->FB[8] = 0x00000004;  //小数点
    LCD->FB[6] = 0x10000000 | 0x20000000 | 0x08180028 | 0x08180028;
    LCD->FB[7] = 0x00002828;
    //6
    LCD->FB[7] = 0x20002828 | 0x18002828 | 0x00281828;
    //7
    LCD->FB[8] = 0x00280010 | 0x00002820 | 0x00000004;
    //8
    LCD->FB[8] = 0x10280010 | 0x08102820 | 0x20000000 | 0x00000004;
    LCD->FB[9] = 0x00000018 | 0x00000028;
    //
}

void STS_clear_show()
{
    //1
    LCD->FB[0] = 0x20000000 | 0x10000000 ;
    LCD->FB[18] = 0x20000000 | 0x10000000;
    //2
    LCD->FB[1] = 0x00002800 | 0x00000010 ;
    //3
    LCD->FB[5] = 0x10000000;
    //4
    LCD->FB[6] = 0x00001000;
    //5
    LCD->FB[7] = 0x00000018 | 0x00000028;
    LCD->FB[6] = 0x10001000 | 0x20001000;
    //6
    LCD->FB[7] = 0x10181018 | 0x20181028;
    //7
    LCD->FB[8] = 0x00282810 | 0x00002820;
    //8
    LCD->FB[9] = 0x00000020 | 0x00000010;
    LCD->FB[8] = 0x10282810 | 0x20102820;
    //
}


/**********************************************************************
**函数原型:	void LCD_IO_INIT(void)
**函数作用:	lcd IO口初始化
**入口参数:	无
**出口参数:	无
**备    注: 作为lcd引脚需关闭输入输出
************************************************************************/
void STS_LCD_IO_INIT()
{
    for (uint8_t i = 0; i < 6; i++)
    {
        *STS_lcd_com[i].GPIO |= STS_lcd_com[i].Pin;
        *(STS_lcd_com[i].GPIO + 1) &= ~STS_lcd_com[i].Pin;
    }

    for (uint8_t i = 0; i < 22; i++)
    {
        /* Disable output */
        *STS_lcd_seg[i].GPIO |= STS_lcd_seg[i].Pin;
        /* Disable input */
        *(STS_lcd_seg[i].GPIO + 1) &= ~STS_lcd_seg[i].Pin;
    }

    /* Enable SEGs' function of IOs */
    LCD->SEGCTRL0 = 0xFFC00740;
    LCD->SEGCTRL1 = 0x1F;
    LCD->SEGCTRL2 = 0x3800;
    /* Enable LCD */
    LCD->CTRL |= LCD_CTRL_EN;
    WDT_Clear();
    //全显
    LCD_FULL();
    Delay_ms(500);
    WDT_Clear();
    Delay_ms(500);
    WDT_Clear();
    LCD_Clean();
    //Delay_ms(200);
    //版本号
    VERSION_NUMBER();
    Delay_ms(500);
    WDT_Clear();
    Delay_ms(500);
    WDT_Clear();

}

/**********************************************************************
**函数原型:	void LCD_INIT(void)
**函数作用:	lcd 初始化
**入口参数:	无
**出口参数:	无
**备    注: 无
************************************************************************/
void STS_lcd_init()
{
//    LCD_InitType LCD_InitStruct;
//    GPIO_InitType GPIO_InitStruct;
//    LCD_DeInit();
//    // lcd 硬件相关设置
//    LCD_InitStruct.BKFILL = STS_LCD_BKFILL;
//    LCD_InitStruct.Drv = STS_LCD_Drv;
//    LCD_InitStruct.FBMODE = STS_LCD_FBMODE;
//    LCD_InitStruct.FRQ = STS_LCD_FRQ;
//    LCD_InitStruct.SWPR = STS_LCD_SWPR;
//    LCD_InitStruct.Type = STS_LCD_Type;
//    LCD_Init(&LCD_InitStruct);

//    LCD_Cmd(ENABLE);
//    STS_LCD_Clean();
//    // lcd gpio初始化, com  seg
//    STS_LCD_IO_INIT();
//    LCD_BiasModeConfig(LCD_BMODE_DIV3);
//    LCD_VoltageConfig(LCD_VLCD_INC300MV);


    STS_LCD_TEST_FULL_DISP(1);
    FULL_DISP_FLAG = 1;
    STS_LCD_Clean();

    STS_Menu_page = 0;
    STS_Menu_Index = STS_LCD_PAGE_LIST1_Margin;
}


/**********************************************************************
**函数原型:	void LCD_INIT(void)
**函数作用:	lcd 低功耗屏显 初始化
**入口参数:	无
**出口参数:	无
**备    注: 无
************************************************************************/
void STS_lcd_low_pow_init(void)
{
//    LCD_InitType LCD_InitStruct;
//    GPIO_InitType GPIO_InitStruct;
//    LCD_DeInit();
//    // lcd 硬件相关设置
//    LCD_InitStruct.BKFILL = LCD_BKFILL;
//    LCD_InitStruct.Drv = LCD_Drv;
//    LCD_InitStruct.FBMODE = LCD_FBMODE;
//    LCD_InitStruct.FRQ = LCD_FRQ;
//    LCD_InitStruct.SWPR = LCD_SWPR;
//    LCD_InitStruct.Type = LCD_Type;
//    LCD_Init(&LCD_InitStruct);

//    LCD_Cmd(ENABLE);
//    LCD_Clean();
//    // lcd gpio初始化, com  seg
//    LCD_IO_INIT();
//    LCD_BiasModeConfig(LCD_BMODE_DIV3);
//    LCD_VoltageConfig(LCD_VLCD_INC300MV);
	STS_LCD_TEST_FULL_DISP(0);
    Lcd_disp_mode = LCD_PAGE_DISP;
    STS_Menu_page = 0;
    STS_Menu_Index = STS_LCD_PAGE_LIST1_Margin;
    isFirs_t_KEY_DOWN_BITRound = true;
//    STS_lcd_rotation_time = 10000; // 切屏时间也变为10s

}



/**********************************************************************
**函数原型:	void LCD_Clean(void)
**函数作用:	lcd清屏
**入口参数:	无
**出口参数:	无
**备    注: lcd显示缓存清零
************************************************************************/
void STS_LCD_Clean()
{
//    int i;

//    lcd_icon.ul = 0;
//    memset(STS_lcd_num_up, 0, sizeof(STS_lcd_num_up));
//    memset(STS_lcd_num_down, 0, sizeof(STS_lcd_num_down));

//    for (i = 0; i < 40; i++)
//        LCD->FB[i] = 0x0;

    STS_LCD_CL1 = 0;
    STS_LCD_CL2 = 0;
    STS_LCD_CL3 = 0;
    STS_lcd_fb19.bits.bit12 = 0;
    int i;
    STS_lcd_icon.ul = 0;
    memset(STS_lcd_num_up, 0, sizeof(STS_lcd_num_up));
    memset(STS_lcd_num_down, 0, sizeof(STS_lcd_num_down));

    for (i = 0; i < 40; i++)
    {
        LCD->FB[i] = 0x0;
    }


}
/**********************************************************************
**函数原型:	void LCD_FULL(void)
**函数作用:	lcd全显
**入口参数:	无
**出口参数:	无
**备    注: lcd显示全显
************************************************************************/
void STS_LCD_FULL()
{
    int i;
    STS_lcd_icon.ul = 0xffffffff;
    memset(STS_lcd_num_up, 0xff, sizeof(STS_lcd_num_up));
    memset(STS_lcd_num_down, 0xffff, sizeof(STS_lcd_num_down));

    for (i = 0; i < 40; i++)
        LCD->FB[i] = 0xffffffff;
}
/**********************************************************************
**函数原型:	void Down_Character_Reload_up(const char *format, ...)
**函数作用:	lcd1~8  数字位显示
**入口参数:	const char *format, ...    不定长字符串
**出口参数:	无
**备    注: lcd上排数字显示更新
************************************************************************/
void STS_Down_Character_Reload_up(const char *format, ...)
{
    char LCD_buf[10] = {0};
    char LCD_buf_1[10] = {0};
    char LCD_data_buf[8] = {0};
    uint8_t len = 0;
    uint8_t LCD_buf_1_len = 0;
    uint8_t LCD_buf_len = 0;
    uint8_t dot_count = 0;
    memset(STS_lcd_num_up, 0, sizeof(STS_lcd_num_up));
    va_list args;
    va_start(args, format);
    len = vsnprintf(LCD_buf, sizeof(LCD_buf) + 1, format, args);

    if (len > 11)
    {
        len = 11;
    }

    LCD_buf_1_len = len - 1;

    for (uint8_t i = 0; i < len; i++)
    {
        if (((LCD_buf[i] >= 0x30 && LCD_buf[i] <= 0x39) || (LCD_buf[i] >= 0x61 && LCD_buf[i] <= 0x7A) || (LCD_buf[i] >= 0x41
                && LCD_buf[i] <= 0x5A) || (LCD_buf[i] == 0x2D))  && (LCD_buf_len < 8))
        {
            LCD_data_buf[LCD_buf_len] = LCD_buf[i];
            LCD_buf_len++;
        }

        LCD_buf_1[i] = LCD_buf[LCD_buf_1_len--];
    }

    //		if (LCD_buf[i] == '.' || LCD_buf[i] == ':')
    //		{
    //		}
    //		else
    //		{
    //			LCD_data_buf[LCD_buf_len] = LCD_buf[i];
    //			LCD_buf_len++;
    //		}
    //
    //	}
    //else
    //		{

    if (LCD_buf_1[2] == '.')
    {
        STS_LCD_CL3 = 1;
        STS_lcd_fb19.bits.bit12 = 0;

        if (LCD_buf_1[5] == '.')
        {
            STS_LCD_CL2 = 1;
            STS_lcd_fb19.bits.bit12 = 0;
        }
    }

    if (LCD_buf_1[1] == '.')
    {
        STS_LCD_CL3 = 0;
        STS_lcd_fb19.bits.bit12 = 1;
        STS_LCD_CL2 = 0;
    }
    else if (LCD_buf_1[2] == ':')
    {
        STS_LCD_CL1 = 1;
        STS_LCD_CL2 = 1;
        STS_LCD_CL3 = 1;
        STS_lcd_fb19.bits.bit12 = 0;
    }
    else if (LCD_buf_1[4] == '.')
    {
        STS_LCD_CL2 = 1;
        STS_lcd_fb19.bits.bit12 = 0;
    }

    for (uint8_t j = 0; j < LCD_buf_len; j++)
    {
        if (LCD_data_buf[j] >= 0x30 && LCD_data_buf[j] <= 0x39)
        {
            STS_lcd_num_up[j + (8 - LCD_buf_len)] = STS_ziku_lib[LCD_data_buf[j] - 0x30];
        }
        else if (LCD_data_buf[j] >= 0x61 && LCD_data_buf[j] <= 0x7A)
        {
            STS_lcd_num_up[j + (8 - LCD_buf_len)] = STS_ziku_lib[LCD_data_buf[j] - 0x57];
        }
        else if (LCD_data_buf[j] >= 0x41 && LCD_data_buf[j] <= 0x5A)
        {
            STS_lcd_num_up[j + (8 - LCD_buf_len)] = STS_ziku_lib[LCD_data_buf[j] - 0x37];
        }
        else if (LCD_data_buf[j] == 0x2D)
        {
            STS_lcd_num_up[j + (8 - LCD_buf_len)] = STS_ziku_lib[36];
        }
        else
        {
            STS_lcd_num_up[j + (8 - LCD_buf_len)] = 0;
        }
    }

    va_end(args);
}
/**********************************************************************
**函数原型:	void Down_Character_Reload_down(const char *format, ...)
**函数作用:	lcd9~14  数字位显示
**入口参数:	const char *format, ...    不定长字符串
**出口参数:	无
**备    注: lcd下排数字显示更新
************************************************************************/
void STS_Down_Character_Reload_down(const char *format, ...)
{
    char LCD_buf[11] = {0};
    char LCD_data_buf[6] = {0};
    uint8_t len = 0;
    uint8_t LCD_buf_len = 0;
    uint8_t count = 0;
    memset(STS_lcd_num_down, 0, sizeof(STS_lcd_num_down));
    //	LCD_P5 = 0;
    //	LCD_P4 = 0;
    //	LCD_P3 = 0;
    //	LCD_P2 = 0;
    //	LCD_P1 = 0;
    va_list args;
    va_start(args, format);
    len = vsnprintf(LCD_buf, sizeof(LCD_buf) + 1, format, args);

    for (uint8_t i = 0; i < len; i++)
    {
        if (LCD_buf[i] == '.')
        {
            if (count == 1)
            {
                STS_LCD_P1 = 1;
            }
            else if (count == 2)
            {
                STS_LCD_P2 = 1;
            }
            else if (count == 3)
            {
                STS_LCD_P3 = 1;
            }
            else if (count == 4)
            {
                STS_LCD_P4 = 1;
            }
            else if (count == 5)
            {
                STS_LCD_P5 = 1;
            }
        }
        else
        {
            count++;
            LCD_data_buf[LCD_buf_len] = LCD_buf[i];
            LCD_buf_len++;
        }
    }

    for (uint8_t j = 0; j < LCD_buf_len; j++)
    {
        if (LCD_data_buf[j] >= 0x30 && LCD_data_buf[j] <= 0x39)
        {
            STS_lcd_num_down[j] = STS_ziku_lib[LCD_data_buf[j] - 0x30];
        }
        else if (LCD_data_buf[j] >= 0x61 && LCD_data_buf[j] <= 0x7A)
        {
            STS_lcd_num_down[j] = STS_ziku_lib[LCD_data_buf[j] - 0x57];
        }
        else if (LCD_data_buf[j] >= 0x41 && LCD_data_buf[j] <= 0x5A)
        {
            STS_lcd_num_down[j] = STS_ziku_lib[LCD_data_buf[j] - 0x37];
        }
        else
        {
            STS_lcd_num_down[j] = 0;
        }
    }

    va_end(args);
}
/**********************************************************************
**函数原型:	void Down_Character_Reload_uint(const char *format, ...)
**函数作用:	lcd9~14  单位位显示
**入口参数:	const char *format, ...    不定长字符串（只能是单独的单位例如：“kwh”“kw”“h”“w”“a”“v”“r”）
**出口参数:	无
**备    注: lcd单位显示更新
************************************************************************/
void STS_Down_Character_Reload_uint(const char *format, ...)
{
    char LCD_buf[6] = {0};
    uint32_t len;
    va_list args;
    va_start(args, format);
    //	LCD_P18 = 0;
    //	LCD_P19 = 0;
    //	LCD_P20 = 0;
    //	LCD_P21 = 0;
    //	LCD_P22 = 0;
    //	LCD_P23 = 0;
    //	LCD_P24 = 0;
    len = vsnprintf(LCD_buf, sizeof(LCD_buf) + 1, format, args);

    for (uint8_t i = 0; i < len; i++)
    {
        if (LCD_buf[i] == 'h' || LCD_buf[i] == 'H')
        {
            STS_LCD_P18 = 1;
        }
        else if (LCD_buf[i] == 'R' || LCD_buf[i] == 'r')
        {
            STS_LCD_P19 = 1;
        }
        else if (LCD_buf[i] == 'A' || LCD_buf[i] == 'a')
        {
            STS_LCD_P20 = 1;
            STS_LCD_P21 = 1;
        }
        else if (LCD_buf[i] == 'k' || LCD_buf[i] == 'K')
        {
            STS_LCD_P24 = 1;
        }
        else if (LCD_buf[i] == 'W' || LCD_buf[i] == 'w')
        {
            STS_LCD_P21 = 1;
            STS_LCD_P22 = 1;
            STS_LCD_P23 = 1;
        }
        else if (LCD_buf[i] == 'v' || LCD_buf[i] == 'V')
        {
            STS_LCD_P23 = 1;
        }
    }

    va_end(args);
}
/**********************************************************************
**函数原型:	void Down_Character_Reload_up(const char *format, ...)
**函数作用:	lcd上排 2位短代码数字位 数据更新
						场景一: 显示当前输入的键盘秘钥的个数
						场景二: 显示当前屏幕功能码
**入口参数:
**出口参数:	无
**备    注: lcd上排数字显示更新
************************************************************************/
void STS_Down_2shortNum_Reload_down(int downNum)
{

    uint64_t bcd_num;
    bcd_num =  hextobcd(downNum);

    // 上排显示的数小于10
    if(downNum >= 0 && downNum < 10)
    {
        STS_lcd_num_down[0] = STS_bit7_short_num_ziku_lib[0];	// 1. 短号码十位数 为0
        STS_lcd_num_down[1] = STS_bit7_short_num_ziku_lib[downNum];
    }
    // downNum >=10
    else
    {
        STS_lcd_num_down[0] = STS_bit7_short_num_ziku_lib[(uint8_t)(bcd_num >> 4)]; // 十位
        STS_lcd_num_down[1] = STS_bit7_short_num_ziku_lib[(uint8_t)(bcd_num & 0x0F)]; // 个位
    }
}

void STS_segment_select()
{
    // 上排
    // 1
    STS_lcd_fb1.bits.bit21 = STS_lcd_num_up[0] & 0x01;   // a
    STS_lcd_fb2.bits.bit5 =  (STS_lcd_num_up[0] >> 1) & 0x01;   // b
    STS_lcd_fb2.bits.bit3 =  (STS_lcd_num_up[0] >> 2) & 0x01;   // c
    STS_lcd_fb1.bits.bit19 = (STS_lcd_num_up[0] >> 3) & 0x01;   // d
    STS_lcd_fb18.bits.bit28  = (STS_lcd_num_up[0] >> 4) & 0x01;   // e
    STS_lcd_fb18.bits.bit29  = (STS_lcd_num_up[0] >> 5) & 0x01;   // f
    STS_lcd_fb1.bits.bit20 = (STS_lcd_num_up[0] >> 6) & 0x01;   // g
    // 2
    STS_lcd_fb2.bits.bit21  =  STS_lcd_num_up[1] & 0x01;   // a
    STS_lcd_fb2.bits.bit20  = (STS_lcd_num_up[1] >> 1) & 0x01;   // b
    STS_lcd_fb2.bits.bit19  = (STS_lcd_num_up[1] >> 2) & 0x01;   // c
    STS_lcd_fb2.bits.bit11  = (STS_lcd_num_up[1] >> 3) & 0x01;   // d
    STS_lcd_fb2.bits.bit4 = (STS_lcd_num_up[1] >> 4) & 0x01;   // e
    STS_lcd_fb2.bits.bit13  = (STS_lcd_num_up[1] >> 5) & 0x01;   // f
    STS_lcd_fb2.bits.bit12  = (STS_lcd_num_up[1] >> 6) & 0x01;   // g
    // 3
    STS_lcd_fb5.bits.bit29 = STS_lcd_num_up[2] & 0x01;  // a
    STS_lcd_fb6.bits.bit5 = (STS_lcd_num_up[2] >> 1) & 0x01; // b
    STS_lcd_fb6.bits.bit3 = (STS_lcd_num_up[2] >> 2) & 0x01; // c
    STS_lcd_fb5.bits.bit27 = (STS_lcd_num_up[2] >> 3) & 0x01; // d
    STS_lcd_fb5.bits.bit20 = (STS_lcd_num_up[2] >> 4) & 0x01; // e
    STS_lcd_fb5.bits.bit21 = (STS_lcd_num_up[2] >> 5) & 0x01; // f
    STS_lcd_fb5.bits.bit28 = (STS_lcd_num_up[2] >> 6) & 0x01;  // g
    // 4
    STS_lcd_fb6.bits.bit21 = STS_lcd_num_up[3] & 0x01; // a
    STS_lcd_fb6.bits.bit20 = (STS_lcd_num_up[3] >> 1) & 0x01; // b
    STS_lcd_fb6.bits.bit19 = (STS_lcd_num_up[3] >> 2) & 0x01; // c
    STS_lcd_fb6.bits.bit11 = (STS_lcd_num_up[3] >> 3) & 0x01;  // d
    STS_lcd_fb6.bits.bit4 = (STS_lcd_num_up[3] >> 4) & 0x01;  // e
    STS_lcd_fb6.bits.bit13 = (STS_lcd_num_up[3] >> 5) & 0x01; // f
    STS_lcd_fb6.bits.bit12 = (STS_lcd_num_up[3] >> 6) & 0x01; // g
    // 5
    STS_lcd_fb7.bits.bit5 = STS_lcd_num_up[4] & 0x01; // a
    STS_lcd_fb7.bits.bit13 = (STS_lcd_num_up[4] >> 1) & 0x01; // b
    STS_lcd_fb7.bits.bit11 = (STS_lcd_num_up[4] >> 2) & 0x01; // c
    STS_lcd_fb7.bits.bit3 = (STS_lcd_num_up[4] >> 3) & 0x01; // d
    STS_lcd_fb6.bits.bit28 = (STS_lcd_num_up[4] >> 4) & 0x01; //e
    STS_lcd_fb6.bits.bit29 = (STS_lcd_num_up[4] >> 5) & 0x01; //f
    STS_lcd_fb7.bits.bit4 = (STS_lcd_num_up[4] >> 6) & 0x01; //g
    // 6
    STS_lcd_fb7.bits.bit29 = STS_lcd_num_up[5] & 0x01;		  // a
    STS_lcd_fb7.bits.bit28 = (STS_lcd_num_up[5] >> 1) & 0x01; // b
    STS_lcd_fb7.bits.bit27 = (STS_lcd_num_up[5] >> 2) & 0x01; // c
    STS_lcd_fb7.bits.bit19 = (STS_lcd_num_up[5] >> 3) & 0x01;  // d
    STS_lcd_fb7.bits.bit12 = (STS_lcd_num_up[5] >> 4) & 0x01; // e
    STS_lcd_fb7.bits.bit21 = (STS_lcd_num_up[5] >> 5) & 0x01;  // f
    STS_lcd_fb7.bits.bit20 = (STS_lcd_num_up[5] >> 6) & 0x01;  // g
    // 7
    STS_lcd_fb8.bits.bit13 = STS_lcd_num_up[6] & 0x01;		  // a
    STS_lcd_fb8.bits.bit21 = (STS_lcd_num_up[6] >> 1) & 0x01;  // b
    STS_lcd_fb8.bits.bit19 = (STS_lcd_num_up[6] >> 2) & 0x01;  // c
    STS_lcd_fb8. bits.bit11 = (STS_lcd_num_up[6] >> 3) & 0x01; // d
    STS_lcd_fb8.bits.bit4 = (STS_lcd_num_up[6] >> 4) & 0x01; // e
    STS_lcd_fb8.bits.bit5 = (STS_lcd_num_up[6] >> 5) & 0x01; // f
    STS_lcd_fb8.bits.bit12 = (STS_lcd_num_up[6] >> 6) & 0x01; // g
    // 8
    STS_lcd_fb9.bits.bit5 = STS_lcd_num_up[7] & 0x01;		  // a
    STS_lcd_fb9.bits.bit4 = (STS_lcd_num_up[7] >> 1) & 0x01; // b
    STS_lcd_fb9.bits.bit3 = (STS_lcd_num_up[7] >> 2) & 0x01; // c
    STS_lcd_fb8.bits.bit27 = (STS_lcd_num_up[7] >> 3) & 0x01; // d
    STS_lcd_fb8.bits.bit20 = (STS_lcd_num_up[7] >> 4) & 0x01;  // e
    STS_lcd_fb8.bits.bit29 = (STS_lcd_num_up[7] >> 5) & 0x01; // f
    STS_lcd_fb8.bits.bit28 = (STS_lcd_num_up[7] >> 6) & 0x01; // g
    // 下排
    // 9
    STS_lcd_fb18.bits.bit27 = STS_lcd_num_down[0] & 0x01; // a
    STS_lcd_fb1.bits.bit18 = (STS_lcd_num_down[0] >> 1) & 0x01; // b
    STS_lcd_fb2.bits.bit1 = (STS_lcd_num_down[0] >> 2) & 0x01; // c
    STS_lcd_fb1.bits.bit16 = (STS_lcd_num_down[0] >> 3) & 0x01; // d
    STS_lcd_fb18.bits.bit25 = (STS_lcd_num_down[0] >> 4) & 0x01; // e
    STS_lcd_fb18.bits.bit26 = (STS_lcd_num_down[0] >> 5) & 0x01; // f
    STS_lcd_fb1.bits.bit17 = (STS_lcd_num_down[0] >> 6) & 0x01; // f
    // 10
    STS_lcd_fb2.bits.bit10 = STS_lcd_num_down[1] & 0x01; // a
    STS_lcd_fb2.bits.bit18 = (STS_lcd_num_down[1] >> 1) & 0x01; // b
    STS_lcd_fb2.bits.bit17 = (STS_lcd_num_down[1] >> 2) & 0x01; // c
    STS_lcd_fb2.bits.bit16 = (STS_lcd_num_down[1] >> 3) & 0x01; // d
    STS_lcd_fb2.bits.bit8 = (STS_lcd_num_down[1] >> 4) & 0x01; // e
    STS_lcd_fb2.bits.bit2 = (STS_lcd_num_down[1] >> 5) & 0x01; // f
    STS_lcd_fb2.bits.bit9 = (STS_lcd_num_down[1] >> 6) & 0x01; // g
    // 11
    STS_lcd_fb5.bits.bit19 = STS_lcd_num_down[2] & 0x01; // a
    STS_lcd_fb5.bits.bit26 = (STS_lcd_num_down[2] >> 1) & 0x01; // b
    STS_lcd_fb6.bits.bit1 = (STS_lcd_num_down[2] >> 2) & 0x01; // c
    STS_lcd_fb5.bits.bit24 = (STS_lcd_num_down[2] >> 3) & 0x01; // d
    STS_lcd_fb5.bits.bit17 = (STS_lcd_num_down[2] >> 4) & 0x01; // e
    STS_lcd_fb5.bits.bit18 = (STS_lcd_num_down[2] >> 5) & 0x01; // f
    STS_lcd_fb5.bits.bit25 = (STS_lcd_num_down[2] >> 6) & 0x01; // g
    // 12
    STS_lcd_fb6.bits.bit10 = STS_lcd_num_down[3] & 0x01;		// a
    STS_lcd_fb6.bits.bit18 = (STS_lcd_num_down[3] >> 1) & 0x01;	// b
    STS_lcd_fb6.bits.bit17 = (STS_lcd_num_down[3] >> 2) & 0x01;	// c
    STS_lcd_fb6.bits.bit16 = (STS_lcd_num_down[3] >> 3) & 0x01;	// d
    STS_lcd_fb6.bits.bit8 = (STS_lcd_num_down[3] >> 4) & 0x01;	// e
    STS_lcd_fb6.bits.bit2 = (STS_lcd_num_down[3] >> 5) & 0x01; // f
    STS_lcd_fb6.bits.bit9 = (STS_lcd_num_down[3] >> 6) & 0x01;	// g
    // 13
    STS_lcd_fb6.bits.bit26 = STS_lcd_num_down[4] & 0x01;		// a
    STS_lcd_fb7.bits.bit2 = (STS_lcd_num_down[4] >> 1) & 0x01; // b
    STS_lcd_fb7.bits.bit9 = (STS_lcd_num_down[4] >> 2) & 0x01;	// c
    STS_lcd_fb7.bits.bit0 = (STS_lcd_num_down[4] >> 3) & 0x01; // d
    STS_lcd_fb6.bits.bit24 = (STS_lcd_num_down[4] >> 4) & 0x01; // e
    STS_lcd_fb6.bits.bit25 = (STS_lcd_num_down[4] >> 5) & 0x01; // f
    STS_lcd_fb7.bits.bit1 = (STS_lcd_num_down[4] >> 6) & 0x01; // g
    // 14
    STS_lcd_fb7.bits.bit18 = STS_lcd_num_down[5] & 0x01;			// a
    STS_lcd_fb7.bits.bit26 = (STS_lcd_num_down[5] >> 1) & 0x01; // b
    STS_lcd_fb7.bits.bit25 = (STS_lcd_num_down[5] >> 2) & 0x01; // c
    STS_lcd_fb7.bits.bit24 = (STS_lcd_num_down[5] >> 3) & 0x01; // d
    STS_lcd_fb7.bits.bit16 = (STS_lcd_num_down[5] >> 4) & 0x01;	// e
    STS_lcd_fb7.bits.bit10 = (STS_lcd_num_down[5] >> 5) & 0x01; // f
    STS_lcd_fb7.bits.bit17 = (STS_lcd_num_down[5] >> 6) & 0x01;	// g

    STS_lcd_fb2.bits.bit0 = STS_lcd_icon.bits.bit0;  //P1
    STS_lcd_fb5.bits.bit16 = STS_lcd_icon.bits.bit1;
    STS_lcd_fb6.bits.bit0 = STS_lcd_icon.bits.bit2;
    STS_lcd_fb8.bits.bit0 = STS_lcd_icon.bits.bit3;
    STS_lcd_fb7.bits.bit8 = STS_lcd_icon.bits.bit4;
    STS_lcd_fb18.bits.bit24 = STS_lcd_icon.bits.bit5;
    STS_lcd_fb8.bits.bit8 = STS_lcd_icon.bits.bit6;
    STS_lcd_fb8.bits.bit24 = STS_lcd_icon.bits.bit7;
    STS_lcd_fb8.bits.bit16 = STS_lcd_icon.bits.bit8;
    STS_lcd_fb8.bits.bit9 = STS_lcd_icon.bits.bit9;   //P10
    STS_lcd_fb8.bits.bit25 = STS_lcd_icon.bits.bit10;
    STS_lcd_fb9.bits.bit0 = STS_lcd_icon.bits.bit11;
    STS_lcd_fb9.bits.bit1 = STS_lcd_icon.bits.bit12;
    STS_lcd_fb8.bits.bit26 = STS_lcd_icon.bits.bit13;
    STS_lcd_fb9.bits.bit2 = STS_lcd_icon.bits.bit14;
    STS_lcd_fb19.bits.bit4 = STS_lcd_icon.bits.bit15;
    STS_lcd_fb19.bits.bit11 = STS_lcd_icon.bits.bit16;
    STS_lcd_fb19.bits.bit8 = STS_lcd_icon.bits.bit17;
    STS_lcd_fb19.bits.bit9 = STS_lcd_icon.bits.bit18;
    STS_lcd_fb19.bits.bit10 = STS_lcd_icon.bits.bit19; //P20
    STS_lcd_fb19.bits.bit2 = STS_lcd_icon.bits.bit20;
    STS_lcd_fb19.bits.bit1 = STS_lcd_icon.bits.bit21;
    STS_lcd_fb19.bits.bit0 = STS_lcd_icon.bits.bit22;
    STS_lcd_fb19.bits.bit3 = STS_lcd_icon.bits.bit23;
    STS_lcd_fb8.bits.bit1 = STS_lcd_icon.bits.bit24;
    STS_lcd_fb8.bits.bit10 = STS_lcd_icon.bits.bit25;
    STS_lcd_fb8.bits.bit17 = STS_lcd_icon.bits.bit26;
    STS_lcd_fb8.bits.bit18 = STS_lcd_icon.bits.bit27;
    STS_lcd_fb8.bits.bit3 = STS_lcd_icon.bits.bit28;
    STS_lcd_fb6.bits.bit27 = STS_lcd_icon.bits.bit29;
    STS_lcd_fb8.bits.bit2 = STS_lcd_icon.bits.bit30;
}
/**********************************************************************
**函数原型:	void 	LCD_DISPLAY(void)
**函数作用:	显示更新
**入口参数:	无
**出口参数:	无
**备    注: 无
************************************************************************/

void STS_LCD_DISPLAY()
{
    STS_segment_select();
    LCD->FB[0] = STS_lcd_fb0.ul;
    LCD->FB[1] = STS_lcd_fb1.ul;
    LCD->FB[2] = STS_lcd_fb2.ul;
    LCD->FB[5] = STS_lcd_fb5.ul;
    LCD->FB[6] = STS_lcd_fb6.ul;
    LCD->FB[7] = STS_lcd_fb7.ul;
    LCD->FB[8] = STS_lcd_fb8.ul;
    LCD->FB[9] = STS_lcd_fb9.ul;
    LCD->FB[18] = STS_lcd_fb18.ul;
    LCD->FB[19] = STS_lcd_fb19.ul;
}

/**********************************************************************
**函数原型:	void lcd_clean_unit(void)
**函数作用:	清除上次页面显示的单位图标
**入口参数:	无
**出口参数:	无
**备    注: 无
************************************************************************/
void STS_lcd_clean_unit(void)
{
//    STS_LCD_P24 = 0; // k
//    STS_LCD_P23 = 0;	//w
//    STS_LCD_P22 = 0;	//w
//	  STS_LCD_P21 = 0;	//w
//    STS_LCD_P20 = 0;	//w
//    STS_LCD_P19 = 0;	//w
//    STS_LCD_P18 = 0;	//w


    STS_LCD_P1  = 0;
    STS_LCD_P2  = 0;
    STS_LCD_P3  = 0;
    STS_LCD_P4  = 0;
    STS_LCD_P5  = 0;
    STS_LCD_P6  = 0;
    STS_LCD_P7  = 0;
    STS_LCD_P8  = 0;
    STS_LCD_P9  = 0;
    STS_LCD_P10 = 0;
    STS_LCD_P11 = 0;
    STS_LCD_P12 = 0;
    STS_LCD_P13 = 0;
    STS_LCD_P14 = 0;
    STS_LCD_P15 = 0;
    STS_LCD_P16 = 0;
    STS_LCD_P17 = 0;
    STS_LCD_P18 = 0;
    STS_LCD_P19 = 0;
    STS_LCD_P20 = 0;
    STS_LCD_P21 = 0;
    STS_LCD_P22 = 0;
    STS_LCD_P23 = 0;
    STS_LCD_P24 = 0;
    STS_LCD_1 = 0;
    STS_LCD_2 = 0;
    STS_LCD_3 = 0;
    STS_LCD_4 = 0;
    STS_LCD_CL1 = 0;
    STS_LCD_CL2 = 0;
    STS_LCD_CL3 = 0;

//	memset( STS_lcd_num_up, 0, sizeof(STS_lcd_num_up) );
    memset( STS_lcd_num_down, 0, sizeof(STS_lcd_num_down) );
    STS_LCD_DISPLAY();


}
// 特殊图标展示
void STS_LCD_special(void)
{
    // 终端盖开盖图标闪烁
    if (LCD_TERMINAL_OPEN_FLAG)
    {
        if (SLEEP_STATUS == 0 && METER_TEMP_WAKE_UP_FLAG == 1)
        {
            // 低功耗显示
            STS_LCD_P8 = 1;
        }
        else
        {
            // 上电显示
            if (uw_terminal_cover_open_1ms == 0)
            {
                STS_LCD_P8 = STS_LCD_P8 ? 0 : 1 ;
                uw_terminal_cover_open_1ms = 1000;
            }
        }
    }
    else
    {
        STS_LCD_P8 = 0;
    }

    // 上盖开盖图标闪烁
    if (LCD_UP_OPEN_FLAG)
    {
        if (SLEEP_STATUS == 0 && METER_TEMP_WAKE_UP_FLAG == 1)
        {
            // 低功耗显示
            STS_LCD_P9 = 1;
        }
        else
        {
            // 上电显示
            if (uw_top_cover_open_1ms == 0)
            {
                STS_LCD_P9 = STS_LCD_P9 ? 0 : 1 ;
                uw_top_cover_open_1ms = 1000;
            }
        }
    }
    else
    {
        STS_LCD_P9 = 0;
    }

    // 阀门图标提示
    if (METER_CREDIT_EQ_ZERO_RELAYOFF_FLAG == 1)
    {
        STS_LCD_P12 = 1;
        STS_LCD_P13 = 1;
    }
    else
    {
        STS_LCD_P12 = 0;
        STS_LCD_P13 = 0;
    }

	
	
    if (SLEEP_STATUS == 0 && METER_TEMP_WAKE_UP_FLAG == 0)
    {
        // 费率1图标提示
        if (EM_SPECIAL.rate_1 == 1)
        {
            STS_LCD_1 = 1;
        }
        else
        {
            STS_LCD_1 = 0;
        }

        // 费率2图标提示
        if (EM_SPECIAL.rate_2 == 1)
        {
            STS_LCD_2 = 1;
        }
        else
        {
            STS_LCD_2 = 0;
        }

        // 费率3图标提示
        if (EM_SPECIAL.rate_3 == 1)
        {
            STS_LCD_3 = 1;
        }
        else
        {
            STS_LCD_3 = 0;
        }

        // 费率4图标提示
        if (EM_SPECIAL.rate_4 == 1)
        {
            STS_LCD_4 = 1;
        }
        else
        {
            STS_LCD_4 = 0;
        }

        // 低电压图标提示
        if (EM_SPECIAL.undervoltage == 1)
        {
            STS_LCD_P15 = 1;
        }
        else
        {
            STS_LCD_P15 = 0;
        }

        // 旁路图标提示
        if(EM_SPECIAL.bypass == 1)
        {
            STS_LCD_P10 = 1;
        }
        else
        {
            STS_LCD_P10 = 0;
        }

        // 反向电流图标提示
        if (EM_SPECIAL.current_reversal == 1)
        {
            STS_LCD_P6 = 1;
        }
        else
        {
            STS_LCD_P6 = 0;
        }

        // 场内图标提示
        if (EM_SPECIAL.changnei == 1)
        {
            STS_LCD_P16 = 1;
        }
        else
        {
            STS_LCD_P16 = 0;
        }


        if (uw_Delay_communicate_1ms == 0)
        {
            MainData.communicate = 0;
            STS_LCD_P17 = 0;
        }
        else
        {
            MainData.communicate = 1;
            STS_LCD_P17 = 1;
        }
    }

}




void STS_LCD_TEST_FLAG(uint8_t flag)
{
    if (flag)
        STS_LCD_P14 = 1;
    else
        STS_LCD_P14 = 0;
}


/*
	测试屏幕图标全显
*/
void STS_LCD_TEST_FULL_DISP(uint8_t disp_flag)
{
    if(disp_flag)
    {
        STS_LCD_P1  = 1;
        STS_LCD_P2  = 1;
        STS_LCD_P3  = 1;
        STS_LCD_P4  = 1;
        STS_LCD_P5  = 1;
        STS_LCD_P6  = 1;
        STS_LCD_P7  = 1;
        STS_LCD_P8  = 1;
        STS_LCD_P9  = 1;
        STS_LCD_P10 = 1;
        STS_LCD_P11 = 1;
        STS_LCD_P12 = 1;
        STS_LCD_P13 = 1;
        STS_LCD_P14 = 1;
        STS_LCD_P15 = 1;
        STS_LCD_P16 = 1;
        STS_LCD_P17 = 1;
        STS_LCD_P18 = 1;
        STS_LCD_P19 = 1;
        STS_LCD_P20 = 1;
        STS_LCD_P21 = 1;
        STS_LCD_P22 = 1;
        STS_LCD_P23 = 1;
        STS_LCD_P24 = 1;
        STS_LCD_1 = 1;
        STS_LCD_2 = 1;
        STS_LCD_3 = 1;
        STS_LCD_4 = 1;
        STS_LCD_CL1 = 1;
        STS_LCD_CL2 = 1;
        STS_LCD_CL3 = 1;

        memset( STS_lcd_num_up, 0xff, sizeof(STS_lcd_num_up) );
        memset( STS_lcd_num_down, 0xffff, sizeof(STS_lcd_num_down) );
        STS_LCD_DISPLAY();

    }
    else
    {
        STS_LCD_P1  = 0;
        STS_LCD_P2  = 0;
        STS_LCD_P3  = 0;
        STS_LCD_P4  = 0;
        STS_LCD_P5  = 0;
        STS_LCD_P6  = 0;
        STS_LCD_P7  = 0;
        STS_LCD_P8  = 0;
        STS_LCD_P9  = 0;
        STS_LCD_P10 = 0;
        STS_LCD_P11 = 0;
        STS_LCD_P12 = 0;
        STS_LCD_P13 = 0;
        STS_LCD_P14 = 0;
        STS_LCD_P15 = 0;
        STS_LCD_P16 = 0;
        STS_LCD_P17 = 0;
        STS_LCD_P18 = 0;
        STS_LCD_P19 = 0;
        STS_LCD_P20 = 0;
        STS_LCD_P21 = 0;
        STS_LCD_P22 = 0;
        STS_LCD_P23 = 0;
        STS_LCD_P24 = 0;
        STS_LCD_1 = 0;
        STS_LCD_2 = 0;
        STS_LCD_3 = 0;
        STS_LCD_4 = 0;
        STS_LCD_CL1 = 0;
        STS_LCD_CL2 = 0;
        STS_LCD_CL3 = 0;

        memset( STS_lcd_num_up, 0, sizeof(STS_lcd_num_up) );
        memset( STS_lcd_num_down, 0, sizeof(STS_lcd_num_down) );
        STS_LCD_DISPLAY();
    }

}





