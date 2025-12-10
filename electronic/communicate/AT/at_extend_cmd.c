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
#include "three_pha_em.h"
#include "datalayer.h"
#include "metertools.h"



/*****************************************************************************************************
当前文件命令列表：
AT_CMD_EXPORT("AT+ID", NULL, NULL, NULL, NULL, at_id_exec);
AT_CMD_EXPORT("AT+WORK", "=<mode>", NULL, at_work_query, at_work_setup, NULL);
AT_CMD_EXPORT("AT+CLASS", "=<mode>", NULL, at_class_query, at_class_setup, NULL);
AT_CMD_EXPORT("AT+BAND", "=<mode>", NULL, at_band_query, at_band_setup, NULL);
AT_CMD_EXPORT("AT+ZONE", "=<+/-XX:XX>", NULL, at_zone_query, at_zone_setup, NULL);
AT_CMD_EXPORT("AT+DEBUG", "=<mode>", NULL, at_debug_query, at_debug_setup, NULL);
AT_CMD_EXPORT("AT+CONFIG", "=<cycle>,<alarm_h:alarm_m>", NULL, at_config_query, at_config_setup, NULL);
AT_CMD_EXPORT("AT+HISTORY", "=<HOUR/DAY/MON>,<NUM>", NULL, NULL, at_history_setup, NULL);
AT_CMD_EXPORT("AT+EEPROM", "=<HOUR/DAY/MON>,<NUM>", NULL, NULL, at_eeprom_setup, NULL);
AT_CMD_EXPORT("AT+THRESHOLD", "=<under>,<form>,<main>", NULL, at_threshold_query, at_threshold_setup, NULL);
AT_CMD_EXPORT("AT+LCDBAT", "=<Tn>,[Tn-1],[Tn-2],[Tn-3],[Tn-4],[Tn-5],[Tn-6],[Tn-7]", NULL, at_lcdbat_query, at_lcdbat_setup, NULL);
AT_CMD_EXPORT("AT+BAT", "=<NUM>,<A:a>,[B:b],[C:c],[D:d],[E:e],[F:f],[G:g],[H:h],[I:i],[J:j]", NULL, at_bat_query, at_bat_setup, NULL);
AT_CMD_EXPORT("AT+VALVE", "=<ON/OFF>", NULL, at_valve_query, at_valve_setup, NULL);
AT_CMD_EXPORT("AT+WIFI", "=<ssid>,<password>", NULL, at_wifi_query, at_wifi_setup, at_wifi_exec);
AT_CMD_EXPORT("AT+REMOTE", "=<ip>,<port>", NULL, at_remote_query, at_remote_setup, NULL);
AT_CMD_EXPORT("AT+APN", "=<PDP_type>,[APN],[user_name],[password]", NULL, at_apn_query, at_apn_setup, at_apn_exec);
AT_CMD_EXPORT("AT+REPORT", NULL, NULL, NULL, NULL, at_report_exec);
AT_CMD_EXPORT("AT+COFF", "=<coff>", NULL, at_coff_query, at_coff_setup, NULL);
AT_CMD_EXPORT("AT+TEMP", "=<temp>", NULL, at_temp_query, at_temp_setup, NULL);
AT_CMD_EXPORT("AT+DATA", NULL, NULL, NULL, NULL, at_data_exec);


AT_CMD_EXPORT("AT+TPASS", "=<ON/OFF>", NULL, at_valve_query, at_valve_setup, NULL);
AT_CMD_EXPORT("AT+VOLT", NULL, NULL, NULL, NULL, at_volt_exec);
AT_CMD_EXPORT("AT+IA", NULL, NULL, NULL, NULL, at_ia_exec);
AT_CMD_EXPORT("AT+PA", NULL, NULL, NULL, NULL, at_pa_exec);
AT_CMD_EXPORT("AT+IB", NULL, NULL, NULL, NULL, at_ia_exec);
AT_CMD_EXPORT("AT+PB", NULL, NULL, NULL, NULL, at_pa_exec);

******************************************************************************************************/

/*****************************************************************************************************
AT 命令根据传入的参数格式不同可以实现不同的功能，对于每个 AT 命令最多包含四种功能，如下所述：
测试功能：AT+<x>=? 用于查询命令参数格式及取值范围；
查询功能：AT+<x>? 用于返回命令参数当前值；
设置功能：AT+<x>=... 用于用户自定义参数值；
执行功能：AT+<x> 用于执行相关操作。
******************************************************************************************************/

///*****************************************************************************************************
//函数名称：	void at_port_reset(void)
//函数功能：	AT服务器复位(弱函数重新构造)
//输入参数：	无
//返回参数：	无
//******************************************************************************************************/
//void at_port_reset(void)
//{
//	//MCU复位
//	NVIC_SystemReset();
//}

///*****************************************************************************************************
//函数名称：	void at_port_factory_reset(void)
//函数功能：	AT服务器复位参数——直接恢复默认参数,并保存(弱函数重新构造)
//输入参数：	无
//返回参数：	无
//******************************************************************************************************/
//void at_port_factory_reset(void)
//{
////	YAX_Device = YAX_Device_Default;
////	maindata_operation(MAINDATA_WRITE, MAINDATA_OPERATION_WORKING_MODEL);
////#if COMMUNICATION_WAY == COMMUNICATION_WAY_LORAWAN
////	maindata_operation(MAINDATA_WRITE, MAINDATA_OPERATION_CLASS_MODE);
////	maindata_operation(MAINDATA_WRITE, MAINDATA_OPERATION_SPECTRUM);
////#endif
////	maindata_operation(MAINDATA_WRITE, MAINDATA_OPERATION_ZONE);
////#if COMMUNICATION_WAY == COMMUNICATION_WAY_NB || COMMUNICATION_WAY == COMMUNICATION_WAY_WIFI
////	maindata_operation(MAINDATA_WRITE, MAINDATA_OPERATION_REMOTE_IP);
////	maindata_operation(MAINDATA_WRITE, MAINDATA_OPERATION_REMOTE_PORT);
////#endif
////#if COMMUNICATION_WAY == COMMUNICATION_WAY_NB
////	maindata_operation(MAINDATA_READ, MAINDATA_OPERATION_APN_STA);
////	maindata_operation(MAINDATA_READ, MAINDATA_OPERATION_APN_BUFFER);
////#endif
////#if COMMUNICATION_WAY == COMMUNICATION_WAY_WIFI
////	maindata_operation(MAINDATA_WRITE, MAINDATA_OPERATION_WIFI_SSID);
////	maindata_operation(MAINDATA_WRITE, MAINDATA_OPERATION_WIFI_PASSWORD);
////#endif
////	maindata_operation(MAINDATA_WRITE, MAINDATA_OPERATION_DEBUG);
////	maindata_operation(MAINDATA_WRITE, MAINDATA_OPERATION_WATER_ACCFLOW);
////	maindata_operation(MAINDATA_WRITE, MAINDATA_OPERATION_VALVE_STA);
////	maindata_operation(MAINDATA_WRITE, MAINDATA_OPERATION_REPORT_CYCLE);
////	maindata_operation(MAINDATA_WRITE, MAINDATA_OPERATION_REPORT_ALARM);
////	maindata_operation(MAINDATA_WRITE, MAINDATA_OPERATION_BALANCE);
////	maindata_operation(MAINDATA_WRITE, MAINDATA_OPERATION_WATER_COFF);
////	maindata_operation(MAINDATA_WRITE, MAINDATA_OPERATION_BAT_THRESHOLD);
////	maindata_operation(MAINDATA_WRITE, MAINDATA_OPERATION_BAT_DATABASE);
////	maindata_operation(MAINDATA_WRITE, MAINDATA_OPERATION_BAT_SHOW);

//	//MCU复位
//	NVIC_SystemReset();
//}
//#define COMMUNICATION_WAY					COMMUNICATION_WAY_4G
//#define ECXX_IMEI_NUM				16		//带结束符
//#define ECXX_USIM_IMSI_NUM			16		//带结束符
//#define ECXX_USIM_ICCID_NUM			21		//带结束符
//#ifndef ECXX_IMEI
//char ECXX_IMEI[ECXX_IMEI_NUM] = {0};
//#endif

//#ifndef ECXX_USIM_IMSI
//char ECXX_USIM_IMSI[ECXX_USIM_IMSI_NUM] = {0};
//#endif

//#ifndef ECXX_USIM_ICCID
//char ECXX_USIM_ICCID[ECXX_USIM_ICCID_NUM] = {0};
//#endif

///*****************************************************************************************************
//函数名称：	AT_CMD_EXPORT("AT+ID", NULL, NULL, NULL, NULL, at_id_exec)
//函数功能：	扩展指令-AT+ID
//******************************************************************************************************/
//static at_result_t at_id_exec(void)
//{

//  at_server_printfln("+ID IMEI: %s", ECXX_IMEI);
//	at_server_printfln("+ID USIM IMSI: %s", ECXX_USIM_IMSI);
//	at_server_printfln("+ID USIM ICCID: %s", ECXX_USIM_ICCID);


//	return AT_RESULT_OK;
//}

//AT_CMD_EXPORT("AT+ID", NULL, NULL, NULL, NULL, at_id_exec);

///*****************************************************************************************************
//函数名称：	AT_CMD_EXPORT("AT+WORK", "=<mode>", NULL, at_work_query, at_work_setup, NULL)
//函数功能：	扩展指令-AT+WORK
//******************************************************************************************************/
//static at_result_t at_work_query(void)
//{
//	at_server_printfln("+WORK:%d", YAX_Device.working_model);
//	return AT_RESULT_OK;
//}

//static at_result_t at_work_setup(const char *args)
//{
//	int mode, i;

//	i = at_req_parse_args(args, "=%d", &mode);
//	if (i != 1)
//	{
//		return AT_RESULT_PARSE_FAILE;
//	}

//	//判断数据有效性
//	if ((mode != 0) && (mode != 1))
//	{
//		return AT_RESULT_PARSE_FAILE;
//	}

//	//保存数据
//	YAX_Device.working_model = (uint8_t)mode;
//	maindata_operation(MAINDATA_WRITE, MAINDATA_OPERATION_WORKING_MODEL);
//	at_server_printfln("+WORK:%d", YAX_Device.working_model);
//	return AT_RESULT_OK;
//}

//AT_CMD_EXPORT("AT+WORK", "=<mode>", NULL, at_work_query, at_work_setup, NULL);

////#if COMMUNICATION_WAY == COMMUNICATION_WAY_LORAWAN
/////*****************************************************************************************************
////函数名称：	AT_CMD_EXPORT("AT+CLASS", "=<mode>", NULL, at_class_query, at_class_setup, NULL)
////函数功能：	扩展指令-AT+CLASS
////******************************************************************************************************/
////static at_result_t at_class_query(void)
////{
////	if (YAX_Device.working_model == 0)
////	{
////		at_server_printfln("+CLASS:The current running in test mode !");
////		return AT_RESULT_OK;
////	}

////	at_server_printfln("+CLASS:%c", 'A' + YAX_Device.class_mode);
////	return AT_RESULT_OK;
////}

////static at_result_t at_class_setup(const char *args)
////{
////	int i;
////	char class;

////	i = at_req_parse_args(args, "=%c", &class);
////	if (i != 1)
////	{
////		return AT_RESULT_PARSE_FAILE;
////	}

////	//判断数据有效性
////	if ((class < 'A') || (class > 'C'))
////	{
////		return AT_RESULT_PARSE_FAILE;
////	}

////	if (YAX_Device.working_model == 0)
////	{
////		at_server_printfln("+CLASS:The current running in test mode !");
////		return AT_RESULT_OK;
////	}

////	//保存数据
////	YAX_Device.class_mode = (uint8_t)(class - 'A');
////	maindata_operation(MAINDATA_WRITE, MAINDATA_OPERATION_CLASS_MODE);
////	at_server_printfln("+CLASS:%c", 'A' + YAX_Device.class_mode);
////	return AT_RESULT_OK;
////}

////AT_CMD_EXPORT("AT+CLASS", "=<mode>", NULL, at_class_query, at_class_setup, NULL);

/////*****************************************************************************************************
////函数名称：	AT_CMD_EXPORT("AT+BAND", "=<mode>", NULL, at_band_query, at_band_setup, NULL)
////函数功能：	扩展指令-AT+BAND
////******************************************************************************************************/
////static at_result_t at_band_query(void)
////{
////	at_server_printfln("+BAND:%s", MAINDATA_BAND_LIST[YAX_Device.spectrum]);
////	return AT_RESULT_OK;
////}

////static at_result_t at_band_setup(const char *args)
////{
////	int i;
////	int cmdlen;

////	for (i = 0; i < 13; i++)
////	{
////		//提取关键字长度
////		cmdlen = strlen(MAINDATA_BAND_LIST[i]);
////		//strncasecmp()用来比较参数s1和s2字符串前n个字符，比较时会自动忽略大小写的差异。
////		//若参数s1和s2字符串相同，则返回0
////		if ((0 == strncasecmp(MAINDATA_BAND_LIST[i], (char *)(args + 1), cmdlen)) && (*(args + cmdlen + 1) == '\r'))
////			break;
////	}

////	if (i >= 13)
////	{
////		return AT_RESULT_PARSE_FAILE;
////	}

////	YAX_Device.spectrum = (uint8_t)i;
////	maindata_operation(MAINDATA_WRITE, MAINDATA_OPERATION_SPECTRUM);
////	at_server_printfln("+BAND:%s", MAINDATA_BAND_LIST[YAX_Device.spectrum]);
////	return AT_RESULT_OK;
////}

////AT_CMD_EXPORT("AT+BAND", "=<mode>", NULL, at_band_query, at_band_setup, NULL);
////#endif

////# if COMMUNICATION_WAY == COMMUNICATION_WAY_RS485

////# else
/////*****************************************************************************************************
////函数名称：	AT_CMD_EXPORT("AT+ZONE", "=<+/-XX:XX>", NULL, at_zone_query, at_zone_setup, NULL)
////函数功能：	扩展指令-AT+ZONE
////******************************************************************************************************/
////static at_result_t at_zone_query(void)
////{
////	at_server_printfln("+ZONE:%s", MAINDATA_ZONE_LIST[YAX_Device.zone]);
////	return AT_RESULT_OK;
////}

////static at_result_t at_zone_setup(const char *args)
////{
////	int i;
////	int cmdlen;

////	for (i = 0; i < 24; i++)
////	{
////		//提取关键字长度
////		cmdlen = strlen(MAINDATA_ZONE_LIST[i]);
////		//strncasecmp()用来比较参数s1和s2字符串前n个字符，比较时会自动忽略大小写的差异。
////		//若参数s1和s2字符串相同，则返回0
////		if ((0 == strncasecmp(MAINDATA_ZONE_LIST[i], (char *)(args + 1), cmdlen)) && (*(args + cmdlen + 1) == '\r'))
////			break;
////	}

////	if (i >= 24)
////	{
////		return AT_RESULT_PARSE_FAILE;
////	}

////	YAX_Device.zone = (uint8_t)i;
////	maindata_operation(MAINDATA_WRITE, MAINDATA_OPERATION_ZONE);
////	at_server_printfln("+ZONE:%s", MAINDATA_ZONE_LIST[YAX_Device.zone]);
////	return AT_RESULT_OK;
////}

////AT_CMD_EXPORT("AT+ZONE", "=<+/-XX:XX>", NULL, at_zone_query, at_zone_setup, NULL);
////#endif
/////*****************************************************************************************************
////函数名称：	AT_CMD_EXPORT("AT+DEBUG", "=<mode>", NULL, at_debug_query, at_debug_setup, NULL)
////函数功能：	扩展指令-AT+DEBUG
////******************************************************************************************************/
////static at_result_t at_debug_query(void)
////{
////	at_server_printfln("+DEBUG:%d", YAX_Device.debug);
////	return AT_RESULT_OK;
////}

////static at_result_t at_debug_setup(const char *args)
////{
////	int mode, i;

////	i = at_req_parse_args(args, "=%d", &mode);
////	if (i != 1)
////	{
////		return AT_RESULT_PARSE_FAILE;
////	}

////	//判断数据有效性
////	if ((mode != 0) && (mode != 1))
////	{
////		return AT_RESULT_PARSE_FAILE;
////	}

////	//保存数据
////	YAX_Device.debug = (uint8_t)mode;
////	maindata_operation(MAINDATA_WRITE, MAINDATA_OPERATION_DEBUG);
////	at_server_printfln("+DEBUG:%d", YAX_Device.debug);
////	return AT_RESULT_OK;
////}

////AT_CMD_EXPORT("AT+DEBUG", "=<mode>", NULL, at_debug_query, at_debug_setup, NULL);

/////*****************************************************************************************************
////函数名称：	AT_CMD_EXPORT("AT+CONFIG", "=<cycle>,<alarm_h:alarm_m>", NULL, at_config_query, at_config_setup, NULL)
////函数功能：	扩展指令-AT+CONFIG
////******************************************************************************************************/
////static at_result_t at_config_query(void)
////{
////	if (YAX_Device.working_model == 0)
////	{
////		at_server_printfln("+CONFIG:The current running in test mode !");
////		return AT_RESULT_OK;
////	}

////	if (((uint8_t)YAX_Device.report_alarm >= 60) || ((uint8_t)(YAX_Device.report_alarm >> 8) >= 24))
////	{
////		at_server_printfln("+CONFIG:%d,OFF",
////						   YAX_Device.report_cycle);
////	}
////	else
////	{
////		at_server_printfln("+CONFIG:%d,%02d:%02d",
////						   YAX_Device.report_cycle,
////						   (uint8_t)(YAX_Device.report_alarm >> 8),
////						   (uint8_t)YAX_Device.report_alarm);
////	}
////	return AT_RESULT_OK;
////}

////static at_result_t at_config_setup(const char *args)
////{
////	int i;
////	int cycle, alarm_h, alarm_m;

////	i = at_req_parse_args(args, "=%d,%d:%d", &cycle, &alarm_h, &alarm_m);
////	if (i != 3)
////	{
////		i = at_req_parse_args(args, "=%d,OFF,%d", &cycle);
////		if (i != 1)
////			return AT_RESULT_PARSE_FAILE;
////		else
////		{
////			alarm_h = 0xFF;
////			alarm_m = 0xFF;
////		}
////	}

////	//判断数据有效性
////	if (((alarm_h >= 24) && (alarm_h != 0xFF)) || ((alarm_m >= 60) && (alarm_m != 0xFF)))
////	{
////		return AT_RESULT_PARSE_FAILE;
////	}

////	if (YAX_Device.working_model == 0)
////	{
////		at_server_printfln("+CONFIG:The current running in test mode !");
////		return AT_RESULT_OK;
////	}

////	//保存数据
////	YAX_Device.report_cycle = (uint16_t)cycle;
////	maindata_operation(MAINDATA_WRITE, MAINDATA_OPERATION_REPORT_CYCLE);

////	YAX_Device.report_alarm = (((uint16_t)alarm_h) << 8) + ((uint16_t)alarm_m);
////	maindata_operation(MAINDATA_WRITE, MAINDATA_OPERATION_REPORT_ALARM);

////	if (((uint8_t)YAX_Device.report_alarm >= 60) || ((uint8_t)(YAX_Device.report_alarm >> 8) >= 24))
////	{
////		at_server_printfln("+CONFIG:%d,OFF",
////						   YAX_Device.report_cycle);
////	}
////	else
////	{
////		at_server_printfln("+CONFIG:%d,%02d:%02d",
////						   YAX_Device.report_cycle,
////						   (uint8_t)(YAX_Device.report_alarm >> 8),
////						   (uint8_t)YAX_Device.report_alarm);
////	}

////	//更新上报时间和定点上报时间
////	//更新周期时间
////	Agreement_Cycle_Report_Time = (uint32_t)YAX_Device.report_cycle * 60;
////	//设置RTC闹钟
////	if ((((uint8_t)(YAX_Device.report_alarm >> 8)) < 24) && (((uint8_t)YAX_Device.report_alarm) < 60))
////	{
////		myrtc_alarm_updata(myrtc_dec_to_bcd((uint8_t)YAX_Device.report_alarm), myrtc_dec_to_bcd((uint8_t)(YAX_Device.report_alarm >> 8)), 0x7F);
////	}
////	else
////	{
////		YAX_Device.report_alarm = 0xFFFF;
////		myrtc_alarm_updata(0xFF, 0xFF, 0xFF);
////	}
////	return AT_RESULT_OK;
////}

//////eg:AT+CONFIG=60,OFF
//////eg:AT+CONFIG=60,09:00
////AT_CMD_EXPORT("AT+CONFIG", "=<cycle>,<alarm_h:alarm_m>", NULL, at_config_query, at_config_setup, NULL);

/////*****************************************************************************************************
////函数名称：	AT_CMD_EXPORT("AT+HISTORY", "=<HOUR/DAY/MON>,<NUM>", NULL, NULL, at_history_setup, NULL)
////函数功能：	扩展指令-AT+HISTORY
////备    注：	读取最近存储的num条数据
////******************************************************************************************************/
////static void at_history_read(maindata_history_t cmd, uint32_t num);

////static at_result_t at_history_setup(const char *args)
////{
////	int cmdlen, i, j, num, index;
////	char *buf[3] = {"HOUR", "DAY", "MON"};

////	for (i = 0; i < 3; i++)
////	{
////		//提取关键字长度
////		cmdlen = strlen(buf[i]);
////		//strncasecmp()用来比较参数s1和s2字符串前n个字符，比较时会自动忽略大小写的差异。
////		//若参数s1和s2字符串相同，则返回0
////		if (0 == strncasecmp(buf[i], (char *)(args + 1), cmdlen))
////			break;
////	}

////	if (i >= 3)
////	{
////		return AT_RESULT_PARSE_FAILE;
////	}

////	//查找“,”的位置
////	for (index = 0; index < 10; index++)
////	{
////		if (args[index] == ',')
////		{
////			break;
////		}
////	}

////	j = at_req_parse_args(args + index, ",%d", &num);
////	if (j != 1)
////	{
////		return AT_RESULT_PARSE_FAILE;
////	}

////	switch (i)
////	{
////	case 0:
////		//读取小时的历史数据
////		at_history_read(MAINDATA_HISTORY_HOUR, num);
////		break;

////	case 1:
////		//读取天的历史数据
////		at_history_read(MAINDATA_HISTORY_DAY, num);
////		break;

////	case 2:
////		//读取月的历史数据
////		at_history_read(MAINDATA_HISTORY_MON, num);
////		break;

////	default:
////		break;
////	}
////	return AT_RESULT_OK;
////}

//////eg:AT+HISTORY=HOUR,10
//////eg:AT+HISTORY=DAY,10
//////eg:AT+HISTORY=MON,10
////AT_CMD_EXPORT("AT+HISTORY", "=<HOUR/DAY/MON>,<NUM>", NULL, NULL, at_history_setup, NULL);

/////*****************************************************************************************************
////函数名称：	static void at_history_read(maindata_history_t cmd, uint32_t num)
////函数功能：	AT读取历史数据
////输入参数：	maindata_history_t cmd	HOUR/DAY/MON
////--------	uint32_t num            数据条数
////返回参数：	无
////******************************************************************************************************/
////static void at_history_read(maindata_history_t cmd, uint32_t num)
////{
////	uint16_t history_addr_num;
////	uint32_t history_gps_ts;
////	uint32_t history_accflow;
////	uint32_t i;
////	uint8_t buf[10];
////	uint32_t history_num_addr, history_num_bytes, history_first_addr, history_bytes, history_num;
////	char *cmd_buf[3] = {"[HOUR]", "[DAY]", "[MON]"};

////	//插入参数
////	switch (cmd)
////	{
////	case MAINDATA_HISTORY_HOUR:
////		history_num_addr = HISTORY_HOUR_NUM_ADDR;
////		history_num_bytes = HISTORY_HOUR_NUM_BYTES;
////		history_first_addr = HISTORY_HOUR_FIRST_ADDR;
////		history_bytes = HISTORY_HOUR_BYTES;
////		history_num = HISTORY_HOUR_NUM;
////		break;

////	case MAINDATA_HISTORY_DAY:
////		history_num_addr = HISTORY_DAY_NUM_ADDR;
////		history_num_bytes = HISTORY_DAY_NUM_BYTES;
////		history_first_addr = HISTORY_DAY_FIRST_ADDR;
////		history_bytes = HISTORY_DAY_BYTES;
////		history_num = HISTORY_DAY_NUM;
////		break;

////	case MAINDATA_HISTORY_MON:
////		history_num_addr = HISTORY_MON_NUM_ADDR;
////		history_num_bytes = HISTORY_MON_NUM_BYTES;
////		history_first_addr = HISTORY_MON_FIRST_ADDR;
////		history_bytes = HISTORY_MON_BYTES;
////		history_num = HISTORY_MON_NUM;
////		break;

////	default:
////#ifdef MAINDATA_DEBUG
////		maindata_log_printf("%s [CMD error] [No Hour/Day/Mon]", maindata_tga_info);
////#endif
////		return;
////	}

////	//最大保存条数
////	if (num > history_num)
////		num = history_num;

////	//读取历史数据帧头
////	maindata_storage_read(history_num_addr, buf, history_num_bytes);
////	if (MAINDATA_KEYWORD == (((uint16_t)buf[6] << 8) + buf[7]))
////	{
////		history_addr_num = ((uint16_t)buf[0] << 8) + buf[1];
////		history_gps_ts = ((uint32_t)buf[2] << 24) + ((uint32_t)buf[3] << 16) + ((uint32_t)buf[4] << 8) + buf[5];
////#ifdef MAINDATA_DEBUG
////		maindata_log_printf("%s %s [Last Addr][%d] [GPS][%d S]", cmd_buf[(uint8_t)cmd], maindata_tga_read, history_addr_num, history_gps_ts);
////#endif
////	}
////	else
////	{
////		//未存储过数据直接退出
////#ifdef MAINDATA_DEBUG
////		maindata_log_printf("%s %s [No Save]", cmd_buf[(uint8_t)cmd], maindata_tga_info);
////#endif
////		at_server_printfln("+HISTORY:%s [No Save]", cmd_buf[(uint8_t)cmd]);
////		return;
////	}

////	//循环打印历史数据
////	for (i = 0; i < num; i++)
////	{
////		if ((history_addr_num - 1) >= i)
////			maindata_storage_read(history_first_addr + (history_addr_num - i - 1) * history_bytes, buf, history_bytes);
////		else
////			maindata_storage_read(history_first_addr + (history_num - (i - history_addr_num) - 1) * history_bytes, buf, history_bytes);

////		if (MAINDATA_KEYWORD == (((uint16_t)buf[8] << 8) + buf[9]))
////		{
////			history_gps_ts = ((uint32_t)buf[0] << 24) + ((uint32_t)buf[1] << 16) + ((uint32_t)buf[2] << 8) + buf[3];
////			history_accflow = ((uint32_t)buf[4] << 24) + ((uint32_t)buf[5] << 16) + ((uint32_t)buf[6] << 8) + buf[7];
////			at_server_printfln("+HISTORY:%s [Num][%4d] [ADDR][%4d] [GPS][%d S] [ACCFLOW][%d L]", cmd_buf[(uint8_t)cmd], i + 1, history_addr_num - 1 - i, history_gps_ts, history_accflow);
////		}
////		else
////		{
////			break;
////		}
////	}

////	if (i > 0)
////		at_server_printfln("+HISTORY:%s [End]", cmd_buf[(uint8_t)cmd]);
////	else
////		at_server_printfln("+HISTORY:%s [No Find]", cmd_buf[(uint8_t)cmd]);
////}

/////*****************************************************************************************************
////函数名称：	AT_CMD_EXPORT("AT+EEPROM", "=<HOUR/DAY/MON>,<NUM>", NULL, NULL, at_eeprom_setup, NULL)
////函数功能：	扩展指令-AT+EEPROM
////备    注：	强制读取数据,从存储首地址开始
////******************************************************************************************************/
////static void at_maindata_storage_read(maindata_history_t cmd, uint32_t num);

////static at_result_t at_eeprom_setup(const char *args)
////{
////	int cmdlen, i, j, num, index;
////	char *buf[3] = {"HOUR", "DAY", "MON"};

////	for (i = 0; i < 3; i++)
////	{
////		//提取关键字长度
////		cmdlen = strlen(buf[i]);
////		//strncasecmp()用来比较参数s1和s2字符串前n个字符，比较时会自动忽略大小写的差异。
////		//若参数s1和s2字符串相同，则返回0
////		if (0 == strncasecmp(buf[i], (char *)(args + 1), cmdlen))
////			break;
////	}

////	if (i >= 3)
////	{
////		return AT_RESULT_PARSE_FAILE;
////	}

////	//查找“,”的位置
////	for (index = 0; index < 10; index++)
////	{
////		if (args[index] == ',')
////		{
////			break;
////		}
////	}

////	j = at_req_parse_args(args + index, ",%d", &num);
////	if (j != 1)
////	{
////		return AT_RESULT_PARSE_FAILE;
////	}

////	switch (i)
////	{
////	case 0:
////		//读取小时的历史数据
////		at_maindata_storage_read(MAINDATA_HISTORY_HOUR, num);
////		break;

////	case 1:
////		//读取天的历史数据
////		at_maindata_storage_read(MAINDATA_HISTORY_DAY, num);
////		break;

////	case 2:
////		//读取月的历史数据
////		at_maindata_storage_read(MAINDATA_HISTORY_MON, num);
////		break;

////	default:
////		break;
////	}
////	return AT_RESULT_OK;
////}

//////eg:AT+EEPROM=HOUR,10
//////eg:AT+EEPROM=DAY,10
//////eg:AT+EEPROM=MON,10
////AT_CMD_EXPORT("AT+EEPROM", "=<HOUR/DAY/MON>,<NUM>", NULL, NULL, at_eeprom_setup, NULL);

/////*****************************************************************************************************
////函数名称：	static void at_maindata_storage_read(maindata_history_t cmd, uint32_t num)
////函数功能：	AT读取强制历史数据
////输入参数：	maindata_history_t cmd	HOUR/DAY/MON
////--------	uint32_t num            数据条数
////返回参数：	无
////******************************************************************************************************/
////static void at_maindata_storage_read(maindata_history_t cmd, uint32_t num)
////{
////	uint32_t history_gps_ts;
////	uint32_t history_accflow;
////	uint32_t i;
////	uint8_t buf[10];
////	uint32_t history_first_addr, history_bytes, history_num;
////	char *cmd_buf[3] = {"[HOUR]", "[DAY]", "[MON]"};

////	//插入参数
////	switch (cmd)
////	{
////	case MAINDATA_HISTORY_HOUR:
////		history_first_addr = HISTORY_HOUR_FIRST_ADDR;
////		history_bytes = HISTORY_HOUR_BYTES;
////		history_num = HISTORY_HOUR_NUM;
////		break;

////	case MAINDATA_HISTORY_DAY:
////		history_first_addr = HISTORY_DAY_FIRST_ADDR;
////		history_bytes = HISTORY_DAY_BYTES;
////		history_num = HISTORY_DAY_NUM;
////		break;

////	case MAINDATA_HISTORY_MON:
////		history_first_addr = HISTORY_MON_FIRST_ADDR;
////		history_bytes = HISTORY_MON_BYTES;
////		history_num = HISTORY_MON_NUM;
////		break;

////	default:
////#ifdef MAINDATA_DEBUG
////		maindata_log_printf("%s [CMD error] [No Hour/Day/Mon]", maindata_tga_info);
////#endif
////		return;
////	}

////	//最大保存条数
////	if (num > history_num)
////		num = history_num;

////	//循环打印历史数据
////	for (i = 0; i < num; i++)
////	{
////		maindata_storage_read(history_first_addr + i * history_bytes, buf, history_bytes);

////		history_gps_ts = ((uint32_t)buf[0] << 24) + ((uint32_t)buf[1] << 16) + ((uint32_t)buf[2] << 8) + buf[3];
////		history_accflow = ((uint32_t)buf[4] << 24) + ((uint32_t)buf[5] << 16) + ((uint32_t)buf[6] << 8) + buf[7];

////		if (MAINDATA_KEYWORD == (((uint16_t)buf[8] << 8) + buf[9]))
////		{

////			at_server_printfln("+EEPROM:[HISTORY] %s [ADDR][%4d] [GPS][%d S] [ACCFLOW][%d L]", cmd_buf[(uint8_t)cmd], i + 1, history_gps_ts, history_accflow);
////		}
////		else
////		{
////			at_server_printfln("+EEPROM:[HISTORY] %s [ADDR][%4d] [GPS][0x%08X] [ACCFLOW][0x%08X]", cmd_buf[(uint8_t)cmd], i + 1, history_gps_ts, history_accflow);
////		}
////	}
////	at_server_printfln("+EEPROM:[HISTORY] %s [End]", cmd_buf[(uint8_t)cmd]);
////}

/////*****************************************************************************************************
////函数名称：	AT_CMD_EXPORT("AT+THRESHOLD", "=<under>,<form>,<main>", NULL, at_threshold_query, at_threshold_setup, NULL)
////函数功能：	扩展指令-AT+THRESHOLD
////******************************************************************************************************/
////static at_result_t at_threshold_query(void)
////{
////	at_server_printfln("+THRESHOLD:[under_bat:%d][form_bat:%d][main_bat:%d]", YAX_Device.threshold_under_bat, YAX_Device.threshold_form_bat, YAX_Device.threshold_main_bat);

////	return AT_RESULT_OK;
////}

////static at_result_t at_threshold_setup(const char *args)
////{
////	int i;
////	int under_bat, form_bat, main_bat;

////	i = at_req_parse_args(args, "=%d,%d,%d", &under_bat, &form_bat, &main_bat);
////	if (i != 3)
////	{
////		return AT_RESULT_PARSE_FAILE;
////	}

////	//判断数据有效性
////	if ((under_bat > 100) || (form_bat > 100) || (main_bat > 100))
////	{
////		return AT_RESULT_PARSE_FAILE;
////	}

////	//保存数据
////	YAX_Device.threshold_under_bat = (uint8_t)under_bat;
////	YAX_Device.threshold_form_bat = (uint8_t)form_bat;
////	YAX_Device.threshold_main_bat = (uint8_t)main_bat;
////	maindata_operation(MAINDATA_WRITE, MAINDATA_OPERATION_BAT_THRESHOLD);

////	//at_server_printfln("+THRESHOLD:[under_bat:%d][form_bat:%d][main_bat:%d]", YAX_Device.threshold_under_bat, YAX_Device.threshold_form_bat, YAX_Device.threshold_main_bat);
////	at_threshold_query();

////	return AT_RESULT_OK;
////}

//////eg:AT+THRESHOLD=20,10,80
////AT_CMD_EXPORT("AT+THRESHOLD", "=<under>,<form>,<main>", NULL, at_threshold_query, at_threshold_setup, NULL);

/////*****************************************************************************************************
////函数名称：	AT_CMD_EXPORT("AT+LCDBAT", "=<Tn>,[Tn-1],[Tn-2],[Tn-3],[Tn-4],[Tn-5],[Tn-6],[Tn-7]", NULL, at_lcdbat_query, at_lcdbat_setup, NULL)
////函数功能：	扩展指令-AT+LCDBAT
////备    注：  可支持1-8级扩展显示
////******************************************************************************************************/
////static at_result_t at_lcdbat_query(void)
////{
////	uint8_t i;
////	char buf[100];

////	//数据清零
////	memset(buf, 0, 100);

////	for (i = 0; i < MAINDATA_BAT_LCD_LEVEL; i++)
////		sprintf(&buf[i << 3], "[T%1d:%3d]", MAINDATA_BAT_LCD_LEVEL - i, YAX_Device.bat_lcd_tab[i]);

////	at_server_printfln("+LCDBAT:%s", buf);
////	return AT_RESULT_OK;
////}

////static at_result_t at_lcdbat_setup(const char *args)
////{
////	int i;
////	int buf[8];

////	i = at_req_parse_args(args, "=%d,%d,%d,%d,%d,%d,%d,%d", &buf[0], &buf[1], &buf[2], &buf[3], &buf[4], &buf[5], &buf[6], &buf[7]);

////	if (i != MAINDATA_BAT_LCD_LEVEL)
////	{
////		return AT_RESULT_PARSE_FAILE;
////	}

////	//判断数据有效性
////	for (i = 0; i < MAINDATA_BAT_LCD_LEVEL; i++)
////	{
////		if (buf[i] > 100)
////		{
////			return AT_RESULT_PARSE_FAILE;
////		}
////	}

////	//保存数据
////	for (i = 0; i < MAINDATA_BAT_LCD_LEVEL; i++)
////		YAX_Device.bat_lcd_tab[i] = (uint8_t)buf[i];
////	maindata_operation(MAINDATA_WRITE, MAINDATA_OPERATION_BAT_SHOW);

////	at_lcdbat_query();

////	return AT_RESULT_OK;
////}

//////eg:AT+LCDBAT=80,40,20,10
////AT_CMD_EXPORT("AT+LCDBAT", "=<Tn>,[Tn-1],[Tn-2],[Tn-3],[Tn-4],[Tn-5],[Tn-6],[Tn-7]", NULL, at_lcdbat_query, at_lcdbat_setup, NULL);

/////*****************************************************************************************************
////函数名称：	AT_CMD_EXPORT("AT+BAT", "=<NUM>,<A:a>,[B:b],[C:c],[D:d],[E:e],[F:f],[G:g],[H:h],[I:i],[J:j]", NULL, at_bat_query, at_bat_setup, NULL)
////函数功能：	扩展指令-AT+BAT
////备    注：  可支持1-10级扩展电池型号支持
////******************************************************************************************************/
////static at_result_t at_bat_query(void)
////{
////	uint8_t i;
////	char buf_value[60];
////	char buf_level[60];

////	//数据清零
////	memset(buf_value, 0, 60);
////	memset(buf_level, 0, 60);

////	for (i = 0; i < MAINDATA_BAT_BUF_MAX_NUM; i++)
////	{
////		sprintf(&buf_value[i * 5], "[%3d]", YAX_Device.bat_value_tab[i]);
////		sprintf(&buf_level[i * 5], "[%3d]", YAX_Device.bat_level_tab[i]);
////	}

////	at_server_printfln("+LCDBAT:[Value(0.01V)]%s", buf_value);
////	at_server_printfln("+LCDBAT:[  Level(%%)  ]%s", buf_level);
////	at_server_printfln("+Voltage:%d", YAX_Device.bat_level);
////	
////	return AT_RESULT_OK;
////}

////static at_result_t at_bat_setup(const char *args)
////{
////	int i;
////	int buf_num;
////	int buf_value[MAINDATA_BAT_BUF_MAX_NUM];
////	int buf_level[MAINDATA_BAT_BUF_MAX_NUM];

////	i = at_req_parse_args(args, "=%d,%d:%d,%d:%d,%d:%d,%d:%d,%d:%d,%d:%d,%d:%d,%d:%d,%d:%d,%d:%d",
////						  &buf_num,
////						  &buf_value[0], &buf_level[0],
////						  &buf_value[1], &buf_level[1],
////						  &buf_value[2], &buf_level[2],
////						  &buf_value[3], &buf_level[3],
////						  &buf_value[4], &buf_level[4],
////						  &buf_value[5], &buf_level[5],
////						  &buf_value[6], &buf_level[6],
////						  &buf_value[7], &buf_level[7],
////						  &buf_value[8], &buf_level[8],
////						  &buf_value[9], &buf_level[9]);

////	if ((i == 0) || (i > ((MAINDATA_BAT_BUF_MAX_NUM << 1) + 1)))
////	{
////		return AT_RESULT_PARSE_FAILE;
////	}

////	if (i != ((buf_num << 1) + 1))
////	{
////		return AT_RESULT_PARSE_FAILE;
////	}

////	//判断数据有效性
////	for (i = 0; i < buf_num; i++)
////	{
////		if ((buf_value[i] > 1000) || ((buf_level[i] > 100) && (buf_level[i] != 255)))
////		{
////			return AT_RESULT_PARSE_FAILE;
////		}
////	}

////	//保存数据
////	//数据清零
////	for (i = 0; i < MAINDATA_BAT_BUF_MAX_NUM; i++)
////	{
////		YAX_Device.bat_value_tab[i] = 0;
////		YAX_Device.bat_level_tab[i] = 0;
////	}

////	YAX_Device.bat_type_num = (uint8_t)buf_num;
////	for (i = 0; i < buf_num; i++)
////	{
////		YAX_Device.bat_value_tab[i] = (uint16_t)buf_value[i];
////		YAX_Device.bat_level_tab[i] = (uint8_t)buf_level[i];
////	}
////	maindata_operation(MAINDATA_WRITE, MAINDATA_OPERATION_BAT_DATABASE);

////	at_bat_query();

////	return AT_RESULT_OK;
////}

//////eg:AT+BAT=8,720:255,640:100,600:85,560:70,520:55,480:40,440:25,400:10
//////eg:AT+BAT=4,320:255,290:40,270:20,250:10
////AT_CMD_EXPORT("AT+BAT", "=<NUM>,<A:a>,[B:b],[C:c],[D:d],[E:e],[F:f],[G:g],[H:h],[I:i],[J:j]", NULL, at_bat_query, at_bat_setup, NULL);

///*****************************************************************************************************
//函数名称：	AT_CMD_EXPORT("AT+VALVE", "=<ON/OFF>", NULL, at_valve_query, at_valve_setup, NULL)
//函数功能：	扩展指令-AT+VALVE
//******************************************************************************************************/

//static at_result_t at_valve_query(void)
//{
//	const char *buf[2] = {"OFF", "ON"};

//	at_server_printfln("+VALVE:%s", buf[(uint8_t)relay_state]);
//	return AT_RESULT_OK;
//}

//static at_result_t at_valve_setup(const char *args)
//{
//	if (strstr(args, "=ON") != NULL)
//	{
//		//open motor
//		relay_state = true;
//		at_server_printfln("+VALVE:ON");
//		at_log_printf5("AT+VALVE=ON");
//	}
//	else
//	{
//		if (strstr(args, "=OFF") != NULL)
//		{
//			//close motor
//			relay_state = false;
//			at_server_printfln("+VALVE:OFF");
//			at_log_printf5("AT+VALVE=OFF");
//		}
//		else
//		{
//			return AT_RESULT_PARSE_FAILE;
//		}
//	}

//	return AT_RESULT_OK;
//}

////eg:AT+VALVE=ON
////eg:AT+VALVE=OFF
//AT_CMD_EXPORT("AT+VALVE", "=<ON/OFF>", NULL, at_valve_query, at_valve_setup, NULL);


////#if COMMUNICATION_WAY == COMMUNICATION_WAY_NB || COMMUNICATION_WAY == COMMUNICATION_WAY_WIFI
///*****************************************************************************************************
//函数名称：	AT_CMD_EXPORT("AT+REMOTE", "=<ip>,<port>", NULL, at_remote_query, at_remote_setup, NULL)
//函数功能：	扩展指令-AT+REMOTE
//******************************************************************************************************/

//#define IP_STR_LEN_MAX					50		//IP地址字符数量
//	char remote_ip[IP_STR_LEN_MAX]; //IP地址
//	uint32_t remote_port;			//端口号
//static at_result_t at_remote_query(void)
//{
//	at_server_printfln("+REMOTE IP: %s", remote_ip);
//	at_server_printfln("+REMOTE PORT: %d", remote_port);
//	return AT_RESULT_OK;
//}

//static at_result_t at_remote_setup(const char *args)
//{
//	int i=0;
//	int ip[4]={0};
//	int port = 0;

//	i = at_req_parse_args(args, "=%d.%d.%d.%d,%d", &ip[0], &ip[1], &ip[2], &ip[3], &port);
//	if (i != 5)
//		return AT_RESULT_PARSE_FAILE;

//	//判断参数有效性
//	if ((ip[0] < 0) || (ip[0] > 255) || (ip[1] < 0) || (ip[1] > 255) || (ip[2] < 0) || (ip[2] > 255) || (ip[3] < 0) || (ip[3] > 255))
//		return AT_RESULT_PARSE_FAILE;
//memset(remote_ip, 0, IP_STR_LEN_MAX);
//sprintf(remote_ip, "%d.%d.%d.%d", ip[0], ip[1], ip[2], ip[3]);
////	//保存数据

//	remote_port = (uint32_t)port;
////	maindata_operation(MAINDATA_WRITE, MAINDATA_OPERATION_REMOTE_IP);
////	maindata_operation(MAINDATA_WRITE, MAINDATA_OPERATION_REMOTE_PORT);

//	at_remote_query();

//	return AT_RESULT_OK;
//}

////eg:AT+REMOTE?
////eg:AT+REMOTE=192.168.1.1,1004
//AT_CMD_EXPORT("AT+REMOTE", "=<ip>,<port>", NULL, at_remote_query, at_remote_setup, NULL);
////#endif

//#if COMMUNICATION_WAY == COMMUNICATION_WAY_NB
//uint8_t apn_sta = 0;	
//#define APN_STR_LEN_MAX					128		//APN相关字符数量
//char apn_buffer[APN_STR_LEN_MAX]; //APN数组
///*****************************************************************************************************
//函数名称：	AT_CMD_EXPORT("AT+APN", "=<PDP_type>,[APN],[user_name],[password]", NULL, at_apn_query, at_apn_setup, at_apn_exec)
//函数功能：	扩展指令-AT+APN
//注    意：	可选参数需要有引号！！！！
//******************************************************************************************************/

//static at_result_t at_apn_query(void)
//{
//	
//	at_server_printfln("+APN Sta: %s", apn_sta ? "Need Updata" : "[Updata OK] or [No Need Updata]");
//	at_server_printfln("+APN Buffer: %s", apn_buffer);
//	
//	
//	
//	at_log_printf5("+APN Buffer: %s", apn_buffer);
//	return AT_RESULT_OK;
//}

//static at_result_t at_apn_setup(const char *args)
//{
//	int i;
//	char buf[APN_STR_LEN_MAX + 1];

//	//查询数据是否超出限制
//	if (sizeof(args) > (APN_STR_LEN_MAX + 1))
//		return AT_RESULT_PARSE_FAILE;
//	else
//		memset((uint8_t *)buf, 0, APN_STR_LEN_MAX + 1);

//	i = at_req_parse_args(args, "=%s", buf);
//	if (i != 1)
//		return AT_RESULT_PARSE_FAILE;

//	//数据保存
//	memset((uint8_t *)apn_buffer, 0, APN_STR_LEN_MAX);
//	strcpy(apn_buffer, buf);
//	apn_sta = 1;
//	at_server_printfln("AT+APN=%s",apn_buffer);
//	at_log_printf5("AT+APN=%s", apn_buffer);          //上传
//	
//	at_apn_query();


//	return AT_RESULT_OK;
//}


////eg:AT+APN?
////eg:AT+APN			设置为默认APN
////eg:AT+APN="IPV4V6","cnent","admin","admin"
//AT_CMD_EXPORT("AT+APN", "=<PDP_type>,[APN],[user_name],[password]", NULL, at_apn_query, at_apn_setup, NULL);
//#endif

////#if COMMUNICATION_WAY == COMMUNICATION_WAY_WIFI
/////*****************************************************************************************************
////函数名称：	AT_CMD_EXPORT("AT+WIFI", "=<ssid>,<password>", NULL, at_wifi_query, at_wifi_setup, at_wifi_exec)
////函数功能：	扩展指令-AT+WIFI
////******************************************************************************************************/
////static at_result_t at_wifi_query(void)
////{
////	at_server_printfln("+WIFI SSID: %s", YAX_Device.wifi_ssid);
////	at_server_printfln("+WIFI PASSWORD: %s", YAX_Device.wifi_password);
////	return AT_RESULT_OK;
////}

////static at_result_t at_wifi_setup(const char *args)
////{
////	int i;
////	char ssid[WIFI_SSID_STR_LEN_MAX];
////	char password[WIFI_PASSWORD_STR_LEN_MAX];

////	//清零
////	memset((uint8_t *)ssid, 0, WIFI_SSID_STR_LEN_MAX);
////	memset((uint8_t *)password, 0, WIFI_PASSWORD_STR_LEN_MAX);

////	i = at_req_parse_args(args, "=%s ,%s", ssid, password);
////	if (i != 2)
////		return AT_RESULT_PARSE_FAILE;

////	//保存数据
////	for (i = 0; i < WIFI_SSID_STR_LEN_MAX; i++)
////		YAX_Device.wifi_ssid[i] = ssid[i];
////	maindata_operation(MAINDATA_WRITE, MAINDATA_OPERATION_WIFI_SSID);

////	for (i = 0; i < WIFI_PASSWORD_STR_LEN_MAX; i++)
////		YAX_Device.wifi_password[i] = password[i];
////	maindata_operation(MAINDATA_WRITE, MAINDATA_OPERATION_WIFI_PASSWORD);

////	at_wifi_query();

////	return AT_RESULT_OK;
////}

////static at_result_t at_wifi_exec(void)
////{
////	at_server_printfln("+WIFI: Wireless distribution network");

////	espxx_auto_link_wifi_switch = 1;

////	lcdshow_page_cycle();

////	return AT_RESULT_OK;
////}

//////eg:AT+WIFI?
//////FIXME:注意设置WIFI时，输入SSID后需要增加一个空格(强制性的)
//////eg:AT+WIFI=taojin ,taojin888
//////eg:AT+WIFI
////AT_CMD_EXPORT("AT+WIFI", "=<ssid>,<password>", NULL, at_wifi_query, at_wifi_setup, at_wifi_exec);
////#endif

/////*****************************************************************************************************
////函数名称：	AT_CMD_EXPORT("AT+REPORT", NULL, NULL, NULL, NULL, at_report_exec)
////函数功能：	扩展指令-AT+REPORT
////******************************************************************************************************/
////static at_result_t at_report_exec(void)
////{
////	Agreement_Cycle_Report_Time = 0;
////	return AT_RESULT_OK;
////}

////AT_CMD_EXPORT("AT+REPORT", NULL, NULL, NULL, NULL, at_report_exec);








/////*****************************************************************************************************
////函数名称：	AT_CMD_EXPORT("AT+VOLT", NULL, NULL, at_volt_query, NULL, NULL);
////函数功能：	扩展指令-AT+VOLT
////******************************************************************************************************/
////static at_result_t at_volt_query(void)
////{
////	at_server_printfln("AT+VOLT=%.2f V",EM_VALUE.Va);
////	at_log_printf5("AT+VOLT=%.2f V",EM_VALUE.Va);
////	return AT_RESULT_OK;
////}
////AT_CMD_EXPORT("AT+VOLT", NULL, NULL, at_volt_query, NULL, NULL);
/////*****************************************************************************************************
////函数名称：	AT_CMD_EXPORT("AT+CURRENT", NULL, NULL, at_current_query, NULL, NULL);
////函数功能：	扩展指令-AT+CURRENT
////******************************************************************************************************/
////static at_result_t at_current_query(void)
////{
////	float x=0;
////	at_server_printfln("AT+CURRENT=%.4f A",((EM_VALUE.Ia>EM_VALUE.Ib)?EM_VALUE.Ia:EM_VALUE.Ib));
////	at_log_printf5("AT+CURRENT=%.4f A",((EM_VALUE.Ia>EM_VALUE.Ib)?EM_VALUE.Ia:EM_VALUE.Ib));
////	return AT_RESULT_OK;
////}
////AT_CMD_EXPORT("AT+CURRENT", NULL, NULL, at_current_query, NULL, NULL);


////函数名称：	AT_CMD_EXPORT("AT+STAREAD", NULL, NULL, at_staread_query, NULL, NULL);
////函数功能：	扩展指令-AT+STAREAD
////******************************************************************************************************/
////static at_result_t at_staread_query(void)
////{
////	at_server_printfln("AT+STAREAD=%x",EM_VALUE.Ib);
////	at_log_printf5("AT+STAREAD=%x",EM_VALUE.Ib);
////	return AT_RESULT_OK;
////}
////AT_CMD_EXPORT("AT+STAREAD", NULL, NULL, at_staread_query, NULL, NULL);



/////*****************************************************************************************************
////函数名称：	AT_CMD_EXPORT("AT+TOTELPOWER", NULL, NULL, at_totelpower_query, NULL, NULL);
////函数功能：	扩展指令-AT+TOTELPOWER
////******************************************************************************************************/
//static at_result_t at_totelpower_query(void)
//{
//	at_server_printfln("AT+TOTELPOWER=%.2f kwh",MainData.em_data.total_power);
//		at_log_printf5("AT+TOTELPOWER=%.2f kwh",MainData.em_data.total_power);
//	return AT_RESULT_OK;
//}
//AT_CMD_EXPORT("AT+TOTELPOWER", NULL, NULL, at_totelpower_query, NULL, NULL);
/////*****************************************************************************************************
////函数名称：	AT_CMD_EXPORT("AT+BALANCE", NULL, NULL, at_balance_query, NULL, NULL);
////函数功能：	扩展指令-AT+BALANCE
////******************************************************************************************************/

////static at_result_t at_balance_query(void)
////{
//////	at_server_printfln("AT+BALANCE=%.2f W",MainData.balance);
//////		at_log_printf5("AT+BALANCE=%.2f W",EM_VALUE.balance);
////	return AT_RESULT_OK;
////}
////AT_CMD_EXPORT("AT+BALANCE", NULL, NULL, at_balance_query, NULL, NULL);
/////*****************************************************************************************************

////函数名称：	AT_CMD_EXPORT("AT+METER", NULL, NULL, at_meter_query, NULL, NULL);
////函数功能：	扩展指令-AT+METER
////******************************************************************************************************/
//static at_result_t at_meter_query(void)
//{
//	at_server_printfln("AT+METER=%s",MainData.meter_info.meter_num);
//	at_log_printf5("AT+METER=%s",MainData.meter_info.meter_num);
//	return AT_RESULT_OK;
//}
//AT_CMD_EXPORT("AT+METER", NULL, NULL, at_meter_query, NULL, NULL);
/////*****************************************************************************************************
////函数名称：	AT_CMD_EXPORT("AT+READMETER", NULL, NULL, at_readmeter_query, NULL, NULL);
////函数功能：	扩展指令-AT+READMETER
////******************************************************************************************************/
//static at_result_t at_readmeter_query(void)
//{
//	at_server_printfln("AT+VOLT=%.2f V",EM_VALUE.Va);
//	at_server_printfln("AT+CURRENT=%.4f A",((EM_VALUE.Ia>EM_VALUE.Ib)?EM_VALUE.Ia:EM_VALUE.Ib));
////	at_server_printfln("AT+IB=%.4f A",EM_VALUE.Ib);	
//	at_server_printfln("AT+TOTELPOWER=%.2f W",MainData.em_data.total_power);
//	at_server_printfln("AT+BALANCE=%.2f",0);
//	at_server_printfln("AT+METER=%s",MainData.meter_info.meter_num);
//	
//	at_log_printf5("AT+METER=%s",MainData.meter_info.meter_num);	Delay_ms(100);
//	at_log_printf5("AT+VOLT=%.2f V",EM_VALUE.Va);	Delay_ms(100);
//	at_log_printf5("AT+CURRENT=%.4f A",((EM_VALUE.Ia>EM_VALUE.Ib)?EM_VALUE.Ia:EM_VALUE.Ib));	Delay_ms(100);
////	at_log_printf5("AT+IB=%.4f A",EM_VALUE.Ib);		Delay_ms(50);
//	at_log_printf5("AT+TOTELPOWER=%.2f kwh",MainData.em_data.total_power);	Delay_ms(200);
//	at_log_printf5("AT+BALANCE=%.2f",0);	Delay_ms(100);
//	
//	
//	return AT_RESULT_OK;
//}
//AT_CMD_EXPORT("AT+READMETER", NULL, NULL, at_readmeter_query, NULL, NULL);

///*****************************************************************************************************
//AT 命令根据传入的参数格式不同可以实现不同的功能，对于每个 AT 命令最多包含四种功能，如下所述：
//测试功能：AT+<x>=? 用于查询命令参数格式及取值范围；
//查询功能：AT+<x>? 用于返回命令参数当前值；
//设置功能：AT+<x>=... 用于用户自定义参数值；
//执行功能：AT+<x> 用于执行相关操作。
//******************************************************************************************************/

///*****************************************************************************
//** \brief	AT指令添加命令
//** \brief	_name_	    AT 命令名称
//** \brief	_args_expr_	AT 命令参数表达式；（无参数为 NULL，<> 中为必选参数，[] 中为可选参数）
//** \brief	_test_	    AT 测试功能函数名；（无实现为 NULL）
//** \brief	_query_	    AT 查询功能函数名；（同上）
//** \brief	_setup_	    AT 设置功能函数名；（同上）
//** \brief	_exec_	    AT 执行功能函数名；（同上）
//*****************************************************************************/


//float balance;
//static at_result_t at_balance_setup(const char *args)
//{
//	      
//        int i;

//        i = at_req_parse_args(args, "=%f", &balance);

//				if (i != 1)
//				  return AT_RESULT_PARSE_FAILE;
//				
//        at_server_printfln("AT+BALANCE=%.2f",balance);

//				return AT_RESULT_OK;
//}

//AT_CMD_EXPORT("AT+BALANCE", "=<num>", NULL, NULL, at_balance_setup, NULL);


////static at_result_t at_balance_query(void)
////{
//////	at_server_printfln("AT+BALANCE=%.2f W",MainData.balance);
//////		at_log_printf5("AT+BALANCE=%.2f W",EM_VALUE.balance);
////	return AT_RESULT_OK;
////}
////AT_CMD_EXPORT("AT+BALANCE", NULL, NULL, at_balance_query, NULL, NULL);



/*****************************************************************************************************
函数名称：	AT_CMD_EXPORT("AT+TRANS", "=<buf>", NULL, NULL, at_trans_setup, NULL);
函数功能：	扩展指令-AT+TRANS
******************************************************************************************************/
/* 透传指令 */
static at_result_t at_trans_setup(const char *args)
{
	int i;
	char *result;
	int len;
	char buf[255]={0};
	i = at_req_parse_args(args, "=\"%s", buf);
	
	result  = strstr(args,"\"");
	if (result != NULL)
	{
		uart1_rec_flag = 1;
		len = strlen(buf);
		uart1_sendbuf((uint8_t *)buf,len-1);
		uart1_SendData('\r');
		uart1_SendData('\n');
		uart1_rec_flag = 0;
	}
	else
	{
		return AT_RESULT_PARSE_FAILE;
	}
		

	return AT_RESULT_OK;
}
//eg:AT+TPASS=ON
//eg:AT+TPASS=OFF
AT_CMD_EXPORT("AT+TRANS", "=[buf]", NULL, NULL, at_trans_setup, NULL);

/*****************************************************************************************************
函数名称：	AT_CMD_EXPORT("AT+VALVE", "=<ON/OFF>", NULL, at_valve_query, at_valve_setup, NULL)
函数功能：	扩展指令-AT+VALVE
******************************************************************************************************/
/* 继电器指令 */
static at_result_t at_valve_query(void)
{
	const char *buf[2] = {"OFF", "ON"};

	at_server_printfln("+VALVE:%s", buf[(uint8_t)RELAY_STATE]);
	
	return AT_RESULT_OK;
}

static at_result_t at_valve_setup(const char *args)
{
	if (strstr(args, "=ON") != NULL)
	{
		relay_on();
		at_log_printf1("AT+VALVE=ON");
	}
	else
	{
		if (strstr(args, "=OFF") != NULL)
		{
			relay_off();
			at_log_printf1("AT+VALVE=OFF");
		}
		else
		{
			return AT_RESULT_PARSE_FAILE;
		}
	}

	
	return AT_RESULT_OK;
}

////eg:AT+VALVE=ON
////eg:AT+VALVE=OFF
AT_CMD_EXPORT("AT+VALVE", "=<ON/OFF>", NULL, at_valve_query, at_valve_setup, NULL);

extern uint8_t top_isopen;
extern uint8_t terminal_isopen;
extern uint8_t current_reversal_end_flag ;


uint8_t getAlarmBin(uint8_t voltage,uint8_t relay, uint8_t openup_cap, uint8_t terminal_isopen,uint8_t current_reversal ,uint8_t bypass){
	uint8_t status = 0;
	status |= (voltage           &0x01)<<0;
	status |= (relay             &0x01)<<1;
	status |= (openup_cap        &0x01)<<2;
	status |= (terminal_isopen   &0x01)<<3;
	status |= (current_reversal  &0x01)<<4;
	status |= (bypass            &0x01)<<5;
	return status;
} 

/*****************************************************************************************************
函数名称：	static at_result_t at_meterdata_query(void)
函数功能：	
******************************************************************************************************/
/* 读电表数据指令 */
static at_result_t at_readmeter_query(void)
{
	float total_power = EM_DATA.positive_active_total_power + EM_DATA.opositive_active_total_power;

	at_log_printf("AT+VOLT=A,%.2f", EM_VALUE.A_Phase_parameter.Va);
	at_log_printf("AT+VOLT=B,%.2f", EM_VALUE.B_Phase_parameter.Vb);
	at_log_printf("AT+VOLT=C,%.2f", EM_VALUE.C_Phase_parameter.Vc);
	at_log_printf("AT+CURRENT=A,%.4f", EM_VALUE.A_Phase_parameter.Ia);
	at_log_printf("AT+CURRENT=B,%.4f", EM_VALUE.B_Phase_parameter.Ib);
	at_log_printf("AT+CURRENT=C,%.4f", EM_VALUE.C_Phase_parameter.Ic);
	at_log_printf("AT+TOTELPOWER=%.2f", total_power);
	//at_log_printf("AT+ALARM=%d", top_isopen);Delay_ms(20);
	at_log_printf("At+ALARM=%d", getAlarmBin(MainData.em_special.undervoltage,MainData.relay_state,top_isopen,terminal_isopen,current_reversal_end_flag,bypass_detection_flag));Delay_ms(20);
	
	at_log_printf1("AT+VOLT=A,%.2f", EM_VALUE.A_Phase_parameter.Va);Delay_ms(20);
	at_log_printf1("AT+VOLT=B,%.2f", EM_VALUE.B_Phase_parameter.Vb);Delay_ms(20);
	at_log_printf1("AT+VOLT=C,%.2f", EM_VALUE.C_Phase_parameter.Vc);Delay_ms(20);
	at_log_printf1("AT+CURRENT=A,%.4f", EM_VALUE.A_Phase_parameter.Ia);Delay_ms(20);
	at_log_printf1("AT+CURRENT=B,%.4f", EM_VALUE.B_Phase_parameter.Ib);Delay_ms(20);
	at_log_printf1("AT+CURRENT=C,%.4f", EM_VALUE.C_Phase_parameter.Ic);Delay_ms(20);
	at_log_printf1("AT+TOTELPOWER=%.2f", total_power);Delay_ms(20);
	at_log_printf1("AT+ALARM=%d", getAlarmBin(MainData.em_special.undervoltage,MainData.relay_state,top_isopen,terminal_isopen,current_reversal_end_flag,bypass_detection_flag));Delay_ms(20);

	return AT_RESULT_OK;                              
}
AT_CMD_EXPORT("AT+READMETER", NULL, NULL, at_readmeter_query, NULL, NULL);

/*****************************************************************************************************
函数名称：	static at_result_t at_readalarm_query(void)
函数功能：	
******************************************************************************************************/
/* 读电表报警数据指令 */
// static at_result_t at_readalarm_query(void)
// {
// 	//float total_power = EM_DATA.positive_active_total_power + EM_DATA.opositive_active_total_power;

// 	at_log_printf("AT+ALARM=%d", MainData.em_special.uncap_cover1);
// 	//at_log_printf1("AT+,%d", MainData.em_special.uncap_cover1);Delay_ms(20);
	
// 	at_log_printf1("AT+ALARM=%d", MainData.em_special.uncap_cover1);Delay_ms(20);

// 	return AT_RESULT_OK;                              
// }
// AT_CMD_EXPORT("AT+ALARM", NULL, NULL, at_readalarm_query, NULL, NULL);

/* 读电能指令 */
static at_result_t at_total_power_query(void)
{
	float total_power = EM_DATA.positive_active_total_power + EM_DATA.opositive_active_total_power;
	at_log_printf1("AT+TOTELPOWER=%.2f", total_power);Delay_ms(20);
	at_log_printf("AT+TOTELPOWER=%.2f", total_power);
	return AT_RESULT_OK;
}
AT_CMD_EXPORT("AT+TOTELPOWER", NULL, NULL, at_total_power_query, NULL, NULL);


/* 读表号指令 */
static at_result_t at_meter_query(void)
{
	char meternum[11];
	
	memcpy(meternum, &MainData.meter_info.meter_num, 10);
	meternum[10] = '\0';
	at_server_printfln("meter id:%s" , meternum);
	at_log_printf1("AT+METER=%s", meternum);
	return AT_RESULT_OK;	
}
static at_result_t at_meter_setup(const char *args)
{
	int i,length;
	char meternum[11];
	i = at_req_parse_args(args , "=%s" , meternum);
	length = strlen(meternum);
	if ((i != 1) || (length != 10))
	return AT_RESULT_PARSE_FAILE;


	memcpy(&MainData.meter_info.meter_num, &meternum, 10);

	DataLayer_operation(MAINDATA_WRITE , DATALAYER_OPERATION_METER_INFO);
	at_server_printfln("meter id:%s" , meternum);

	return AT_RESULT_OK;
}
AT_CMD_EXPORT("AT+METER", "=<n>", NULL, at_meter_query, at_meter_setup, NULL)


static at_result_t at_test_setup(const char *args)
{
	int i,length;
	float value;
	i = at_req_parse_args(args , "=%f" , &value);

	if ((i != 1) )
	return AT_RESULT_PARSE_FAILE;

	
	log_print2(LL_ALL, "value:%.2f", value);
	EM_CHECK.D_phase_error_correct.Id_value = (int32_t)em_ratioerror_compute(value, 0);//零线电流
	UpdateRaccoonParaABC(DPhy);
	return AT_RESULT_OK;
}
AT_CMD_EXPORT("AT+TEST", "=<n>", NULL, NULL, at_test_setup, NULL)

// 测试指令不开放
///* 余量指令 */
static at_result_t at_balance_setup(const char *args)
{
	int i;
	float recv_balance = 0.0f;
	i = at_req_parse_args(args, "=%f", &recv_balance);

	if (i != 1)
		return AT_RESULT_PARSE_FAILE;

	if(recv_balance > 9999999.99)
	{
		MainData.balance = 9999999.99;
	}
	else
	{
		MainData.balance = recv_balance;
	}

	DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_BALANCE);
	
	at_server_printfln("AT+BALANCE=%.2f",MainData.balance);
	return AT_RESULT_OK;
	
	
}
AT_CMD_EXPORT("AT+BALANCE", "=<n>", NULL, NULL, at_balance_setup, NULL)


/*****************************************************************************************************
函数名称：	static at_result_t at_vcoef_query(void)
函数功能：	查询电压校准系数
******************************************************************************************************/
static at_result_t at_vcoef_query(void)
{
	at_server_printfln("+VCOEF:%.4f", em_config.voltage_coefficient);
	return AT_RESULT_OK;
}

/*****************************************************************************************************
函数名称：	static at_result_t at_vcoef_setup(const char *args)
函数功能：	设置电压校准系数
参数说明：	args - 电压校准系数值 (建议范围：0.5 ~ 2.0)
******************************************************************************************************/
static at_result_t at_vcoef_setup(const char *args)
{
	float coef;
	int i;
	
	i = at_req_parse_args(args, "=%f", &coef);
	if (i != 1)
	{
		return AT_RESULT_PARSE_FAILE;
	}
	
	// 参数有效性检查
	if (coef < 0.1 || coef > 10.0)
	{
		at_server_printfln("Error: Coefficient out of range (0.1 ~ 10.0)");
		return AT_RESULT_FAILE;
	}
	
	em_config.voltage_coefficient = coef;
	DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_VOLTAGE_COEF);
	
	at_server_printfln("+VCOEF:%.4f", em_config.voltage_coefficient);
	return AT_RESULT_OK;
}
AT_CMD_EXPORT("AT+VCOEF", "=<coefficient>", NULL, at_vcoef_query, at_vcoef_setup, NULL);


/*****************************************************************************************************
函数名称：	static at_result_t at_icoef_query(void)
函数功能：	查询电流校准系数
******************************************************************************************************/
static at_result_t at_icoef_query(void)
{
	at_server_printfln("+ICOEF:%.4f", em_config.current_coefficient);
	return AT_RESULT_OK;
}

/*****************************************************************************************************
函数名称：	static at_result_t at_icoef_setup(const char *args)
函数功能：	设置电流校准系数
参数说明：	args - 电流校准系数值 (建议范围：0.5 ~ 2.0)
******************************************************************************************************/
static at_result_t at_icoef_setup(const char *args)
{
	float coef;
	int i;
	
	i = at_req_parse_args(args, "=%f", &coef);
	if (i != 1)
	{
		return AT_RESULT_PARSE_FAILE;
	}
	
	// 参数有效性检查
	if (coef < 0.1 || coef > 30.0)
	{
		at_server_printfln("Error: Coefficient out of range (0.1 ~ 30.0)");
		return AT_RESULT_FAILE;
	}
	
	em_config.current_coefficient = coef;
	DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_CURRENT_COEF);
	
	at_server_printfln("+ICOEF:%.4f", em_config.current_coefficient);
	return AT_RESULT_OK;
}
AT_CMD_EXPORT("AT+ICOEF", "=<coefficient>", NULL, at_icoef_query, at_icoef_setup, NULL);


/*****************************************************************************************************
函数名称：	static at_result_t at_pcoef_query(void)
函数功能：	查询功率校准系数
******************************************************************************************************/
static at_result_t at_pcoef_query(void)
{
	at_server_printfln("+PCOEF:%.4f", em_config.power_coefficient);
	return AT_RESULT_OK;
}

/*****************************************************************************************************
函数名称：	static at_result_t at_pcoef_setup(const char *args)
函数功能：	设置功率校准系数
参数说明：	args - 功率校准系数值 (建议范围：0.5 ~ 2.0)
******************************************************************************************************/
static at_result_t at_pcoef_setup(const char *args)
{
	float coef;
	int i;
	
	i = at_req_parse_args(args, "=%f", &coef);
	if (i != 1)
	{
		return AT_RESULT_PARSE_FAILE;
	}
	
	// 参数有效性检查
	if (coef < 0.1 || coef > 10.0)
	{
		at_server_printfln("Error: Coefficient out of range (0.1 ~ 10.0)");
		return AT_RESULT_FAILE;
	}
	
	em_config.power_coefficient = coef;
	DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_POWER_COEF);
	
	at_server_printfln("+PCOEF:%.4f", em_config.power_coefficient);
	return AT_RESULT_OK;
}
AT_CMD_EXPORT("AT+PCOEF", "=<coefficient>", NULL, at_pcoef_query, at_pcoef_setup, NULL);

/*****************************************************************************************************
函数名称：	void myrtc_dec_to_bcd(void)
函数功能：	RTC时钟十进制转BCD码
输入参数：	uint8_t data		十进制数
返回参数：	BCD码
******************************************************************************************************/
uint8_t myrtc_dec_to_bcd(uint8_t data)
{
	uint8_t temp;

	temp = ((data / 10) << 4) + (data % 10);

	return temp;
}

/*****************************************************************************************************
函数名称：	void myrtc_bcd_to_dec(void)
函数功能：	RTC时钟BCD码转十进制
输入参数：	uint8_t data		BCD码
返回参数：	十进制数
******************************************************************************************************/
uint8_t myrtc_bcd_to_dec(uint8_t data)
{
	uint8_t temp;

	temp = (((data >> 4) & 0x0F) * 10) + (data & 0x0F);

	return temp;
}


/*****************************************************************************************************
函数名称：        AT_CMD_EXPORT("AT+TIME", "=<year>-<mon>-<day> <hour>:<minu>:<sec>", NULL, NULL, at_time_setup, NULL);
函数功能：        扩展指令-AT+TIME
******************************************************************************************************/
static at_result_t at_time_setup(const char *args)
{
    int i;
                RTC_TimeTypeDef Time_Struct;
                int time_int[6] = {0};
    i = at_req_parse_args(args, "=%d-%d-%d %d:%d:%d"
                                                                                                        , &time_int[0]
                          , &time_int[1]
                          , &time_int[2]
                          , &time_int[3]
                          , &time_int[4]
                          , &time_int[5]);

                at_server_printfln("set time1=%02d-%02d-%02d %02d:%02d:%02d" , time_int[0]
                                                                                        ,time_int[1]
                                                                                        ,time_int[2]
                                                                                        ,time_int[3]
                                                                                        ,time_int[4]
                                                                                        ,time_int[5] );
         
    if (i != 6) {
        return AT_RESULT_PARSE_FAILE;
    }
                

        Time_Struct.Year    =  (time_int[0]);
        Time_Struct.Month   =  (time_int[1]);
        Time_Struct.Date    =  (time_int[2]);
        Time_Struct.Hours   =  (time_int[3]);
        Time_Struct.Minutes =  (time_int[4]);
        Time_Struct.Seconds =  (time_int[5]);
        //RTC_SetTime(&Time_Struct);
        at_server_printfln("set time2=%02x-%02x-%02x %02x:%02x:%02x",hex_to_bcd(time_int[0])
                                                                                        ,hex_to_bcd(time_int[1])
                                                                                        ,hex_to_bcd(time_int[2])
                                                                                        ,hex_to_bcd(time_int[3])
                                                                                        ,hex_to_bcd(time_int[4])
                                                                                        ,hex_to_bcd(time_int[5]) );
                

    return AT_RESULT_OK;
}

AT_CMD_EXPORT("AT+XiaTIME", "=<year-mon-day hour:minu:sec>", NULL, NULL, at_time_setup, NULL);

/////*****************************************************************************************************
////函数名称：        AT_CMD_EXPORT("AT+TIME", "=<year>-<mon>-<day> <hour>:<minu>:<sec>", NULL, NULL, at_time_setup, NULL);
////函数功能：        扩展指令-AT+testtime
////******************************************************************************************************/
//static at_result_t at_test_time_query(void)
//{
//	RTC_TimeTypeDef Time_Struct;
//	RTC_GetTime(&Time_Struct);
//	at_server_printfln("+time:%02d-%02d-%02d %02d:%02d:%02d", bbb(Time_Struct.Year-2000), bbb(Time_Struct.Month)
//	, bbb(Time_Struct.Date), bbb(Time_Struct.Hours), bbb(Time_Struct.Minutes), bbb(Time_Struct.Seconds));
//	return AT_RESULT_OK;
//}

//static at_result_t at_test_time_setup(const char *args)
//{
//    int i;
//                RTC_TimeTypeDef Time_Struct;
//                int time_int[6] = {0};
//    i = at_req_parse_args(args, "=%d-%d-%d %d:%d:%d"
//                          , &time_int[0]
//                          , &time_int[1]
//                          , &time_int[2]
//                          , &time_int[3]
//                          , &time_int[4]
//                          , &time_int[5]);

//                at_server_printfln("set time1=%02d-%02d-%02d %02d:%02d:%02d" , time_int[0]
//																																						,time_int[1]
//																																						,time_int[2]
//																																						,time_int[3]
//																																						,time_int[4]
//																																					  ,time_int[5] );
//         
//    if (i != 6) {
//        return AT_RESULT_PARSE_FAILE;
//    }
//                

//        Time_Struct.Year    =  (time_int[0]);
//        Time_Struct.Month   =  (time_int[1]);
//        Time_Struct.Date    =  (time_int[2]);
//        Time_Struct.Hours   =  (time_int[3]);
//        Time_Struct.Minutes =  (time_int[4]);
//        Time_Struct.Seconds =  (time_int[5]);
//        RTC_SetTime(&Time_Struct);
//		

//        at_server_printfln("set time2=%02x-%02x-%02x %02x:%02x:%02x",hex_to_bcd(time_int[0])
//                                                                                        ,hex_to_bcd(time_int[1])
//                                                                                        ,hex_to_bcd(time_int[2])
//                                                                                        ,hex_to_bcd(time_int[3])
//                                                                                        ,hex_to_bcd(time_int[4])
//                                                                                        ,hex_to_bcd(time_int[5]) );
//                

//    return AT_RESULT_OK;
//}

//AT_CMD_EXPORT("AT+TESTSETTIME", "=<year-mon-day hour:minu:sec>", NULL, at_test_time_query, at_test_time_setup, NULL);



void RTC_Time_Set_Test(	uint32_t init_year,
								uint32_t init_month,
								uint32_t init_date,
								uint32_t init_utc_hour,
								uint32_t init_minute,
								uint32_t init_second) 
{
    // 1. 初始化当前时间（十进制，非BCD，基于UTC时区）
    uint32_t curr_year    = init_year;
    uint32_t curr_month   = init_month;
    uint32_t curr_date    = init_date;
    uint32_t curr_utc_h   = init_utc_hour;
    uint32_t curr_min     = init_minute;
    uint32_t curr_sec     = init_second;
        // ② 处理“分→时”进位（分钟≥60则进1小时，分钟取余）
        if (curr_min >= 60) {
            curr_min -= 60;  // 分钟归零（如65→5）
            curr_utc_h += 1; // 小时+1
        }

        // ③ 处理“时→日”进位（UTC小时≥24则进1天，小时取余）
        if (curr_utc_h >= 24) {
            curr_utc_h -= 24; // 小时归零（如25→1）
            curr_date += 1;   // 日期+1
        }

        // ④ 处理“日→月”进位（需先判断当月最大天数）
        // 辅助：获取当月最大天数（考虑闰年2月）
        uint32_t max_day = 31; // 默认大月（1/3/5/7/8/10/12）
        if (curr_month == 4 || curr_month == 6 || curr_month == 9 || curr_month == 11) {
            max_day = 30; // 小月（4/6/9/11）
        } else if (curr_month == 2) {
            // 闰年判断：能被4整除且不能被100整除，或能被400整除
            if ((curr_year % 4 == 0 && curr_year % 100 != 0) || (curr_year % 400 == 0)) {
                max_day = 29; // 闰年2月
            } else {
                max_day = 28; // 平年2月
            }
        }

        // 日期超过当月最大天数，进1月，日期归零
        if (curr_date > max_day) {
            curr_date -= max_day; // 日期归零（如32→1，29→1（平年2月））
            curr_month += 1;      // 月份+1
        }

        // ⑤ 处理“月→年”进位（月份≥13则进1年，月份取余）
        if (curr_month >= 13) {
            curr_month -= 12; // 月份归零（如13→1）
            curr_year += 1;   // 年份+1
        }

        /************************** 第二步：UTC时间转+8时区 **************************/
        uint32_t gmt8_h = curr_utc_h + 8; // UTC+8小时
        uint32_t gmt8_date = curr_date;   // +8时区日期（初始与UTC一致）
        uint32_t gmt8_month = curr_month; // +8时区月份
        uint32_t gmt8_year = curr_year;   // +8时区年份

        // 处理+8时区“时→日”进位（如UTC 16→16+8=24→0时，日期+1）
        if (gmt8_h >= 24) 
		{
            gmt8_h -= 24;      // 小时归零（24→0，25→1）
            gmt8_date += 1;    // 日期+1

            // 重新计算+8时区日期对应的当月最大天数（避免跨月）
            uint32_t gmt8_max_day = 31;
            if (gmt8_month == 4 || gmt8_month == 6 || gmt8_month == 9 || gmt8_month == 11) {
                gmt8_max_day = 30;
            } else if (gmt8_month == 2) {
                if ((gmt8_year % 4 == 0 && gmt8_year % 100 != 0) || (gmt8_year % 400 == 0)) {
                    gmt8_max_day = 29;
                } else {
                    gmt8_max_day = 28;
                }
            }

            // +8时区日期进位（如12月31日→1月1日）
            if (gmt8_date > gmt8_max_day) {
                gmt8_date -= gmt8_max_day;
                gmt8_month += 1;
                if (gmt8_month >= 13) {
                    gmt8_month -= 12;
                    gmt8_year += 1;
                }
            }
        }

        /************************** 第三步：十进制转BCD码并设置RTC **************************/
        // 年：4位BCD（如2024→0x2024）
        rTime.Year = hex_to_bcd(gmt8_year);
        // 月：2位BCD（如1→0x01，12→0x12）
        rTime.Month = hex_to_bcd(gmt8_month);
        // 日：2位BCD（如5→0x05，31→0x31）
        rTime.Date = hex_to_bcd(gmt8_date);
        // 时（+8时区）：2位BCD（如8→0x08，23→0x23）
        rTime.Hours = hex_to_bcd(gmt8_h);
        // 分：2位BCD（如5→0x05，59→0x59）
        rTime.Minutes = hex_to_bcd(curr_min);
        // 秒：2位BCD（固定初始秒值，若需自增可补充逻辑）
        rTime.Seconds = hex_to_bcd(curr_sec);

        // 设置RTC时间（RTC_INACCURATE：非精确模式，按实际需求调整）
        RTC_SetTime(&rTime);
        // 读取RTC时间（验证设置结果，可选）
        RTC_GetTime(&rTime);
				
				log_print2(LL_ALL,
				"%02d-%02d-%02d  %02d:%02d:%02d",
				rTime.Year - 2000, 
				rTime.Month, 
				rTime.Date,
				rTime.Hours, 
				rTime.Minutes, 
				rTime.Seconds);
}


// 改表内时间
static at_result_t meter_time_set(const char *args)
{
        int i;
        uint32_t init_year, init_month, init_date, init_utc_hour, init_minute, init_second;
        i = at_req_parse_args(args , "=%d-%d-%d %d:%d:%d", &init_year, &init_month, &init_date, &init_utc_hour, &init_minute, &init_second);
        if ((i != 6))
        return AT_RESULT_PARSE_FAILE;
        

        RTC_Time_Set_Test(init_year, init_month, init_date, init_utc_hour, init_minute, init_second);
        
        return AT_RESULT_OK;
}
AT_CMD_EXPORT("AT+TIME", "=<year-mon-day hour:minu:sec>", NULL, NULL, meter_time_set, NULL)

void alert_report_event_eventproc(void)
{
	if(gui_alert_report_Event & FLAG_ALERT_METER_COVER_OPEN){
		log_print1(LL_ALL ,"AT+ALERT=%02x-%02x-%02x %02x:%02x:%02x,%02x",(rTime.Year-2000)
                                                                        ,(rTime.Month)
                                                                        ,(rTime.Date)
                                                                        ,(rTime.Hours)
                                                                        ,(rTime.Minutes)
                                                                        ,(rTime.Seconds)
                                                                        ,0x01);
		gui_alert_report_Event &=~FLAG_ALERT_METER_COVER_OPEN;
	}else if(gui_alert_report_Event & FLAG_ALERT_METER_TERMINAL_COVER_OPEN){
		log_print1(LL_ALL,"AT+ALERT=%02x-%02x-%02x %02x:%02x:%02x,%02x",(rTime.Year-2000)
                                                                        ,(rTime.Month)
                                                                        ,(rTime.Date)
                                                                        ,(rTime.Hours)
                                                                        ,(rTime.Minutes)
                                                                        ,(rTime.Seconds)
                                                                        ,0x02);
		gui_alert_report_Event &=~FLAG_ALERT_METER_TERMINAL_COVER_OPEN;
	}
	else if(gui_alert_report_Event & FLAG_ALERT_REVERSE_CURRENT){
		log_print1(LL_ALL,"AT+ALERT=%02x-%02x-%02x %02x:%02x:%02x,%02x",(rTime.Year-2000)
                                                                        ,(rTime.Month)
                                                                        ,(rTime.Date)
                                                                        ,(rTime.Hours)
                                                                        ,(rTime.Minutes)
                                                                        ,(rTime.Seconds)
                                                                        ,0x04);
		gui_alert_report_Event &=~FLAG_ALERT_REVERSE_CURRENT;
	}
	else if(gui_alert_report_Event & FLAG_ALERT_POWER_ON){
		gui_alert_report_Event &=~FLAG_ALERT_POWER_ON;
	}
	else if (gui_alert_report_Event&FLAG_ALERT_TINE_SET){
		log_print1(LL_ALL,"AT+ALERT=%02x-%02x-%02x %02x:%02x:%02x,%02x",(rTime.Year-2000)
                                                                        ,(rTime.Month)
                                                                        ,(rTime.Date)
                                                                        ,(rTime.Hours)
                                                                        ,(rTime.Minutes)
                                                                        ,(rTime.Seconds)
                                                                        ,0x10);
		gui_alert_report_Event &=~FLAG_ALERT_TINE_SET;
	}
	else if (gui_alert_report_Event&FLAG_ALERT_BYPASS){
		log_print1(LL_ALL,"AT+ALERT=%02x-%02x-%02x %02x:%02x:%02x,%02x",(rTime.Year-2000)
                                                                        ,(rTime.Month)
                                                                        ,(rTime.Date)
                                                                        ,(rTime.Hours)
                                                                        ,(rTime.Minutes)
                                                                        ,(rTime.Seconds)
                                                                        ,0x20);
		gui_alert_report_Event &=~FLAG_ALERT_BYPASS;
	}

}