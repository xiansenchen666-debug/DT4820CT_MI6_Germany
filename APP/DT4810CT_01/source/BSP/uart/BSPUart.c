
//=============================================================================
//				           浙江欣动能源科技有限公司
//                          产品研发部-软件部		     
//-----------------------------------------------------------------------------
/********************************************************************************
* @file    BSPUart.c
* @author  Benjamin Chen
* @brief   
******************************************************************************
* @attention
*
*
*******************************************************************************/
#include "main.h"
#include "BSPDriver.h"

typedef union
{
  u8 Lock;
  struct
  {
    u8 UART1_lock:1;
    u8 UART2_lock:1;
    u8 UART3_lock:1;
    u8 UART4_lock:1;
    u8 UART5_lock:1;
    u8 rsvd:3;
  }lockBits;
}DMA_transferLockTypedef;
static DMA_transferLockTypedef UART_transferLock;
//static u8 UART1_transferLock = 0;
#define  UART1_transferLock   UART_transferLock.lockBits.UART1_lock
#define  UART2_transferLock   UART_transferLock.lockBits.UART2_lock
#define  UART3_transferLock   UART_transferLock.lockBits.UART3_lock
#define  UART4_transferLock   UART_transferLock.lockBits.UART4_lock
#define  UART5_transferLock   UART_transferLock.lockBits.UART5_lock


tUartDMARxBufferTypeDef  Uart1DMARxBuffer = {0};
tUartHandleTypeDef       Uart1TxHandleBuffer = {0};
tUartHandleTypeDef       Uart1RxHandleBuffer = {0};

/*******************************************************************************/
/*UART1 INIT CONFIG DATA STRUCT                                                */
/*******************************************************************************/
//UART1 PIN INITIALIZATION PARAMATER
const tGPIOInitType  UART1GPIOInit[2] =
{
  {GPIOB, GPIO_PIN_6, GPIO_No_Pull, GPIO_Mode_AF_PP, Bit_RESET, GPIO_AF0_USART1, GPIO_Slew_Rate_High, 0, 0, 0},  //UART2 TX
  {GPIOB, GPIO_PIN_7, GPIO_Pull_Up, GPIO_Mode_AF_PP, Bit_RESET, GPIO_AF0_USART1, GPIO_Slew_Rate_High, 0, 0, 0},  //UART2 RX
};

//UART1 INITIALIZATION PARAMATER
const tBSP_UARTxInitTypeDef   UART1InitType = 
{
    .RCC_APBPeriph = RCC_APB2_PERIPH_USART1,
    .USARTx_APBxClkCmd = RCC_EnableAPB2PeriphClk,
    .USARTx = USART1, 
    {
      .BaudRate = 19200, 
      .WordLength = USART_WL_8B,
      .StopBits = USART_STPB_1,
      .Parity = USART_PE_NO,
      .Mode = USART_MODE_RX | USART_MODE_TX,
      .HardwareFlowControl = USART_HFCTRL_NONE
    }
};

//UART1 DMA TRANSFER MODE INITIALIZATION PARAMATER
const BSP_UARTxDMA_InitType  UART1DMA_Tx_Init =
{
  .PeriphAddr = (USART1_BASE + 0x04), /*!< Specifies the peripheral base address for DMAy Channelx. */
  .Direction = DMA_DIR_PERIPH_DST,    /*! @ref DMA_data_transfer_direction */
  .CircularMode = DMA_MODE_NORMAL,    /*! @ref DMA_circular_normal_mode. */
  .Priority = DMA_PRIORITY_MEDIUM,    /*! @ref DMA_priority_level */
  .DMAChx = DMA_CH7,
  .DMA_REMAP = DMA_REMAP_USART1_TX,
  .DMA_intptCmd = ENABLE,
  {
   .NVIC_IRQChn = DMA_Channel7_IRQn,   /*!< @ref IRQn_Type*/
   .NVIC_IRQChnPriority = 0,     /*! @ref NVIC_Priority_Table */
   .NVIC_IRQChnSubPriority = 0   /*! @ref NVIC_Priority_Table */
  }
};

//UART1 DMA RECEIVE MODE INITIALIZATION PARAMATER
const BSP_UARTxDMA_InitType  UART1DMA_Rx_Init =
{
  .PeriphAddr = (USART1_BASE + 0x04),    /*!< Specifies the peripheral base address for DMAy Channelx. */
  .Direction = DMA_DIR_PERIPH_SRC,       /*! @ref DMA_data_transfer_direction */
  .CircularMode = DMA_MODE_CIRCULAR,     /*! @ref DMA_circular_normal_mode. */
  .Priority = DMA_PRIORITY_VERY_HIGH,    /*! @ref DMA_priority_level */
  .DMAChx = DMA_CH8,
  .DMA_REMAP = DMA_REMAP_USART1_RX,
  .DMA_intptCmd = DISABLE,
  {
   .NVIC_IRQChn = DMA_Channel8_IRQn,   /*!< @ref IRQn_Type*/
   .NVIC_IRQChnPriority = 0,     /*! @ref NVIC_Priority_Table */
   .NVIC_IRQChnSubPriority = 0   /*! @ref NVIC_Priority_Table */
  }
};

//UART1 NVIC INITIALIZATION PARAMATER
const BSP_NVIC_InitTypeDef  UART1_NVIC_Init =
{
   .NVIC_IRQChn = USART1_IRQn,   /*!< @ref IRQn_Type*/
   .NVIC_IRQChnPriority = 0,     /*! @ref NVIC_Priority_Table */
   .NVIC_IRQChnSubPriority = 0   /*! @ref NVIC_Priority_Table */
};

/*******************************************************************************/

//无通讯Cnt,在通讯接收函数清除.
u16 sCntNoComm = 0; 
/*******************************************************************************/

//******************************************************************************
//name:   BSP_StatusTypeDef BSP_UARTxInit(const tBSP_initTypeDef BSP_initType)
//function:  
//input:     
//output:
//author:
//caution:
//******************************************************************************
BSP_StatusTypeDef BSP_UARTxInit(const tBSP_UARTxInitTypeDef BSP_initType)
{
	USART_InitType USART_InitStructure;
	
	/* Configure USART clock*/
	BSP_initType.USARTx_APBxClkCmd(BSP_initType.RCC_APBPeriph,ENABLE);  //UART CLOCK ENABLE
	USART_InitStructure = BSP_initType.USART_InitStructure;

	/* Configure USART */
	USART_Init(BSP_initType.USARTx, &USART_InitStructure);

	return(BSP_OK);
}

//******************************************************************************
//name: BSP_StatusTypeDef BSP_UARTxDMAConfg(const BSP_UARTxDMA_InitType UARTxDMA_InitStructure,u32 *UARTxBuffer,u16 BufferSize)
//function:  
//input:     
//output:
//author:
//caution:
//******************************************************************************
BSP_StatusTypeDef BSP_UARTxDMAConfg(const BSP_UARTxDMA_InitType UARTxDMA_InitStructure,u8 *UARTxBuffer,u16 BufferSize)
{
	DMA_InitType DMA_InitStructure;
		
    /* USARTy TX DMA1 Channel (triggered by USARTy Tx event) Config */
    DMA_DeInit(UARTxDMA_InitStructure.DMAChx);
    DMA_InitStructure.PeriphAddr     = UARTxDMA_InitStructure.PeriphAddr;
    DMA_InitStructure.MemAddr        = (uint32_t)UARTxBuffer;
    DMA_InitStructure.Direction      = UARTxDMA_InitStructure.Direction;//DMA_DIR_PERIPH_DST;
    DMA_InitStructure.BufSize        = BufferSize;
    DMA_InitStructure.PeriphInc      = DMA_PERIPH_INC_DISABLE;
    DMA_InitStructure.DMA_MemoryInc  = DMA_MEM_INC_ENABLE;
    DMA_InitStructure.PeriphDataSize = DMA_PERIPH_DATA_SIZE_BYTE;
    DMA_InitStructure.MemDataSize    = DMA_MemoryDataSize_Byte;
    DMA_InitStructure.CircularMode   = UARTxDMA_InitStructure.CircularMode;//DMA_MODE_NORMAL;
    DMA_InitStructure.Priority       = UARTxDMA_InitStructure.Priority;//DMA_PRIORITY_VERY_HIGH;
    DMA_InitStructure.Mem2Mem        = DMA_M2M_DISABLE;
    DMA_Init(UARTxDMA_InitStructure.DMAChx, &DMA_InitStructure);
    DMA_RequestRemap(UARTxDMA_InitStructure.DMA_REMAP, DMA, UARTxDMA_InitStructure.DMAChx, ENABLE);
	
	return(BSP_OK);
}
//******************************************************************************
//name: void BSP_UARTxDMADisable(const BSP_UARTxDMA_InitType UARTxDMA_InitStructure)
//function:  
//input:     
//output:
//author:
//caution:
//******************************************************************************
void BSP_UARTxDMADisable(const BSP_UARTxDMA_InitType UARTxDMA_InitStructure)
{
		DMA_DeInit(UARTxDMA_InitStructure.DMAChx);
		DMA_RequestRemap(UARTxDMA_InitStructure.DMA_REMAP, DMA, UARTxDMA_InitStructure.DMAChx, DISABLE);
}

//******************************************************************************
//name: void BSP_UARTxDMADisable(const BSP_UARTxDMA_InitType UARTxDMA_InitStructure)
//function:  
//input:     
//output:
//author:
//caution:
//******************************************************************************
//void BSP_UARTxNVICInit(const BSP_NVIC_InitTypeDef  UARTxNVIC_InitType)
//{
//    NVIC_InitType  NVIC_InitStructure;

//    /* Enable the USARTz Interrupt */
//    NVIC_InitStructure.NVIC_IRQChannel                   = UARTxNVIC_InitType.NVIC_IRQChn;
//    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = UARTxNVIC_InitType.NVIC_IRQChnPriority;
//    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = UARTxNVIC_InitType.NVIC_IRQChnSubPriority;
//    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
//    NVIC_Init(&NVIC_InitStructure);
//}
//******************************************************************************
//name: void BSP_UARTxDMADisable(const BSP_UARTxDMA_InitType UARTxDMA_InitStructure)
//function:  
//input:     
//output:
//author:
//caution:
//******************************************************************************
void BSP_UARTxMDATransferEn(const BSP_UARTxDMA_InitType UARTxDMA_InitStructure,u8 *UARTxBuffer,u16 BufferSize)
{ 
    BSP_UARTxDMAConfg(UARTxDMA_InitStructure,UARTxBuffer,BufferSize);
    if(ENABLE == UARTxDMA_InitStructure.DMA_intptCmd)
    {
        DMA_ConfigInt(UARTxDMA_InitStructure.DMAChx,DMA_INT_TXC, ENABLE);
        BSP_NVICInit(UARTxDMA_InitStructure.NVIC_Init);
    }
	
	DMA_EnableChannel(UARTxDMA_InitStructure.DMAChx, ENABLE);
}
//******************************************************************************
//name: void BSP_UARTxDMADisable(const BSP_UARTxDMA_InitType UARTxDMA_InitStructure)
//function:  
//input:     
//output:
//author:
//caution:
//******************************************************************************
//void BSP_UARTxDMAInit(const tBSP_UARTxInitTypeDef BSP_initType,const BSP_UARTxDMA_InitType UARTxDMA_InitStructure,
//	                    u32 *UARTxBuffer,u16 BufferSize)
//{
//		BSP_UARTxDMAConfg(UARTxDMA_InitStructure,UARTxBuffer,BufferSize);
//		BSP_UARTxInit(BSP_initType);
//		USART_EnableDMA(BSP_initType.USARTx,BSP_initType.USART_InitStructure.Mode, ENABLE);
//		if()
//}
//******************************************************************************
//name: void BSP_UARTxDMADisable(const BSP_UARTxDMA_InitType UARTxDMA_InitStructure)
//function:  
//input:     
//output:
//author:
//caution:
//******************************************************************************
BSP_StatusTypeDef BSP_UARTxSendData(USART_Module* USARTx, u8 *TxBuffer,u8 size)
{
		u8 i = 0;
		u32 time = 10000;
		
		do
		{
			time = 10000;
			/* Loop until USARTy DAT register is empty */
			while (USART_GetFlagStatus(USARTx, USART_FLAG_TXDE) == RESET)
			{
				if((time--) == 0)
				{
						return(BSP_TIMEOUT);
				}
			}
			/* Send one byte from USARTy to USARTz */
			USART_SendData(USARTx, TxBuffer[i]);
			
		}
		while(i++<size);
		
		return(BSP_OK);
}
//******************************************************************************
//name: void BSPDrv_uart1DMADeInit(void)
//function:  
//input:     
//output:
//author:
//caution:
//******************************************************************************
void BSPDrv_uart1DMADeInit(void)
{
    USART_DeInit(UART1InitType.USARTx);
    DMA_DeInit(UART1DMA_Rx_Init.DMAChx);
    DMA_DeInit(UART1DMA_Tx_Init.DMAChx);
}
void BSP_Uart_IO_EXTI_Config(void)
{
    EXTI_InitType EXTI_InitStructure;
    RCC_EnableAHBPeriphClk(RCC_AHB_PERIPH_DMA, ENABLE); 
    GPIO_ConfigEXTILine(GPIOB_PORT_SOURCE, GPIO_PIN_SOURCE7);
    EXTI_ClrITPendBit(EXTI_LINE7);
    EXTI_InitStructure.EXTI_Line = EXTI_LINE7;
    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
    EXTI_InitStructure.EXTI_LineCmd = DISABLE;
    EXTI_InitPeripheral(&EXTI_InitStructure);
}
//******************************************************************************
//name: void BSPDrv_uart1DMAInit(void)
//function:  
//input:     
//output:
//author:
//caution:
//******************************************************************************
void BSPDrv_uart1DMAInit(void)
{
//    EXTI_InitType EXTI_InitStructure;
    RCC_EnableAHBPeriphClk(RCC_AHB_PERIPH_DMA, ENABLE);  //ENABLE DMA clock
    GPIO_ConfigEXTILine(GPIOB_PORT_SOURCE, GPIO_PIN_SOURCE7);
    
    BSP_gpioInOutInit(UART1GPIOInit,2);                  //set GPIO for UART1
    BSP_NVICInit(UART1_NVIC_Init);                       //INIT UART1 INTERRUPT
    BSP_UARTxInit(UART1InitType);                        //参数设置
  
    /*ENABLE UART RX WITH DMA */
    BSP_UARTxDMAConfg(UART1DMA_Rx_Init,Uart1DMARxBuffer.buffer,UART_DMA_RX_BUF_SIZE);

    USART_EnableDMA(UART1InitType.USARTx, USART_DMAREQ_RX | USART_DMAREQ_TX, ENABLE);
     
  
    /*Enable USART RX IDLE INTERRUPT*/
    USART_ConfigInt(UART1InitType.USARTx,USART_INT_IDLEF,ENABLE);
    /* Enable USART RX DMA Channel */
    DMA_EnableChannel(UART1DMA_Rx_Init.DMAChx, ENABLE);
  
    USART_Enable(UART1InitType.USARTx, ENABLE);
}



//******************************************************************************
//name: void UART1_DMAIdleIsr(void)
//function:  
//input:     
//output:
//author:
//caution: DMA receiving data use DMA INTERRUPT 
//******************************************************************************
void UART1_DMAIdleIsr(void)
{
    //u16 DMARemainNum = 0;
    u16 RcvNum = 0;
    u8 i = 0; 
  
    if (USART_GetIntStatus(USART1, USART_INT_IDLEF) != RESET)
    {
        i = USART1->STS;
        i = USART1->DAT;
        DMA_EnableChannel(UART1DMA_Rx_Init.DMAChx, DISABLE);
        /* Read one byte from the receive data register */
        RcvNum = UART_DMA_RX_BUF_SIZE - DMA_GetCurrDataCounter(UART1DMA_Rx_Init.DMAChx);
        if(RcvNum>0 && HANDLE_BUFFER_MASK > (Uart1RxHandleBuffer.bufferState & HANDLE_BUFFER_MASK))
        {
            i = Uart1RxHandleBuffer.bufferTransferIndex;
            do
            {
              i++;
              if(i>=UART_HANDLE_BUF_NUM)
              {
                i = 0;
              }
            }while((Uart1RxHandleBuffer.bufferState&(HANDLE_BUFFER0_MASK<<i)));
            //Uart1RxHandleBuffer.bufferTransferIndex = i;
            Uart1RxHandleBuffer.bufferState |= (HANDLE_BUFFER0_MASK<<i);
            memcpy(&Uart1RxHandleBuffer.UartHandleBuf[i].pData, &Uart1DMARxBuffer.buffer, RcvNum);
            Uart1RxHandleBuffer.UartHandleBuf[i].Len = RcvNum;
        }
        DMA_SetCurrDataCounter(UART1DMA_Rx_Init.DMAChx,UART_DMA_RX_BUF_SIZE);
        DMA_EnableChannel(UART1DMA_Rx_Init.DMAChx, ENABLE);
        sCntNoComm = 0;
    }
}

//******************************************************************************
//name: u8 UART1_popRxHandle(t_UartBufferTypeDef *popBuffer)
//function:  
//input:     
//output:
//author:
//caution: DMA receiving data use DMA INTERRUPT 
//******************************************************************************
u8 UART1_popRxHandle(t_UartBufferTypeDef *popBuffer)
{
    u8 i = 0;
    u8 result = 0;
    
    if(Uart1RxHandleBuffer.bufferState & HANDLE_BUFFER_MASK)
    {
        i = Uart1RxHandleBuffer.bufferTransferIndex;
        do
        {
          i++;
          if(i>=UART_HANDLE_BUF_NUM)
          {
            i = 0;
          }
        }while(!(Uart1RxHandleBuffer.bufferState&(HANDLE_BUFFER0_MASK<<i)));
        Uart1RxHandleBuffer.bufferTransferIndex = i;
        popBuffer->Len = Uart1RxHandleBuffer.UartHandleBuf[i].Len;
        memcpy(popBuffer->pData,Uart1RxHandleBuffer.UartHandleBuf[i].pData,Uart1RxHandleBuffer.UartHandleBuf[i].Len);
        Uart1RxHandleBuffer.bufferState &= ~(HANDLE_BUFFER0_MASK<<i);
        result = 1;
    }
    return(result);
}

//******************************************************************************
//name: void UART1_TxDMATask(void)
//function:  
//input:     
//output:
//author:
//caution: DMA receiving data use DMA INTERRUPT 
//******************************************************************************
void UART1_TxDMATask(void)
{
    u8 i = 0;
    static u16 lockTimeOut = 0;
    //Uart1TxHandleBuffer.UartHandleBuf[i].buffer[] = "USART DMA Polling: USARTy -> USARTz using DMA";
    
    if(UART1_transferLock)
    {
	  lockTimeOut++;
	  if(lockTimeOut>200)
	  {
		  UART1_transferLock = 0;
		  lockTimeOut = 0;
	  }
	  return;
    }
    lockTimeOut = 0;
    
    if( Uart1TxHandleBuffer.bufferState & HANDLE_BUFFER_MASK )
    {
        i = Uart1TxHandleBuffer.bufferTransferIndex;
        do
        {
          i++;
          if(i>=UART_HANDLE_BUF_NUM)
          {
            i = 0;
          }
        }while(!(Uart1TxHandleBuffer.bufferState&(HANDLE_BUFFER0_MASK<<i)));
        Uart1TxHandleBuffer.bufferTransferIndex = i;
				
        if(Uart1TxHandleBuffer.UartHandleBuf[i].Len)
        {
            UART1_transferLock = 1;
            BSP_UARTxMDATransferEn(UART1DMA_Tx_Init, Uart1TxHandleBuffer.UartHandleBuf[i].pData, Uart1TxHandleBuffer.UartHandleBuf[i].Len);
        }
    }
}

//******************************************************************************
//name: void UART1_pushDataInTxBuffer(u8 *pdata,u8 size)
//function:  
//input:     
//output:
//author:
//caution: DMA receiving data use DMA INTERRUPT 
//******************************************************************************
void Uart1TxQueue(e_UartChannelType UartCh, u8 *sendbuf, u8 size)
{
    u8 i = 0;
    
    (void)UartCh;
    if(size>UART_HANDLE_BUF_SIZE)   //too many to transfer
    {
      return;
    }
    if((Uart1TxHandleBuffer.bufferState&HANDLE_BUFFER_MASK)!= HANDLE_BUFFER_MASK)
    {
        i = Uart1TxHandleBuffer.bufferTransferIndex;
        do
        {
          i++;
          if(i>=UART_HANDLE_BUF_NUM)
          {
            i = 0;
          }
        }while((Uart1TxHandleBuffer.bufferState&(HANDLE_BUFFER0_MASK<<i)));

        Uart1TxHandleBuffer.bufferState |= (HANDLE_BUFFER0_MASK<<i);
        Uart1TxHandleBuffer.UartHandleBuf[i].Len = size;
        memcpy(Uart1TxHandleBuffer.UartHandleBuf[i].pData,sendbuf,size);
        UART1_TxDMATask();
    }
}
//******************************************************************************
//name: void UART1_DMAIdleIsr(void)
//function:  
//input:     
//output:
//author:
//caution: DMA receiving data use DMA INTERRUPT 
//******************************************************************************
void DMA_UART1_IRQHandler(void)
{
    if(DMA_GetIntStatus(DMA_INT_TXC7,DMA) != RESET)
    {
		DMA_ClearFlag(DMA_FLAG_TC7, DMA);    
//      UART2_transferLock = 0;
		Uart1TxHandleBuffer.bufferState &= ~(HANDLE_BUFFER0_MASK<<Uart1TxHandleBuffer.bufferTransferIndex);
		UART1_transferLock = 0;
    }
}


