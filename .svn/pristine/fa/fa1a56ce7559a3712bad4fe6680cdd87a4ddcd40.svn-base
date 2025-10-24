#ifndef __KH25V16M_H
#define __KH25V16M_H

		


#define KH25V16_PAGE_PROGRAM							0x02


//指令表

#define flash_ReadStatusReg		0x05 
#define flash_WriteStatusReg		0x01 
#define flash_ReadData			0x03 
#define flash_FastReadData		0x0B 
#define flash_FastReadDual		0x3B 
#define flash_PageProgram		0x02 
#define flash_BlockErase			0xD8 
#define flash_SectorErase		0x20 
#define flash_ChipErase			0xC7 
#define flash_PowerDown			0xB9 
#define flash_ReleasePowerDown	0xAB 
#define flash_DeviceID			0xAB 
#define flash_ManufactDeviceID	0x90 
#define flash_JedecDeviceID		0x9F 



void flash_Init(void);


void flash_Write_Enable(void);  		//写使能 
void flash_Write_Disable(void);		//写保护
void flash_Write_NoCheck(uint8_t* pBuffer,uint32_t WriteAddr,uint16_t NumByteToWrite);
void flash_Read(uint8_t* pBuffer,uint32_t ReadAddr,uint16_t NumByteToRead);   //读取flash
void flash_Write(uint8_t * pBuffer,uint32_t WriteAddr,uint16_t NumByteToWrite);//写入flash
void flash_Erase_Chip(void);    	  	//整片擦除
void flash_Erase_Sector(uint32_t Dst_Addr);	//扇区擦除
void flash_Wait_Busy(void);           	//等待空闲
//void flash_PowerDown(void);        	//进入掉电模式
void flash_WAKEUP(void);				//唤醒




void spi_init(void);
void spi_sendbuf(uint8_t *buf,uint8_t len);








void KH25V16_Init(void);
void KH25V16_ReadID(uint8_t *MID, uint16_t *DID);
void KH25V16_PageProgram(uint32_t Address, uint8_t *DataArray, uint16_t Count);
void KH25V16_SectorErase(uint32_t Address);
void KH25V16_ReadData(uint32_t Address, uint8_t *DataArray, uint32_t Count);

#endif

