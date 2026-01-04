#include "main.h"

INT32UBIT MatrixKey_wakeUp_bit32_flag ; // 事件标志位数据
uint8_t  key_result = 0x00;		// 保存按键按下的值, hex数据
S_Token scan_token; 		// 令牌键值采集结构体
S_Key key_buttons[12];  //密码按键12个
uint8_t token_index = 0;	// 确定token输入后, 放入bcd_token的下标



// 初始的列中断模式
void Key_EXTI_Mode(void)// A 8 9 11  exti 0-3output
{
    GPIO_InitType GPIO_InitStruct;
    // 列 PA 8 9 11 , GPIO设置为 输入
    // A8 KEY5  A9  KEY6   A11 KEY7
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_INPUT;
    GPIO_InitStruct.GPIO_Pin = MATRIX_COL_KEY5 | MATRIX_COL_KEY6 | MATRIX_COL_KEY7;
    GPIO_Init((uint32_t *)GPIOA, &GPIO_InitStruct);
    GPIO_SetBits((uint32_t *)GPIOA, MATRIX_COL_KEY5 | MATRIX_COL_KEY6 | MATRIX_COL_KEY7); // 拉高列口
  
		// 行 PD6 7 8 9 GPIO设置为推挽输出 ,接上拉电阻
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_OUTPUT_CMOS;
    GPIO_InitStruct.GPIO_Pin = MATRIX_ROW_KEY1 | MATRIX_ROW_KEY2 | MATRIX_ROW_KEY3 | MATRIX_ROW_KEY4;
    GPIOBToF_Init(GPIOD, &GPIO_InitStruct);
    // 使行保持低电平
    GPIO_ResetBits((uint32_t *)GPIOD,  MATRIX_ROW_KEY1 | MATRIX_ROW_KEY2 | MATRIX_ROW_KEY3 | MATRIX_ROW_KEY4);
	
    PMU_WakeUpPinConfig(MATRIX_COL_KEY5 | MATRIX_COL_KEY6 | MATRIX_COL_KEY7, IOA_FALLING); // 设置矩阵键盘列的唤醒引脚
    PMU_ClearIOAINTStatus(MATRIX_COL_KEY5 | MATRIX_COL_KEY6 | MATRIX_COL_KEY7); // 清除列引脚的外部中断状态
    PMU_INTConfig(PMU_INT_IOAEN, ENABLE);					// 启动PMU的GPIOA中断源
    CORTEX_SetPriority_ClearPending_EnableIRQ(PMU_IRQn, 0); // 启动PMU外部中断
}

/************
反转IO模式
*************/
static void Key_Input_Mode(void)// A4-7output 0-3input
{
    PMU_INTConfig(PMU_INT_IOAEN, DISABLE);
    GPIO_InitType GPIO_InitStruct;
    // 列变成输出
    GPIOA_SetBits(GPIOA, MATRIX_COL_KEY5 | MATRIX_COL_KEY6 | MATRIX_COL_KEY7);
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_OUTPUT_CMOS;
    GPIO_InitStruct.GPIO_Pin = MATRIX_COL_KEY5 | MATRIX_COL_KEY6 | MATRIX_COL_KEY7;
    GPIOA_Init(GPIOA, &GPIO_InitStruct);
    // 拉低列口 为 0
    GPIOA_ResetBits(GPIOA, MATRIX_COL_KEY5 | MATRIX_COL_KEY6 | MATRIX_COL_KEY7);
	
    // 行D 6 7 8 9  设置为输入
    GPIOBToF_SetBits(GPIOD, MATRIX_ROW_KEY1 | MATRIX_ROW_KEY2 | MATRIX_ROW_KEY3 | MATRIX_ROW_KEY4);
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_INPUT;
    GPIO_InitStruct.GPIO_Pin = MATRIX_ROW_KEY1 | MATRIX_ROW_KEY2 | MATRIX_ROW_KEY3 | MATRIX_ROW_KEY4;
    GPIOBToF_Init(GPIOD, &GPIO_InitStruct);
    // 行口拉高
    GPIO_SetBits((uint32_t *)GPIOD,  MATRIX_ROW_KEY1 | MATRIX_ROW_KEY2 | MATRIX_ROW_KEY3 | MATRIX_ROW_KEY4);
	
		Delay_ms(5);
//		log_print1(LL_ALL , "模式翻转, 行口等待被拉低");
	
}


// 按键结果判断
static uint8_t Get_Key(uint32_t num)
{
    switch (num) {
    case 0x00400100:
        key_result = 0x31;
        break;

    case 0x00400200:
        key_result = 0x32;
        break;

    case 0x00400800:
        key_result = 0x33;
        break;

    case 0x00800100:
        key_result = 0x34;
        break;

    case 0x00800200:
        key_result = 0x35;
        break;

    case 0x00800800:
        key_result = 0x36;
        break;

    case 0x01000100:
        key_result = 0x37;
        break;

    case 0x01000200:
        key_result = 0x38;
        break;

    case 0x01000800:
        key_result = 0x39;
        break;

    case 0x02000100:
        key_result = 0x08;
        break;

    case 0x02000200:
        key_result = 0x30;
        break;

    case 0x02000800:
        key_result = 0x0d;
        break;

    default:
        key_result = 0x00;
        break;
    }

   log_print1(LL_ALL, "key: %02x", key_result); // enter
    return key_result;
}

/*****************************************************************************
	非阻塞方式获取按键，返回0，没有键值，非0，获得键值
	该函数在中断中调用, 得到值是uint32_t ,高16位是 行pin值, 低16位是 列pin值
******************************************************************************/
uint16_t Get_KeyNum(uint16_t GPIO_Pin)
{
    key_result = 0;
    uint8_t i = 0 ;
    uint16_t row_pin = 0;
    uint32_t gpio_pin_data = (uint32_t)GPIO_Pin; // gpio的引脚的值
    Delay_ms(5); // 消抖延时

    //略微延时后，读取管脚状态，去除下降沿抖动
    if (GPIOA_ReadInputDataBit(GPIOA, GPIO_Pin) == 1) {
        return 0;
    }

    if (gpio_pin_data) {
        // 翻转IO
        Key_Input_Mode();
			

        // 读取对应行的gpio口, 查看哪个是 低电平
        for (i = 6; i <= 9; i++) {
            // 当行gpio为低电平时 , 将num 加上pin的引脚值
            if (GPIOBToF_ReadInputDataBit(GPIOD, (1 << i)) == 0) {
                gpio_pin_data = ((1 << i) << 16) | gpio_pin_data; // 高16位是 行pin值, 低16位是 列pin值
                row_pin = (1 << i);
                break;
            }
        }

//        log_print1(LL_ALL, "col: %04x , row:%04x , result:%08x ", GPIO_Pin, row_pin, gpio_pin_data);
        Get_Key(gpio_pin_data);// 获取键盘输入的值, key_result
        handle_key_result(); // 处理 刚刚获得的key键值
        return 0; // 返回按键的值
    } else {
        return 0;
    }
}




/*****************************************
处理得到的key_result
*****************************************/
void handle_key_result(void)
{
    uint8_t i ;
    char short_code_menu_coding_arr[2] = {0};// 数字字符数组
    char meter_data_buf[10]; // 关于表的一些特性设置的buf存储

    // 按键有值 ,0x08 回退 , 0x0d enter
    if (key_result != 0x00) {

        if (scan_token.len_x < SCAN_KEYLEN) { // 有效令牌长度小于 20
            if (key_result != 0x0d) { // 非enter键
                //                MATRIXKEY_LCD_TOKEN_DISP = 1;  //lcd显示令牌
                if (key_result != 0x08) { // 非回退键,也就是数字按键
                    if (Lcd_disp_mode != LCD_SHORT_CODE_MENU_DISP) {
                        scan_token.k_disp_dly = KEY_TIME; 	// token显示的时间置为 固定值
                        scan_token.k_timeout_dly = KEY_TIME;// token 过期时间 设置
                        Lcd_disp_mode = LCD_KEY_TOKEN_DISP; // 屏幕显示模式设置为 token显示

                        if ((scan_token.len_x > 0)  && ((scan_token.len_x % 4) == 0)) {  // 当已经有了4个 ,8个, 12个, 16个有效token时
                            scan_token.buf[scan_token.len++] = 0x2d; //需要添加一个 -
                        }

                        scan_token.buf[scan_token.len++] = key_result; // 放入数据
                        // 令牌和有效token长度 都 + 1
                        scan_token.len_x++;
                        MATRIX_LCD_TOKEN_CHANGE_FLAG = 1; // token令牌变化
                    }
                } else { // 是回退键
                    if (scan_token.len_x > 0) { // 有令牌值的时候
                        // 去掉最后的一个token 字符
                        scan_token.buf[scan_token.len - 1] = 0;
                        scan_token.len--; // token长度 -1

                        if ((scan_token.len_x == 5) || (scan_token.len_x == 9) || (scan_token.len_x == 13) || (scan_token.len_x == 17)) {
                            // 去掉 - 符号
                            scan_token.buf[scan_token.len - 1] = 0;
                            scan_token.len--; // token长度 再次 -1
                        }

                        scan_token.len_x--; // 有效长度 -1
                        MATRIX_LCD_TOKEN_CHANGE_FLAG = 1; // token令牌变化

                        if (scan_token.len_x == 0) { // 没有令牌之后直接退出token页面显示
                            scan_token.k_disp_dly  = 0 ; // 直接将页面显示时间设置为0 , 可以退出token显示界面
                            scan_token.k_timeout_dly = 0;
                        }
                    } else { // 没有有效令牌
                        // 重置轮显时间
                        //												Lcd_disp_mode = LCD_PAGE_DISP;
                        lcd_rotation_time = LCD_STANARD_ROTATION_TIME;
                    }
                }
            } else { // 是enter键,
                if (scan_token.len_x == 0) { // 单独按enter键, 令牌长度 = 0
                    // 重置轮显时间
                    lcd_rotation_time = LCD_STANARD_ROTATION_TIME;

                    // 短代码且 有子页面 , 手动切换子页面
                    if (Lcd_disp_mode == LCD_SHORT_CODE_MENU_DISP && lcd_child_disp_num) {
                        if (lcd_child_disp_index + 1 <= lcd_child_disp_num) {
                            lcd_child_disp_index++;
                            lcd_clean_unit();
                        } else {
                            lcd_child_disp_index = 1;
                            lcd_clean_unit();
                        }
                    }
                } else if (scan_token.len_x == 2) { // 短代码页面显示, 长度2
                    hex_to_string(scan_token.buf, 2, short_code_menu_coding_arr);
                    short_code_menu_coding_num = atoi(short_code_menu_coding_arr); // 获取输入的功能码
                    log_print1(LL_ALL, "page short code is:%d", short_code_menu_coding_num);
                    //										Lcd_disp_mode = LCD_SHORT_CODE_MENU_DISP;	// 切换到功能码显示模式
                    //										lcd_rotation_time = 10000;				// 模式持续 10s
                    lcd_disp_mode_code_menu();	// 切换到短代码功能页面模式
                } else if (scan_token.len_x == 5) {
                    // 低信用额度设置
                    memcpy(meter_data_buf, scan_token.buf, 6);
                    removeElementInArray((uint8_t *)meter_data_buf, 6, 4);  // 移除 '-'

                    if (memcmp("456", meter_data_buf, 3) == 0) { // 设置低信用阈值
                        EEPROM_STS_EVENT_DATA.lowlimit_credit = (meter_data_buf[3] - 0x30) * 10 + (meter_data_buf[4] - 0x30);
                        DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_lowlimit_credit);
                        memset(meter_data_buf, 0, sizeof(meter_data_buf));
                        METER_CHANGE_LOWER_CREDIT_FLAG = 1;
                        log_print1(LL_ALL, "set lowcredit limit suc");
                    }

                    // 设置额度较低时, 蜂鸣器的间隔时间
                    if (memcmp("123", meter_data_buf, 3) == 0) {
                        EEPROM_STS_EVENT_DATA.beep_lowcredit_interval = (meter_data_buf[3] - 0x30) * 10 + (meter_data_buf[4] - 0x30) ;
                        DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_lowlimit_credit_beep_interval);
                        memset(meter_data_buf, 0, sizeof(meter_data_buf));
                        METER_CHANGE_LOWER_CREDIT_FLAG = 1;
                        log_print1(LL_ALL, "set beep low interval suc");
                    }
                } else { // 如果是其他不完全的token ,或者不是2位短代码, 直接跳到错误界面
                    lcd_disp_mode_rst();
                    lcd_not_found_code_page();
                    scan_token.k_timeout_dly = 0; // token 设置过期清空
                }
            }
        } else { // 长度= 20
            if (key_result == 0x0d) { // enter键
                token_index = 0;
                memset(sts_token, 0, TOKEN_BUF_LEN);   // 清空bcd_token
                // 进入处理token的方法
                log_print1(LL_ALL, "start to handle token");

                // 将hex 数组转化成bcd码
                for (i = 0; i < 24; i++) {
                    // 跳过 '-'
                    if (i == 4 || i == 9 || i == 14 || i == 19) {
                        continue;
                    } else { // 数字token

                        // 将本次输入的token放进待存储的sts_token 中
                        sts_token[token_index] = scan_token.buf[i];
                        token_index++;
                    }
                }

                scan_token.enter = 1;
                lcd_disp_mode_rst();
                //								scan_token.k_timeout_dly = 0;	// token超时
            } else if (key_result == 0x08) { // 删除键
                // 减去一个字符
                // 去掉最后的一个token 字符
                scan_token.buf[scan_token.len - 1] = 0;
                scan_token.len--; // token长度 -1
                scan_token.len_x--; // 有效长度 -1
                MATRIX_LCD_TOKEN_CHANGE_FLAG = 1; // token令牌变化
                Lcd_disp_mode = LCD_KEY_TOKEN_DISP;
                scan_token.k_disp_dly = KEY_TIME;
                scan_token.k_timeout_dly = KEY_TIME;
            } else { // 数字键
                // 重置token字符界面保留时间,和token 超时时间
                scan_token.k_disp_dly = KEY_TIME;
                scan_token.k_timeout_dly = KEY_TIME;
            }
        }
    }
}


// 根据标记修改最低信用阈值
void change_lowlimit_credit_by_tag(void)
{
    if (METER_CHANGE_LOWER_CREDIT_FLAG == 1) {
        METER_CHANGE_LOWER_CREDIT_FLAG = 0;
        // 保存最低信用阈值
        DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_lowlimit_credit);
        lcd_disp_mode_target_page(LCD_CODE_79_ALARM_CREDIT_LOW_LIMIT);
        scan_token.k_timeout_dly = 0;
    }
}


/***********************************
按键初始化
***********************************/
void Key_Bord_Init(void)
{
    Key_EXTI_Mode();
}



/**************************************************************
	重入中断模式判断, 当按下按键之后, 之后判定到松开了按键,
	才可以重入按键中断模式
**************************************************************/
void MatrixKey_button_release()
{
    uint16_t port_value;

    // 如果有按钮按下
    if (MATRIX_BUTTON_PUSH_FLAG == 1) {
        port_value = 	GPIO_ReadInputData((uint32_t *)GPIOD);
        port_value &= MATRIX_ROW_KEY1 | MATRIX_ROW_KEY2 | MATRIX_ROW_KEY3 | MATRIX_ROW_KEY4;

        // 按钮松开,进入中断模式
        if (port_value == (MATRIX_ROW_KEY1 | MATRIX_ROW_KEY2 | MATRIX_ROW_KEY3 | MATRIX_ROW_KEY4)) {
            MATRIX_BUTTON_PUSH_FLAG = 0;

            if (MATRIX_BUTTON_PUSH_FLAG == 0) {
                Key_EXTI_Mode();
            }
        } else if (port_value == 0x0000) {
            MATRIX_BUTTON_PUSH_FLAG = 0;
        }
    }
}








