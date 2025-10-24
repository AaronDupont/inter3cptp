/*****************************************************************************************************
****公司名称：■无锡淘金智能科技有限公司
****文件名称：■myiic.h
****摘    要：■自己编纂的IIC驱动程序(头文件)
****作	  者：■杨爱祥
****联系方式：■18651577416
******************************************************************************************************/
#ifndef __MYIIC_H
#define __MYIIC_H
#include "main.h"

/*****************************************************************************
** \brief 端口定义（根据自已的需要更改）
*****************************************************************************/
// clang-format off

#define iic_delay_ms	Delay_ms

//IIC的SCL输出引脚
#define IIC_SCL_Port 	GPIOB
#define IIC_SCL_Pin 	GPIO_Pin_13
#define IIC_SCL_HING 	GPIOBToF_SetBits(IIC_SCL_Port, IIC_SCL_Pin)
#define IIC_SCL_LOW 	GPIOBToF_ResetBits(IIC_SCL_Port, IIC_SCL_Pin)
//IIC的SDA输出引脚
#define IIC_SDA_Port 	GPIOB
#define IIC_SDA_Pin 	GPIO_Pin_14
#define IIC_SDA_HING	GPIOBToF_SetBits(IIC_SDA_Port, IIC_SDA_Pin)
#define IIC_SDA_LOW 	GPIOBToF_ResetBits(IIC_SDA_Port, IIC_SDA_Pin)

extern GPIO_InitType GPIO_InitStruct_IIC_SDA;
extern GPIO_InitType GPIO_InitStruct_IIC_SCL;

//IIC的SDA输入引脚
#define	IIC_SDA_READ	GPIOBToF_ReadInputDataBit(IIC_SDA_Port, IIC_SDA_Pin)

//IIC的SDA引脚IO方向设置
#define IIC_SDA_SET_IN		GPIO_InitStruct_IIC_SDA.GPIO_Pin = IIC_SDA_Pin;									\
													GPIO_InitStruct_IIC_SDA.GPIO_Mode = GPIO_Mode_INPUT;						\
													GPIO_Init( (uint32_t *)IIC_SDA_Port,&GPIO_InitStruct_IIC_SDA);	\


#define IIC_SDA_SET_OUT		GPIO_InitStruct_IIC_SDA.GPIO_Pin = IIC_SDA_Pin;									\
													GPIO_InitStruct_IIC_SDA.GPIO_Mode = GPIO_Mode_OUTPUT_CMOS;			\
													GPIO_Init( (uint32_t *)IIC_SDA_Port,&GPIO_InitStruct_IIC_SDA);	\



// clang-format on

/*****************************************************************************
** \brief 函数声明
*****************************************************************************/
void iic_gpio_init(void);			//初始化IIC的IO口
void myiic_init(void);				//初始化IIC
void iic_start(void);				//发送IIC开始信号
void iic_stop(void);				//发送IIC停止信号
uint8_t iic_wait_ack(void);			//IIC等待ACK信号
void iic_ack(void);					//IIC发送ACK信号
void iic_nack(void);				//IIC不发送ACK信号
void iic_send_byte(uint8_t txd);	//IIC发送一个字节
uint8_t iic_read_byte(uint8_t ack); //IIC读取一个字节

void iic_delay_us(uint8_t us);
//void iic_delay_ms(uint8_t ms);

#endif
