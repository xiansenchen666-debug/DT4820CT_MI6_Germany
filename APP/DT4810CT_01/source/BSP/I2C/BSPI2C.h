/********************************************************************************
* @file    BSPI2C.h
* @author  Benjamin Chen
* @brief
******************************************************************************
* @attention
*
*
*******************************************************************************/
#ifndef _BSPI2C_H
#define _BSPI2C_H

#include "BSP.h"
#include "Queue.h"

#define DATA_BUFFER_SIZE  50
#define RECVBUFLEN  20

//I2C通道说明
typedef	enum
{
    eI2C1 = 0,
    eI2C2 = 1,
    eI2CMaxNum
} e_I2CChannelType;

typedef struct
{
    uint8_t  RecvLen;
    uint8_t  DataReadFlag;    //0x01:读取从机数据; 0x00:默认
    uint8_t  RecvData[DATA_BUFFER_SIZE];			//接收Buffer,包含Device addr, protocol type, Register addr, Data,crc16等信息
} BSP_I2CRecvTypeDef;

typedef enum
{
    BSP_I2C_STATE_RESET       		  = 0x0,
    BSP_I2C_STATE_READY       		  = 0x1,
    BSP_I2C_STATE_BUSY         			= 0x2,
    BSP_I2C_STATE_BUSY_TX      			= 0x3,
    BSP_I2C_STATE_BUSY_RX        		= 0x4,
    BSP_I2C_STATE_LISTEN         		= 0x5,
    BSP_I2C_STATE_BUSY_TX_LISTEN  	= 0x6,
    BSP_I2C_STATE_BUSY_RX_LISTEN 		= 0x7,
    BSP_I2C_STATE_ABORT         		= 0x8,
    BSP_I2C_STATE_TIMEOUT       		= 0x9,
    BSP_I2C_STATE_ERROR   			 		= 0xA

} BSP_I2CStateTypeDef;

extern u8 I21_ERR_StatusFlg;		//I2C1通讯错误标志
#if 0
extern u32 IICERREvent ;
extern u32 IICEVEN;
extern u8  IICerrTimes ;
extern u8  IICTimes ;
#endif
extern uint8_t flag_i2c1_slave_error;
extern uint8_t I2CDataReadFlag;
extern uint16_t I2CComErrCnt;
extern RingBufType   QueUnit;
extern BSP_I2CRecvTypeDef RecvUnit;
extern BSP_I2CRecvTypeDef RecvBuf[RECVBUFLEN];
extern uint8_t transmit_buf[DATA_BUFFER_SIZE];

extern BSP_StatusTypeDef BSP_I2CInit(I2C_Module* I2Cx,I2C_InitType* I2C_InitStruct);
extern int BSP_I2C1_Slave_Init(void);
//extern BSP_StatusTypeDef BSP_I2CMenWrite(I2C_Module* I2Cx,u8 DevAddress,u8 MenAddress,u8 *pData,u8 size);
//extern BSP_StatusTypeDef BSP_I2CMenRead(I2C_Module* I2Cx,u8 DevAddress,u8 MenAddress,u8 *pData,u8 size);
extern u8 HWIIC_Read(I2C_Module* I2Cx, u16 SlaveAddress, u8 Command, u8 *ReceiveData, u8 length);
extern u8 HWIIC_Write(I2C_Module* I2Cx, u16 SlaveAddress, u8 Command, u8 *TransmitData, u8 length);
extern u8 HWIIC_Write_NoCRC(I2C_Module* I2Cx, u8 SlaveAddress, u8 Command, u8 *TransmitData, u8 length);
extern void BSP_I2C1DeInit(void);
extern void BSP_I2C2DeInit(void);
extern void BSP_I2C2Init(void);
extern void I2C2Diagnose(void);
extern void I2C_Diagnose(void);
extern void Set_I2C_Slave_Error(void);
extern void Clr_I2C_Slave_Error(void);
extern u8 Get_I2C_Slave_Error(void);
extern void BSP_I2C1Diagnose(void);
extern void IIC_RCCReset(void);
#endif


