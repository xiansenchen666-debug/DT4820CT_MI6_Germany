/************************************** (C) Copyright 2022-2022 De.Power,China. *************************************
 *                                                DE.POWER Co., Ltd                                                 *
 *                                              Product R & D department                                            *
 *                                                Software Department                                               *
 *                                                All Rights Reserved.                                              */
/********************************************************************************************************************
 * @file            MSP_HWI2C.c
 * @brief           I2C模板中间层接�?
 * @details
 * @attention
 * @author          赵宇�?
 * @version         V1.00
 * @date            2022-08-29
 * @copyright       DE.POWER
 * *****************************************************************************************************************/

/* ******************************************************************************************************************
 * 头文�?
 * *****************************************************************************************************************/
#include "msp_hwi2c.h"
#include <string.h>
#include "Queue.h"
//#include "CommonIIC.h"
#include "BspCriticalZoom.h"

/* ******************************************************************************************************************
 * 变量定义
 * *****************************************************************************************************************/
/*I2C模块*/
tI2CModule_t gI2C1 = {.initStruct = {.I2Cx = I2C1, .SclGpio = GPIOB, .SdaGpio = GPIOB, .SclPin = GPIO_PIN_8, .SdaPin = GPIO_PIN_9,
                                     .SclAf = GPIO_AF4_I2C1, .SdaAf = GPIO_AF4_I2C1, .SlaveModeAddr = 0x28, .ComMode = eSlaveIrq, .BaudRate = 100000,
                                     .EV_IRQn = I2C1_EV_IRQn, .EV_PreemptPriority = 4, .EV_SubPriority = 1, .ER_IRQn = I2C1_ER_IRQn,
                                     .ER_PreemptPriority = 3, .ER_SubPriority = 1, .I2C_ADDR_MODE = I2C_ADDR_MODE_7BIT
                                    },
                      .rxBuf = {.size = 0, .count = 0, .dataReadFlag = 0, .pData = {0}},
                      .txBuf = {.size = 0, .count = 0, .dataReadFlag = 0, .pData = {0}},
                      .watchDog = MSP_WATCHDOGCOUNT, .state = MSP_I2C_STATE_RESET,
                      .I2C_EV_irqHandle = MSP_I2C_EV_IRQHandler, .I2C_ER_irqHandle = MSP_I2C_ER_IRQHandler,
                      .MasterI2C_Read = NULL, .MasterI2C_Write = NULL
                     };

tI2CModule_t gI2C2 = {.initStruct = {.I2Cx = I2C2, .SclGpio = GPIOA, .SdaGpio = GPIOA, .SclPin = GPIO_PIN_9, .SdaPin = GPIO_PIN_10,
                                     .SclAf = GPIO_AF6_I2C2, .SdaAf = GPIO_AF6_I2C2, .SlaveModeAddr = 0, .ComMode = eMasterIrq, .BaudRate = 100000,
                                     .EV_IRQn = I2C2_EV_IRQn, .EV_PreemptPriority = 4, .EV_SubPriority = 0, .ER_IRQn = I2C2_ER_IRQn,
                                     .ER_PreemptPriority = 3, .ER_SubPriority = 0, .I2C_ADDR_MODE = I2C_ADDR_MODE_7BIT
                                    },
                      .rxBuf = {.size = 0, .count = 0, .dataReadFlag = 0, .pData = {0}},
                      .txBuf = {.size = 0, .count = 0, .dataReadFlag = 0, .pData = {0}},
                      .watchDog = MSP_WATCHDOGCOUNT, .state = MSP_I2C_STATE_RESET,
                      .I2C_EV_irqHandle = MSP_I2C_EV_IRQHandler, .I2C_ER_irqHandle = MSP_I2C_ER_IRQHandler,
                      .MasterI2C_Read = MSP_MasterI2C_Read, .MasterI2C_Write = MSP_MasterI2C_Write
                     };

static uint8_t sMaster_Error_Count = 0;  					/*I2C主机错误计数*/
static uint8_t sMaster_Read_flg = 0;						/*I2C主机接收数据标志�?为接收，0为发�?/
static uint8_t sMaster_trans_direct = 0;  					/*I2C主机传输方向�?为主机接收，0为主机发�?/
static uint8_t sSlaveAddr = 0;								/*I2C做主机时，目标从机地址*/
static __IO uint32_t MSP_I2C_timeout = MSP_I2C_LONG_TIME;	/*I2C2超时时长*/

tI2CBuffer_t gI2C_Recv_Buf[MSP_I2C_QUELEN];				/*I2C接收缓存*/
RingBufType   gI2CRecvQueue;								/*I2C接收队列*/

/* ******************************************************************************************************************
 * 静态函数声�?
 * *****************************************************************************************************************/
/*******************************************************************************************************************
 * @name      ：MSP_Reset_I2CGpioAnalog
 * @param     ：I2C_initStruct: [I2C初始化结构体]
 * @return    �?
 * @retval    :
 * @brief     ：设置I2C sclPin以及sdaPin为模拟输入模式，用于重新初始化I2C�?
 * @attention ：函数实现根据芯片做调整
 * @author    ：赵宇涵
 *******************************************************************************************************************/
static void MSP_Reset_I2CGpioAnalog(const tI2CInit_t I2C_initStruct);

/*******************************************************************************************************************
 * @name      ：MSP_I2CRemoveLock
 * @param     ：tI2CInit_t I2C_initStruct
 * @return    �?
 * @retval    :
 * @brief     ：SCL发�?次脉冲解决从机死锁问题，可加入SDA电平检测机�?
 * @attention ：函数实现根据芯片做调整
 * @author    ：赵宇涵
 *******************************************************************************************************************/
static void MSP_I2CRemoveLock(const tI2CInit_t I2C_initStruct);


/*******************************************************************************************************************
 * @name      ：I2C_GPIO_Config
 * @param     ：tI2CInit_t I2C_initStruct: [输入]
 * @return    �?
 * @retval    :
 * @brief     ：I2C_GPIO相关配置
 * @attention ：函数实现根据芯片做调整
 * @author    ：赵宇涵
 *******************************************************************************************************************/
static void MSP_I2CGPIO_Config(const tI2CInit_t I2C_initStruct);


/*******************************************************************************************************************
 * @name      ：MSP_NVIC_SetPriority
 * @param     ：IRQn: [中断类型]
 **			    PreemptPriority: [响应优先级]
 **			    SubPriority: [抢占优先级]
**				cmd：[使能/失能]
 * @return    �?
 * @retval    :
 * @brief     ：设置NVIC中断优先�?
 * @attention ：函数实现根据芯片做调整
 * @author    ：赵宇涵
 *******************************************************************************************************************/
static void MSP_NVIC_SetPriority(const IRQn_Type IRQn, const uint32_t PreemptPriority, \
                                 const uint32_t SubPriority, const FunctionalState cmd);


/*******************************************************************************************************************
 * @name      ：MSP_I2CMode_Config
 * @param     ：I2C_initStruct: [I2C初始化结构体]
 * @return    �?
 * @retval    :
 * @brief     ：I2C模式配置
 * @attention ：函数实现根据芯片做调整
 * @author    ：赵宇涵
 *******************************************************************************************************************/
static void MSP_I2CMode_Config(const tI2CInit_t I2C_initStruct);

/*******************************************************************************************************************
 * @name      ：MSP_I2CRCC_Config
 * @param     ：I2C_initStruct: [I2C初始化结构体]
 * @return    �?
 * @retval    :
 * @brief     ：I2C模板时钟使能
 * @attention ：函数实现根据芯片做调整
 * @author    ：赵宇涵
 *******************************************************************************************************************/
static void MSP_I2CRCC_Config(const tI2CInit_t I2C_initStruct);

/*******************************************************************************************************************
 * @name      ：MSP_I2C_Send
 * @param     ：I2C: [I2C模块]
 * @return    �?
 * @retval    :
 * @brief     ：I2C发送实现函�?
 * @attention ：函数实现根据芯片做调整
 * @author    ：赵宇涵
 *******************************************************************************************************************/
static uint8_t MSP_I2C_Send(tI2CModule_t* I2C);

/*******************************************************************************************************************
 * @name      ：MSP_I2C_Recv
 * @param     ：I2C: [I2C模块]
 * @return    �?
 * @retval    :
 * @brief     ：I2C接收实现函数
 * @attention ：函数实现根据芯片做调整
 * @author    ：赵宇涵
 *******************************************************************************************************************/
static uint8_t MSP_I2C_Recv(tI2CModule_t* I2C);

/*******************************************************************************************************************
 * @name      ：MSP_I2CAckEn
 * @param     ：I2Cx: [I2C初始化模块]
 * @return    �?
 * @retval    :
 * @brief     ：使能ACK信号
 * @attention ：函数实现根据芯片做调整
 * @author    ：赵宇涵
 *******************************************************************************************************************/
static uint8_t MSP_I2CAckEn(tI2CInit_t I2Cx);

/*******************************************************************************************************************
 * @name      ：MSP_I2CStart
 * @param     ：I2Cx: [I2C初始化模块]
 * @return    �?
 * @retval    :
 * @brief     ：主机发送起始信�?
 * @attention ：函数实现根据芯片做调整
 * @author    ：赵宇涵
 *******************************************************************************************************************/
static uint8_t MSP_I2CStart(tI2CInit_t I2Cx);

/*******************************************************************************************************************
 * @name      ：MSP_I2CSendDevAddr
 * @param     ：I2Cx: [I2C模块]
**			 devAddr: [从机地址]
**			 direction: [发�?接收]
 * @return    �?
 * @retval    :
 * @brief     ：发送从机地址
 * @attention ：函数实现根据芯片做调整
 * @author    ：赵宇涵
 *******************************************************************************************************************/
static uint8_t MSP_I2CSendDevAddr(tI2CInit_t I2Cx, u8 devAddr, u8 direction);

/*******************************************************************************************************************
 * @name      ：MSP_I2CSendData
 * @param     ：I2Cx: [I2C初始化模块]
**			 pData: [数据]
**			 dataLen: [数据字节长度]
 * @return    �?
 * @retval    :
 * @brief     ：发送数�?
 * @attention ：函数实现根据芯片做调整
 * @author    ：赵宇涵
 *******************************************************************************************************************/
static uint8_t MSP_I2CSendData(tI2CInit_t I2Cx, u8 *pData, u8 dataLen);

/*******************************************************************************************************************
 * @name      ：MSP_I2CRecvData
 * @param     ：I2Cx: [I2C初始化模块]
**			 pData: [数据]
**			 dataLen: [数据字节长度]
 * @return    �?
 * @retval    :
 * @brief     ：接收数�?
 * @attention ：函数实现根据芯片做调整
 * @author    ：赵宇涵
 *******************************************************************************************************************/
static uint8_t MSP_I2CRecvData(tI2CInit_t I2Cx, u8 *pData, u8 dataLen);

/*******************************************************************************************************************
 * @name      ：MSP_I2CStop
 * @param     ：I2Cx: [输入/出]
 * @return    �?
 * @retval    :
 * @brief     ：发送结束信�?
 * @attention ：函数实现根据芯片做调整
 * @author    ：赵宇涵
 *******************************************************************************************************************/
static uint8_t MSP_I2CStop(tI2CInit_t I2Cx);

/* ******************************************************************************************************************
 * 公有函数定义
 * *****************************************************************************************************************/

/*******************************************************************************************************************
 * @name      ：MSP_I2CRxTask
 * @param     ：I2C: [I2C模块]
 * @return    �?
 * @retval    :
 * @brief     ：I2C接收处理任务
 * @attention �?ms任务
 * @author    ：赵宇涵
 *******************************************************************************************************************/
void MSP_I2CRxTask(tI2CModule_t* I2C)
{
    tI2CBuffer_t rxBuf = {0};
    if(RB_GetNumOfElements(&gI2CRecvQueue))
    {
        RB_Read(&gI2CRecvQueue, &rxBuf);

//        CommonI2CManage(0, &rxBuf, I2C->txBuf.pData);
    }
}

/*******************************************************************************************************************
 * @name      ：MSP_I2CDeInit
 * @param     ：I2C_initStruct: [I2C初始化结构体]
 * @return    �?
 * @retval    :
 * @brief     ：I2C反初始化函数
 * @attention ：函数实现根据芯片做调整
 * @author    ：赵宇涵
 *******************************************************************************************************************/
void MSP_I2CDeInit(const tI2CInit_t I2C_initStruct)
{
    I2C_DeInit(I2C_initStruct.I2Cx);
    if(I2C_initStruct.ComMode != eMasterPolling)
    {
        MSP_NVIC_SetPriority(I2C_initStruct.EV_IRQn, I2C_initStruct.EV_PreemptPriority, \
                             I2C_initStruct.EV_SubPriority, DISABLE);
        MSP_NVIC_SetPriority(I2C_initStruct.ER_IRQn, I2C_initStruct.ER_PreemptPriority, \
                             I2C_initStruct.ER_SubPriority, DISABLE);
    }
}


/*******************************************************************************************************************
 * @name      ：MSP_I2CInit
 * @param     ：I2C: [I2C模块]
 * @return    �?
 * @retval    :
 * @brief     ：I2C初始化函�?
 * @attention ：函数实现根据芯片做调整
 * @author    ：赵宇涵
 *******************************************************************************************************************/
void MSP_I2CInit(tI2CModule_t* I2C)
{
    uint16_t result = 0;
    MSP_I2CDeInit(I2C->initStruct);
    if(I2C->initStruct.ComMode != eSlaveIrq)
    {
        MSP_I2CRemoveLock(I2C->initStruct);
    }
    else
    {
        memset(gI2C_Recv_Buf, 0, (sizeof(tI2CBuffer_t) * (MSP_I2C_QUELEN)));
        RB_Init(&gI2CRecvQueue, (uint8_t*)gI2C_Recv_Buf, sizeof(tI2CBuffer_t), MSP_I2C_QUELEN);
    }
    MSP_I2CDeInit(I2C->initStruct);
    MSP_I2CRCC_Config(I2C->initStruct);

    if(I2C->initStruct.ComMode != eMasterPolling)
    {
        MSP_NVIC_SetPriority(I2C->initStruct.EV_IRQn, I2C->initStruct.EV_PreemptPriority, \
                             I2C->initStruct.EV_SubPriority, ENABLE);
        MSP_NVIC_SetPriority(I2C->initStruct.ER_IRQn, I2C->initStruct.ER_PreemptPriority, \
                             I2C->initStruct.ER_SubPriority, ENABLE);
        I2C_ConfigInt(I2C->initStruct.I2Cx, I2C_INT_EVENT | I2C_INT_BUF | I2C_INT_ERR, ENABLE);
    }

    MSP_I2CGPIO_Config(I2C->initStruct);
    MSP_I2CMode_Config(I2C->initStruct);
    result = I2C_INT_EVENT | I2C_INT_BUF | I2C_INT_ERR;
    if(((I2C->initStruct.I2Cx->CTRL2 & result) == result) && ((I2C->initStruct.I2Cx->CTRL1 & MSP_I2CEN_ACKEN) == MSP_I2CEN_ACKEN))
    {
        I2C->state = MSP_I2C_STATE_READY;
    }
    else
    {
        I2C->state = MSP_I2C_STATE_RESET;
    }
}


/*******************************************************************************************************************
 * @name      ：MSP_I2CResetTask
 * @param     ：I2C: [I2C模块]
 * @return    �?
 * @retval    :
 * @brief     ：I2C重新初始化函数，置于100-500ms任务皆可
 * @attention ：函数实现根据芯片做调整
 * @author    ：赵宇涵
 *******************************************************************************************************************/
void MSP_I2CResetTask(tI2CModule_t* I2C)
{
    //重新初始化I2C
    if(I2C->state == MSP_I2C_STATE_RESET)
    {
        if(I2C->initStruct.ComMode != eSlaveIrq)
        {
            I2C_GenerateStop(I2C->initStruct.I2Cx, ENABLE);
        }
        I2C_Enable(I2C->initStruct.I2Cx, DISABLE);

        MSP_Reset_I2CGpioAnalog(I2C->initStruct);

        if(I2C->initStruct.I2Cx == I2C2)
        {
            RCC_EnableAPB1PeriphReset(RCC_APB1_PERIPH_I2C2, ENABLE);
            RCC_EnableAPB1PeriphReset(RCC_APB1_PERIPH_I2C2, DISABLE);

            RCC_EnableAPB1PeriphClk(RCC_APB1_PERIPH_I2C2, DISABLE );
            I2C->initStruct.SclGpio->PMODE |= 0x0000000F;
            RCC_EnableAPB2PeriphClk( RCC_APB2_PERIPH_AFIO, DISABLE);
            RCC_EnableAPB2PeriphClk (RCC_APB2_PERIPH_GPIOA, DISABLE );

            RCC_EnableAPB1PeriphReset(RCC_APB1_PERIPH_I2C2, ENABLE);
            RCC_EnableAPB1PeriphReset(RCC_APB1_PERIPH_I2C2, DISABLE);
        }
        else if(I2C->initStruct.I2Cx == I2C1)
        {
            RCC_EnableAPB1PeriphReset(RCC_APB1_PERIPH_I2C1, ENABLE);
            RCC_EnableAPB1PeriphReset(RCC_APB1_PERIPH_I2C1, DISABLE);

            RCC_EnableAPB1PeriphClk(RCC_APB1_PERIPH_I2C1, DISABLE );
            I2C->initStruct.SclGpio->PMODE |= 0x0000000F;
            RCC_EnableAPB2PeriphClk( RCC_APB2_PERIPH_AFIO, DISABLE);
            RCC_EnableAPB2PeriphClk (RCC_APB2_PERIPH_GPIOB, DISABLE );

            RCC_EnableAPB1PeriphReset(RCC_APB1_PERIPH_I2C1, ENABLE);
            RCC_EnableAPB1PeriphReset(RCC_APB1_PERIPH_I2C1, DISABLE);
        }
         MSP_I2CInit(I2C);
//		gI2C_RESET_Times++;
    }
}


/*******************************************************************************************************************
 * @name      ：MSP_I2CDignose
 * @param     ：I2C: [I2C模块]
 * @return    �?
 * @retval    :
 * @brief     ：回检I2C从机状态，防止I2C从机自锁以及时钟延展造成的SCL拉低
 * @attention ：函数实现根据芯片做调整
 * @author    ：赵宇涵
 *******************************************************************************************************************/
void MSP_I2CDignose(tI2CModule_t* I2C)
{
    /*
    static uint8_t I2cErrCnt = 0;

    if((0 == GetCommunicationFlag()) && ((0 == GPIO_ReadInputDataBit(I2C->initStruct.SclGpio, I2C->initStruct.SclPin))
            || (0 == GPIO_ReadInputDataBit(I2C->initStruct.SdaGpio, I2C->initStruct.SdaPin))))
    {
        I2cErrCnt++;
        if(I2cErrCnt >= 10)
        {
			I2cErrCnt = 0;
            I2C->state = MSP_I2C_STATE_RESET;
        }
    }
    else
    {
        I2cErrCnt = 0;
    }
*/
}

/*******************************************************************************************************************
 * @name      ：MSP_I2C_EV_IRQHandler
 * @param     ：I2C: [I2C模块]
 * @return    �?
 * @retval    :
 * @brief     ：I2C事件中断处理函数
 * @attention ：函数实现根据芯片做调整
 * @author    ：赵宇涵
 *******************************************************************************************************************/
void MSP_I2C_EV_IRQHandler(tI2CModule_t* I2C)
{
    uint8_t timeout_flag = 0;
    uint32_t last_event = 0;
//    uint32_t I2CTimeout = MSP_I2C_LONG_TIME;
    static uint16_t I2C2_ErrStatus_Timeout = 1000;
//    uint8_t slaveTimeoutFlag = 0;
	
	MSP_I2C_ReleaseDog(I2C);
	
	if(MSP_OK == MSP_I2C_isDead(I2C))
	{
		I2C_ConfigAck(I2C->initStruct.I2Cx, DISABLE);
		I2C->state = MSP_I2C_STATE_RESET;
		I2C_ConfigInt(I2C->initStruct.I2Cx, I2C_INT_EVENT | I2C_INT_BUF | I2C_INT_ERR, DISABLE);
		return;
	}

    last_event = I2C_GetLastEvent(I2C->initStruct.I2Cx);

    /*主机*/
    if(I2C->initStruct.ComMode == eMasterIrq)
    {
        sMaster_Error_Count = 0;

        //错误处理
        if((last_event & I2C_INT_ARLOST) || (last_event & I2C_INT_BUSERR) || (last_event & I2C_INT_ACKFAIL))
        {
            I2C_Enable(I2C->initStruct.I2Cx, DISABLE);
            I2C_Enable(I2C->initStruct.I2Cx, ENABLE);
            timeout_flag = 1;
        }
        //START信号已发�?发送从机地址
        else if(last_event & I2C_FLAG_STARTBF)
        {
            if (sMaster_trans_direct)     // read
            {
                I2C_SendAddr7bit(I2C->initStruct.I2Cx, sSlaveAddr, I2C_DIRECTION_RECV);
            }
            else // write
            {
                I2C_SendAddr7bit(I2C->initStruct.I2Cx, sSlaveAddr, I2C_DIRECTION_SEND);
            }
        }

        //发送数�?
        else if((last_event & I2C_FLAG_TXDATE))
        {
            if(last_event & I2C_FLAG_ADDRF)
            {
                I2C->state = MSP_I2C_STATE_READY;
            }

            if (I2C->txBuf.count < I2C->txBuf.size)
            {
                I2C_SendData(I2C->initStruct.I2Cx, I2C->txBuf.pData[I2C->txBuf.count++]);
            }

            else if((I2C->txBuf.count == I2C->txBuf.size) && (last_event & I2C_FLAG_BYTEF))  // data send finish
            {
                if(I2C->state == MSP_I2C_STATE_READY)
                {
                    if(sMaster_Read_flg == 0)
                    {
                        I2C_GenerateStop(I2C->initStruct.I2Cx, ENABLE);
                    }
                    else
                    {
                        sMaster_trans_direct = 1;
                        I2C_ConfigAck(I2C->initStruct.I2Cx, ENABLE);   // able I2C2 acknowledgement.
                        I2C_GenerateStart(I2C->initStruct.I2Cx, ENABLE);
                    }
                    I2C->state  = MSP_I2C_STATE_TXFINISH;
                }
            }
        }

        //从机地址已发�?
        else if(last_event & I2C_FLAG_ADDRF)
        {
            I2C->state = MSP_I2C_STATE_READY;
            if(sMaster_trans_direct)
            {
                if (I2C->rxBuf.size == 1)
                {
                    I2C->state = MSP_I2C_STATE_BUSY;
                    I2C_ConfigAck(I2C->initStruct.I2Cx, DISABLE);
                    I2C_GenerateStop(I2C->initStruct.I2Cx, ENABLE);
                }
                else if (I2C->rxBuf.size == 2)
                {
                    I2C->initStruct.I2Cx->CTRL1 |= I2C_NACK_POS_NEXT; /// set ACKPOS
                    I2C_ConfigAck(I2C->initStruct.I2Cx, DISABLE);
                }
            }
        }

        //接收数据
        else if(last_event & I2C_FLAG_RXDATNE)
        {
			if(I2C->rxBuf.count < I2C_TRANSFER_BUF_SIZE)
			{
				I2C->rxBuf.pData[I2C->rxBuf.count++] = I2C_RecvData(I2C->initStruct.I2Cx);
				if (I2C->rxBuf.count == I2C->rxBuf.size - 1)
				{
					I2C_ConfigAck(I2C->initStruct.I2Cx, DISABLE);   // Disable I2C1 acknowledgement.
					if (I2C->state == MSP_I2C_STATE_READY)
					{
						I2C->state = MSP_I2C_STATE_BUSY;
						I2C_GenerateStop(I2C->initStruct.I2Cx, ENABLE); // Send I2C1 STOP Condition.
					}
				}
				else if (I2C->rxBuf.count == I2C->rxBuf.size)
				{
					I2C->state  = MSP_I2C_STATE_RXFINISH;
				}
			}
			else
			{
//                slaveTimeoutFlag = 1;
			}
        }

        //错误处理
        else
        {
            timeout_flag = 1;
        }

        if (timeout_flag)
        {
            if ((I2C2_ErrStatus_Timeout--) == 0)
            {
                I2C_GenerateStop(I2C->initStruct.I2Cx, ENABLE);
                I2C_ConfigAck(I2C->initStruct.I2Cx, DISABLE);
                I2C->state = MSP_I2C_STATE_RESET;
				I2C_ConfigInt(I2C->initStruct.I2Cx, I2C_INT_EVENT | I2C_INT_BUF | I2C_INT_ERR, DISABLE);
            }
        }
        else
        {
            I2C2_ErrStatus_Timeout = 1000;
        }
    }
#if 0
    /*从机*/
    else if(I2C->initStruct.ComMode == eSlaveIrq)
    {
        //收到restart信号
        if((last_event & I2C_FLAG_TXDATE) && (last_event & I2C_FLAG_ADDRF))
        {
            I2C->txBuf.count = 0;
            memset(I2C->txBuf.pData, 0, sizeof(I2C->txBuf.pData));
            I2C->rxBuf.pData[I2C->rxBuf.count++] = (uint8_t)(I2C->initStruct.SlaveModeAddr + 1);
            I2C->rxBuf.dataReadFlag = 1;
            CommonI2CManage(0, &I2C->rxBuf, I2C->txBuf.pData);		/*I2C接收处理函数*/
        }

        //收到start信号
        else if(last_event & I2C_FLAG_ADDRF)
        {
            memset(&I2C->rxBuf, 0, sizeof(I2C->rxBuf));
            I2C->rxBuf.pData[I2C->rxBuf.count++] = (uint8_t)I2C->initStruct.SlaveModeAddr;
        }


        //接收数据
        else if(last_event & I2C_FLAG_RXDATNE)
        {
            if(I2C->rxBuf.count < I2C_TRANSFER_BUF_SIZE)
            {
                I2C->rxBuf.pData[I2C->rxBuf.count++] = I2C->initStruct.I2Cx->DAT;
            }
            else
            {
                slaveTimeoutFlag = 1;
            }
        }

        //发送数�?
        else if(last_event & I2C_FLAG_TXDATE)
        {
            I2C->initStruct.I2Cx->DAT = I2C->txBuf.pData[I2C->txBuf.count++];
        }

        //STOP信号
        else if(last_event & I2C_FLAG_STOPF)
        {
            RB_Write(&gI2CRecvQueue, &I2C->rxBuf);		/*将接收到的数据入�?/
            I2C_Enable(I2C->initStruct.I2Cx, ENABLE);
        }

        //错误处理
        else
        {
            slaveTimeoutFlag = 1;
        }
        if (slaveTimeoutFlag)
        {
            if ((I2CTimeout--) == 0)
            {
                I2C_ConfigAck(I2C->initStruct.I2Cx, DISABLE);
                I2C->state = MSP_I2C_STATE_RESET;
				I2C_ConfigInt(I2C->initStruct.I2Cx, I2C_INT_EVENT | I2C_INT_BUF | I2C_INT_ERR, DISABLE);
            }
        }
        else
        {
            I2CTimeout = MSP_I2C_LONG_TIME;
        }
    }
#endif
}


/*******************************************************************************************************************
 * @name      ：MSP_I2C_ER_IRQHandler
 * @param     ：I2C: [I2C模块]
 * @return    �?
 * @retval    :
 * @brief     ：I2C错误处理函数
 * @attention ：函数实现根据芯片做调整
 * @author    ：赵宇涵
 *******************************************************************************************************************/
void MSP_I2C_ER_IRQHandler(tI2CModule_t* I2C)
{
	MSP_I2C_ReleaseDog(I2C);
	
	if(MSP_OK == MSP_I2C_isDead(I2C))
	{
        I2C_ConfigAck(I2C->initStruct.I2Cx, DISABLE);
		I2C->state = MSP_I2C_STATE_RESET;
		I2C_ConfigInt(I2C->initStruct.I2Cx, I2C_INT_EVENT | I2C_INT_BUF | I2C_INT_ERR, DISABLE);
		return;
	}
    /*主机*/
    if(I2C->initStruct.ComMode == eMasterIrq)
    {
        I2C_GetLastEvent(I2C->initStruct.I2Cx);
        sMaster_Error_Count++;
        if(sMaster_Error_Count >= 100)
        {
            I2C_GenerateStop(I2C->initStruct.I2Cx, ENABLE);
            sMaster_Error_Count = 0;
            I2C_ConfigAck(I2C->initStruct.I2Cx, DISABLE);
            I2C->state = MSP_I2C_STATE_RESET;
			I2C_ConfigInt(I2C->initStruct.I2Cx, I2C_INT_EVENT | I2C_INT_BUF | I2C_INT_ERR, DISABLE);
        }
    }
#if 0
    /*从机*/
    else if(I2C->initStruct.ComMode == eSlaveIrq)
    {
        uint32_t last_event;
        static uint16_t Slave_Error_Count = 0;

        last_event = I2C_GetLastEvent(I2C->initStruct.I2Cx);
        if(last_event & I2C_FLAG_ACKFAIL)
        {
            I2C_ClrFlag(I2C->initStruct.I2Cx, I2C_FLAG_ACKFAIL);
            if(I2C->rxBuf.count != 0)  //slave send the last data and recv NACK
            {
                Slave_Error_Count = 0;
            }
            else
            {
                Slave_Error_Count++;
            }
        }
        else
        {
            Slave_Error_Count++;
        }
		
        if(Slave_Error_Count >= 100)
        {
            Slave_Error_Count = 0;
            I2C_ConfigAck(I2C->initStruct.I2Cx, DISABLE);
            I2C->state = MSP_I2C_STATE_RESET;
			I2C_ConfigInt(I2C->initStruct.I2Cx, I2C_INT_EVENT | I2C_INT_BUF | I2C_INT_ERR, DISABLE);
        }
    }
#endif
}


/*******************************************************************************************************************
 * @name      ：MSP_MasterI2C_Read
* @param     ：DevAddr: [从机地址]
**			 MemAddr: [寄存器地址]
**			 MemAddrLen: [寄存器长度]
**			 RecvData: [接收buf]
**			 DataLen: [接收字节数]
**			 I2C: [I2C模块]
 * @return    ：MSP_OK：读取成功； MSP_ERROR：读取失败；MSP_TIMEOUT：读取超�?
 * @retval    :
 * @brief     ：I2C主机读取函数
 * @attention �?
 * @author    ：赵宇涵
 *******************************************************************************************************************/
uint8_t MSP_MasterI2C_Read(uint8_t DevAddr, uint16_t MemAddr, uint8_t MemAddrLen, uint8_t* RecvData, uint8_t DataLen, tI2CModule_t* I2C)
{
    uint8_t result = MSP_OK;
    static uint8_t errCnt = 0;
    if(I2C->initStruct.I2Cx == NULL)
    {
        result = MSP_ERROR;
        return result;
    }

    if(I2C->initStruct.ComMode == eMasterIrq)
    {
        sMaster_Read_flg = 1;
        I2C->rxBuf.count = 0;
        I2C->rxBuf.size = DataLen;
        I2C->txBuf.size = MemAddrLen;
        I2C->txBuf.count = 0;
        memcpy(I2C->txBuf.pData, (uint8_t*)&MemAddr, MemAddrLen);
        sSlaveAddr = DevAddr;
        I2C2->CTRL1 &= ~I2C_NACK_POS_NEXT;											//关闭两字节接收，国民独有

        result = MSP_I2C_Send(I2C);
        if((result == MSP_OK) || (I2C->state != MSP_I2C_STATE_RESET))
        {
            I2C->state = MSP_I2C_STATE_READY;
        }

        if(result == MSP_OK)
        {
            result = MSP_I2C_Recv(I2C);
            if((result == MSP_OK) || (I2C->state != MSP_I2C_STATE_RESET))
            {
                I2C->state = MSP_I2C_STATE_READY;
            }
        }

        if(result == MSP_OK)
        {
            memcpy(RecvData, I2C->rxBuf.pData, DataLen);
        }
    }
    else if(I2C->initStruct.ComMode == eMasterPolling)
    {
        BSP_ENTER_CRITICAL();
        result |= MSP_I2CAckEn(I2C->initStruct);                                       //使能应答
        I2C->initStruct.I2Cx->CTRL1 &= ~0x0800;											//关闭两字节接�?
        result |= MSP_I2CStart(I2C->initStruct);                                       //起始信号
        result |= MSP_I2CSendDevAddr(I2C->initStruct, DevAddr, I2C_DIRECTION_SEND);    //发送写设备地址
        result |= MSP_I2CSendData(I2C->initStruct, (u8*)&MemAddr, MemAddrLen);         //发送内存地址
        result |= MSP_I2CStart(I2C->initStruct);                                       //重发起始信号
        result |= MSP_I2CSendDevAddr(I2C->initStruct, DevAddr, I2C_DIRECTION_RECV);    //发送读设备地址
        result |= MSP_I2CRecvData(I2C->initStruct, RecvData, DataLen);                 //读数�?
        BSP_EXIT_CRITICAL();

    }

    if(result != MSP_OK)
    {
        errCnt++;
    }
    else
    {
        errCnt = 0;
    }

    if(errCnt >= 3)
    {
        I2C->state = MSP_I2C_STATE_RESET;
        errCnt = 0;
    }
    return result;
}


/*******************************************************************************************************************
 * @name      ：MSP_MasterI2C_Write
* @param     ：DevAddr: [从机地址]
**			 MemAddr: [寄存器地址]
**			 MemAddrLen: [寄存器长度]
**			 TransmitData: [传输数据]
**			 DataLen: [传输数据长度]
**			 I2C: [I2C模块]
 * @return    ：MSP_OK：读取成功； MSP_ERROR：读取失败；MSP_TIMEOUT：读取超�?
 * @retval    :
 * @brief     ：I2C主机发送函�?
 * @attention �?
 * @author    ：赵宇涵
 *******************************************************************************************************************/
uint8_t MSP_MasterI2C_Write(uint8_t DevAddr, uint16_t MemAddr, uint8_t MemAddrLen, uint8_t * TransmitData, uint8_t DataLen, tI2CModule_t* I2C)
{
    uint8_t result = MSP_OK;
    static uint8_t errCnt = 0;

    if(I2C->initStruct.I2Cx == NULL)
    {
        result = MSP_ERROR;
        return result;
    }

    if(I2C->initStruct.ComMode == eMasterIrq)
    {
        sMaster_Read_flg = 0;
        I2C->txBuf.size = MemAddrLen + DataLen;
        I2C->txBuf.count = 0;
        sSlaveAddr = DevAddr;
        memcpy(I2C->txBuf.pData, (uint8_t*)&MemAddr, MemAddrLen);
        memcpy(&I2C->txBuf.pData[MemAddrLen], TransmitData, DataLen);

        result = MSP_I2C_Send(I2C);
        if((result == MSP_OK) || (I2C->state != MSP_I2C_STATE_RESET))
        {
            I2C->state = MSP_I2C_STATE_READY;
        }
    }
    else if(I2C->initStruct.ComMode == eMasterPolling)
    {
        BSP_ENTER_CRITICAL();
        result |= MSP_I2CAckEn(I2C->initStruct);                                       //使能应答
        result |= MSP_I2CStart(I2C->initStruct);                                       //起始信号
        result |= MSP_I2CSendDevAddr(I2C->initStruct, DevAddr, I2C_DIRECTION_SEND);    //发送写设备地址
        result |= MSP_I2CSendData(I2C->initStruct, (u8*)&MemAddr, MemAddrLen);         //发送内存地址
        result |= MSP_I2CSendData(I2C->initStruct, TransmitData, DataLen);             //写数�?
        result |= MSP_I2CStop(I2C->initStruct);                                        //结束信号
        BSP_EXIT_CRITICAL();
    }

    if(result != MSP_OK)
    {
        errCnt++;
    }
    else
    {
        errCnt = 0;
    }

    if(errCnt >= 3)
    {
        I2C->state = MSP_I2C_STATE_RESET;
        errCnt = 0;
    }
    return result;
}

/*******************************************************************************************************************
 * @name      ：MSP_I2C_EXTI_Config
 * @param     ：cmd: [ENABLE or DISABLE]
**			 I2C_Init: [I2C初始化结构体]
 * @return    �?
 * @retval    :
 * @brief     ：将I2C SDA引脚配置为中断模式，用以休眠唤醒
 * @attention ：函数实现根据芯片做调整
 * @author    ：赵宇涵
 *******************************************************************************************************************/

void MSP_I2C_EXTI_Config(FunctionalState cmd, const tI2CInit_t I2C_Init)
{
    GPIO_InitType GPIO_InitStructure;
    EXTI_InitType EXTI_InitStructure;
    NVIC_InitType NVIC_InitStructure;

    if(cmd)
    {
        MSP_I2CDeInit(I2C_Init);
//		I2C_EXTI_wakeup = 0;
    }

    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOB | RCC_APB2_PERIPH_AFIO, cmd);

    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = I2C_Init.SdaPin;
    GPIO_InitStructure.GPIO_Pull  = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(I2C_Init.SdaGpio, &GPIO_InitStructure);

    GPIO_ConfigEXTILine(GPIOB_PORT_SOURCE, GPIO_PIN_SOURCE9);

    EXTI_ClrITPendBit(EXTI_LINE9);
    EXTI_InitStructure.EXTI_Line = EXTI_LINE9;
    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
    EXTI_InitStructure.EXTI_LineCmd = cmd;
    EXTI_InitPeripheral(&EXTI_InitStructure);

    NVIC_InitStructure.NVIC_IRQChannel                   = EXTI9_5_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 0x0;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = cmd;
    NVIC_Init(&NVIC_InitStructure);
}

/******************************************************************************************************************* 
 * @name      ：MSP_I2C_FeedDog
 * @param     ：None
 * @return    �?
 * @retval    :
 * @brief     ：I2C专属看门狗喂�?
 * @attention �?
 * @author    ：赵宇涵
 *******************************************************************************************************************/ 
void MSP_I2C_FeedDog(tI2CModule_t* I2C)
{
	I2C->watchDog = MSP_WATCHDOGCOUNT;
}


/******************************************************************************************************************* 
 * @name      ：MSP_I2C_isDead
 * @param     ：I2C: [输入/出] 
 * @return    �?
 * @retval    :
 * @brief     ：判断是否I2C已死
 * @attention �?
 * @author    ：赵宇涵
 *******************************************************************************************************************/ 
eMSPStatus_t MSP_I2C_isDead(tI2CModule_t* I2C)
{
	if(I2C->watchDog == 0)
	{
		return MSP_OK;
	}
	else
	{
		return MSP_ERROR;
	}
}

/******************************************************************************************************************* 
 * @name      ：MSP_I2C_ReleaseDog
 * @param     ：None
 * @return    �?
 * @retval    :
 * @brief     ：I2C专属看门狗释�?
 * @attention �?
 * @author    ：赵宇涵
 *******************************************************************************************************************/ 
void MSP_I2C_ReleaseDog(tI2CModule_t* I2C)
{
	if(I2C->watchDog != 0)
	{
		I2C->watchDog--;
	}
}

/* ******************************************************************************************************************
 * 静态函数定�?
 * *****************************************************************************************************************/

/*******************************************************************************************************************
 * @name      ：MSP_Reset_I2CGpioAnalog
 * @param     ：I2C_initStruct: [I2C初始化结构体]
 * @return    �?
 * @retval    :
 * @brief     ：设置I2C sclPin以及sdaPin为模拟输入模式，用于重新初始化I2C�?
 * @attention ：函数实现根据芯片做调整
 * @author    ：赵宇涵
 *******************************************************************************************************************/
static void MSP_Reset_I2CGpioAnalog(const tI2CInit_t I2C_initStruct)
{
    GPIO_InitType GPIO_InitStructure;

    GPIO_InitStruct(&GPIO_InitStructure);

    GPIO_InitStructure.Pin = I2C_initStruct.SclPin | I2C_initStruct.SdaPin;
    GPIO_InitStructure.GPIO_Pull = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Analog;
    GPIO_InitStructure.GPIO_Slew_Rate = GPIO_Slew_Rate_Low;

    GPIO_InitPeripheral(I2C_initStruct.SclGpio, &GPIO_InitStructure);
}


/*******************************************************************************************************************
 * @name      ：MSP_I2CRemoveLock
 * @param     ：I2C_initStruct[I2C初始化结构体]
 * @return    �?
 * @retval    :
 * @brief     ：SCL发�?次脉冲解决从机死锁问题，可加入SCL电平检测机�?
 * @attention ：函数实现根据芯片做调整
 * @author    ：赵宇涵
 *******************************************************************************************************************/
static void MSP_I2CRemoveLock(const tI2CInit_t I2C_initStruct)
{
    GPIO_InitType GPIO_InitStructure;
    GPIO_InitStruct(&GPIO_InitStructure);

    GPIO_InitStructure.Pin = I2C_initStruct.SclPin;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Alternate = GPIO_NO_AF;//(u32)GPIOInitInfo[gpioIndex].Af;
    GPIO_InitPeripheral(I2C_initStruct.SclGpio, &GPIO_InitStructure);

    DELAY(1000);

    for(uint8_t k = 0; k < 9; k++)
    {
        GPIO_WriteBit(I2C_initStruct.SclGpio, I2C_initStruct.SclPin, Bit_RESET);
        DELAY(20);
        GPIO_WriteBit(I2C_initStruct.SclGpio, I2C_initStruct.SclPin, Bit_SET);
        DELAY(20);
    }
}


/*******************************************************************************************************************
 * @name      ：I2C_GPIO_Config
 * @param     ：I2C_initStruct: [I2C初始化结构体]
 * @return    �?
 * @retval    :
 * @brief     ：I2C_GPIO相关配置
 * @attention ：函数实现根据芯片做调整
 * @author    ：赵宇涵
 *******************************************************************************************************************/
static void MSP_I2CGPIO_Config(const tI2CInit_t I2C_initStruct)
{
//    GPIO_InitType GPIO_InitStructure;

//    GPIO_InitStruct(&GPIO_InitStructure);
//    GPIO_InitStructure.Pin        = I2C_initStruct.SclPin;
//    GPIO_InitStructure.GPIO_Slew_Rate = GPIO_Slew_Rate_High;
//    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF_OD;
//    GPIO_InitStructure.GPIO_Alternate = I2C_initStruct.SclAf;
//    GPIO_InitStructure.GPIO_Pull = GPIO_Pull_Up;
//    GPIO_InitPeripheral(I2C_initStruct.SclGpio, &GPIO_InitStructure);

//    GPIO_InitStructure.Pin        = I2C_initStruct.SdaPin;
//    GPIO_InitStructure.GPIO_Slew_Rate = GPIO_Slew_Rate_High;
//    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF_OD;
//    GPIO_InitStructure.GPIO_Alternate = I2C_initStruct.SdaAf;
//    GPIO_InitStructure.GPIO_Pull = GPIO_Pull_Up;
//    GPIO_InitPeripheral(I2C_initStruct.SdaGpio, &GPIO_InitStructure);
    
    
    GPIO_InitType GPIO_InitStructure;

    GPIO_InitStruct(&GPIO_InitStructure);
	
    GPIO_InitStructure.Pin = I2C_initStruct.SclPin;
    GPIO_InitStructure.GPIO_Pull = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Slew_Rate = GPIO_Slew_Rate_High;
    GPIO_InitPeripheral(I2C_initStruct.SclGpio, &GPIO_InitStructure);

    GPIO_InitStructure.Pin = I2C_initStruct.SdaPin;
    GPIO_InitStructure.GPIO_Pull = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Slew_Rate = GPIO_Slew_Rate_High;
    GPIO_InitPeripheral(I2C_initStruct.SdaGpio, &GPIO_InitStructure);

    /*
        这里需要注�?!!!
        由于BQ芯片的I2C总线有可能会自己锁死,因此需要MCU拉低数据和时钟线,
        使其能够总线复位恢复通信.
        也能产生停止信号，清除MCU的BUSY标志�?
    */
    GPIO_WriteBit(I2C_initStruct.SclGpio, I2C_initStruct.SclPin, Bit_RESET);// 推挽输出低电�?
    GPIO_WriteBit(I2C_initStruct.SdaGpio, I2C_initStruct.SdaPin, Bit_RESET);
    
    DELAY(1000);//500us延时
    
    GPIO_InitStructure.Pin        = I2C_initStruct.SclPin;
    GPIO_InitStructure.GPIO_Slew_Rate = GPIO_Slew_Rate_High;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF_OD;
    GPIO_InitStructure.GPIO_Alternate = I2C_initStruct.SclAf;
    GPIO_InitStructure.GPIO_Pull = GPIO_Pull_Up;
    GPIO_InitPeripheral(I2C_initStruct.SclGpio, &GPIO_InitStructure);

    GPIO_InitStructure.Pin        = I2C_initStruct.SdaPin;
    GPIO_InitStructure.GPIO_Slew_Rate = GPIO_Slew_Rate_High;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF_OD;
    GPIO_InitStructure.GPIO_Alternate = I2C_initStruct.SdaAf;
    GPIO_InitStructure.GPIO_Pull = GPIO_Pull_Up;
    GPIO_InitPeripheral(I2C_initStruct.SdaGpio, &GPIO_InitStructure);
}


/*******************************************************************************************************************
 * @name      ：MSP_I2CMode_Config
 * @param     ：I2C_initStruct: [I2C初始化结构体]
 * @return    �?
 * @retval    :
 * @brief     ：I2C模式配置
 * @attention ：函数实现根据芯片做调整
 * @author    ：赵宇涵
 *******************************************************************************************************************/
static void MSP_I2CMode_Config(const tI2CInit_t I2C_initStruct)
{
    I2C_InitType I2C_InitStruct;
    if(I2C_initStruct.ComMode != eSlaveIrq)
    {
        I2C_InitStruct.OwnAddr1 = 0;
        I2C_initStruct.I2Cx->CTRL1 &= ~0x0800;
    }
    else
    {
        I2C_InitStruct.OwnAddr1 = I2C_initStruct.SlaveModeAddr;
    }

    I2C_InitStruct.BusMode     = I2C_BUSMODE_I2C;
    I2C_InitStruct.FmDutyCycle = I2C_FMDUTYCYCLE_2;
    I2C_InitStruct.AckEnable   = I2C_ACKEN;
    I2C_InitStruct.AddrMode    = I2C_initStruct.I2C_ADDR_MODE;
    I2C_InitStruct.ClkSpeed    = I2C_initStruct.BaudRate;

    I2C_Init(I2C_initStruct.I2Cx, &I2C_InitStruct);

    I2C_Enable(I2C_initStruct.I2Cx, ENABLE);
}


/*******************************************************************************************************************
 * @name      ：MSP_NVIC_SetPriority
 * @param     ：IRQn: [中断类型]
 **			    PreemptPriority: [响应优先级]
 **			    SubPriority: [抢占优先级]
 **				cmd：[使能/失能]
 * @return    �?
 * @retval    :
 * @brief     ：设置NVIC中断优先�?
 * @attention ：函数实现根据芯片做调整
 * @author    ：赵宇涵
 *******************************************************************************************************************/
static void MSP_NVIC_SetPriority(const IRQn_Type IRQn, const uint32_t PreemptPriority, \
                                 const uint32_t SubPriority, const FunctionalState cmd)
{
    NVIC_InitType NVIC_InitStructure;

    NVIC_InitStructure.NVIC_IRQChannel                   = IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = PreemptPriority;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = SubPriority;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = cmd;
    NVIC_Init(&NVIC_InitStructure);
}


/*******************************************************************************************************************
 * @name      ：MSP_I2CRCC_Config
 * @param     ：I2C_initStruct: [I2C初始化结构体]
 * @return    �?
 * @retval    :
 * @brief     ：I2C模板时钟使能
 * @attention ：函数实现根据芯片做调整
 * @author    ：赵宇涵
 *******************************************************************************************************************/
static void MSP_I2CRCC_Config(const tI2CInit_t I2C_initStruct)
{
    if(I2C_initStruct.I2Cx == I2C1)
    {
        RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOB, ENABLE);
        RCC_EnableAPB1PeriphClk(RCC_APB1_PERIPH_I2C1, ENABLE);
    }
    else
    {
        RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOA, ENABLE);
        RCC_EnableAPB1PeriphClk(RCC_APB1_PERIPH_I2C2, ENABLE);
    }
    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_AFIO, ENABLE);
}


/*******************************************************************************************************************
 * @name      ：MSP_I2C_Send
 * @param     ：I2C: [I2C模块]
 * @return    �?
 * @retval    :
 * @brief     ：I2C发送实现函�?
 * @attention ：函数实现根据芯片做调整
 * @author    ：赵宇涵
 *******************************************************************************************************************/
static uint8_t MSP_I2C_Send(tI2CModule_t* I2C)
{
    sMaster_trans_direct = 0;

    if(I2C->state == MSP_I2C_STATE_READY)
    {
        I2C->state = MSP_I2C_STATE_BUSY;
        I2C_GenerateStart(I2C->initStruct.I2Cx, ENABLE);
    }

    MSP_I2C_timeout = MSP_I2C_LONG_TIME;
    while (I2C->state != MSP_I2C_STATE_TXFINISH)
    {
        if (((MSP_I2C_timeout--) == 0) || (I2C->state == MSP_I2C_STATE_RESET))
        {
            return MSP_TIMEOUT;
        }
    }

    // master send finish
    if(sMaster_Read_flg == 0)
    {
        MSP_I2C_timeout = MSP_I2C_LONG_TIME;
        while (I2C_GetFlag(I2C->initStruct.I2Cx, I2C_FLAG_BUSY))
        {
            if (((MSP_I2C_timeout--) == 0) || (I2C->state == MSP_I2C_STATE_RESET))
            {
                return MSP_TIMEOUT;
            }
        }
    }

    return MSP_OK;
}


/*******************************************************************************************************************
 * @name      ：MSP_I2C_Recv
 * @param     ：I2C: [I2C模块]
 * @return    �?
 * @retval    :
 * @brief     ：I2C接收实现函数
 * @attention ：函数实现根据芯片做调整
 * @author    ：赵宇涵
 *******************************************************************************************************************/
static uint8_t MSP_I2C_Recv(tI2CModule_t* I2C)
{
    MSP_I2C_timeout = MSP_I2C_LONG_TIME;
    while (I2C->state != MSP_I2C_STATE_RXFINISH)
    {
        if (((MSP_I2C_timeout--) == 0) || (I2C->state == MSP_I2C_STATE_RESET))
        {
            return MSP_TIMEOUT;
        }
    }

    MSP_I2C_timeout = MSP_I2C_LONG_TIME;
    while (I2C_GetFlag(I2C2, I2C_FLAG_BUSY))
    {
        if (((MSP_I2C_timeout--) == 0) || (I2C->state == MSP_I2C_STATE_RESET))
        {
            return MSP_TIMEOUT;
        }
    }
    return MSP_OK;
}




/*主机轮询方式*/
/*******************************************************************************************************************
 * @name      ：MSP_I2CAckEn
 * @param     ：I2Cx: [I2C初始化模块]
 * @return    �?
 * @retval    :
 * @brief     ：使能ACK信号
 * @attention ：函数实现根据芯片做调整
 * @author    ：赵宇涵
 *******************************************************************************************************************/
static uint8_t MSP_I2CAckEn(tI2CInit_t I2Cx)
{
    u32 timeOut;

    I2C_ConfigAck(I2Cx.I2Cx, ENABLE);

    timeOut = MSP_I2C_LONG_TIME;

    while (I2C_GetFlag(I2Cx.I2Cx, I2C_FLAG_BUSY))
    {
        if ((timeOut--) == 0)
        {
            return(MSP_BUSY);
        }
    }
    return(MSP_OK);
}


/*******************************************************************************************************************
 * @name      ：MSP_I2CStart
 * @param     ：I2Cx: [I2C初始化模块]
 * @return    �?
 * @retval    :
 * @brief     ：主机发送起始信�?
 * @attention ：函数实现根据芯片做调整
 * @author    ：赵宇涵
 *******************************************************************************************************************/
static uint8_t MSP_I2CStart(tI2CInit_t I2Cx)
{
    u32 timeOut;

    I2C_GenerateStart(I2Cx.I2Cx, ENABLE);
    timeOut = MSP_I2C_LONG_TIME;

    while (!I2C_CheckEvent(I2Cx.I2Cx, I2C_EVT_MASTER_MODE_FLAG))
    {
        if ((timeOut--) == 0)
        {
            I2C_ConfigAck(I2Cx.I2Cx, DISABLE);
            I2C_GenerateStop(I2Cx.I2Cx, ENABLE);
            return(MSP_TIMEOUT);
        }
    }
    return(MSP_OK);
}


/*******************************************************************************************************************
 * @name      ：MSP_I2CSendDevAddr
 * @param     ：I2Cx: [I2C模块]
**			 devAddr: [从机地址]
**			 direction: [发�?接收]
 * @return    �?
 * @retval    :
 * @brief     ：发送从机地址
 * @attention ：函数实现根据芯片做调整
 * @author    ：赵宇涵
 *******************************************************************************************************************/
static uint8_t MSP_I2CSendDevAddr(tI2CInit_t I2Cx, u8 devAddr, u8 direction)
{
    u32 timeOut = 0;
    u32 evtFlag = 0;

    switch(direction)
    {
    case I2C_DIRECTION_SEND:
        evtFlag = I2C_EVT_MASTER_TXMODE_FLAG;
        break;
    case I2C_DIRECTION_RECV:
        evtFlag = I2C_EVT_MASTER_RXMODE_FLAG;
        break;
    }

    I2C_SendAddr7bit(I2Cx.I2Cx, devAddr, direction);
    timeOut = MSP_I2C_LONG_TIME;
    while (!I2C_CheckEvent(I2Cx.I2Cx, evtFlag))
    {

        if ((timeOut--) == 0)
        {
            I2C_ConfigAck(I2Cx.I2Cx, DISABLE);
            I2C_GenerateStop(I2Cx.I2Cx, ENABLE);
            return(MSP_TIMEOUT);
        }
    }
    return(MSP_OK);
}


/*******************************************************************************************************************
 * @name      ：MSP_I2CSendData
 * @param     ：I2Cx: [I2C初始化模块]
**			 pData: [数据]
**			 dataLen: [数据字节长度]
 * @return    �?
 * @retval    :
 * @brief     ：发送数�?
 * @attention ：函数实现根据芯片做调整
 * @author    ：赵宇涵
 *******************************************************************************************************************/
static uint8_t MSP_I2CSendData(tI2CInit_t I2Cx, u8 *pData, u8 dataLen)
{
    u32 timeOut;

    while (dataLen > 0)
    {
        I2C_SendData(I2Cx.I2Cx, *pData);
        pData++;
        dataLen--;
        timeOut = MSP_I2C_LONG_TIME;
        while (!I2C_CheckEvent(I2Cx.I2Cx, I2C_EVT_MASTER_DATA_SENDED))
        {
            if ((timeOut--) == 0)
            {
                I2C_ConfigAck(I2Cx.I2Cx, DISABLE);
                I2C_GenerateStop(I2Cx.I2Cx, ENABLE);
                return(MSP_TIMEOUT);
            }
        }
    }
    return(MSP_OK);
}


/*******************************************************************************************************************
 * @name      ：MSP_I2CRecvData
 * @param     ：I2Cx: [I2C初始化模块]
**			 pData: [数据]
**			 dataLen: [数据字节长度]
 * @return    �?
 * @retval    :
 * @brief     ：接收数�?
 * @attention ：函数实现根据芯片做调整
 * @author    ：赵宇涵
 *******************************************************************************************************************/
static uint8_t MSP_I2CRecvData(tI2CInit_t I2Cx, u8 *pData, u8 dataLen)
{
    u32 timeOut;

    if (dataLen == 1)
    {
        I2C_ConfigAck(I2Cx.I2Cx, DISABLE);
        (void)(I2Cx.I2Cx->STS1);
        (void)(I2Cx.I2Cx->STS2);
        I2C_GenerateStop(I2Cx.I2Cx, ENABLE);
    }
    else if (dataLen == 2)
    {
        I2Cx.I2Cx->CTRL1 |= 0x0800; /// set POSEN
        (void)(I2Cx.I2Cx->STS1);
        (void)(I2Cx.I2Cx->STS2);
        I2C_ConfigAck(I2Cx.I2Cx, DISABLE);
    }
    else
    {
        (void)(I2Cx.I2Cx->STS1);
        (void)(I2Cx.I2Cx->STS2);
    }


    timeOut = MSP_I2C_LONG_TIME;

    while (dataLen > 0)
    {
        if (dataLen <= 3)
        {
            if (dataLen == 1)
            {
                while (!I2C_GetFlag(I2Cx.I2Cx, I2C_FLAG_RXDATNE))
                {
                    if ((timeOut--) == 0)
                    {
                        I2C_GenerateStop(I2Cx.I2Cx, ENABLE);
                        return(MSP_TIMEOUT);
                    }
                }
                *pData = I2C_RecvData(I2Cx.I2Cx);
                pData++;
                dataLen--;
            }
            else if (dataLen == 2)
            {
                while (!I2C_GetFlag(I2Cx.I2Cx, I2C_FLAG_BYTEF))
                {
                    if ((timeOut--) == 0)
                    {
                        I2C_GenerateStop(I2Cx.I2Cx, ENABLE);
                        return(MSP_TIMEOUT);
                    }
                }
                I2C_GenerateStop(I2Cx.I2Cx, ENABLE);

                *pData = I2C_RecvData(I2Cx.I2Cx);

                pData++;

                dataLen--;
                *pData = I2C_RecvData(I2Cx.I2Cx);
                pData++;
                dataLen--;
            }
            else
            {
                while (!I2C_GetFlag(I2Cx.I2Cx, I2C_FLAG_BYTEF))
                {
                    if ((timeOut--) == 0)
                    {
                        I2C_GenerateStop(I2Cx.I2Cx, ENABLE);
                        return(MSP_TIMEOUT);
                    }
                }
                I2C_ConfigAck(I2Cx.I2Cx, DISABLE);
                *pData = I2C_RecvData(I2Cx.I2Cx);

                pData++;
                dataLen--;

                while (!I2C_GetFlag(I2Cx.I2Cx, I2C_FLAG_BYTEF))
                {
                    if ((timeOut--) == 0)
                    {
                        I2C_GenerateStop(I2Cx.I2Cx, ENABLE);
                        return(MSP_TIMEOUT);
                    }
                }
                I2C_GenerateStop(I2Cx.I2Cx, ENABLE);

                *pData = I2C_RecvData(I2Cx.I2Cx);

                pData++;
                dataLen--;

                *pData = I2C_RecvData(I2Cx.I2Cx);

                pData++;
                dataLen--;

            }
        }
        else
        {
            while (!I2C_CheckEvent(I2Cx.I2Cx, I2C_EVT_MASTER_DATA_RECVD_FLAG))
            {
                if ((timeOut--) == 0)
                {
                    I2C_GenerateStop(I2Cx.I2Cx, ENABLE);
                    return(MSP_TIMEOUT);
                }
            }
            *pData = I2C_RecvData(I2Cx.I2Cx);

            pData++;
            dataLen--;
            if (I2C_GetFlag(I2Cx.I2Cx, I2C_FLAG_BYTEF))
            {
                *pData = I2C_RecvData(I2Cx.I2Cx);

                pData++;
                dataLen--;
            }
        }
    }
    return(MSP_OK);
}


/*******************************************************************************************************************
 * @name      ：MSP_I2CStop
 * @param     ：I2Cx: [输入/出]
 * @return    �?
 * @retval    :
 * @brief     ：发送结束信�?
 * @attention ：函数实现根据芯片做调整
 * @author    ：赵宇涵
 *******************************************************************************************************************/
static uint8_t MSP_I2CStop(tI2CInit_t I2Cx)
{
    I2C_ConfigAck(I2Cx.I2Cx, DISABLE);
    I2C_GenerateStop(I2Cx.I2Cx, ENABLE);
    return MSP_OK;
}


/* ********************************************End of File MSP_HWI2C.c **********************************************/

