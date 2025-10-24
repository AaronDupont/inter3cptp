/*****************************************************************************************************
****公司名称：■无锡中仪智能科技有限公司
****文件名称：■at_server.c
****摘    要：■AT指令当服务器结构代码代码
****作	  者：■杨爱祥
****联系方式：■18651577416
****更新记录：
----20200209：1、第一次建立版本 V0.0.1；
------------：2、构建大体框架，如：接收发送结构，处理函数 ... ；
----20200210：1、完成基础框架构建，开始整合命令；
----20200224：1、适配低功耗模式；
----20200401：1、更新数据量的多少比较的BUG；
----20200401：1、更正必选参数和可选参数之间的数据多少关系，取消限制；
----20200609：1、对某些错误添加日志；
******************************************************************************************************/
#include "at.h"
#include "debug.h"
// clang-format off
#define AT_CMD_CHAR_0                  '0'
#define AT_CMD_CHAR_9                  '9'
#define AT_CMD_QUESTION_MARK           '?'
#define AT_CMD_EQUAL_MARK              '='
#define AT_CMD_L_SQ_BRACKET            '['
#define AT_CMD_R_SQ_BRACKET            ']'
#define AT_CMD_L_ANGLE_BRACKET         '<'
#define AT_CMD_R_ANGLE_BRACKET         '>'
#define AT_CMD_COMMA_MARK              ','
#define AT_CMD_SEMICOLON               ';'
#define AT_CMD_CR                      '\r'
#define AT_CMD_LF                      '\n'

//error code definitions
#define AT_ERROR						-1	/**< A generic error happens */
#define AT_EOK							0	/**< There is no error */
// clang-format on

static at_server_t at_server_local = NULL;
static at_cmd_t cmd_table = NULL;
static uint32_t cmd_num;

/*****************************************************************************************************
函数名称：	int at_req_parse_args(const char *req_args, const char *req_expr, ...)
函数功能：	AT服务器请求参数分析重组
输入参数：	const char *req_args        请求参数
--------    const char *req_expr        请求表达式
返回参数：	-1 : 分析参数失败
--------     0 : 不匹配分析
--------    >0 : 成功分析的参数数量
******************************************************************************************************/
int at_req_parse_args(const char *req_args, const char *req_expr, ...)
{
	va_list args;
	int req_args_num = 0;

	if ((req_args == NULL) || (req_expr == NULL))
		return AT_ERROR;

	va_start(args, req_expr);

	req_args_num = vsscanf(req_args, req_expr, args);

	va_end(args);

	return req_args_num;
}

/*****************************************************************************************************
函数名称：	void at_server_print_result(at_result_t result)
函数功能：	AT服务器发送命令执行结果给AT客户端
输入参数：	at_result_t result      命令执行结果
返回参数：	无
******************************************************************************************************/
void at_server_print_result(at_result_t result)
{
	switch (result)
	{
	case AT_RESULT_OK:
//		at_log_printf1("OK");
		at_server_printfln("OK");
		break;

	case AT_RESULT_FAILE:
		at_log_printf1("ERROR");
		at_server_printfln("ERROR");
		break;

	case AT_RESULT_NULL:
		break;

	case AT_RESULT_CMD_ERR:
		at_server_printfln("ERR CMD MATCH FAILED!");
		at_server_print_result(AT_RESULT_FAILE);
		break;

	case AT_RESULT_CHECK_FAILE:
		at_server_printfln("ERR CHECK ARGS FORMAT FAILED!");
		at_server_print_result(AT_RESULT_FAILE);
		break;

	case AT_RESULT_PARSE_FAILE:
		at_server_printfln("ERR PARSE ARGS FAILED!");
		at_server_print_result(AT_RESULT_FAILE);
		break;

	default:
		break;
	}
}

/*****************************************************************************************************
函数名称：	void at_server_print_all_cmd(void)
函数功能：	AT服务器打印所有命令到AT客户端
输入参数：	无
返回参数：	无
******************************************************************************************************/
void at_server_print_all_cmd(void)
{
	uint32_t i = 0;

	at_server_printfln("Commands list : ");

	for (i = 0; i < cmd_num; i++)
	{
		at_server_printf("%s", cmd_table[i].name);

		if (cmd_table[i].args_expr)
		{
			at_server_printfln("%s", cmd_table[i].args_expr);
		}
		else
		{
			at_server_printf("%c%c", AT_CMD_CR, AT_CMD_LF);
		}
	}
}

/*****************************************************************************************************
函数名称：	static int at_check_args(const char *args, const char *args_format)
函数功能：	AT服务器请求参数检查
输入参数：	const char *args            请求参数
--------    const char *args_format     请求表达式
返回参数：	-1 : 分析参数失败
--------     0 : 检查成功
******************************************************************************************************/
static int at_check_args(const char *args, const char *args_format)
{
	uint32_t left_sq_bracket_num = 0, right_sq_bracket_num = 0;
	uint32_t left_angle_bracket_num = 0, right_angle_bracket_num = 0;
	uint32_t comma_mark_num = 0;
	uint32_t i = 0;

	if ((args == NULL) || (args_format == NULL))
		return AT_ERROR;

	for (i = 0; i < strlen(args_format); i++)
	{
		switch (args_format[i])
		{
		case AT_CMD_L_SQ_BRACKET:
			left_sq_bracket_num++;
			break;

		case AT_CMD_R_SQ_BRACKET:
			right_sq_bracket_num++;
			break;

		case AT_CMD_L_ANGLE_BRACKET:
			left_angle_bracket_num++;
			break;

		case AT_CMD_R_ANGLE_BRACKET:
			right_angle_bracket_num++;
			break;

		default:
			break;
		}
	}

	//必选参数符号<>和可选参数符号[]必需成对出现
	//取消必选参数和可选参数的数据量的比较
	//if ((left_sq_bracket_num != right_sq_bracket_num) || (left_angle_bracket_num != right_angle_bracket_num) || (left_sq_bracket_num > left_angle_bracket_num))
	if ((left_sq_bracket_num != right_sq_bracket_num) || (left_angle_bracket_num != right_angle_bracket_num))
	{
		return AT_ERROR;
	}

	for (i = 0; i < strlen(args); i++)
	{
		if (args[i] == AT_CMD_COMMA_MARK)
		{
			comma_mark_num++;
		}
	}

	//实际输入的参数不能大于必选参数和可选参数之和，而且不能小于必选参数
	if (((comma_mark_num + 1) > (left_angle_bracket_num + left_sq_bracket_num)) || ((comma_mark_num + 1) < left_angle_bracket_num))
	{
		return AT_ERROR;
	}

	return AT_EOK;
}

/*****************************************************************************************************
函数名称：	static int at_cmd_process(at_cmd_t cmd, const char *cmd_args)
函数功能：	AT服务器对命令解析
输入参数：	at_cmd_t cmd                请求命令
--------    const char *cmd_args        请求命令参数表达式
返回参数：	-1 : 分析参数失败
--------     0 : 检查成功
******************************************************************************************************/
static int at_cmd_process(at_cmd_t cmd, const char *cmd_args)
{
	at_result_t result = AT_RESULT_OK;

	if ((cmd == NULL) || (cmd_args == NULL))
		return AT_ERROR;

	if ((cmd_args[0] == AT_CMD_EQUAL_MARK) && (cmd_args[1] == AT_CMD_QUESTION_MARK) && (cmd_args[2] == AT_CMD_CR))
	{
		//判断是否为test命令
		if (cmd->test == NULL)
		{
			at_server_print_result(AT_RESULT_CMD_ERR);
			return AT_ERROR;
		}

		result = cmd->test();
		at_server_print_result(result);
	}
	else if ((cmd_args[0] == AT_CMD_QUESTION_MARK) && (cmd_args[1] == AT_CMD_CR))
	{
		//判断是否为query命令
		if (cmd->query == NULL)
		{
			at_server_print_result(AT_RESULT_CMD_ERR);
			return AT_ERROR;
		}

		result = cmd->query();
		at_server_print_result(result);
	}
	else if ((cmd_args[0] == AT_CMD_EQUAL_MARK) || ((cmd_args[0] >= AT_CMD_CHAR_0) && (cmd_args[0] <= AT_CMD_CHAR_9) && (cmd_args[1] == AT_CMD_CR)))
	{
		//判断是否为setup命令
		if (cmd->setup == NULL)
		{
			at_server_print_result(AT_RESULT_CMD_ERR);
			return AT_ERROR;
		}

		if(strstr(cmd->name, "AT+TRANS") == NULL)
		{
			if (at_check_args(cmd_args, cmd->args_expr) < 0)
			{
				at_server_print_result(AT_RESULT_CHECK_FAILE);
				return AT_ERROR;
			}
		}

		result = cmd->setup(cmd_args);
		at_server_print_result(result);
	}
	else if (cmd_args[0] == AT_CMD_CR)
	{
		//判断是否为exec命令
		if (cmd->exec == NULL)
		{
			at_server_print_result(AT_RESULT_CMD_ERR);
			return AT_ERROR;
		}

		result = cmd->exec();
		at_server_print_result(result);
	}
	else
	{
		at_server_print_result(AT_RESULT_CMD_ERR);
		return AT_ERROR;
	}

	return AT_EOK;
}

/*****************************************************************************************************
函数名称：	static at_cmd_t at_find_cmd(const char *cmd)
函数功能：	AT服务器查找对应命令
输入参数：	const char *cmd                请求命令
返回参数：	命令结构体指针
******************************************************************************************************/
static at_cmd_t at_find_cmd(const char *cmd)
{
	uint32_t i = 0;

	if (cmd_table == NULL)
		return NULL;

	for (i = 0; i < cmd_num; i++)
	{
		if (!strcasecmp(cmd, cmd_table[i].name))
		{
			return &cmd_table[i];
		}
	}
	return NULL;
}

/*****************************************************************************************************
函数名称：	static int at_cmd_get_name(const char *cmd_buffer, char *cmd_name)
函数功能：	AT服务器从数据库中查找有效命令名称
输入参数：	const char *cmd_buffer	需查找的数据库
--------    char *cmd_name			指令名称
返回参数：	 O:OK
---------	-1:error
******************************************************************************************************/
static int at_cmd_get_name(const char *cmd_buffer, char *cmd_name)
{
	uint32_t cmd_name_len = 0, i = 0;

	if ((cmd_buffer == NULL) || (cmd_name == NULL))
		return AT_ERROR;

	for (i = 0; i < strlen(cmd_buffer) + 1; i++)
	{
		if ((*(cmd_buffer + i) == AT_CMD_QUESTION_MARK) || (*(cmd_buffer + i) == AT_CMD_EQUAL_MARK) || (*(cmd_buffer + i) == AT_CMD_CR) || ((*(cmd_buffer + i) >= AT_CMD_CHAR_0) && (*(cmd_buffer + i) <= AT_CMD_CHAR_9)))
		{
			cmd_name_len = i;
			memcpy(cmd_name, cmd_buffer, cmd_name_len);
			*(cmd_name + cmd_name_len) = '\0';

			return AT_EOK;
		}
	}

	return AT_ERROR;
}

/*****************************************************************************************************
函数名称：	void at_server_parser(at_server_t server, char *ch_buf, uint16_t *ch_num)
函数功能：	AT服务器接收处理函数(主程序调用)
输入参数：	at_server_t server		AT服务器指针
--------	char *ch_buf			待处理字符
--------	uint16_t *ch_num		待处理字符标志位
返回参数：	命令结构体指针
******************************************************************************************************/
void at_server_parser(at_server_t server, char *ch_buf, uint16_t *ch_num)
{
	char cur_cmd_name[AT_CMD_NAME_LEN] = {0};
	at_cmd_t cur_cmd = NULL;
	char *cur_cmd_args = NULL;
	int i, j;

	//数据有效性分析
	if ((server == NULL) || (server->status == AT_STATUS_UNINITIALIZED) || (ch_buf == NULL) || ((*ch_num & 0X8000) == 0))
	{
		return;
	}

	if ((*ch_num & 0X03FF) > AT_SERVER_RECV_BUFF_LEN)
	{
		*ch_num = 0;
		return;
	}

	//清零
	memset(server->recv_buffer, 0x00, AT_SERVER_RECV_BUFF_LEN);
	server->cur_recv_len = 0;

	//适配低功耗，查找第一个'A'字符
	for (i = 0; i < (*ch_num & 0X03FF); i++)
	{
		if (*(ch_buf + i) == 'A' && *(ch_buf + i + 1) == 'T')
			break;
	}

	if (i >= (*ch_num & 0X03FF))
	{
		*ch_num = 0;
		return;
	}

	//数据转移
	for (j = 0; j < ((*ch_num & 0X03FF) - i); j++)
	{
		server->recv_buffer[server->cur_recv_len++] = *(ch_buf + i + j);
	}

	//原始数据清空
	*ch_num = 0;

	//添加接收结束标志
	server->recv_buffer[server->cur_recv_len++] = AT_CMD_CR;
	server->recv_buffer[server->cur_recv_len++] = AT_CMD_LF;

	at_log_printf("[AT] [CMD] %s", (char *)server->recv_buffer);

//查找结束标志
	if (!strstr(server->recv_buffer, server->end_mark))
	{
		at_log_printf("[AT] [No End Mark]");
		return;
	}

	//查找是否有有效命令名称
	if (at_cmd_get_name(server->recv_buffer, cur_cmd_name) < 0)
	{
		at_log_printf("[AT] [No Find Name]");
		at_server_print_result(AT_RESULT_CMD_ERR);
		return;
	}

	//返回命令指针
	cur_cmd = at_find_cmd(cur_cmd_name);
	if (!cur_cmd)
	{
		at_log_printf("[AT] [No Find CMD]");
		at_server_print_result(AT_RESULT_CMD_ERR);
		return;
	}

	//截取参数位有效地址，并执行
	cur_cmd_args = server->recv_buffer + strlen(cur_cmd_name);
	if (at_cmd_process(cur_cmd, cur_cmd_args) < 0)
	{
		at_log_printf("[AT] [Args Error]");
		return;
	}

}

static struct at_server server_local_calloc;
/*****************************************************************************************************
函数名称：	int at_server_init(void)
函数功能：	AT服务器初始化
输入参数：	无
返回参数：	命令结构体指针
******************************************************************************************************/
int at_server_init(void)
{
	int result = AT_EOK;

	/* initialize the AT commands table.*/
	extern const int AtCmdTab$$Base;
	extern const int AtCmdTab$$Limit;
	cmd_table = (at_cmd_t)&AtCmdTab$$Base;
	cmd_num = (at_cmd_t)&AtCmdTab$$Limit - cmd_table;

	//分配存储空间
	at_server_local = &server_local_calloc;

	//初始化参数
	memset(at_server_local, 0x00, sizeof(struct at_server));
	at_server_local->status = AT_STATUS_UNINITIALIZED;
	at_server_local->echo_mode = 1;
	memset(at_server_local->recv_buffer, 0x00, AT_SERVER_RECV_BUFF_LEN);
	at_server_local->cur_recv_len = 0;
	memcpy(at_server_local->end_mark, AT_CMD_END_MARK, sizeof(AT_CMD_END_MARK));
	at_server_local->status = AT_STATUS_INITIALIZED;

	return result;
}

/*****************************************************************************************************
函数名称：	static uint32_t at_vprintf(const char *format, va_list args)
函数功能：	AT服务器端口输出
输入参数：	const char *format		可变字符串
---------	va_list args			链表
返回参数：	输出字节数
******************************************************************************************************/
static uint32_t at_vprintf(const char *format, va_list args)
{
	char send_buf[AT_CMD_MAX_LEN];
	uint32_t len;
	uint32_t i;

	len = vsnprintf(send_buf, sizeof(send_buf), format, args);

#ifdef AT_PRINT_RAW_CMD
	at_print_raw_cmd("ATsend", send_buf, len);
#endif

	for (i = 0; i < len; i++)
	{
		at_byte_send(send_buf[i]);
	}
//	uart2_sendbuf((uint8_t*)send_buf, len);
	

	return i;
}

/*****************************************************************************************************
函数名称：	static uint32_t at_vprintfln(const char *format, va_list args)
函数功能：	AT服务器端口输出(带换行符)
输入参数：	const char *format		可变字符串
---------	va_list args			链表
返回参数：	输出字节数
******************************************************************************************************/
static uint32_t at_vprintfln(const char *format, va_list args)
{
	uint32_t len;

	len = at_vprintf(format, args);

	at_byte_send('\r');
	at_byte_send('\n');

	return len + 2;
}

/*****************************************************************************************************
函数名称：	void at_server_printf(const char *format, ...)
函数功能：	AT服务器发送数据给AT客户端
输入参数：	const char *format      可变参数字符串
返回参数：	无
******************************************************************************************************/
void at_server_printf(const char *format, ...)
{
	va_list args;

	va_start(args, format);

	at_vprintf(format, args);

	va_end(args);
}

/*****************************************************************************************************
函数名称：	void at_server_printfln(const char *format, ...)
函数功能：	AT服务器发送数据给AT客户端(带发送换行符AT_CMD_END_MARK)
输入参数：	const char *format      可变参数字符串
返回参数：	无
******************************************************************************************************/
void at_server_printfln(const char *format, ...)
{
	va_list args;

	va_start(args, format);

	at_vprintfln(format, args);

	va_end(args);
}

/*****************************************************************************************************
函数名称：	void at_print_raw_cmd(const char *name, const char *buf, uint32_t size)
函数功能：	AT服务器将十六进制格式数据转储到控制台设备
输入参数：	const char *name	十六进制对象的名称，它将显示在日志头上
---------	const char *buf		 hex buffer
---------	uint32_t size		buffer size
返回参数：	无
******************************************************************************************************/
void at_print_raw_cmd(const char *name, const char *buf, uint32_t size)
{
#define __is_print(ch) ((unsigned int)((ch) - ' ') < 127u - ' ')
#define WIDTH_SIZE 16

	uint32_t i, j;

	for (i = 0; i < size; i += WIDTH_SIZE)
	{
		at_log_printf("[D/AT] %s: %04X-%04X: ", name, i, i + WIDTH_SIZE - 1);
		for (j = 0; j < WIDTH_SIZE; j++)
		{
			if (i + j < size)
			{
				at_log_printf("%02X ", buf[i + j]);
			}
			else
			{
				at_log_printf("   ");
			}
			if ((j + 1) % 8 == 0)
			{
				at_log_printf(" ");
			}
		}
		at_log_printf(" ");
		for (j = 0; j < WIDTH_SIZE; j++)
		{
			if (i + j < size)
			{
				at_log_printf("%c", __is_print(buf[i + j]) ? buf[i + j] : '.');
			}
		}
		at_log_printf("\n");
	}
}

/*****************************************************************************************************
函数名称：	at_server_t at_get_server(void)
函数功能：	AT服务器复位(弱函数)
输入参数：	无
返回参数：	无
******************************************************************************************************/
at_server_t at_get_server(void)
{
	return at_server_local;
}

/*****************************************************************************************************
函数名称：	AT_WEAK void at_port_reset(void)
函数功能：	AT服务器复位(弱函数)
输入参数：	无
返回参数：	无
******************************************************************************************************/
AT_WEAK void at_port_reset(void)
{
	NVIC_SystemReset();
//	at_log_printf("The reset for AT server is not implement.\r\n");
}

/*****************************************************************************************************
函数名称：	AT_WEAK void at_port_factory_reset(void)
函数功能：	AT服务器复位参数(弱函数)
输入参数：	无
返回参数：	无
******************************************************************************************************/
AT_WEAK void at_port_factory_reset(void)
{
	at_log_printf("The factory reset for AT server is not implement.\r\n");
}
