/*****************************************************************************************************
****公司名称：■无锡中仪智能科技有限公司
****文件名称：■at.h
****摘    要：■AT指令服务器结构代码代码(头文件)
****作	  者：■杨爱祥
****联系方式：■18651577416
******************************************************************************************************/
#ifndef __AT_H
#define __AT_H

/*****************************************************************************
** \brief	C语言库函数头文件
*****************************************************************************/
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include <stdarg.h>
/*****************************************************************************
** \brief	其他函数头文件
*****************************************************************************/

#include "usart.h"
#include "debug.h"
// clang-format off
#define AT_SECTION(x)       __attribute__((section(x)))
#define AT_UNUSED           __attribute__((unused))
#define AT_USED             __attribute__((used))
#define AT_WEAK             __attribute__((weak))

extern float balance;
/*****************************************************************************
** \brief	C++调用C时,使用
*****************************************************************************/
// #ifdef __cplusplus
// extern "C"
// {
// #endif

/*****************************************************************************
** \brief	程序版本
*****************************************************************************/
#define AT_SERVER_DRIVER_VERSION            "1.0.0"

/*****************************************************************************
** \brief	常量定义
*****************************************************************************/
#define AT_CMD_NAME_LEN                     16      //AT指令名称的最大长度
#define AT_END_MARK_LEN                     4       //AT指令结束标志的最大长度
#define AT_CMD_END_MARK                     "\r\n"  //AT指令结束标志"\r\n"or"\r"or"\n"
#define AT_CMD_MAX_LEN                      128     //AT指令的最大长度
#define AT_SERVER_RECV_BUFF_LEN             256     //AT指令接收的最大长度
#define AT_CLIENT_NUM_MAX                   1       //客户端支持的最大数量
//#define AT_PRINT_RAW_CMD                            //开启实时显示AT命令通信数据模式，方便调试

/*****************************************************************************
** \brief	DEBUG 模式
*****************************************************************************/
#define AT_DEBUG



/*****************************************************************************
** \brief	移植函数定义
*****************************************************************************/
//串口单字节发送函数
#define at_byte_send(data)                  uart2_SendData(data)




//LOG打印函数(未加 AT_DEBUG 标志-后期完善)
#define at_log_printf1(...)                  log_print1(log_status.level,__VA_ARGS__)
#define at_log_printf(...)                   log_print2(log_status.level,__VA_ARGS__)
//AT指令处理函数
#define at_server_parse()					at_server_parser(at_get_server(), (char *)PC_USART_RX_BUF, &PC_USART_RX_STA)
#define at_server_elcparse()         		at_server_parser(at_get_server(), (char *)ELC_USART_RX_BUF, &ELC_USART_RX_STA)
/*****************************************************************************
** \brief	AT指令添加命令
** \brief	_name_	    AT 命令名称
** \brief	_args_expr_	AT 命令参数表达式；（无参数为 NULL，<> 中为必选参数，[] 中为可选参数）
** \brief	_test_	    AT 测试功能函数名；（无实现为 NULL）
** \brief	_query_	    AT 查询功能函数名；（同上）
** \brief	_setup_	    AT 设置功能函数名；（同上）
** \brief	_exec_	    AT 执行功能函数名；（同上）
*****************************************************************************/
#define AT_CMD_EXPORT(_name_, _args_expr_, _test_, _query_, _setup_, _exec_)                               \
    AT_USED static const struct at_cmd __at_cmd_##_test_##_query_##_setup_##_exec_ AT_SECTION("AtCmdTab") = \
    {                                                                                                  \
        _name_,                                                                                        \
        _args_expr_,                                                                                   \
        _test_,                                                                                        \
        _query_,                                                                                       \
        _setup_,                                                                                       \
        _exec_,                                                                                        \
    };
// clang-format on

/*****************************************************************************
** \brief	AT指令是否初始化枚举
*****************************************************************************/
enum at_status
{
    AT_STATUS_UNINITIALIZED = 0,
    AT_STATUS_INITIALIZED,
    AT_STATUS_CLI,
};
typedef enum at_status at_status_t;

/*****************************************************************************
** \brief	AT指令返回结果枚举
*****************************************************************************/
enum at_result
{
    AT_RESULT_OK = 0,			/* AT result is no error */
    AT_RESULT_FAILE = -1,		/* AT result have a generic error */
    AT_RESULT_NULL = -2,		/* AT result not need return */
    AT_RESULT_CMD_ERR = -3,		/* AT command format error or No way to execute */
    AT_RESULT_CHECK_FAILE = -4, /* AT command expression format is error */
    AT_RESULT_PARSE_FAILE = -5, /* AT command arguments parse is error */
};
typedef enum at_result at_result_t;

/*****************************************************************************
** \brief	AT指令添加命令结构体
** \brief	name	    AT 命令名称
** \brief	args_expr	AT 命令参数表达式；（无参数为 NULL，<> 中为必选参数，[] 中为可选参数）
** \brief	test	    AT 测试功能函数名；（无实现为 NULL）
** \brief	query	    AT 查询功能函数名；（同上）
** \brief	setup	    AT 设置功能函数名；（同上）
** \brief	exec	    AT 执行功能函数名；（同上）
*****************************************************************************/
struct at_cmd
{
    char name[AT_CMD_NAME_LEN];
    char *args_expr;
    at_result_t (*test)(void);				//AT+<x>=?
    at_result_t (*query)(void);				//AT+<x>?
    at_result_t (*setup)(const char *args); //AT+<x>=...
    at_result_t (*exec)(void);				//AT+<x>
};
typedef struct at_cmd *at_cmd_t;

/*****************************************************************************
** \brief	AT服务器设备结构体
*****************************************************************************/
struct at_server
{
    at_status_t status;
    uint32_t echo_mode;
    char recv_buffer[AT_SERVER_RECV_BUFF_LEN];
    uint32_t cur_recv_len;
    char end_mark[AT_END_MARK_LEN];
};
typedef struct at_server *at_server_t;

/*****************************************************************************
** \brief	函数初始化
*****************************************************************************/
int at_req_parse_args(const char *req_args, const char *req_expr, ...);
void at_server_print_result(at_result_t result);
void at_server_print_all_cmd(void);
static int at_check_args(const char *args, const char *args_format);
static int at_cmd_process(at_cmd_t cmd, const char *cmd_args);
static at_cmd_t at_find_cmd(const char *cmd);
static int at_cmd_get_name(const char *cmd_buffer, char *cmd_name);
void at_server_parser(at_server_t server, char *ch_buf, uint16_t *ch_num);
int at_server_init(void);
static uint32_t at_vprintf(const char *format, va_list args);
static uint32_t at_vprintfln(const char *format, va_list args);
void at_server_printf(const char *format, ...);
void at_server_printfln(const char *format, ...);
void at_print_raw_cmd(const char *name, const char *buf, uint32_t size);
at_server_t at_get_server(void);
void at_port_reset(void);
void at_port_factory_reset(void);

/*****************************************************************************
** \brief	C++调用C时,使用,结束标志
*****************************************************************************/
// #ifdef __cplusplus
// }
// #endif

#endif
