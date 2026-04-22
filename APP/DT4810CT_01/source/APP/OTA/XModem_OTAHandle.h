//=======================================Copyright(c)===========================================
//                               欣动能源科技股份有限公司
//                                      产品研发部
//                                      软件部
//--------------------------------------文件信息-----------------------------------------------
//文件名:  XModem_OTAHandle.h
//创建人:  谢皓文
//时  间:
//功  能:	 XModem形式的OTA升级流程
//说  明:  无
//=============================================================================================
#ifndef __XMODEM_OTAHANDLE_H__
#define __XMODEM_OTAHANDLE_H__

#include "stdint.h"
#include "General.h"
#include "BSPFlash.h"
//#define FLASH_PAGE_SIZE          0x800
//=======================================================================================
//宏定义
//=======================================================================================
//XMODEN数据传输常规
#define 	XMODEM_SOH											 (uint8_t)0x01				/*Xmodem SOH包头*/
#define 	XMODEM_EOT											 (uint8_t)0x04				/*Xmodem EOT信息*/
#define 	XMODEM_ACK											 (uint8_t)0x06				/*Xmodem ACK信息*/
#define		XMODEM_NAK											 (uint8_t)0x15				/*Xmodem NAK信息*/
#define 	XMODEM_CAN											 (uint8_t)0x18

//常规
#define     STRING_EQUALITY         0										/*字符串相等标志*/

//长度信息
#define 	XMODEM_OTA_ASCII_MAX_LEN					50									/*ASCII数据最大长度*/
#define 	XMODEM_OTA_DATA_MAX_LEN						150									/*XModem数据最大长度*/
#define 	XMODEM_OTA_VERSION_MAX_LEN				10									/*XModem版本号最大长度*/
#define		XMODEM_OTA_DATA_LEN								128									/*XModem数据固定长度*/
//=======================================================================================
//枚举
//=======================================================================================
/*接收OTA帧类型枚举----------------------------------------------------*/
typedef enum
{
    e_XModemOTAFrameType_ASCII,																	/*ASCII数据*/			//如"get version"
    e_XModemOTAFrameType_FREAME,																/*常规帧数据*/		//XModem数据
} e_XModemOTA_FrameTypeDef;

/*接收信息类型枚举----------------------------------------------------*/
typedef enum
{
    e_XModemOTAAscii_ReadBreakpoint,														/*读断点信息*/															
    e_XModemOTAAscii_GetVersion,																/*获取版本号命令*/
    e_XModemOTAAscii_Active,																		/*激活信号*/
    e_XModemOTAAscii_NVM_Write,																	/*BT发地址信息*/
    e_XModemOTAAscii_Wr_Info,																		/*BT写断点信息*/
    e_XModemOTAAscii_DFU_Verify,																/*BT固件签名认证*/
    e_XModemOTAAscii_EOT,																				/*EOT命令*/
    e_XModemOTAAscii_MaxLength
} e_XModemOTA_AsciiTypeDef;
/*设备类型----------------------------------------------------*/
typedef enum
{
    e_XModemDevice_error,                                                         /*错误设备*/
    e_XModemDevice_meter,                                         /*仪表*/
    e_XModemDevice_BLDC,
    e_XModemDevice_BMS,
} e_XModemDevice_Name;


/*发送信息类型枚举----------------------------------------------------*/
typedef enum
{
    e_XModemOTAReply_OK,																				/*OK*/
    e_XModemOTAReply_Error,																			/*Error*/
    e_XModemOTAReply_ACK,																				/*ACK*/
    e_XModemOTAReply_NAK,																				/*NAK*/
    e_XModemOTAReply_RD_INFO,																		/*读断点信息*/
    e_XModemOTAReply_Version,																		/*追觅测试-读主控版本号*/
    e_XModemOTAReply_Cancel,																		/*升级取消*/
    e_XModemOTAReply_Finish,																		/*升级成功*/
    e_XModemOTAReply_MaxLength
} e_XModemOTA_ReplyTypeDef;

/*升级流程枚举----------------------------------------------------*/
typedef enum
{
    e_XModemOTAStep_ASCII,
    e_XModemOTAStep_Start,
    e_XModemOTAStep_Check,
    e_XModemOTAStep_Underway,
} e_XModemOTA_StepTypeDef;

//=======================================================================================
//结构体
//=======================================================================================
/*OTA报文原始信息--------------------------------------------------*/
typedef struct
{
    uint8_t											head;																						/*头结点*/
    uint8_t											id;																							/*升级包号*/			//从1开始
    uint8_t											agid;																						/*升级包号反码*/	//~id
    uint8_t											data[XMODEM_OTA_DATA_MAX_LEN];									/*升级数据信息*/
    uint8_t											dataLen;																				/*升级数据长度*/
    uint16_t										crc16;																					/*CRC16*/
} t_XModemOTA_FrameInfoTypeDef;

/*OTA报文解析后的信息---------------------------------------------*/
typedef struct
{
    uint8_t                     step;																						/*升级步骤*/
    e_XModemOTA_FrameTypeDef    eXModemOTAFrameType;														/*帧类型*/
    e_XModemOTA_AsciiTypeDef    eXModemOTAAsciiType;														/*ASCII命令数据*/
    e_XModemOTA_ReplyTypeDef    eXModemOTAReplyType;														/*回复信息类型*/
    uint16_t                    firmwareCalcCrc16;															/*用于计算验证的crc16*/
    uint16_t                    currentId;																		/*记录的升级当前Id号*/
    uint16_t                    currentFinishId;																/*当前处理完成ID号*/
    uint16_t                    firmwarePackNum;																/*固件分包数*/
    uint16_t                    currentPackNum;																	/*当前升级时的包数字*/
    uint16_t                    currentFinishPackNum;														/*当前升级完成时的包数字*/
    uint32_t                    firmwareSize;																		/*固件大小*/
    uint16_t                    firmwareCrc16;																	/*固件CRC*/
    uint32_t                    firmwareBinSize;																/* 实际的固件大小 从Check位读取 */
    uint16_t                    firmwareBinCrc16;																/* 实际的固件CRC 从Check位读取 */
    uint8_t                     firmwareVersion[XMODEM_OTA_VERSION_MAX_LEN];		/*固件版本*/
} t_XModemOTA_AnalyInfoTypeDef;

/*OTA写管理结构体------------------------------------------------*/
typedef struct
{
    uint8_t  		buffer[FLASH_PAGE_SIZE];                        /*准备写入的数据*/
//    uint8_t  		buffer[EXFLASH_PAGE_SIZE];                  /*准备写入的数据*/
    uint32_t 		offset;                                     /*当前写入数据的偏移量*/
    uint32_t 		remain;                                     /*当前剩余可写入数据的量*/
    uint32_t 		addr;                                       /*当前写入的位置*/
} t_SectionWriteManage;

/*OTA校验结构体--------------------------------------------------*/
typedef union
{
    uint32_t	crcHandle;
    struct
    {
        uint32_t	reserve:16;
        uint32_t 	crc16:16;
    } bits;
} u_OTACheckCRC;

typedef struct
{
    uint16_t			appCarryFlag;																								/*APP搬运标志*/
    uint16_t 			app1_crc;																										/*app1的crc校验*/
    uint16_t			app2_crc;																										/*app2的crc校验*/
    uint32_t			app1_size;																									/*app1的大小*/
    uint32_t			app2_size;																									/*app2的大小*/
    u_OTACheckCRC	crc;																												/*OTA校验结构体的crc校验*/
} t_OTA_CheckTypeDef;

#define OTA_CHECK_DATA_NUM							sizeof(t_OTA_CheckTypeDef)

#pragma pack(1)
typedef union
{
    uint8_t data[OTA_CHECK_DATA_NUM];												/*实际存储的数据byte*/
    t_OTA_CheckTypeDef tOtaCheckTypeDef;										/*OTA结构体*/
} u_OTA_CheckTypeDef;
#pragma pack()
//extern u8 OTA_Start_Flag ;
//=======================================================================================
//常量声明
//=======================================================================================

//=======================================================================================
//接口函数声明
//=======================================================================================
//=============================================================================
//函数名称: uint8_t XModem_OTAHandle_EnterUpgradProce(void)
//输入参数: void
//输出参数: void
//返回值  : TRUE：任务处理完毕允许发送，FALSE：任务处理失败，拒绝发送
//功能描述:	进入OTA升级流程
//注意事项: void
//=============================================================================
extern uint8_t XModem_OTAHandle_EnterUpgradProce(void);

//=============================================================================
//函数名称: uint8_t XModem_OTAHandle_DataSelect(uint8_t *rxBuffer, uint8_t rxLength)
//输入参数: uint8_t *rxBuffer：接收Buffer的数据
//					uint8_t  rxLength：接收Buffer的长度
//输出参数: void
//返回值  : uint8_t true：是升级数据。false：不是升级数据
//功能描述: 判断数据是否为升级数据
//注意事项: void
//=============================================================================
extern uint8_t XModem_OTAHandle_DataSelect(uint8_t *rxBuffer, uint8_t rxLength);

//=============================================================================
//函数名称: void XModem_OTAHandle_PackSendData(uint8_t* sendBuffer, uint8_t *sendLen)
//输入参数: uint8_t *sendBuffer：发送缓冲区
//					uint8_t	*sendLen：发送缓冲区长度
//输出参数: void
//返回值  : void
//功能描述:	装填OTA回复数据
//注意事项: void
//=============================================================================
extern void XModem_OTAHandle_PackSendData(uint8_t* sendBuffer, uint8_t *sendLen);

//==============================================================================
//函数名称: uint8_t XModem_OTAHandle_GetEnterFlag(void)
//输入参数: void
//输出参数: void
//返回值  : TRUE：处于OTA模式中，FALSE：不处于OTA模式中
//功能描述: 获取OTA进入标志
//注意事项:
//==============================================================================
extern uint8_t XModem_OTAHandle_GetEnterFlag(void);

//==============================================================================
//函数名称: void XModem_OTA_EnterTimeOut(uint32_t time)
//输入参数: uint32_t time 0:(启动解除OTA标志任务)，非0:设置OTA超时时间。
//输出参数: void
//返回值  : TRUE：处于OTA模式中，FALSE：不处于OTA模式中
//功能描述: 设置OTA超时时间，达到超时时间退出升级流程
//注意事项: 放入1s任务调度周期内
//==============================================================================
extern void XModem_OTA_EnterTimeOut(uint32_t time);

//==============================================================================
//函数名称: void XModem_OTAHandle_RestAPPOperation(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 控制OTA成功后的复位操作
//注意事项: 放入1s任务调度周期内
//==============================================================================
extern void XModem_OTAHandle_RestAPPOperation(void);

//==============================================================================
//函数名称: uint8_t XModem_OTAHandle_GetSendC(void)
//输入参数: void
//输出参数: void
//返回值  : TURE：循环发送C。FALSE：不发送C。
//功能描述: 发送C任务
//注意事项: 放入1s任务调度周期内
//==============================================================================
extern uint8_t XModem_OTAHandle_GetSendC(void);

//=============================================================================
//函数名称: uint16_t XModem_OTAHandle_GetBootVersion(void)
//输入参数: void
//输出参数: void
//返回值  : uint16_t Boot版本号
//功能描述:	获取Boot版本号
//注意事项: void
//=============================================================================
extern uint16_t XModem_OTAHandle_GetBootVersion(void);

#endif
