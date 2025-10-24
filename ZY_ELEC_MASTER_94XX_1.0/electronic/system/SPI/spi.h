#ifndef __SPI_H
#define __SPI_H
#include "v_stdio.h"
#define CSN_GPIO GPIOB   //片选引脚
#define CSN_Pin  GPIO_Pin_9
#define  cs_up  GPIOBToF_SetBits(CSN_GPIO, CSN_Pin);    //片选引脚拉高
#define  cs_dn  GPIOBToF_ResetBits(CSN_GPIO, CSN_Pin);  //片选引脚拉低
#define Buffer_Size (256)
   
extern __IO uint32_t Transmit_Cnt;
extern __IO uint32_t Receive_Cnt;

extern uint8_t Transmit_Buffer[Buffer_Size];
extern uint8_t Receive_Buffer[Buffer_Size];


#define SPI_ClockDivision SPI_CLKDIV_32  //spi时钟分频
#define SPI_CSNSoft     SPI_CSNSOFT_ENABLE//SPICS 管脚由 GPIO 或 H/W 控制
#define SPI_Mode        SPI_MODE_MASTER//SPI 模式选择(0： 主机模式 1： 从机模式)
#define SPI_SPH         SPI_SPH_1//SPI 时钟相位
#define SPI_SPO         SPI_SPO_0//SPI 时钟极性
#define SPI_SWAP        SPI_SWAP_DISABLE//SPI MISO/MOSI 引脚互换控制寄存器 (0不交换 MISO/MOSI 1交换 MISO/MOSI)
   




void MySPI_Init(void);
void MySPI_Start(void);
void MySPI_Stop(void);
uint8_t MySPI_SwapByte(uint8_t ByteSend);


typedef enum
{ Bit_RESET = 0,
  Bit_SET
}BitAction;

#endif
