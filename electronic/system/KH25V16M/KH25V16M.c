/***文件名称：■falsh
****摘    要：■flash
******************************************************************************************************/
#include "main.h"


//初始化
void KH25V16_Init(void)
{
    MySPI_Init();
}



//写使能
void KH25V16_WriteEnable(void)
{
    MySPI_Start();
    MySPI_SwapByte(0x06);  //写功能
    MySPI_Stop();
}

//判忙
void KH25V16_WaitBusy(void)
{
    uint32_t Timeout;
    MySPI_Start();
    MySPI_SwapByte(0x05);//发送读取状态寄存器指令
    Timeout = 100000;

    while ((MySPI_SwapByte(0xFF) & 0x01) == 0x01)	  // 取出状态寄存器最低位  判忙
    {
        WDT_Clear();
        Timeout --;

        if (Timeout == 0)
        {
            break;
        }
    }

    MySPI_Stop();
}



void spi_sendbuf(uint8_t *buf, uint8_t len)
{
    for (uint8_t i = 0; i < len; i++)
    {
        SPI_SendData(SPI1, buf[i]);
    }
}

void SPI1_IRQHandler(void)
{
    if (SPI_GetStatus(SPI1, SPI_STS_RXIF))
    {
        if (Receive_Cnt < Buffer_Size)
        {
            Receive_Buffer[Receive_Cnt++] = SPI_ReceiveData(SPI1);
        }

        if (Receive_Cnt == Buffer_Size)
        {
            Receive_Cnt = 0;
        }

        SPI_ClearStatus(SPI1, SPI_STS_RXIF);
    }
}


//擦除一个扇区
//Dst_Addr:扇区地址 根据实际容量设置
//擦除一个扇区的最少时间:150ms
void flash_Erase_Sector(uint32_t Dst_Addr)
{
    Dst_Addr *= 4096;
    KH25V16_WriteEnable();                  	//SET WEL
    MySPI_Start();   //拉低片选
    MySPI_SwapByte(0x20);//发送页擦除指令
    MySPI_SwapByte((uint8_t)((Dst_Addr) >> 16)); //发送24bit地址
    MySPI_SwapByte((uint8_t)((Dst_Addr) >> 8));
    MySPI_SwapByte((uint8_t)Dst_Addr);
    MySPI_Stop();                          	//取消片选
    KH25V16_WaitBusy();//判忙
}






//SPI在一页(0~65535)内写入少于256个字节的数据
//在指定地址开始写入最大256字节的数据
//pBuffer:数据存储区
//WriteAddr:开始写入的地址(24bit)
//NumByteToWrite:要写入的字节数(最大256),该数不应该超过该页的剩余字节数!!!
void flash_Write_Page(uint8_t* pBuffer, uint32_t WriteAddr, uint16_t NumByteToWrite)
{
    uint16_t i;
    KH25V16_WriteEnable();//写使能
    MySPI_Start();   //拉低片选
    MySPI_SwapByte(KH25V16_PAGE_PROGRAM);    //发送写页命令
    MySPI_SwapByte((uint8_t)((WriteAddr) >> 16)); //先发高8位地址
    MySPI_SwapByte((uint8_t)((WriteAddr) >> 8)); //在发中8位
    MySPI_SwapByte((uint8_t)WriteAddr);//在低8位

    for (i = 0; i < NumByteToWrite; i ++)
    {
        MySPI_SwapByte(pBuffer[i]);//发送数据
    }

    MySPI_Stop();
    KH25V16_WaitBusy();//判忙
}



// ④无检验写SPI FLASH
//必须确保所写的地址范围内的数据全部为0XFF,否则在非0XFF处写入的数据将失败!
//具有自动换页功能
//在指定地址开始写入指定长度的数据,但是要确保地址不越界!
//pBuffer:数据存储区
//WriteAddr:开始写入的地址(24bit)
//NumByteToWrite:要写入的字节数(最大65535)
//CHECK OK
void flash_Write_NoCheck(uint8_t* pBuffer, uint32_t WriteAddr, uint16_t NumByteToWrite)
{
    uint16_t pageremain;
    pageremain = 256 - WriteAddr % 256; //单页剩余的字节数

    //如果要存储的字节数不足一页剩余的字节数
    if (NumByteToWrite <= pageremain)
    {
        pageremain = NumByteToWrite;
    }

    while (1)
    {
        //按页循环写入
        flash_Write_Page(pBuffer, WriteAddr, pageremain);

        if (NumByteToWrite == pageremain)
        {
            break;    //写入结束了
        }
        //如果一页写不完，则每写一页，地址自增一页，循环写入
        else   //NumByteToWrite>pageremain
        {
            pBuffer += pageremain;
            WriteAddr += pageremain;
            NumByteToWrite -= pageremain;			    //减去已经写入了的字节数

            if (NumByteToWrite > 256)
            {
                pageremain = 256;    //一次可以写入256个字节
            }
            else
            {
                pageremain = NumByteToWrite;    //不够256个字节了
            }
        }
    };
}



//.......................................................................

//读取SPI FLASH
//在指定地址开始读取指定长度的数据
//pBuffer:数据存储区
//ReadAddr:开始读取的地址(24bit)
//NumByteToRead:要读取的字节数(最大65535)
void flash_Read(uint8_t* pBuffer, uint32_t ReadAddr, uint16_t NumByteToRead)
{
    uint16_t i;
    MySPI_Start();
    MySPI_SwapByte(0x03);  //发送读取命令
    //发送24bit地址（依次发送高位、中位与低位地址）
    MySPI_SwapByte(ReadAddr >> 16);
    MySPI_SwapByte(ReadAddr >> 8);
    MySPI_SwapByte(ReadAddr);


    for (i = 0; i < NumByteToRead; i ++)
    {
        //i表示第i个字节，FF也是一个字节大小
        pBuffer[i] = MySPI_SwapByte(0xFF);   	//循环读数
    }

    MySPI_Stop();
}



//写SPI FLASH
//在指定地址开始写入指定长度的数据
//该函数带擦除操作!

//将该扇区的数据存储在该数组中，然后擦除扇区，接着将要写入的数据
//存储在数组中，最后将整个数组的数据发送到已擦除的扇区,从而达到不丢失其它数据的目的
uint8_t tep_BUFFER[4096];        //tep_BUFFER[4096]开辟一个可以存储4096字节数据的数组，主要为了在擦除某个扇区之前，_BUFFER[4096]开辟一个可以存储4096字节数据的数组，主要为了在擦除某个扇区之前

//页编程   先发指令->地址->数据
void flash_Write(uint8_t* pBuffer, uint32_t WriteAddr,
                 uint16_t NumByteToWrite) //从倒数第100个地址处开始,写入SIZE长度的数据
{
    //pBuffer:数据存储区  //WriteAddr:开始写入的地址(24bit)  NumByteToWrite:要写入的字节数(最大65535)
    uint32_t secpos;
    uint16_t secoff;
    uint16_t secremain;
    uint16_t i;
    WDT_Clear();
    //uint8_t tep_BUFFER[4096];
    uint8_t *flash_BUF = tep_BUFFER;
    //16个扇区中，每一个扇区占256字节×16页=4096字节
    secpos = WriteAddr / 4096; //在16个扇区中的第几个扇区地址  log_print(0X05,"%d",secpos);  第4095个扇区
    secoff = WriteAddr % 4096; //具体第几个扇区内的偏移     3996
    secremain = 4096 - secoff; //扇区剩余空间大小           100

    //如果CPU数组占的字节数≤某一个扇区剩余存储
    if (NumByteToWrite <= secremain)
    {
        secremain = NumByteToWrite;    // 3
    }

    //Delay_ms(5);
    //log_print(0X05,"fw:%d,%d,%d,%d",WriteAddr,secpos,secoff,secremain);

    while (1)
    {
        WDT_Clear();
        flash_Read(flash_BUF, secpos * 4096,
                   4096); //①读出第几个扇区的整个内容  //第几个扇区的位置secpos*4096

        for (i = 0; i < secremain; i++)   //校验数据
        {
            if (flash_BUF[secoff + i] != 0XFF)   // ②需要擦除
            {
                break;
            }
        }

        if (i < secremain)   //需要擦除
        {
            flash_Erase_Sector(secpos);		//擦除这个扇区

            for (i = 0; i < secremain; i++)     		//③
            {
                flash_BUF[i + secoff] = pBuffer[i];
            }

            //uart0_SendBuf(flash_BUF,2+secoff);
            flash_Write_NoCheck(flash_BUF, secpos * 4096, 4096); //写入整个扇区
        }
        //直接写入扇区剩余区间，不需要擦除
        //③当i≥secremain；即如果在某个扇区内，剩余（secremain）的字节数均为0XFF，
        //则不需要擦除，直接将剩余（secremain）的字节一页一页写入
        else
        {
            flash_Write_NoCheck(pBuffer, WriteAddr, secremain); //写入整个扇区
        }

        if (NumByteToWrite == secremain)
        {
            break;//写入结束了
        }
        else     //写入未结束
        {
            secpos++;//扇区地址增1
            secoff = 0; //偏移位置为0
            pBuffer += secremain;  				//数组中指针偏移
            WriteAddr += secremain;				//写地址偏移
            NumByteToWrite -= secremain;			//字节数递减

            if (NumByteToWrite > 4096)
            {
                secremain = 4096; //下一个扇区还是写不完
            }
            else
            {
                secremain = NumByteToWrite;		//下一个扇区可以写完了
            }
        }
    }
}


//页擦除  先发指令->地址
void KH25V16_SectorErase(uint32_t Address)
{
    KH25V16_WriteEnable();
    MySPI_Start();
    MySPI_SwapByte(0x20);//发送页擦除指令
    MySPI_SwapByte(Address >> 16);
    MySPI_SwapByte(Address >> 8);
    MySPI_SwapByte(Address);
    MySPI_Stop();
    KH25V16_WaitBusy();//判忙
}


//读数据  先发指令->地址
void KH25V16_ReadData(uint32_t Address, uint8_t *DataArray, uint32_t Count)
{
    uint32_t i;
    MySPI_Start();
    MySPI_SwapByte(0x03);   //读指令
    MySPI_SwapByte(Address >> 16);
    MySPI_SwapByte(Address >> 8);
    MySPI_SwapByte(Address);

    for (i = 0; i < Count; i ++)
    {
        DataArray[i] = MySPI_SwapByte(0xFF);
    }

    MySPI_Stop();
}

