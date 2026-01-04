/**
 ****************************************************************************************************
 * @file        beep.h
 * @author      正点原子团队(ALIENTEK)
 * @version     V1.0
 * @date        2020-04-20
 * @brief       蜂鸣器 驱动代码
 * @license     Copyright (c) 2020-2032, 广州市星翼电子科技有限公司
 ****************************************************************************************************
 * @attention
 *
 * 实验平台:正点原子 STM32F103开发板
 * 在线视频:www.yuanzige.com
 * 技术论坛:www.openedv.com
 * 公司网址:www.alientek.com
 * 购买地址:openedv.taobao.com
 *
 * 修改说明
 * V1.0 20200420
 * 第一次发布
 *
 ****************************************************************************************************
 */

#ifndef __BEEP_H
#define __BEEP_H
#include "v_stdio.h"


/******************************************************************************************/
/* 引脚 定义 */

#define BEEP_GPIO_PORT                  		GPIOF
#define BEEP_GPIO_PIN                   		GPIO_Pin_0
#define IIC_BEEP_GPIO_DATINITTYPE				GPIO_F
#define IIC_BEEP_Pin_NUM						0

//#define BEEP_GPIO_CLK_ENABLE()          do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)   /* PB口时钟使能 */

/******************************************************************************************/

/* 蜂鸣器控制 */
#define BEEP(x)         do{ x ? \
														GPIO_WriteBit(IIC_BEEP_GPIO_DATINITTYPE, IIC_BEEP_Pin_NUM, 1) : \
                            GPIO_WriteBit(IIC_BEEP_GPIO_DATINITTYPE, IIC_BEEP_Pin_NUM, 0); \
                        }while(0)

/* BEEP状态翻转 */
//#define BEEP_TOGGLE()   do{ HAL_GPIO_TogglePin(BEEP_GPIO_PORT, BEEP_GPIO_PIN); }while(0)     /* BEEP = !BEEP */

void beep_init(void);   /* 初始化蜂鸣器 */
												
void Buzzer_Beep_handler(void);
void beep_handle_low_credit(void);
void beep_event_start(uint32_t continue_ms);
												
#endif

















