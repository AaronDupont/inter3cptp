/*****************************************************************************************************
****公司名称：■无锡中仪智能科技有限公司
****文件名称：■main.c
****摘    要：■日志模块
******************************************************************************************************/
#include "main.h"



log_status_t log_status = {LL_ALL, 0, SendEnd};

uint8_t send_buf[LOG_MAX_LEN];
uint8_t send_buf_temp[LOG_MAX_LEN];

uint8_t send_buf2[LOG_MAX_LEN];
uint8_t send_buf_temp2[LOG_MAX_LEN];

void log_print(log_level_t level, const char *format, ...)
{

    if(level <= log_status.level)
    {
        va_list args;
        va_start(args, format);
        memset((char *)send_buf, 0, LOG_MAX_LEN);
        memset((char *)send_buf_temp, 0, LOG_MAX_LEN);
        strncpy((char *)send_buf_temp, format, strlen(format));
        vsprintf((char *)send_buf, (const char *)send_buf_temp, args);
        uart_infrared_sendBuf((uint8_t *)send_buf, strlen((char *)send_buf));
        uart_infrared_sendData('\r');
        uart_infrared_sendData('\n');
        Delay_ms(10);
        va_end(args);
    }
}

void log_mzprint(log_level_t level, const char *format, ...)
{

    if(level <= log_status.level)
    {
        va_list args;
        va_start(args, format);
        memset((char *)send_buf2, 0, LOG_MAX_LEN);
        memset((char *)send_buf_temp2, 0, LOG_MAX_LEN);
        strncpy((char *)send_buf_temp2, format, strlen(format));
        vsprintf((char *)send_buf2, (const char *)send_buf_temp2, args);
        uart_mz_sendBuf((uint8_t *)send_buf2, strlen((char *)send_buf2));
//        uart_mz_sendData('\r');
//        uart_mz_sendData('\n');
        Delay_ms(10);
        va_end(args);
    }
}
