/********************************************************************************
* @file    BSPUart.h
* @author  Benjamin Chen
* @brief   
******************************************************************************
* @attention
*
*
*******************************************************************************/
#ifndef _BSPUART_H
#define _BSPUART_H

#include "n32l40x.h"
#include "BSP.h"

//Uart通道声明
typedef	enum 
{
    eUart1 = 0,
    eUart2 = 1,
    eUart3 = 2,
		eUart4 = 3,
		eUart5 = 4,
    eUartMaxNum
}e_UartChannelType;

//#pragma pack(1)
typedef struct
{
		u32             RCC_APBPeriph;
		void (*USARTx_APBxClkCmd)(u32 RCC_APB2Periph, FunctionalState Cmd);
		USART_Module*   USARTx; 
		USART_InitType  USART_InitStructure;
}tBSP_UARTxInitTypeDef;

typedef struct
{
		//DMA_InitType UARTxDMA_InitStructure;
		uint32_t PeriphAddr; /*!< Specifies the peripheral base address for DMAy Channelx. */
		uint32_t Direction; /*!< Specifies if the peripheral is the source or destination.
                           This parameter can be a value of @ref DMA_data_transfer_direction */
    uint32_t CircularMode; /*!< Specifies the operation mode of the DMAy Channelx.
                            This parameter can be a value of @ref DMA_circular_normal_mode.
                            @note: The circular buffer mode cannot be used if the memory-to-memory
                                   data transfer is configured on the selected Channel */
    uint32_t Priority; /*!< Specifies the software priority for the DMAy Channelx.
                                This parameter can be a value of @ref DMA_priority_level */
		DMA_ChannelType* DMAChx;
		uint32_t DMA_REMAP;
    FunctionalState  DMA_intptCmd;
    BSP_NVIC_InitTypeDef  NVIC_Init;
}BSP_UARTxDMA_InitType;

//#pragma pack()

#pragma pack(1)

#define  UART_DMA_RX_BUF_SIZE    255
#define  UART_HANDLE_BUF_SIZE    255    //THIS PARAMETER SIZE BASIC ON THE UART FRAME SIZE
#define  UART_HANDLE_BUF_NUM     3    //

typedef struct
{
    u8 readIndex;
    //u8 writeIndex;
    u8 buffer[UART_DMA_RX_BUF_SIZE];
  
}tUartDMARxBufferTypeDef;

typedef struct
{
    u16 Len;
    u8 pData[UART_HANDLE_BUF_SIZE];
}t_UartBufferTypeDef;


typedef struct
{
    u8 bufferState;
    u8 bufferTransferIndex;                                //USED FOR DMA TRANSFERING , CLEAR BY 
    t_UartBufferTypeDef UartHandleBuf[UART_HANDLE_BUF_NUM];// buffer[3][UART_HANDLE_BUF_SIZE];
}tUartHandleTypeDef;

#pragma pack()

#define  HANDLE_BUFFER0_MASK    0x01
#define  HANDLE_BUFFER1_MASK    0x02
#define  HANDLE_BUFFER2_MASK    0x04
#define  HANDLE_BUFFER_MASK     (HANDLE_BUFFER0_MASK|HANDLE_BUFFER1_MASK|HANDLE_BUFFER2_MASK)
//=============================================================================================
//声明全局变量
//=============================================================================================
//extern u8 gTxWiteCnt;
 //无通讯Cnt,在通讯接收函数清除.
extern u16 sCntNoComm ; 



//void UART2_DMACircularIdleIsr(void);
void UART1_DMAIdleIsr(void);
void UART1_TxDMATask(void);
void BSPDrv_uart1DMADeInit(void);
void BSPDrv_uart1DMAInit(void);
void DMA_UART1_IRQHandler(void);
void BSP_Uart_IO_EXTI_Config(void);
//void UART1_pushDataInTxBuffer(u8 *pdata,u8 size);
void Uart1TxQueue(e_UartChannelType UartCh, u8 *sendbuf, u8 size);
u8 UART1_popRxHandle(t_UartBufferTypeDef *popBuffer);

#endif





