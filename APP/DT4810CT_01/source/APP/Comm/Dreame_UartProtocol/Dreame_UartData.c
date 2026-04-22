//==============================================================================
//				           欣旺达电子股份有限公司
//                               研发中心三部
//------------------------------------------------------------------------------
//文件名称: Dreame_UartData.c
//文件标识:
//摘要    :追觅-客户协议
//------------------------------------------------------------------------------
//当前版本:	V1.0
//作者    : 谢皓文
//完成日期:  
//------------------------------------------------------------------------------
//取代版本:
//原作者  :
//完成日期:
//==============================================================================

//==============================================================================
//包含的头文件
//==============================================================================
#include "CommonHead.h"
#include "CommonUart.h"
#include "Dreame_UartDic.h"
#include "Dreame_UartData.h"
#include "CrcLib.h"
#include "UserSOE2.h"
//=============================================================================
//全局变量定义
//=============================================================================
t_DreameFrameTypeDef tDreameBuffer;
static u8 ErrorCode = INVAILD_REGIST;

//=============================================================================
//静态函数声明
//=============================================================================

//=============================================================================
//接口函数定义
//=============================================================================
//=============================================================================
//函数名称: void MeituanDataInit(void) 
//输入参数: void
//输出参数: void
//返回值  : 
//功能描述: 初始化数据结构
//注意事项: 
//=============================================================================
void Dreame_DataInit(void) 
{
		;
}

//=============================================================================
//函数名称: u8 Dreame_GetFrameData(t_UartBufferTypeDef *ptUartBuffer, void* pFrameData) 
//输入参数: ptUartBuffer: 接收串口数据缓存
//输出参数: pFrameData: 协议数据
//返回值  : TRUE 获取成功 FALSE 获取失败
//功能描述: 获取协议数据
//注意事项: 
//=============================================================================
u8 Dreame_GetFrameData(t_UartBufferTypeDef *ptUartBuffer, void* pFrameData) 
{
		u8 calSum = 0xff;						//计算校验和
		u8 length = 0;							//用于记录接收帧长度
		u8 result = FALSE;
	
		pFrameData = pFrameData;

		/*---------------------处理帧前操作------------------------*/
		//报文长度检测
		if(ptUartBuffer->Len < MIN_DREAME_DATA_LEN
			|| ptUartBuffer->Len > MAX_DREAME_DATA_LEN)
		{
				pFrameData = NULL;
				return FALSE;
		}
		
		//清空帧内容
		memset(&tDreameBuffer, 0, sizeof(tDreameBuffer));
	
		/*----------------------装填帧--------------------------*/
		//------帧头
		tDreameBuffer.frameHead = ptUartBuffer->pData[length++];	//帧头
		
		//------地址
		tDreameBuffer.addr = ptUartBuffer->pData[length++];				//地址
		
		//设置指令特殊处理
		if(MIN_DREAME_DATA_LEN != ptUartBuffer->Len)
		{
				//------帧类型
				tDreameBuffer.frameType = eDreameFrameTyppe_SET;		//设置指令
				
				//------数据长度
				tDreameBuffer.dataLen = ptUartBuffer->pData[length++];
			
				if(tDreameBuffer.dataLen > MAX_DREAME_DATA_LEN)
				{
						return FALSE;
				}
			
				//------数据内容
				memcpy(tDreameBuffer.data, ptUartBuffer->pData + length, tDreameBuffer.dataLen);
				length += tDreameBuffer.dataLen;
		}
		else
		{
				//------帧类型
				tDreameBuffer.frameType = eDreameFrameType_Query;		//查询指令(固定长度)
		}
		
		//------校验位
		tDreameBuffer.checksum = ptUartBuffer->pData[length++];
		
		//------帧尾
		tDreameBuffer.frameTail = ptUartBuffer->pData[length++];
		
		/*----------------------处理帧--------------------------*/
		//计算校验和
		calSum = Arithmetic_CheckSumCal(ptUartBuffer->pData, ptUartBuffer->Len - 2);
			
		//错误检测
		if((calSum != tDreameBuffer.checksum) 			//校验和是否正确
			|| (tDreameBuffer.frameTail != (0xff - tDreameBuffer.frameHead)))	//帧尾是否 = 0xff - 帧头
		{
				pFrameData = NULL;
				result = FALSE;
		}
		else
		{			
			  pFrameData = &tDreameBuffer;
				result = TRUE;
		}

		return result;
}

//==============================================================================
//函数名称: u8 Dreame_AnalysisData(void* pFrameData)
//输入参数: pFrameData：协议数据
//输出参数: pFrameData: 解析后的协议数据
//返回值  : TRUE 解析成功 FALSE 解析失败
//功能描述: 解析串口指令，并执行对应寄存器操作
//注意事项: 
//==============================================================================
u8 Dreame_AnalysisData(void* pFrameData)
{
		t_DreameFrameTypeDef* pDreameFrameData;
		tRegistList* ptRegistList;
		u8 sendlen = 0;

		pDreameFrameData = pFrameData;
		/*----------------------查找寄存器列表-------------------------*/
		//查找寄存器列表，是否存在当前指令操作的寄存器
		ptRegistList = Dreame_RegistTable(pDreameFrameData->addr, &ErrorCode);//可用输入参数确认配置表格
	
		//查找ID失败，或访问数据溢出 返回
		if(INVAILD_REGIST == ErrorCode || pDreameFrameData->dataLen > ptRegistList->pRegist->RegMaxLen)
		{
				return FALSE;
		}
		
		/*--------------------解析相应寄存器中的数据------------------*/
		pDreameFrameData->sendLen = ptRegistList->pRegist->RegMaxLen;	//根据命令，确认发送数据长度
		sendlen = pDreameFrameData->sendLen;
		
		//操作寄存器并生成相应的解析数据
		ExcuteRegistListTrigfun(LITTLE_ENDIAN, pDreameFrameData->frameType, (u8*)&sendlen, pDreameFrameData->data, ptRegistList);
		
		return TRUE;
}

//==============================================================================
//函数名称: void Dreame_PackData(void* pFrameData, u8* pPackData, u8* pPackDataLen)
//输入参数: pFrameData:   解析后的协议数据
//输出参数: pPackData:		打包数据  
//					pPackDataLen: 打包数据字节长度
//返回值  : void
//功能描述: 按照协议打包解析数据并返回打包数据
//注意事项: 
//==============================================================================
void Dreame_PackData(void* pFrameData, u8* pPackData, u8* pPackDataLen)
{
		t_DreameFrameTypeDef* pDreameAnalysisData;	
		u8 length = 0;																			

		pDreameAnalysisData = pFrameData;
	
		/*-------------------装填回应报文--------------------------*/
		//------报文头
		pPackData[length++] = ADDR_BMS;			
	
		//------地址位
		pPackData[length++] = pDreameAnalysisData->addr;			
	
		//判断类型，设置报文、读取报文
		if (eDreameFrameTyppe_SET == pDreameAnalysisData->frameType)
		{
				//------回应位
            if(DREAM_READ_RECORD_DATA == pDreameAnalysisData->addr)
            {
                pPackData[length++] = sizeof(tUserEvtBuf) + 2;
                pPackData[length++] = tReadRecordDataIndex.IndexH;
                pPackData[length++] = tReadRecordDataIndex.IndexL;
                memcpy(&pPackData[length],(u8*)&tUserEvtBuf.Time,sizeof(tUserEvtBuf));
                length += sizeof(tUserEvtBuf);
            }
            else
            {
				pPackData[length++] = DREAME_SET_RESPOND_1;					
				pPackData[length++] = DREAME_SET_RESPOND_2;				
            }
		}else 
		{
				//------回应内容
				pPackData[length++] = pDreameAnalysisData->sendLen;
				memcpy((u8*)&pPackData[length], pDreameAnalysisData->data,	pDreameAnalysisData->sendLen);
				length += pDreameAnalysisData->sendLen;
		}
		
		//------校验位
		pPackData[length] = Arithmetic_CheckSumCal(pPackData, length);	
		length++;
		
		//------报文尾
		pPackData[length++] = 0xff - ADDR_BMS;							

		*pPackDataLen = length;
}

//=============================================================================
//静态函数定义
//=============================================================================
