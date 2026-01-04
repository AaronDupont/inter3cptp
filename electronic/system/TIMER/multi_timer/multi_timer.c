/*****************************************************************************************************
****公司名称：■无锡中仪智能科技有限公司
****文件名称：■multi_timer.c
****摘    要：■定时器管理模块
******************************************************************************************************/
#include "multi_timer.h"

/*****************************************************************************************************
 **** @brief   : using log
******************************************************************************************************/
#ifdef LOG_ALL_ON_USING
    #define MULTI_TIMER_DEBUG
#endif

#ifdef MULTI_TIMER_DEBUG
    #define LOG_TAG "mtim"
    #ifdef EASY_LOGGER_USING
        #include "elog.h"
    #else
        #include "pcusart.h"
    #endif
#endif

/*****************************************************************************************************
 **** @brief   : timer handle list head.
******************************************************************************************************/
static mtimer_handle_t *head_handle = NULL;

/*****************************************************************************************************
 **** @brief   : 对外操作方式
******************************************************************************************************/
mtimer_ops_t g_mtimer_info =
{
    .creat      = mtimer_init,
    .start      = mtimer_start,
    .stop       = mtimer_stop,
    .repeat_set = mtimer_repeat_set,
    .ticks      = mtimer_ticks,
    .loop       = mtimer_loop,
};

/*****************************************************************************************************
 **** @defgroup: static void mtimer_init(mtimer_handle_t *handle, mtimeout_cb_t timeout_cb, uint32_t timeout, uint32_t repeat)
 **** @brief   : Initializes the timer struct handle.
 **** @param    {mtimer_handle_t} *handle   the timer handle strcut.
 **** @param    {mtimeout_cb_t} timeout_cb  timeout callback.
 **** @param    {uint32_t} timeout          timeout time.
 **** @param    {uint32_t} repeat           repeat interval time.
 **** @return   {*}
******************************************************************************************************/
static void mtimer_init(mtimer_handle_t *handle, mtimeout_cb_t timeout_cb, uint32_t timeout, uint32_t repeat)
{
    static uint32_t id = 0;

    handle->timeout_cb = timeout_cb;
    handle->ticks      = 0;
    handle->timeout    = timeout;
    handle->repeat     = repeat;

    #ifdef MULTI_TIMER_DEBUG
    log_i("[CREAT] [ID: %u]", id++);
    #endif

    //默认打开定时器
    mtimer_start(handle);
}

/*****************************************************************************************************
 **** @defgroup: static int mtimer_start(mtimer_handle_t *handle)
 **** @brief   : Start the timer work, add the handle into work list.
 **** @param    {mtimer_handle_t} *handle   target handle strcut.
 **** @return   {int}   0: succeed. -1: already exist.
******************************************************************************************************/
static int mtimer_start(mtimer_handle_t *handle)
{
    mtimer_handle_t *target = head_handle;

    while (target)
    {
        if (target == handle)
        {
            #ifdef MULTI_TIMER_DEBUG
            log_i("[ALREADY EXIST]");
            #endif

            return -1;  //already exist.
        }

        target = target->next;
    }

    handle->next = head_handle;
    head_handle  = handle;

    #ifdef MULTI_TIMER_DEBUG
    log_i("[START]");
    #endif

    return 0;
}

/*****************************************************************************************************
 **** @defgroup: static void mtimer_stop(mtimer_handle_t *handle)
 **** @brief   : Stop the timer work, remove the handle off work list.
 **** @param    {mtimer_handle_t} *handle   target handle strcut.
 **** @return   {*}
******************************************************************************************************/
static void mtimer_stop(mtimer_handle_t *handle)
{
    mtimer_handle_t **curr;

    for (curr = &head_handle; *curr;)
    {
        mtimer_handle_t *entry = *curr;

        if (entry == handle)
        {
            *curr = entry->next;
        }
        else
            curr = &entry->next;
    }

    #ifdef MULTI_TIMER_DEBUG
    log_i("[STOP]");
    #endif
}

/*****************************************************************************************************
 **** @defgroup: static void mtimer_repeat_set(mtimer_handle_t *handle, uint32_t repeat)
 **** @brief   : Stop the timer work, remove the handle off work list.
 **** @param    {mtimer_handle_t} *handle   target handle strcut.
**** @param    {uint32_t} repeat            repeat interval time.
**** @return   {*}
******************************************************************************************************/
static void mtimer_repeat_set(mtimer_handle_t *handle, uint32_t repeat)
{
    handle->ticks  = 0;
    handle->repeat = repeat;
}

/*****************************************************************************************************
 **** @defgroup: static void mtimer_loop(void)
 **** @brief   : main loop.
 **** @param    {*}
 **** @return   {*}
******************************************************************************************************/
static void mtimer_loop(void)
{
    mtimer_handle_t *target;

    for (target = head_handle; target; target = target->next)
    {
        while (target->ticks >= target->timeout)
        {
            target->timeout_cb();

            if (target->repeat == 0)
            {
                mtimer_stop(target);
                break;
            }
            else
            {
                //防止出现误差，直接减去超时值
                target->ticks -= target->timeout;
                target->timeout = target->repeat;
            }
        }
    }
}

/*****************************************************************************************************
 **** @defgroup: static void mtimer_ticks(void)
 **** @brief   : background ticks, timer repeat invoking interval n ms.
 **** @param    {*}
 **** @return   {*}
******************************************************************************************************/
static void mtimer_ticks(void)
{
    mtimer_handle_t *target;

    for (target = head_handle; target; target = target->next)
        target->ticks += MTIMER_TICKS_SET;
}
