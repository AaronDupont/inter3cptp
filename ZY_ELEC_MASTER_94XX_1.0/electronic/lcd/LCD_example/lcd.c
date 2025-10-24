#include "lcd.h"
INT32UBIT lcd_fb1 = {0};
INT32UBIT lcd_fb5 = {0};
INT32UBIT lcd_fb6 = {0};
INT32UBIT lcd_fb7 = {0};
INT32UBIT lcd_fb8 = {0};
INT32UBIT lcd_fb9 = {0};
INT32UBIT lcd_fb18 = {0};
INT32UBIT lcd_fb19 = {0};
INT32UBIT lcd_icon = {0};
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
		0x3e, 0x1c, 0x7e, 0x64, 0x6e, 0x59};
/* COMx IO */
const LCD_SEGIO lcd_com[] =
	{
		{&GPIOD->OEN, GPIO_Pin_0},
		{&GPIOD->OEN, GPIO_Pin_1},
		{&GPIOD->OEN, GPIO_Pin_2},
		{&GPIOD->OEN, GPIO_Pin_3},
		{&GPIOD->OEN, GPIO_Pin_4},
		{&GPIOD->OEN, GPIO_Pin_5},
};
/* segx IO */
const LCD_SEGIO lcd_seg[] =
	{
		/**************************/
		/*  SEG  |  GPIO  |  Pin  */
		{&GPIOC->OEN, GPIO_Pin_6},	/*   1        C       6   */
		{&GPIOC->OEN, GPIO_Pin_7},	/*   2        C       7   */
		{&GPIOC->OEN, GPIO_Pin_8},	/*   3        C       8   */
		{&GPIOC->OEN, GPIO_Pin_9},	/*   4        C       9   */
		{&GPIOC->OEN, GPIO_Pin_10}, /*   5        C       10  */
		{&GPIOC->OEN, GPIO_Pin_11}, /*   6        C       11  */
		{&GPIOC->OEN, GPIO_Pin_12}, /*   7        C       12  */
		{&GPIOC->OEN, GPIO_Pin_13}, /*   8        C       13  */
		{&GPIOC->OEN, GPIO_Pin_14}, /*   9        C       14  */
		{&GPIOC->OEN, GPIO_Pin_15}, /*   10       C       15  */
		{&GPIOE->OEN, GPIO_Pin_10}, /*   11       E       10  */
		{&GPIOE->OEN, GPIO_Pin_11}, /*   12       E       11  */
		{&GPIOE->OEN, GPIO_Pin_12}, /*   13       E       12  */
		{&GPIOB->OEN, GPIO_Pin_8},	/*   14       B       8   */
		{&GPIOB->OEN, GPIO_Pin_9},	/*   15       B       9   */
		{&GPIOE->OEN, GPIO_Pin_3},	/*   16       E       3   */
		{&GPIOE->OEN, GPIO_Pin_2},	/*   17       E       2   */
		{&GPIOE->OEN, GPIO_Pin_1},	/*   18       E       1   */
		{&GPIOE->OEN, GPIO_Pin_0},	/*   19       E       0   */
		{&GPIOD->OEN, GPIO_Pin_8},	/*   20       D       8   */
		{&GPIOD->OEN, GPIO_Pin_9},	/*   21       D       9   */
		{&GPIOD->OEN, GPIO_Pin_10}, /*   22       D       10  */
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
	for (uint8_t i = 0; i < 6; i++)
	{
		*lcd_com[i].GPIO |= lcd_com[i].Pin;
		*(lcd_com[i].GPIO + 1) &= ~lcd_com[i].Pin;
	}
	for (uint8_t i = 0; i < 22; i++)
	{
		/* Disable output */
		*lcd_seg[i].GPIO |= lcd_seg[i].Pin;
		/* Disable input */
		*(lcd_seg[i].GPIO + 1) &= ~lcd_seg[i].Pin;
	}
	/* Enable SEGs' function of IOs */
	LCD->SEGCTRL0 = 0xFFC00070;
	LCD->SEGCTRL1 = 0x1F;
	LCD->SEGCTRL2 = 0x3C00;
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
	LCD_InitStruct.FBMODE = LCD_FBMODE;
	LCD_InitStruct.FRQ = LCD_FRQ;
	LCD_InitStruct.SWPR = LCD_SWPR;
	LCD_InitStruct.Type = LCD_Type;
	LCD_Init(&LCD_InitStruct);
	LCD_Cmd(ENABLE);
	LCD_Clean();
	LCD_IO_INIT();
	LCD_BiasModeConfig(LCD_BMODE_DIV3);
	LCD_VoltageConfig(LCD_VLCD_DEC300MV);
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_OUTPUT_CMOS;
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_9;
	GPIOBToF_Init(GPIOE, &GPIO_InitStruct);
	LCD_BL(0);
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
		LCD->FB[i] = 0x0;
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
		LCD->FB[i] = 0xffffffff;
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

//	LCD_CL1 = 0;
//	LCD_CL2 = 0;
//	LCD_CL3 = 0;
	va_list args;
	va_start(args, format);
	len = vsnprintf(LCD_buf, sizeof(LCD_buf) + 1, format, args);
	LCD_buf_1_len = len - 1;
	for (uint8_t i = 0; i < len; i++)
	{
		if (LCD_buf[i] == '.' || LCD_buf[i] == ':')
		{
		}
		else
		{
			LCD_data_buf[LCD_buf_len] = LCD_buf[i];
			LCD_buf_len++;
		}
		LCD_buf_1[i] = LCD_buf[LCD_buf_1_len--];
	}

	if (LCD_buf_1[2] == '.')
	{
		LCD_CL3 = 1;
		if (LCD_buf_1[5] == '.')
		{
			LCD_CL2 = 1;
		}
	}
	else if (LCD_buf_1[2] == ':')
	{
		LCD_CL1 = 1;
		LCD_CL2 = 1;
		LCD_CL3 = 1;
	}
	else if (LCD_buf_1[4] == '.')
	{
		LCD_CL2 = 1;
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
				LCD_P1 = 1;
			}
			else if (count == 2)
			{
				LCD_P2 = 1;
			}
			else if (count == 3)
			{
				LCD_P3 = 1;
			}
			else if (count == 4)
			{
				LCD_P4 = 1;
			}
			else if (count == 5)
			{
				LCD_P5 = 1;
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
			LCD_P18 = 1;
		}
		else if (LCD_buf[i] == 'R' || LCD_buf[i] == 'r')
		{
			LCD_P19 = 1;
		}
		else if (LCD_buf[i] == 'A' || LCD_buf[i] == 'a')
		{
			LCD_P20 = 1;
			LCD_P21 = 1;
		}
		else if (LCD_buf[i] == 'k' || LCD_buf[i] == 'K')
		{
			LCD_P24 = 1;
		}
		else if (LCD_buf[i] == 'W' || LCD_buf[i] == 'w')
		{
			LCD_P21 = 1;
			LCD_P22 = 1;
			LCD_P23 = 1;
		}
		else if (LCD_buf[i] == 'v' || LCD_buf[i] == 'V')
		{
			LCD_P23 = 1;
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

	lcd_fb18.bits.bit21 = lcd_num_up[0] & 0x01;		   // a
	lcd_fb18.bits.bit29 = (lcd_num_up[0] >> 1) & 0x01; // b
	lcd_fb18.bits.bit27 = (lcd_num_up[0] >> 2) & 0x01; // c
	lcd_fb18.bits.bit19 = (lcd_num_up[0] >> 3) & 0x01; // d
	lcd_fb1.bits.bit4 = (lcd_num_up[0] >> 4) & 0x01;   // e
	lcd_fb1.bits.bit5 = (lcd_num_up[0] >> 5) & 0x01;   // f
	lcd_fb18.bits.bit20 = (lcd_num_up[0] >> 6) & 0x01; // g

	lcd_fb19.bits.bit13 = lcd_num_up[1] & 0x01;		   // a
	lcd_fb19.bits.bit12 = (lcd_num_up[1] >> 1) & 0x01; // b
	lcd_fb19.bits.bit11 = (lcd_num_up[1] >> 2) & 0x01; // c
	lcd_fb19.bits.bit3 = (lcd_num_up[1] >> 3) & 0x01;  // d
	lcd_fb18.bits.bit28 = (lcd_num_up[1] >> 4) & 0x01; // e
	lcd_fb19.bits.bit5 = (lcd_num_up[1] >> 5) & 0x01;  // f
	lcd_fb19.bits.bit4 = (lcd_num_up[1] >> 6) & 0x01;  // g

	lcd_fb8.bits.bit29 = lcd_num_up[2] & 0x01;		  // a
	lcd_fb8.bits.bit21 = (lcd_num_up[2] >> 1) & 0x01; // b
	lcd_fb8.bits.bit19 = (lcd_num_up[2] >> 2) & 0x01; // c
	lcd_fb8.bits.bit27 = (lcd_num_up[2] >> 3) & 0x01; // d
	lcd_fb9.bits.bit4 = (lcd_num_up[2] >> 4) & 0x01;  // e
	lcd_fb9.bits.bit5 = (lcd_num_up[2] >> 5) & 0x01;  // f
	lcd_fb8.bits.bit28 = (lcd_num_up[2] >> 6) & 0x01; // g

	lcd_fb8.bits.bit5 = lcd_num_up[3] & 0x01;		  // a
	lcd_fb8.bits.bit4 = (lcd_num_up[3] >> 1) & 0x01;  // b
	lcd_fb8.bits.bit3 = (lcd_num_up[3] >> 2) & 0x01;  // c
	lcd_fb8.bits.bit11 = (lcd_num_up[3] >> 3) & 0x01; // d
	lcd_fb8.bits.bit20 = (lcd_num_up[3] >> 4) & 0x01; // e
	lcd_fb8.bits.bit13 = (lcd_num_up[3] >> 5) & 0x01; // f
	lcd_fb8.bits.bit12 = (lcd_num_up[3] >> 6) & 0x01; // g

	lcd_fb7.bits.bit21 = lcd_num_up[4] & 0x01;		  // a
	lcd_fb7.bits.bit13 = (lcd_num_up[4] >> 1) & 0x01; // b
	lcd_fb7.bits.bit11 = (lcd_num_up[4] >> 2) & 0x01; // c
	lcd_fb7.bits.bit19 = (lcd_num_up[4] >> 3) & 0x01; // d
	lcd_fb7.bits.bit28 = (lcd_num_up[4] >> 4) & 0x01; // e
	lcd_fb7.bits.bit29 = (lcd_num_up[4] >> 5) & 0x01; // f
	lcd_fb7.bits.bit20 = (lcd_num_up[4] >> 6) & 0x01; // g

	lcd_fb6.bits.bit29 = lcd_num_up[5] & 0x01;		  // a
	lcd_fb6.bits.bit28 = (lcd_num_up[5] >> 1) & 0x01; // b
	lcd_fb6.bits.bit27 = (lcd_num_up[5] >> 2) & 0x01; // c
	lcd_fb7.bits.bit3 = (lcd_num_up[5] >> 3) & 0x01;  // d
	lcd_fb7.bits.bit12 = (lcd_num_up[5] >> 4) & 0x01; // e
	lcd_fb7.bits.bit5 = (lcd_num_up[5] >> 5) & 0x01;  // f
	lcd_fb7.bits.bit4 = (lcd_num_up[5] >> 6) & 0x01;  // g

	lcd_fb6.bits.bit13 = lcd_num_up[6] & 0x01;		  // a
	lcd_fb6.bits.bit5 = (lcd_num_up[6] >> 1) & 0x01;  // b
	lcd_fb6.bits.bit3 = (lcd_num_up[6] >> 2) & 0x01;  // c
	lcd_fb6.bits.bit11 = (lcd_num_up[6] >> 3) & 0x01; // d
	lcd_fb6.bits.bit20 = (lcd_num_up[6] >> 4) & 0x01; // e
	lcd_fb6.bits.bit21 = (lcd_num_up[6] >> 5) & 0x01; // f
	lcd_fb6.bits.bit12 = (lcd_num_up[6] >> 6) & 0x01; // g

	lcd_fb5.bits.bit21 = lcd_num_up[7] & 0x01;		  // a
	lcd_fb5.bits.bit20 = (lcd_num_up[7] >> 1) & 0x01; // b
	lcd_fb5.bits.bit19 = (lcd_num_up[7] >> 2) & 0x01; // c
	lcd_fb5.bits.bit27 = (lcd_num_up[7] >> 3) & 0x01; // d
	lcd_fb6.bits.bit4 = (lcd_num_up[7] >> 4) & 0x01;  // e
	lcd_fb5.bits.bit29 = (lcd_num_up[7] >> 5) & 0x01; // f
	lcd_fb5.bits.bit28 = (lcd_num_up[7] >> 6) & 0x01; // g

	lcd_fb1.bits.bit3 = lcd_num_down[0] & 0x01;			 // a
	lcd_fb18.bits.bit18 = (lcd_num_down[0] >> 1) & 0x01; // b
	lcd_fb18.bits.bit25 = (lcd_num_down[0] >> 2) & 0x01; // c
	lcd_fb18.bits.bit16 = (lcd_num_down[0] >> 3) & 0x01; // d
	lcd_fb1.bits.bit1 = (lcd_num_down[0] >> 4) & 0x01;	 // e
	lcd_fb1.bits.bit2 = (lcd_num_down[0] >> 5) & 0x01;	 // f
	lcd_fb18.bits.bit17 = (lcd_num_down[0] >> 6) & 0x01; // g

	lcd_fb19.bits.bit2 = lcd_num_down[1] & 0x01;		 // a
	lcd_fb19.bits.bit10 = (lcd_num_down[1] >> 1) & 0x01; // b
	lcd_fb19.bits.bit9 = (lcd_num_down[1] >> 2) & 0x01;	 // c
	lcd_fb19.bits.bit8 = (lcd_num_down[1] >> 3) & 0x01;	 // d
	lcd_fb19.bits.bit0 = (lcd_num_down[1] >> 4) & 0x01;	 // e
	lcd_fb18.bits.bit26 = (lcd_num_down[1] >> 5) & 0x01; // f
	lcd_fb19.bits.bit1 = (lcd_num_down[1] >> 6) & 0x01;	 // g

	lcd_fb9.bits.bit3 = lcd_num_down[2] & 0x01;			// a
	lcd_fb8.bits.bit26 = (lcd_num_down[2] >> 1) & 0x01; // b
	lcd_fb8.bits.bit17 = (lcd_num_down[2] >> 2) & 0x01; // c
	lcd_fb8.bits.bit24 = (lcd_num_down[2] >> 3) & 0x01; // d
	lcd_fb9.bits.bit1 = (lcd_num_down[2] >> 4) & 0x01;	// e
	lcd_fb9.bits.bit2 = (lcd_num_down[2] >> 5) & 0x01;	// f
	lcd_fb8.bits.bit25 = (lcd_num_down[2] >> 6) & 0x01; // g

	lcd_fb8.bits.bit10 = lcd_num_down[3] & 0x01;		// a
	lcd_fb8.bits.bit2 = (lcd_num_down[3] >> 1) & 0x01;	// b
	lcd_fb8.bits.bit1 = (lcd_num_down[3] >> 2) & 0x01;	// c
	lcd_fb8.bits.bit0 = (lcd_num_down[3] >> 3) & 0x01;	// d
	lcd_fb8.bits.bit8 = (lcd_num_down[3] >> 4) & 0x01;	// e
	lcd_fb8.bits.bit18 = (lcd_num_down[3] >> 5) & 0x01; // f
	lcd_fb8.bits.bit9 = (lcd_num_down[3] >> 6) & 0x01;	// g

	lcd_fb7.bits.bit26 = lcd_num_down[4] & 0x01;		// a
	lcd_fb7.bits.bit18 = (lcd_num_down[4] >> 1) & 0x01; // b
	lcd_fb7.bits.bit9 = (lcd_num_down[4] >> 2) & 0x01;	// c
	lcd_fb7.bits.bit16 = (lcd_num_down[4] >> 3) & 0x01; // d
	lcd_fb7.bits.bit24 = (lcd_num_down[4] >> 4) & 0x01; // e
	lcd_fb7.bits.bit25 = (lcd_num_down[4] >> 5) & 0x01; // f
	lcd_fb7.bits.bit17 = (lcd_num_down[4] >> 6) & 0x01; // g

	lcd_fb7.bits.bit2 = lcd_num_down[5] & 0x01;			// a
	lcd_fb6.bits.bit26 = (lcd_num_down[5] >> 1) & 0x01; // b
	lcd_fb6.bits.bit25 = (lcd_num_down[5] >> 2) & 0x01; // c
	lcd_fb6.bits.bit24 = (lcd_num_down[5] >> 3) & 0x01; // d
	lcd_fb7.bits.bit0 = (lcd_num_down[5] >> 4) & 0x01;	// e
	lcd_fb7.bits.bit10 = (lcd_num_down[5] >> 5) & 0x01; // f
	lcd_fb7.bits.bit1 = (lcd_num_down[5] >> 6) & 0x01;	// g

	lcd_fb18.bits.bit24 = lcd_icon.bits.bit0;
	lcd_fb9.bits.bit0 = lcd_icon.bits.bit1;
	lcd_fb8.bits.bit16 = lcd_icon.bits.bit2;
	lcd_fb6.bits.bit16 = lcd_icon.bits.bit3;
	lcd_fb7.bits.bit8 = lcd_icon.bits.bit4;
	lcd_fb1.bits.bit0 = lcd_icon.bits.bit5;
	lcd_fb6.bits.bit8 = lcd_icon.bits.bit6;
	lcd_fb5.bits.bit24 = lcd_icon.bits.bit7;
	lcd_fb6.bits.bit0 = lcd_icon.bits.bit8;
	lcd_fb6.bits.bit9 = lcd_icon.bits.bit9;
	lcd_fb5.bits.bit25 = lcd_icon.bits.bit10;
	lcd_fb5.bits.bit16 = lcd_icon.bits.bit11;
	lcd_fb5.bits.bit17 = lcd_icon.bits.bit12;
	lcd_fb5.bits.bit26 = lcd_icon.bits.bit13;
	lcd_fb5.bits.bit18 = lcd_icon.bits.bit14;
	lcd_fb1.bits.bit12 = lcd_icon.bits.bit15;
	lcd_fb1.bits.bit19 = lcd_icon.bits.bit16;
	lcd_fb1.bits.bit16 = lcd_icon.bits.bit17;
	lcd_fb1.bits.bit17 = lcd_icon.bits.bit18;
	lcd_fb1.bits.bit18 = lcd_icon.bits.bit19;
	lcd_fb1.bits.bit10 = lcd_icon.bits.bit20;
	lcd_fb1.bits.bit9 = lcd_icon.bits.bit21;
	lcd_fb1.bits.bit8 = lcd_icon.bits.bit22;
	lcd_fb1.bits.bit11 = lcd_icon.bits.bit23;
	lcd_fb6.bits.bit17 = lcd_icon.bits.bit24;
	lcd_fb6.bits.bit10 = lcd_icon.bits.bit25;
	lcd_fb6.bits.bit1 = lcd_icon.bits.bit26;
	lcd_fb6.bits.bit2 = lcd_icon.bits.bit27;
	lcd_fb6.bits.bit19 = lcd_icon.bits.bit28;
	lcd_fb7.bits.bit27 = lcd_icon.bits.bit29;
	lcd_fb6.bits.bit18 = lcd_icon.bits.bit30;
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
	LCD->FB[5] = lcd_fb5.ul;
	LCD->FB[6] = lcd_fb6.ul;
	LCD->FB[7] = lcd_fb7.ul;
	LCD->FB[8] = lcd_fb8.ul;
	LCD->FB[9] = lcd_fb9.ul;
	LCD->FB[18] = lcd_fb18.ul;
	LCD->FB[19] = lcd_fb19.ul;
}
