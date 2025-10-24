#ifndef _MULTI_TIMER_H_
#define _MULTI_TIMER_H_
#include "v_stdio.h"
/*****************************************************************************************************
 **** @brief   : 定义最小时间系数(其他地方设置时间，统一为 ms 为单位)
******************************************************************************************************/

#define MTIMER_TICKS_SET        10     //10=10ms

/*****************************************************************************************************
 **** @brief   : 回调函数定义
******************************************************************************************************/
typedef void (*mtimeout_cb_t)(void);

/*****************************************************************************************************
 **** @brief   : 单个定时器定义
******************************************************************************************************/
typedef struct mtimer_handle
{
    uint32_t ticks;              //计算器
    uint32_t timeout;            //超时时间
    uint32_t repeat;             //周期时间
    mtimeout_cb_t timeout_cb;    //超时回调函数
    struct mtimer_handle *next;  //链表下一级
} mtimer_handle_t;

/*****************************************************************************************************
 **** @brief   : 定时器对外输出定义
******************************************************************************************************/
typedef struct
{
    void (*creat)(mtimer_handle_t *handle, mtimeout_cb_t timeout_cb, uint32_t timeout, uint32_t repeat);
    int (*start)(mtimer_handle_t *handle);
    void (*stop)(mtimer_handle_t *handle);
    void (*repeat_set)(mtimer_handle_t *handle, uint32_t repeat);
    void (*ticks)(void);
    void (*loop)(void);
} mtimer_ops_t;

/*****************************************************************************************************
 **** @brief   : 全局变量
******************************************************************************************************/
extern mtimer_ops_t g_mtimer_info;

/*****************************************************************************************************
 **** @brief   : 函数声明
******************************************************************************************************/
static void mtimer_init(mtimer_handle_t *handle, mtimeout_cb_t timeout_cb, uint32_t timeout, uint32_t repeat);
static int mtimer_start(mtimer_handle_t *handle);
static void mtimer_stop(mtimer_handle_t *handle);
static void mtimer_repeat_set(mtimer_handle_t *handle, uint32_t repeat);
static void mtimer_ticks(void);
static void mtimer_loop(void);

#endif
