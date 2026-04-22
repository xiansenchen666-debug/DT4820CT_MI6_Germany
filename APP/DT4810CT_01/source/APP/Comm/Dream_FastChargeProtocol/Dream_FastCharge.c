
#include <stdint.h>
#include <stdlib.h>
#include "CommonHead.h"
#include "Dream_FastCharge.h"
//#include "AES128.h"
#include "PortCheck.h"
#include "BSPUart.h"
#include "Data.h"
#include "SOPInterface.h"
//充电器红绿灯闪烁原因：充电器输出欠压（充电器输出电压低于一定值）
//
//1、通讯超时3s
//2、充电器快速插拔导致充电器闪灯：
//      充电器是通过硬件检测一线通VPC电压判断快充协议及是否有接入电池，响应速度快（500ms以内）
//      
//
/* ******************************************************************************************************************
 * 全局变量定义
 * *****************************************************************************************************************/
//u8 gFastChargStep = eStep_ChargeTypeCheck;//充电握手步骤
//u8 gChargeSta = eChargeSta_ChargeCheck;//充电器状态（检测阶段、盲充状态、智能充状态）

//u8 gHandshakeEventFlag = eHandshake_Default;/*握手事件标志。
//                                            握手失败eHandshake_Fail：1、充电器在位，2s内无脉冲。2、请求GetID报文10次，超时。3、鉴权16字节密语不匹配。
//                                            握手错误eHandshake_Err：请求报文超时（除GetID报文）*/
                                            
/* ******************************************************************************************************************
 * 静态变量定义
 * *****************************************************************************************************************/
//#define CHARGE_ID_NUM 3
//static const u32 sChargeID[CHARGE_ID_NUM] = {0x01A10001,0x01A20001,0x01A30001};//充电器ID
//static const u8 Key[16] = {0x75,0x1F,0x60,0x01,0x94,0xFE,0x75,0x35,0x6E,0x90,0x7E,0xC4,0x5F,0xEB,0x51,0x45};//16字节固定密钥
//static u8 gMessageNumher = 0;//请求报文的心跳计数
//static u32 sChargeSVID = 0;     //充电器SVID
//static u8 sRequestTimeoutCnt = 0;          //请求超时计数,发送一次累计加1，正确接收一次清0，累计超过X次，判断超时并清0
//static u8 sRandom[16] = {0};
//static t_SourceCap sSourceCap;//充电器请求格式，电池向充电器请求电压、电流值需满足此结构体里的格式

//鉴权加密表
//static const u8 S_BOX[4][16]=
//{
//    {0X04,0X07,0X03,0X08,0X0A,0X0C,0X0E,0X09,0X00,0X02,0X01,0X05,0X0B,0X06,0X0F,0X0D},
//    {0X08,0X02,0X04,0X07,0X09,0X0A,0X0C,0X05,0X03,0X01,0X00,0X06,0X0B,0X0F,0X0D,0X0E},
//    {0X03,0X05,0X06,0X02,0X0C,0X0A,0X0F,0X0D,0X0B,0X0E,0X04,0X00,0X01,0X07,0X09,0X08},
//    {0X05,0X04,0X0A,0X0C,0X0E,0X0B,0X02,0X00,0X01,0X03,0X06,0X08,0X09,0X0D,0X07,0X0F}
//};
//鉴权秘钥
//static const u8 K_MAP[16] = {0x75,0x1F,0x60,0x01,0x94,0xFE,0x75,0x35,0x6E,0x90,0x7E,0xC4,0x5F,0xEB,0x51,0x45};
/* ******************************************************************************************************************
 * 全局变量声明
 * *****************************************************************************************************************/
//extern const tGPIOInitType  TxToOutput_GPIOInit[1];     //Tx做输出，低电平
//extern const tGPIOInitType  RxToInterrupt_GPIOInit[1];  //RX脚 中断  上升沿

/* ******************************************************************************************************************
 * 静态函数声明
 * *****************************************************************************************************************/
//static u8 ResponseID(t_FastChargeMessage Buf);
//static u8 ResponseSVID(t_FastChargeMessage Buf);
//static u8 ResponseSourceCap(t_FastChargeMessage Buf);
//static u8 ResponseChargeApply(t_FastChargeMessage Buf);
//static u8 ResponseChargeVoltCurr(t_FastChargeMessage Buf);
//static u8 ResponseAuthentication(t_FastChargeMessage Buf);
//static void ChargeHandshake(void);
//static void AesEncrypt(u8* data, u8 dataLen);
//static u16 CRC16_USB(u8 *data, u16 len);
//static u32 RequestValueGet(u32 minValue, u32 stepRange, u32 maxStepNum, u32 ValueIn);
/* ******************************************************************************************************************
 * 全局函数定义
 * *****************************************************************************************************************/
/********************************************************************************************************************
 * @name       
 * @param      
 * @return      
 * @retval    
 * @brief     接收数据处理，10ms任务
 * @attention 
 *******************************************************************************************************************/
//void ResponseMsgManage(t_UartBufferTypeDef *RcvBuf)
//{
//    u8 ResponseResult = FALSE;//回复结果，是否正确有效
//    u8 DataByteLen = 0;//有效数据字节大小

//    u16 CalCRC16 = 0;
//    t_FastChargeMessage dataBuf;

//    dataBuf.Sop = RcvBuf->pData[0];
//    
//    dataBuf.Header.bytes = (((u16)RcvBuf->pData[1])<<8)+(u16)RcvBuf->pData[2];
//    DataByteLen = 4*dataBuf.Header.bits.DataWordLen;//字长度*4
////    RcvType = dataBuf.Header.bits.MessageType;
//    //数据头异常
//    if(0xAA != dataBuf.Sop)
//    {
//        return;
//    }
//    //数据长度异常
//    if((RcvBuf->Len < (DataByteLen+5)))
//    {
//        return;
//    }
//    if(DataByteLen > 0)
//    {
//        memcpy((u8 *)dataBuf.Message, &RcvBuf->pData[3], DataByteLen);
//    }
//    dataBuf.CRC16 = (((u16)RcvBuf->pData[3+DataByteLen])<<8)+(u16)RcvBuf->pData[4+DataByteLen];
//    CalCRC16 = CRC16_USB(&RcvBuf->pData[1],2+DataByteLen);
//    //crc错误
//    if(CalCRC16 != dataBuf.CRC16)
//    {
//       return;
//    }
    
//    switch(gFastChargStep)
//    {
//        case eStep_ChargeCheck:       //步骤0.快充检测阶段
//            break;
//        case eStep_GetID:           //步骤1.获取ID阶段
//            if(TRUE == ResponseID(dataBuf))
//            {
//                gFastChargStep = eStep_GetSVID;
//                ResponseResult = TRUE;
//                sRequestTimeoutCnt = 0;
//            }
//            break;
//        case eStep_GetSVID:         //步骤2.获取SVID阶段
//            if(TRUE == ResponseSVID(dataBuf))
//            {
//                gFastChargStep = eStep_Auth;
//                ResponseResult = TRUE;
//                sRequestTimeoutCnt = 0;
//            }
//            break;
//        case eStep_Auth:            //步骤3.鉴权阶段
//            if(ResponseAuthentication(dataBuf))
//            {
//                gFastChargStep = eStep_GetSourceCap;
//                ResponseResult = TRUE;
//                sRequestTimeoutCnt = 0;
//            }
//            break;
//        case eStep_GetSourceCap:    //步骤4.获取充电器请求格式阶段
//            if(ResponseSourceCap(dataBuf))
//            {
//                gFastChargStep = eStep_Request;
//                ResponseResult = TRUE;
//                sRequestTimeoutCnt = 0;
//            }
//            break;
//        case eStep_Request:         //步骤5.充电请求电压、电流阶段
//            if(ResponseChargeApply(dataBuf))
//            {
//                gFastChargStep = eStep_Request;
//                ResponseResult = TRUE;
//                sRequestTimeoutCnt = 0;
//            }
//            break;
//        default:
//            break;        
//    }
//    if(TRUE == ResponseResult)
//    {
//        sRequestTimeoutCnt = 0;//读到有效数据，请求超时计数清0
//    }
//}
/********************************************************************************************************************
 * @name       
 * @param      
 * @return      
 * @retval    
 * @brief     充电器盲充、快充检测任务，10ms任务
 * @attention 
 *******************************************************************************************************************/
//void ChargeCheckTask(void)
//{
//    //充电器移除后，清除充电器相关上位机显示数据
//    if(CUT == gChrgSignal)
//    {
//        memset(gFastChargeData,0,sizeof(gFastChargeData));
//        gHandshakeEventFlag = eHandshake_Default;
//        gFastChargStep = eStep_ChargeTypeCheck;
//    }
//    gChargeSta = gChargeState;
//    gChargeTyp = gChargeType;
//    //1.检测阶段。充电器插入，检测RX脉冲信号，2s内无脉冲，认为盲充
//    switch(gChargeState)
//    {
//        case eChargeSta_NoDevice:
//            if(CONNECT == gChrgSignal)
//            {
//                gChargeState = eChargeSta_ChargeCheck;
//                gHandshakeEventFlag = eHandshake_Default;
//            }
//            break;
//        case eChargeSta_ChargeCheck://充电器检测阶段  
//            
//            if(CUT == gChrgSignal)
//            {
//                gChargeState = eChargeSta_NoDevice;
//                gHandshakeEventFlag = eHandshake_Default;
//            }
//            else
//            {
//                ChargeHandshake();//充电握手任务
//                if(eHandshake_Succeed == gHandshakeEventFlag)//握手成功，进入快充
//                {
//                    gChargeState = eChargeSta_Fast;
//                }
//                else if(eHandshake_Fail == gHandshakeEventFlag)//握手失败，进入盲充
//                {
//                    gChargeState = eChargeSta_Common;
//                }
//                else if(eHandshake_Err == gHandshakeEventFlag)//握手错误，重新检测
//                {
//                    BSP_gpioInOutInit(RxToInterrupt_GPIOInit,1);    //RxPin设置成上升沿检测中断
//                    BSP_gpioInOutInit(TxToOutput_GPIOInit,1);       //TxPin设置成输出高电平
//                    gChargeState = eChargeSta_ChargeCheck;
//                }
//            }
//        break;
//        
//        case eChargeSta_Common:                         //盲充状态
//            if(CUT == gChrgSignal)
//            {
//                gChargeState = eChargeSta_ChargeCheck;
//                gHandshakeEventFlag = eHandshake_Default;
//            }
//        break;
//            
//        case eChargeSta_Fast:                           //快充状态
//            
//            if((CUT == gChrgSignal)||(eHandshake_Err == gHandshakeEventFlag))
//            {
//                BSP_gpioInOutInit(RxToInterrupt_GPIOInit,1);    //RxPin设置成上升沿检测中断
//                BSP_gpioInOutInit(TxToOutput_GPIOInit,1);       //TxPin设置成输出高电平
//                gChargeState = eChargeSta_ChargeCheck;
//                gHandshakeEventFlag = eHandshake_Default;
//            }
//            else
//            {
//                ChargeHandshake();  //充电握手任务
//            }
//            
//        break;
//        
//        default:
//        gChargeState = eChargeSta_ChargeCheck;
//        gHandshakeEventFlag = eHandshake_Default;
//        break;

//    }
////    gHandshakeEventFlag = eHandshake_Default;//
//}


/* ******************************************************************************************************************
 * 静态函数定义
 * *****************************************************************************************************************/
/********************************************************************************************************************
 * @name       
 * @param      
 * @return      
 * @retval    
 * @brief      回复ID,暂不做逻辑处理，收到就
 * @attention 
 *******************************************************************************************************************/ 
//static u8 ResponseID(t_FastChargeMessage Buf)
//{
//    u8 result = FALSE;
//    u8 MsgType = 0;
//    MsgType = Buf.Header.bits.MessageType;
//    t_ID ID;
//    ID.bytes = ((u32)Buf.Message[0]<<24)
//                +((u32)Buf.Message[1]<<16)
//                +((u32)Buf.Message[2]<<8)
//                +(u32)Buf.Message[3];
//    if((0x01A10001 == ID.bytes)||(0x01A20001 == ID.bytes)||(0x01A30001 == ID.bytes))
//    {
//        result = TRUE;
//    }
//    if(eFastCharge_ID_Response == MsgType)
//    {
//        gChargeID = ((u32)Buf.Message[0]<<24)
//                    +((u32)Buf.Message[1]<<16)
//                    +((u32)Buf.Message[2]<<8)
//                    +(u32)Buf.Message[3];
//        result = TRUE;
//    }
//    return result;
//}

/********************************************************************************************************************
 * @name       
 * @param      
 * @return      
 * @retval    
 * @brief     
 * @attention 
 *******************************************************************************************************************/
//static u8 ResponseSVID(t_FastChargeMessage Buf)
//{
//    u8 result = FALSE;
//    u8 MsgType = 0;
//    MsgType = Buf.Header.bits.MessageType;

//    if(eFastCharge_SVID_Response == MsgType)
//    {
//        sChargeSVID = ((u32)Buf.Message[0]<<24)
//                +((u32)Buf.Message[1]<<16)
//                +((u32)Buf.Message[2]<<8)
//                +(u32)Buf.Message[3];
//        gChargeSVID = sChargeSVID;
//        result = TRUE;
//    }
//    
//    return result;
//}
/********************************************************************************************************************
 * @name       
 * @param      
 * @return      
 * @retval    
 * @brief     
 * @attention 
 *******************************************************************************************************************/
//static u8 ResponseSourceCap(t_FastChargeMessage Buf)
//{
//    u8 result = FALSE;
//    u8 MsgType = 0;
//    u8 i;
//    u32 tempData = 0;
//    MsgType = Buf.Header.bits.MessageType;

//    if(eFastCharge_SourceCapabilityResponse == MsgType)
//    {
//        for(i = 0; i < 7; i++)
//        {
//            tempData = ((u32)Buf.Message[4*i]<<24)+((u32)Buf.Message[4*i+1]<<16)+((u32)Buf.Message[4*i+2]<<8)+(u32)Buf.Message[4*i+3];
//            *((u32*)&sSourceCap+i) = tempData;
//        }
//        //=====================================欣动上位机显示，用于测试=====================
//        gSourceCap = sSourceCap.Capacity.bits.Capacity;
//        gSourceCurrMinValue = sSourceCap.Current.bits.MinCurrValue;
//        gSourceCurrStepRange = sSourceCap.Current.bits.StepRange;
//        gSourceCurrStepNum = sSourceCap.Current.bits.MaxStepNum;
//        
//        gSourceVolt1MinValue = sSourceCap.Voltage1.bits.MinVoltValue;
//        gSourceVolt1StepRange = sSourceCap.Voltage1.bits.StepRange;
//        gSourceVolt1StepNum = sSourceCap.Voltage1.bits.MaxStepNum;
//        
//        gSourceVolt2MinValue = sSourceCap.Voltage2.bits.MinVoltValue;
//        gSourceVolt2StepRange = sSourceCap.Voltage2.bits.StepRange;
//        gSourceVolt2StepNum = sSourceCap.Voltage2.bits.MaxStepNum;
//        
//        gSourceVolt3MinValue = sSourceCap.Voltage3.bits.MinVoltValue;
//        gSourceVolt3StepRange = sSourceCap.Voltage3.bits.StepRange;
//        gSourceVolt3StepNum = sSourceCap.Voltage3.bits.MaxStepNum;
//        
//        gSourceVolt4MinValue = sSourceCap.Voltage4.bits.MinVoltValue;
//        gSourceVolt4StepRange = sSourceCap.Voltage4.bits.StepRange;
//        gSourceVolt4StepNum = sSourceCap.Voltage4.bits.MaxStepNum;
//        
//        gSourceVolt5MinValue = sSourceCap.Voltage5.bits.MinVoltValue;
//        gSourceVolt5StepRange = sSourceCap.Voltage5.bits.StepRange;
//        gSourceVolt5StepNum = sSourceCap.Voltage5.bits.MaxStepNum;
        //================================================================================
        
//        SourceCap.Capacity.bytes = ((u32)Buf.Message[0]<<24)+((u32)Buf.Message[1]<<16)+((u32)Buf.Message[2]<<8)+(u32)Buf.Message[3];
//        SourceCap.Current.bytes =  ((u32)Buf.Message[4]<<24)+((u32)Buf.Message[5]<<16)+((u32)Buf.Message[6]<<8)+(u32)Buf.Message[7];
//        SourceCap.Voltage1.bytes = ((u32)Buf.Message[8]<<24)+((u32)Buf.Message[9]<<16)+((u32)Buf.Message[10]<<8)+(u32)Buf.Message[11];
//        SourceCap.Voltage2.bytes = ((u32)Buf.Message[12]<<24)+((u32)Buf.Message[13]<<16)+((u32)Buf.Message[14]<<8)+(u32)Buf.Message[15];
//        SourceCap.Voltage3.bytes = ((u32)Buf.Message[16]<<24)+((u32)Buf.Message[17]<<16)+((u32)Buf.Message[18]<<8)+(u32)Buf.Message[19];
//        SourceCap.Voltage4.bytes = ((u32)Buf.Message[20]<<24)+((u32)Buf.Message[21]<<16)+((u32)Buf.Message[22]<<8)+(u32)Buf.Message[23];
//        SourceCap.Voltage5.bytes = ((u32)Buf.Message[24]<<24)+((u32)Buf.Message[25]<<16)+((u32)Buf.Message[26]<<8)+(u32)Buf.Message[27];
//        result = TRUE;
//    }
//    return result;
//}
/********************************************************************************************************************
 * @name       
 * @param      
 * @return      
 * @retval    
 * @brief     
 * @attention 
 *******************************************************************************************************************/
//static u8 ResponseChargeApply(t_FastChargeMessage Buf)
//{
//    u8 result = FALSE;
//    u8 MsgType = 0;
//    MsgType = Buf.Header.bits.MessageType;

//    if((eFastCharge_Accept == MsgType)||(eFastCharge_PowerSupplyReady == MsgType))
//    {
//        result = TRUE;
//        gHandshakeEventFlag = eHandshake_Succeed;
//    }
//    if(eFastCharge_Reject == MsgType)
//    {
////        result = FALSE;
//        //===========TEST==========================
//        result = TRUE;
//        gHandshakeEventFlag = eHandshake_Succeed;
//    }
//    return result;
//}
/********************************************************************************************************************
 * @name       
 * @param      
 * @return      
 * @retval    
 * @brief     
 * @attention 
 *******************************************************************************************************************/
//static u8 ResponseChargeVoltCurr(t_FastChargeMessage Buf)
//{
//    u8 result = FALSE;

//    result = TRUE;
//    return result;
//}
/********************************************************************************************************************
 * @name       
 * @param      
 * @return      
 * @retval    
 * @brief     
 * @attention 
 *******************************************************************************************************************/
//static u8 ResponseAuthentication(t_FastChargeMessage Buf)
//{
//    u8 i;
//    u8 result = FALSE;
//    u8 MsgType = 0;
//    u8 EncryptBuf[16] = {0};
//    MsgType = Buf.Header.bits.MessageType;
//    
//    memcpy(EncryptBuf,sRandom,sizeof(sRandom));
//    EncryptBuf[12] = (u8)(sChargeSVID>>24);
//    EncryptBuf[13] = (u8)(sChargeSVID>>16);
//    EncryptBuf[14] = (u8)(sChargeSVID>>8);
//    EncryptBuf[15] = (u8)sChargeSVID;
//    AesEncrypt(EncryptBuf,16);
//    
//    gAuthState = eAuth_Default;
//    if(eFastCharge_AuthenticationResponse == MsgType)
//    {
//        for(i = 0; i < 16; i++)
//        {
//            if(EncryptBuf[i] != Buf.Message[i])
//            {
//                result = FALSE;
//                gAuthState = eAuth_Fail;
//                break;
//            }
//            result = TRUE;
//            gAuthState = eAuth_Succeed;
//        }
//        
//    }
//    return result;
//}
/********************************************************************************************************************
 * @name       
 * @param      
 * @return      
 * @retval    
 * @brief     
 * @attention 
 *******************************************************************************************************************/
//static void ChargeHandshake(void)
//{
////    static u8 testFlag = 0;
//    u8 i;
////    u8 HandshakeLoseFlag = NO_ACTIVE;
//    u8 RequestBuf[40] = {0};            //请求报文
//    u8 DataByteLen = 0;                 //请求报文长度
//    u8 RequestEn = NO_ACTIVE;           //请求报文使能发送标志
//    u32 VoltOut = 0;
//    u32 CurrOut = 0;
//    u32 VoltIn;
//    u32 CurrIn;
//    t_FastChargeMessage dataBuf;        //请求报文结构体
//    t_Request RequestVoltCurr;          //请求电压电流报文结构体
//    static u8 sMessageNumher = 0;       //请求报文心跳计数
////    static u8 sRequestTimeoutCnt = 0;          //请求超时计数
//    static u16 sRequestPeriodCnt = 0;   //请求周期计数
//    
//    //0.快充充电器检测状态，检测到充电器检测（C+）接入，且Rx在2s内连续检测到2次中断
//    //1.GetID,间隔200ms发送一次，检测到回复，进入下一步，超过10次未检测到回复，认为普通充电器
//    //2.GetSVID，间隔200ms发送一次，检测到回复，进入下一步，超过3次未检测到回复或回复错误，生成电池包拔出时序重置适配器
//    //3.鉴权，间隔200ms发送一次，检测到回复，进入下一步，超过3次未检测到回复或回复错误，生成电池包拔出时序重置适配器，如果是密语不匹配，直接进入盲充状态
//    //4.getSourceCap，间隔200ms发送一次，检测到回复，进入充电请求状态，超过3次未检测到回复或回复错误，生成电池包拔出时序重置适配器
//    //5.充电阶段请求充电电压、电流，间隔500ms发送一次，检测到回复，进入充电请求状态，超过3次未检测到回复或回复错误，生成电池包拔出时序重置适配器
//    
//    memset((u8*)&dataBuf,0,sizeof(dataBuf));
//    sRequestPeriodCnt++;
//    
//    switch(gFastChargStep)
//    {
//        //快充充电器检测状态，检测到充电器检测（C+）接入，且Rx在2s内连续检测到2次中断
//        case eStep_ChargeTypeCheck:
//            sRequestPeriodCnt = 0;
//            sRequestTimeoutCnt = 0;
//            if(eChargeType_Fast == gChargeType)
//            {
//                //关RX中断，进行通讯握手
//                BSP_OnewireRx_EXTI_Disable();//关闭RX中断
//                BSPDrv_uart3DMAInit();//初始化串口
//                gFastChargStep = eStep_GetID;
//                gHandshakeEventFlag = eHandshake_Default;
//            }
//            else
//            {
//                gHandshakeEventFlag = eHandshake_Fail;
//            }
//      
//            break;
//        case eStep_GetID:
//            if(sRequestTimeoutCnt > 10)//请求10次未果
//            {
//                gFastChargStep = eStep_ChargeTypeCheck;
//                gHandshakeEventFlag = eHandshake_Fail;
//                sRequestTimeoutCnt = 0;
//            }
//            else if(sRequestPeriodCnt > 20)//发送周期200ms
//            {
//                dataBuf.Header.bits.DataWordLen = 0;
//                dataBuf.Header.bits.MessageType = eFastCharge_GetID;
//                DataByteLen = dataBuf.Header.bits.DataWordLen*4;
//                RequestEn = ACTIVE;
//                sRequestPeriodCnt = 0;
//                gHandshakeEventFlag = eHandshake_Default;
//            }
//            break;
//        case eStep_GetSVID:
//            if(sRequestTimeoutCnt > 3)//请求3次未果
//            {
//                gFastChargStep = eStep_ChargeTypeCheck;
//                gHandshakeEventFlag = eHandshake_Err;
//                sRequestTimeoutCnt = 0;
//            }
//            else if(sRequestPeriodCnt > 20)//发送周期200ms
//            {
//                dataBuf.Header.bits.DataWordLen = 0;
//                dataBuf.Header.bits.MessageType = eFastCharge_GetSVID;
//                DataByteLen = dataBuf.Header.bits.DataWordLen*4;
//                RequestEn = ACTIVE;
//                sRequestPeriodCnt = 0;
//                gHandshakeEventFlag = eHandshake_Default;
//            }
//            break;
//        case eStep_Auth:
//            if(sRequestTimeoutCnt > 3)//请求3次未果
//            {
//                gFastChargStep = eStep_ChargeTypeCheck;
//                gHandshakeEventFlag = eHandshake_Err;
//                sRequestTimeoutCnt = 0;
//            }
//            else if(sRequestPeriodCnt > 20)//发送周期200ms
//            {
//                dataBuf.Header.bits.DataWordLen = 4;//4字，16字节
//                dataBuf.Header.bits.MessageType = eFastCharge_AuthenticationRequest;
//                DataByteLen = dataBuf.Header.bits.DataWordLen*4;
//                //鉴权，16字节随机数
//                
//                memset(sRandom,0,sizeof(sRandom));
//                for(i = 0; i<16;i++)
//                { 
//                    sRandom[i] = (u8)rand();
//                    dataBuf.Message[i] = sRandom[i];
//                }
//                RequestEn = ACTIVE;
//                
//                sRequestPeriodCnt = 0;
//                gHandshakeEventFlag = eHandshake_Default;
//            }
//            break;
//        case eStep_GetSourceCap:
//            if(sRequestTimeoutCnt > 3)//请求3次未果
//            {
//                gFastChargStep = eStep_ChargeTypeCheck;
//                gHandshakeEventFlag = eHandshake_Err;
//                sRequestTimeoutCnt = 0;
//            }
//            else if(sRequestPeriodCnt > 20)//发送周期200ms
//            {
//                dataBuf.Header.bits.DataWordLen = 0;
//                dataBuf.Header.bits.MessageType = eFastCharge_GetSourceCapability;
//                DataByteLen = dataBuf.Header.bits.DataWordLen*4;
//                RequestEn = ACTIVE;
//                
//                sRequestPeriodCnt = 0;
//                gHandshakeEventFlag = eHandshake_Default;
//            }   
//            break;
//        case eStep_Request:
//            //检测到充电器移除的硬件信号需要2s，而充电器对电池包的在位检测极短
//            //快速拔插后，BMS无法及时检测到充电器移除，需要重启握手流程

//            
//            if(sRequestTimeoutCnt > 3)//请求3次未果
//            {
//                gFastChargStep = eStep_ChargeTypeCheck;
////                gApplyLoseFlag = ACTIVE;
//                gHandshakeEventFlag = eHandshake_Err;
//                sRequestTimeoutCnt = 0;
////                gFastChargStep = eStep_GetID;
////                gHandshakeEventFlag = eHandshake_Default;
////                sRequestTimeoutCnt = 0;
//            }
//            else if(sRequestPeriodCnt > 30)//发送周期500ms
//            {
////                testFlag++;
//                dataBuf.Header.bits.DataWordLen = 1;//1字，4字节
//                dataBuf.Header.bits.MessageType = eFastCharge_Request;
//                DataByteLen = dataBuf.Header.bits.DataWordLen*4;
//                //充电SOP
//                //================TEST=============================
////                static u32 testDelay = 0;
//                
//                VoltIn = 54600;
//                CurrIn = tSOPOutputData.Vxx_regenLimt_I*100;

//                if(CurrIn < 320)
//                {
//                    CurrIn = 0;
//                }
//                else
//                {
//                    CurrOut = RequestValueGet(sSourceCap.Current.bits.MinCurrValue*10, sSourceCap.Current.bits.StepRange*10, sSourceCap.Current.bits.MaxStepNum, CurrIn);
//                }
//                VoltOut = RequestValueGet(sSourceCap.Voltage1.bits.MinVoltValue*10, sSourceCap.Voltage1.bits.StepRange*5, sSourceCap.Voltage1.bits.MaxStepNum, VoltIn);

//                RequestVoltCurr.bits.Volt = VoltOut/5;//单位5mV,请求值需要满足最小32620mV，步进3625mV，0~8步进
//                RequestVoltCurr.bits.Current = CurrOut/10;//单位10mA,请求值需要满足最小320mA，步进160mA，0~31步进
//                gRequestVoltValue = RequestVoltCurr.bits.Volt;
//                gRequestCurrValue = RequestVoltCurr.bits.Current;
////                RequestVoltCurr.bits.Volt = 54370/5;//单位5mV,请求值需要满足最小320mA，步进160mA，0~31步进
////                RequestVoltCurr.bits.Current = 960/10;//单位10mA请求值需要满足最小32620mV，步进3625mV，0~8步进
//                RequestVoltCurr.bits.Reserved = 0;

//                dataBuf.Message[0] = (u8)(RequestVoltCurr.bytes>>24);
//                dataBuf.Message[1] = (u8)(RequestVoltCurr.bytes>>16);
//                dataBuf.Message[2] = (u8)(RequestVoltCurr.bytes>>8);
//                dataBuf.Message[3] = (u8)(RequestVoltCurr.bytes);
////                memcpy(dataBuf.Message,(u8*)&RequestVoltCurr.bytes,DataByteLen);
//                RequestEn = ACTIVE;
//                
//                sRequestPeriodCnt = 0;
//                gHandshakeEventFlag = eHandshake_Default;
//            }    
//            break;
//        default:
//            break;
//    }
////    if(testFlag > 10)
////    {
////        return;
////    }
//    //发送报文
//    if(ACTIVE == RequestEn)
//    {
//        dataBuf.Sop = FRAME_SOP;
//        
//        dataBuf.Header.bits.MessageID = sMessageNumher;
//        sMessageNumher++;
//        if(sMessageNumher > 7)
//        {
//            sMessageNumher = 0;
//        }
//        RequestBuf[0] = dataBuf.Sop;
//        RequestBuf[1] = (u8)(dataBuf.Header.bytes>>8);
//        RequestBuf[2] = (u8)dataBuf.Header.bytes;
//        if(DataByteLen > 0)
//        {
//            memcpy(&RequestBuf[3],dataBuf.Message,DataByteLen);
//        }
//        dataBuf.CRC16 = CRC16_USB(&RequestBuf[1], (2+DataByteLen) );
////        dataBuf.CRC16 = CRC16_USB((u8*)&dataBuf.Header.bytes, (2+DataByteLen) );
////        memcpy(RequestBuf,(u8*)&dataBuf.Sop, 3+DataByteLen);
//        RequestBuf[3+DataByteLen] = (u8)(dataBuf.CRC16>>8);
//        RequestBuf[4+DataByteLen] = (u8)dataBuf.CRC16;
//        Uart3TxQueue(eUart3, RequestBuf, (5+DataByteLen));  //数据发送
//        
//        sRequestPeriodCnt = 0;//清除周期计数
//        sRequestTimeoutCnt++;
//    }
//}
/********************************************************************************************************************
 * @name       
 * @param      
 * @return      
 * @retval    
 * @brief     按照outValue = minValue + stepRange*maxStepNum的格式对ValueIn进行转换，单位都为1mA或1mV
 * @attention 
 *******************************************************************************************************************/
//static u32 RequestValueGet(u32 minValue, u32 stepRange, u32 maxStepNum, u32 ValueIn)
//{
//    u32 outValue;
//    u32 step;
//    u32 mod;
//    u32 minOutValue = minValue;
//    u32 maxOutValue = minValue + stepRange*maxStepNum;
//    
//    
//    if(ValueIn < minOutValue)//超范围，用最小值
//    {
//        outValue = minOutValue;
//    }
//    else if(ValueIn > maxOutValue)//超范围，用最大值
//    {
//        outValue = maxOutValue;
//    }
//    else
//    {
//        //四舍五入求步数
//        mod = (ValueIn - minValue)%stepRange;
//        if( 2*mod <= stepRange )
//        {
//            step = (ValueIn - minValue)/stepRange;
//        }
//        else
//        {
//            step = (ValueIn - minValue)/stepRange+1;
//        }
//        
//        if(step > maxStepNum)//步数超范围，用最大值
//        {
//            step = maxStepNum;
//        }
//        //输出值=最小值+步进值*步数
//        outValue = minValue + stepRange*step;
//        
//    }
//    return outValue;
//}
/********************************************************************************************************************
 * @name       
 * @param      
 * @return      
 * @retval    
 * @brief     客户私有加密算法
 * @attention 
 *******************************************************************************************************************/
//static void AesEncrypt(u8* data, u8 dataLen)
//{
//    u8 i;
//    u8 sR0 = 0;
//    u8 sR1 = 0;
//    u8 sR2 = 0;
//    u8 sR3 = 0;
//    u16 gw_aes = 0;
//    u16 RR0 = 0x0000;
//    
//    gw_aes = CRC16_USB(data,dataLen);
//    for(i = 0; i < dataLen; i++)
//    {
//        RR0 += data[i];
//    }
//    gw_aes ^= RR0;
////step 1	//数据轮密钥加	
//    for(i = 0; i < dataLen; i++)
//    {
//        data[i] ^= K_MAP[i];
//    }
////step 2 字节代替
//    sR3 = gw_aes>>4 &0x03;
//    sR2 = gw_aes &0x03;
//    for(i = 0; i < dataLen; i++)
//    {
//        sR0 = data[i];
//        sR1 = (sR0 >> 4)&0X0F;      //H 4bits
//        sR0 &= 0X0F;                //L 4bits
//        data[i] = ((S_BOX[sR3][sR1]<<4) + S_BOX[sR2][sR0]);
//    }
////step 3 数据混编
//    sR3 = ((gw_aes >> 8) >> 6)&0X03;
//    while(sR3)
//    {
//        sR0 = data[0];
//		data[0] = data[1];
//		data[1] = data[2];
//		data[2] = data[3];
//		data[3] = sR0;
//		sR3--;
//    }
//	sR3 = ((gw_aes >> 8) >> 4)&0X03;
//	while(sR3)
//	{
//		sR0 = data[4];
//		data[4] = data[5];
//		data[5] = data[6];
//		data[6] = data[7];
//		data[7] = sR0;
//		sR3--;
//	}
//	sR3 = ((gw_aes >> 8) >> 2)&0X03;
//	while(sR3)
//	{
//		sR0 = data[8];
//		data[8] = data[9];
//		data[9] = data[10];
//		data[10] = data[11];
//		data[11] = sR0;
//		sR3--;
//	}
//	sR3 = (gw_aes >> 8)&0X03;
//	while(sR3)
//	{
//		sR0 = data[12];
//		data[12] = data[13];
//		data[13] = data[14];
//		data[14] = data[15];
//		data[15] = sR0;
//		sR3--;
//	}
//}
/********************************************************************************************************************
 * @name       
 * @param      
 * @return      
 * @retval    
 * @brief     
 * @attention 
 *******************************************************************************************************************/
//static u16 CRC16_USB(u8 *data, u16 len)
//{
//    u8 i;
//    u16 crc = 0xFFFF;
//    
//    while(len--)
//    {
//        crc ^= *data++;
//        for(i = 0; i < 8; ++i)
//        {
//            if(crc & 1)
//            {
//                crc = (crc >> 1) ^ 0xA001;
//            }
//            else
//            {
//                crc = (crc >> 1);
//            }
//        }
//    }
//    return ~crc;
//}
