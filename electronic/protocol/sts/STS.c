#define _STS_C
#include "main.h"

// 令牌键值采集结构体
S_Token scan_token; 	
// 最新的token
uint8_t sts_token[21]; 	
// STS相关数据信息
Meter_STS_Info_T Meter_STS_Info;
// STS TID相关数据信息
Meter_STS_tid_Info_T Meter_STS_tid_Info;
// Token成功充值后的标志
uint8_t METER_TOKEN_CREDIT_AMOUNT_WAIT_SAVE_FLAG = 0;
// Token成功清除事件后的标志
uint8_t METER_TOKEN_CLEAN_WAIT_PROCESS_FLAG = 0;
// DLMS读写的Token
uint8_t DLMS_Token[35];



/**********************************************************************
**函数原型:	void Meter_STS_Server_Init(void)
**函数作用:	STS初始化函数
**入口参数:	无
**出口参数:	无
**备    注: 无
************************************************************************/
void Meter_STS_Server_Init(void)
{
	sts_token_init();
}
/**********************************************************************
**函数原型:	void meter_sts_config_init(sts_save_data_T* data)
**函数作用:	初始化sts初始配置
**入口参数:	sts_save_data_T* data 数据地址
**出口参数:	无
**备    注: 用于STS设置的初始化参数 用于EEPMROM初始化的时候
************************************************************************/
void meter_sts_config_init(sts_save_data_T* data)
{
    sts_save_data_T sts_config_init_data =
    {
        .m_code = 0,
        .KEN =  0XFF,
        .KRN = 1,
        .KeyType = 0,//0:DITK,1:DDTK,2:DUTK,3:DCTK
        .min_tid = 0x5A45A1,
        .meter_key = "1111111111111111",
        .DRN = "00000000000",
        .MaxCredit = 1000000,
        .SGC = 123456,
        .kct_timeout = 300,
        .TariffRate = 1,
    };
    memcpy(data, &sts_config_init_data, sizeof(sts_config_init_data));
    // STS默认付费类型为CREDIT
    Meter_STS_Info.charge_type = PROCESS_CREDIT;
	// 给定默认的预付费值
	Meter_STS_Info.credit.current_credit = 0.2;
	Meter_STS_Info.currency.current_currency = 0.2;
	// 初始化低信用额度kwh
	Meter_STS_Info.lowlimit = 5;
}

// sts 输入token的清空
void sts_token_clear(void)
{
	memset(&scan_token, 0, sizeof(scan_token));
//    memset(scan_token.buf, 0, sizeof(scan_token.buf));
//    scan_token.len = 0;
//    scan_token.len_x = 0;
//    scan_token.k_disp_dly = 0;
//    scan_token.k_timeout_dly = 0;
//    scan_token.enter  = 0;
}

/*****************************************************************************************************
Name: void sts_token_handle(uint8_t * token)
Function:  处理输入的20位 token, token是bcd码
Input:
Output:
Note:
*****************************************************************************************************/
void sts_token_handle(uint8_t * token)
{
    uint8_t i, j, data_index = 0;
    uint8_t zeroArr[100] = {0};
    int addr = 0;
    int parse_result;

    // 如果token输入进来， 进行处理
    if (scan_token.enter == 1)
    {
        // 解析token
        // 调用解析token 函数, 并处理
        parse_result = DecryptToken((char *)token, Meter_STS_Info.sts_save_data.meter_key);

        if(parse_result != 1)
        {
            log_print(LL_ALL, "AT+TOKENSTA=2");
        }

        Lcd_disp_mode = LCD_TOKEN_RESULT;
        uw_token_result_1ms = 3000;
        sts_token_clear();
    }
}

/**********************************************************************
**函数原型:	void STS_prepaid_amount_storage(uint8_t Type)
**函数作用:	根据种类存储充值数据
**入口参数:	uint8_t Type	充值的类型
**出口参数:	无
**备    注:	可以自己修改成自己的存储方式,分别存储，这里没做
************************************************************************/
void STS_prepaid_amount_storage(uint8_t Type)
{
    // 根据种类存储数据
    // 用量
    if (Type == KWH)
    {
        // 相关的存储函数

    }
    // 金额
    else if (Type == CURRENCY)
    {
        // 相关的存储函数

    }
}

/**********************************************************************
**函数原型:	void STS_clean_event_process(void)
**函数作用:	STS清除事件的处理函数
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void STS_clean_event_process(void)
{
    if (METER_TOKEN_CLEAN_WAIT_PROCESS_FLAG == 1)
    {
        METER_TOKEN_CLEAN_WAIT_PROCESS_FLAG = 0;
        // 这里执行需要清除的事件
		LED_FXZS(0);
        Meter_STS_Info.Tamper_Config.tamper_event = 0;
        eeprom_stroage_process(Operation_Write, User_Prepay_Charge, (uint8_t*)&Meter_STS_Info, sizeof(Meter_STS_Info));
    }
}

/**********************************************************************
**函数原型:	void STS_token_analysis_process(void)
**函数作用:	STS充值解析成功后的处理
**入口参数:	无
**出口参数:	无
**备    注: 主要是对预付费相关的处理和存储
************************************************************************/
void STS_token_analysis_process(void)
{
    if (METER_TOKEN_CREDIT_AMOUNT_WAIT_SAVE_FLAG == 1)
    {
        float charge = 0;
        sts_soe_t* tid;
        METER_TOKEN_CREDIT_AMOUNT_WAIT_SAVE_FLAG = 0;

        // 根据充值类型做处理
        // 充值余量的处理
        if (Meter_STS_Info.charge_type == PROCESS_CREDIT)
        {
            tid = &Meter_STS_tid_Info.TID_credit;

            // Token解析的时候是放大10倍的
            charge = sts_token_data.amount / 10.0;
            // 当前余量更新
            Meter_STS_Info.credit.current_credit += charge;
            // 历史总充值余量更新
            Meter_STS_Info.credit.total_credit += charge;
            // 余量充值Token数量更新
            Meter_STS_Info.credit.credit_token_total_num += 1;

            log_print(LL_ALL, "User Purchases:%d(%s)", sts_token_data.amount, sts_token_data.unit);
            log_print(LL_ALL, "current credit:%.2f", Meter_STS_Info.credit.current_credit);
            log_print(LL_ALL, "total credit:%.2f", Meter_STS_Info.credit.total_credit);
        }
        // 充值金额的处理
        else if (Meter_STS_Info.charge_type == PROCESS_CURRENCY)
        {
            tid = &Meter_STS_tid_Info.TID_currency;

            // Token解析的时候已经处理过了 金额可以直接用
            charge = sts_token_data.currency;
            // 当前金额更新
            Meter_STS_Info.currency.current_currency += charge;
            // 历史总充值金额更新
            Meter_STS_Info.currency.total_currency += charge;
            // 金额充值Token数量更新
            Meter_STS_Info.currency.currency_token_total_num += 1;

            log_print(LL_ALL, "User Purchases:%.2f(%s)", sts_token_data.currency, sts_token_data.unit);
            log_print(LL_ALL, "current currency:%.2f", Meter_STS_Info.currency.current_currency);
            log_print(LL_ALL, "total currency:%.2f", Meter_STS_Info.currency.total_currency);
        }

        // 这里是对充值完的数据存储
        eeprom_stroage_process(Operation_Write, User_Prepay_Charge, (uint8_t*)&Meter_STS_Info, sizeof(Meter_STS_Info));

        // 存储TID
        sts_token_save_soe_data(Meter_STS_Info.charge_type, tid->Soe_TID);
        WDT_Clear();
    }
}

/**********************************************************************
**函数原型:	void CheckMeter_Factory_Change(void)
**函数作用:	校完表 场内的模式切换流程
**入口参数:	无
**出口参数:	无
**备    注: 上220v 在场内模式下,上下盖都合盖60秒后 退出场内
************************************************************************/
void CheckMeter_Factory_Change(void)
{
    // 场内模式下
    if (MainData.em_special.changnei == 1)
    {
        // 上下盖都是关盖的情况下
        if ((cover2_UP_get == 0) &&
                (cover3_DOWN_get == 0))
        {
            if (METER_FACTORY_MODE_CHANGE_FLAG == 0)
            {
                METER_FACTORY_MODE_CHANGE_FLAG = 1;
                uw_factory_change_flag_1ms = 60000;
            }
        }
        else
        {
            METER_FACTORY_MODE_CHANGE_FLAG = 0;
            uw_factory_change_flag_1ms = 60000;
        }

        // 倒计时到了 退出场内模式 并设置默认参数
        if (uw_factory_change_flag_1ms == 0 && METER_FACTORY_MODE_CHANGE_FLAG == 1)
        {
            METER_FACTORY_MODE_CHANGE_FLAG = 0;

			// Tamper的触发阈值默认值
			// 参数 Vn:220V		Ib:5A	Imax:60A
			Meter_STS_Info.Tamper_Config.Tamper_Config_OverVolt = 253.0;		// 过压	115%Vn
			Meter_STS_Info.Tamper_Config.Tamper_Config_OverPower = 13200.0;		// 过载 Vn*Imax
			Meter_STS_Info.Tamper_Config.Tamper_Config_OverCurrent = 60.0;		// 过流 Imax
			Meter_STS_Info.Tamper_Config.Tamper_Config_LowVolt = 154.0;			// 欠压 70%Vn
			Meter_STS_Info.Tamper_Config.Tamper_Config_reverse_mode = 1;		// 默认打开反向电流Tamper检测
			Meter_STS_Info.Tamper_Config.Tamper_Config_Lowtemp = -45;			// 低温
			Meter_STS_Info.Tamper_Config.Tamper_Config_Hightemp = 75;			// 高温
			// STS默认付费类型为CREDIT
			Meter_STS_Info.charge_type = PROCESS_CREDIT;
			// 给定默认的预付费值
			Meter_STS_Info.credit.current_credit = 0.2;
			Meter_STS_Info.currency.current_currency = 0.2;
			// 初始化低信用额度kwh
			Meter_STS_Info.lowlimit = 5;			
			eeprom_stroage_process(Operation_Write, User_Prepay_Charge, (uint8_t*)&Meter_STS_Info, sizeof(Meter_STS_Info));			
			// 退出场内
            MainData.em_special.changnei = 0;
			eeprom_stroage_process(Operation_Write, Running_Status, (uint8_t*)&MainData.em_special, sizeof(MainData.em_special));	                   
			usart_init();
        }
    }
}

/**********************************************************************
**函数原型:	void meter_sts_handle_work(void)
**函数作用:	STS相关的处理流程
**入口参数:	无
**出口参数:	无
**备    注: 放在主循环中
************************************************************************/
void meter_sts_handle_work(void)
{
	if (MainData.prepay_info.prepay_mode == 1)
	{
//		S50IC_perform();					// IC卡Token充值
		sts_token_handle(sts_token);		// 处理输入的token bcd
		Meter_STS_Token_Result_Display();	// Token的解析页面显示
		STS_token_analysis_process();		// token 充值成功后的处理流程
		STS_clean_event_process();			// token 事件清除后的处理流程
		cur_credit_zero_relayprc();			// credit为0 时, 关阀
		beep_handle_low_credit();			// 低信用告警
	}
	Meter_Tamper_Check_process();		// Tamper的检测
	Meter_STS_Tamper_Display();			// Tamper触发后的页面显示
	CheckMeter_Factory_Change();		// 场内外的自动切换
}


/**********************************继电器相关处理**********************************/
/**********************************************************************
**函数原型: void Meter_Tamper_relay_process(void)
**函数作用:	Tamper触发后的继电器处理
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void Meter_Tamper_relay_process(void)
{
	uint8_t relay_should_on = 0;  // 继电器是否开合闸的状态
	float remaining_balance = 0;  // 统一存储剩余额度，避免重复判断
	
	// 预付费的判断
	if (MainData.prepay_info.prepay_mode == 1)
	{
		// 1.根据计费类型，获取对应的剩余额度
		if (Meter_STS_Info.charge_type == PROCESS_CREDIT)
		{
			remaining_balance = Meter_STS_Info.credit.current_credit;
		}
		else
		{
			remaining_balance = Meter_STS_Info.currency.current_currency;
		}

		// 2.判断Tamper状态、剩余额度以及远程控制的组合状态
		relay_should_on = (Meter_STS_Info.Tamper_Config.tamper_event == 0 && remaining_balance > 0 && MainData.em_special.realy_control_status == Relay_ON) ? 1 : 0;
	}
	// 后付费的判断
	else
	{
		// 2.判断Tamper状态和远程控制的组合状态
		relay_should_on = (Meter_STS_Info.Tamper_Config.tamper_event == 0 && MainData.em_special.realy_control_status == Relay_ON) ? 1 : 0;
	}
	
    // 3.继电器做对应处理
    if (relay_should_on != RELAY_STATE)
    {
        if (relay_should_on)
        {
            relay_on();
        }
        else
        {
            relay_off();
			// 有Tamper 灯常亮提示
			LED_FXZS(1);
			// 记录最后一次是因为什么Tamper拉闸
			eeprom_stroage_process(Operation_Write, User_Prepay_Charge, (uint8_t*)&Meter_STS_Info, sizeof(Meter_STS_Info));
        }
    }
}


/**********************************************************************
**函数原型:	void Meter_Tamper_Check_process(void)
**函数作用:	Tamper的检测和继电器处理
**入口参数:	无
**出口参数:	无
**备    注: 无
************************************************************************/
uint8_t Meter_Tamper_check_preprocess(uint8_t* cnt)
{
	*cnt = *cnt + 1;
	if (*cnt >= 5)
	{
		*cnt = 0;
		return 1;
	}
		
	else
		return 0;
}
void Meter_Tamper_Check_process(void)
{
    // 场外模式下才有Tamper触发机制
    if (MainData.em_special.changnei == 0)
    {
        // 此处增加Tamper的触发
        // 例如说欠压、过压、过流的判断
        // 也可以在对应的地方置标志位	Meter_STS_Info.tamper_event = (自己的宏定义标志)
		// 过压
		if (EM_Read_Module.ReadAlarm.ReadRegister_T.Readflag.High_V)
		{
			Meter_STS_Info.Tamper_Config.tamper_event = FLAG_TAMPER_OVERVOLT;
		}
		// 欠压
		if (EM_Read_Module.ReadAlarm.ReadRegister_T.Readflag.Low_V)
		{
			Meter_STS_Info.Tamper_Config.tamper_event = FLAG_TAMPER_LOWVOLT;
		}
		// 过流
		if (EM_Read_Module.ReadAlarm.ReadRegister_T.Readflag.Overcurrent)
		{
			Meter_STS_Info.Tamper_Config.tamper_event = FLAG_TAMPER_OVERCURRENT;
		}
		// 过载
		if (EM_Read_Module.ReadAlarm.ReadRegister_T.Readflag.Overload)
		{
			Meter_STS_Info.Tamper_Config.tamper_event = FLAG_TAMPER_OVERPOWER;
		}
		// 反向
		if (Meter_STS_Info.Tamper_Config.Tamper_Config_reverse_mode == 1)
		{
			if ((EM_Read_Module.ReadAlarm.ReadRegister_T.Readflag.Reverse_I_A) ||
				(EM_Read_Module.ReadAlarm.ReadRegister_T.Readflag.Reverse_I_B) ||
				(EM_Read_Module.ReadAlarm.ReadRegister_T.Readflag.Reverse_I_C))
			{
				Meter_STS_Info.Tamper_Config.tamper_event = FLAG_TAMPER_REVERSE;
			}
		}
		// 旁路
		if (EM_Read_Module.ReadAlarm.ReadRegister_T.Readflag.Currentbypass)
		{
			Meter_STS_Info.Tamper_Config.tamper_event = FLAG_TAMPER_BYPASS;
		}
		// 掉零线
		if (EM_Read_Module.ReadAlarm.ReadRegister_T.Readflag.NeutralErr)
		{
			Meter_STS_Info.Tamper_Config.tamper_event = FLAG_TAMPER_NEUTRALERR;
		}
		// 缺相
		if ((EM_Read_Module.ReadAlarm.ReadRegister_T.Readflag.Miss_U_A) ||
			(EM_Read_Module.ReadAlarm.ReadRegister_T.Readflag.Miss_U_B) ||
			(EM_Read_Module.ReadAlarm.ReadRegister_T.Readflag.Miss_U_C)) 
		{
			Meter_STS_Info.Tamper_Config.tamper_event = FLAG_TAMPER_MISS_VOLT;
		}
		// 高温
		if (EM_Read_Module.ReadAlarm.ReadRegister_T.Readflag.hightemp)
		{
			Meter_STS_Info.Tamper_Config.tamper_event = FLAG_TAMPER_HIGHTEMP;
		}
		// 低温
		if (EM_Read_Module.ReadAlarm.ReadRegister_T.Readflag.lowtemp)
		{
			Meter_STS_Info.Tamper_Config.tamper_event = FLAG_TAMPER_LOWTEMP;
		}

        // 继电器的处理
        Meter_Tamper_relay_process();
    }
}

/**********************************屏幕相关显示**********************************/
/**********************************************************************
**函数原型:	void Meter_STS_Token_Result_Display(void)
**函数作用:	Token解析后的屏幕显示
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void Meter_STS_Token_Result_Display(void)
{
    if (Lcd_disp_mode == LCD_TOKEN_RESULT)
    {
        if (sts_token_data.TokenResult == Accept && sts_token_data.AuthenticationResult == Authentic
                && sts_token_data.ValidationResult == Valid)   // token接受
        {
            Down_Character_Reload_down("ACCEPT");
        }
        else if (sts_token_data.ValidationResult == UsedError)  	// token使用过
        {
            Down_Character_Reload_down("  USED  ");
        }
        else if (sts_token_data.ValidationResult == OldError)  	// token 过期
        {
            Down_Character_Reload_down("  OLD  ");
        }
        else  	// 其他错误
        {
            Down_Character_Reload_down("REJECT");
        }
    }

    // 时间到了 切换会正常显示模式
    if (uw_token_result_1ms == 0 && Lcd_disp_mode == LCD_TOKEN_RESULT)
    {
        Lcd_disp_mode = LCD_PAGE_DISP;
    }
}

/**********************************************************************
**函数原型:	void Meter_STS_Tamper_Display(void)
**函数作用:	Tamper触发后的屏幕显示
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void Meter_STS_Tamper_Display(void)
{
	// 有Tamper
	// 无切页显示
	// 无键盘输入按键
	// 无Token处理显示结果
	// 不是场内
	if ((Meter_STS_Info.Tamper_Config.tamper_event != 0) &&
		(uw_tamper_disp_1ms == 0) &&
		(scan_token.k_disp_dly) == 0 &&
		(uw_token_result_1ms == 0) &&
		(MainData.em_special.changnei == 0))
	{
		LCD_Clean_unit();
		Lcd_disp_mode = LCD_TAMPER_DISP;
		// 欠费
		if (METER_CREDIT_EQ_ZERO_RELAY_FLAG == 1)
		{
			Down_Character_Reload_down("NOCREDIT");
		}
        // 上盖
        else if (Meter_STS_Info.Tamper_Config.tamper_event == FLAG_TAMPER_METER_COVER)
        {
            Down_Character_Reload_down("ERR-001");
        }
        // 下盖
        else if (Meter_STS_Info.Tamper_Config.tamper_event == FLAG_TAMPER_TERMINAL_COVER)
        {
            Down_Character_Reload_down("ERR-002");
        }
        // 过压
        else if (Meter_STS_Info.Tamper_Config.tamper_event == FLAG_TAMPER_OVERVOLT)
        {
            Down_Character_Reload_down("ERR-003");
        }
        // 欠压
        else if (Meter_STS_Info.Tamper_Config.tamper_event == FLAG_TAMPER_LOWVOLT)
        {
            Down_Character_Reload_down("ERR-004");
        }
        // 过流
        else if (Meter_STS_Info.Tamper_Config.tamper_event == FLAG_TAMPER_OVERCURRENT)
        {
            Down_Character_Reload_down("ERR-005");
        }
        // 过载
        else if (Meter_STS_Info.Tamper_Config.tamper_event == FLAG_TAMPER_OVERPOWER)
        {
            Down_Character_Reload_down("ERR-006");
        }
        // 反向
        else if (Meter_STS_Info.Tamper_Config.tamper_event == FLAG_TAMPER_REVERSE)
        {
            Down_Character_Reload_down("ERR-007");
        }
		// 旁路
		else if (Meter_STS_Info.Tamper_Config.tamper_event == FLAG_TAMPER_BYPASS)
		{
			Down_Character_Reload_down("ERR-008");
		}
		// 掉零线
		else if (Meter_STS_Info.Tamper_Config.tamper_event == FLAG_TAMPER_NEUTRALERR)
		{
			Down_Character_Reload_down("ERR-009");
		}
		// 缺相
		else if (Meter_STS_Info.Tamper_Config.tamper_event == FLAG_TAMPER_MISS_VOLT)
		{
			Down_Character_Reload_down("ERR-010");
		}
		// 磁干扰
		else if (Meter_STS_Info.Tamper_Config.tamper_event == FLAG_TAMPER_MAGNETIC)
		{
			Down_Character_Reload_down("ERR-011");
		}
		// 高温
		else if (Meter_STS_Info.Tamper_Config.tamper_event == FLAG_TAMPER_HIGHTEMP)
		{
			Down_Character_Reload_down("ERR-012");
		}
		// 低温
		else if (Meter_STS_Info.Tamper_Config.tamper_event == FLAG_TAMPER_LOWTEMP)
		{
			Down_Character_Reload_down("ERR-013");
		}
		// 相位连接错误 
		else if (Meter_STS_Info.Tamper_Config.tamper_event == FLAG_TAMPER_PHASEERR)
		{
			Down_Character_Reload_down("ERR-014");
		}
		// 告警
		else if (Meter_STS_Info.Tamper_Config.tamper_event == FLAG_TAMPER_ALARM)
		{
			Down_Character_Reload_down("ERR-015");
		}
	}
}




/**********************************相关AT指令**********************************/
#include "at.h"
/*****************************************************************************************************
 **** @defgroup: AT_CMD_EXPORT("AT+STSPREPAY", "=<MODE>", NULL, at_stsprepay_query, at_stsprepay_setup, NULL);
 **** @brief   : STS预付费种类
******************************************************************************************************/
static at_result_t at_stsprepay_query(void)
{
    if (Meter_STS_Info.charge_type == PROCESS_CREDIT)
    {
        log_print(LL_ALL, "AT+STS_PREPAY = CREDIT");
    }
    else
    {
        log_print(LL_ALL, "AT+STS_PREPAY = PROCESS_CURRENCY");
    }

    return AT_RESULT_OK;
}

static at_result_t at_stsprepay_setup(const char *args)
{
    if (strstr(args, "=CREDIT") != NULL)
    {
        Meter_STS_Info.charge_type = PROCESS_CREDIT;
    }
    else
    {
        if (strstr(args, "=CURRENCY") != NULL)
        {
            Meter_STS_Info.charge_type = PROCESS_CURRENCY;
        }
        else
        {
            return AT_RESULT_PARSE_FAILE;
        }
    }

    at_stsprepay_query();
    eeprom_stroage_process(Operation_Write, User_Prepay_Charge, (uint8_t*)&Meter_STS_Info, sizeof(Meter_STS_Info));
    return AT_RESULT_OK;
}

AT_CMD_EXPORT("AT+STSPREPAY", "=<MODE>", NULL, at_stsprepay_query, at_stsprepay_setup, NULL);


/*****************************************************************************************************
 **** @defgroup: AT_CMD_EXPORT("AT+STSPREPAY", "=<MODE>", NULL, at_stsprepay_query, at_stsprepay_setup, NULL);
 **** @brief   : STS预付费种类
******************************************************************************************************/
static at_result_t at_ststamperconfig_query(void)
{
	log_print(LL_ALL, "current:%.2f", Meter_STS_Info.credit.current_credit);
	log_print(LL_ALL, "total current:%.2f", Meter_STS_Info.credit.total_credit);
    log_print(LL_ALL, "Tamper:%X", Meter_STS_Info.Tamper_Config.tamper_event);    
	log_print(LL_ALL, "OVERVOLT:%.2f", Meter_STS_Info.Tamper_Config.Tamper_Config_OverVolt);
    log_print(LL_ALL, "LOWVOLT:%.2f", Meter_STS_Info.Tamper_Config.Tamper_Config_LowVolt);
    log_print(LL_ALL, "OVERPOWER:%.2f", Meter_STS_Info.Tamper_Config.Tamper_Config_OverPower);
    log_print(LL_ALL, "OVERCURRENT:%.2f", Meter_STS_Info.Tamper_Config.Tamper_Config_OverCurrent);
	
    if (Meter_STS_Info.Tamper_Config.Tamper_Config_reverse_mode == 1)
        log_print(LL_ALL, "REVERSEMODE:ON");
    else
        log_print(LL_ALL, "REVERSEMODE:OFF");	
    return AT_RESULT_OK;
}

static at_result_t at_ststamperconfig_setup(const char *args)
{
    int i;
    char Tamper[15];
    float Config;
    i = at_req_parse_args(args, "%15[^,],%f", Tamper, &Config);

    if (i != 2)
        return AT_RESULT_PARSE_FAILE;

	
    // 自己增加对应的设置
    if (strstr(Tamper, "OVERVOLT") != NULL)
    {
        Meter_STS_Info.Tamper_Config.Tamper_Config_OverVolt = Config;
    }
    else if (strstr(Tamper, "LOWVOLT") != NULL)
    {
        Meter_STS_Info.Tamper_Config.Tamper_Config_LowVolt = Config;
    }
    else if (strstr(Tamper, "OVERPOWER") != NULL)
    {
        Meter_STS_Info.Tamper_Config.Tamper_Config_OverPower = Config;
    }
    else if (strstr(Tamper, "OVERCURRENT") != NULL)
    {
        Meter_STS_Info.Tamper_Config.Tamper_Config_OverCurrent = Config;
    }
    else if (strstr(Tamper, "MODE") != NULL)
    {
        Meter_STS_Info.Tamper_Config.Tamper_Config_reverse_mode = Config;
    }
    else
    {
        log_print(LL_ALL, "Input Err");
        return AT_RESULT_PARSE_FAILE;
    }	
	
    at_ststamperconfig_query();
    eeprom_stroage_process(Operation_Write, User_Prepay_Charge, (uint8_t*)&Meter_STS_Info, sizeof(Meter_STS_Info));
    return AT_RESULT_OK;
}

AT_CMD_EXPORT("AT+TAMPERCONFIG", "=<Config>,<parameter>", NULL, at_ststamperconfig_query, at_ststamperconfig_setup, NULL);

//删除字符串中的空格
void str_del_space (char *str)
{
    if(str == NULL) return;

    char * str_c = str;
    uint8_t i = 0, j = 0;

    for(i = 0; str[i] != '\0'; i++)
    {
        if(str[i] != ' ')
            str_c[j++] = str[i];

    }

    str_c[j] = '\0';
    str = str_c;
}

static at_result_t token_setup(const char *args)
{
    int i;
    char buf[32] = {0};
    char token[25] = {0};
    //查询数据是否超出限制
    i = at_req_parse_args(args, "=%[^,]", buf);

    if (i != 1)
        return AT_RESULT_PARSE_FAILE;

    str_del_space(buf);

    for (uint8_t j = 0; j < 20; j ++)
    {
        token[j] = buf[j];
    }

	scan_token.enter = 1;
	sts_token_handle((uint8_t*)token);

    return AT_RESULT_OK;
}

AT_CMD_EXPORT("AT+TOKEN", "=<token1>", NULL, NULL, token_setup, NULL)

static at_result_t token_clean(const char *args)
{
    int i;

    if (strstr(args, "CLEAN") != NULL)
    {
        sts_his_tid_buffer_clean();
		// STS默认付费类型为CREDIT
		Meter_STS_Info.charge_type = PROCESS_CREDIT;
		// 给定默认的预付费值
		Meter_STS_Info.credit.current_credit = 0.2;
		Meter_STS_Info.credit.total_credit = 0.2;
		// 初始化低信用额度kwh
		Meter_STS_Info.lowlimit = 5;
		Meter_STS_Info.Tamper_Config.Tamper_Config_OverVolt = 253.0;		// 过压	115%Vn
		Meter_STS_Info.Tamper_Config.Tamper_Config_OverPower = 13200.0;		// 过载 Vn*Imax
		Meter_STS_Info.Tamper_Config.Tamper_Config_OverCurrent = 60.0;		// 过流 Imax
		Meter_STS_Info.Tamper_Config.Tamper_Config_LowVolt = 154.0;			// 欠压 70%Vn
		Meter_STS_Info.Tamper_Config.Tamper_Config_reverse_mode = 1;		// 默认打开反向电流Tamper检测
		Meter_STS_Info.Tamper_Config.Tamper_Config_Lowtemp = -45;			// 低温
		Meter_STS_Info.Tamper_Config.Tamper_Config_Hightemp = 75;			// 高温
		eeprom_stroage_process(Operation_Write, User_Prepay_Charge, (uint8_t*)&Meter_STS_Info, sizeof(Meter_STS_Info));

    }

    return AT_RESULT_OK;
}

AT_CMD_EXPORT("AT+TID", "=<token>", NULL, NULL, token_clean, NULL)

static at_result_t at_credit_query(void)
{
	at_server_printfln("AT+CREDIT=%.2f", Meter_STS_Info.credit.current_credit);
    return AT_RESULT_OK;
}

static at_result_t at_credit_setup(const char *args)
{
	uint8_t i;
	float credit;
	
	i = at_req_parse_args(args, "=%f", &credit);
	
	if ((i != 1))
		return AT_RESULT_CHECK_FAILE;

	Meter_STS_Info.credit.current_credit = credit;
	
	at_credit_query();
    return AT_RESULT_OK;
}

AT_CMD_EXPORT("AT+CREDIT", "=<MODE>", NULL, at_credit_query, at_credit_setup, NULL);


