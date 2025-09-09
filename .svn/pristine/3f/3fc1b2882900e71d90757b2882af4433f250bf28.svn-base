/*****************************************************************************************************
****公司名称：■无锡中仪智能科技有限公司
****文件名称：■lcd.c
****摘    要：■显示模块
******************************************************************************************************/
#include "main.h"
INT32UBIT lcd_status;	// lcd 屏幕显示标记状态
INT32UBIT lcd_fb2 = {0};
INT32UBIT lcd_fb3 = {0};
INT32UBIT lcd_fb4 = {0};
INT32UBIT lcd_fb5 = {0};
INT32UBIT lcd_fb6 = {0};
INT32UBIT lcd_fb8 = {0};
INT32UBIT lcd_icon = {0};
INT32UBIT lcd_icon2 = {0};
uint8_t lcd_num_up[8] = {0};
uint8_t lcd_num_down[6] = {0};

/*************************字库********************************/
const uint8_t ziku_lib[] =
{
    /****************** 0  ~   9*************************/
    0x3f, 0x06, 0x5b, 0x4f, 0x66, 0x6d, 0x7d, 0x07, 0x7f, 0x6f,
    /****************** A  ~   Z*************************/
    0x77, 0x7c, 0x39, 0x5e, 0x79, 0x71, 0x3d, 0x76, 0x0f, 0x0e,
    0x75, 0x38, 0x37, 0x54, 0x5c, 0x73, 0x67, 0x31, 0x49, 0x78,
    0x3e, 0x1c, 0x7e, 0x64, 0x6e, 0x59,
    0x40 //"-"
};
/* COMx IO */
const LCD_SEGIO lcd_com[] =
{
    {&GPIOD->OEN, GPIO_Pin_0},
    {&GPIOD->OEN, GPIO_Pin_1},
    {&GPIOD->OEN, GPIO_Pin_2},
    {&GPIOD->OEN, GPIO_Pin_3},
    {&GPIOD->OEN, GPIO_Pin_4},
    {&GPIOD->OEN, GPIO_Pin_5},
    {&GPIOD->OEN, GPIO_Pin_6},
    {&GPIOD->OEN, GPIO_Pin_7},
};
/* segx IO */
const LCD_SEGIO lcd_seg[] =
{
    /**************************/
    /*  SEG  |  GPIO  |  Pin  */
    {&GPIOD->OEN, GPIO_Pin_12},	/*   1        C       6   */
    {&GPIOD->OEN, GPIO_Pin_13},	/*   2        C       7   */
    {&GPIOD->OEN, GPIO_Pin_14},	/*   3        C       8   */
    {&GPIOD->OEN, GPIO_Pin_15},	/*   4        C       9   */
    {&GPIOB->OEN, GPIO_Pin_5}, /*   5        C       10  */
	
    {&GPIOA->OEN, GPIO_Pin_15}, /*   6        C       11  */
    {&GPIOC->OEN, GPIO_Pin_0}, /*   7        C       12  */
    {&GPIOC->OEN, GPIO_Pin_1}, /*   8        C       13  */
    {&GPIOB->OEN, GPIO_Pin_8}, /*   9        C       14  */
    {&GPIOE->OEN, GPIO_Pin_12}, /*   10       C       15  */
	
    {&GPIOC->OEN, GPIO_Pin_11}, /*   11       E       10  */
    {&GPIOC->OEN, GPIO_Pin_10}, /*   12       E       11  */
    {&GPIOC->OEN, GPIO_Pin_9}, /*   13       E       12  */
    {&GPIOC->OEN, GPIO_Pin_8},	/*   14       B       8   */
    {&GPIOC->OEN, GPIO_Pin_7},	/*   15       B       9   */
	
    {&GPIOC->OEN, GPIO_Pin_6},	/*   16       E       3   */
    {&GPIOC->OEN, GPIO_Pin_5},	/*   17       E       2   */
    {&GPIOC->OEN, GPIO_Pin_4},	/*   18       E       1   */
    {&GPIOC->OEN, GPIO_Pin_3},	/*   19       E       0   */
    {&GPIOC->OEN, GPIO_Pin_2},	/*   20       D       8   */
	
	
};
/**********************************************************************
**函数原型:	uint64_t  hextobcd(uint32_t num)
**函数作用:	滴答定时器1ms中断
**入口参数:	uint32_t num
**出口参数:	uint64_t NUM.ulul
**备    注: hex转bcd码
************************************************************************/
uint64_t hextobcd(uint32_t num)
{
    INT64UBIT NUM;
    NUM.bytes.uc[0] = num % 10;
    NUM.bytes.uc[1] = num % 100 / 10;
    NUM.bytes.uc[2] = num % 1000 / 100;
    NUM.bytes.uc[3] = num % 10000 / 1000;
    NUM.bytes.uc[4] = num % 100000 / 10000;
    NUM.bytes.uc[5] = num % 1000000 / 100000;
    NUM.bytes.uc[6] = num % 10000000 / 1000000;
    NUM.bytes.uc[7] = num % 100000000 / 10000000;
    return NUM.ulul;
}

/**********************************************************************
**函数原型:	void LCD_IO_INIT(void)
**函数作用:	lcd IO口初始化
**入口参数:	无
**出口参数:	无
**备    注: 作为lcd引脚需关闭输入输出
************************************************************************/
void LCD_IO_INIT()
{
    for (uint8_t i = 0; i < 8; i++)
    {
        *lcd_com[i].GPIO |= lcd_com[i].Pin;
        *(lcd_com[i].GPIO + 1) &= ~lcd_com[i].Pin;
    }

    for (uint8_t i = 0; i < 20; i++)
    {
        /* Disable output */
        *lcd_seg[i].GPIO |= lcd_seg[i].Pin;
        /* Disable input */
        *(lcd_seg[i].GPIO + 1) &= ~lcd_seg[i].Pin;
    }

    /* Enable SEGs' function of IOs */
//    LCD->SEGCTRL0 = 0x0FFFFF00;
    LCD->SEGCTRL0 = 0x0FFFCF00;
    LCD->SEGCTRL1 = 0x0000000C;
    LCD->SEGCTRL2 = 0x0;
    /* Enable LCD */
    LCD->CTRL |= LCD_CTRL_EN;
}

/**********************************************************************
**函数原型:	void LCD_INIT(void)
**函数作用:	lcd 初始化
**入口参数:	无
**出口参数:	无
**备    注: 无
************************************************************************/
void lcd_init()
{
    LCD_InitType LCD_InitStruct;
    GPIO_InitType GPIO_InitStruct;
    LCD_DeInit();
    LCD_InitStruct.BKFILL = LCD_BKFILL;
    LCD_InitStruct.Drv = LCD_Drv;
    LCD_InitStruct.FBMODE = LCD_FBMODE_BUFA;
    LCD_InitStruct.FRQ = LCD_FRQ;
    LCD_InitStruct.SWPR = LCD_SWPR;
    LCD_InitStruct.Type = LCD_Type;
    LCD_Init(&LCD_InitStruct);
    LCD_Cmd(ENABLE);
    LCD_Clean();
    LCD_IO_INIT();
    LCD_BiasModeConfig(LCD_BMODE_DIV4);
    LCD_VoltageConfig(LCD_VLCD_INC300MV);

    // 背光初始化gpio
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_OUTPUT_CMOS;
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_15;
    GPIOBToF_Init(GPIOB, &GPIO_InitStruct);
    LCD_BL(0);

    // 全显 1s
    METER_LCD_FULL_FLAG = 1; 						// 控制全显标记
    Menu_page = 0;											// 菜单页
    uw_Delay_first_page_lcd_1ms = 0; 		// 进入首页轮显
    uw_Delay_screen_scroll_1ms = 4000;	// 4s 后换页

}


/**********************************************************************
**函数原型:	void lcd_init_temp_wakeup(void)
**函数作用:	lcd 按键唤醒之后的初始化
**入口参数:	无
**出口参数:	无
**备    注: 无
************************************************************************/
void lcd_init_temp_wakeup(void)
{
    LCD_InitType LCD_InitStruct;
    GPIO_InitType GPIO_InitStruct;
    LCD_DeInit();
    LCD_InitStruct.BKFILL = LCD_BKFILL;
    LCD_InitStruct.Drv = LCD_LP_Drv;
    LCD_InitStruct.FBMODE = LCD_FBMODE_BUFA;
    LCD_InitStruct.FRQ = LCD_FRQ;
    LCD_InitStruct.SWPR = LCD_SWPR;
    LCD_InitStruct.Type = LCD_Type;
    LCD_Init(&LCD_InitStruct);
    LCD_Cmd(ENABLE);
    LCD_Clean();
    LCD_IO_INIT();
    LCD_BiasModeConfig(LCD_BMODE_DIV3);
    LCD_VoltageConfig(LCD_VLCD_INC300MV);
    // 背光初始化
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_OUTPUT_CMOS;
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_12;
    GPIOBToF_Init(GPIOE, &GPIO_InitStruct);
    LCD_BL(0);

    Menu_page = 0;
    uw_Delay_first_page_lcd_1ms = 0; //
    Menu_Index = LCD_PAGE_LIST1_M;
}


/**********************************************************************
**函数原型:	void LCD_Clean(void)
**函数作用:	lcd清屏
**入口参数:	无
**出口参数:	无
**备    注: lcd显示缓存清零
************************************************************************/
void LCD_Clean()
{
    int i;
    lcd_icon.ul = 0;
    memset(lcd_num_up, 0, sizeof(lcd_num_up));
    memset(lcd_num_down, 0, sizeof(lcd_num_down));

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
void LCD_FULL()
{
    int i;

    for (i = 0; i < 40; i++)
    {
        LCD->FB[i] = 0xffffffff;
    }
}


void Down_Character_TIME_Reload_up(const char *format, ...)
{
    char LCD_buf[10] = {0};
    char LCD_buf_1[10] = {0};
    char LCD_data_buf[8] = {0};
    uint8_t len = 0;
    uint8_t LCD_buf_1_len = 0;
    uint8_t LCD_buf_len = 0;
    uint8_t dot_count = 0;
    memset(lcd_num_up, 0, sizeof(lcd_num_up));
    va_list args;
    va_start(args, format);
    len = vsnprintf(LCD_buf, sizeof(LCD_buf) + 1, format, args);

    if (len > 11)
    {
        len = 11;
    }

    LCD_buf_1_len = len - 1;
	
	LCD_P8 = 0;
	LCD_P9 = 0;
	LCD_P10 = 0;
	LCD_P11 = 0;
	LCD_P48 = 0;
	LCD_P49 = 0;
	LCD_P50 = 0;
	LCD_P51 = 0;
	LCD_CL1 = 0;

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

    if (LCD_buf_1[2] == ':')
    {
        LCD_CL1 = 1;
    }

    // log_print2(0X05,"LCD_buf_len: %d", LCD_buf_len);
    for (uint8_t j = 0; j < LCD_buf_len; j++)
    {
        if(j == 0 || j == 1)
        {
            if (LCD_data_buf[j] >= 0x30 && LCD_data_buf[j] <= 0x39)
            {
                lcd_num_up[j + (8 - LCD_buf_len - 2)] = ziku_lib[LCD_data_buf[j] - 0x30];
            }
            else if (LCD_data_buf[j] >= 0x61 && LCD_data_buf[j] <= 0x7A)
            {
                lcd_num_up[j + (8 - LCD_buf_len)] = ziku_lib[LCD_data_buf[j] - 0x57];
            }
            else if (LCD_data_buf[j] >= 0x41 && LCD_data_buf[j] <= 0x5A)
            {
                lcd_num_up[j + (8 - LCD_buf_len)] = ziku_lib[LCD_data_buf[j] - 0x37];
            }
            else if (LCD_data_buf[j] == 0x2D)
            {
                lcd_num_up[j + (8 - LCD_buf_len)] = ziku_lib[36];
            }
            else
            {
                lcd_num_up[j + (8 - LCD_buf_len)] = 0;
            }
        }
        else if(j == 2 || j == 3)
        {
            if (LCD_data_buf[j] >= 0x30 && LCD_data_buf[j] <= 0x39)
            {
                lcd_num_up[j + (8 - LCD_buf_len) -1] = ziku_lib[LCD_data_buf[j] - 0x30];
            }
            else if (LCD_data_buf[j] >= 0x61 && LCD_data_buf[j] <= 0x7A)
            {
                lcd_num_up[j + (8 - LCD_buf_len)] = ziku_lib[LCD_data_buf[j] - 0x57];
            }
            else if (LCD_data_buf[j] >= 0x41 && LCD_data_buf[j] <= 0x5A)
            {
                lcd_num_up[j + (8 - LCD_buf_len)] = ziku_lib[LCD_data_buf[j] - 0x37];
            }
            else if (LCD_data_buf[j] == 0x2D)
            {
                lcd_num_up[j + (8 - LCD_buf_len)] = ziku_lib[36];
            }
            else
            {
                lcd_num_up[j + (8 - LCD_buf_len)] = 0;
            }
        }
        else if(j == 4 || j == 5)
        {
            if (LCD_data_buf[j] >= 0x30 && LCD_data_buf[j] <= 0x39)
            {
                lcd_num_up[j + (8 - LCD_buf_len)] = ziku_lib[LCD_data_buf[j] - 0x30];
            }
            else if (LCD_data_buf[j] >= 0x61 && LCD_data_buf[j] <= 0x7A)
            {
                lcd_num_up[j + (8 - LCD_buf_len)] = ziku_lib[LCD_data_buf[j] - 0x57];
            }
            else if (LCD_data_buf[j] >= 0x41 && LCD_data_buf[j] <= 0x5A)
            {
                lcd_num_up[j + (8 - LCD_buf_len)] = ziku_lib[LCD_data_buf[j] - 0x37];
            }
            else if (LCD_data_buf[j] == 0x2D)
            {
                lcd_num_up[j + (8 - LCD_buf_len)] = ziku_lib[36];
            }
            else
            {
                lcd_num_up[j + (8 - LCD_buf_len)] = 0;
            }
        }
    }

    va_end(args);
}





/**********************************************************************
**函数原型:	void Down_Character_Reload_up(const char *format, ...)
**函数作用:	lcd1~8  数字位显示
**入口参数:	const char *format, ...    不定长字符串
**出口参数:	无
**备    注: lcd上排数字显示更新
************************************************************************/
void Down_Character_Reload_up(const char *format, ...)
{
    char LCD_buf[10] = {0};
    char LCD_buf_1[10] = {0};
    char LCD_data_buf[8] = {0};
    uint8_t len = 0;
    uint8_t LCD_buf_1_len = 0;
    uint8_t LCD_buf_len = 0;
    uint8_t dot_count = 0;
    memset(lcd_num_up, 0, sizeof(lcd_num_up));
    va_list args;
    va_start(args, format);
    len = vsnprintf(LCD_buf, sizeof(LCD_buf) + 1, format, args);

    if (len > 11)
    {
        len = 11;
    }

    LCD_buf_1_len = len - 1;
	LCD_P8 = 0;
	LCD_P9 = 0;
	LCD_P10 = 0;
	LCD_P11 = 0;
	LCD_P48 = 0;
	LCD_P49 = 0;
	LCD_P50 = 0;
	LCD_P51 = 0;
	LCD_CL1 = 0;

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

    if (LCD_buf_1[1] == '.')
    {
		LCD_P51 = 1;
//        lcd_fb4.bits.bit15 = 1;  //S51
//        lcd_fb5.bits.bit7 = 0;  //S48
//        lcd_fb6.bits.bit31 = 0;  //S50
    }
    else if (LCD_buf_1[2] == '.')
    {
		LCD_P50 = 1;
//        lcd_fb6.bits.bit31 = 1;  //S50
//        lcd_fb5.bits.bit7 = 0;  //S48
//        lcd_fb4.bits.bit15 = 0;  //S51

        if (LCD_buf_1[5] == '.')
        {
			LCD_P48 = 1;
//            lcd_fb5.bits.bit7 = 1;  //S48
        }
    }
    else if (LCD_buf_1[4] == '.')
    {
		LCD_P48 = 1;
//        lcd_fb5.bits.bit7 = 1;  //S48
//        lcd_fb4.bits.bit15 = 0;  //S51
//        lcd_fb6.bits.bit31 = 0;  //S50

        if (LCD_buf_1[2] == '.')
        {
			LCD_P50 = 1;
//            lcd_fb6.bits.bit31 = 1;  //S50
        }
    }

    for (uint8_t j = 0; j < LCD_buf_len; j++)
    {
        if (LCD_data_buf[j] >= 0x30 && LCD_data_buf[j] <= 0x39)
        {
            lcd_num_up[j + (8 - LCD_buf_len)] = ziku_lib[LCD_data_buf[j] - 0x30];
        }
        else if (LCD_data_buf[j] >= 0x61 && LCD_data_buf[j] <= 0x7A)
        {
            lcd_num_up[j + (8 - LCD_buf_len)] = ziku_lib[LCD_data_buf[j] - 0x57];
        }
        else if (LCD_data_buf[j] >= 0x41 && LCD_data_buf[j] <= 0x5A)
        {
            lcd_num_up[j + (8 - LCD_buf_len)] = ziku_lib[LCD_data_buf[j] - 0x37];
        }
        else if (LCD_data_buf[j] == 0x2D)
        {
            lcd_num_up[j + (8 - LCD_buf_len)] = ziku_lib[36];
        }
        else
        {
            lcd_num_up[j + (8 - LCD_buf_len)] = 0;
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

void Down_Character_Reload_down(const char *format, ...)
{
    char LCD_buf[11] = {0};
    char LCD_data_buf[6] = {0};
    uint8_t len = 0;
    uint8_t LCD_buf_len = 0;
    uint8_t count = 0;
    memset(lcd_num_down, 0, sizeof(lcd_num_down));
    va_list args;
    va_start(args, format);
    len = vsnprintf(LCD_buf, sizeof(LCD_buf) + 1, format, args);
	LCD_P8 = 0;
	LCD_P9 = 0;
	LCD_P10 = 0;
	LCD_P11 = 0;

    for (uint8_t i = 0; i < len; i++)
    {
        if (LCD_buf[i] == '.')
        {
            if (count == 1)
            {
                //LCD_P1 = 1;
				LCD_P8 = 1;
//                lcd_fb3.bits.bit8 = 1;  //S8
            }
            else if (count == 2)
            {
                //LCD_P2 = 1;
				LCD_P9 = 1;
//                lcd_fb3.bits.bit0 = 1;  //S9
            }
            else if (count == 3)
            {
				LCD_P10 = 1;
                //LCD_P3 = 1;
//                lcd_fb2.bits.bit24 = 1;  //S10
            }
            else if (count == 4)
            {
				LCD_P11 = 1;
                //LCD_P4 = 1;
//                lcd_fb2.bits.bit16 = 1;  //S11
            }
        }
        else
        {
            count++;
            LCD_data_buf[LCD_buf_len] = LCD_buf[i];
            LCD_buf_len++;
        }
    }

    if ( PMU_GetVDCINDropStatus() == 0 &&  SLEEP_STATUS == 0 && METER_TEMP_WAKE_UP_FLAG == 0)
    {
        // 使用 switch 语句根据Tariff的值选择相应的字符
        switch (Tariff)
        {
            case 1:
                LCD_data_buf[5] = '1';
                break;

            case 2:
                LCD_data_buf[5] = '2';
                break;

            case 3:
                LCD_data_buf[5] = '3';
                break;

            case 4:
                LCD_data_buf[5] = '4';
                break;

            default:
                LCD_data_buf[5] = '1';  // 默认情况下设置为 '1'
                break;
        }

        lcd_num_down[5] = ziku_lib[LCD_data_buf[5] - 0x30];
    }

    for (uint8_t j = 0; j < LCD_buf_len; j++)
    {
        if (LCD_data_buf[j] >= 0x30 && LCD_data_buf[j] <= 0x39)
        {
            lcd_num_down[j] = ziku_lib[LCD_data_buf[j] - 0x30];
        }
        else if (LCD_data_buf[j] >= 0x61 && LCD_data_buf[j] <= 0x7A)
        {
            lcd_num_down[j] = ziku_lib[LCD_data_buf[j] - 0x57];
        }
        else if (LCD_data_buf[j] >= 0x41 && LCD_data_buf[j] <= 0x5A)
        {
            lcd_num_down[j] = ziku_lib[LCD_data_buf[j] - 0x37];
        }
        else
        {
            lcd_num_down[j] = 0;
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
void Down_Character_Reload_uint(const char *format, ...)
{
    char LCD_buf[6] = {0};
    uint32_t len;
    va_list args;
    va_start(args, format);
    len = vsnprintf(LCD_buf, sizeof(LCD_buf) + 1, format, args);
	
	LCD_P14 = 0;
	LCD_P15 = 0;
	LCD_P16 = 0;
	LCD_P17 = 0;
	LCD_P18 = 0;
	LCD_P19 = 0;
	LCD_P20 = 0;
	LCD_P21 = 0;
	LCD_P22 = 0;
	LCD_P23 = 0;
	LCD_P24 = 0;
	
    for (uint8_t i = 0; i < len; i++)
    {
        if (LCD_buf[i] == 'h')
        {
			LCD_P20 = 1;
			LCD_P21 = 1;
			
//            lcd_fb2.bits.bit4 = 1;  //S20
//            lcd_fb2.bits.bit3 = 1;  //S21
        }
        else if (LCD_buf[i] == 'H')
        {
			LCD_P22 = 1;
			LCD_P23 = 1;
						
//            lcd_fb2.bits.bit2 = 1;  //S22
//            lcd_fb2.bits.bit1 = 1;  //S23
        }
        else if (LCD_buf[i] == 'A' || LCD_buf[i] == 'a')
        {
			LCD_P18 = 1;
			LCD_P19 = 1;
				
//            lcd_fb2.bits.bit6 = 1;  //S18
//            lcd_fb2.bits.bit5 = 1;  //S19
        }
        else if (LCD_buf[i] == 'k' || LCD_buf[i] == 'K')
        {
			LCD_P15 = 1;
//            lcd_fb2.bits.bit14 = 1;
        }
        else if (LCD_buf[i] == 'W' || LCD_buf[i] == 'w')
        {
			LCD_P16 = 1;
			LCD_P17 = 1;
			LCD_P18 = 1;
        }
        else if (LCD_buf[i] == 'v' || LCD_buf[i] == 'V')
        {
			LCD_P16 = 1;
//            lcd_fb2.bits.bit15 = 1;  //S16
        }
        else if (LCD_buf[i] == 'z')
        {
			LCD_P24 = 1;
//            lcd_fb2.bits.bit0 = 1;  //S24
        }
        else if (LCD_buf[i] == 'R' || LCD_buf[i] == 'r')
        {
			LCD_P20 = 1;
//            lcd_fb2.bits.bit4 = 1;  //S20
        }
        else if (LCD_buf[i] == 'M')
        {
			LCD_P14 = 1;
//            lcd_fb2.bits.bit13 = 1;  //S14
        }
    }

    va_end(args);
}


void Down_kvArh_Reload_uint(const char *format, ...)
{
    char LCD_buf[6] = {0};
    uint32_t len;
    va_list args;
    va_start(args, format);
    len = vsnprintf(LCD_buf, sizeof(LCD_buf) + 1, format, args);
//    lcd_fb2.bits.bit15 = 0;  //S16
//    lcd_fb2.bits.bit7 = 0;  //S18
//    lcd_fb2.bits.bit14 = 0;
//    lcd_fb2.bits.bit6 = 0;  //S18
//    lcd_fb2.bits.bit5 = 0;  //S19
//    lcd_fb2.bits.bit4 = 0;  //S20
//    lcd_fb2.bits.bit3 = 0;  //S21
//    lcd_fb2.bits.bit2 = 0;  //S22
//    lcd_fb2.bits.bit1 = 0;  //S23
//    lcd_fb2.bits.bit0 = 0;  //S24
//    lcd_fb2.bits.bit13 = 0;  //S14

    for (uint8_t i = 0; i < len; i++)
    {
        if (LCD_buf[i] == 'h')
        {
            lcd_fb2.bits.bit2 = 1;  //S22
        }
        else if (LCD_buf[i] == 'H')
        {
            lcd_fb2.bits.bit2 = 1;  //S22
            lcd_fb2.bits.bit1 = 1;  //S23
        }
        else if (LCD_buf[i] == 'A' || LCD_buf[i] == 'a')
        {
            lcd_fb2.bits.bit6 = 1;  //S18
            lcd_fb2.bits.bit5 = 1;  //S19
        }
        else if (LCD_buf[i] == 'k' || LCD_buf[i] == 'K')
        {
            lcd_fb2.bits.bit14 = 1;
        }
        else if (LCD_buf[i] == 'W' || LCD_buf[i] == 'w')
        {
            lcd_fb2.bits.bit15 = 1;  //S16
            lcd_fb2.bits.bit7 = 1;  //S17
            lcd_fb2.bits.bit6 = 1;  //S18
        }
        else if (LCD_buf[i] == 'v' || LCD_buf[i] == 'V')
        {
            lcd_fb2.bits.bit15 = 1;  //S16
        }
        else if (LCD_buf[i] == 'z')
        {
            lcd_fb2.bits.bit0 = 1;  //S24
        }
        else if (LCD_buf[i] == 'R' || LCD_buf[i] == 'r')
        {
            lcd_fb2.bits.bit4 = 1;  //S20
        }
        else if (LCD_buf[i] == 'M')
        {
            lcd_fb2.bits.bit13 = 1;  //S14
        }
    }

    va_end(args);
}

/**********************************************************************
**函数原型:	void segment_select(void)
**函数作用:	将lcd缓存与标准数码管字库bit位一一对应
**入口参数:	无
**出口参数:	无
**备    注: 无
************************************************************************/
void segment_select()
{		
	// 最下排数字 从左往右
	// 7	
	lcd_fb6.bits.bit8 = lcd_num_up[0] & 0x01;		   			// 7 a
	lcd_fb6.bits.bit9 = (lcd_num_up[0] >> 1) & 0x01;		   	// 7 b
	lcd_fb6.bits.bit12 = (lcd_num_up[0] >> 2) & 0x01;		  	// 7 c
	lcd_fb6.bits.bit14 = (lcd_num_up[0] >> 3) & 0x01;		   	// 7 d
	lcd_fb6.bits.bit13 = (lcd_num_up[0] >> 4) & 0x01;		  	// 7 e
	lcd_fb6.bits.bit10 = (lcd_num_up[0] >> 5) & 0x01;		   	// 7 f
	lcd_fb6.bits.bit11 = (lcd_num_up[0] >> 6) & 0x01;		   	// 7 g
																   
	// 8                                                           
	lcd_fb6.bits.bit0 = lcd_num_up[1] & 0x01;		   			// 8 a
	lcd_fb6.bits.bit1 = (lcd_num_up[1] >> 1) & 0x01;		   	// 8 b
	lcd_fb6.bits.bit4 = (lcd_num_up[1] >> 2) & 0x01;		  	// 8 c
	lcd_fb6.bits.bit6 = (lcd_num_up[1] >> 3) & 0x01;		   	// 8 d
	lcd_fb6.bits.bit5 = (lcd_num_up[1] >> 4) & 0x01;		  	// 8 e	
	lcd_fb6.bits.bit2 = (lcd_num_up[1] >> 5) & 0x01;		   	// 8 f
	lcd_fb6.bits.bit3 = (lcd_num_up[1] >> 6) & 0x01;		   	// 8 g
																   
	// 9                                                           
	lcd_fb4.bits.bit8 = lcd_num_up[2] & 0x01;		   			// 9 a
	lcd_fb5.bits.bit24 = (lcd_num_up[2] >> 1) & 0x01;		   	// 9 b
	lcd_fb5.bits.bit28 = (lcd_num_up[2] >> 2) & 0x01;		   	// 9 c
	lcd_fb5.bits.bit31 = (lcd_num_up[2] >> 3) & 0x01;		   	// 9 d
	lcd_fb5.bits.bit30 = (lcd_num_up[2] >> 4) & 0x01;		   	// 9 e
	lcd_fb5.bits.bit26 = (lcd_num_up[2] >> 5) & 0x01;		   	// 9 f
	lcd_fb5.bits.bit27 = (lcd_num_up[2] >> 6) & 0x01;		   	// 9 g

	
	// 10                                                          
	lcd_fb5.bits.bit16 =  lcd_num_up[3] & 0x01;		   			// 10 a
	lcd_fb5.bits.bit17 = (lcd_num_up[3] >> 1) & 0x01;		   	// 10 b
	lcd_fb5.bits.bit20 = (lcd_num_up[3] >> 2) & 0x01;		   	// 10 c
	lcd_fb5.bits.bit22 = (lcd_num_up[3] >> 3) & 0x01;		   	// 10 d
	lcd_fb5.bits.bit21 = (lcd_num_up[3] >> 4) & 0x01;		   	// 10 e
	lcd_fb5.bits.bit18 = (lcd_num_up[3] >> 5) & 0x01;		   	// 10 f
	lcd_fb5.bits.bit19 = (lcd_num_up[3] >> 6) & 0x01;		   	// 10 g
																   
	// 11                                                          
	lcd_fb5.bits.bit8 =  lcd_num_up[4] & 0x01;		   			// 11 a
	lcd_fb5.bits.bit9 = (lcd_num_up[4] >> 1) & 0x01;		   	// 11 b	
	lcd_fb5.bits.bit12 = (lcd_num_up[4] >> 2) & 0x01;		   	// 11 c	
	lcd_fb5.bits.bit14 = (lcd_num_up[4] >> 3) & 0x01;		   	// 11 d	
	lcd_fb5.bits.bit13 = (lcd_num_up[4] >> 4) & 0x01;		   	// 11 e	
	lcd_fb5.bits.bit10 = (lcd_num_up[4] >> 5) & 0x01;		   	// 11 f	
	lcd_fb5.bits.bit11 = (lcd_num_up[4] >> 6) & 0x01;		   	// 11 g	
																   
	// 12                                                          
	lcd_fb4.bits.bit0 = lcd_num_up[5] & 0x01;		   			// 12 a
	lcd_fb5.bits.bit0 = (lcd_num_up[5] >> 1) & 0x01;		   	// 12 b
	lcd_fb5.bits.bit4 = (lcd_num_up[5] >> 2) & 0x01;		   	// 12 c
	lcd_fb5.bits.bit7 = (lcd_num_up[5] >> 3) & 0x01;		   	// 12 d
	lcd_fb5.bits.bit6 = (lcd_num_up[5] >> 4) & 0x01;		   	// 12 e
	lcd_fb5.bits.bit2 = (lcd_num_up[5] >> 5) & 0x01;		   	// 12 f
	lcd_fb5.bits.bit3 = (lcd_num_up[5] >> 6) & 0x01;		   	// 12 g
				
	// 13                                                          
	lcd_fb4.bits.bit24 = (lcd_num_up[6] ) & 0x01;		   		// 13 a
	lcd_fb4.bits.bit25 = (lcd_num_up[6] >> 1) & 0x01;		   	// 13 b
	lcd_fb4.bits.bit28 = (lcd_num_up[6] >> 2) & 0x01;		   	// 13 c
	lcd_fb4.bits.bit30 = (lcd_num_up[6] >> 3) & 0x01;		   	// 13 d
	lcd_fb4.bits.bit29 = (lcd_num_up[6] >> 4) & 0x01;		   	// 13 e
	lcd_fb4.bits.bit26 = (lcd_num_up[6] >> 5) & 0x01;		   	// 13 f
	lcd_fb4.bits.bit27 = (lcd_num_up[6] >> 6) & 0x01;		   	// 13 g
																   
	// 14                                                          
	lcd_fb4.bits.bit16 = (lcd_num_up[7] ) & 0x01;		   		// 14 a
	lcd_fb4.bits.bit17 = (lcd_num_up[7] >> 1) & 0x01;		   	// 14 b
	lcd_fb4.bits.bit20 = (lcd_num_up[7] >> 2) & 0x01;		   	// 14 c
	lcd_fb4.bits.bit22 = (lcd_num_up[7] >> 3) & 0x01;		   	// 14 d
	lcd_fb4.bits.bit21 = (lcd_num_up[7] >> 4) & 0x01;		   	// 14 e
	lcd_fb4.bits.bit18 = (lcd_num_up[7] >> 5) & 0x01;		   	// 14 f
	lcd_fb4.bits.bit19 = (lcd_num_up[7] >> 6) & 0x01;		   	// 14 g
	
	
	
																   
	// 最上排数字 从左往右                                         
	// 1                                             
	lcd_fb4.bits.bit7 = (lcd_num_down[0]) & 0x01;		   		// 1 a
	lcd_fb4.bits.bit6 = (lcd_num_down[0] >> 1) & 0x01;		   	// 1 b
	lcd_fb4.bits.bit3 = (lcd_num_down[0] >> 2) & 0x01;		   	// 1 c
	lcd_fb4.bits.bit1 = (lcd_num_down[0] >> 3) & 0x01;		   	// 1 d
	lcd_fb4.bits.bit2 = (lcd_num_down[0] >> 4) & 0x01;		   	// 1 e
	lcd_fb4.bits.bit5 = (lcd_num_down[0] >> 5) & 0x01;		   	// 1 f
	lcd_fb4.bits.bit4 = (lcd_num_down[0] >> 6) & 0x01;		   	// 1 g
																   
	// 2                                                           
	lcd_fb3.bits.bit31 = (lcd_num_down[1]) & 0x01;		   		// 2 a
	lcd_fb3.bits.bit30 = (lcd_num_down[1] >> 1) & 0x01;		   	// 2 b
	lcd_fb3.bits.bit27 = (lcd_num_down[1] >> 2) & 0x01;		   	// 2 c
	lcd_fb3.bits.bit25 = (lcd_num_down[1] >> 3) & 0x01;		   	// 2 d
	lcd_fb3.bits.bit26 = (lcd_num_down[1] >> 4) & 0x01;		   	// 2 e
	lcd_fb3.bits.bit29 = (lcd_num_down[1] >> 5) & 0x01;		   	// 2 f
	lcd_fb3.bits.bit28 = (lcd_num_down[1] >> 6) & 0x01;		   	// 2 g
																   
	// 3                                                  
	lcd_fb3.bits.bit23 = (lcd_num_down[2]) & 0x01;		   		// 3 a
	lcd_fb3.bits.bit22 = (lcd_num_down[2] >> 1) & 0x01;		   	// 3 b
	lcd_fb3.bits.bit19 = (lcd_num_down[2] >> 2) & 0x01;		   	// 3 c
	lcd_fb3.bits.bit17 = (lcd_num_down[2] >> 3) & 0x01;		   	// 3 d
	lcd_fb3.bits.bit18 = (lcd_num_down[2] >> 4) & 0x01;		   	// 3 e
	lcd_fb3.bits.bit21 = (lcd_num_down[2] >> 5) & 0x01;		   	// 3 f
	lcd_fb3.bits.bit20 = (lcd_num_down[2] >> 6) & 0x01;		   	// 3 g
	
	// 4                                           
	lcd_fb2.bits.bit31 = (lcd_num_down[3]) & 0x01;		   		// 4 a
	lcd_fb2.bits.bit30 = (lcd_num_down[3] >> 1) & 0x01;		   	// 4 b
	lcd_fb2.bits.bit27 = (lcd_num_down[3] >> 2) & 0x01;		   	// 4 c
	lcd_fb2.bits.bit25 = (lcd_num_down[3] >> 3) & 0x01;		   	// 4 d
	lcd_fb2.bits.bit26 = (lcd_num_down[3] >> 4) & 0x01;		   	// 4 e
	lcd_fb2.bits.bit29 = (lcd_num_down[3] >> 5) & 0x01;		   	// 4 f
	lcd_fb2.bits.bit28 = (lcd_num_down[3] >> 6) & 0x01;		   	// 4 g
	
	// 5                                        
	lcd_fb2.bits.bit23 = (lcd_num_down[4]) & 0x01;		   		// 5 a
	lcd_fb2.bits.bit22 = (lcd_num_down[4] >> 1) & 0x01;		   	// 5 b
	lcd_fb2.bits.bit19 = (lcd_num_down[4] >> 2) & 0x01;		   	// 5 c
	lcd_fb2.bits.bit17 = (lcd_num_down[4] >> 3) & 0x01;		   	// 5 d
	lcd_fb2.bits.bit18 = (lcd_num_down[4] >> 4) & 0x01;		   	// 5 e	
	lcd_fb2.bits.bit21 = (lcd_num_down[4] >> 5) & 0x01;		   	// 5 f
	lcd_fb2.bits.bit20 = (lcd_num_down[4] >> 6) & 0x01;		   	// 5 g
	
					
	// 6
	lcd_fb6.bits.bit16 = (lcd_num_down[5] ) & 0x01;		   		// 6 a
	lcd_fb6.bits.bit17 = (lcd_num_down[5] >> 1) & 0x01;		   	// 6 b
	lcd_fb6.bits.bit20 = (lcd_num_down[5] >> 2) & 0x01;		   	// 6 c	
	lcd_fb6.bits.bit22 = (lcd_num_down[5] >> 3) & 0x01;		   	// 6 d
	lcd_fb6.bits.bit21 = (lcd_num_down[5] >> 4) & 0x01;		   	// 6 e
	lcd_fb6.bits.bit18 = (lcd_num_down[5] >> 5) & 0x01;		   	// 6 f
	lcd_fb6.bits.bit19 = (lcd_num_down[5] >> 6) & 0x01;		   	// 6 g

	
	// 特殊符号		对照屏幕附件手册
	lcd_fb2.bits.bit0 = LCD_P24;		   			// S24
	lcd_fb2.bits.bit1 = LCD_P23;		   			// S23
	lcd_fb2.bits.bit2 = LCD_P22;		   			// S22
	lcd_fb2.bits.bit3 = LCD_P21;		   			// S21
	lcd_fb2.bits.bit4 = LCD_P20;		   			// S20
	lcd_fb2.bits.bit5 = LCD_P19;		   			// S19
	lcd_fb2.bits.bit6 = LCD_P18;		   			// S18
	lcd_fb2.bits.bit7 = LCD_P17;		   			// S17
														
	lcd_fb2.bits.bit11 = LCD_P13;					// S13
	lcd_fb2.bits.bit12 = LCD_P12;					// S12
	lcd_fb2.bits.bit13 = LCD_P14;					// S14
	lcd_fb2.bits.bit14 = LCD_P15;					// S15
	lcd_fb2.bits.bit15 = LCD_P16;					// S16

	lcd_fb2.bits.bit16 = LCD_P11;		   			// S11
	lcd_fb2.bits.bit24 = LCD_P10;		   			// S10
	lcd_fb3.bits.bit16 = LCD_P9;		   			// S9
	lcd_fb3.bits.bit24 = LCD_P8;		   			// S8
	
	lcd_fb4.bits.bit9 = LCD_P2;		   				// S2
	lcd_fb4.bits.bit10 = LCD_P4;		   			// S4
	lcd_fb4.bits.bit11 = LCD_P5;		   			// S5
	lcd_fb4.bits.bit12 = LCD_P7;		   			// S7
	lcd_fb4.bits.bit13 = LCD_P6;		   			// S6
	lcd_fb4.bits.bit14 = LCD_P5;		   			// S3
	lcd_fb4.bits.bit15 = LCD_P1;		   			// S1
	
	lcd_fb8.bits.bit25 = LCD_P28;					// S28
	lcd_fb8.bits.bit26 = LCD_P29;					// S29
	lcd_fb8.bits.bit27 = LCD_P30;					// S30
	lcd_fb8.bits.bit28 = LCD_P31;					// S31
	lcd_fb8.bits.bit29 = LCD_P34;					// S34
	lcd_fb8.bits.bit30 = LCD_P37;					// S37
	lcd_fb8.bits.bit31 = LCD_P50;					// S50
	
	lcd_fb8.bits.bit17 = LCD_P27;					// S27
	lcd_fb8.bits.bit18 = LCD_P26;					// S26
	lcd_fb8.bits.bit19 = LCD_P25;					// S25
	lcd_fb8.bits.bit20 = LCD_P32;					// S32
	lcd_fb8.bits.bit21 = LCD_P35;					// S35
	lcd_fb8.bits.bit22 = LCD_P38;					// S38
	lcd_fb8.bits.bit23 = LCD_P46;					// S46
	
	lcd_fb6.bits.bit26 = LCD_P41;					// S41
	lcd_fb6.bits.bit27 = LCD_P40;					// S40
	lcd_fb6.bits.bit28 = LCD_P33;					// S33
	lcd_fb6.bits.bit29 = LCD_P36;					// S36
	lcd_fb6.bits.bit30 = LCD_P39;					// S39
	lcd_fb6.bits.bit31 = LCD_P45;					// S45

	lcd_fb6.bits.bit23 = LCD_P42;		   			// S42
	lcd_fb6.bits.bit15 = LCD_P43;		   			// S43
	lcd_fb6.bits.bit7 =  LCD_P44;		   			// S44
	lcd_fb5.bits.bit23 = LCD_P48;		   			// S48
	lcd_fb5.bits.bit15 = LCD_P49;		   			// S49
	lcd_fb4.bits.bit31 = LCD_P51;		   			// S51
	lcd_fb4.bits.bit23 = LCD_P47;		   			// S47
	
	lcd_fb5.bits.bit25 = LCD_CL1;		   			// 9 h
	lcd_fb5.bits.bit29 = LCD_CL1;		   			// 9 j	
	lcd_fb5.bits.bit1 = LCD_CL1;		   			// 12 h
	lcd_fb5.bits.bit5 = LCD_CL1;		   			// 12 j
}


uint8_t terminal_cover_flag = 1; //execute清除标志位
uint8_t top_cover_flag = 1; //execute清除标志位
static int bit_flag = 0;//下标闪烁标志

//void screen_display_icon_init(void)
//{
//    lcd_fb6.bits.bit19 = 0;  //S25
//    lcd_fb6.bits.bit18 = 0;  //S26
//    lcd_fb6.bits.bit17 = 0;  //S27
//    lcd_fb6.bits.bit25 = 0;  //S28
//    lcd_fb6.bits.bit26 = 0;  //S29
//    lcd_fb6.bits.bit27 = 0;  //S30
//    lcd_fb6.bits.bit28 = 0;  //S31
//    lcd_fb6.bits.bit20 = 0;  //S32
//    lcd_fb6.bits.bit12 = 0;  //S33
//    lcd_fb6.bits.bit29 = 0;  //S34
//    lcd_fb6.bits.bit21 = 0;  //S35
//    lcd_fb6.bits.bit13 = 0;  //S36
//    lcd_fb6.bits.bit30 = 0;  //S37
//    lcd_fb6.bits.bit22 = 0;  //S38
//    lcd_fb6.bits.bit14 = 0;  //S39
//    lcd_fb6.bits.bit7  = 0;  //S42  退出编程模式
//}

//低功耗模式下屏幕图标状态
void screen_display_lowpower_icon(uint8_t type)
{
    if(SLEEP_STATUS == type)
    {
        //uncap_scan();//检测按键状态
        //key_status_scan();//检测开盖按键状态
        if(MainData.production_mode == 1) //生产模式下
        {
            LCD_P43 = top_isopen;//S43 -top
            LCD_P44 = terminal_isopen;//S44 -terminal
            LCD_P7 = 1;  //S7  生产模式图标常亮
        }
        else
        {
            LCD_P7 = 0;  //S7  生产模式图标熄灭

            //开盖状态常亮显示
            if(lcd_top_open_flag == 1)
            {
                LCD_P43 = 1;//S43
            }
            else
            {
                LCD_P43 = 0;//S43
            }

            if(lcd_terminal_open_flag == 1)
            {
                LCD_P44 = 1;//S44
            }
            else
            {
                LCD_P44 = 0;//S44
            }
        }


        //电池状态检测
        if (battery_icon_flag == 1)  //电池欠压
        {
            LCD_P12 = 1;  //S12
        }
        else
        {
            LCD_P12 = 0;  //S12
        }

        //消除缺相显示
        LCD_P47 = 0;//S47
        //消除旁路显示
        LCD_P45 = 0;  //S45
        //消除反向显示
        LCD_P46 = 0;  //S46
        //清除屏幕坐标
        LCD_P2 = 0;  //S2
        LCD_P3 = 0;  //S3
        LCD_P4 = 0;  //S4
        LCD_P5 = 0;  //S5
        LCD_P6 = 0;  //S6
        LCD_P41 = 0;  //S41
        LCD_P1 = 0;  //S1
        LCD_P13 = 0;  //S13

        //清除电压电流
        LCD_P25 = 0; // S25
		LCD_P26 = 0; // S26
		LCD_P27 = 0; // S27
		LCD_P28 = 0; // S28
		LCD_P29 = 0; // S29
		LCD_P30 = 0; // S30
		LCD_P31 = 0; // S31
		LCD_P32 = 0; // S32
		LCD_P33 = 0; // S33
		LCD_P34 = 0; // S34
		LCD_P35 = 0; // S35
		LCD_P36 = 0; // S36
		LCD_P37 = 0; // S37
		LCD_P38 = 0; // S38
		LCD_P39 = 0; // S39
		
        //ALT键清除
        LCD_P42 = 0;  //S42
        //厂内模式清除
        LCD_P40 = 0;  //S40
    }
}

void screen_display_icon(void)
{
    if(MainData.production_mode == 1) //生产模式下
    {
		LCD_P7 = 1;//S7  生产模式图标常亮
    }
    else
    {
		LCD_P7 = 0;//S7  生产模式图标常亮
    }

    //相位方向判断，相位判断
    if (only_APhy_flag == 1)
    {
        if (em_register.A_phase_power.am_diretct == 1)    // A相正向
        {
			LCD_P31 = 0; // S31
			LCD_P32 = 1; // S32
			LCD_P33 = 1; // S33
        }
        else if (em_register.A_phase_power.am_diretct == 0)      // A相反向
        {
			LCD_P31 = 1; // S31
			LCD_P32 = 1; // S32
			LCD_P33 = 0; // S33		
        }
        else
        {
			LCD_P31 = 0; // S31
			LCD_P32 = 0; // S32
			LCD_P33 = 0; // S33		
		}
    }
    else
    {
		LCD_P31 = 0; // S31
		LCD_P32 = 0; // S32
		LCD_P33 = 0; // S33		
    }

    if (only_BPhy_flag == 1)
    {
        if (em_register.B_phase_power.am_diretct == 1)    // B相正向
        {
			LCD_P34 = 0; // S34
			LCD_P35 = 1; // S35
			LCD_P36 = 1; // S36
		}
        else if (em_register.B_phase_power.am_diretct == 0)      // B相反向
        {
			LCD_P34 = 1; // S34
			LCD_P35 = 1; // S35
			LCD_P36 = 0; // S36
        }
        else
        {
			LCD_P34 = 0; // S34
			LCD_P35 = 0; // S35
			LCD_P36 = 0; // S36
        }
    }
    else
    {
		LCD_P34 = 0; // S34
		LCD_P35 = 0; // S35
		LCD_P36 = 0; // S36
    }

    if (only_CPhy_flag == 1)
    {
        if (em_register.C_phase_power.am_diretct == 1)    // C相正向
        {
			LCD_P37 = 0; // S37
			LCD_P38 = 1; // S38
			LCD_P39 = 1; // S39
        }
        else if (em_register.C_phase_power.am_diretct == 0)      // C相反向
        {
			LCD_P37 = 1; // S37
			LCD_P38 = 1; // S38
			LCD_P39 = 0; // S39
		}
        else
        {
			LCD_P37 = 0; // S37
			LCD_P38 = 0; // S38
			LCD_P39 = 0; // S39
        }
    }
    else
    {
		LCD_P37 = 0; // S37
		LCD_P38 = 0; // S38
		LCD_P39 = 0; // S39
    }

    if(em_phase_1ms == 0)
    {
        bit_flag = bit_flag == 1 ? 0 : 1; //闪烁标记

        // 上盖开盖图标闪烁
        if (lcd_top_open_flag == 1)
        {
            LCD_P43 = bit_flag;//S43
        }
        else
        {
            LCD_P43 = 0;//S43
        }

        // 终端盖开盖图标闪烁
        if (lcd_terminal_open_flag == 1)
        {
            LCD_P44 = bit_flag;//S44
        }
        else
        {
            LCD_P44 = 0;//S44
        }

        //旁路
        if (bypass_detection_flag == 1)
        {
            LCD_P45 = bit_flag;  //S45
        }
        else
        {
            LCD_P45 = 0;  //S45
        }

        //反向标记显示
        if (only_APhy_flag == 1 || only_BPhy_flag == 1 || only_CPhy_flag == 1)
        {
            //有一项出现反向则标记
            if ((em_register.A_phase_power.am_diretct == 0 && only_APhy_flag == 1) || (em_register.B_phase_power.am_diretct == 0 && only_BPhy_flag == 1) || (em_register.C_phase_power.am_diretct == 0 && only_CPhy_flag == 1))
            {
                LCD_P46 = bit_flag ;
            }
            else
            {
                LCD_P46 = 0;  //S46
            }
        }
        else
        {
			LCD_P46 = 0;  //S46
        }

        //缺相标记
        if (only_APhy_flag == 0 || only_BPhy_flag == 0 || only_CPhy_flag == 0) //缺相
        {
            LCD_P47 = bit_flag;//S47
        }
        else
        {
            LCD_P47 = 0;//S47
        }

        em_phase_1ms = 1000;
    }

    //电压判断
    if(EM_VALUE.A_Phase_parameter.Va > 0)
    {
        LCD_P25 = 1;  // S25
    }
    else
    {
        LCD_P25 = 0;  // S25
    }

    if(EM_VALUE.B_Phase_parameter.Vb > 0)
    {
        LCD_P26 = 1;  //S26
    }
    else
    {
        LCD_P26 = 0;  //S26
    }

    if(EM_VALUE.C_Phase_parameter.Vc > 0)
    {
        LCD_P27 = 1;  //S27
    }
    else
    {
        LCD_P27 = 0;  //S27
    }

    //电流判断
    if((int32_t)(EM_VALUE.A_Phase_parameter.Ia * 1000) >= 20)
    {
        LCD_P30 = 1;  // S30
    }
    else
    {
        LCD_P30 = 0;  // S30
    }

    if((int32_t)(EM_VALUE.B_Phase_parameter.Ib * 1000) >= 20)
    {
        LCD_P29 = 1;  //S29
    }
    else
    {
        LCD_P29 = 0;  //S29
    }

    if((int32_t)(EM_VALUE.C_Phase_parameter.Ic * 1000) >= 20)
    {
        LCD_P28 = 1;  //S28
    }
    else
    {
        LCD_P28 = 0;  //S28
    }
}







uint8_t bypass_detection_flag = 0;
/**********************************************************************
**函数原型:	void 	LCD_DISPLAY(void)
**函数作用:	显示更新
**入口参数:	无
**出口参数:	无
**备    注: 无
************************************************************************/
void LCD_DISPLAY()
{
    segment_select();
    LCD->FB[2] = lcd_fb2.ul;
    LCD->FB[3] = lcd_fb3.ul;
    LCD->FB[4] = lcd_fb4.ul;
    LCD->FB[5] = lcd_fb5.ul;
    LCD->FB[6] = lcd_fb6.ul;
	LCD->FB[8] = lcd_fb8.ul;
}

//背光处理
void LCD_backlight(void)
{
    // 正常上电时， 背光常亮
    if (SLEEP_STATUS == 0 && METER_TEMP_WAKE_UP_FLAG == 0)
    {
        LCD_BL(1);
    }
    else
    {
        LCD_BL(0);
    }
}

//	//ADK初始化
//	void clear_adk_checkmater_init(void)
//	{
//
////		  LCD_Clean();
////      Delay_ms(1000); // Optional delay after clearing
//		  WDT_Clear();
//			Down_Character_Reload_up("U1.00.01");
//		  LCD_DISPLAY();
//      uw_Delay_page_1ms =1000;
//
//	}

//初始化
void clear_measure_para_show(uint8_t type)
{

    if(type == 0) //计量初始化
    {
        Down_Character_Reload_up("CLR-0001");
    }
    else if(type == 1)  //上电初始化
    {
        Down_Character_Reload_up("CLR-0000");
    }
    else if(type == 2)  //ADK初始化
    {
        Down_Character_Reload_up("U1.00.01");
    }
    else if(type == 3)  //显示错误
    {
        Down_Character_Reload_up("ERR-0001");
    }
    else if(type == 4)  //初始化状态
    {
        Down_Character_Reload_up("ERR-0002");
    }
    else if(type == 5)  //事件清除
    {
        Down_Character_Reload_up("CLR-0003");
    }

    // 刷新寄存器显示
    if(uw_Delay_lcd_1ms == 0)
    {
        uw_Delay_lcd_1ms = 20;
        LCD_DISPLAY();
    }

    uw_Delay_page_1ms = 1000;

}


void clear_show(void)
{
//		  LCD_Clean();
//		   Delay_ms(1000);
//		WDT_Clear();
    for (int i = 1; i <= 4; i++)
    {
        char buffer[10] = {0};
        snprintf(buffer, sizeof(buffer), "CLR-%04d", i);
        Down_Character_Reload_up(buffer);
        LCD_DISPLAY();
        WDT_Clear();
        // Delay for 1 second (1000 milliseconds)
        Delay_ms(1000);
    }

}


//	void clear_show(void)
//	{
//		  Down_Character_Reload_up("CLR-0001");
//		  LCD_DISPLAY();
//      uw_Delay_page_1ms =1000;
//
//	}



//UI角度
void LCD_special(void)
{
    //if (SLEEP_STATUS == 0 && METER_TEMP_WAKE_UP_FLAG == 0) {
	LCD_P41 = 1;	//S41 费率图标
	LCD_P1 = 1;		//S1-坐标系
	
//    lcd_fb6.bits.bit10 = 1;  
//    lcd_fb3.bits.bit31 = 1;  

    if (three_phase_angle_flag == 1)   //[0-90]
    {
		LCD_P2 = 0;  //S2
		LCD_P3 = 1;  //S3
		LCD_P4 = 0;  //S4
		LCD_P5 = 0;  //S5
    }
    else if (three_phase_angle_flag == 2)     //[90-180]
    {
		LCD_P2 = 1;  //S2
		LCD_P3 = 0;  //S3
		LCD_P4 = 0;  //S4
		LCD_P5 = 0;  //S5
    }
    else if (three_phase_angle_flag == 3)     //[0~ -90]
    {
		LCD_P2 = 0;  //S2
		LCD_P3 = 0;  //S3
		LCD_P4 = 1;  //S4
		LCD_P5 = 0;  //S5		
    }
    else if (three_phase_angle_flag == 4)     //[-180 ~ -90]
    {
		LCD_P2 = 0;  //S2
		LCD_P3 = 0;  //S3
		LCD_P4 = 0;  //S4
		LCD_P5 = 1;  //S5		
    }
    else
    {
        if (SLEEP_STATUS == 0 && METER_TEMP_WAKE_UP_FLAG == 0)
        {
			LCD_P2 = 0;  //S2
			LCD_P3 = 1;  //S3
			LCD_P4 = 0;  //S4
			LCD_P5 = 0;  //S5
        }
        else
        {
			LCD_P2 = 0;   //S2
			LCD_P3 = 0;   //S3
			LCD_P4 = 0;   //S4
			LCD_P5 = 0;   //S5
			LCD_P41 = 0;   //S41 费率图标
			LCD_P1 = 0;   //S1-坐标系
			LCD_P6 = 0;  //S6
			LCD_P12 = 0;  //S12
			LCD_P13 = 0;  //S13

			write_role = 0;
        }
    }

    //}
//if (SLEEP_STATUS == 0 && METER_TEMP_WAKE_UP_FLAG == 0)
//{
    if (clock_icon_flag == 1 || clock_icon_data_flag == 1)
    {
		clock_icon_data_flag = 0;
		LCD_P6 = 1;
//        lcd_fb3.bits.bit29 = 1;  //S6
    }
    else
    {
		LCD_P6 = 0;
//        lcd_fb3.bits.bit29 = 0;  //S6
    }

    if (battery_icon_flag == 1)  //电池欠压
    {
		LCD_P12 = 1;
//        lcd_fb2.bits.bit12 = 1;  //S12
    }
    else
    {
		LCD_P12 = 0;
//        lcd_fb2.bits.bit12 = 0;  //S12
    }

    if (power_factor_icon_flag == 1)
    {
		LCD_P13 = 1;
//        lcd_fb2.bits.bit11 = 1;  //S13
    }
    else
    {
		LCD_P13 = 0;
//        lcd_fb2.bits.bit11 = 0;  //S13
    }
    if (EM_SPECIAL.changnei == 1)
    {
		LCD_P40 = 1;
//        lcd_fb6.bits.bit11 = 1;  //S40
    }
    else
    {
		LCD_P40 = 0;
//        lcd_fb6.bits.bit11 = 0;  //S40
    }

    if (uw_Delay_communicate_1ms == 0)
    {
        MainData.communicate = 0;
		LCD_P7 = 0;
//        lcd_fb3.bits.bit28 = 0;
    }
    else
    {
        MainData.communicate = 1;
		LCD_P7 = 1;
//        lcd_fb3.bits.bit28 = 1;
    }

    if(write_role == 1)
    {
		LCD_P42 = 1;
//        lcd_fb6.bits.bit7 = 1;  //S42  编程模式ALT
    }
    else
    {
		LCD_P42 = 0;
//        lcd_fb6.bits.bit7 = 0;  //S42  退出编程模式
    }


}

