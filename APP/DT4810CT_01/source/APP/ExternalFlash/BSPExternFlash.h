//=============================================================================
//				           浙江欣动能源科技有限公司
//                          产品研发部-软件部
//-----------------------------------------------------------------------------
/********************************************************************************
* @file    BSPSPI.c
* @author  Jackie Zeng
* @brief
******************************************************************************
* @attention
*
*
*******************************************************************************/
#ifndef _BSPEXTERNFLASH_H
#define _BSPEXTERNFLASH_H

//=============================================================================================
//包含头文件
//=============================================================================================
#include "CommonHead.h"
#include "BSPDriver.h"
#include "BSPSPI.h"

/***********************GD25Q ExternFlash Configuration Begain********************************/
#define GD25Q_FLASH_SPIx_NSS_ENABLE()		GPIO_ResetBits(sFLASH_CS_GPIO_PORT, sFLASH_CS_PIN)
#define GD25Q_FLASH_SPIx_NSS_DISABLE()	GPIO_SetBits(sFLASH_CS_GPIO_PORT, sFLASH_CS_PIN)

/************************GD25Q ExternFlash Configuration End**********************************/
//=============================================================================================
//宏参数设定
//=============================================================================================
#define GD25Q_80E

#define GD25Q80EDeviceID						    0x13
#define GD25Q80EManufactureID					  0xC813
#define GD25Q80EIdentificationID				0xC84014
#define FM25Q08BIdentificationID				0xA14014

#define GD25Q40BDeviceID						    0x12
#define GD25Q40BManufactureID					  0xC812
#define GD25Q40BIdentificationID				0xC84013

#define GD25Q80_BASE_ADDR						    0x000000U
#define GD25Q80_CHIP_BYTE_SIZE					0x100000U													// 1 M
#define GD25Q80_BLOCK_BYTE_SIZE					0x010000U													//64 K
#define GD25Q80_SECTOR_BYTE_SIZE				0x001000U													// 4 K
#define GD25Q80_PAGE_BYTE_SIZE					0x000100U													//256Byte

#define GD25Q_Dummy_Byte						    0xFF

/* GD25Q80E 指令表 */
#define GD25Q_WriteEnable						    0x06
#define GD25Q_WriteDisable					    0x04

#define GD25Q_ReadStatusReg1				    0x05
#define GD25Q_ReadStatusReg2				    0x35
#define GD25Q_WriteStatusReg				    0x01

#define GD25Q_ReadData							    0x03
#define GD25Q_FastReadData					    0x0B
#define GD25Q_FastReadDual					    0x3B
#define GD25Q_PageProgram						    0x02

#define GD25Q_SectorErase						    0x20
#define GD25Q_BlockErase						    0xD8
#define GD25Q_ChipErase							    0xC7

#define GD25Q_PowerDown						    	0xB9
#define GD25Q_ReleasePowerDown		        	    0xAB
#define GD25Q_DeviceID							    0xAB
#define GD25Q_ManufactDeviceID			            0x90
#define GD25Q_JedecDeviceID					        0x9F
/* GD25Q80E End Command */

//=============================================================================================
//定义数据类型
//=============================================================================================
typedef enum
{
    GD25Q80E_OK								= 0x00,
    GD25Q80E_ERROR						= 0x01
} GD25Q_StatusTypeDef;

extern GD25Q_StatusTypeDef GD25QStatus;

//=============================================================================================
//函数声明
//=============================================================================================
extern GD25Q_StatusTypeDef GD25Q_SPIFLASH_Get_Status(void);				      //GD25Q SPIFLASH 状态
extern u32 GD25Q_SPIFLASH_ReadDeviceID(void);													  //GD25Q SPIFLASH 读取设备ID
extern u32 GD25Q_SPIFLASH_ReadManufactureID(void);										  //GD25Q SPIFLASH 读取厂商ID
extern u32 GD25Q_SPIFLASH_ReadIdentificationID(void);									  //GD25Q SPIFLASH 读取型号ID
extern void GD25Q_SPIFLASH_WriteEnable(void);													  //GD25Q SPIFLASH 写使能
extern void GD25Q_SPIFLASH_WriteDisable(void);													//GD25Q SPIFLASH 写禁止
extern u8 GD25Q_SPIFLASH_ReadStatusRegister(u8 statusRegister);					//GD25Q SPIFLASH 读状态寄存器
extern void GD25Q_SPIFLASH_WriteStatusRegister(u8 srLow, u8 srHigh);		//GD25Q SPIFLASH 写状态寄存器

extern void GD25Q_SPIFLASH_WaitForBusy(void);													  //GD25Q SPIFLASH 等待设备空闲
extern void GD25Q_SPIFLASH_PowerDown(void);													    //GD25Q SPIFLASH 进入掉电模式
extern void GD25Q_SPIFLASH_WakeUp(void);														    //GD25Q SPIFLASH 唤醒
extern void GD25Q_SPIFLASH_EraseChip(void);													    //GD25Q SPIFLASH 擦除Chip
extern void GD25Q_SPIFLASH_EraseBlock(u32 BlockAddr);										//GD25Q SPIFLASH 擦除Block
extern void GD25Q_SPIFLASH_EraseSector(u32 SectorAddr);									//GD25Q SPIFLASH 擦除Sector

extern u8 GD25Q_SPIFLASH_ReadBuffer(u8* pBuffer, u32 ReadAddr, u16 NumByteToRead);				//GD25Q SPIFLASH 读取SPI FLASH数据
extern void GD25Q_SPIFLASH_WritePage(u8* pBuffer, u32 WriteAddr, u16 NumByteToWrite);				//GD25Q SPIFLASH 写入SPI FLASH数据Page
extern u8 GD25Q_SPIFLASH_WriteBuffer(u8* pBuffer, u32 WriteAddr, u16 NumByteToWrite);			//GD25Q SPIFLASH 写入SPI FLASH数据
extern unsigned char GD25Q_SPIFLASH_GetByte(u32 ReadAddr);							//GD25Q SPIFLASH 读取1个Byte
extern unsigned short GD25Q_SPIFLASH_GetHalfWord(u32 ReadAddr);					//GD25Q SPIFLASH 读取2个Byte
extern unsigned int GD25Q_SPIFLASH_GetWord(u32 ReadAddr);								//GD25Q SPIFLASH 读取4个Byte
extern void GD25Q_SPIFLASH_SetByte(u32 WriteAddr, unsigned char val);		      //GD25Q SPIFLASH 写入1个Byte
extern void GD25Q_SPIFLASH_SetHalfWord(u32 WriteAddr, unsigned short val);		//GD25Q SPIFLASH 写入2个Byte
extern void GD25Q_SPIFLASH_SetWord(u32 WriteAddr, unsigned int val);			    //GD25Q SPIFLASH 写入4个Byte
extern unsigned int GD25Q_SPIFLASH_GetNumofByte(u32 ReadAddr, u16 AllNum, u8 ByteVal);			//GD25Q SPIFLASH 读取指定地址中指定字节中有该值的个数
extern void ReadJournalInitInfo(void);
/**
 * @brief  Initializes the peripherals used by the SPI FLASH driver.
 */
extern void GD25Q_Init(void);

#endif

