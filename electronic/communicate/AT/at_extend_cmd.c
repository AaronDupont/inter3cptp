/*****************************************************************************************************
****公司名称：■无锡中仪智能科技有限公司
****文件名称：■at_extend_cmd.c
****摘    要：■AT指令代码扩展指令代码
****作	  者：■杨爱祥
****联系方式：■18651577416
****更新记录：
----20200224：1、扩展命令代码；
------------：2、扩展命令见列表；
----20200401：1、在测试模式下，有一些参数无法读取，需要做判别；
------------：2、AT+THRESHOLD命令；
------------：2、AT+LCDBAT命令；
------------：3、AT+BAT命令；
------------：4、AT+VALVE命令；
----20200331：1、增加LORAWAN和NB识别；
------------：2、优化 AT+CONFIG 指令,兼容LORAWAN和NB;
----20200511：1、增加AT+PRESSURE命令；
----20200601：1、增加AT+WAY命令；
----20200609：1、增加AT+REPORT命令；
----20200821：1、独立AT+COFF命令；
----20200824：1、增加AT+TEMP命令；
------------：2、增加AT+DATA命令；
******************************************************************************************************/
#include "at.h"
#include "debug.h"
#include "load_profile.h"
#include "systick.h"
#include "ctype.h"
#include "sts.h"


/*****************************************************************************************************
函数名称：	AT_CMD_EXPORT("AT+TRANS", "=<buf>", NULL, NULL, at_trans_setup, NULL)
函数功能：	扩展指令-AT+TRANS
备	  注：	通讯板透传
******************************************************************************************************/

static at_result_t at_trans_setup(const char *args)
{
	int i , len;
	char * result ;
	char buf[255] = {0};
	i = at_req_parse_args(args , "=\"%s" , buf);
	result= strstr(args , "\"");
	

	if(result != NULL)
	{
		len = strlen(buf);
		uart_mz_sendBuf((uint8_t *)buf , len - 1 );
		uart_mz_sendBuf((uint8_t *)AT_CMD_END_MARK , 2);
	}else{
		return AT_RESULT_FAILE;
	}
	


	return AT_RESULT_OK;
}
AT_CMD_EXPORT("AT+TRANS", "=[buf]", NULL, NULL, at_trans_setup, NULL)



/*****************************************************************************************************
函数名称：	AT_CMD_EXPORT("AT+METERID", "=<n>", NULL, meter_id_query, meter_id_setup, NULL)
函数功能：	扩展指令-AT+METERID
备	  注：	表号读写
******************************************************************************************************/
static at_result_t meter_id_query(void)
{
	char meternum[15];
	memset(meternum, '\0', sizeof(meternum));
	memcpy(meternum, &MainData.meter_info.meter_num, sizeof(meternum));
	at_server_printfln("meter id:%s" , meternum);
	return AT_RESULT_OK;
}

static at_result_t meter_id_setup(const char *args)
{
	int i,length;
	char meternum[15];
	i = at_req_parse_args(args , "=%s" , meternum);
	length = strlen(meternum);
	if ((i != 1) || (length < 10) || length > 14)
	return AT_RESULT_PARSE_FAILE;

	memcpy(&MainData.meter_info.meter_num, meternum, sizeof(meternum));
	
	eeprom_stroage_process(Operation_Write, Config_MeterInfo, (uint8_t*)&MainData.meter_info, sizeof(MainData.meter_info));
	
	at_server_printfln("meter id:%s" , meternum);

	return AT_RESULT_OK;
}
AT_CMD_EXPORT("AT+METER", "=<n>", NULL, meter_id_query, meter_id_setup, NULL)


/*****************************************************************************************************
函数名称：	AT_CMD_EXPORT("AT+METERID", "=<n>", NULL, meter_id_query, meter_id_setup, NULL)
函数功能：	扩展指令-AT+METADATA
备	  注：	设备信息读取
******************************************************************************************************/
static at_result_t meter_metadata_query(void)
{
	Flash_Info_T Flash_Info;
	flash_Read((uint8_t *)&Flash_Info, FLASH_SYSTEM_INFO_START_ADDR, FLASH_SYSTEM_INFO_DATASIZE);
	log_print(LL_ALL, "1. Flash size    	: %lu byte (%.1f MB)", Flash_Info.flashsize, (float)Flash_Info.flashsize / (1024 * 1024));  // 字节 → MB转换
	log_print(LL_ALL, "2. Flash sector cnt  	: %hu      (4096byte)", Flash_Info.sectorsize);
	log_print(LL_ALL, "3. version          	: %s", Flash_Info.Version);
	log_print(LL_ALL, "4. flashmodel      	: %s", Flash_Info.flashmodel);
	return AT_RESULT_OK;
}
AT_CMD_EXPORT("AT+METADATA", "=<n>", NULL, meter_metadata_query, NULL, NULL)
/*****************************************************************************************************
函数名称：	static at_result_t at_valve_setup(const char *args)
函数功能：	扩展指令-AT+VALVE
备	  注：	控制继电器
******************************************************************************************************/
////eg:AT+VALVE=ON
////eg:AT+VALVE=OFF
static at_result_t at_valve_query(void)
{
	if (EM_SPECIAL.relay_state == 1)
	{
		log_print(LL_ALL, "AT+VALVE=ON");
	}
	else 
	{
		log_print(LL_ALL, "AT+VALVE=OFF");
	}
	return AT_RESULT_OK;
}

static at_result_t at_valve_setup(const char *args)
{
	if (strstr(args, "=ON") != NULL)
	{
		relay_on();
	}
	else
	{
		if (strstr(args, "=OFF") != NULL)
		{
			relay_off();
		}
		else
		{
			return AT_RESULT_PARSE_FAILE;
		}
	}

	
	return AT_RESULT_OK;
}
AT_CMD_EXPORT("AT+VALVE", "=<ON/OFF>", NULL, at_valve_query, at_valve_setup, NULL);
/*****************************************************************************************************
函数名称：	AT_CMD_EXPORT("AT+METERKEY", "=<n>", NULL, meter_key_query, meter_key_setup, NULL)
函数功能：	扩展指令-AT+METERKEY
备	  注：	METERKEY的查询 更改
******************************************************************************************************/
static at_result_t meter_key_query(void)
{
    at_server_printfln("sts_meter key:%s", Meter_STS_Info.sts_save_data.meter_key);
    return AT_RESULT_OK;
}

static at_result_t meter_key_setup(const char *args)
{
    int i;

    i = at_req_parse_args(args, "=%s", Meter_STS_Info.sts_save_data.meter_key);

    if (i != 1)
        return AT_RESULT_PARSE_FAILE;

	eeprom_stroage_process(Operation_Write, User_Prepay_Charge, (uint8_t*)&Meter_STS_Info, sizeof(Meter_STS_Info));
    at_server_printfln("sts_meter key:%s", Meter_STS_Info.sts_save_data.meter_key);

    return AT_RESULT_OK;
}
AT_CMD_EXPORT("AT+METERKEY", "=<n>", NULL, meter_key_query, meter_key_setup, NULL)


/*****************************************************************************************************
 **** @defgroup: AT_CMD_EXPORT("AT+ICID", "=<ID>", NULL, at_icid_query, at_icid_setup, NULL);
 **** @brief   : 存储该表对应IC卡id
******************************************************************************************************/
static at_result_t at_icid_query(void)
{
    at_server_printfln("+ICID: serial id %08X ", MainData.prepay_info.ic_config.ic_serial);
    return AT_RESULT_OK;
}

static at_result_t at_icid_setup(const char *args)
{
    int i;
    uint32_t data;
    i = at_req_parse_args(args, "=%X", &data);

    if (i != 1) 
	{
        return AT_RESULT_PARSE_FAILE;
    }

    if (data != MainData.prepay_info.ic_config.ic_serial) 
	{
        MainData.prepay_info.ic_config.ic_serial = data;
		eeprom_stroage_process(Operation_Write, User_Prepay_Config, (uint8_t*)&MainData.prepay_info, sizeof(MainData.prepay_info));
    }

    at_server_printfln("+ICID: serial id %08X ", MainData.prepay_info.ic_config.ic_serial);
    return AT_RESULT_OK;
}

AT_CMD_EXPORT("AT+ICID", "=<ID>", NULL, at_icid_query, at_icid_setup, NULL);

/*****************************************************************************************************
 **** @defgroup: AT_CMD_EXPORT("AT+ICPWD", "=<ID>", NULL, at_icid_query, at_icid_setup, NULL);
 **** @brief   : 存储该表对应IC卡密码
******************************************************************************************************/
static at_result_t at_icpwd_query(void)
{
    log_print(LL_ALL, "+ICPWD: ");

    for (int i = 0; i < 6; i++) 
	{
        log_print(LL_ALL ,"%02X", MainData.prepay_info.ic_config.password[i]);
    }

    log_print(LL_ALL , "\r\n");
    return AT_RESULT_OK;
}

// 将两个字符转换为十六进制字节（如 "12" -> 0x12）
uint8_t hexCharsToByte(const char *str)
{
    uint8_t high = isdigit(str[0]) ? (str[0] - '0') : (tolower(str[0]) - 'a' + 10);
    uint8_t low  = isdigit(str[1]) ? (str[1] - '0') : (tolower(str[1]) - 'a' + 10);
    return (high << 4) | low;
}

static at_result_t at_icpwd_setup(const char *args)
{
    int i;
    char data[12];
    i = at_req_parse_args(args, "=%s", data);

    if (i != 1) {
        return AT_RESULT_PARSE_FAILE;
    }

    for (int j = 0; j < 6; j++) 
	{
        MainData.prepay_info.ic_config.password[j] = hexCharsToByte(&data[j * 2]);
    }

	eeprom_stroage_process(Operation_Write, User_Prepay_Config, (uint8_t*)&MainData.prepay_info, sizeof(MainData.prepay_info));
	
    log_print(LL_ALL, "+ICPWD: ");

    for (int j = 0; j < 6; j++) 
	{
        log_print(LL_ALL,"%02X", MainData.prepay_info.ic_config.password[j]);
    }
    log_print(LL_ALL,"\r\n");
    return AT_RESULT_OK;
}

AT_CMD_EXPORT("AT+ICPWD", "=<PWD>", NULL, at_icpwd_query, at_icpwd_setup, NULL);

/*****************************************************************************************************
 **** @defgroup: AT_CMD_EXPORT("AT+PREPAY", "=<MODE>", NULL, at_prepay_query, at_prepay_setup, NULL);
 **** @brief   : 表内预付费模式
******************************************************************************************************/
static at_result_t at_prepay_query(void)
{
	if (MainData.prepay_info.prepay_mode == 1)
	{
		log_print(LL_ALL, "AT+PREPAY = ON");
	}
	else  
	{
		log_print(LL_ALL, "AT+PREPAY = OFF");
	}
    return AT_RESULT_OK;
}

static at_result_t at_prepay_setup(const char *args)
{
	if (strstr(args, "=ON") != NULL)
	{
		MainData.prepay_info.prepay_mode = 1;
	}
	else
	{
		if (strstr(args, "=OFF") != NULL)
		{
			MainData.prepay_info.prepay_mode = 0;
		}
		else
		{
			return AT_RESULT_PARSE_FAILE;
		}
	}
	
    eeprom_stroage_process(Operation_Write, User_Prepay_Config, (uint8_t*)&MainData.prepay_info, sizeof(MainData.prepay_info));
    return AT_RESULT_OK;
}

AT_CMD_EXPORT("AT+PREPAY", "=<MODE>", NULL, at_prepay_query, at_prepay_setup, NULL);

/*****************************************************************************************************
 **** @defgroup: AT_CMD_EXPORT("AT+PREPAY", "=<MODE>", NULL, at_prepay_query, at_prepay_setup, NULL);
**** @brief   : 屏幕小数位数显示
******************************************************************************************************/
static at_result_t at_screen_query(void)
{
	at_server_printfln("AT+SCREEN=%d", MainData.em_special.screen_mode);
    return AT_RESULT_OK;
}

static at_result_t at_screen_setup(const char *args)
{
	uint8_t i, mode;
	
	i = at_req_parse_args(args, "=%d", &mode);
	
	if ((i != 1) ||	(mode > 4))
		return AT_RESULT_CHECK_FAILE;

	MainData.em_special.screen_mode = mode;
	eeprom_stroage_process(Operation_Write, Running_Status, (uint8_t*)&MainData.em_special, sizeof(MainData.em_special));
	at_screen_query();
    return AT_RESULT_OK;
}

AT_CMD_EXPORT("AT+SCREEN", "=<MODE>", NULL, at_screen_query, at_screen_setup, NULL);

/*****************************************************************************************************
函数名称：        AT_CMD_EXPORT("AT+DLMSMODE", "=<0/1/2>", NULL, at_valve_query, at_valve_setup, NULL)
函数功能：        扩展指令-AT+DLMSMODE
******************************************************************************************************/

static at_result_t at_dlms_mode_query(void)
{
	const char *buf[3] = { "62056-47", "hdlc",  "62056-21"};

	at_server_printfln("+dlms protocol mode:%s", buf[(uint8_t)MainData.communicate_info.dlms_support_protocol]);
	return AT_RESULT_OK;
}

static at_result_t at_dlms_mode_setup(const char *args)
{
	int num , cnt;
	cnt = at_req_parse_args(args, "=%d", &num);
	if (cnt != 1)
	{
		return AT_RESULT_PARSE_FAILE;
	}

	if(num == 0 || num == 1 || num == 2 )
	{                        
		MainData.communicate_info.dlms_support_protocol = num;
		eeprom_stroage_process(Operation_Write, Config_CommunicateInfo, (uint8_t*)&MainData.communicate_info, sizeof(MainData.communicate_info));
		my_dlms_init();                
	}
		at_dlms_mode_query();
	return AT_RESULT_OK;
}
AT_CMD_EXPORT("AT+DLMSMODE", "=<num>", NULL, at_dlms_mode_query, at_dlms_mode_setup, NULL);

/*****************************************************************************************************
 **** @defgroup: AT_CMD_EXPORT("AT+STSPREPAY", "=<MODE>", NULL, at_stsprepay_query, at_stsprepay_setup, NULL);
 **** @brief   : STS预付费种类
******************************************************************************************************/
static at_result_t at_coef_query(void)
{
	log_print(LL_ALL, "VCOEF:%.2f", MainData.em_special.CT_multiple.PT);
	log_print(LL_ALL, "ICOEF:%.2f", MainData.em_special.CT_multiple.CT);
    return AT_RESULT_OK;
}

static at_result_t at_coef_setup(const char *args)
{
    int i;
    char MODE[15];
    float val;
    i = at_req_parse_args(args, "%15[^,],%f", MODE, &val);

    if (i != 2)
        return AT_RESULT_PARSE_FAILE;

	
    // 自己增加对应的设置
    if (strstr(MODE, "VCOEF") != NULL)
    {
        MainData.em_special.CT_multiple.PT = val;
    }
    else if (strstr(MODE, "ICOEF") != NULL)
    {
        MainData.em_special.CT_multiple.CT = val;
    }
    else
    {
        log_print(LL_ALL, "Input Err");
        return AT_RESULT_PARSE_FAILE;
    }	
	
    at_coef_query();
	eeprom_stroage_process(Operation_Write, Running_Status, (uint8_t*)&MainData.em_special, sizeof(MainData.em_special));	
    return AT_RESULT_OK;
}

AT_CMD_EXPORT("AT+COEF", "=<MODE>,<val>", NULL, at_coef_query, at_coef_setup, NULL);


/*******************************测试AT*******************************/
//// 改表内时间
//static at_result_t meter_time_set(const char *args)
//{
//	int i;
//	uint32_t init_year, init_month, init_date, init_utc_hour, init_minute, init_second;
//	i = at_req_parse_args(args , "=%d, %d, %d, %d, %d, %d,", &init_year, &init_month, &init_date, &init_utc_hour, &init_minute, &init_second);
//	if ((i != 6))
//	return AT_RESULT_PARSE_FAILE;
//	

//	RTC_Time_Set_Test(init_year, init_month, init_date, init_utc_hour, init_minute, init_second);
//	
//	return AT_RESULT_OK;
//}
//AT_CMD_EXPORT("AT+TIME", "=<year>,<month>,<date>,<hour>,<minute>,<sec>", NULL, NULL, meter_time_set, NULL)



static at_result_t at_my_test_query(void)
{
	log_print(LL_ALL, "token:%s", sts_token);
    return AT_RESULT_OK;
}

static at_result_t at_my_test_set(const char *args)
{
	uint8_t token_test[21];
	int i;
    i = at_req_parse_args(args, "=%s", token_test);
    if (i != 1) 
	{
        return AT_RESULT_PARSE_FAILE;
    }	
	
	memcpy(sts_token, token_test, sizeof(sts_token));
	at_my_test_query();
    return AT_RESULT_OK;
}

AT_CMD_EXPORT("AT+MYTEST", "=<MODE>", NULL, at_my_test_query, at_my_test_set, NULL);





