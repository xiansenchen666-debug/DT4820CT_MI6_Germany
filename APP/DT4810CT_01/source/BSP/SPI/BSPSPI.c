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
#include "main.h"
#include "BSPSPI.h"
#include "BSPDriver.h"
#include "BSPCriticalZoom.h"
#include "BSPExternFlash.h"

/** @addtogroup Utilities
 * @{
 */

/** @addtogroup
 * @{
 */

/** @addtogroup Common
 * @{
 */
pFlashData FlashTxRxData;

/** @addtogroup SPI_FLASH
 * @brief
 * @{
 */
/**
* @brief  DeInitializes the peripherals used by the SPI driver.
*/
void SPIx_DMA_DeInit(void);

/**
* @brief  Initializes the peripherals used by the SPI FLASH driver.
*/
void SPIx_DMA_Init(void);

/**
* @brief  Initializes the peripherals used by the SPI FLASH driver.
*/
u8 SPIDMA_Read(uint32_t address, uint8_t* data, uint16_t bytes);

/**
 * @brief  Initializes the peripherals used by the SPI FLASH driver.
 */
u8 SPIDMA_Write(uint32_t address, uint8_t* data, uint16_t bytes);

/**
 * @}
 */

/** @addtogroup SPI_FLASH_Private_Functions
 * @{
 */

/**
 * @brief  DeInitializes the peripherals used by the SPI driver.
 */
static void SPI_GPIO_DeInit(void)
{
//    GPIO_InitType GPIO_InitStructure;

    /*!< Disable the SPI_CHANNEL  */
    SPI_Enable(SPI_CHANNEL, DISABLE);

    /*!< DeInitializes the SPI_CHANNEL */
    SPI_I2S_DeInit(SPI_CHANNEL);

    /*!< SPI_CHANNEL Periph clock disable */
    RCC_EnableAPB2PeriphClk(sFLASH_SPI_CLK, DISABLE);

    /*!< Configure SPI_CHANNEL pins: SCK */
//    GPIO_InitStructure.Pin       = sFLASH_SPI_SCK_PIN;
//    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Input;
//    GPIO_InitPeripheral(sFLASH_SPI_SCK_GPIO_PORT, &GPIO_InitStructure);

//    /*!< Configure SPI_CHANNEL pins: MISO */
//    GPIO_InitStructure.Pin = sFLASH_SPI_MISO_PIN;
//    GPIO_InitPeripheral(sFLASH_SPI_MISO_GPIO_PORT, &GPIO_InitStructure);

//    /*!< Configure SPI_CHANNEL pins: MOSI */
//    GPIO_InitStructure.Pin = sFLASH_SPI_MOSI_PIN;
//    GPIO_InitPeripheral(sFLASH_SPI_MOSI_GPIO_PORT, &GPIO_InitStructure);

//    /*!< Configure sFLASH_CS_PIN pin: sFLASH Card CS pin */
//    GPIO_InitStructure.Pin = sFLASH_CS_PIN;
//    GPIO_InitPeripheral(sFLASH_CS_GPIO_PORT, &GPIO_InitStructure);
}

/**
 * @brief  Initializes the peripherals used by the SPI FLASH driver.
 */
static void SPI_GPIO_Init(void)
{
    GPIO_InitType GPIO_InitStructure;

    GPIO_InitStruct(&GPIO_InitStructure);

    /*!< sFLASH_SPI_CS_GPIO, sFLASH_SPI_MOSI_GPIO, sFLASH_SPI_MISO_GPIO
         and sFLASH_SPI_SCK_GPIO Periph clock enable */
    RCC_EnableAPB2PeriphClk(
        sFLASH_CS_GPIO_CLK | sFLASH_SPI_MOSI_GPIO_CLK | sFLASH_SPI_MISO_GPIO_CLK | sFLASH_SPI_SCK_GPIO_CLK, ENABLE);

    /*!< SPI_CHANNEL Periph clock enable */
    RCC_EnableAPB2PeriphClk(sFLASH_SPI_CLK|RCC_APB2_PERIPH_AFIO, ENABLE);

    /*!< Configure SPI_CHANNEL pins: SCK */
    GPIO_InitStructure.Pin        = sFLASH_SPI_SCK_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Alternate = GPIO_AF0_SPI1;
    GPIO_InitPeripheral(sFLASH_SPI_SCK_GPIO_PORT, &GPIO_InitStructure);

    /*!< Configure SPI_CHANNEL pins: MOSI */
    GPIO_InitStructure.Pin = sFLASH_SPI_MOSI_PIN;
    GPIO_InitPeripheral(sFLASH_SPI_MOSI_GPIO_PORT, &GPIO_InitStructure);

    /*!< Configure SPI_CHANNEL pins: MISO */
    GPIO_InitStructure.Pin       = sFLASH_SPI_MISO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Input;
    GPIO_InitPeripheral(sFLASH_SPI_MISO_GPIO_PORT, &GPIO_InitStructure);

    /*!< Configure sFLASH_CS_PIN pin: sFLASH Card CS pin */
    GPIO_InitStructure.Pin       = sFLASH_CS_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(sFLASH_CS_GPIO_PORT, &GPIO_InitStructure);
}

/**
 * @brief  DeInitializes the peripherals used by the SPI driver.
 */
void SPIx_DeInit(void)
{
    SPI_GPIO_DeInit();
}

/**
 * @brief  Initializes the peripherals used by the SPI driver.
 */
void SPIx_Init(void)
{
    SPI_InitType SPI_InitStructure;

    SPI_GPIO_Init();

    /*!< Deselect the FLASH: Chip Select high */
    sFLASH_CS_HIGH();

    /*!< SPI configuration */
    SPI_InitStructure.DataDirection = SPI_DIR_DOUBLELINE_FULLDUPLEX;
    SPI_InitStructure.SpiMode       = SPI_MODE_MASTER;
    SPI_InitStructure.DataLen       = SPI_DATA_SIZE_8BITS;
    SPI_InitStructure.CLKPOL        = SPI_CLKPOL_HIGH;
    SPI_InitStructure.CLKPHA        = SPI_CLKPHA_SECOND_EDGE;
    SPI_InitStructure.NSS           = SPI_NSS_SOFT;

    SPI_InitStructure.BaudRatePres = SPI_BR_PRESCALER_4;

    SPI_InitStructure.FirstBit = SPI_FB_MSB;
    SPI_InitStructure.CRCPoly  = 7;
    SPI_Init(SPI_CHANNEL, &SPI_InitStructure);

    /*!< Enable the SPI_CHANNEL  */
    SPI_Enable(SPI_CHANNEL, ENABLE);
}

/**
 * @brief  Reads a byte from the SPI Flash.
 * @note   This function must be used only if the Start_Read_Sequence function
 *         has been previously called.
 * @return Byte Read from the SPI Flash.
 */
//uint8_t sFLASH_ReadByte(void)
//{
//    return (SPIx_SendByte(sFLASH_DUMMY_BYTE));
//}

/**
 * @brief  Sends a byte through the SPI interface and return the byte received
 *         from the SPI bus.
 * @param byte byte to send.
 * @return The value of the received byte.
 */
uint8_t SPIx_SendByte(uint8_t byte)
{
    uint16_t Temp = 0;
    /*!< Loop while DAT register in not emplty */
    while (SPI_I2S_GetStatus(SPI_CHANNEL, SPI_I2S_TE_FLAG) == RESET)
    {
        Temp++;
        if(Temp>0x8000)
        {
            break;
        }
    }

    /*!< Send byte through the SPI1 peripheral */
    SPI_I2S_TransmitData(SPI_CHANNEL, byte);
    Delay(10);
    Temp = 0;
    /*!< Wait to receive a byte */
    while (SPI_I2S_GetStatus(SPI_CHANNEL, SPI_I2S_RNE_FLAG) == RESET)
    {
        Temp++;
        if(Temp>0x8000)
        {
            break;
        }
    }

    /*!< Return the byte read from the SPI bus */
    return SPI_I2S_ReceiveData(SPI_CHANNEL);
}

/**
 * @brief  Sends a Half Word through the SPI interface and return the Half Word
 *         received from the SPI bus.
 * @param HalfWord Half Word to send.
 * @return The value of the received Half Word.
 */
uint16_t sFLASH_SendHalfWord(uint16_t HalfWord)
{
    /*!< Loop while DAT register in not emplty */
    while (SPI_I2S_GetStatus(SPI_CHANNEL, SPI_I2S_TE_FLAG) == RESET)
        ;

    /*!< Send Half Word through the sFLASH peripheral */
    SPI_I2S_TransmitData(SPI_CHANNEL, HalfWord);

    /*!< Wait to receive a Half Word */
    while (SPI_I2S_GetStatus(SPI_CHANNEL, SPI_I2S_RNE_FLAG) == RESET)
        ;

    /*!< Return the Half Word read from the SPI bus */
    return SPI_I2S_ReceiveData(SPI_CHANNEL);
}

//%d —— 以带符号的十进制形式输出整数
//%o —— 以无符号的八进制形式输出整数
//%x —— 以无符号的十六进制形式输出整数
//%u —— 以无符号的十进制形式输出整数
//%c —— 以字符形式输出单个字符
//%s —— 输出字符串
//%f —— 以小数点形式输出单、双精度实数
//%e —— 以标准指数形式输出单、双精度实数
//%g —— 选用输出宽度较小的格式输出实数
static void SPIx_FlashGPIOInit(void)
{
    GPIO_InitType GPIO_InitStructure;

    GPIO_InitStruct(&GPIO_InitStructure);

    /*!< sFLASH_SPI_CS_GPIO, sFLASH_SPI_MOSI_GPIO, sFLASH_SPI_MISO_GPIO
         and sFLASH_SPI_SCK_GPIO Periph clock enable */
    RCC_EnableAPB2PeriphClk(
        sFLASH_CS_GPIO_CLK | sFLASH_SPI_MOSI_GPIO_CLK | sFLASH_SPI_MISO_GPIO_CLK | sFLASH_SPI_SCK_GPIO_CLK, ENABLE);

    /*!< SPI_CHANNEL Periph clock enable */
    RCC_EnableAPB2PeriphClk(sFLASH_SPI_CLK|RCC_APB2_PERIPH_AFIO, ENABLE);

    /*!< Configure SPI_CHANNEL pins: SCK */
    GPIO_InitStructure.Pin        = sFLASH_SPI_SCK_PIN;
    GPIO_InitStructure.GPIO_Slew_Rate = GPIO_Slew_Rate_High;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Alternate = GPIO_AF0_SPI1;
    GPIO_InitPeripheral(sFLASH_SPI_SCK_GPIO_PORT, &GPIO_InitStructure);

    /*!< Configure SPI_CHANNEL pins: MOSI */
    GPIO_InitStructure.Pin = sFLASH_SPI_MOSI_PIN;
    GPIO_InitStructure.GPIO_Slew_Rate = GPIO_Slew_Rate_High;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF_PP;
    GPIO_InitPeripheral(sFLASH_SPI_MOSI_GPIO_PORT, &GPIO_InitStructure);

    /*!< Configure SPI_CHANNEL pins: MISO */
    GPIO_InitStructure.Pin       = sFLASH_SPI_MISO_PIN;
    GPIO_InitStructure.GPIO_Slew_Rate = GPIO_Slew_Rate_High;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Input;
    GPIO_InitPeripheral(sFLASH_SPI_MISO_GPIO_PORT, &GPIO_InitStructure);

    /*!< Configure sFLASH_CS_PIN pin: sFLASH Card CS pin */
    GPIO_InitStructure.Pin       = sFLASH_CS_PIN;
    GPIO_InitStructure.GPIO_Slew_Rate = GPIO_Slew_Rate_High;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(sFLASH_CS_GPIO_PORT, &GPIO_InitStructure);
}

/**
 * @brief  DeInitializes the peripherals used by the SPI driver.
 */
void SPIx_DMA_DeInit(void)
{
    RCC_EnableAHBPeriphClk(RCC_AHB_PERIPH_DMA, ENABLE);
    SPI_GPIO_DeInit();
//    DMA_DeInit(sFLASH_SPI_Rx_DMA_Channel);
//    DMA_DeInit(sFLASH_SPI_Tx_DMA_Channel);
}

/**
 * @brief  Initializes the peripherals used by the SPI FLASH driver.
 */
static void SPIx_FLASH_Init (void)
{
    SPI_InitType SPI_InitStructure;

    SPIx_FlashGPIOInit();

    /*!< Deselect the FLASH: Chip Select high */
    sFLASH_CS_HIGH();

    /*!< SPI configuration */
    SPI_InitStructure.DataDirection = SPI_DIR_DOUBLELINE_FULLDUPLEX;      //双向数据模式使能 0= 选择双线双向 1=单线双向
    SPI_InitStructure.SpiMode       = SPI_MODE_MASTER;                    // 主模式
    SPI_InitStructure.DataLen       = SPI_DATA_SIZE_8BITS;                //使用数据8位数据格式
    SPI_InitStructure.CLKPOL        = SPI_CLKPOL_HIGH;                    // 空闲SCLK保持低
    SPI_InitStructure.CLKPHA        = SPI_CLKPHA_SECOND_EDGE;             // 数据采样从第2个时钟边沿开始
    SPI_InitStructure.NSS           =  SPI_NSS_SOFT;                      //软件从设备管理

    SPI_InitStructure.BaudRatePres = SPI_BR_PRESCALER_4;                  //FPCLK/4

    SPI_InitStructure.FirstBit = SPI_FB_MSB;                              //先发送MSB
    SPI_InitStructure.CRCPoly  = 7;                                       // CRC 多项式寄存器 该寄存器包含了CRC计算式用到的多项式
    SPI_Init(SPI_CHANNEL, &SPI_InitStructure);

    /*!< Enable the SPI_CHANNEL  */
    SPI_Enable(SPI_CHANNEL, ENABLE);
}

/**
 * @brief  Initializes the peripherals used by the SPI FLASH driver.
 */
//static void DMA_Flash_Init()
//{
//    DMA_InitType DMA_InitStructure;

//    /* Enable DMA clock */
//    RCC_EnableAHBPeriphClk(RCC_AHB_PERIPH_DMA, ENABLE);

//    /* SPI_FLASH_Rx_DMA_Channel configuration ---------------------------------------------*/
//    DMA_DeInit(sFLASH_SPI_Rx_DMA_Channel);
//    DMA_InitStructure.PeriphAddr     = (uint32_t)SPI_MASTER_DR_Base;
//    DMA_InitStructure.MemAddr        = (uint32_t)Rx_Buffer;
//    DMA_InitStructure.Direction      = DMA_DIR_PERIPH_SRC;
//    DMA_InitStructure.BufSize        = SPI_BUFFER_SIZE;
//    DMA_InitStructure.PeriphInc      = DMA_PERIPH_INC_DISABLE;
//    DMA_InitStructure.DMA_MemoryInc  = DMA_MEM_INC_ENABLE;
//    DMA_InitStructure.PeriphDataSize = DMA_PERIPH_DATA_SIZE_BYTE;
//    DMA_InitStructure.MemDataSize    = DMA_MemoryDataSize_Byte;
//    DMA_InitStructure.CircularMode   = DMA_MODE_NORMAL;
//    DMA_InitStructure.Priority       = DMA_PRIORITY_VERY_HIGH;
//    DMA_InitStructure.Mem2Mem        = DMA_M2M_DISABLE;
//    DMA_Init(sFLASH_SPI_Rx_DMA_Channel, &DMA_InitStructure);

//    /* SPI_FLASH_Tx_DMA_Channel configuration ---------------------------------------------*/
//    DMA_DeInit(sFLASH_SPI_Tx_DMA_Channel);
//    DMA_InitStructure.PeriphAddr = (uint32_t)SPI_MASTER_DR_Base;
//    DMA_InitStructure.MemAddr    = (uint32_t)Tx_Buffer;
//    DMA_InitStructure.Direction  = DMA_DIR_PERIPH_DST;
//    DMA_InitStructure.Priority   = DMA_PRIORITY_HIGH;
//    DMA_Init(sFLASH_SPI_Tx_DMA_Channel, &DMA_InitStructure);
//}

/**
 * @brief  Initializes the peripherals used by the SPI FLASH driver.
 */
void SPIx_DMA_Init(void)
{
    /* Initialize the SPI FLASH driver */
    SPIx_FLASH_Init();
    /*Initialize DMA*/
//    DMA_Flash_Init();
}

/**
 * @brief  Reads a block of data from the FLASH by DMA.
 * @param ReadAddr FLASH's internal address to read from.
 */
static void SPI_DMA_BufferRead(uint32_t ReadAddr)
{
    uint16_t Temp = 0;

    SPI_InitType SPI_InitStructure;
    /* Select the FLASH: Chip Select low */
    sFLASH_CS_LOW();

    /* Send "Read from Memory " instruction */
//    SPIx_SendByte(GD25Q_ReadData);

    /* Send ReadAddr high nibble address byte to read from */
    SPIx_SendByte((ReadAddr & 0xFF0000) >> 16);
    /* Send ReadAddr medium nibble address byte to read from */
    SPIx_SendByte((ReadAddr& 0xFF00) >> 8);
    /* Send ReadAddr low nibble address byte to read from */
    SPIx_SendByte(ReadAddr & 0xFF);

    /*!< Disable the sFLASH_SPI  */
    SPI_Enable(SPI_CHANNEL, DISABLE);
    /*!< Set the sFLASH_SPI ReadOnly*/
    /*!< SPI configuration */
    SPI_InitStructure.DataDirection = SPI_DIR_DOUBLELINE_RONLY;           //双向数据模式使能 0= 选择双线双向 1=单线双向
    SPI_InitStructure.SpiMode       = SPI_MODE_MASTER;                    // 主模式
    SPI_InitStructure.DataLen       = SPI_DATA_SIZE_8BITS;                //使用数据8位数据格式
    SPI_InitStructure.CLKPOL        = SPI_CLKPOL_HIGH;                    // 空闲SCLK保持低
    SPI_InitStructure.CLKPHA        = SPI_CLKPHA_SECOND_EDGE;             // 数据采样从第2个时钟边沿开始
    SPI_InitStructure.NSS           =  SPI_NSS_SOFT;                      //软件从设备管理

    SPI_InitStructure.BaudRatePres = SPI_BR_PRESCALER_4;                  //FPCLK/4

    SPI_InitStructure.FirstBit = SPI_FB_MSB;                              //先发送MSB
    SPI_InitStructure.CRCPoly  = 7;                                       // CRC 多项式寄存器 该寄存器包含了CRC计算式用到的多项式
    SPI_Init(SPI_CHANNEL, &SPI_InitStructure);

    /* Enable SPI_MASTER NSS output for master mode */
    SPI_SSOutputEnable(SPI_CHANNEL, ENABLE);
    /* Enable sFLASH_SPI Rx request */
    SPI_I2S_EnableDma(SPI_CHANNEL, SPI_I2S_DMA_RX, ENABLE);

    /*!< Enable the sFLASH_SPI  */
    SPI_Enable(SPI_CHANNEL, ENABLE);

    /* Enable DMA Channel4 */
    DMA_RequestRemap(DMA_REMAP_SPI1_RX,DMA, DMA_CH3, ENABLE);
    /* Enable DMA1 Channel2 */
    DMA_EnableChannel(sFLASH_SPI_Rx_DMA_Channel, ENABLE);

    /* Wait for sFLASH_SPI_Rx_DMA_FLAG transfer complete */
    while (!DMA_GetFlagStatus(sFLASH_SPI_Rx_DMA_FLAG, sFLASH_SPI_DMA))
    {
        //防止超时复位
        Temp++;
        if(Temp>0x8000)
        {
            break;
        }
    }

    /* Disnable sFLASH_SPI Rx request */
    SPI_I2S_EnableDma(SPI_CHANNEL, SPI_I2S_DMA_RX, DISABLE);
    /* Disable DMA1 Channel2 */
    DMA_EnableChannel(sFLASH_SPI_Rx_DMA_Channel, DISABLE);

    /* Deselect the FLASH: Chip Select high */
    sFLASH_CS_HIGH();

    /*!< Disable the sFLASH_SPI  */
    SPI_Enable(SPI_CHANNEL, DISABLE);

    /*!< Set the sFLASH_SPI Doubleline FullDuplex*/
    SPI_InitStructure.DataDirection = SPI_DIR_DOUBLELINE_FULLDUPLEX;
    SPI_Init(SPI_CHANNEL, &SPI_InitStructure);

    /*!< Enable the sFLASH_SPI  */
    SPI_Enable(SPI_CHANNEL, ENABLE);

    /*clear RX buff*/
    SPI_CHANNEL->DAT;

    /* 等待擦除完毕 */
    GD25Q_SPIFLASH_WaitForBusy();
}

//=============================================================================
//函数名称: u8 SPIDMA_Read( uint32_t address, uint8_t* data, uint16_t bytes)
//输入参数: address：读取数据首地址, uint8_t* data：读取数据返回地址 bytes:读取数据长度
//输出参数: void
//返回值  : TRUE：成功   FALSE：失败
//功能描述: SPI DMA读取数据
//注意事项: bytes输入时，建议使用sizeof(data),防止数据溢出
//=============================================================================
u8 SPIDMA_Read(uint32_t address, uint8_t* data, uint16_t bytes)
{
    u8 Result = TRUE;

    DMA_InitType DMA_InitStructure;
    /* SPI_FLASH_Rx_DMA_Channel configuration ---------------------------------------------*/
    DMA_DeInit(sFLASH_SPI_Rx_DMA_Channel);
    DMA_InitStructure.PeriphAddr     = (uint32_t)SPI_MASTER_DR_Base;
    DMA_InitStructure.MemAddr        = (uint32_t)Rx_Buffer;
    DMA_InitStructure.Direction      = DMA_DIR_PERIPH_SRC;
    DMA_InitStructure.BufSize        = bytes;
    DMA_InitStructure.PeriphInc      = DMA_PERIPH_INC_DISABLE;
    DMA_InitStructure.DMA_MemoryInc  = DMA_MEM_INC_ENABLE;
    DMA_InitStructure.PeriphDataSize = DMA_PERIPH_DATA_SIZE_BYTE;
    DMA_InitStructure.MemDataSize    = DMA_MemoryDataSize_Byte;
    DMA_InitStructure.CircularMode   = DMA_MODE_NORMAL;
    DMA_InitStructure.Priority       = DMA_PRIORITY_VERY_HIGH;
    DMA_InitStructure.Mem2Mem        = DMA_M2M_DISABLE;
    DMA_Init(sFLASH_SPI_Rx_DMA_Channel, &DMA_InitStructure);
    /******读取数据前Buffer清零******/
    memset(Rx_Buffer,0,SPI_BUFFER_SIZE);
    SPI_DMA_BufferRead(address);

    /*********返回读取的数据*********/
    if(bytes <= SPI_BUFFER_SIZE)
    {
        memcpy(data,Rx_Buffer,bytes);
    }
    else
    {
        Result = FALSE;
    }

    return (Result);
}

/**
 * @brief  Writes block of data to the FLASH by DMA.
 * @param WriteAddr FLASH's internal address to write to.
 */
static void SPI_DMA_PageWrite(uint32_t WriteAddr)
{
    uint16_t Temp = 0;

    SPI_InitType SPI_InitStructure;
    /* Enable the write access to the FLASH */
//    GD25Q_SPIFLASH_WriteEnable();

    /* Select the FLASH: Chip Select low */
    sFLASH_CS_LOW();
    /* 发送页写命令 */
//	  SPIx_SendByte(GD25Q_PageProgram);
    /*!< Send WriteAddr high nibble address byte to write to */
    SPIx_SendByte((WriteAddr & 0xFF0000) >> 16);
    /*!< Send WriteAddr medium nibble address byte to write to */
    SPIx_SendByte((WriteAddr & 0xFF00) >> 8);
    /*!< Send WriteAddr low nibble address byte to write to */
    SPIx_SendByte(WriteAddr & 0xFF);

    /*!< Disable the sFLASH_SPI  */
    SPI_Enable(SPI_CHANNEL, DISABLE);
    /* SPI_MASTER configuration ------------------------------------------------------*/
    SPI_InitStructure.DataDirection = SPI_DIR_SINGLELINE_TX;
    SPI_InitStructure.SpiMode       = SPI_MODE_MASTER;
    SPI_InitStructure.DataLen       = SPI_DATA_SIZE_8BITS;
    SPI_InitStructure.CLKPOL        = SPI_CLKPOL_HIGH;
    SPI_InitStructure.CLKPHA        = SPI_CLKPHA_SECOND_EDGE;
    SPI_InitStructure.NSS           = SPI_NSS_SOFT;
    SPI_InitStructure.BaudRatePres  = SPI_BR_PRESCALER_4;
    SPI_InitStructure.FirstBit      = SPI_FB_MSB;
    SPI_InitStructure.CRCPoly       = 7;
    SPI_Init(SPI_CHANNEL, &SPI_InitStructure);

    /* Enable SPI_MASTER NSS output for master mode */
    SPI_SSOutputEnable(SPI_CHANNEL, ENABLE);

    /* Enable sFLASH_SPI Tx request */
    SPI_I2S_EnableDma(SPI_CHANNEL, SPI_I2S_DMA_TX, ENABLE);

    /*!< Enable the sFLASH_SPI  */
    SPI_Enable(SPI_CHANNEL, ENABLE);

    /* Enable DMA Channel 4 */
    DMA_RequestRemap(DMA_REMAP_SPI1_TX,DMA, sFLASH_SPI_Tx_DMA_Channel, ENABLE);
    /* Enable DMA1 Channel3 */
    DMA_EnableChannel(sFLASH_SPI_Tx_DMA_Channel, ENABLE);

    /* Wait for DMA1 channel3 transfer complete */
    while(!DMA_GetFlagStatus(sFLASH_SPI_Tx_DMA_FLAG, sFLASH_SPI_DMA))
    {
        //防止超时复位
        Temp++;
        if(Temp>0x8000)
        {
            break;
        }
    }

    Temp = 0;
    /* Wait for sFLASH_SPI transfer complete */
    while(!SPI_I2S_GetStatus(SPI_CHANNEL, SPI_I2S_TE_FLAG))
    {
        //防止超时复位
        Temp++;
        if(Temp>0x8000)
        {
            break;
        }
    }

    /* Disnable sFLASH_SPI Tx request */
    SPI_I2S_EnableDma(SPI_CHANNEL, SPI_I2S_DMA_TX, DISABLE);
    /* Disable DMA1 Channel3 */
    DMA_EnableChannel(sFLASH_SPI_Tx_DMA_Channel, DISABLE);

    /* Deselect the FLASH: Chip Select high */
    sFLASH_CS_HIGH();

    /*!< Disable the sFLASH_SPI  */
    SPI_Enable(SPI_CHANNEL, DISABLE);

    /*!< Set the sFLASH_SPI Doubleline FullDuplex*/
    SPI_InitStructure.DataDirection = SPI_DIR_DOUBLELINE_FULLDUPLEX;
    SPI_Init(SPI_CHANNEL, &SPI_InitStructure);

    /*!< Enable the sFLASH_SPI  */
    SPI_Enable(SPI_CHANNEL, ENABLE);

    /*clear TX buff*/
    SPI_CHANNEL->DAT;

    /* 等待擦除完毕 */
    GD25Q_SPIFLASH_WaitForBusy();
}

//=============================================================================
//函数名称: u8 SPIDMA_Write( uint32_t address, uint8_t* data, uint16_t bytes)
//输入参数: address：数据写入首地址, uint8_t* data：数据地址传入 bytes:写入数据长度
//输出参数: void
//返回值  : TRUE：成功   FALSE：失败
//功能描述: SPI DMA写入数据
//注意事项: bytes输入时，建议使用sizeof(data),防止数据溢出
//=============================================================================
u8 SPIDMA_Write(uint32_t address, uint8_t* data, uint16_t bytes)
{
    u8 Result = TRUE;
    DMA_InitType DMA_InitStructure;

    /*********返回读取的数据*********/
    if(bytes > SPI_BUFFER_SIZE)
    {
        Result = FALSE;
        return (Result);
    }
    /******读取数据前Buffer清零******/
    memset(Tx_Buffer,0,SPI_BUFFER_SIZE);
    memcpy(Tx_Buffer,data,bytes);

    /* SPI_FLASH_Rx_DMA_Channel configuration ---------------------------------------------*/
    DMA_DeInit(sFLASH_SPI_Tx_DMA_Channel);
    DMA_InitStructure.PeriphAddr = (uint32_t)SPI_MASTER_DR_Base;
    DMA_InitStructure.MemAddr    = (uint32_t)Tx_Buffer;
    DMA_InitStructure.BufSize    = bytes;
    DMA_InitStructure.Direction  = DMA_DIR_PERIPH_DST;
    DMA_InitStructure.Priority   = DMA_PRIORITY_HIGH;
    DMA_InitStructure.PeriphInc      = DMA_PERIPH_INC_DISABLE;
    DMA_InitStructure.DMA_MemoryInc  = DMA_MEM_INC_ENABLE;
    DMA_InitStructure.PeriphDataSize = DMA_PERIPH_DATA_SIZE_BYTE;
    DMA_InitStructure.MemDataSize    = DMA_MemoryDataSize_Byte;
    DMA_InitStructure.CircularMode   = DMA_MODE_NORMAL;
    DMA_InitStructure.Mem2Mem        = DMA_M2M_DISABLE;
    DMA_Init(sFLASH_SPI_Tx_DMA_Channel, &DMA_InitStructure);

    /* Read data from SPI FLASH memory */
    SPI_DMA_PageWrite(address);

    return (Result);
}

