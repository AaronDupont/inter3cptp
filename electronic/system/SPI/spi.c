#include "main.h"

#include "main.h"
__IO uint32_t Transmit_Cnt; /* Increased by 1 when transmit a byte data */
__IO uint32_t Receive_Cnt; /* Increased by 1 when receive a byte data */

//uint8_t Transmit_Buffer[Buffer_Size];
uint8_t Receive_Buffer[Buffer_Size];

//片选引脚
void MySPI_W_SS(uint8_t BitValue)
{
    GPIO_WriteBit( CSN_GPIO_DATINITTYPE, CSN_Pin_Num, (BitAction)BitValue);
}

void MySPI_Init()
{
    SPI_InitType SPI_InitStruct;
    GPIO_InitType GPIO_InitStruct;

    MySPI_W_SS(0);  //GPIOC  0

    GPIO_InitStruct.GPIO_Mode = GPIO_MODE_OUTPUT_CMOS; //片选引脚选择通用推挽输出
    GPIO_InitStruct.GPIO_Pin = CSN_Pin;
    GPIOBToF_Init(CSN_GPIO, &GPIO_InitStruct);


    SPI_DeviceInit(SPI2);
    SPI_InitStruct.ClockDivision = SPI_ClockDivision; //spi时钟分频  SPI_CLKDIV_32
    SPI_InitStruct.CSNSoft = SPI_CSNSoft;  //SPICS 管脚由 GPIO 或 H/W 控制
    SPI_InitStruct.Mode = SPI_Mode;  //主机模式
    SPI_InitStruct.SPH = 0;  //SPI 时钟相位
    SPI_InitStruct.SPO = 0;  //SPI 时钟极性
    SPI_InitStruct.SWAP = SPI_SWAP; //0  SPI MISO/MOSI 引脚互换控制寄存器 (0不交换 MISO/MOSI 1交换 MISO/MOSI)
    SPI_Init(SPI2, &SPI_InitStruct);
    /* Configure SPI receive interrupt level 4, generate RX interrupt when data no. in RXFLEV >4 */
    SPI_ReceiveFIFOLevelConfig(SPI2, SPI_RXFLEV_3);
    SPI_INTConfig(SPI2, SPI_INT_RX, ENABLE);
    CORTEX_SetPriority_ClearPending_EnableIRQ(SPI2_IRQn, 0);
    /*Enable SPI*/
    SPI_Cmd(SPI2, ENABLE);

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
    while (SPI_GetStatus(SPI2, SPI_STS_TNF) == 0);//等待发送寄存器为空

    SPI_SendData(SPI2, ByteSend); //发送数据
    //uart0_SendBuf(&ByteSend,1);

    while (SPI_GetStatus(SPI2, SPI_STS_RNE) == 0);//等待收到一个字节标志位

    //uart0_SendBuf(&ByteSend,1);
    return SPI_ReceiveData(SPI2);//接收数据

}





// 软件SPI
// 软件微秒延时
void Soft_Delay_us(uint16_t usUs)
{
    for(; usUs > 0; usUs--)
    {
        __NOP();__NOP();__NOP();__NOP();
    }
}

// 初始化软件SPI的IO口
void MySoftSPI_Init(void)
{    
	GPIO_InitType GPIO_InitStruct;
    GPIO_InitStruct.GPIO_Mode = GPIO_MODE_OUTPUT_CMOS;
    GPIO_InitStruct.GPIO_Pin = SPI_CS_PIN | SPI_CLK_PIN | SPI_MOSI_PIN;
    GPIOBToF_Init(GPIOB, &GPIO_InitStruct);
	
	GPIO_InitStruct.GPIO_Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.GPIO_Pin = SPI_MISO_PIN;
	GPIOBToF_Init(GPIOB, &GPIO_InitStruct);
	
	
	SPI_CS_WRITE(1);
	SPI_CLK_WRITE(1);;
	SPI_MOSI_WRITE(0);
	
}
// SPI读写操作
static uint32_t MySoftSPI_Write(uint8_t* pdata)
{
    uint8_t ucBitCnt, ucByteCnt;    // 位计数器和字节计数器
    uint32_t ulData = 0;            // 用于存储接收到的数据
    	
	SPI_CLK_WRITE(1);
    SPI_CS_WRITE(0);                   // 选中从设备（CS片选信号拉低）

    // 循环发送4个字节的数据
    for(ucByteCnt = 0; ucByteCnt < 4; ucByteCnt++)
    {
        // 循环发送每个字节的8位数据
        for(ucBitCnt = 0; ucBitCnt < 8; ucBitCnt++)
        {   
            // 左移一位，为接收新的一位数据做准备
            ulData <<= 1;
			SPI_CLK_WRITE(0);
            // 发送当前位的数据：
            // 从最高有效位(MSB)开始发送，通过位移操作获取当前要发送的位
            if(0x80 == ((pdata[3 - ucByteCnt] << ucBitCnt) & 0x80))
            {
                // 如果当前位为1，则将MOSI线置高
				SPI_MOSI_WRITE(1);
            }
            else
            {
                // 如果当前位为0，则将MOSI线置低
				SPI_MOSI_WRITE(0);
            }

            Soft_Delay_us(2);

            // 将时钟线拉低，产生下降沿
            // 读取MISO线的状态
			SPI_CLK_WRITE(1);
            if(SPI_MISO_READ())
            {
                // 如果MISO为高，则设置接收数据的最低位为1
                ulData |= 0x01;     
            }
            __enable_irq();
			Soft_Delay_us(2);
        }
    }
    // 取消选中从设备（CS片选信号拉高）
	SPI_CS_WRITE(1);
	SPI_CLK_WRITE(1);
    
    // 返回接收到的32位数据
    return (ulData);
}

/* 
    SPI写寄存器
    uint32_t data       要写入的数据
    uint16_t add        写入的寄存器地址
    uint8_t len         写入的数据长度
    返回                ture成功       false 失败
*/ 
uint8_t MySoftSPI_WriteReg(uint32_t data, uint16_t add, uint8_t len)
{
    uint8_t cmd;            // SPI命令码（用于区分操作类型：数据传输/地址传输等）
    uint8_t checksum;       // 校验和（用于验证数据传输完整性）
    uint32_t datamo;        // 待发送的32位数据帧（MO=Master Out，主机发送)
    uint32_t dataso;        // 接收的32位响应帧（SO=Slave Out，从机响应）
    uint8_t pucData[4];     // 用于存储data拆分后的4个字节（便于按字节处理）

    // 将32位数据ulData拆分为4个字节，存入pucData数组（小端/大端由系统决定，此处按内存布局拆分）
    memcpy(pucData, (uint8_t*)&data, 4);   


    // 第一阶段
    cmd = 0x08;            // 命令码0x08：表示发送数据的前半部分（前2字节）
    checksum = 0x80 + cmd;  // 初始化校验和：基础值0x80 + 命令码

    // 构建32位发送帧：
    datamo = checksum << 24;                // 校验和放在32位数据的最高8位
	datamo += pucData[0] << 8;              // pucData[0]（数据第1字节）放在次低8位
    datamo += pucData[1] << 16;             // pucData[1]（数据第2字节）放在次高8位
    checksum += (pucData[0] + pucData[1]);  // 校验和累加前2字节数据
    checksum = ~checksum;                   // 校验和取反
    datamo += checksum;                     // 将最终校验和填入32位数据的最低8位
		
    // SPI发送并接收数据帧
    dataso = MySoftSPI_Write((uint8_t*)&datamo);


    // 验证是否发送成功
    if (!IS_Write_Sucess(datamo, dataso))
    {
        // 发送帧和接收帧不一致则代表发送失败
        return (false);
    }

    // 第二阶段
    // 根据数据长度处理剩余部分
    // 若数据长度为2字节（仅需发送前2字节+地址）
    if (len == 2)
    {
        cmd = 0x0C;                         // 命令码0x0C,代表发送寄存器地址
        checksum = 0x80 + cmd;              // 初始化校验和：基础值0x80 + 命令码

        // 构建发送帧
        datamo = checksum << 24;            // 校验和放在最高8位
        datamo += add << 8;                 // 地址放在次高8位和低8位
        checksum += ((uint8_t)add + (uint8_t)(add >> 8));   //校验和累加地址高8位和低8位
        checksum = ~checksum;               
        datamo += checksum;                 // 校验和填入最低8位
		
        // 发送地址帧并接收响应，返回验证结果
        dataso = MySoftSPI_Write((uint8_t*)&datamo);
	
        return (IS_Write_Sucess(datamo, dataso));
    }
    // 若数据长度为4字节（需发送全部4字节+地址)
    else
    {
        cmd = 0x0A;
        checksum = 0x80 + cmd;

        // 构建发送帧
        datamo = checksum << 24;
		datamo += pucData[2] << 8;
        datamo += pucData[3] << 16;
        checksum +=(pucData[2] + pucData[3]);
        checksum = ~checksum;
        datamo += checksum;

        dataso = MySoftSPI_Write((uint8_t*)&datamo);

        // 验证是否发送成功
        if (!IS_Write_Sucess(datamo, dataso))
        {
            // 发送帧和接收帧不一致则代表发送失败
            return (false);
        }
    }

    // 第三阶段
    // 发送寄存器地址
    cmd = 0x0C;
    checksum = 0x80 + cmd;

    // 构建发送帧
    datamo = checksum << 24;
    datamo += add << 8;
    checksum += ((uint8_t)add + (uint8_t)(add >> 8));
    checksum = ~checksum;
    datamo += checksum;
    dataso = MySoftSPI_Write((uint8_t*)&datamo);
    return (IS_Write_Sucess(datamo, dataso));
}
/* 
    SPI读寄存器
    uint8_t* pdata      接收缓存
    uint16_t add        读取的寄存器地址
    uint8_t len         读取的数据长度
    返回                ture成功       false 失败
*/ 
uint8_t MySoftSPI_ReadReg(uint8_t* pdata, uint16_t add, uint8_t len)
{
    uint8_t cmd;            // SPI命令码（用于区分操作类型：数据传输/地址传输等）
    uint8_t checksum;       // 校验和（用于验证数据传输完整性）
    uint32_t datamo;        // 待发送的32位数据帧（MO=Master Out，主机发送)
    uint32_t dataso;        // 接收的32位响应帧（SO=Slave Out，从机响应）
    uint8_t pucdata[4];     // 用于存储data拆分后的4个字节（便于按字节处理）

    memset(pucdata, 0x00, 4);
	
    // 第一阶段
    // 发送读地址命令
    cmd = 0x10;
    checksum = 0x80 + cmd;
    // 组帧
    datamo = checksum << 24;
    datamo += add << 8;
    checksum += ((uint8_t)add + (uint8_t)(add >> 8));
    checksum = ~checksum;
    datamo += checksum;
   // 发送数据帧
    dataso = MySoftSPI_Write((uint8_t*)&datamo);
   // 把接收到的数据帧拆分位四个字节存放到临时缓存
    memcpy(pucdata, (uint8_t*)&dataso, 4);
    // 验证读取是否成功
    if (!IS_Read_Sucess(pucdata))
    {
        return (false);
    }

    // 第二阶段
    // 读取前2个字节
    cmd = 0x12;
    datamo = (0x80 + cmd) << 24;
	dataso = MySoftSPI_Write((uint8_t*)&datamo);
    // 把接收到的数据存到临时缓存
    memcpy(pucdata, &dataso, 4);
	
    // 把有效数据存到接收缓存中
    memcpy(pdata, pucdata + 1, 2);
	
    // 读取数据长度为2 返回验证结果
    if (len == 2)
    {
        return (IS_Read_Sucess(pucdata));
    }
    // 读取数据长度为4 先验证结果,再继续第三阶段
    else
    {
        // 验证读取是否成功
        if (!IS_Read_Sucess(pucdata))
        {
            return (false);
        }
    }
    
    // 第三阶段
    // 读取后2个字节数据
    cmd = 0x14;
    checksum = 0x80 + cmd;
    // 组帧
    datamo = checksum << 24;
    checksum = ~checksum;
    datamo += checksum;
    dataso = MySoftSPI_Write((uint8_t*)&datamo);

    // 把接收到的数据存到临时缓存
    memcpy(pucdata, &dataso, 4);
    // 把有效数据存到接收缓存中
    memcpy(pdata + 2, pucdata + 1, 2);
	
    // 验证读取是否成功
    if (!IS_Read_Sucess(pucdata))
    {
        return (false);
    }	
    // 所有阶段读取成功返回ture
    return (true);

}



