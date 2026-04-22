/************************************** (C) Copyright 2022-2022 De.Power,China. *************************************
 *                                                DE.POWER Co., Ltd                                                 *
 *                                              Product R & D department                                            *
 *                                                Software Department                                               *
 *                                                All Rights Reserved.                                              */
/********************************************************************************************************************
 * @file            MSP_HWI2C.h 
 * @brief           
 * @details         
 * @attention       
 * @author          
 * @version         V1.00
 * @date            2022-08-29
 * @copyright       DE.POWER
 * *****************************************************************************************************************/
 
#ifndef __MSP_HWI2C_H__		
#define __MSP_HWI2C_H__
/* ******************************************************************************************************************
 * 头文�?
 * *****************************************************************************************************************/
#include "n32l40x.h"
 
/* ******************************************************************************************************************
 * 宏定�?
 * *****************************************************************************************************************/
#define I2C_TRANSFER_BUF_SIZE	100		/*I2C传输buf大小*/

#define MSP_LOCK(__HANDLE__)                                           \
                                do{                                        \
                                    if((__HANDLE__)->Lock == MSP_LOCKED)   \
                                    {                                      \
                                       return MSP_BUSY;                    \
                                    }                                      \
                                    else                                   \
                                    {                                      \
                                       (__HANDLE__)->Lock = MSP_LOCKED;    \
                                    }                                      \
       	                          }while (0U)

#define MSP_UNLOCK(__HANDLE__)                                          \
                                  do{                                       \
                                      (__HANDLE__)->Lock = MSP_UNLOCKED;    \
                                    }while (0U)

#define DELAY(__time__)             {__IO u32 __CntDly__ = (__time__); while(__CntDly__--);}
#define MSP_I2CEN_ACKEN		0x401
#define MSP_I2C_LONG_TIME	0X10000
#define MSP_I2C_QUELEN		20
#define MSP_WATCHDOGCOUNT   0X10000
/* ******************************************************************************************************************
 * 数据类型声明（结构体、枚举、联合体�?
 * *****************************************************************************************************************/
 /**
     * @struct    tI2CInit_t
     * @bref      I2C模块初始化参数结构体
     * @details   变量类型因芯片而异
 */
 

typedef enum 
{
	eMasterIrq = (uint8_t)0,			/*主机中断模式*/
	eMasterPolling = (uint8_t)1,		/*主机轮询*/
	eSlaveIrq = (uint8_t)2,				/*从机中断*/
}eI2CComMode_t;

#ifdef NATIONS_I2C

typedef struct I2CInit
{
    I2C_Module* 	I2Cx;						/*I2C模型*/
    GPIO_Module* 	SclGpio;					/*时钟GPIO*/
    GPIO_Module* 	SdaGpio;					/*数据GPIO*/
    uint16_t 		SclPin;						/*时钟引脚*/
    uint16_t 		SdaPin;						/*数据引脚*/
	uint8_t 		SclAf;						/*时钟复用*/
    uint8_t 		SdaAf;						/*数据复用*/
    uint8_t 		SlaveModeAddr;				/*I2C从机模式地址*/
	eI2CComMode_t	ComMode;					/*通信模式*/
    uint32_t 		BaudRate;					/*波特�?/
	IRQn_Type 		EV_IRQn;					/*事中�?/
	uint32_t 		EV_PreemptPriority;			/*事件中断抢占优先�?/
	uint32_t 		EV_SubPriority;				/*事件中断响应优先�?/
	IRQn_Type 		ER_IRQn;					/*错误中断*/
	uint32_t 		ER_PreemptPriority;			/*错误中断抢占优先�?/
	uint32_t 		ER_SubPriority;				/*错误中断响应优先�?/
	uint16_t		I2C_ADDR_MODE;				/*I2C地址长度*/
}tI2CInit_t;

#elif ST_I2C
typedef struct
{
    I2C_Module* 	I2Cx;						/*I2C模型*/
    GPIO_Module* 	SclGpio;					/*时钟GPIO*/
    GPIO_Module* 	SdaGpio;					/*数据GPIO*/
    uint16_t 		SclPin;						/*时钟引脚*/
    uint16_t 		SdaPin;						/*数据引脚*/
	uint8_t 		SclAf;						/*时钟复用*/
    uint8_t 		SdaAf;						/*数据复用*/
    uint8_t 		SlaveModeAddr;				/*I2C从机模式地址*/
	e_I2CComMode	ComMode;					/*通信模式*/
    uint32_t 		BaudRate;					/*波特�?/
	IRQn_Type 		EV_IRQn;					/*事中�?/
	uint32_t 		EV_PreemptPriority;			/*事件中断抢占优先�?/
	uint32_t 		EV_SubPriority;				/*事件中断响应优先�?/
	IRQn_Type 		ER_IRQn;					/*错误中断*/
	uint32_t 		ER_PreemptPriority;			/*错误中断抢占优先�?/
	uint32_t 		ER_SubPriority;				/*错误中断响应优先�?/
	uint16_t		I2C_ADDR_MODE;				/*I2C地址长度*/
}tI2CInit_t;
#else 
typedef struct
{
    I2C_Module* 	I2Cx;						/*I2C模型*/
    GPIO_Module* 	SclGpio;					/*时钟GPIO*/
    GPIO_Module* 	SdaGpio;					/*数据GPIO*/
    uint16_t 		SclPin;						/*时钟引脚*/
    uint16_t 		SdaPin;						/*数据引脚*/
	uint8_t 		SclAf;						/*时钟复用*/
    uint8_t 		SdaAf;						/*数据复用*/
    uint8_t 		SlaveModeAddr;				/*I2C从机模式地址*/
	e_I2CComMode	ComMode;					/*通信模式*/
    uint32_t 		BaudRate;					/*波特�?/
	IRQn_Type 		EV_IRQn;					/*事中�?/
	uint32_t 		EV_PreemptPriority;			/*事件中断抢占优先�?/
	uint32_t 		EV_SubPriority;				/*事件中断响应优先�?/
	IRQn_Type 		ER_IRQn;					/*错误中断*/
	uint32_t 		ER_PreemptPriority;			/*错误中断抢占优先�?/
	uint32_t 		ER_SubPriority;				/*错误中断响应优先�?/
	uint16_t		I2C_ADDR_MODE;				/*I2C地址长度*/
}tI2CInit_t;

#endif


/**
    * @enum     eMSPLock_t
    * @bref     中间层通用互斥�?
    * @details  
*/
typedef enum 
{
  MSP_UNLOCKED = 0x00U,
  MSP_LOCKED   = 0x01  
} eMSPLock_t;


/**
    * @enum    eMSPStatus_t
    * @bref    中间层通用状�? 
    * @details  
*/
typedef enum 
{
  MSP_OK       = 0x00U,	
  MSP_ERROR    = 0x01U,
  MSP_BUSY     = 0x02U,
  MSP_TIMEOUT  = 0x03U
} eMSPStatus_t;


typedef enum
{
  MSP_I2C_STATE_RESET             = 0x00U,   	/*复位状�?/
  MSP_I2C_STATE_READY             = 0x01U,   	/*ready状�?/
  MSP_I2C_STATE_BUSY              = 0x02U,   	/*busy状�?/   
  MSP_I2C_STATE_RXFINISH          = 0x03U,   	/*接收完成*/
  MSP_I2C_STATE_TXFINISH          = 0x04U,      /*发送完�?/
} eI2CState_t;

/**
    * @struct    tI2CBuffer_t 
    * @bref      I2C存取数据结构�?
    * @details   
*/
typedef struct
{
    __IO uint16_t   size;							/*总发�?接收字节�?/
    __IO uint16_t   count;							/*发�?接收字节计数*/
	uint8_t    		dataReadFlag;                   /*0x01:读取从机数据; 0x00:默认*/
    uint8_t    		pData[I2C_TRANSFER_BUF_SIZE];	/*发�?接收buf*/
}tI2CBuffer_t;


/**
    * @struct    tI2CModule_t
    * @bref      I2C�?
    * @details   包括I2C初始化结构体，I2C中断处理函数，I2C收发函数，收发缓存， DMA
*/
typedef struct I2C_Mode
{
	tI2CInit_t     initStruct;																			/*初始化结构体*/
	tI2CBuffer_t   rxBuf;																				/*接收模块*/
	tI2CBuffer_t   txBuf;																				/*发送模�?/
	uint32_t 	watchDog;																				/*I2C看门�?/
	eI2CState_t	state;																				/*I2C当前状�?/
	void	(*I2C_EV_irqHandle) (struct I2C_Mode* I2C);													/*事件中断处理函数*/
	void	(*I2C_ER_irqHandle) (struct I2C_Mode* I2C);													/*错误中断处理函数*/
	uint8_t	(*MasterI2C_Read)   (uint8_t DevAddr, uint16_t MemAddr, uint8_t MemAddrLen, 
											uint8_t* RecvData, uint8_t DataLen, struct I2C_Mode* I2C);	/*主机I2C接收信息*/
	uint8_t	(*MasterI2C_Write)  (uint8_t DevAddr, uint16_t MemAddr, uint8_t MemAddrLen,
											uint8_t* RecvData, uint8_t DataLen, struct I2C_Mode* I2C);	/*主机I2C发送信�?/
}tI2CModule_t;

/* ******************************************************************************************************************
 * 全局变量声明
 * *****************************************************************************************************************/
extern tI2CModule_t gI2C1;
extern tI2CModule_t gI2C2;

/* ******************************************************************************************************************
 * 公有函数声明
 * *****************************************************************************************************************/
/******************************************************************************************************************* 
 * @name      ：MSP_I2CDeInit
 * @param     ：I2C_initStruct: [I2C初始化结构体] 
 * @return    �?
 * @retval    :
 * @brief     ：I2C反初始化函数
 * @attention �?
 * @author    ：赵宇涵
 *******************************************************************************************************************/ 
extern void MSP_I2CDeInit(const tI2CInit_t I2C_initStruct);


/******************************************************************************************************************* 
 * @name      ：MSP_I2CInit
 * @param     ：I2C_initStruct: [I2C初始化结构体] 
 * @return    �?
 * @retval    :
 * @brief     ：I2C初始化函�?
 * @attention �?
 * @author    ：赵宇涵
 *******************************************************************************************************************/ 
extern void MSP_I2CInit(tI2CModule_t* I2C);


/******************************************************************************************************************* 
 * @name      ：MSP_I2C_EV_IRQHandler
 * @param     ：输入：tI2CModule_t* I2C
 * @return    �?
 * @retval    :
 * @brief     ：I2C事件中断处理函数
 * @attention �?
 * @author    ：赵宇涵
 *******************************************************************************************************************/ 
extern void MSP_I2C_EV_IRQHandler(tI2CModule_t* I2C);

/******************************************************************************************************************* 
 * @name      ：MSP_I2C_ER_IRQHandler
 * @param     ：I2C: [I2C模块] 
 * @return    �?
 * @retval    :
 * @brief     ：I2C错误处理函数
 * @attention �?
 * @author    ：赵宇涵
 *******************************************************************************************************************/ 
extern void MSP_I2C_ER_IRQHandler(tI2CModule_t* I2C);

/******************************************************************************************************************* 
 * @name      ：MSP_MasterI2C_Read
* @param     ：DevAddr: [从机地址] 
**			 MemAddr: [寄存器地址] 
**			 MemAddrLen: [寄存器长度] 
**			 RecvData: [接收buf] 
**			 DataLen: [接收字节数] 
**			 I2C: [I2C模块] 
 * @return    �?
 * @retval    :
 * @brief     �?
 * @attention �?
 * @author    ：赵宇涵
 *******************************************************************************************************************/ 
extern uint8_t MSP_MasterI2C_Read(uint8_t DevAddr, uint16_t MemAddr, uint8_t MemAddrLen, uint8_t* RecvData, uint8_t DataLen, tI2CModule_t* I2C);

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
extern uint8_t MSP_MasterI2C_Write(uint8_t DevAddr, uint16_t MemAddr, uint8_t MemAddrLen, uint8_t * TransmitData, uint8_t DataLen, tI2CModule_t* I2C);

/******************************************************************************************************************* 
 * @name      ：MSP_I2CResetTask
 * @param     ：I2C: [I2C模块] 
 * @return    �?
 * @retval    :
 * @brief     ：I2C重新初始化函�?
 * @attention ：函数实现根据芯片做调整
 * @author    ：赵宇涵
 *******************************************************************************************************************/ 
extern void MSP_I2CResetTask(tI2CModule_t* I2C);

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
extern void MSP_I2C_EXTI_Config(FunctionalState cmd, const tI2CInit_t I2C_Init);

/******************************************************************************************************************* 
 * @name      ：MSP_I2CRxTask
 * @param     ：I2C: [I2C模块] 
 * @return    �?
 * @retval    :
 * @brief     ：I2C接收处理任务
 * @attention �?
 * @author    ：赵宇涵
 *******************************************************************************************************************/ 
extern void MSP_I2CRxTask(tI2CModule_t* I2C);
/*******************************************************************************************************************
 * @name      ：MSP_I2CDignose
 * @param     ：I2C: [I2C模块]
 * @return    �?
 * @retval    :
 * @brief     ：回检I2C从机状态，防止I2C从机自锁以及时钟延展造成的SCL拉低
 * @attention ：函数实现根据芯片做调整
 * @author    ：赵宇涵
 *******************************************************************************************************************/
extern void MSP_I2CDignose(tI2CModule_t* I2C);

/******************************************************************************************************************* 
 * @name      ：MSP_I2C_FeedDog
 * @param     ：None
 * @return    �?
 * @retval    :
 * @brief     ：I2C专属看门狗喂�?
 * @attention �?
 * @author    ：赵宇涵
 *******************************************************************************************************************/ 
extern void MSP_I2C_FeedDog(tI2CModule_t* I2C);

/******************************************************************************************************************* 
 * @name      ：MSP_I2C_ReleaseDog
 * @param     ：None
 * @return    �?
 * @retval    :
 * @brief     ：I2C专属看门狗释�?
 * @attention �?
 * @author    ：赵宇涵
 *******************************************************************************************************************/ 
extern void MSP_I2C_ReleaseDog(tI2CModule_t* I2C);

/******************************************************************************************************************* 
 * @name      ：MSP_I2C_isDead
 * @param     ：I2C: [输入/出] 
 * @return    �?
 * @retval    :
 * @brief     ：判断是否I2C已死
 * @attention �?
 * @author    ：赵宇涵
 *******************************************************************************************************************/ 
extern eMSPStatus_t MSP_I2C_isDead(tI2CModule_t* I2C);

#endif
/* ********************************************End of File MSP_HWI2C.h **********************************************/
