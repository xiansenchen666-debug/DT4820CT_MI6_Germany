//=============================================================================
//				           浙江欣动能源科技有限公司
//                          产品研发部-软件部		     
//-----------------------------------------------------------------------------
/********************************************************************************
* @file    Leqi_UartData.c
* @author  Benjamin Chen
* @brief   
******************************************************************************
* @attention
*
*
*******************************************************************************/
#include "Leqi_UartDic.h"
#include "Leqi_UartData.h"
#include "CrcLib.h"
#include "CommonUart.h"
#include "Userinfo.h"
#include "Data.h"

//=============================================================================
//全局变量
//=============================================================================
t_LqRequestFrame        tLqRequestFrameBuffer;          /*乐骑请求帧*/
static u8 ErrorCode =   INVAILD_REGIST; 

uint32_t swap_endian_32(uint32_t val) {
    return (val << 24) |
           ((val << 8) & 0x00FF0000) |
           ((val >> 8) & 0x0000FF00) |
           (val >> 24);
}
//=============================================================================
//函数名称: u8 LQ_GetFrameData(t_UartBufferTypeDef *ptUartBuffer, void* pFrameData) 
//输入参数: ptUartBuffer: 接收串口数据缓存
//输出参数: pFrameData: 协议数据
//返回值  : TRUE 获取成功 FALSE 获取失败
//功能描述: 获取协议数据
//注意事项: 
//=============================================================================
u8 LQ_GetFrameData(t_UartBufferTypeDef *ptUartBuffer, void* pFrameData) 
{
    u16 calSum = 0xFFFF;						//计算校验和
    u8 length = 0;							//用于记录校验位位置在数组哪个位置
    u8 result = FALSE;
    u32 CaliUTC_TimeFilter1 = 0;
    u32 CaliUTC_TimeFilter2 = 0;
    RTC_Time CaliUTC_TimeFilter = {0};
    static t_Time CaliTime = {0};
    pFrameData = pFrameData;

    /*---------------------检测报文长度------------------------*/
    if(ptUartBuffer->Len < LQ_DATA_START_INDEX
        || ptUartBuffer->Len > MAX_LQ_DATA_LEN)
    {
        pFrameData = NULL;
        return FALSE;
    }
    //清空本地存储帧内容的buff  
    memset(&tLqRequestFrameBuffer, 0, sizeof(tLqRequestFrameBuffer));
    /*----------------------装填帧--------------------------*/
    //------帧头
    tLqRequestFrameBuffer.frameHead = ptUartBuffer->pData[length++];
    //------地址
    tLqRequestFrameBuffer.Addr = ptUartBuffer->pData[length++];	
    if(tLqRequestFrameBuffer.Addr != LQ_CommToBmsAddr)
    {
        pFrameData = NULL;
        return FALSE;
    }
    //------CMD
    tLqRequestFrameBuffer.Cmd = ptUartBuffer->pData[length++];
    
    //配置帧
    if(tLqRequestFrameBuffer.Cmd == 0x21)   //UTC时间戳校准
    {
        //------数据长度
        tLqRequestFrameBuffer.DataLen = ptUartBuffer->pData[length++];
        //------数据内容-TUC时间戳
        memcpy(&CaliUTC_TimeFilter1,&ptUartBuffer->pData[length],sizeof(CaliUTC_TimeFilter1));
        CaliUTC_TimeFilter2 = swap_endian_32(CaliUTC_TimeFilter1);
        
        CaliUTC_TimeFilter = utc_to_rtc(CaliUTC_TimeFilter2);
        CaliTime.year = CaliUTC_TimeFilter.year - 2000;
        CaliTime.month = CaliUTC_TimeFilter.month;
        CaliTime.day = CaliUTC_TimeFilter.day;
        CaliTime.hour = CaliUTC_TimeFilter.hour;
        CaliTime.minute = CaliUTC_TimeFilter.minute;
        CaliTime.second = CaliUTC_TimeFilter.second;
        
        length += sizeof(CaliUTC_TimeFilter2);
        //------校验位
        tLqRequestFrameBuffer.Crc16_H = ptUartBuffer->pData[length++];
        tLqRequestFrameBuffer.Crc16_L = ptUartBuffer->pData[length];
        /*----------------------检测CRC--------------------------*/
        //计算校验
        calSum = CalCRC16(ptUartBuffer->pData, ptUartBuffer->Len - 2);	
        //错误检测
        if((calSum >> 8) != tLqRequestFrameBuffer.Crc16_H
            ||(calSum & 0xFF) != tLqRequestFrameBuffer.Crc16_L)
        {
            pFrameData = NULL;
            result = FALSE;
        }
        else
        {		
            SetRTCTime(CaliTime);	                //校验通过才更新UTC时间
            pFrameData = &tLqRequestFrameBuffer;
            result = TRUE;
        }  
    }
    //查询帧
    else
    {
        //------数据长度
        tLqRequestFrameBuffer.DataLen = ptUartBuffer->pData[length++];
        //------数据内容
        memcpy(tLqRequestFrameBuffer.Data, ptUartBuffer->pData + length,tLqRequestFrameBuffer.DataLen);
        length += tLqRequestFrameBuffer.DataLen;
        //------校验位
        tLqRequestFrameBuffer.Crc16_H = ptUartBuffer->pData[length++];
        tLqRequestFrameBuffer.Crc16_L = ptUartBuffer->pData[length];
        /*----------------------检测CRC--------------------------*/
        //计算校验
        calSum = CalCRC16(ptUartBuffer->pData, ptUartBuffer->Len - 2);	
        //错误检测
        if((calSum >> 8) != tLqRequestFrameBuffer.Crc16_H
            ||(calSum & 0xFF) != tLqRequestFrameBuffer.Crc16_L)
        {
            pFrameData = NULL;
            result = FALSE;
        }
        else
        {			
            pFrameData = &tLqRequestFrameBuffer;
            result = TRUE;
        }  
    }
  
    return result;
}

//==============================================================================
//函数名称: u8 LQ_AnalysisData(void* pFrameData)
//输入参数: pFrameData：协议数据
//输出参数: pFrameData: 解析后的协议数据
//返回值  : TRUE 解析成功 FALSE 解析失败
//功能描述: 解析串口指令，并执行对应寄存器操作
//注意事项: 
//==============================================================================
u8 LQ_AnalysisData(void* pFrameData)
{
    t_LqRequestFrame* pLeQiFrameData;
    tRegistList* ptRegistList;
    u8 sendlen = 0;

    pLeQiFrameData = pFrameData;
    /*----------------------查找寄存器列表-------------------------*/
    //查找寄存器列表，是否存在当前指令操作的寄存器
    ptRegistList = LQ_RegistTable(pLeQiFrameData->Cmd, &ErrorCode);//可用输入参数确认配置表格

    //查找ID失败，或访问数据溢出 返回
    if(INVAILD_REGIST == ErrorCode)
    {
            return FALSE;
    } 
    /*--------------------确认数据长度------------------*/
    pLeQiFrameData->DataLen = ptRegistList->pRegist->RegMaxLen;
    sendlen = ptRegistList->pRegist->RegMaxLen;
    
    //操作寄存器并生成相应的解析数据
    ExcuteRegistListTrigfun(LITTLE_ENDIAN, READ_CODE, (u8*)&sendlen, pLeQiFrameData->Data, ptRegistList);
    
    return TRUE;
        
}

//==============================================================================
//函数名称: void LQ_PackData(void* pFrameData, u8* pPackData, u8* pPackDataLen)
//输入参数: pFrameData:   解析后的协议数据
//输出参数: pPackData:		打包数据  
//					pPackDataLen: 打包数据字节长度
//返回值  : void
//功能描述: 按照协议打包解析数据并返回打包数据
//注意事项: 
//==============================================================================
void LQ_PackData(void* pFrameData, u8* pPackData, u8* pPackDataLen)
{
    t_LqRequestFrame* pLQAnalysisData;	
    u8 length = 0;	
    u16 Crc = 0;

    pLQAnalysisData = pFrameData;

    /*-------------------装填回应报文--------------------------*/
    //------帧头
    pPackData[length++] = LQ_RequestHEAD;			
    //------地址
    pPackData[length++] = LQ_CommToMasterAddr;			 
    //------CMD位
    pPackData[length++] = pLQAnalysisData->Cmd;
	//------数据长度
    pPackData[length++] = pLQAnalysisData->DataLen;  

    
    //------数据内容
    //配置帧回复内容
    if(pLQAnalysisData->Cmd == 0x21)            //UTC时间戳校准
    {      
        memcpy((u8*)&pPackData[length], &tUserCMD_20_Look_UTC_Time_Msg.Query_UTC_Time,	pLQAnalysisData->DataLen); 
    }
    else
    {
        memcpy((u8*)&pPackData[length], pLQAnalysisData->Data,	pLQAnalysisData->DataLen);  
    }        
    length += pLQAnalysisData->DataLen;
    //------CRC
    Crc = CalCRC16(pPackData,length);
    pPackData[length] = Crc >> 8;
    length++;
    pPackData[length] = Crc & 0xFF;
    
    *pPackDataLen = length + 1;
}
