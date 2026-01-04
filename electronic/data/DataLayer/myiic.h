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
#define IIC_SCL_Port 				GPIOC
#define IIC_SCL_GPIO_DATINITTYPE 	GPIO_C
#define IIC_SCL_Pin 				GPIO_Pin_4
#define IIC_SCL_Pin_NUM 			4
#define IIC_SCL_HING 				GPIO_WriteBit(IIC_SCL_GPIO_DATINITTYPE, IIC_SCL_Pin_NUM, 1)
#define IIC_SCL_LOW 				GPIO_WriteBit(IIC_SCL_GPIO_DATINITTYPE, IIC_SCL_Pin_NUM, 0 )

//IIC的SDA输出引脚
#define IIC_SDA_Port 				GPIOC
#define IIC_SDA_GPIO_DATINITTYPE 	GPIO_C
#define IIC_SDA_Pin 				GPIO_Pin_5
#define IIC_SDA_Pin_NUM 			5
#define IIC_SDA_HING				GPIO_WriteBit(IIC_SDA_GPIO_DATINITTYPE, IIC_SDA_Pin_NUM, 1)
#define IIC_SDA_LOW 				GPIO_WriteBit(IIC_SDA_GPIO_DATINITTYPE, IIC_SDA_Pin_NUM, 0)

extern GPIO_InitType GPIO_InitStruct_IIC_SDA;
extern GPIO_InitType GPIO_InitStruct_IIC_SCL;

//IIC的SDA输入引脚
#define	IIC_SDA_READ	GPIOBToF_ReadInputDataBit(IIC_SDA_Port, IIC_SDA_Pin)

//IIC的SDA引脚IO方向设置
#define IIC_SDA_SET_IN		GPIO_InitStruct_IIC_SDA.GPIO_Pin = IIC_SDA_Pin;									\
													GPIO_InitStruct_IIC_SDA.GPIO_Mode = GPIO_MODE_INPUT;						\
													GPIOBToF_Init( IIC_SDA_Port,&GPIO_InitStruct_IIC_SDA);	\


#define IIC_SDA_SET_OUT		GPIO_InitStruct_IIC_SDA.GPIO_Pin = IIC_SDA_Pin;									\
													GPIO_InitStruct_IIC_SDA.GPIO_Mode = GPIO_MODE_OUTPUT_CMOS;			\
													GPIOBToF_Init( IIC_SDA_Port,&GPIO_InitStruct_IIC_SDA);	\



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
