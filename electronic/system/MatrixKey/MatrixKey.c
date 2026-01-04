#include "main.h"

uint8_t  key_result = 0x00;		// 保存按键按下的值, hex数据


/**********************************************************************
**函数原型:	
**函数作用:	初始的列中断模式
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void Key_EXTI_Mode(void)// A4-7exti 0-3output
{
    GPIO_InitType GPIO_InitStruct;
    // 列 PA4 5 12 , GPIO设置为 输入
    // A4 KEY1  A5  KEY2   A12 KEY3
    GPIO_InitStruct.GPIO_Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_12;
    GPIOA_Init(GPIOA, &GPIO_InitStruct);
    GPIOA_Write(GPIOA, GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_12); // 拉高列口
	
    // 行 PD8 9 10 12 GPIO设置为推挽输出 ,接上拉电阻
    GPIO_InitStruct.GPIO_Mode = GPIO_MODE_OUTPUT_CMOS;
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3;
    GPIOBToF_Init(GPIOE, &GPIO_InitStruct);

    GPIO_InitStruct.GPIO_Mode = GPIO_MODE_OUTPUT_CMOS;
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_2;
    GPIOBToF_Init(GPIOB, &GPIO_InitStruct);

    // 使行保持低电平
	GPIO_WriteBit(GPIO_E, 1, 0);
	GPIO_WriteBit(GPIO_E, 2, 0);
	GPIO_WriteBit(GPIO_E, 3, 0);
	GPIO_WriteBit(GPIO_B, 2, 0);
	
    PMU_WakeUpPinConfig(GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_12, IOA_FALLING); // 设置矩阵键盘列的唤醒引脚
    PMU_ClearIOAINTStatus(GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_12); 						// 清除列引脚的外部中断状态
    PMU_INTConfig(PMU_INT_IOAEN, ENABLE);					// 启动PMU的GPIOA中断源
    CORTEX_SetPriority_ClearPending_EnableIRQ(PMU_IRQn, 2); // 启动PMU外部中断
}
/**********************************************************************
**函数原型:	
**函数作用:	反转IO模式
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
static void Key_Input_Mode(void)// A4-7output 0-3input
{

    PMU_INTConfig(PMU_INT_IOAEN, DISABLE);
    GPIO_InitType GPIO_InitStruct;

    // 列变成输出
    GPIOA_Write( GPIOA, GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_12);
    GPIO_InitStruct.GPIO_Mode = GPIO_MODE_OUTPUT_CMOS;
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_12;
    GPIOA_Init(GPIOA, &GPIO_InitStruct);
    // 拉低列口
	GPIO_WriteBit(GPIO_A, 4, 0);
	GPIO_WriteBit(GPIO_A, 5, 0);
	GPIO_WriteBit(GPIO_A, 12, 0);

    // 行E 1 2 3 B2 设置为输入
//    GPIOBToF_Write(GPIOE, GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3);
//    GPIOBToF_Write(GPIOB, GPIO_Pin_2);
	
	GPIO_WriteBit(GPIO_E, 1, 1);
	GPIO_WriteBit(GPIO_E, 2, 1);
	GPIO_WriteBit(GPIO_E, 3, 1);
	GPIO_WriteBit(GPIO_B, 2, 1);

    GPIO_InitStruct.GPIO_Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3;
    GPIOBToF_Init(GPIOE, &GPIO_InitStruct);

    GPIO_InitStruct.GPIO_Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_2;
    GPIOBToF_Init(GPIOB, &GPIO_InitStruct);

    // 行口拉高
//    GPIOBToF_Write(GPIOE, GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3);
//    GPIOBToF_Write(GPIOB, GPIO_Pin_2);
	GPIO_WriteBit(GPIO_E, 1, 1);
	GPIO_WriteBit(GPIO_E, 2, 1);
	GPIO_WriteBit(GPIO_E, 3, 1);
	GPIO_WriteBit(GPIO_B, 2, 1);
    delay_us_new(5000);

//	log_print2(LL_ALL , "模式翻转, 行口等待被拉低");
}
/**********************************************************************
**函数原型:	
**函数作用:	获取按键值
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
static uint8_t Get_Key(uint16_t num)// 按键判断
{
    switch(num)
    {

        case 0x0011:
            key_result = 0x31;
            break;

        case 0x0021:
            key_result = 0x32;
            break;

        case 0x1001:
            key_result = 0x33;
            break;

        case 0x0012:
            key_result = 0x34;
            break;

        case 0x0022:
            key_result = 0x35;
            break;

        case 0x1002:
            key_result = 0x36;
            break;

        case 0x0014:
            key_result = 0x37;
            break;

        case 0x0024:
            key_result = 0x38;
            break;

        case 0x1004:
            key_result = 0x39;
            break;

        case 0x0018:
            key_result = 0x08;
            break;

        case 0x0028:
            key_result = 0x30;
            break;

        case 0x1008:
            key_result = 0x0d;
            break;

        default:
            key_result = 0x00;

            break;
    }

//	log_print(LL_ALL, "key: %c",key_result); // enter

    return key_result;
}

/**********************************************************************
**函数原型:	
**函数作用:	非阻塞方式获取按键，返回0，没有键值，非0，获得键值
**入口参数:	无
**出口参数:	无
**备    注: 该函数在中断中调用
************************************************************************/
uint16_t Get_KeyNum(uint16_t GPIO_Pin)
{
    key_result = 0;
    uint8_t i = 0 ;
    uint16_t row_pin = 0;
    uint16_t gpio_pin_data = (uint16_t)GPIO_Pin; // gpio的引脚的值

    delay_us_new(5000); // 消抖延时

    //略微延时后，读取管脚状态，去除下降沿抖动
    if( GPIOA_ReadInputDataBit(GPIOA, GPIO_Pin) == 1 )
        return 0;

    if(gpio_pin_data)
    {
        // 翻转IO
        Key_Input_Mode();

        // 读取对应行的gpio口, 查看哪个是 低电平
        for(i = 1; i <= 3; i++)
        {

            // 当行gpio为低电平时 , 将num 加上pin的引脚值
            if(GPIOBToF_ReadInputDataBit(GPIOE, (1 << i)) == 0)
            {
                gpio_pin_data |= (1 << i);
                row_pin = (1 << i);
                break;
            }

        }

        if(row_pin == 0 )
        {
            if(GPIOBToF_ReadInputDataBit(GPIOB, GPIO_Pin_2 ) == 0 )
            {
                gpio_pin_data |= GPIO_Pin_0;
                row_pin = GPIO_Pin_0;
            }

        }



//		log_print(LL_ALL, "col: %04x , row:%04x , result:%04x ", GPIO_Pin, row_pin, gpio_pin_data);
        Get_Key(gpio_pin_data);// 获取键盘输入的值, key_result

        handle_key_result(); // 处理 刚刚获得的key键值

        return 0; // 返回按键的值
    }
    else
    {
        return 0;
    }

}


/**********************************************************************
**函数原型:	
**函数作用:	处理得到的key_result
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void handle_key_result(void)
{
	
	// 按键有值 ,0x08 回退 , 0x0d enter
	if (key_result != 0x00)
	{
		// 屏幕显示模式为 Token输入模式
		Lcd_disp_mode = LCD_TOKEN_DISP;
		
		
		// 蜂鸣器响
		beep_event_start(50);
		
		
		// 如果没有令牌还按下了删除键直接返回
		if (scan_token.len_x == 0 && key_result == 0x08)
		{
			Lcd_disp_mode = LCD_PAGE_DISP;
			return;
		}
		
		
		// 有效令牌长度小于20
		if (scan_token.len_x < SCAN_KEYLEN)
		{
			// 非enter键
			if (key_result != 0x0D)
			{
				// 非回退键,也就是数字按键
				if (key_result != 0x08) 
				{
					// Token显示时间为 固定值
					scan_token.k_disp_dly = KEY_TIME;
					// Token显示过期时间设置
					scan_token.k_timeout_dly = KEY_TIME;
					
					// 当已经有4、8、12、16个有效Token时,添加一个 '-'
					if ((scan_token.len_x > 0) && ((scan_token.len_x % 4) == 0))
					{
						scan_token.buf[scan_token.len ++] = 0x2D;
					}
					
					// 放入数据
					scan_token.buf[scan_token.len ++] = key_result;
					// 令牌和有效Token长度都 + 1
					scan_token.len_x ++;
					// Token令牌发生变化
					gui_lcd_Event |= FLAG_LCD_TOKEN_CHANGE_DISP;
				}
				// 回退键
				else
				{
					// 有输入令牌时
					if (scan_token.len_x > 0)
					{
						// 去掉最后一个Token字符
						scan_token.buf[scan_token.len - 1] = 0;
						// Token长度 -1
						scan_token.len --;
						// 去掉 '-' 符号
						if ((scan_token.len_x == 5) || (scan_token.len_x == 9) || (scan_token.len_x == 13) || (scan_token.len_x == 17))
						{
							scan_token.buf[scan_token.len - 1] = 0;
							scan_token.len --;
						}
						// 有效长度 -1
						scan_token.len_x --;
						// Token令牌发生变化
						gui_lcd_Event |= FLAG_LCD_TOKEN_CHANGE_DISP;

					}
					else
					{
						// 如果输入令牌为0时还输入删除键退出
						if (scan_token.len_x == 0)
						{
							if (key_result == 0x08)
							{
								lcd_disp_mode_recover_disp(Menu_Index);
								memset(&scan_token, 0, sizeof(scan_token));
								// 直接将页面显示时间置为0
								scan_token.k_disp_dly = 0;
								scan_token.k_timeout_dly = 0;
							}
							else
							{
								scan_token.k_disp_dly = KEY_TIME;
								scan_token.k_timeout_dly = KEY_TIME;
							}
						}			
					}
				}
			}
			// 是enter键
			else
			{
				// 有输入令牌时,按回车只会更新显示时间
				if (scan_token.len_x > 0)
				{
					// Token显示时间为 固定值
					scan_token.k_disp_dly = KEY_TIME;
					// Token显示过期时间设置
					scan_token.k_timeout_dly = KEY_TIME;
					// 屏幕显示模式为 Token输入模式
					Lcd_disp_mode = LCD_TOKEN_DISP;
				}
			}	
		}
		// 输入的令牌长度为20时
		else
		{
			// 是enter键
			if (key_result == 0x0D)
			{
				// 确定token输入后, 放入bcd_token的下标
				uint8_t token_index = 0;
				// 清空到STS处理的Token缓存
				memset(sts_token, 0, TOKEN_BUF_LEN);
				// 打印日志
				log_print(LL_ALL, "token process");
				// 将hex数组转换为bcd吗
				for (uint8_t i = 0; i < 24; i ++)
				{
					// 跳过 '-'
					if (i == 4 || i == 9 || i == 14 || i == 19)
					{
						continue;
					}
					// 数字Token
					else
					{
						// 将输入过的token转存到STS处理的token缓存中
						sts_token[token_index] = scan_token.buf[i];
						token_index ++;
					}
				}
				
				// Token输入完成等待处理
				scan_token.enter = 1;
				// 没有有效令牌
				// 直接将页面显示时间置为0
				scan_token.k_disp_dly = 0;
				scan_token.k_timeout_dly = 0;	
			}
			// 是删除键
			else if (key_result == 0x08)
			{
				// 减去一个字符
				scan_token.buf[scan_token.len - 1] = 0;
				// Token长度 -1
				scan_token.len --;
				// 有效长度 -1
				scan_token.len_x --;
				// Token令牌发生变化
				gui_lcd_Event |= FLAG_LCD_TOKEN_CHANGE_DISP;
				
				// 重置显示时间
				scan_token.k_disp_dly = KEY_TIME;
				scan_token.k_timeout_dly = KEY_TIME;
			}
			// 数字键
			else
			{
				// 重置显示时间
				scan_token.k_disp_dly = KEY_TIME;
				scan_token.k_timeout_dly = KEY_TIME;
			}			
		}
	}
}

/**********************************************************************
**函数原型:	
**函数作用:	按键初始化
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void Key_Bord_Init(void)
{
    Key_EXTI_Mode();
}


INT32UBIT MatrixKey_wakeUp_bit32_flag ; // 事件标志位数据

/**************************************************************
 重入中断模式判断, 当按下按键之后, 之后判定到松开了按键,
才可以重入按键中断模式
**************************************************************/
void MatrixKey_button_release()
{
    uint16_t port_value;
    uint16_t port_value2;


    // 如果有按钮按下
    if(MATRIX_BUTTON_PUSH_FLAG == 1)
    {

        port_value  = 	GPIOBToF_ReadInputData(GPIOE);
        port_value &= GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3;

        port_value2  = 	GPIOBToF_ReadInputData(GPIOB);
        port_value2 &= GPIO_Pin_2;


//			log_print2(LL_ALL, "but steal push,%04x", port_value);
        // 按钮松开,进入中断模式
        if( port_value == (GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3)  && port_value2 == (GPIO_Pin_2) )
        {
            MATRIX_BUTTON_PUSH_FLAG = 0;

            if(MATRIX_BUTTON_PUSH_FLAG == 0)
            {
                Key_EXTI_Mode();
            }
        }
        else if(port_value == 0x0000 && port_value2 == 0X0000)
        {
            MATRIX_BUTTON_PUSH_FLAG = 0;
        }

    }

}


































