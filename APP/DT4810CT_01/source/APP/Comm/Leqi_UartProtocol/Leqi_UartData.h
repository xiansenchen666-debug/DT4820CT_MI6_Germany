//=============================================================================
//				           浙江欣动能源科技有限公司
//                          产品研发部-软件部		     
//-----------------------------------------------------------------------------
/********************************************************************************
* @file    Leqi_UartData.h
* @author  Benjamin Chen
* @brief   
******************************************************************************
* @attention
*
*
*******************************************************************************/
#ifndef  _LEQIUARTDATA_H
#define  _LEQIUARTDATA_H

#include "CommonHead.h"
#include "CommonUart.h"


#define MAX_LQ_DATA_LEN         255     //数据最大长度
#define LQ_DATA_START_INDEX 	6       //数据起始字节
#define LQ_RequestHEAD          0x5A    //固定帧头
#define LQ_CommToBmsAddr        0x13    //发报文到电池的固定设备号
#define LQ_CommToMasterAddr     0x31    //电池回复的固定设备号


//=============================================================================
//数据结构声明
//============================================================================= 
//通信寄存器 参数
#pragma pack(1)

/*帧格式*/
typedef struct
{
    u8 frameHead;
    u8 Addr;
    u8 Cmd;
    u8 DataLen;
    u8 Data[MAX_LQ_DATA_LEN - 6];
    u8 Crc16_H;	
    u8 Crc16_L;
}t_LqRequestFrame;

#pragma pack()

//==============================================================================
//输出参数
//==============================================================================
extern t_LqRequestFrame        tLqRequestFrameBuffer;          /*乐骑请求帧*/
extern u8 OTA_File_Size_Over_Flag;
//extern u8 OTA_Star_Flag;
//extern u8 UartCommDataFault_Flag;
//=============================================================================
//接口函数声明
//=============================================================================

u8 LQ_uartComHook(t_UartBufferTypeDef *ptUartBuffer,u8* repondBuffer,u8* respondLen);
//=============================================================================
//函数名称: u8 LQ_GetFrameData(t_UartBufferTypeDef *ptUartBuffer, void* pFrameData) 
//输入参数: ptUartBuffer: 接收串口数据缓存
//输出参数: pFrameData: 协议数据
//返回值  : TRUE 获取成功 FALSE 获取失败
//功能描述: 获取协议数据
//注意事项: 
//=============================================================================
extern u8 LQ_GetFrameData(t_UartBufferTypeDef *ptUartBuffer, void* pFrameData); 
//==============================================================================
//函数名称: u8 LQ_AnalysisData(void* pFrameData)
//输入参数: pFrameData：协议数据
//输出参数: pFrameData: 解析后的协议数据
//返回值  : TRUE 解析成功 FALSE 解析失败
//功能描述: 解析串口指令，并执行对应寄存器操作
//注意事项: 
//==============================================================================
extern u8 LQ_AnalysisData(void* pFrameData);
//==============================================================================
//函数名称: void LQ_PackData(void* pFrameData, u8* pPackData, u8* pPackDataLen)
//输入参数: pFrameData:   解析后的协议数据
//输出参数: pPackData:		打包数据  
//					pPackDataLen: 打包数据字节长度
//返回值  : void
//功能描述: 按照协议打包解析数据并返回打包数据
//注意事项: 
//==============================================================================
extern void LQ_PackData(void* pFrameData, u8* pPackData, u8* pPackDataLen);
#endif


