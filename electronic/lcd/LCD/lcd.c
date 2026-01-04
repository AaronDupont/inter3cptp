/*****************************************************************************************************
****公司名称：■无锡中仪智能科技有限公司
****文件名称：■lcd.c
****摘    要：■显示模块
******************************************************************************************************/
#include "main.h"
INT32UBIT lcd_status; // lcd 屏幕显示标记状态
INT32UBIT lcd_fb1 = {0};
INT32UBIT lcd_fb2 = {0};
INT32UBIT lcd_fb5 = {0};
INT32UBIT lcd_fb6 = {0};
INT32UBIT lcd_fb7 = {0};
INT32UBIT lcd_fb8 = {0};

INT32UBIT lcd_icon = {0};
INT32UBIT lcd_icon1 = {0};
uint8_t lcd_num_up[7] = {0};	// 上排六位数字
uint8_t lcd_num_down[8] = {0};	// 下排八位数字


/*************************字库 7管********************************/
const uint8_t ziku_lib[] =
{
    /****************** 0  ~   9*************************/
    0x3f, 0x06, 0x5b, 0x4f, 0x66, 0x6d, 0x7d, 0x07, 0x7f, 0x6f,
    /****************** A  ~   Z*************************/
    0x77, 0x7c, 0x39, 0x5e, 0x79, 0x71, 0x3d, 0x76, 0x0f, 0x0e,
    0x75, 0x38, 0x37, 0x54, 0x5c, 0x73, 0x67, 0x31, 0x6D, 0x78,
    0x3e, 0x1c, 0x7e, 0x64, 0x6e, 0x59,
    0x40 //"-"
};

/* COMx IO */
const LCD_COMIO lcd_com[] =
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
const LCD_COMIO lcd_seg[] =
{
    /**************************/
    /*  SEG  |  GPIO  |  Pin  */
    {&GPIOD->OEN, GPIO_Pin_8},		/*	8		D		8 	*/
    {&GPIOD->OEN, GPIO_Pin_9},		/*	9		D		7 	*/
    {&GPIOD->OEN, GPIO_Pin_10},		/*	10		D		6 	*/
	
    {&GPIOD->OEN, GPIO_Pin_11},		/*	11		D		15	*/
    {&GPIOD->OEN, GPIO_Pin_12},		/*	12		D		14	*/
    {&GPIOD->OEN, GPIO_Pin_13},		/*	13		D		13	*/
    {&GPIOD->OEN, GPIO_Pin_14},		/*	14		D		12	*/
    {&GPIOD->OEN, GPIO_Pin_15},		/*	15		D		11	*/

    {&GPIOC->OEN, GPIO_Pin_6},		/*	9 		C       6	*/
    {&GPIOC->OEN, GPIO_Pin_7},		/*	10		C       7	*/
    {&GPIOC->OEN, GPIO_Pin_8},		/*	11		C       8	*/
    {&GPIOC->OEN, GPIO_Pin_9},		/*	20		C       9	*/
    {&GPIOC->OEN, GPIO_Pin_10},		/*	21		C       10	*/
    {&GPIOC->OEN, GPIO_Pin_11},		/*	22		C       11	*/
    {&GPIOC->OEN, GPIO_Pin_12},		/*	23		C       12	*/
	
    {&GPIOC->OEN, GPIO_Pin_13},		/*	24		C       13	*/
    {&GPIOC->OEN, GPIO_Pin_14},		/*	25		C       14	*/
    {&GPIOC->OEN, GPIO_Pin_15},		/*	26		C       15	*/

    {&GPIOE->OEN, GPIO_Pin_10},		/*	28		E       14	*/
    {&GPIOE->OEN, GPIO_Pin_11},		/*	29		E       15	*/

};
/**********************************************************************
**函数原型:	uint64_t  hextobcd_lcd(uint32_t num)
**函数作用:	滴答定时器1ms中断
**入口参数:	uint32_t num
**出口参数:	uint64_t NUM.ulul
**备    注: hex转bcd码
************************************************************************/
uint64_t hextobcd_lcd(uint32_t num)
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
    LCD_IOInitType lcd_IOInitType;
    uint32_t tmp0, tmp1;
    uint16_t tmp2;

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

    tmp0 = BIT4 | BIT5 | BIT6 | BIT7 | BIT8 | BIT9 | BIT10 | BIT11 | BIT22 | BIT23 | BIT24 | BIT25 | BIT26 | BIT27 | BIT28 | BIT29 |
           BIT30 | BIT31;
    tmp1 = BIT0 | BIT1;
    tmp2 = 0;
    /* Enable SEGs' function of IOs */
    //    LCD->SEGCTRL0 = tmp0;
    //    LCD->SEGCTRL1 = tmp1;
    //    LCD->SEGCTRL2 = tmp2;
    //    /* Enable LCD */
    //    LCD->CTRL |= LCD_CTRL_EN;
    lcd_IOInitType.COMMode = LCD_TYPE_8COM;
    lcd_IOInitType.SegCtrl0 = tmp0;
    lcd_IOInitType.SegCtrl1 = tmp1;
    lcd_IOInitType.SegCtrl2 = tmp2;
    LCD_Cmd(&lcd_IOInitType, ENABLE);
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
    LCD_InitStruct.Type = LCD_COM_Type;
    LCD_Init(&LCD_InitStruct);
    LCD_Clean(); // 清屏
	
	LCD_FULL();
	LCD_DISPLAY();
    /* Enable LCD, configure LCD COMs and SEGs IO(disable I/O) */
    LCD_IO_INIT(); // lcd io引脚初始化
    LCD_BiasModeConfig(LCD_BMODE_DIV4);
    LCD_VoltageConfig(LCD_VOL_INC300MV);
    // 背光初始化gpio
    GPIO_InitStruct.GPIO_Mode = GPIO_MODE_OUTPUT_CMOS;
    GPIO_InitStruct.GPIO_Pin = LCD_BL_GPIO_PIN;
    GPIOBToF_Init(LCD_BL_GPIO, &GPIO_InitStruct);
	LCD_BL(1);
    // 全显 1s
    Lcd_disp_mode = LCD_FULL_DISP;            // 显示模式初始为到全显模式
    gui_lcd_Event |= FLAG_LCD_FULL_DISP_BIT; // 控制全显标记
	METER_LCD_FULL_FLAG = 1;					// 全显标记置位
	uw_Delay_lcd_full_end_1ms = 2000;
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
    LCD_InitStruct.Type = LCD_COM_Type;
    LCD_Init(&LCD_InitStruct);
    LCD_Clean();
    LCD_IO_INIT();
    LCD_BiasModeConfig(LCD_BMODE_DIV4);
	LCD_VoltageConfig(LCD_VOL_INC300MV);

    // 背光初始化
    GPIO_InitStruct.GPIO_Mode = GPIO_MODE_OUTPUT_CMOS;
    GPIO_InitStruct.GPIO_Pin = LCD_BL_GPIO_PIN;
    GPIOBToF_Init(LCD_BL_GPIO, &GPIO_InitStruct);
    Menu_Index = LCD_LIST1_ACTIVE_ENERGY_TOTAL;
	
	
	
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
	lcd_icon1.ul = 0;
    memset(lcd_num_up, 0x00, sizeof(lcd_num_up));
    memset(lcd_num_down, 0x00, sizeof(lcd_num_down));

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
    lcd_icon.ul = 0xffffffff;
	lcd_icon1.ul = 0xffffffff;
    memset(lcd_num_up, 0xFF, sizeof(lcd_num_up));
    memset(lcd_num_down, 0xFF, sizeof(lcd_num_down));
}

/**********************************************************************
**函数原型:	void Down_Character_Reload_up(const char *format, ...)
**函数作用:	lcd1~6  数字位显示
**入口参数:	const char *format, ...    不定长字符串
**出口参数:	无
**备    注: lcd上排数字显示更新
************************************************************************/
void Down_Character_Reload_up(const char *format, ...)
{
    char LCD_buf[11] = {0};							// 要显示的全部数据信息 
    char LCD_data_buf[6] = {0};						// 只存放数字的缓存
    uint8_t len = 0;								// 输入的总长度
    uint8_t LCD_buf_len = 0;						// 输入数字的长度
    uint8_t count = 0;								// 确定小数点位置
    memset(lcd_num_up, 0, sizeof(lcd_num_up));		// 清空下排显示
	// 小数点清空
    LCD_P8 = 0;
    LCD_P9 = 0;
    LCD_P10 = 0;
    LCD_P11 = 0;
	// 按照格式 将要显示的数据存入LCD_BUF
    va_list args;
    va_start(args, format);
	len = vsnprintf(LCD_buf, sizeof(LCD_buf) + 1, format, args);
	// 遍历输入的信息
	// 区分小数点和数字
    for (uint8_t i = 0; i < len; i++)
    {
		// 是小数点并确定位置
        if (LCD_buf[i] == '.')
        {
            if (count == 1)
            {
                LCD_P8 = 1;
            }
            else if (count == 2)
            {
                LCD_P9 = 1;
            }
            else if (count == 3)
            {
                LCD_P10 = 1;
            }
            else if (count == 4)
            {
                LCD_P11 = 1;
            }
        }
		// 是数字存放到数字缓存中
        else
        {
            count++;
            LCD_data_buf[LCD_buf_len] = LCD_buf[i];
            LCD_buf_len++;
        }
    }
	// 遍历输入数字的长度,找到对应的字库
    for (uint8_t j = 0; j < LCD_buf_len; j++)
    {
        if (LCD_data_buf[j] >= 0x30 && LCD_data_buf[j] <= 0x39)
        {
            lcd_num_up[j] = ziku_lib[LCD_data_buf[j] - 0x30];
        }
        else if (LCD_data_buf[j] >= 0x61 && LCD_data_buf[j] <= 0x7A)
        {
            lcd_num_up[j] = ziku_lib[LCD_data_buf[j] - 0x57];
        }
        else if (LCD_data_buf[j] >= 0x41 && LCD_data_buf[j] <= 0x5A)
        {
            lcd_num_up[j] = ziku_lib[LCD_data_buf[j] - 0x37];
        }
        else
        {
            lcd_num_up[j] = 0;
        }
    }
	
	//根据Tariff的值选择相应的字符
	LCD_P41 = 1;
	lcd_num_up[5] = ziku_lib[current_rate];
	
    va_end(args);
}

/**********************************************************************
**函数原型:	void Down_Character_Reload_down(const char *format, ...)
**函数作用:	lcd7~14  数字位显示
**入口参数:	const char *format, ...    不定长字符串
**出口参数:	无
**备    注: lcd下排数字显示更新
************************************************************************/
void Down_Character_Reload_down(const char *format, ...)
{
    char LCD_buf[10] = {0};							// 要显示的全部数据信息 
    char LCD_buf_1[10] = {0};						// 特殊符号缓存
    char LCD_data_buf[8] = {0};						// 数字缓存
    uint8_t len = 0;								// 输入的总长度
    uint8_t LCD_buf_1_len = 0;						// 特殊符号长度
    uint8_t LCD_buf_len = 0;						// 数字长度
	memset(lcd_num_down, 0, sizeof(lcd_num_down));	// 清空显示
	// 清空小数点和冒号
    LCD_P48 = 0;
    LCD_P49 = 0;
    LCD_P50 = 0;
    LCD_P51 = 0;
    LCD_mh1 = 0;
    LCD_mh2 = 0;	
	// 按照格式,将要显示的数据存入LCD_BUF
    va_list args;
    va_start(args, format);
    len = vsnprintf(LCD_buf, sizeof(LCD_buf) + 1, format, args);
	// 限制长度
    if (len > 11)
    {
        len = 11;
    }
    LCD_buf_1_len = len - 1;

	// 遍历输入的信息
	// 区分小数点和数字,并存入不同的缓存中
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
	
	// 确定小数点位置
	// 一位小数
	if (LCD_buf_1[1] == '.')
	{
		LCD_P51 = 1;
	}
	// 两位小数
	else if (LCD_buf_1[2] == '.')
	{
		LCD_P50 = 1;
		// 是日期
		if (LCD_buf_1[5] == '.')
		{
			LCD_P48 = 1;
		}
	}
	// 四位小数
	else if (LCD_buf_1[4] == '.')
	{
		LCD_P48 = 1;
	}
	// 时间
	else if (LCD_buf_1[2] == ':')
	{
		LCD_mh1 = 1;
		LCD_mh2 = 1;
		
		for (uint8_t j = 0; j < LCD_buf_len; j++)
		{
			if(j == 0 || j == 1)
			{
				if (LCD_data_buf[j] >= 0x30 && LCD_data_buf[j] <= 0x39)
				{
					lcd_num_down[j + (8 - LCD_buf_len - 2)] = ziku_lib[LCD_data_buf[j] - 0x30];
				}
				else if (LCD_data_buf[j] >= 0x61 && LCD_data_buf[j] <= 0x7A)
				{
					lcd_num_down[j + (8 - LCD_buf_len)] = ziku_lib[LCD_data_buf[j] - 0x57];
				}
				else if (LCD_data_buf[j] >= 0x41 && LCD_data_buf[j] <= 0x5A)
				{
					lcd_num_down[j + (8 - LCD_buf_len)] = ziku_lib[LCD_data_buf[j] - 0x37];
				}
				else if (LCD_data_buf[j] == 0x2D)
				{
					lcd_num_down[j + (8 - LCD_buf_len)] = ziku_lib[36];
				}
				else
				{
					lcd_num_down[j + (8 - LCD_buf_len)] = 0;
				}
			}
			else if(j == 2 || j == 3)
			{
				if (LCD_data_buf[j] >= 0x30 && LCD_data_buf[j] <= 0x39)
				{
					lcd_num_down[j + (8 - LCD_buf_len) -1] = ziku_lib[LCD_data_buf[j] - 0x30];
				}
				else if (LCD_data_buf[j] >= 0x61 && LCD_data_buf[j] <= 0x7A)
				{
					lcd_num_down[j + (8 - LCD_buf_len)] = ziku_lib[LCD_data_buf[j] - 0x57];
				}
				else if (LCD_data_buf[j] >= 0x41 && LCD_data_buf[j] <= 0x5A)
				{
					lcd_num_down[j + (8 - LCD_buf_len)] = ziku_lib[LCD_data_buf[j] - 0x37];
				}
				else if (LCD_data_buf[j] == 0x2D)
				{
					lcd_num_down[j + (8 - LCD_buf_len)] = ziku_lib[36];
				}
				else
				{
					lcd_num_down[j + (8 - LCD_buf_len)] = 0;
				}
			}
			else if(j == 4 || j == 5)
			{
				if (LCD_data_buf[j] >= 0x30 && LCD_data_buf[j] <= 0x39)
				{
					lcd_num_down[j + (8 - LCD_buf_len)] = ziku_lib[LCD_data_buf[j] - 0x30];
				}
				else if (LCD_data_buf[j] >= 0x61 && LCD_data_buf[j] <= 0x7A)
				{
					lcd_num_down[j + (8 - LCD_buf_len)] = ziku_lib[LCD_data_buf[j] - 0x57];
				}
				else if (LCD_data_buf[j] >= 0x41 && LCD_data_buf[j] <= 0x5A)
				{
					lcd_num_down[j + (8 - LCD_buf_len)] = ziku_lib[LCD_data_buf[j] - 0x37];
				}
				else if (LCD_data_buf[j] == 0x2D)
				{
					lcd_num_down[j + (8 - LCD_buf_len)] = ziku_lib[36];
				}
				else
				{
					lcd_num_down[j + (8 - LCD_buf_len)] = 0;
				}
			}
		}
		va_end(args);
		return;
	}
	
	
	
	// 遍历输入数字的长度,找到对应的字库
    for (uint8_t j = 0; j < LCD_buf_len; j++)
    {
        if (LCD_data_buf[j] >= 0x30 && LCD_data_buf[j] <= 0x39)
        {
            lcd_num_down[j + (8 - LCD_buf_len)] = ziku_lib[LCD_data_buf[j] - 0x30];
        }
        else if (LCD_data_buf[j] >= 0x61 && LCD_data_buf[j] <= 0x7A)
        {
            lcd_num_down[j + (8 - LCD_buf_len)] = ziku_lib[LCD_data_buf[j] - 0x57];
        }
        else if (LCD_data_buf[j] >= 0x41 && LCD_data_buf[j] <= 0x5A)
        {
            lcd_num_down[j + (8 - LCD_buf_len)] = ziku_lib[LCD_data_buf[j] - 0x37];
        }
        else if (LCD_data_buf[j] == 0x2D)
        {
            lcd_num_down[j + (8 - LCD_buf_len)] = ziku_lib[36];
        }
        else
        {
            lcd_num_down[j + (8 - LCD_buf_len)] = 0;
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
        }
		else if (LCD_buf[i] == 'r')
		{
			LCD_P20 = 1;
		}
		else if (LCD_buf[i] == 'H')
		{
			LCD_P22 = 1;
			LCD_P23 = 1;
		}
        else if (LCD_buf[i] == 'R' || LCD_buf[i] == 'r')
        {
            LCD_P20 = 1;
        }
        else if (LCD_buf[i] == 'A' || LCD_buf[i] == 'a')
        {
            LCD_P18 = 1;
            LCD_P19 = 1;
        }
        else if (LCD_buf[i] == 'k' || LCD_buf[i] == 'K')
        {
            LCD_P15 = 1;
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
        }
		else if ( LCD_buf[i] == 'z' ||  LCD_buf[i] == 'Z')
		{
			LCD_P24 = 1;
		}
    }

    va_end(args);
}
/**********************************************************************
**函数原型:	void Down_Character_TIME_Reload(const char *format, ...)
**函数作用:	lcd 时间日期显示函数
**入口参数:	const char *format, ...    不定长字符串
**出口参数:	无
**备    注: lcd单位显示更新
************************************************************************/
void Down_Character_TIME_Reload(const char *format, ...)
{
    char LCD_buf[10] = {0};
    char LCD_buf_1[10] = {0};
    char LCD_data_buf[8] = {0};
    uint8_t len = 0;
    uint8_t LCD_buf_1_len = 0;
    uint8_t LCD_buf_len = 0;
    uint8_t dot_count = 0;
    memset(lcd_num_down, 0, sizeof(lcd_num_down));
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

    if (LCD_buf_1[2] == ':')
    {
		LCD_mh1 = 1;
		LCD_mh2 = 1;
    }

    // log_print2(0X05,"LCD_buf_len: %d", LCD_buf_len);
    for (uint8_t j = 0; j < LCD_buf_len; j++)
    {
        if(j == 0 || j == 1)
        {
            if (LCD_data_buf[j] >= 0x30 && LCD_data_buf[j] <= 0x39)
            {
                lcd_num_down[j + (8 - LCD_buf_len - 2)] = ziku_lib[LCD_data_buf[j] - 0x30];
            }
            else if (LCD_data_buf[j] >= 0x61 && LCD_data_buf[j] <= 0x7A)
            {
                lcd_num_down[j + (8 - LCD_buf_len)] = ziku_lib[LCD_data_buf[j] - 0x57];
            }
            else if (LCD_data_buf[j] >= 0x41 && LCD_data_buf[j] <= 0x5A)
            {
                lcd_num_down[j + (8 - LCD_buf_len)] = ziku_lib[LCD_data_buf[j] - 0x37];
            }
            else if (LCD_data_buf[j] == 0x2D)
            {
                lcd_num_down[j + (8 - LCD_buf_len)] = ziku_lib[36];
            }
            else
            {
                lcd_num_down[j + (8 - LCD_buf_len)] = 0;
            }
        }
        else if(j == 2 || j == 3)
        {
            if (LCD_data_buf[j] >= 0x30 && LCD_data_buf[j] <= 0x39)
            {
                lcd_num_down[j + (8 - LCD_buf_len) -1] = ziku_lib[LCD_data_buf[j] - 0x30];
            }
            else if (LCD_data_buf[j] >= 0x61 && LCD_data_buf[j] <= 0x7A)
            {
                lcd_num_down[j + (8 - LCD_buf_len)] = ziku_lib[LCD_data_buf[j] - 0x57];
            }
            else if (LCD_data_buf[j] >= 0x41 && LCD_data_buf[j] <= 0x5A)
            {
                lcd_num_down[j + (8 - LCD_buf_len)] = ziku_lib[LCD_data_buf[j] - 0x37];
            }
            else if (LCD_data_buf[j] == 0x2D)
            {
                lcd_num_down[j + (8 - LCD_buf_len)] = ziku_lib[36];
            }
            else
            {
                lcd_num_down[j + (8 - LCD_buf_len)] = 0;
            }
        }
        else if(j == 4 || j == 5)
        {
            if (LCD_data_buf[j] >= 0x30 && LCD_data_buf[j] <= 0x39)
            {
                lcd_num_down[j + (8 - LCD_buf_len)] = ziku_lib[LCD_data_buf[j] - 0x30];
            }
            else if (LCD_data_buf[j] >= 0x61 && LCD_data_buf[j] <= 0x7A)
            {
                lcd_num_down[j + (8 - LCD_buf_len)] = ziku_lib[LCD_data_buf[j] - 0x57];
            }
            else if (LCD_data_buf[j] >= 0x41 && LCD_data_buf[j] <= 0x5A)
            {
                lcd_num_down[j + (8 - LCD_buf_len)] = ziku_lib[LCD_data_buf[j] - 0x37];
            }
            else if (LCD_data_buf[j] == 0x2D)
            {
                lcd_num_down[j + (8 - LCD_buf_len)] = ziku_lib[36];
            }
            else
            {
                lcd_num_down[j + (8 - LCD_buf_len)] = 0;
            }
        }
    }
    va_end(args);
	
}
/**********************************************************************
**函数原型:	void Down_Character_Reload_up(int upNum)
**函数作用:	lcd上排 2位短代码数字位 数据更新
						场景一: 显示当前输入的键盘秘钥的个数
						场景二: 显示当前屏幕功能码
**入口参数:
**出口参数:	无
**备    注: lcd上排数字显示更新
************************************************************************/
void Down_2shortNum_Reload_up(int upNum)
{
    uint64_t bcd_num =  hextobcd_lcd(upNum);

    // 上排显示的数小于10
    if (upNum >= 0 && upNum < 10)
    {
        lcd_num_up[3] =  ziku_lib[0];	// 1. 短号码十位数 为0
        lcd_num_up[4] =  ziku_lib[upNum];
    }
    else  	// upNum >=10
    {
        lcd_num_up[3] =  ziku_lib[(uint8_t)(bcd_num >> 8)]; // 十位
        lcd_num_up[4] =  ziku_lib[(uint8_t) bcd_num]; // 个位
    }
}
/**********************************************************************
**函数原型:	void LCD_Clean_unit()
**函数作用:	lcd清除单位
**入口参数:	无
**出口参数:	无
**备    注: lcd清除单位
************************************************************************/
void LCD_Clean_unit()
{
	// 时钟、功率因数、通讯图标清除
	Common_LCD_Data.UpSpecial_Register_T.upspecial &= 0x4F;
	LCD_Show_special = LCD_SHOW_NONE;
	
	// 单位图标清空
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
	
	// 冒号小数点清除
	LCD_P48 = 0;	
	LCD_P49 = 0;	
	LCD_P50 = 0;	
	LCD_P51 = 0;	
	LCD_mh1 = 0;
	
	// OBIS清空,用于显示输入的Token长度个数
	Down_Character_Reload_up("");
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
    /***********************第一行数字*********************************/
    lcd_fb2.bits.bit23 = lcd_num_up[0] & 0x01;					// 1A
    lcd_fb2.bits.bit22 = (lcd_num_up[0] >> 1) & 0x01;			// 1B
    lcd_fb2.bits.bit19 = (lcd_num_up[0] >> 2) & 0x01;			// 1C
    lcd_fb2.bits.bit17 = (lcd_num_up[0] >> 3) & 0x01;			// 1D
    lcd_fb2.bits.bit18 = (lcd_num_up[0] >> 4) & 0x01;			// 1E
    lcd_fb2.bits.bit21 = (lcd_num_up[0] >> 5) & 0x01;			// 1F
    lcd_fb2.bits.bit20 = (lcd_num_up[0] >> 6) & 0x01;			// 1G

    lcd_fb2.bits.bit15 = lcd_num_up[1] & 0x01;					// 2A
    lcd_fb2.bits.bit14 = (lcd_num_up[1] >> 1) & 0x01;			// 2B
    lcd_fb2.bits.bit11 = (lcd_num_up[1] >> 2) & 0x01;			// 2C
    lcd_fb2.bits.bit9 = (lcd_num_up[1] >> 3) & 0x01;			// 2D
    lcd_fb2.bits.bit10 = (lcd_num_up[1] >> 4) & 0x01;			// 2E
    lcd_fb2.bits.bit13 = (lcd_num_up[1] >> 5) & 0x01;			// 2F
    lcd_fb2.bits.bit12 = (lcd_num_up[1] >> 6) & 0x01;			// 2G

    lcd_fb2.bits.bit7 = lcd_num_up[2] & 0x01;					// 3A
    lcd_fb2.bits.bit6 = (lcd_num_up[2] >> 1) & 0x01;			// 3B
    lcd_fb2.bits.bit3 = (lcd_num_up[2] >> 2) & 0x01;			// 3C
    lcd_fb2.bits.bit1 = (lcd_num_up[2] >> 3) & 0x01;			// 3D
    lcd_fb2.bits.bit2 = (lcd_num_up[2] >> 4) & 0x01;			// 3E
    lcd_fb2.bits.bit5 = (lcd_num_up[2] >> 5) & 0x01;			// 3F
    lcd_fb2.bits.bit4 = (lcd_num_up[2] >> 6) & 0x01;			// 3G

    lcd_fb1.bits.bit31 = lcd_num_up[3] & 0x01;					// 4A
    lcd_fb1.bits.bit30 = (lcd_num_up[3] >> 1) & 0x01;			// 4B
    lcd_fb1.bits.bit27 = (lcd_num_up[3] >> 2) & 0x01;			// 4C
    lcd_fb1.bits.bit25 = (lcd_num_up[3] >> 3) & 0x01;			// 4D
    lcd_fb1.bits.bit26 = (lcd_num_up[3] >> 4) & 0x01;			// 4E
    lcd_fb1.bits.bit29 = (lcd_num_up[3] >> 5) & 0x01;			// 4F
    lcd_fb1.bits.bit28 = (lcd_num_up[3] >> 6) & 0x01;			// 4G

    lcd_fb1.bits.bit23 = lcd_num_up[4] & 0x01;			// 5A
    lcd_fb1.bits.bit22 = (lcd_num_up[4] >> 1) & 0x01;			// 5B
    lcd_fb1.bits.bit19 = (lcd_num_up[4] >> 2) & 0x01;			// 5C
    lcd_fb1.bits.bit17 = (lcd_num_up[4] >> 3) & 0x01;			// 5D
    lcd_fb1.bits.bit18 = (lcd_num_up[4] >> 4) & 0x01;			// 5E
    lcd_fb1.bits.bit21 = (lcd_num_up[4] >> 5) & 0x01;			// 5F
    lcd_fb1.bits.bit20 = (lcd_num_up[4] >> 6) & 0x01;			// 5G

    lcd_fb6.bits.bit8 = lcd_num_up[5] & 0x01;			// 6A
    lcd_fb6.bits.bit9 = (lcd_num_up[5] >> 1) & 0x01;			// 6B
    lcd_fb6.bits.bit12 = (lcd_num_up[5] >> 2) & 0x01;			// 6C
    lcd_fb6.bits.bit14 = (lcd_num_up[5] >> 3) & 0x01;			// 6D
    lcd_fb6.bits.bit13 = (lcd_num_up[5] >> 4) & 0x01;			// 6E
    lcd_fb6.bits.bit10 = (lcd_num_up[5] >> 5) & 0x01;			// 6F
    lcd_fb6.bits.bit11 = (lcd_num_up[5] >> 6) & 0x01;			// 6G


    /***********************第二行数字*********************************/

    lcd_fb6.bits.bit16 = lcd_num_down[0]  & 0x01;				// 7A
    lcd_fb6.bits.bit17 = (lcd_num_down[0] >> 1) & 0x01;			// 7B
    lcd_fb6.bits.bit20 = (lcd_num_down[0] >> 2) & 0x01;			// 7C
    lcd_fb6.bits.bit22 = (lcd_num_down[0] >> 3) & 0x01;			// 7D
    lcd_fb6.bits.bit21 = (lcd_num_down[0] >> 4) & 0x01;			// 7E
    lcd_fb6.bits.bit18 = (lcd_num_down[0] >> 5) & 0x01;			// 7F
    lcd_fb6.bits.bit19 = (lcd_num_down[0] >> 6) & 0x01;			// 7G

    lcd_fb6.bits.bit24 = lcd_num_down[1] & 0x01;				// 8A
    lcd_fb6.bits.bit25 = (lcd_num_down[1] >> 1) & 0x01;			// 8B
    lcd_fb6.bits.bit28 = (lcd_num_down[1] >> 2) & 0x01;			// 8C
    lcd_fb6.bits.bit30 = (lcd_num_down[1] >> 3) & 0x01;			// 8D
    lcd_fb6.bits.bit29 = (lcd_num_down[1] >> 4) & 0x01;			// 8E
    lcd_fb6.bits.bit26 = (lcd_num_down[1] >> 5) & 0x01;			// 8F
    lcd_fb6.bits.bit27 = (lcd_num_down[1] >> 6) & 0x01;			// 8G

    lcd_fb5.bits.bit24 = lcd_num_down[2] & 0x01;				// 9A
    lcd_fb7.bits.bit0 = (lcd_num_down[2] >> 1) & 0x01;			// 9B
    lcd_fb7.bits.bit4 = (lcd_num_down[2] >> 2) & 0x01;			// 9C
    lcd_fb7.bits.bit7 = (lcd_num_down[2] >> 3) & 0x01;			// 9D
    lcd_fb7.bits.bit6 = (lcd_num_down[2] >> 4) & 0x01;			// 9E
    lcd_fb7.bits.bit2 = (lcd_num_down[2] >> 5) & 0x01;			// 9F
    lcd_fb7.bits.bit3 = (lcd_num_down[2] >> 6) & 0x01;			// 9G

    lcd_fb7.bits.bit8 = lcd_num_down[3] & 0x01;					// 10A
    lcd_fb7.bits.bit9 = (lcd_num_down[3] >> 1) & 0x01;			// 10B
    lcd_fb7.bits.bit12 = (lcd_num_down[3] >> 2) & 0x01;			// 10C
    lcd_fb7.bits.bit14 = (lcd_num_down[3] >> 3) & 0x01;			// 10D
    lcd_fb7.bits.bit13 = (lcd_num_down[3] >> 4) & 0x01;			// 10E
    lcd_fb7.bits.bit10 = (lcd_num_down[3] >> 5) & 0x01;			// 10F
    lcd_fb7.bits.bit11 = (lcd_num_down[3] >> 6) & 0x01;			// 10G

    lcd_fb7.bits.bit16 = lcd_num_down[4]  & 0x01;				// 11A
    lcd_fb7.bits.bit17 = (lcd_num_down[4] >> 1) & 0x01;			// 11B
    lcd_fb7.bits.bit20 = (lcd_num_down[4] >> 2) & 0x01;			// 11C
    lcd_fb7.bits.bit22 = (lcd_num_down[4] >> 3) & 0x01;			// 11D
    lcd_fb7.bits.bit21 = (lcd_num_down[4] >> 4) & 0x01;			// 11E
    lcd_fb7.bits.bit18 = (lcd_num_down[4] >> 5) & 0x01;			// 11F
    lcd_fb7.bits.bit19 = (lcd_num_down[4] >> 6) & 0x01;			// 11G

    lcd_fb2.bits.bit24 = lcd_num_down[5] & 0x01;				// 12A
    lcd_fb7.bits.bit24 = (lcd_num_down[5] >> 1) & 0x01;			// 12B
    lcd_fb7.bits.bit28 = (lcd_num_down[5] >> 2) & 0x01;			// 12C
    lcd_fb7.bits.bit31 = (lcd_num_down[5] >> 3) & 0x01;			// 12D
    lcd_fb7.bits.bit30 = (lcd_num_down[5] >> 4) & 0x01;			// 12E
    lcd_fb7.bits.bit26 = (lcd_num_down[5] >> 5) & 0x01;			// 12F
    lcd_fb7.bits.bit27 = (lcd_num_down[5] >> 6) & 0x01;			// 12G

    lcd_fb8.bits.bit0 = lcd_num_down[6] & 0x01;					// 13A
    lcd_fb8.bits.bit1 = (lcd_num_down[6] >> 1) & 0x01;			// 13B
	lcd_fb8.bits.bit4 = (lcd_num_down[6] >> 2) & 0x01;			// 13C
	lcd_fb8.bits.bit6 = (lcd_num_down[6] >> 3) & 0x01;			// 13D
	lcd_fb8.bits.bit5 = (lcd_num_down[6] >> 4) & 0x01;			// 13E
    lcd_fb8.bits.bit2 = (lcd_num_down[6] >> 5) & 0x01;			// 13F
    lcd_fb8.bits.bit3 = (lcd_num_down[6] >> 6) & 0x01;			// 13G
	

    lcd_fb8.bits.bit8 = lcd_num_down[7] & 0x01;					// 14A
    lcd_fb8.bits.bit9 = (lcd_num_down[7] >> 1) & 0x01;			// 14B
	lcd_fb8.bits.bit12 = (lcd_num_down[7] >> 2) & 0x01;			// 14C
	lcd_fb8.bits.bit14 = (lcd_num_down[7] >> 3) & 0x01;			// 14D
	lcd_fb8.bits.bit13 = (lcd_num_down[7] >> 4) & 0x01;			// 14E
    lcd_fb8.bits.bit10 = (lcd_num_down[7] >> 5) & 0x01;			// 14F
    lcd_fb8.bits.bit11 = (lcd_num_down[7] >> 6) & 0x01;			// 14G
    



    /***********************特殊图标*********************************/
    // 象限图标
    lcd_fb2.bits.bit26 = LCD_P1;		// S1
    lcd_fb2.bits.bit27 = LCD_P2;		// S2
    lcd_fb2.bits.bit25 = LCD_P3;		// S3
    lcd_fb1.bits.bit8 = LCD_P4;			// S4
    lcd_fb1.bits.bit9 = LCD_P5;			// S5
    // 时钟图标
    lcd_fb2.bits.bit16 = LCD_P6;		// S6
    // 通讯图标
    lcd_fb1.bits.bit10 = LCD_P7;		// S7
    // 上排小数点
    lcd_fb2.bits.bit8 = LCD_P8;			// S8
    lcd_fb2.bits.bit0 = LCD_P9;			// S9
    lcd_fb1.bits.bit24 = LCD_P10;		// S10
    lcd_fb1.bits.bit16 = LCD_P11;		// S11
    // 电池图标
    lcd_fb1.bits.bit12 = LCD_P12;		// S12
    // 功率因数图标
    lcd_fb1.bits.bit11 = LCD_P13;		// S13
    // 单位图标
    lcd_fb1.bits.bit13 = LCD_P14;		// S14
    lcd_fb1.bits.bit14 = LCD_P15;		// S15
    lcd_fb1.bits.bit15 = LCD_P16;		// S16
    lcd_fb1.bits.bit7 = LCD_P17;		// S17
    lcd_fb1.bits.bit6 = LCD_P18;		// S18
    lcd_fb1.bits.bit5 = LCD_P19;		// S19
    lcd_fb1.bits.bit4 = LCD_P20;		// S20
    lcd_fb1.bits.bit3 = LCD_P21;		// S21
    lcd_fb1.bits.bit2 = LCD_P22;		// S22
    lcd_fb1.bits.bit1 = LCD_P23;		// S23
    lcd_fb1.bits.bit0 = LCD_P24;		// S24
    // 相位图标
    lcd_fb2.bits.bit28	= LCD_P25;		// S25
    lcd_fb2.bits.bit29 = LCD_P26;		// S26
    lcd_fb2.bits.bit30 = LCD_P27;		// S27
    // 电流图标
    lcd_fb5.bits.bit28 = LCD_P28;		// S28
    lcd_fb5.bits.bit29 = LCD_P29;		// S29
    lcd_fb2.bits.bit31 = LCD_P30;		// S30
    // 电流方向图标
    lcd_fb5.bits.bit17 = LCD_P31;		// S31
    lcd_fb5.bits.bit25 = LCD_P32;		// S32
    lcd_fb6.bits.bit1 = LCD_P33;		// S33
    lcd_fb5.bits.bit18 = LCD_P34;		// S34
    lcd_fb5.bits.bit26 = LCD_P35;		// S35
    lcd_fb6.bits.bit2 = LCD_P36;		// S36
    lcd_fb5.bits.bit19 = LCD_P37;		// S37
    lcd_fb5.bits.bit27 = LCD_P38;		// S38
    lcd_fb6.bits.bit3 = LCD_P39;		// S39
    // 场内外图标
    lcd_fb6.bits.bit0 = LCD_P40;		// S40
    // 费率图标
    lcd_fb5.bits.bit16 = LCD_P41;		// S41
    // 编辑模式图标
    lcd_fb6.bits.bit4 = LCD_P42;		// S42
    // 继电器状态图标
    lcd_fb6.bits.bit6 = LCD_P43;		// S43
    lcd_fb6.bits.bit5 = LCD_P44;		// S44
    // 欠费图标
    lcd_fb6.bits.bit7 = LCD_P45;		// S45
    // 开盖图标
    lcd_fb5.bits.bit30 = LCD_P46;		// S46
    lcd_fb5.bits.bit31 = LCD_P47;		// S47
    // 下排小数点
    lcd_fb7.bits.bit15 = LCD_P48;		// S48
    lcd_fb7.bits.bit23 = LCD_P49;		// S49
    lcd_fb6.bits.bit31 = LCD_P50;		// S50
    lcd_fb8.bits.bit7 = LCD_P51;		// S51
    // 旁路图标
    lcd_fb6.bits.bit15 = LCD_P52;		// S52
    // 暂定
    lcd_fb6.bits.bit23 = LCD_P53;		// S53
    // 反向电流图标
    lcd_fb8.bits.bit15 = LCD_P54;		// S54
    // 信号值图标
    lcd_fb5.bits.bit23 = LCD_P55;		// S55
    lcd_fb5.bits.bit22 = LCD_P56;		// S56
    lcd_fb5.bits.bit21 = LCD_P57;		// S57
    lcd_fb5.bits.bit20 = LCD_P58;		// S58

    // 下排冒号
    // 第一个冒号
    lcd_fb7.bits.bit1 = LCD_mh1;		// 9H
    lcd_fb7.bits.bit5 = LCD_mh1;		// 9J

    // 第二个冒号
    lcd_fb7.bits.bit25 = LCD_mh2;		// 12H
    lcd_fb7.bits.bit29 = LCD_mh2;		// 12J

}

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
    LCD->FB[1] = lcd_fb1.ul;
    LCD->FB[2] = lcd_fb2.ul;
    LCD->FB[5] = lcd_fb5.ul;
    LCD->FB[6] = lcd_fb6.ul;
    LCD->FB[7] = lcd_fb7.ul;
    LCD->FB[8] = lcd_fb8.ul;
}

// 背光处理
void LCD_backlight(void)
{
    // 正常上电时， 背光常亮
    if (METER_SLEEP_STATUS == 0 && METER_TEMP_WAKE_UP_FLAG == 0)
    {
        LCD_BL(1);
    }
    else
    {
        LCD_BL(0);
    }
}


// 图标显示
void LCD_special(void)
{
	// 坐标轴
	LCD_P1 = 1;
	
	// 象限图标
	LCD_P3 = UpSpecial_Flag.Special_E_Q_I;
	LCD_P2 = UpSpecial_Flag.Special_E_Q_II;
	LCD_P4 = UpSpecial_Flag.Special_E_Q_III;
	LCD_P5 = UpSpecial_Flag.Special_E_Q_IV;
	// 日期图标
	LCD_P6 = UpSpecial_Flag.Special_clock;
	// 通讯图标
	LCD_P7 = UpSpecial_Flag.Special_communicate;
	// 低电压图标
	LCD_P12 = UpSpecial_Flag.Special_battery;
	// 夹角图标
	LCD_P13 = UpSpecial_Flag.Special_cos;
	
	// 电压图标
	LCD_P25 = DownSpecial_Flag.Special_L1;
	LCD_P26 = DownSpecial_Flag.Special_L2;
	LCD_P27 = DownSpecial_Flag.Special_L3;
	
	//电流图标
	LCD_P30 = DownSpecial_Flag.Special_I1;
	LCD_P29 = DownSpecial_Flag.Special_I2;
	LCD_P28 = DownSpecial_Flag.Special_I3;
	
	// 电流方向图标
	// L1
	LCD_P31 = DownSpecial_Flag.Special_I1_reverse;		// 左箭头
	LCD_P32 = DownSpecial_Flag.Special_I1_transverse;	// 横杠
	LCD_P33 = DownSpecial_Flag.Special_I1_forward;		// 右箭头
	
	// L2
	LCD_P34 = DownSpecial_Flag.Special_I2_reverse;
	LCD_P35 = DownSpecial_Flag.Special_I2_transverse;
	LCD_P36 = DownSpecial_Flag.Special_I2_forward;

	// L3
	LCD_P37 = DownSpecial_Flag.Special_I3_reverse;
	LCD_P38 = DownSpecial_Flag.Special_I3_transverse;
	LCD_P39 = DownSpecial_Flag.Special_I3_forward;

	// 场内
	LCD_P40 = DownSpecial_Flag.Special_changnei;
	
	// ALT编程模式
	LCD_P42 = DownSpecial_Flag.Special_alt;
	
	// 继电器状态
	LCD_P43 = DownSpecial_Flag.Special_relay_up;
	LCD_P44 = DownSpecial_Flag.Special_relay_down;

	// 余额图标
	LCD_P45 = DownSpecial_Flag.Special_balance;
	
	// 开盖报警
	LCD_P46 = DownSpecial_Flag.Special_cover_1; // (左边)上盖
	LCD_P47 = DownSpecial_Flag.Special_cover_2; // (右边)下盖
	
	// 旁路报警
	LCD_P52 = DownSpecial_Flag.Special_bypass;
	
	// 暂定
	LCD_P53 = DownSpecial_Flag.Special_alarm;
	
	// 反向报警
	LCD_P54 = DownSpecial_Flag.Special_reverse_flag;
	
	// 信号值图标
	LCD_P55 = DownSpecial_Flag.Special_signal;
	LCD_P56 = DownSpecial_Flag.Special_signal_1;
	LCD_P57 = DownSpecial_Flag.Special_signal_2;
	LCD_P58 = DownSpecial_Flag.Special_signal_3;
}

// 屏幕显示事件处理
void lcd_event_proc(void)
{
	// 全显事件
    if (gui_lcd_Event & FLAG_LCD_FULL_DISP_BIT)  
    {
		// 切换显示模式到全显模式
		Lcd_disp_mode = LCD_FULL_DISP;				
		// 全显函数					
		LCD_FULL();									
		LCD_DISPLAY();
		// 取消置位全显事件
        gui_lcd_Event &= ~FLAG_LCD_FULL_DISP_BIT; 
    }
	// 轮显页面切换事件
    else if (gui_lcd_Event & FLAG_LCD_PAGE_DISP_BIT)    
    {
		custom_menu_display(common_menu_display);
        gui_lcd_Event &= ~FLAG_LCD_PAGE_DISP_BIT;
    }
	// Token输入页面显示
	else if (gui_lcd_Event & FLAG_LCD_TOKEN_CHANGE_DISP)
	{
		menu_token_disp_process();
		gui_lcd_Event &= ~FLAG_LCD_TOKEN_CHANGE_DISP;
	}
	
	
	
}



