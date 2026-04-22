//==============================================================================
//				           欣旺达电子股份有限公司
//                               研发中心三部
//------------------------------------------------------------------------------
//文件名称: CommonUart.c
//文件标识:
//摘要    : 通用串口模块
//------------------------------------------------------------------------------
//当前版本:	V1.0
//作者    : 谢仲羿
//完成日期:
//------------------------------------------------------------------------------
//取代版本:
//原作者  :
//完成日期:
//==============================================================================

//==============================================================================
//包含的头文件
//==============================================================================
#include <string.h>
#include "BSPUart.h"
#include "CommonHead.h"
#include "CommonUart.h"
#include "CrcLib.h"
#include "BikeBms_UartData.h"
#include "BikeBms_UartDic.h"
#include "Modbus_UartData.h"
#include "Modbus_UartDic.h"
#include "Modbus_UartData.h"
#include "Modbus_UartDic.h"
#include "SSM.h"
#include "Protect.h"
#include "Leqi_UartData.h"
#include "E_Lite_OTAHandle.h"
//==============================================================================
//全局变量定义
//==============================================================================
static u8	CommunicationFlag = FALSE;									//通讯标志，TRUE：有通讯。FALSE：无通讯。
static u8 sProtocolType = 0;											//协议类型
static void*  pFrameData = NULL;		 								//协议数据缓存指针
static pTypeGetFrameData pGetFrameDataFunction = NULL;			        //声明获取串口数据函数指针
static pTypeAnalysisData pAnalysisDataFunction = NULL;			        //声明解析串口数据函数指针
static pTypePackData		 pPackDataFunction = NULL;					//声明打包串口数据寒素指针
static u8 sCntNoCommunication = 0;
//==============================================================================
//静态函数声明
//==============================================================================
//==============================================================================
//函数名称: static u8 JudgeUartProtocol(t_UartBufferTypeDef *ptUartBuffer)
//输入参数: ptUartBuffer：串口缓存数组
//输出参数: TRUE 协议识别成功 FALSE 协议识别失败
//功能描述: 判断串口协议类型
//注意事项: 包含对通信数据偏移的处理
//==============================================================================
static u8 JudgeUartProtocol(t_UartBufferTypeDef *ptUartBuffer);

//==============================================================================
//函数名称: static void ClrCommonUartData(void)
//输入参数: void
//输出参数: void
//功能描述: 清除通用串口数据
//注意事项:
//==============================================================================
static void ClrCommonUartData(void);

//=============================================================================
//函数名称: u8 EndianChange(u8* Destination, u8* Source, u8 Style, u8 Length)
//输入参数: Destination将要转换成的目的数据, Source需要转换的数据, Length表示需要转换的数据长度
//          Style数据类型:2表示word类型、4表示long类型、8表示double long类型，其他无效
//输出参数: void
//返回值  : 发送是否成功，成功:TRUE,失败:FALSE
//功能描述: 将大端模式存储的数据转换成按小端模式的方式装载到目的空间
//注意事项: 输入参数length必须是输入参数Style的整数倍
//=============================================================================
static u8 EndianChange(u8* Destination, u8* Source, u8 Style, u8 Length);

//==============================================================================
//接口函数定义
//==============================================================================
//==============================================================================
//函数名称: void CommonUartInit(void)
//输入参数: void
//输出参数: void
//功能描述: 通用串口数据初始化
//注意事项:
//==============================================================================
void CommonUartInit(void)
{
    ClrCommonUartData();
}
//==============================================================================
//函数名称: u8 GetCommunicationFlag(void)
//输入参数: void
//输出参数: void
//返回值：TRUE：通讯；FALSE：无通讯
//功能描述: 获取通讯标志
//注意事项:
//==============================================================================
u8 GetCommunicationFlag(void)
{
    return CommunicationFlag;
}
//==============================================================================
//函数名称: void CommonUartRxTask(void)
//输入参数:
//输出参数: void
//功能描述: 通用串口数据处理
//注意事项:

//==============================================================================
void CommonUartRxTask(void)
{
    t_UartBufferTypeDef UARTRxBuffer;
    ClrCommonUartData();
    if(UART1_popRxHandle(&UARTRxBuffer))
    {
        CommonUartManage(eUart1,&UARTRxBuffer);
    }
}

//==============================================================================
//函数名称: void CommonUartManage(e_UartChannelType UartCh, t_UartBufferTypeDef *ptUartBuffer)
//输入参数: UartCh:串口通道 ptUartBuffer：串口缓存数组
//输出参数: void
//功能描述: 通用串口数据处理
//注意事项:
//==============================================================================
void CommonUartManage(e_UartChannelType UartCh, t_UartBufferTypeDef *ptUartBuffer)
{
    u8 sendBuffer[150] = {0};
    u8 sendLen = 0;
    ClrCommonUartData();																								//???????????

    /*升级协议处理---------------------------------------------------*/
    if(TRUE == LQ_Elite_OTAProtocolJudge(ptUartBuffer->pData, ptUartBuffer->Len))
    {
        if(TRUE == LQ_Elite_OTAHandle_EnterUpgradProce())
        {      
            LQ_Elite_OTAHandle_PackSendData(sendBuffer, &sendLen);     
            Uart1TxQueue(UartCh, sendBuffer, sendLen);        
            CommunicationFlag = TRUE;
            sCntNoCommunication = 0;
        }
    }
    /*通用协议处理---------------------------------------------------*/

    else if(TRUE == JudgeUartProtocol(ptUartBuffer))											//协议识别
    {
        if(TRUE == pGetFrameDataFunction(ptUartBuffer, pFrameData))			            //获取协议数据
        {
            if(TRUE == pAnalysisDataFunction(pFrameData))								//解析协议并执行相关操作
            {
                pPackDataFunction(pFrameData, sendBuffer, &sendLen);	            //按照解析后的数据打包返回数据
                Uart1TxQueue(UartCh, sendBuffer, sendLen);							//数据发送
                CommunicationFlag = TRUE;
                sCntNoCommunication = 0;
            }
        }
    }
}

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
void ExcuteRegistListTrigfun(u8 mode, u8 func, u8* pLen, u8* pData, tRegistList *ptRegistList)
{
    u8 readActive = NO_ACTIVE;
    u8 writeActive = NO_ACTIVE;

    //操作寄存器并生成相应的解析数据
    if(READ_CODE == func)
    {
        switch(ptRegistList->pRegist->Property)
        {
        case READONLY:
            readActive = ACTIVE;
            break;

        case WRITEONLY:
            break;

        case READWRITE:
            readActive = ACTIVE;
            break;

        default:
            ;
        }
    }
    else if(WRITE_SINGLE_CODE == func)
    {
        switch(ptRegistList->pRegist->Property)
        {
        case READONLY:
            break;

        case WRITEONLY:
            writeActive = ACTIVE;
            break;

        case READWRITE:
            writeActive = ACTIVE;
            break;

        default:
            ;
        }
    }
    else if(WRITE_CODE == func)
    {
        switch(ptRegistList->pRegist->Property)
        {
        case READONLY:
            break;

        case WRITEONLY:
            writeActive = ACTIVE;
            break;

        case READWRITE:
            writeActive = ACTIVE;
            break;

        default:
            ;
        }
    }

    if(ACTIVE == readActive)
    {
        if(NULL != ptRegistList->pRegist->pRTrigfun)
        {
            //执行读触发函数
            ptRegistList->pRegist->pRTrigfun();
        }

        //清除缓冲区数据
        memset(pData, 0, sizeof(*pData));
        //设置返回寄存器数据长度
        //*pLen = *pLen;

        //复制寄存器数据到发送数据中(大端/小端转换)
        if(*pLen > 0)
        {
            if(BIG_ENDIAN == mode)
            {
                EndianChange(pData, ptRegistList->pRegist->RegAddr, ptRegistList->pRegist->SignalRegSize, *pLen);
            }
            else
            {
                memcpy(pData, ptRegistList->pRegist->RegAddr, *pLen);
            }
        }
    }

    if(ACTIVE == writeActive)
    {
        if(*pLen > 0)
        {
            //复制接收数据到对应寄存器中(大端/小端转换)
            if(BIG_ENDIAN == mode)
            {
                EndianChange(ptRegistList->pRegist->RegAddr, pData, ptRegistList->pRegist->SignalRegSize, *pLen);
            }
            else
            {
                memcpy(ptRegistList->pRegist->RegAddr, pData, *pLen);
            }
        }

        if(NULL != ptRegistList->pRegist->pWTrigfun)
        {
            //执行写触发函数
            ptRegistList->pRegist->pWTrigfun();
        }

        //设置返回寄存器数据长度
        *pLen = 0;

        //清除缓冲区数据
        //memset(pData, 0, sizeof(*pData));
    }
}

//==============================================================================
//函数名称: uvoid ScanCommunicationFlag(void)
//输入参数: void
//输出参数: void
//功能描述: 判断是否有通信
//注意事项: 放入50ms任务中
//==============================================================================
void ScanCommunicationFlag(void)
{

    if (CommunicationFlag != FALSE)		//500ms则无通讯
    {
        if(sCntNoCommunication >= 10)
        {
            CommunicationFlag = FALSE;
        }
        else
        {
            sCntNoCommunication++;
        }
    }
}
//==============================================================================
//??????
//==============================================================================
//==============================================================================
//????: static u8 JudgeUartProtocol(t_UartBufferTypeDef *ptUartBuffer)
//????: ptUartBuffer:??????
//????: TRUE ?????? FALSE ??????
//????: ????????
//????:
//==============================================================================
static u8 JudgeUartProtocol(t_UartBufferTypeDef *ptUartBuffer)
{
    u8 result = FALSE;
    sProtocolType = sProtocolType;
    switch(ptUartBuffer->pData[0])
    {
    case ADDR_SELF:
        sProtocolType = e_BikeBmsUartProtocol;
        pFrameData = &tBikeBmsBuffer;
        pGetFrameDataFunction = BikeBms_GetFrameData;
        pAnalysisDataFunction = BikeBms_AnalysisData;
        pPackDataFunction = BikeBms_PackData;
        result = TRUE;
        break;

    case ADDR_MODBUS:
        sProtocolType = e_ModbusProtocol;
        pFrameData = &tModbusBuffer;
        pGetFrameDataFunction = Modbus_GetFrameData;
        pAnalysisDataFunction = Modbus_AnalysisData;
        pPackDataFunction = Modbus_PackData;
        result = TRUE;
        break;
    
    case ADDR_LQ:               
        pFrameData = &tLqRequestFrameBuffer; 
        pGetFrameDataFunction = LQ_GetFrameData;
        pAnalysisDataFunction = LQ_AnalysisData;
        pPackDataFunction = LQ_PackData;
        result = TRUE;
        break;

    default:
        sProtocolType = e_UnDefineProtocol;
        pFrameData = NULL;
        result = FALSE;
    }

    return result;
}

//==============================================================================
//函数名称: static void ClrCommonUartData(void)
//输入参数: void
//输出参数: void
//功能描述: 清除通用串口数据
//注意事项:
//==============================================================================
static void ClrCommonUartData(void)
{
    sProtocolType = 0;
    pFrameData = NULL;
    pGetFrameDataFunction = NULL;
    pAnalysisDataFunction = NULL;
    pPackDataFunction = NULL;
}

//=============================================================================
//函数名称: u8 EndianChange(u8* Destination, u8* Source, u8 Style, u8 Length)
//输入参数: Destination将要转换成的目的数据, Source需要转换的数据, Length表示需要转换的数据长度
//          Style数据类型:2表示word类型、4表示long类型、8表示double long类型，其他无效
//输出参数: void
//返回值  : 发送是否成功，成功:TRUE,失败:FALSE
//功能描述: 将大端（小端）模式存储的数据转换成按小端（大端）模式的方式装载到目的空间
//注意事项: 输入参数length必须是输入参数Style的整数倍
//=============================================================================
static u8 EndianChange(u8* Destination, u8* Source, u8 Style, u8 Length)
{
    u8 i = 0;
    u8 result = FALSE;

    if(0 != Length % Style)
    {
        return FALSE;
    }

    switch(Style)
    {
    case 1:
        memcpy(Destination, Source, Length);
        result = TRUE;
        break;

    case 2:
        for(i = 0; i < Length; i += 2)
        {
            *(Destination + i)     = *(Source + i + 1);
            *(Destination + i + 1) = *(Source + i);
        }
        result = TRUE;
        break;

    case 4:
        for(i = 0; i < Length; i += 4)
        {
            *(Destination + i)     = *(Source + i + 3);
            *(Destination + i + 1) = *(Source + i + 2);
            *(Destination + i + 2) = *(Source + i + 1);
            *(Destination + i + 3) = *(Source + i);
        }
        result = TRUE;
        break;

    case 8:
        for(i = 0; i < Length; i += 8)
        {
            *(Destination + i)     = *(Source + i + 7);
            *(Destination + i + 1) = *(Source + i + 6);
            *(Destination + i + 2) = *(Source + i + 5);
            *(Destination + i + 3) = *(Source + i + 4);
            *(Destination + i + 4) = *(Source + i + 3);
            *(Destination + i + 5) = *(Source + i + 2);
            *(Destination + i + 6) = *(Source + i + 1);
            *(Destination + i + 7) = *(Source + i);
        }
        result = TRUE;
        break;

    default:
        result = FALSE;
    }

    return result;
}


