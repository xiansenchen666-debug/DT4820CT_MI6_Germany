//=============================================================================
//				           浙江欣动能源科技有限公司
//                          产品研发部-软件部
//-----------------------------------------------------------------------------
/********************************************************************************
* @file
* @author
* @brief
******************************************************************************
* @attention
*
*
*******************************************************************************/
#ifndef  _COMMONUART_H
#define  _COMMONUART_H
//==============================================================================
//包含的头文件
//==============================================================================
#include "CommonHead.h"
//#include "BSPDriverCfg.h"
#include "BSPUart.h"
//==============================================================================
//数据结构声明
//==============================================================================
typedef enum											//串口协议类型
{
    e_BikeBmsUartProtocol = 0,		//电动自行车BMS串口通信协议
    e_ModbusProtocol,				//Modbus通信协议
    e_MeituanProtocol,				//Meituan通信协议
    e_UnDefineProtocol				//未定义的协议
} e_UARTPROTOCOLTYPE;


//通信寄存器 参数
typedef struct
{
    u8     Property;                                       	 //属性(只读/只写//可读可写)
    u8     SignalRegSize;																		 //单个寄存器地址对应的字节大小
    u8*    RegAddr;                                          //寄存器地址
    u8     RegMaxLen;                                        //寄存器最大长度
    void(* pWTrigfun)(void);                                 //写触发函数
    void(* pRTrigfun)(void);                                 //读触发函数
} t_Regist;

//寄存器列表
typedef struct
{
    t_Regist* pRegist;
    u8        RegistNum;
} tRegistList;
//==============================================================================
//输出参数
//==============================================================================

//==============================================================================
//宏定义
//==============================================================================
typedef u8 ( *pTypeGetFrameData) (t_UartBufferTypeDef* ptUartBuffer, void* pFrameData);	//定义输入参数为ptUartBuffer,pFrameData返回值为u8的函数指针类型
typedef u8 ( *pTypeAnalysisData) (void* pFrameData);					//定义输入参数为pFrameData,pAnalysisData返回值为u8的函数指针类型
typedef void ( *pTypePackData) (void* pFrameData, u8* pSendData, u8* pSendDataLen);	//定义输入参数为pAnalysisData,pSendData,pSendDataLen返回值为u8的函数指针类型

#define ADDR_SELF     0x90 //内部通讯协议地址
#define ADDR_MODBUS   110
#define ADDR_MEITUAN  0xAA


#define ADDR_LQ       0x5A

#define READONLY      0
#define WRITEONLY     1
#define READWRITE			2

#define INVAILD_REGIST 0
#define VAILD_REGIST   1

#define READ_CODE    				0x03
#define WRITE_SINGLE_CODE		0x06
#define WRITE_CODE   				0x10

#define LITTLE_ENDIAN	 0
#define BIG_ENDIAN	   1
//=============================================================================
//全局变量声明
//==//==============================================================================
//函数名称: u8 GetCommunicationFlag(void)
//输入参数: void
//输出参数: void
//返回值：TRUE：通讯；FALSE：无通讯
//功能描述: 获取通讯标志
//注意事项:
//==============================================================================
u8 GetCommunicationFlag(void);

//=============================================================================
//接口函数声明
//=============================================================================
//==============================================================================
//函数名称: void CommonUartRxTask(void)
//输入参数:
//输出参数: void
//功能描述: 通用串口数据处理
//注意事项:
//==============================================================================
void CommonUartRxTask(void);
//==============================================================================
//函数名称: void CommonUartManage(e_UartChannelType UartCh, t_UartBufferType *ptUartBuffer)
//输入参数: UartCh:串口通道 ptUartBuffer：串口缓存数组
//输出参数: void
//功能描述: 通用串口数据处理
//注意事项:
//==============================================================================
void CommonUartManage(e_UartChannelType UartCh, t_UartBufferTypeDef *ptUartBuffer);

//==============================================================================
//函数名称: void ExcuteRegistListTrigfun(u8 mode, u8 func, u8* pLen, u8* pData, tRegistList *ptRegistList)
//输入参数:	mode LITTLE_ENDIAN 小端模式 BIG_ENDIAN大端模式 模式转换（STM32为小端模式，当对应通信设备为大端模式，需要进行模式转换）
//				: func 功能码
//				: pLen 返回长度
//				:	pData 返回数据
//				:	ptRegistList 寄存器列表
//输出参数: void
//功能描述: 执行寄存器列表触发函数
//注意事项: 该函数只在串口协议文件里调用
//==============================================================================
void ExcuteRegistListTrigfun(u8 mode, u8 func, u8* pLen, u8* pData, tRegistList *ptRegistList);

//==============================================================================
//函数名称: uvoid ScanCommunicationFlag(void)
//输入参数: void
//输出参数: void
//功能描述: 判断是否有通信
//注意事项: 放入50ms任务中
//==============================================================================
void ScanCommunicationFlag(void);

#endif
