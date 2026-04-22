//=============================================================================
//		            欣旺达电子股份有限公司
//                               研发中心三部			     
//-----------------------------------------------------------------------------
//文件名称: Modbus_UartData.c
//文件标识:
//摘要    : Modbus协议用户数据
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
#include "Modbus_UartData.h"
#include "Modbus_UartDic.h"

//=============================================================================
//全局变量定义
//=============================================================================
t_MODBUSFRAME tModbusBuffer;
static u8 ErrorCode = INVAILD_REGIST;

//=============================================================================
//静态函数声明
//=============================================================================
//=============================================================================
//接口函数定义
//=============================================================================
//=============================================================================
//函数名称: u8 Modbus_GetFrameData(t_UartBufferType *ptUartBuffer, void* pFrameData) 
//输入参数: ptUartBuffer: 接收串口数据缓存
//输出参数: pFrameData: 协议数据
//返回值  : TRUE 获取成功 FALSE 获取失败
//功能描述: 获取协议数据
//注意事项: 
//=============================================================================
u8 Modbus_GetFrameData(t_UartBufferTypeDef *ptUartBuffer, void* pFrameData) 
{
		u16 CalCrc = 0;
		u16 RxCrc = 0;
		u8 result = FALSE;
	
    pFrameData = pFrameData;
		//获取协议数据
		tModbusBuffer.addr = ptUartBuffer->pData[0];										
		tModbusBuffer.func = ptUartBuffer->pData[1];
		
		switch(tModbusBuffer.func)
		{
				case READ_CODE:
					tModbusBuffer.regAddrH = ptUartBuffer->pData[2];
					tModbusBuffer.regAddrL = ptUartBuffer->pData[3];
					tModbusBuffer.regNumH = ptUartBuffer->pData[4];
					tModbusBuffer.regNumL = ptUartBuffer->pData[5];
					break;
				
				case WRITE_SINGLE_CODE:
					tModbusBuffer.regAddrH = ptUartBuffer->pData[2];
					tModbusBuffer.regAddrL = ptUartBuffer->pData[3];
					tModbusBuffer.data[0] = ptUartBuffer->pData[4];
					tModbusBuffer.data[1] = ptUartBuffer->pData[5];
					break;
				
				case WRITE_CODE:
					tModbusBuffer.regAddrH = ptUartBuffer->pData[2];
					tModbusBuffer.regAddrL = ptUartBuffer->pData[3];
					tModbusBuffer.regNumH = ptUartBuffer->pData[4];
					tModbusBuffer.regNumL = ptUartBuffer->pData[5];
					tModbusBuffer.byteCount = ptUartBuffer->pData[6];
					if(tModbusBuffer.byteCount > 130)
					{
							result = FALSE;
							break;
					}
					memcpy(tModbusBuffer.data, &ptUartBuffer->pData[7], tModbusBuffer.byteCount);
					break;
				
				default:
					result = FALSE;
		}
		
		if(ptUartBuffer->Len < 8 
			|| ptUartBuffer->Len > 130)
		{
				return FALSE;
		}

		tModbusBuffer.crcH = ptUartBuffer->pData[ptUartBuffer->Len - 2];
		tModbusBuffer.crcL = ptUartBuffer->pData[ptUartBuffer->Len - 1];
		
		//计算CRC并判断数据是否符合协议要求
		RxCrc = tModbusBuffer.crcH;
		RxCrc = (RxCrc << 8) | tModbusBuffer.crcL;
		CalCrc = GetModbusCRC16(ptUartBuffer->pData, ptUartBuffer->Len - 2);
		
		if((CalCrc != RxCrc) 
			|| (tModbusBuffer.addr != ADDR_MODBUS) 
			|| ((tModbusBuffer.func != WRITE_CODE) && (tModbusBuffer.func != READ_CODE) && (tModbusBuffer.func != WRITE_SINGLE_CODE))
			|| (tModbusBuffer.byteCount > 130))
		{
				pFrameData = NULL;
				result = FALSE;
		}
		else
		{
			  pFrameData = &tModbusBuffer;
				result = TRUE;
		}

		return result;
}

//==============================================================================
//函数名称: u8 Modbus_AnalysisData(void* pFrameData)
//输入参数: pFrameData：协议数据
//输出参数: pFrameData: 解析后的协议数据
//返回值  : TRUE 解析成功 FALSE 解析失败
//功能描述: 解析串口指令，并执行对应寄存器操作
//注意事项: 
//==============================================================================
u8 Modbus_AnalysisData(void* pFrameData)
{
		t_MODBUSFRAME* pModbusFrameData;
		tRegistList* ptRegistList;
		u16 regAddr = 0;
		u16 regNum  = 0;
		u16 dataLen = 0;
	
		pModbusFrameData = pFrameData;
		regAddr = pModbusFrameData->regAddrH;
		regAddr = (regAddr << 8) | pModbusFrameData->regAddrL;
		regNum = pModbusFrameData->regNumH;
		regNum = (regNum << 8) | pModbusFrameData->regNumL;
	
		dataLen = regNum * 2;
		if(WRITE_SINGLE_CODE == pModbusFrameData->func)
		{
				dataLen = 2;
		}
	
		//查找寄存器列表，是否存在当前指令操作的寄存器
		ptRegistList = Modbus_RegistTable(regAddr, &ErrorCode);//可用输入参数确认配置表格
	
		//查找ID失败，或访问数据溢出 返回
		if(INVAILD_REGIST == ErrorCode 
			|| dataLen > ptRegistList->pRegist->RegMaxLen * ptRegistList->pRegist->SignalRegSize
			|| regNum + regAddr > ptRegistList->RegistNum + ptRegistList->pRegist->RegMaxLen) 
		{
				return FALSE;
		}
		
		//操作寄存器并生成相应的解析数据
		ExcuteRegistListTrigfun(BIG_ENDIAN, pModbusFrameData->func, (u8*)&dataLen, pModbusFrameData->data, ptRegistList);
		
		pModbusFrameData->byteCount = dataLen;
		
		return TRUE;
}

//==============================================================================
//函数名称: void Modbus_PackData(void* pFrameData, u8* pPackData, u8* pPackDataLen)
//输入参数: pFrameData:   解析后的协议数据
//输出参数: pPackData:		打包数据  
//					pPackDataLen: 打包数据字节长度
//返回值  : void
//功能描述: 按照协议打包解析数据并返回打包数据
//注意事项: 
//==============================================================================
void Modbus_PackData(void* pFrameData, u8* pPackData, u8* pPackDataLen)
{
		t_MODBUSFRAME* pModbusAnalysisData;
		u16 crcCal = 0;
		u8 crcLen = 0;

		pModbusAnalysisData = pFrameData;
		pPackData[0] = pModbusAnalysisData->addr;
		pPackData[1] = pModbusAnalysisData->func;
		
		switch(pModbusAnalysisData->func)
		{
				case READ_CODE: 
						pPackData[2] = pModbusAnalysisData->byteCount;
						memcpy(&pPackData[3], pModbusAnalysisData->data, pModbusAnalysisData->byteCount);
						crcLen = pModbusAnalysisData->byteCount + 3;
						break;
					
				case WRITE_SINGLE_CODE:
						pPackData[2] = pModbusAnalysisData->regAddrH;
						pPackData[3] = pModbusAnalysisData->regAddrL;
						pPackData[4] = pModbusAnalysisData->data[0];
						pPackData[5] = pModbusAnalysisData->data[1];
						crcLen = 6;
						break;
				
				case WRITE_CODE:
						pPackData[2] = pModbusAnalysisData->regAddrH;
						pPackData[3] = pModbusAnalysisData->regAddrL;
						pPackData[4] = pModbusAnalysisData->regNumH;
						pPackData[5] = pModbusAnalysisData->regNumL;
						crcLen = 6;
						break;
				
				default:
						return;
					
		}

		crcCal = GetModbusCRC16(pPackData, crcLen);
		pPackData[crcLen] = (u8)(crcCal >> 8);
		pPackData[crcLen + 1] = (u8)(crcCal);
	
		*pPackDataLen = crcLen + 2;
}

