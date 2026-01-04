#ifndef __SPI_H
#define __SPI_H
#include "v_stdio.h"


// 硬件SPI管脚定义

typedef enum
{ 
	Bit_RESET = 0,
  Bit_SET
}BitAction;

#define CSN_GPIO 				GPIOC   //片选引脚gpio
#define CSN_GPIO_DATINITTYPE 	GPIO_C   //片选引脚gpio
#define CSN_Pin_Num 			0
#define CSN_Pin  				GPIO_Pin_0
#define  cs_up  				GPIO_WriteBit(CSN_GPIO_DATINITTYPE, CSN_Pin_Num , 1)    //片选引脚拉高
#define  cs_dn  				GPIO_WriteBit(CSN_GPIO_DATINITTYPE, CSN_Pin_Num , 0)  //片选引脚拉低
#define Buffer_Size (256)
   
extern __IO uint32_t Transmit_Cnt;
extern __IO uint32_t Receive_Cnt;

//extern uint8_t Transmit_Buffer[Buffer_Size];
extern uint8_t Receive_Buffer[Buffer_Size];


#define SPI_ClockDivision 	SPI_CLKDIV_2  //spi时钟分频
#define SPI_CSNSoft     	SPI_CSNSOFT_ENABLE//SPICS 管脚由 GPIO 或 H/W 控制
#define SPI_Mode        	SPI_MODE_MASTER//SPI 模式选择(0： 主机模式 1： 从机模式)
#define SPI_SPH         	SPI_SPH_1//SPI 时钟相位
#define SPI_SPO         	SPI_SPO_0//SPI 时钟极性
#define SPI_SWAP        	SPI_SWAP_DISABLE//SPI MISO/MOSI 引脚互换控制寄存器 (0不交换 MISO/MOSI 1交换 MISO/MOSI)
   
   
   

// 软件SPI管脚的定义
#define SPI_MOSI_PORT				GPIO_B
#define SPI_MOSI_PIN				GPIO_Pin_12
#define SPI_MOSI_PIN_NUM			12

#define SPI_MISO_PORT				GPIO_B
#define SPI_MISO_PIN				GPIO_Pin_11
#define SPI_MISO_PIN_NUM			11

#define SPI_CLK_PORT				GPIO_B
#define SPI_CLK_PIN					GPIO_Pin_10
#define SPI_CLK_PIN_NUM				10

#define SPI_CS_PORT					GPIO_B
#define SPI_CS_PIN					GPIO_Pin_9
#define SPI_CS_PIN_NUM				9

#define SPI_MOSI_WRITE(var)			GPIO_WriteBit(SPI_MOSI_PORT, SPI_MOSI_PIN_NUM, var);					
#define SPI_MISO_WRITE(var)			GPIO_WriteBit(SPI_MISO_PORT, SPI_MISO_PIN_NUM, var);	
#define SPI_CLK_WRITE(var)			GPIO_WriteBit(SPI_CLK_PORT, SPI_CLK_PIN_NUM, var);	
#define SPI_CS_WRITE(var)			GPIO_WriteBit(SPI_CS_PORT, SPI_CS_PIN_NUM, var);	

#define SPI_MISO_READ()				GPIOBToF_ReadInputDataBit(GPIOB, SPI_MISO_PIN)
#define	IS_Write_Sucess(MO, SO)  	(MO == SO ? true : false)
#define	IS_Read_Sucess(pSO)      	((uint8_t)(~(pSO[3] + pSO[2] + pSO[1])) == pSO[0] ? true : false)



// 硬件SPI
void MySPI_Init(void);
void MySPI_Start(void);
void MySPI_Stop(void);
uint8_t MySPI_SwapByte(uint8_t ByteSend);


// 软件SPI
void MySoftSPI_Init(void);
uint8_t MySoftSPI_WriteReg(uint32_t data, uint16_t add, uint8_t len);
uint8_t MySoftSPI_ReadReg(uint8_t* pdata, uint16_t add, uint8_t len);

uint8_t MySoftSPI_WriteReg_Test(uint32_t data, uint16_t add, uint8_t len);
uint8_t MySoftSPI_ReadReg_Test(uint8_t* pdata, uint16_t add, uint8_t len);


#endif
