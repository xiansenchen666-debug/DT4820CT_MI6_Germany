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

//=============================================================================================
//包含头文件
//=============================================================================================
#include "CommonHead.h"
#include "BSPDriver.h"
#include "BSPExternFlash.h"
#include "BSPSPI.h"
//#include "Journal_Record.h"

//#define TKDEBUG 1
//=============================================================================================
//定义变量
//=============================================================================================
GD25Q_StatusTypeDef GD25QStatus = GD25Q80E_OK;

//=============================================================================================
//声明静态函数
//=============================================================================================

//=============================================================================================
//定义接口函数
//=============================================================================================
/**
 * @brief  Initializes the peripherals used by the SPI FLASH driver.
 */
void GD25Q_Init(void)
{
    u32 ReadIdentificationID;
    GD25QStatus = GD25Q80E_OK;
    GD25Q_SPIFLASH_WakeUp();
    ReadIdentificationID = GD25Q_SPIFLASH_ReadIdentificationID();
    if((ReadIdentificationID != GD25Q80EIdentificationID) && (ReadIdentificationID != GD25Q40BIdentificationID)
            && (ReadIdentificationID != FM25Q08BIdentificationID))
    {
        GD25QStatus = GD25Q80E_ERROR;
    } 
}
/**********************************************************************************************************
 @Function			void GD25Q_SPIFLASH_WakeUp(void)
 @Description		GD25Q_SPIFLASH_WakeUp			: GD25Q SPIFLASH 唤醒
 @Input				  void
 @Return				void
**********************************************************************************************************/
void GD25Q_SPIFLASH_WakeUp(void)
{
#ifdef GD25Q_80E
    if (GD25Q80E_OK != GD25Q_SPIFLASH_Get_Status())
    {
        return;
    }

    /* Select the FLASH: Chip Select low */
    GD25Q_FLASH_SPIx_NSS_ENABLE();

    /* Send "Release Power Down" instruction */
    SPIx_SendByte(GD25Q_ReleasePowerDown);

    /* Deselect the FLASH: Chip Select high */
    GD25Q_FLASH_SPIx_NSS_DISABLE();

    /* Wait for TRES1 */
    Delay(50);
#endif
}

/**********************************************************************************************************
 @Function			GD25Q_StatusTypeDef GD25Q_SPIFLASH_Get_Status(void)
 @Description		GD25Q_SPIFLASH_Get_Status	: GD25Q SPIFLASH 状态
 @Input				  void
 @Return				GD25Q_StatusTypeDef
**********************************************************************************************************/
GD25Q_StatusTypeDef GD25Q_SPIFLASH_Get_Status(void)
{
#ifdef	GD25Q_80E
    return GD25QStatus;
#else
    return GD25Q80E_ERROR;
#endif
}

/**********************************************************************************************************
 @Function			u32 GD25Q_SPIFLASH_ReadIdentificationID(void)
 @Description		GD25Q_SPIFLASH_ReadIdentificationID	: GD25Q SPIFLASH 读取型号ID
 @Input				  void
 @Return				型号ID
**********************************************************************************************************/
u32 GD25Q_SPIFLASH_ReadIdentificationID(void)
{
    u32 identificationID = 0, Temp0 = 0, Temp1 = 0, Temp2 = 0;

    /* 选择SPI FLASH, NSS使能 */
    GD25Q_FLASH_SPIx_NSS_ENABLE();

    SPIx_SendByte(GD25Q_JedecDeviceID);
    Temp0 = SPIx_SendByte(GD25Q_Dummy_Byte);
    Temp1 = SPIx_SendByte(GD25Q_Dummy_Byte);
    Temp2 = SPIx_SendByte(GD25Q_Dummy_Byte);

    /* 禁用SPI FLASH, NSS失能 */
    GD25Q_FLASH_SPIx_NSS_DISABLE();

    identificationID = (Temp0 << 16) | (Temp1 << 8) | Temp2;

    return identificationID;
}

/**********************************************************************************************************
 @Function			u32 GD25Q_SPIFLASH_ReadDeviceID(void)
 @Description		GD25Q_SPIFLASH_ReadDeviceID			: GD25Q SPIFLASH 读取设备ID
 @Input				  void
 @Return				设备ID
**********************************************************************************************************/
u32 GD25Q_SPIFLASH_ReadDeviceID(void)
{
    u32 deviceID = 0;

    /* 选择SPI FLASH, NSS使能 */
    GD25Q_FLASH_SPIx_NSS_ENABLE();

    SPIx_SendByte(GD25Q_DeviceID);
    SPIx_SendByte(GD25Q_Dummy_Byte);
    SPIx_SendByte(GD25Q_Dummy_Byte);
    SPIx_SendByte(GD25Q_Dummy_Byte);

    deviceID = SPIx_SendByte(GD25Q_Dummy_Byte);

    /* 禁用SPI FLASH, NSS失能 */
    GD25Q_FLASH_SPIx_NSS_DISABLE();

    return deviceID;
}

/**********************************************************************************************************
 @Function			u32 GD25Q_SPIFLASH_ReadManufactureID(void)
 @Description		GD25Q_SPIFLASH_ReadManufactureID		: GD25Q SPIFLASH 读取厂商ID
 @Input				  void
 @Return				厂商ID
**********************************************************************************************************/
u32 GD25Q_SPIFLASH_ReadManufactureID(void)
{
    u32 manufactureID = 0;

    /* 选择SPI FLASH, NSS使能 */
    GD25Q_FLASH_SPIx_NSS_ENABLE();

    SPIx_SendByte(GD25Q_ManufactDeviceID);
    SPIx_SendByte(0x00);
    SPIx_SendByte(0x00);
    SPIx_SendByte(0x00);
    manufactureID |= SPIx_SendByte(GD25Q_Dummy_Byte) << 8;
    manufactureID |= SPIx_SendByte(GD25Q_Dummy_Byte);

    /* 禁用SPI FLASH, NSS失能 */
    GD25Q_FLASH_SPIx_NSS_DISABLE();

    return manufactureID;
}

/**********************************************************************************************************
 @Function			void GD25Q_SPIFLASH_WriteEnable(void)
 @Description		GD25Q_SPIFLASH_WriteEnable	: GD25Q SPIFLASH 写使能
 @Input				  void
 @Return				void
 @attention			WEL置位
**********************************************************************************************************/
void GD25Q_SPIFLASH_WriteEnable(void)
{
    /* 选择SPI FLASH, NSS使能 */
    GD25Q_FLASH_SPIx_NSS_ENABLE();

    SPIx_SendByte(GD25Q_WriteEnable);

    /* 禁用SPI FLASH, NSS失能 */
    GD25Q_FLASH_SPIx_NSS_DISABLE();
}

/**********************************************************************************************************
 @Function			void GD25Q_SPIFLASH_WriteDisable(void)
 @Description		GD25Q_SPIFLASH_WriteDisable	: GD25Q SPIFLASH 写禁止
 @Input				  void
 @Return				void
 @attention			WEL清零
**********************************************************************************************************/
void GD25Q_SPIFLASH_WriteDisable(void)
{
    /* 选择SPI FLASH, NSS使能 */
    GD25Q_FLASH_SPIx_NSS_ENABLE();

    SPIx_SendByte(GD25Q_WriteDisable);

    /* 禁用SPI FLASH, NSS失能 */
    GD25Q_FLASH_SPIx_NSS_DISABLE();
}

/**********************************************************************************************************
 @Function			u8 GD25Q_SPIFLASH_ReadStatusRegister(u8 statusRegister)
 @Description		GD25Q_SPIFLASH_ReadStatusRegister	: GD25Q SPIFLASH 读状态寄存器
 @Input				  状态寄存器地址
 @Return				状态寄存器值
**********************************************************************************************************/
u8 GD25Q_SPIFLASH_ReadStatusRegister(u8 statusRegister)
{
    u8 readByte = 0;

    /* 选择SPI FLASH, NSS使能 */
    GD25Q_FLASH_SPIx_NSS_ENABLE();

    SPIx_SendByte(statusRegister);
    readByte = SPIx_SendByte(GD25Q_Dummy_Byte);

    /* 禁用SPI FLASH, NSS失能 */
    GD25Q_FLASH_SPIx_NSS_DISABLE();

    return readByte;
}

/**********************************************************************************************************
 @Function			void GD25Q_SPIFLASH_WriteStatusRegister(u8 srLow, u8 srHigh)
 @Description		GD25Q_SPIFLASH_WriteStatusRegister	: GD25Q SPIFLASH 写状态寄存器
 @Input				  srLow						: 状态寄存器低字节
					      srHigh						: 状态寄存器高字节
 @Return				void
**********************************************************************************************************/
void GD25Q_SPIFLASH_WriteStatusRegister(u8 srLow, u8 srHigh)
{
    /* 选择SPI FLASH, NSS使能 */
    GD25Q_FLASH_SPIx_NSS_ENABLE();

    SPIx_SendByte(GD25Q_WriteStatusReg);
    SPIx_SendByte(srLow);
    SPIx_SendByte(srHigh);

    /* 禁用SPI FLASH, NSS失能 */
    GD25Q_FLASH_SPIx_NSS_DISABLE();
}

/**********************************************************************************************************
 @Function			void GD25Q_SPIFLASH_WaitForBusy(void)
 @Description		GD25Q_SPIFLASH_WaitForBusy		: GD25Q SPIFLASH 等待设备空闲
 @Input				  void
 @Return				void
**********************************************************************************************************/
void GD25Q_SPIFLASH_WaitForBusy(void)
{
    u8 flashStatus = 0;

    /* 选择SPI FLASH, NSS使能 */
    GD25Q_FLASH_SPIx_NSS_ENABLE();

    /* Send "Read Status Register" instruction */
    SPIx_SendByte(GD25Q_ReadStatusReg1);

    /* Loop as long as the memory is busy with a write cycle */
    do
    {
        flashStatus = SPIx_SendByte(GD25Q_Dummy_Byte);
    }
    while ((flashStatus & 0x01) == 0x01);

    /* 禁用SPI FLASH, NSS失能 */
    GD25Q_FLASH_SPIx_NSS_DISABLE();
}

/**********************************************************************************************************
 @Function			void GD25Q_SPIFLASH_PowerDown(void)
 @Description		GD25Q_SPIFLASH_PowerDown			: GD25Q SPIFLASH 进入掉电模式
 @Input				  void
 @Return				void
**********************************************************************************************************/
void GD25Q_SPIFLASH_PowerDown(void)
{
#ifdef GD25Q_80E
    if (GD25Q80E_OK != GD25Q_SPIFLASH_Get_Status())
    {
        return;
    }

    /* Select the FLASH: Chip Select low */
    GD25Q_FLASH_SPIx_NSS_ENABLE();

    /* Send "Power Down" instruction */
    SPIx_SendByte(GD25Q_PowerDown);

    /* Deselect the FLASH: Chip Select high */
    GD25Q_FLASH_SPIx_NSS_DISABLE();

    /* Wait for TDP */
    Delay(30);
#endif
}

/**********************************************************************************************************
 @Function			void GD25Q_SPIFLASH_EraseChip(void)
 @Description		GD25Q_SPIFLASH_EraseChip			: GD25Q SPIFLASH 擦除Chip
 @Input				  void
 @Return				void
 @attention			800MS
**********************************************************************************************************/
void GD25Q_SPIFLASH_EraseChip(void)
{
#ifdef GD25Q_80E
    if (GD25Q80E_OK != GD25Q_SPIFLASH_Get_Status())
    {
        return;
    }

    /* 发送FLASH写使能命令 */
    GD25Q_SPIFLASH_WriteEnable();

    /* 等待FLASH空闲 */
    GD25Q_SPIFLASH_WaitForBusy();

    /* Select the FLASH: Chip Select low */
    GD25Q_FLASH_SPIx_NSS_ENABLE();

    /* 发送片擦除命令 */
    SPIx_SendByte(GD25Q_ChipErase);

    /* Deselect the FLASH: Chip Select high */
    GD25Q_FLASH_SPIx_NSS_DISABLE();

    /* 等待擦除完毕 */
    GD25Q_SPIFLASH_WaitForBusy();
#endif
}

/**********************************************************************************************************
 @Function			void GD25Q_SPIFLASH_EraseBlock(u32 BlockAddr)
 @Description		GD25Q_SPIFLASH_EraseBlock		: GD25Q SPIFLASH 擦除Block
 @Input				  BlockAddr						: 块地址(0x10000倍数)
 @Return				void
 @attention			GD25Q80CSIG SPI FLASH 擦除块大小为64KB(65536Byte),即一个块区大小,在写入数据之前要求先擦除空间
					      50MS
**********************************************************************************************************/
void GD25Q_SPIFLASH_EraseBlock(u32 BlockAddr)
{
#ifdef GD25Q_80E
    if (GD25Q80E_OK != GD25Q_SPIFLASH_Get_Status())
    {
        return;
    }

    /* 发送FLASH写使能命令 */
    GD25Q_SPIFLASH_WriteEnable();

    /* 等待FLASH空闲 */
    GD25Q_SPIFLASH_WaitForBusy();

    /* Select the FLASH: Chip Select low */
    GD25Q_FLASH_SPIx_NSS_ENABLE();

    /* 发送块区擦除命令 */
    SPIx_SendByte(GD25Q_BlockErase);

    /* 发送块区擦除地址高位 */
    SPIx_SendByte((BlockAddr & 0xFF0000) >> 16);

    /* 发送块区擦除地址中位 */
    SPIx_SendByte((BlockAddr & 0xFF00) >> 8);

    /* 发送块区擦除地址低位 */
    SPIx_SendByte(BlockAddr & 0xFF);

    /* Deselect the FLASH: Chip Select high */
    GD25Q_FLASH_SPIx_NSS_DISABLE();

    /* 等待擦除完毕 */
    GD25Q_SPIFLASH_WaitForBusy();
#endif
}

/**********************************************************************************************************
 @Function			void GD25Q_SPIFLASH_EraseSector(u32 SectorAddr)
 @Description		GD25Q_SPIFLASH_EraseSector		: GD25Q SPIFLASH 擦除Sector
 @Input				  SectorAddr					: 扇区地址(0x1000倍数)
 @Return				void
 @attention			GD25Q80CSIG SPI FLASH 最小擦除块大小为4KB(4096Byte),即一个扇区大小,在写入数据之前要求先擦除空间
					      20MS
**********************************************************************************************************/
void GD25Q_SPIFLASH_EraseSector(u32 SectorAddr)
{
#ifdef GD25Q_80E
    if (GD25Q80E_OK != GD25Q_SPIFLASH_Get_Status())
    {
        return;
    }

    /* 发送FLASH写使能命令 */
    GD25Q_SPIFLASH_WriteEnable();

    /* 等待FLASH空闲 */
    GD25Q_SPIFLASH_WaitForBusy();

    /* Select the FLASH: Chip Select low */
    GD25Q_FLASH_SPIx_NSS_ENABLE();

    /* 发送扇区擦除命令 */
    SPIx_SendByte(GD25Q_SectorErase);

    /* 发送扇区擦除地址高位 */
    SPIx_SendByte((SectorAddr & 0xFF0000) >> 16);

    /* 发送扇区擦除地址中位 */
    SPIx_SendByte((SectorAddr & 0xFF00) >> 8);

    /* 发送扇区擦除地址低位 */
    SPIx_SendByte(SectorAddr & 0xFF);

    /* Deselect the FLASH: Chip Select high */
    GD25Q_FLASH_SPIx_NSS_DISABLE();

    /* 等待擦除完毕 */
    GD25Q_SPIFLASH_WaitForBusy();
#endif
}

/**********************************************************************************************************
 @Function			u8 GD25Q_SPIFLASH_ReadBuffer(u8* pBuffer, u32 ReadAddr, u16 NumByteToRead)
 @Description		GD25Q_SPIFLASH_ReadBuffer		: GD25Q SPIFLASH 读取SPI FLASH数据
 @Input				  pBuffer						: 数据存储区
					      ReadAddr						: 数据读取地址
					      NumByteToRead					: 读取数据长度
 @Return				void
**********************************************************************************************************/
u8 GD25Q_SPIFLASH_ReadBuffer(u8* pBuffer, u32 ReadAddr, u16 NumByteToRead)
{
    int tNumByteToRead = 0;
    tNumByteToRead = NumByteToRead;
#ifdef GD25Q_80E
    if (GD25Q80E_OK != GD25Q_SPIFLASH_Get_Status())
    {
        return 0;
    }

    /* Select the FLASH: Chip Select low */
    GD25Q_FLASH_SPIx_NSS_ENABLE();

    /* 发送读指令 */
    SPIx_SendByte(GD25Q_ReadData);

    /* 发送读地址高位 */
    SPIx_SendByte((ReadAddr & 0xFF0000) >> 16);

    /* 发送读地址中位 */
    SPIx_SendByte((ReadAddr & 0xFF00) >> 8);

    /* 发送读地址低位 */
    SPIx_SendByte(ReadAddr & 0xFF);

    /* 读取数据 */
    while (tNumByteToRead--)
    {
        *pBuffer = SPIx_SendByte(GD25Q_Dummy_Byte);
        pBuffer++;
    }

    /* Deselect the FLASH: Chip Select high */
    GD25Q_FLASH_SPIx_NSS_DISABLE();
    return 1;
#endif
}

/**********************************************************************************************************
 @Function			void GD25Q_SPIFLASH_WritePage(u8* pBuffer, u32 WriteAddr, u16 NumByteToWrite)
 @Description		GD25Q_SPIFLASH_WritePage			: GD25Q SPIFLASH 写入SPI FLASH数据Page
 @Input				  pBuffer						: 数据存储区
					      WriteAddr						: 数据写入地址
					      NumByteToWrite					: 写入数据长度
 @Return				void
 @attention			写入字节数不得超过该页写入剩余字节数
**********************************************************************************************************/
void GD25Q_SPIFLASH_WritePage(u8* pBuffer, u32 WriteAddr, u16 NumByteToWrite)
{
    int tNumByteToWrite = 0;
    tNumByteToWrite = NumByteToWrite;
#ifdef GD25Q_80E
    if (GD25Q80E_OK != GD25Q_SPIFLASH_Get_Status())
    {
        return;
    }

    /* 发送FLASH写使能命令 */
    GD25Q_SPIFLASH_WriteEnable();

    /* 等待FLASH空闲 */
    GD25Q_SPIFLASH_WaitForBusy();

    /* Select the FLASH: Chip Select low */
    GD25Q_FLASH_SPIx_NSS_ENABLE();

    /* 发送页写命令 */
    SPIx_SendByte(GD25Q_PageProgram);

    /* 发送写地址高位 */
    SPIx_SendByte((WriteAddr & 0xFF0000) >> 16);

    /* 发送写地址中位 */
    SPIx_SendByte((WriteAddr & 0xFF00) >> 8);

    /* 发送写地址低位 */
    SPIx_SendByte(WriteAddr & 0xFF);

    /* 写入数据 */
    while (tNumByteToWrite--)
    {
        SPIx_SendByte(*pBuffer);
        pBuffer++;
    }

    /* Deselect the FLASH: Chip Select high */
    GD25Q_FLASH_SPIx_NSS_DISABLE();

    /* 等待写入完毕 */
    GD25Q_SPIFLASH_WaitForBusy();
#endif
}

/**********************************************************************************************************
 @Function			void GD25Q_SPIFLASH_WriteBuffer(u8* pBuffer, u32 WriteAddr, u16 NumByteToWrite)
 @Description		GD25Q_SPIFLASH_WriteBuffer		: GD25Q SPIFLASH 写入SPI FLASH数据
 @Input				  pBuffer						: 数据存储区
					      WriteAddr						: 数据写入地址
					      NumByteToWrite					: 写入数据长度
 @Return				void
 @attention			具有自动换页功能
**********************************************************************************************************/
u8 GD25Q_SPIFLASH_WriteBuffer(u8* pBuffer, u32 WriteAddr, u16 NumByteToWrite)
{
#ifdef GD25Q_80E
    u16 pagereMain;

    if (GD25Q80E_OK != GD25Q_SPIFLASH_Get_Status())
    {
//        return FALSE;
    }
    if(NULL == pBuffer)
    {
        return FALSE;
    }
    if( NumByteToWrite > 2048)
    {
      return FALSE;
    }
    pagereMain = GD25Q80_PAGE_BYTE_SIZE - WriteAddr % GD25Q80_PAGE_BYTE_SIZE;
    if (NumByteToWrite <= pagereMain)
    {
        pagereMain = NumByteToWrite;
    }

    while (true)
    {
        GD25Q_SPIFLASH_WritePage(pBuffer, WriteAddr, pagereMain);
        if (NumByteToWrite == pagereMain)
        {
            break;
        }
        else
        {
            pBuffer += pagereMain;
            WriteAddr += pagereMain;

            NumByteToWrite -= pagereMain;
            if (NumByteToWrite > GD25Q80_PAGE_BYTE_SIZE)
            {
                pagereMain = GD25Q80_PAGE_BYTE_SIZE;
            }
            else
            {
                pagereMain = NumByteToWrite;
            }
        }
    }
     return 1;
#endif
}

/**********************************************************************************************************
 @Function			unsigned char GD25Q_SPIFLASH_GetByte(u32 ReadAddr)
 @Description		GD25Q_SPIFLASH_GetByte						: GD25Q SPIFLASH 读取1个Byte
 @Input				  void
 @Return				val
**********************************************************************************************************/
unsigned char GD25Q_SPIFLASH_GetByte(u32 ReadAddr)
{
#ifdef GD25Q_80E
    unsigned char val = 0;

    GD25Q_SPIFLASH_ReadBuffer(&val, ReadAddr, 1);

    return val;
#endif
}

/**********************************************************************************************************
 @Function			unsigned short GD25Q_SPIFLASH_GetHalfWord(u32 ReadAddr)
 @Description		GD25Q_SPIFLASH_GetHalfWord					: GD25Q SPIFLASH 读取2个Byte
 @Input				  void
 @Return				val
**********************************************************************************************************/
unsigned short GD25Q_SPIFLASH_GetHalfWord(u32 ReadAddr)
{
#ifdef GD25Q_80E
    unsigned short val = 0;
    unsigned char tmpval[2]={0};

    GD25Q_SPIFLASH_ReadBuffer(tmpval, ReadAddr, 2);

    val |= tmpval[0];
    val |= tmpval[1] << 8;

    return val;
#endif
}

/**********************************************************************************************************
 @Function			unsigned int GD25Q_SPIFLASH_GetWord(u32 ReadAddr)
 @Description		GD25Q_SPIFLASH_GetWord						: GD25Q SPIFLASH 读取4个Byte
 @Input				  void
 @Return				val
**********************************************************************************************************/
unsigned int GD25Q_SPIFLASH_GetWord(u32 ReadAddr)
{
#ifdef GD25Q_80E
    unsigned int val = 0;
    unsigned char tmpval[4] ={0};

    GD25Q_SPIFLASH_ReadBuffer(tmpval, ReadAddr, 4);

    val |= tmpval[0];
    val |= tmpval[1] << 8;
    val |= tmpval[2] << 16;
    val |= tmpval[3] << 24;

    return val;
#endif
}

/**********************************************************************************************************
 @Function			void GD25Q_SPIFLASH_SetByte(u32 WriteAddr, unsigned char val)
 @Description		GD25Q_SPIFLASH_SetByte						: GD25Q SPIFLASH 写入1个Byte
 @Input				  val
 @Return				void
**********************************************************************************************************/
void GD25Q_SPIFLASH_SetByte(u32 WriteAddr, unsigned char val)
{
#ifdef GD25Q_80E
    GD25Q_SPIFLASH_WriteBuffer(&val, WriteAddr, 1);
#endif
}

/**********************************************************************************************************
 @Function			void GD25Q_SPIFLASH_SetHalfWord(u32 WriteAddr, unsigned short val)
 @Description		GD25Q_SPIFLASH_SetHalfWord					: GD25Q SPIFLASH 写入2个Byte
 @Input				  val
 @Return				void
**********************************************************************************************************/
void GD25Q_SPIFLASH_SetHalfWord(u32 WriteAddr, unsigned short val)
{
#ifdef GD25Q_80E
    unsigned char tmpval[2];

    tmpval[0] = val & 0xFF;
    tmpval[1] = (val >> 8) & 0xFF;

    GD25Q_SPIFLASH_WriteBuffer(tmpval, WriteAddr, 2);
#endif
}

/**********************************************************************************************************
 @Function			void GD25Q_SPIFLASH_SetWord(u32 WriteAddr, unsigned int val)
 @Description		GD25Q_SPIFLASH_SetWord						: GD25Q SPIFLASH 写入4个Byte
 @Input				  val
 @Return				void
**********************************************************************************************************/
void GD25Q_SPIFLASH_SetWord(u32 WriteAddr, unsigned int val)
{
#ifdef GD25Q_80E
    unsigned char tmpval[4];

    tmpval[0] = val & 0xFF;
    tmpval[1] = (val >> 8) & 0xFF;
    tmpval[2] = (val >> 16) & 0xFF;
    tmpval[3] = (val >> 24) & 0xFF;

    GD25Q_SPIFLASH_WriteBuffer(tmpval, WriteAddr, 4);
#endif
}

/**********************************************************************************************************
 @Function			unsigned int GD25Q_SPIFLASH_GetNumofByte(u32 ReadAddr, u16 AllNum, u8 ByteVal)
 @Description		GD25Q_SPIFLASH_GetNumofByte					: GD25Q SPIFLASH 读取指定地址中指定字节中有该值的个数
 @Input				  ReadAddr									: 读取地址
					      AllNum									: 读取字节数
					      ByteVal									: 匹配值
 @Return				val
**********************************************************************************************************/
unsigned int GD25Q_SPIFLASH_GetNumofByte(u32 ReadAddr, u16 AllNum, u8 ByteVal)
{
#ifdef GD25Q_80E
    unsigned int ReadByteval = 0;

    if (GD25Q80E_OK != GD25Q_SPIFLASH_Get_Status())
    {
        return 0;
    }

    /* Select the FLASH: Chip Select low */
    GD25Q_FLASH_SPIx_NSS_ENABLE();

    /* 发送读指令 */
    SPIx_SendByte(GD25Q_ReadData);

    /* 发送读地址高位 */
    SPIx_SendByte((ReadAddr & 0xFF0000) >> 16);

    /* 发送读地址中位 */
    SPIx_SendByte((ReadAddr & 0xFF00) >> 8);

    /* 发送读地址低位 */
    SPIx_SendByte(ReadAddr & 0xFF);

    /* 读取数据 */
    while (AllNum--)
    {
        if (ByteVal == SPIx_SendByte(GD25Q_Dummy_Byte))
        {
            ReadByteval++;
        }
    }

    /* Deselect the FLASH: Chip Select high */
    GD25Q_FLASH_SPIx_NSS_DISABLE();

    return ReadByteval;
#endif
}


//==============================================================================
//函数名称:	void ReadJournalInitInfo(void)
//输入参数: void
//输出参数: void
//功能描述:	上电读取外部Flash状态
//注意事项:
//==============================================================================
void ReadJournalInitInfo(void)
{
    /* 上电后读取Flash 对应区域是否就绪，0x20000为异常履历区写就绪标志位，0x80000为日志区写就绪标志位，*/
//    static u8 ExFlashInitData[4] = {0};
//    u8 SetExFlsJornlInit[11] = {0x7e,0x6d,0x5c,0x4b,0x00,0x10,0x08,0x00,0x00,0x00,0x00}; //0x00081000  第一条日志的记录位置
//    u8 SetExFlsLogInit[11] = {0x7e,0x6d,0x5c,0x4b,0x00,0x10,0x02,0x00,0x00,0x00,0x00};   //0x00021000  第一条履历的记录位置
//		static u8 ytesthhhhh[11];
//		static u8 ytest11111[11];

#ifdef TKDEBUG
    GD25Q_SPIFLASH_EraseSector(ADDR_FAULTLOG);
    Delay(5000);
    GD25Q_SPIFLASH_EraseSector(ADDR_TIMINGJOURNAL);
    Delay(5000);
#endif

//		GD25Q_SPIFLASH_ReadBuffer(ExFlashInitData, ADDR_TIMINGJOURNAL,4);
//		Delay(500);
//		if( (ExFlashInitData[0] != 0x7e) || (ExFlashInitData[1] != 0x6d)
//			|| (ExFlashInitData[2] != 0x5c) || (ExFlashInitData[3] != 0x4b))
//		{
//				GD25Q_SPIFLASH_EraseSector(ADDR_FAULTLOG);
//				Delay(500);
//				GD25Q_SPIFLASH_WriteBuffer(SetExFlsLogInit, ADDR_FAULTLOG, 11);
//				Delay(500);
//				GD25Q_SPIFLASH_EraseSector(ADDR_TIMINGJOURNAL);
//				Delay(500);
//				GD25Q_SPIFLASH_WriteBuffer(SetExFlsJornlInit, ADDR_TIMINGJOURNAL, 11);
//				Delay(500);

//				GD25Q_SPIFLASH_ReadBuffer(ytesthhhhh, ADDR_FAULTLOG,11);
//				Delay(500);
//				GD25Q_SPIFLASH_ReadBuffer(ytest11111, ADDR_TIMINGJOURNAL,11);
//				Delay(500);
//		}

//		u8 aaaaaa[11] = {0x7e,0x6d,0x5c,0x4b,0xc0,0x5a,0x08,0x00,0x0b,0x12,0x00};
//		GD25Q_SPIFLASH_EraseSector(ADDR_TIMINGJOURNAL);
//		Delay(500);
//		GD25Q_SPIFLASH_WriteBuffer(aaaaaa, ADDR_TIMINGJOURNAL, 11);
//		Delay(500);

}

/********************************************** END OF FLEE **********************************************/

