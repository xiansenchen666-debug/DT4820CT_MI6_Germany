//=============================================================================
//				           浙江欣动能源科技有限公司
//                          产品研发部-软件部		     
//-----------------------------------------------------------------------------
//文件名称: BikeBms_UartData.c
//文件标识:
//摘要    : BikeBms串口协议用户数据
//-----------------------------------------------------------------------------
//当前版本: V1.0
//作者    : 谢仲羿
//完成日期:
//-----------------------------------------------------------------------------
//取代版本: 
//原作者  : 
//完成日期:

//=============================================================================

//=============================================================================
//包含的头文件
//=============================================================================
#include "BSPUart.h"
#include "CommonHead.h"
#include "CommonUart.h"
#include "CrcLib.h"
#include "BikeBms_UartData.h"
#include "BikeBms_UartDic.h"

//=============================================================================
//全局变量定义
//=============================================================================
t_BIKEBMSFRAME tBikeBmsBuffer;
static u8 ErrorCode = INVAILD_REGIST;

//=============================================================================
//静态函数声明
//=============================================================================

//=============================================================================
//接口函数定义
//=============================================================================
//=============================================================================
//函数名称: void BikeBmsDataInit(void) 
//输入参数: void
//输出参数: void
//返回值  : 
//功能描述: 初始化数据结构
//注意事项: 
//=============================================================================
void BikeBmsDataInit(void) 
{
		;
}

//=============================================================================
//函数名称: u8 BikeBms_GetFrameData(t_UartBufferType *ptUartBuffer, void* pFrameData) 
//输入参数: ptUartBuffer: 接收串口数据缓存
//输出参数: pFrameData: 协议数据
//返回值  : TRUE 获取成功 FALSE 获取失败
//功能描述: 获取协议数据
//注意事项: 
//=============================================================================
u8 BikeBms_GetFrameData(t_UartBufferTypeDef *ptUartBuffer, void* pFrameData) 
{
		u16 CalCrc = 0;
		u16 RxCrc = 0;
		u8 result = FALSE;
		pFrameData = pFrameData;
	
		if(ptUartBuffer->Len < 6
			|| ptUartBuffer->Len > 130)
		{
				pFrameData = NULL;
				return FALSE;
		}
	
		//获取协议数据
		tBikeBmsBuffer.addr = ptUartBuffer->pData[0];										
		tBikeBmsBuffer.func = ptUartBuffer->pData[1];
		tBikeBmsBuffer.cmd = ptUartBuffer->pData[2];
		tBikeBmsBuffer.len = ptUartBuffer->pData[3];
		tBikeBmsBuffer.crcH = ptUartBuffer->pData[ptUartBuffer->Len - 2];
		tBikeBmsBuffer.crcL = ptUartBuffer->pData[ptUartBuffer->Len - 1];
		
		//计算CRC并判断数据是否符合协议要求
		RxCrc = tBikeBmsBuffer.crcH;
		RxCrc = (RxCrc << 8) | tBikeBmsBuffer.crcL;
		CalCrc = CalCRC16(ptUartBuffer->pData, ptUartBuffer->Len - 2);
		
		if((CalCrc != RxCrc) 
			|| (tBikeBmsBuffer.len >= 150)					//tBikeBmsBuffer.data的长度设置为150
			|| (tBikeBmsBuffer.addr != ADDR_SELF) 
			|| ((tBikeBmsBuffer.func != WRITE_CODE) && (tBikeBmsBuffer.func != READ_CODE)))
		{
				pFrameData = NULL;
				result = FALSE;
		}
		else
		{
				memcpy(tBikeBmsBuffer.data, (u8*)&ptUartBuffer->pData[4], tBikeBmsBuffer.len);
			  pFrameData = &tBikeBmsBuffer;
				result = TRUE;
		}

		return result;
}

//==============================================================================
//函数名称: u8 AnalysisUartProtocol(t_BIKEBMSFRAME* pFrameData)
//输入参数: pFrameData：协议数据
//输出参数: pFrameData: 解析后的协议数据
//返回值  : TRUE 解析成功 FALSE 解析失败
//功能描述: 解析串口指令，并执行对应寄存器操作
//注意事项: 
//==============================================================================
u8 BikeBms_AnalysisData(void* pFrameData)
{
		t_BIKEBMSFRAME* pBikeBmsFrameData;
		tRegistList* ptRegistList;

	
		pBikeBmsFrameData = pFrameData;
		//查找寄存器列表，是否存在当前指令操作的寄存器
		ptRegistList = BikeBms_RegistTable(pBikeBmsFrameData->cmd, &ErrorCode);//可用输入参数确认配置表格
	
		//查找ID失败，或访问数据溢出 返回
		if(INVAILD_REGIST == ErrorCode || pBikeBmsFrameData->len > ptRegistList->pRegist->RegMaxLen)
		{
				return FALSE;
		}
		
		//操作寄存器并生成相应的解析数据
		ExcuteRegistListTrigfun(BIG_ENDIAN, pBikeBmsFrameData->func, (u8*)&pBikeBmsFrameData->len, pBikeBmsFrameData->data, ptRegistList);
		
		return TRUE;
}

//==============================================================================
//函数名称: void BikeBms_PackData(void* pFrameData, u8* pPackData, u8* pPackDataLen)
//输入参数: pFrameData:   解析后的协议数据
//输出参数: pPackData:		打包数据  
//					pPackDataLen: 打包数据字节长度
//返回值  : void
//功能描述: 按照协议打包解析数据并返回打包数据
//注意事项: 
//==============================================================================
void BikeBms_PackData(void* pFrameData, u8* pPackData, u8* pPackDataLen)
{
		t_BIKEBMSFRAME* pBikeBmsAnalysisData;
		u16 CrcCal = 0;

		pBikeBmsAnalysisData = pFrameData;
		pPackData[0] = pBikeBmsAnalysisData->addr;
		pPackData[1] = pBikeBmsAnalysisData->func;
		pPackData[2] = pBikeBmsAnalysisData->cmd;
		pPackData[3] = pBikeBmsAnalysisData->len;
		memcpy((u8*)&pPackData[4], pBikeBmsAnalysisData->data, pBikeBmsAnalysisData->len);

		CrcCal = CalCRC16(pPackData, pBikeBmsAnalysisData->len + 4);
		pPackData[pBikeBmsAnalysisData->len + 4] = (u8)(CrcCal >> 8);
		pPackData[pBikeBmsAnalysisData->len + 5] = (u8)(CrcCal);
	
		*pPackDataLen = pBikeBmsAnalysisData->len + 6;
}

//=============================================================================
//静态变量定义
//=============================================================================



