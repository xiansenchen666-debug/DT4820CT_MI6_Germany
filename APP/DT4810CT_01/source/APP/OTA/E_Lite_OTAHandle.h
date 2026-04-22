/************************************** (C) Copyright 2024-2024 De.Power,China. *************************************
 *                                                DE.POWER Co., Ltd                                                 
 *                                                Product R & D department                                            
 *                                                Software Department                                               
 *                                                All Rights Reserved.                                              
 ********************************************************************************************************************
 * @file            E_Lite_OTAHandle.h 
 * @brief           
 * @details         
 * @attention       
 * @author          zibin
 * @version         V1.00
 * @date            2024-04-02
 * @copyright       DE.POWER
 * *****************************************************************************************************************/
#ifndef __E_LITE_OTAHANDLE_H__
#define __E_LITE_OTAHANDLE_H__

#include "stdint.h"
#include "General.h"
#include "BSPFlash.h"

//=======================================================================================
//宏定义
//=======================================================================================
#define FIRMWARE_MAX_SIZE               108544                  /*106K-升级文件最大大小*/


#define Rturn_OTA_RSPONSECODE_OK        1
#define Rturn_OTA_RSPONSECODE_Fault     0
#define EXFLASH_PAGE_SIZE       	    ((uint16_t)0x1000)	    /*外部flash页大小*/
#define ELITE_OTA_DATA_MAX_LEN          249					    /*Elite数据域最大长度*/

#define ELITE_OTA_EraseBlockSize        0x10000					/*升级擦除区域块大小*/
//=======================================================================================
//枚举
//=======================================================================================
/*升级流程枚举----------------------------------------------------*/
typedef enum
{
    e_Elite_OTAStep_Idle,  
    e_Elite_OTAStep_Versions_02,        /*查电池版本*/
    e_Elite_OTAStep_Ready_03,           /*查电池是否就绪*/
    e_Elite_OTAStep_Data_04,            /*升级数据交互*/
    e_Elite_OTAStep_Finish_05,          /*升级完成*/
} e_Elite_OTA_StepTypeDef;

/*报文合法性信息--------------------------------------------------*/
typedef union
{
    uint8_t	MsgLegal;
    struct
    {
        uint8_t LenNoLegal              : 1;    /* Bit0   长度不合法 */
        uint8_t HeadNoLegal             : 1;    /* Bit1   帧头不合法 */
        uint8_t AddrNoLegal             : 1;    /* Bit0   设备号不合法 */
        uint8_t CmdNoLegal              : 1;    /* Bit1   命令字不合法 */
        uint8_t CrcNoLegal              : 1;    /* Bit0   CRC不合法 */
        uint8_t reserv                  : 3;
    } bits;
} u_MsgLegal;
//=======================================================================================
//结构体
//=======================================================================================
/*OTA报文原始信息--------------------------------------------------*/
typedef struct
{
    uint8_t frameHead;                          /*帧头*/
    uint8_t Addr;                               /*设备地址*/
    uint8_t Cmd;                                /*命令码*/
    uint8_t DataLen;                            /*数据域长度*/
    uint8_t Data[ELITE_OTA_DATA_MAX_LEN];       /*数据域*/
    uint8_t Crc16_H;	                        /*Crc16高字节*/
    uint8_t Crc16_L;                            /*Crc16低字节*/
} t_EliteOTA_FrameInfoTypeDef;
/*OTA报文解析后的信息---------------------------------------------*/
typedef struct
{
    uint8_t     Reception_OTA_Msg_Cmd;                  /*接收到报文的对应命令字*/
    uint8_t     Reception_OTA_Msg_DataLen;              /*接收到报文的对应数据域长度*/
    u_MsgLegal  Reception_OTA_Msg_Legal;                /*接收到报文的对应合法信息*/
    uint8_t     Rturn_OTA_Msg_Response_Code;            /*返回结果码*/
    uint32_t    FirmwareSize;                           /*固件大小----注意此值不可接收一帧就清*/
    uint16_t    FirmwareCrc16;	    	                /*固件CRC16----注意此值不可接收一帧就清*/
    uint32_t    AddrOffset;	    	                    /*地址偏移*/
    uint8_t     ReceptionData[ELITE_OTA_DATA_MAX_LEN-4];/*升级报文的数据Data 0x04 */
    uint32_t    CalculatingCrc16;	    	            /*升级中计算的Crc----注意此值不可接收一帧就清*/
    uint32_t    CalculatingFirmwareSize;	    	    /*升级中计算的固件大小---注意此值不可接收一帧就清*/    
    uint8_t     ReceptionDataCrc16Before;               /*升级报文的数据Data写入flash前的Crc16 */
    uint8_t     ReceptionDataCrc16Later;                /*升级报文的数据Data写入flash后的Crc16*/
    uint32_t    Block_Remaining;                        /*升级报文的数据扇区块剩余可写入区域*/
} t_EliteOTA_AnalyInfoTypeDef;

/*OTA写管理结构体------------------------------------------------*/
typedef struct
{
    uint8_t  		buffer[FLASH_PAGE_SIZE];		    /*准备写入的数据*/
    uint32_t 		offset;							    /*当前写入数据的偏移量*/
    uint32_t 		remain;							    /*当前剩余可写入数据的量*/
    uint32_t 		addr;							    /*当前写入的位置*/
} t_SectionWriteManage;

/*OTA校验结构体--------------------------------------------------*/
#pragma pack(1)
typedef struct
{
    uint16_t			appCarryFlag;				    /*APP搬运标志*/
    uint16_t 			app1_crc;					    /*app1的crc校验*/
    uint16_t			app2_crc;					    /*app2的crc校验*/
    uint32_t			app1_size;					    /*app1的大小*/
    uint32_t			app2_size;					    /*app2的大小*/
    uint16_t	        crc;						    /*OTA校验结构体的crc校验*/
} t_OTA_CheckTypeDef;
#pragma pack()

//=======================================================================================
//常量声明
//=======================================================================================

//=======================================================================================
//接口函数声明
//=======================================================================================
//=============================================================================
//函数名称: uint8_t LQ_Elite_OTAHandle_EnterUpgradProce(void)
//输入参数: void
//输出参数: void
//返回值  : TRUE：任务处理完毕允许发送，FALSE：任务处理失败，拒绝发送
//功能描述:	进入OTA升级流程
//注意事项: void
//=============================================================================
extern uint8_t LQ_Elite_OTAHandle_EnterUpgradProce(void);

//=============================================================================
//函数名称: uint8_t LQ_Elite_OTAProtocolJudge(uint8_t *rxBuffer, uint8_t rxLength)
//输入参数: uint8_t *rxBuffer：接收Buffer的数据
//					uint8_t  rxLength：接收Buffer的长度
//输出参数: void
//返回值  : uint8_t true：是升级数据。false：不是升级数据
//功能描述: 判断数据是否为升级数据
//注意事项: void
//=============================================================================
extern uint8_t LQ_Elite_OTAProtocolJudge(uint8_t *rxBuffer, uint8_t rxLength);

//=============================================================================
//函数名称: void LQ_Elite_OTAHandle_PackSendData(uint8_t* sendBuffer, uint8_t *sendLen)
//输入参数: uint8_t *sendBuffer：发送缓冲区
//					uint8_t	*sendLen：发送缓冲区长度
//输出参数: void
//返回值  : void
//功能描述:	装填OTA回复数据
//注意事项: void
//=============================================================================
extern void LQ_Elite_OTAHandle_PackSendData(uint8_t* sendBuffer, uint8_t *sendLen);

//==============================================================================
//函数名称: uint8_t LQ_Elite_OTAHandle_GetEnterFlag(void)
//输入参数: void
//输出参数: void
//返回值  : TRUE：处于OTA模式中，FALSE：不处于OTA模式中
//功能描述: 获取OTA进入标志
//注意事项:
//==============================================================================
extern uint8_t LQ_Elite_OTAHandle_GetEnterFlag(void);

//==============================================================================
//函数名称: void LQ_Elite_OTA_EnterTimeOut(uint32_t time)
//输入参数: uint32_t time 0:(启动解除OTA标志任务)，非0:设置OTA超时时间。
//输出参数: void
//返回值  : TRUE：处于OTA模式中，FALSE：不处于OTA模式中
//功能描述: 设置OTA超时时间，达到超时时间退出升级流程
//注意事项: 放入1s任务调度周期内
//==============================================================================
extern void LQ_Elite_OTA_EnterTimeOut(uint32_t time);

//==============================================================================
//函数名称: void LQ_Elite_OTAHandle_RestAPPOperation(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 控制OTA成功后的复位操作
//注意事项: 放入1s任务调度周期内
//==============================================================================
extern void LQ_Elite_OTAHandle_RestAPPOperation(void);

#endif
