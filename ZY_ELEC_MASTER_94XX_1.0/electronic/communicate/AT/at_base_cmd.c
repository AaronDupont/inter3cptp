/*****************************************************************************************************
****公司名称：■无锡中仪智能科技有限公司
****文件名称：■at_base_cmd.c
****摘    要：■AT指令代码基础指令代码
****作	  者：■杨爱祥
****联系方式：■18651577416
****更新记录：
----20200210：1、基础命令代码；
******************************************************************************************************/
#include "at.h"
#include "debug.h"
/*****************************************************************************************************
当前文件命令列表：
AT_CMD_EXPORT("AT", NULL, NULL, NULL, NULL, at_exec);
AT_CMD_EXPORT("ATZ", NULL, NULL, NULL, NULL, atz_exec);
AT_CMD_EXPORT("AT+RST", NULL, NULL, NULL, NULL, at_rst_exec);
AT_CMD_EXPORT("ATE", "<value>", NULL, NULL, ate_setup, NULL);
AT_CMD_EXPORT("AT&L", NULL, NULL, NULL, NULL, at_show_cmd_exec);
AT_CMD_EXPORT("AT+UART", "=<baudrate>,<databits>,<stopbits>,<parity>,<flow_control>", NULL, at_uart_query, at_uart_setup, NULL);
AT_CMD_EXPORT("AT+TEST", NULL, NULL, NULL, NULL, at_test_exec);
******************************************************************************************************/

AT_WEAK void at_test_perform(void);

/*****************************************************************************************************
AT 命令根据传入的参数格式不同可以实现不同的功能，对于每个 AT 命令最多包含四种功能，如下所述：
测试功能：AT+<x>=? 用于查询命令参数格式及取值范围；
查询功能：AT+<x>? 用于返回命令参数当前值；
设置功能：AT+<x>=... 用于用户自定义参数值；
执行功能：AT+<x> 用于执行相关操作。
******************************************************************************************************/

#define AT_ECHO_MODE_CLOSE 0
#define AT_ECHO_MODE_OPEN 1

/*****************************************************************************************************
函数名称：	AT_CMD_EXPORT("AT", NULL, NULL, NULL, NULL, at_exec)
函数功能：	基础指令-AT
******************************************************************************************************/
static at_result_t at_exec(void)
{
    return AT_RESULT_OK;
}
AT_CMD_EXPORT("AT", NULL, NULL, NULL, NULL, at_exec);

/*****************************************************************************************************
函数名称：	AT_CMD_EXPORT("ATZ", NULL, NULL, NULL, NULL, atz_exec)
函数功能：	基础指令-ATZ
******************************************************************************************************/
static at_result_t atz_exec(void)
{
    at_server_printfln("OK");

    at_port_factory_reset();

    return AT_RESULT_NULL;
}
AT_CMD_EXPORT("ATZ", NULL, NULL, NULL, NULL, atz_exec);

/*****************************************************************************************************
函数名称：	AT_CMD_EXPORT("AT+RST", NULL, NULL, NULL, NULL, at_rst_exec)
函数功能：	基础指令-AT+RST
******************************************************************************************************/
static at_result_t at_rst_exec(void)
{
    at_server_printfln("OK");

    at_port_reset();

    return AT_RESULT_NULL;
}
AT_CMD_EXPORT("AT+RST", NULL, NULL, NULL, NULL, at_rst_exec);

///*****************************************************************************************************
//函数名称：	AT_CMD_EXPORT("ATE", "<value>", NULL, NULL, ate_setup, NULL)
//函数功能：	基础指令-ATE
//******************************************************************************************************/
//static at_result_t ate_setup(const char *args)
//{
//    int echo_mode = atoi(args);

//    if (echo_mode == AT_ECHO_MODE_CLOSE || echo_mode == AT_ECHO_MODE_OPEN)
//    {
//        at_get_server()->echo_mode = echo_mode;
//    }
//    else
//    {
//        return AT_RESULT_FAILE;
//    }

//    return AT_RESULT_OK;
//}
//AT_CMD_EXPORT("ATE", "<value>", NULL, NULL, ate_setup, NULL);

///*****************************************************************************************************
//函数名称：	AT_CMD_EXPORT("AT&L", NULL, NULL, NULL, NULL, at_show_cmd_exec)
//函数功能：	基础指令-AT&L
//******************************************************************************************************/
//static at_result_t at_show_cmd_exec(void)
//{
//    at_server_print_all_cmd();

//    return AT_RESULT_OK;
//}
//AT_CMD_EXPORT("AT&L", NULL, NULL, NULL, NULL, at_show_cmd_exec);

/*****************************************************************************************************
函数名称：	AT_CMD_EXPORT("AT+UART", "=<baudrate>,<databits>,<stopbits>,<parity>,<flow_control>", NULL, at_uart_query, at_uart_setup, NULL)
函数功能：	基础指令-AT+UART
******************************************************************************************************/
//static at_result_t at_uart_query(void)
//{
//    at_server_printfln("AT+UART=%d,%d,%d,%d,%d", 19200, 8, 1, 0, 1);

//    return AT_RESULT_OK;
//}

//static at_result_t at_uart_setup(const char *args)
//{
//    int baudrate, databits, stopbits, parity, flow_control, argc;
//    const char *req_expr = "=%d,%d,%d,%d,%d";

//    argc = at_req_parse_args(args, req_expr, &baudrate, &databits, &stopbits, &parity, &flow_control);
//    if (argc != 5)
//    {
//        return AT_RESULT_PARSE_FAILE;
//    }

//    at_server_printfln("UART baudrate : %d", baudrate);
//    at_server_printfln("UART databits : %d", databits);
//    at_server_printfln("UART stopbits : %d", stopbits);
//    at_server_printfln("UART parity   : %d", parity);
//    at_server_printfln("UART control  : %d", flow_control);

//    return AT_RESULT_OK;
//}
//AT_CMD_EXPORT("AT+UART", "=<baudrate>,<databits>,<stopbits>,<parity>,<flow_control>", NULL, at_uart_query, at_uart_setup, NULL);
///*****************************************************************************************************
//函数名称：	AT_CMD_EXPORT("AT+TEST", NULL, NULL, NULL, NULL, at_test_exec)
//函数功能：	基础指令-AT+TEST
//******************************************************************************************************/
//static at_result_t at_test_exec(void)
//{
//    at_test_perform();
//    return AT_RESULT_OK;
//}
//AT_CMD_EXPORT("AT+TEST", NULL, NULL, NULL, NULL, at_test_exec);

///*****************************************************************************************************
//函数名称：	AT_WEAK void at_port_factory_reset(void)
//函数功能：	AT服务器测试一些函数或者功能(弱函数)
//输入参数：	无
//返回参数：	无
//******************************************************************************************************/
//AT_WEAK void at_test_perform(void)
//{
//	at_log_printf("This is ready to test some function.\r\n");
//}
