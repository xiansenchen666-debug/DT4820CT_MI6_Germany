/********************************************************************************
* @file    BSPSPI.h
* @author  Jackie Zeng
* @brief
******************************************************************************
* @attention
*
*
*******************************************************************************/
#ifndef _BSPSPI_H
#define _BSPSPI_H

#include "BSP.h"
#include "n32l40x.h"

/**
 * @brief
 ****************** SPI Channel and GPIOs Configuration Begain ***************************
 */
#define SPI_CHANNEL               SPI1
#define sFLASH_SPI_CLK            RCC_APB2_PERIPH_SPI1
#define sFLASH_SPI_SCK_PIN        GPIO_PIN_5 /* PA.05 */
#define sFLASH_SPI_SCK_GPIO_PORT  GPIOA      /* GPIOA */
#define sFLASH_SPI_SCK_GPIO_CLK   RCC_APB2_PERIPH_GPIOA
#define sFLASH_SPI_MISO_PIN       GPIO_PIN_6 /* PA.06 */
#define sFLASH_SPI_MISO_GPIO_PORT GPIOA      /* GPIOA */
#define sFLASH_SPI_MISO_GPIO_CLK  RCC_APB2_PERIPH_GPIOA
#define sFLASH_SPI_MOSI_PIN       GPIO_PIN_7 /* PA.07 */
#define sFLASH_SPI_MOSI_GPIO_PORT GPIOA      /* GPIOA */
#define sFLASH_SPI_MOSI_GPIO_CLK  RCC_APB2_PERIPH_GPIOA
#define sFLASH_CS_PIN             GPIO_PIN_4 /* PA.04 */
#define sFLASH_CS_GPIO_PORT       GPIOA      /* GPIOA */
#define sFLASH_CS_GPIO_CLK        RCC_APB2_PERIPH_GPIOA

#define sFLASH_SPI_DMA		      DMA        /*只有1路DMA, 保持不动*/
#define sFLASH_SPI_Rx_DMA_Channel DMA_CH2
#define sFLASH_SPI_Rx_DMA_FLAG    DMA_FLAG_TC2
#define sFLASH_SPI_Tx_DMA_Channel DMA_CH4
#define sFLASH_SPI_Tx_DMA_FLAG    DMA_FLAG_TC4
#define SPI_MASTER_DR_Base 		  (SPI1_BASE+0x0c) /*0x4001300C*/

#define SPI_BUFFER_SIZE           256
/**
 * @}
 */
/****************** SPI Channel and GPIOs Configuration End **************************/
#ifdef __cplusplus
extern "C" {
#endif
/** @addtogroup
 * @{
 */

/** @addtogroup Common
 * @{
 */

/**
 * @brief  Select sFLASH: Chip Select pin low
 */
#define sFLASH_CS_LOW() GPIO_ResetBits(sFLASH_CS_GPIO_PORT, sFLASH_CS_PIN)
/**
 * @brief  Deselect sFLASH: Chip Select pin high
 */
#define sFLASH_CS_HIGH() GPIO_SetBits(sFLASH_CS_GPIO_PORT, sFLASH_CS_PIN)
/**
 * @}
 */
typedef struct
{
    //Tx Buffer
    union
    {
        uint32_t txBuffer_t[SPI_BUFFER_SIZE/4];
        struct
        {
            uint8_t Byte[SPI_BUFFER_SIZE];
        } Val;
    } pFlashTxData;
    //Rx Buffer
    union
    {
        uint32_t rxBuffer_t[SPI_BUFFER_SIZE/4];
        struct
        {
            uint8_t Byte[SPI_BUFFER_SIZE];
        } Val;
    } pFlashRxData;
} pFlashData;

extern  pFlashData FlashTxRxData;
#define Tx_Buffer 					(FlashTxRxData.pFlashTxData.Val.Byte)
#define Rx_Buffer 					(FlashTxRxData.pFlashRxData.Val.Byte)

/** @addtogroup SPI_FLASH_Exported_Functions
 * @{
 */
/**
 * @brief  High layer functions
 */
void SPIx_DeInit(void);
void SPIx_Init(void);
void SPIx_DMA_DeInit(void);
void SPIx_DMA_Init(void);

/**
 * @brief  Low layer functions
 */
//uint8_t sFLASH_ReadByte(void);
uint8_t SPIx_SendByte(uint8_t byte);
/**
 * @brief  Initializes the peripherals used by the SPI FLASH driver.
 */
uint16_t sFLASH_SendHalfWord(uint16_t HalfWord);

//=============================================================================
//函数名称: u8 SPIDMA_Read( uint32_t address, uint8_t* data, uint16_t bytes)
//输入参数: address：读取数据首地址, uint8_t* data：读取数据返回地址 bytes:读取数据长度
//输出参数: void
//返回值  : TRUE：成功   FALSE：失败
//功能描述: SPI DMA读取数据
//注意事项: bytes输入时，建议使用sizeof(data),防止数据溢出
//=============================================================================
u8 SPIDMA_Read(uint32_t address, uint8_t* data, uint16_t bytes);

//=============================================================================
//函数名称: u8 SPIDMA_Write( uint32_t address, uint8_t* data, uint16_t bytes)
//输入参数: address：数据写入首地址, uint8_t* data：数据地址传入 bytes:写入数据长度
//输出参数: void
//返回值  : TRUE：成功   FALSE：失败
//功能描述: SPI DMA写入数据
//注意事项: bytes输入时，建议使用sizeof(data),防止数据溢出
//=============================================================================
u8 SPIDMA_Write(uint32_t address, uint8_t* data, uint16_t bytes);

#ifdef __cplusplus
}
#endif

#endif


