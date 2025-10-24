#ifndef __DEBUG_H__
#define __DEBUG_H__


#include "main.h"

#define  LOG_MAX_LEN  255

typedef enum __log_level_t { 
    LL_NONE = 0,  // = 0x00, 
    LL_ERR  =1,  // = 0x01, 
    LL_WARN = 2,  // = 0x02, 
    LL_DEBUG = 3, // = 0x04, 
    LL_VDEBUG = 4,// = 0x08, 
    LL_ALL= 5,//    = 0x0F 
} log_level_t;



typedef enum { 
    SendEnd =0 ,
    Sending , 
    SendErr ,
} send_ststus_t;

typedef struct{
  log_level_t level;
  uint8_t buf[256];
  send_ststus_t send_status;
}log_status_t;



extern log_status_t log_status;

void log_print(log_level_t level,const char *format, ...);
void log_print1(log_level_t level,const char *format, ...);
void log_print2(log_level_t level,const char  *format, ...);
void log_print5(log_level_t level,const char  *format, ...);
void log_printnl(log_level_t level,const char *format, ...);
void debug_printf(const char *format, ...);

#endif
