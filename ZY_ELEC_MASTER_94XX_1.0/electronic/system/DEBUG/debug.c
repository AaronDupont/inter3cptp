/*****************************************************************************************************
****公司名称：■无锡中仪智能科技有限公司
****文件名称：■main.c
****摘    要：■日志模块
******************************************************************************************************/
#include "main.h"

#include "debug.h"
#include "usart.h"

log_status_t log_status = {LL_ALL,0,SendEnd};


uint8_t send_buf0[LOG_MAX_LEN];
uint8_t send_buf_temp0[LOG_MAX_LEN];

uint8_t send_buf1[LOG_MAX_LEN];
uint8_t send_buf_temp1[LOG_MAX_LEN];

uint8_t send_buf2[LOG_MAX_LEN];
uint8_t send_buf_temp2[LOG_MAX_LEN];

//uint8_t send_buf5[LOG_MAX_LEN];
//uint8_t send_buf_temp5[LOG_MAX_LEN];

//void log_print(log_level_t level,const char *format, ...)
//{
//  if(level<=log_status.level)
//  {  
//    va_list args;

//    va_start(args, format);    

//    memset((char *)send_buf0,0,LOG_MAX_LEN);
//    memset((char *)send_buf_temp0,0,LOG_MAX_LEN);
//    
//    strncpy((char *)send_buf_temp0,format,strlen(format));
//    
//    vsprintf((char *)send_buf0,(const char *)send_buf_temp0, args);
//    
//    uart0_SendBuf((uint8_t *)send_buf0,strlen((char *)send_buf0));
//    
////		uart0_SendData('\r');
////    uart0_SendData('\n');
//    va_end(args); 
//  }
//}

//void log_printnl(log_level_t level,const char *format, ...)
//{
//	if(level<=log_status.level)
//	{  
//		va_list args;

//		va_start(args, format);    

//		memset((char *)send_buf1, 0, LOG_MAX_LEN);
//		memset((char *)send_buf_temp1, 0, LOG_MAX_LEN);

//		strncpy((char *)send_buf_temp1,format,strlen(format));

//		vsprintf((char *)send_buf1,(const char *)send_buf_temp1, args);

//		uart1_sendbuf((uint8_t *)send_buf1,strlen((char *)send_buf1));

//		va_end(args); 
//	}
//}
void log_print1(log_level_t level,const char *format, ...)
{
	if(level<=log_status.level)
	{  
		va_list args;

		va_start(args, format);    

		memset((char *)send_buf1, 0, LOG_MAX_LEN);
		memset((char *)send_buf_temp1, 0, LOG_MAX_LEN);

		strncpy((char *)send_buf_temp1,format,strlen(format));

		vsprintf((char *)send_buf1,(const char *)send_buf_temp1, args);

		uart1_sendbuf((uint8_t *)send_buf1,strlen((char *)send_buf1));

		uart1_SendData('\r');
		uart1_SendData('\n');
		
		va_end(args); 
	}
}


void log_print2(log_level_t level,const char *format, ...)
{
	if(level<=log_status.level)
	{  
		va_list args;

		va_start(args, format);    
 
		memset((char *)send_buf2,0,LOG_MAX_LEN);
		memset((char *)send_buf_temp2,0,LOG_MAX_LEN);

		strncpy((char *)send_buf_temp2,format,strlen(format));

		vsprintf((char *)send_buf2,(const char *)send_buf_temp2, args);

		uart2_sendbuf((uint8_t *)send_buf2, strlen((char *)send_buf2));

		uart2_SendData('\r');
		uart2_SendData('\n');
		va_end(args); 
	}
}


//void log_print5(log_level_t level,const char *format, ...)
//{
//	if(level<=log_status.level)
//	{  
//		va_list args;

//		va_start(args, format);    

//		memset((char *)send_buf5,0,LOG_MAX_LEN);
//		memset((char *)send_buf_temp5,0,LOG_MAX_LEN);

//		strncpy((char *)send_buf_temp5,format,strlen(format));

//		vsprintf((char *)send_buf5,(const char *)send_buf_temp5, args);

//		uart5_sendbuf((uint8_t *)send_buf5,strlen((char *)send_buf5));

//		uart5_SendData('\r');
//		uart5_SendData('\n');
//		va_end(args); 
//	}
//}



/*
void log_print(log_level_t level,const char *format, ...)
{
  if(level<=log_status.level)
  {  
    va_list args;

    va_start(args, format);    

    memset((char *)send_buf0,0,LOG_MAX_LEN);
    memset((char *)send_buf_temp0,0,LOG_MAX_LEN);
    
    strncpy((char *)send_buf_temp0,format,strlen(format));
    
    vsprintf((char *)send_buf0,(const char *)send_buf_temp0, args);
    
    uart1_sendbuf((uint8_t *)send_buf0,strlen((char *)send_buf0));
    
		uart1_SendData('\r');
    uart1_SendData('\n');
    va_end(args); 
  }
}

void log_printnl(log_level_t level,const char *format, ...)
{
  if(level<=log_status.level)
  {  
    va_list args;

    va_start(args, format);    

    memset((char *)send_buf0,0,LOG_MAX_LEN);
    memset((char *)send_buf_temp0,0,LOG_MAX_LEN);
    
    strncpy((char *)send_buf_temp0,format,strlen(format));
    
    vsprintf((char *)send_buf0,(const char *)send_buf_temp0, args);
    
    uart1_sendbuf((uint8_t *)send_buf0,strlen((char *)send_buf0));
    
    va_end(args); 
  }
}

*/


