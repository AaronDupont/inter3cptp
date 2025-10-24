#include "main.h"

#include "main.h"
__IO uint32_t Transmit_Cnt; /* Increased by 1 when transmit a byte data */
__IO uint32_t Receive_Cnt; /* Increased by 1 when receive a byte data */

uint8_t Transmit_Buffer[Buffer_Size];
uint8_t Receive_Buffer[Buffer_Size];

//片选引脚
void MySPI_W_SS(uint8_t BitValue)
{
    GPIO_WriteBit((uint32_t *)GPIOB, GPIO_Pin_9, (BitAction)BitValue);
}

void MySPI_Init()
{
    SPI_InitType SPI_InitStruct;
    GPIO_InitType GPIO_InitStruct;

    GPIOBToF_SetBits(CSN_GPIO, CSN_Pin);  //GPIOC  0
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_OUTPUT_CMOS; //片选引脚选择通用推挽输出
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_9;
    GPIOBToF_Init(CSN_GPIO, &GPIO_InitStruct);



    SPI_DeviceInit(SPI1);
    SPI_InitStruct.ClockDivision = SPI_ClockDivision; //spi时钟分频  SPI_CLKDIV_32
    SPI_InitStruct.CSNSoft = SPI_CSNSoft;  //SPICS 管脚由 GPIO 或 H/W 控制
    SPI_InitStruct.Mode = SPI_Mode;  //主机模式
    SPI_InitStruct.SPH = 0;  //SPI 时钟相位
    SPI_InitStruct.SPO = 0;  //SPI 时钟极性
    SPI_InitStruct.SWAP = SPI_SWAP; //0  SPI MISO/MOSI 引脚互换控制寄存器 (0不交换 MISO/MOSI 1交换 MISO/MOSI)
    SPI_Init(SPI1, &SPI_InitStruct);
    /* Configure SPI receive interrupt level 4, generate RX interrupt when data no. in RXFLEV >4 */
    SPI_ReceiveFIFOLevelConfig(SPI1, SPI_RXFLEV_3);
    SPI_INTConfig(SPI1, SPI_INT_RX, ENABLE);
    CORTEX_SetPriority_ClearPending_EnableIRQ(SPI1_IRQn, 0);
    /*Enable SPI*/
    SPI_Cmd(SPI1, ENABLE);

    MySPI_W_SS(1);
}



void MySPI_Start(void)
{
    MySPI_W_SS(0);
}

void MySPI_Stop(void)
{
    MySPI_W_SS(1);
}




uint8_t MySPI_SwapByte(uint8_t ByteSend)
{
    while (SPI_GetStatus(SPI1, SPI_STS_TNF) == 0);//等待发送寄存器为空

    SPI_SendData(SPI1, ByteSend); //发送数据
    //uart0_SendBuf(&ByteSend,1);

    while (SPI_GetStatus(SPI1, SPI_STS_RNE) == 0);//等待收到一个字节标志位

    //uart0_SendBuf(&ByteSend,1);
    return SPI_ReceiveData(SPI1);//接收数据

}



















