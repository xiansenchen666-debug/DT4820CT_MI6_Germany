/************************************** (C) Copyright 2024-2024 De.Power,China. *************************************
 *                                                DE.POWER Co., Ltd                                                 
 *                                              Product R & D department                                            
 *                                                Software Department                                               
 *                                                All Rights Reserved.                                              
 ********************************************************************************************************************
 * @file            E_Lite_OTAHandle.c 
 * @brief           
 * @details         
 * @attention       
 * @author          zibin
 * @version         V1.00
 * @date            2024-04-02
 * @copyright       DE.POWER
 * *****************************************************************************************************************/
 
/* ******************************************************************************************************************
 * 头文件
 * *****************************************************************************************************************/
#include "E_Lite_OTAHandle.h"
#include <string.h>
#include "CrcLib.h"
#include "BSPFlash.h"
#include "UartLoadApp.h"
#include "BSPUart.h"
#include "BSPDriver.h"
#include "AFEManage.h"
#include "BSPExternFlash.h"
#include "Leqi_UartData.h"
#include "UserInfo.h"
//=======================================================================================
//=======================================================================================
//静态变量声明
//=======================================================================================
static t_EliteOTA_AnalyInfoTypeDef tEliteOTAAnalyInfo = {0};
static e_Elite_OTA_StepTypeDef Elite_OTAStep = e_Elite_OTAStep_Ready_03;         /*step默认e_Elite_OTAStep_Versions_02*/    
static uint8_t	EliteOTAEnterFlag = FALSE;                                          /*进入OTA模式的标志*/	
static uint8_t  EliteOTARestFlag = FALSE;										    /*OTA复位标志*/
static t_OTA_CheckTypeDef uOTACheck = {0};                                          /*校验结构体*/  
//=======================================================================================
//静态函数声明
//=======================================================================================
static void XModem_OTAHandle_BeforeStateSet(void);								    /*OTA升级前的准备工作*/
static void XModem_OTAHandle_ClearData(void);									    /*清空OTA数据*/

static void OTAStep_Ready_03_Handle(void)
{
    /*检测当前CMD是否是0x03*/
    if(tEliteOTAAnalyInfo.Reception_OTA_Msg_Cmd == 0x03)
    {
        /*检测合法性*/
        if(tEliteOTAAnalyInfo.Reception_OTA_Msg_Legal.MsgLegal == 0)
        {
            /*1.1.1.1检测文件大小是否异常-超出106k*/
           if( tEliteOTAAnalyInfo.FirmwareSize > FIRMWARE_MAX_SIZE)
           {
                /*应答未准备就绪*/
               tEliteOTAAnalyInfo.Rturn_OTA_Msg_Response_Code = Rturn_OTA_RSPONSECODE_Fault;
           }
           else
           {
               /*收到03指令擦除前两个块区域内容-为升级做准备*/
                GD25Q_SPIFLASH_EraseBlock(0x00);
                Delay(100);
                GD25Q_SPIFLASH_EraseBlock(ELITE_OTA_EraseBlockSize);
            
                /*应答准备就绪*/
               tEliteOTAAnalyInfo.Rturn_OTA_Msg_Response_Code = Rturn_OTA_RSPONSECODE_OK;
                /*Step跳转到e_Elite_OTAStep_Data_04*/
               Elite_OTAStep = e_Elite_OTAStep_Data_04;
           }                  
        }
        else/*报文不合法*/ 
        {
            /*应答未准备就绪*/

            tEliteOTAAnalyInfo.Rturn_OTA_Msg_Response_Code = Rturn_OTA_RSPONSECODE_Fault;
        }
    }
    else/*1.2 不是0x03  */
    {
        /*暂定返回错误 不响应*/
        /*是否超时退出？注意考虑不按流程发应该如何处理*/
    }
          
}
static void OTAStep_Data_04_Handle(void)
{
    /*检测当前CMD是否是0x04*/
    if(tEliteOTAAnalyInfo.Reception_OTA_Msg_Cmd == 0x04)
    {
        /*检测合法性*/
        if(tEliteOTAAnalyInfo.Reception_OTA_Msg_Legal.MsgLegal == 0)
        { 
            /*写入地址*/
            if(TRUE == GD25Q_SPIFLASH_WriteBuffer((u8*)tEliteOTAAnalyInfo.ReceptionData,tEliteOTAAnalyInfo.AddrOffset, tEliteOTAAnalyInfo.Reception_OTA_Msg_DataLen-4))
            {
                /*应答写入成功*/
                tEliteOTAAnalyInfo.Rturn_OTA_Msg_Response_Code = Rturn_OTA_RSPONSECODE_OK;
                /*计算累积的数据crc*/
                tEliteOTAAnalyInfo.CalculatingCrc16 =  CalCRC16WithInit(tEliteOTAAnalyInfo.ReceptionData, tEliteOTAAnalyInfo.Reception_OTA_Msg_DataLen - 4,tEliteOTAAnalyInfo.CalculatingCrc16);
                /*根据接收数据的 Data大小 计算累积接收数据大小*/
                tEliteOTAAnalyInfo.CalculatingFirmwareSize += (tEliteOTAAnalyInfo.Reception_OTA_Msg_DataLen-4);
                
                /*判断是否是最后一包数据 && 写入成功 待添加*/
                if(tEliteOTAAnalyInfo.CalculatingFirmwareSize >= tEliteOTAAnalyInfo.FirmwareSize)
                {
                    /*最后一帧接受完 Step跳转 e_Elite_OTAStep_Finish_05*/  
                    Elite_OTAStep = e_Elite_OTAStep_Finish_05;
                }  
            }
            else
            {
                /*应答写入失败*/

                tEliteOTAAnalyInfo.Rturn_OTA_Msg_Response_Code = Rturn_OTA_RSPONSECODE_Fault;
            }
            
                        /*该包数据写入Flash*/
                            /*检测flash写入结果*/
                                /*写入成功*/
                                    /*记录当前扇区写入成功的数据*/
                                    
                                /*写入失败*/
                                    /*擦除扇区后，再次写入该包数据
                                      连续两次擦写都失败了，才应答写入失败
                                    */
            
        }
        else/*校验不合法*/
        {
            /*应答写入失败*/

            tEliteOTAAnalyInfo.Rturn_OTA_Msg_Response_Code = Rturn_OTA_RSPONSECODE_Fault;
        }   
    }
    else
    {
       /*1.2 不是0x04  */ 
    }      
}
static void OTAStep_Finish_05_Handle(void)
{

    /*检测当前CMD是否是0x05*/
    if(tEliteOTAAnalyInfo.Reception_OTA_Msg_Cmd == 0x05)
    {
        /*检测合法性*/
        if(tEliteOTAAnalyInfo.Reception_OTA_Msg_Legal.MsgLegal == 0)
        { 
            /*比对04计算的整包CRC 与 03接*/
            if(tEliteOTAAnalyInfo.FirmwareCrc16 == tEliteOTAAnalyInfo.CalculatingCrc16)
            {
                /*写入校验位*/
                FlashReadSection(FLASH_APP_CHECK, (uint8_t*)&uOTACheck, sizeof(uOTACheck));                        //所有check读出来  
                uOTACheck.app2_crc = tEliteOTAAnalyInfo.CalculatingCrc16;
                uOTACheck.app2_size = tEliteOTAAnalyInfo.CalculatingFirmwareSize;
                uOTACheck.appCarryFlag = 0x0001;
                uOTACheck.crc = CalCRC16WithInit((uint8_t*)&uOTACheck, sizeof(uOTACheck)-2,0);

               if(FALSE == FlashWriteSection(FLASH_APP_CHECK, (uint8_t*)&uOTACheck, sizeof(uOTACheck)))            //写所有check信息
                {
                    if(FALSE == FlashWriteSection(FLASH_APP_CHECK, (uint8_t*)&uOTACheck, sizeof(uOTACheck)))
                    {
                       /*应答升级失败*/ 

                        tEliteOTAAnalyInfo.Rturn_OTA_Msg_Response_Code = Rturn_OTA_RSPONSECODE_Fault;
                        return ;  
                    }
                   
                }
                
                /*应答升级成功*/

                tEliteOTAAnalyInfo.Rturn_OTA_Msg_Response_Code = Rturn_OTA_RSPONSECODE_OK;
                
                /*设置复位标志*/
                EliteOTARestFlag = TRUE;
                /*应答完成后 复位进boot搬运---此处做个标志？响应完成了再复位  待完成 */
                /* 注意客户协议在完成升级成功后，不回复，接收到下一帧再回复。（为解决电控与仪表的时序问题，非BMS问题。） */
            } 
            else
            {
                /*不一致：应答升级失败*/ 

                tEliteOTAAnalyInfo.Rturn_OTA_Msg_Response_Code = Rturn_OTA_RSPONSECODE_Fault;
            }                                   
        }
        else/*校验不合法*/
        {
            /*应答升级失败*/ 

            tEliteOTAAnalyInfo.Rturn_OTA_Msg_Response_Code = Rturn_OTA_RSPONSECODE_Fault;
        }       
    }
    else
    {
      /*1.2 不是0x05  */  
    }

    /*最后一帧接受完 Step跳转 e_Elite_OTAStep_Ready_03*/  
    Elite_OTAStep = e_Elite_OTAStep_Ready_03;   
}
//=======================================================================================
//接口函数定义
//=======================================================================================
//=============================================================================
//函数名称: uint8_t LQ_Elite_OTAHandle_EnterUpgradProce(void)
//输入参数: void
//输出参数: void
//返回值  : TRUE：任务处理完毕允许发送，FALSE：任务处理失败，拒绝发送
//功能描述:	进入OTA升级流程
//注意事项: void
//=============================================================================
uint8_t LQ_Elite_OTAHandle_EnterUpgradProce(void)
{
    /*OTA进入前操作*/
    XModem_OTAHandle_BeforeStateSet();

    /*升级处理状态机*/
    switch(Elite_OTAStep)
    {
        case e_Elite_OTAStep_Ready_03:	                /*查电池是否就绪*/
        {
            OTAStep_Ready_03_Handle();
        }
        break;
        case e_Elite_OTAStep_Data_04:					/*升级数据交互*/
        {
            OTAStep_Data_04_Handle();

        }
        break;
        case e_Elite_OTAStep_Finish_05:			        /*升级完成*/
        {
           OTAStep_Finish_05_Handle();
        }
        break;

        default:
        {
            Elite_OTAStep = e_Elite_OTAStep_Ready_03;
        }
        break;
    }
    return TRUE;
}

//=============================================================================
//函数名称: uint8_t LQ_Elite_OTAProtocolJudge(uint8_t *rxBuffer, uint8_t rxLength)
//输入参数: uint8_t *rxBuffer：接收Buffer的数据
//					uint8_t  rxLength：接收Buffer的长度
//输出参数: void
//返回值  : uint8_t true：是升级数据。false：不是升级数据
//功能描述: 判断数据是否为升级数据
//注意事项: void
//=============================================================================
uint8_t LQ_Elite_OTAProtocolJudge(uint8_t *rxBuffer, uint8_t rxLength)
{
    uint16_t crcCal = 0;
    uint16_t length = 0;
    uint16_t Datalength = 0;
    uint16_t Deal_length = 0;

    /*清除上一次报文相关信息*/
    tEliteOTAAnalyInfo.Reception_OTA_Msg_Cmd = 0;
    tEliteOTAAnalyInfo.Reception_OTA_Msg_DataLen = 0;
    memset(&tEliteOTAAnalyInfo.Reception_OTA_Msg_Legal,0,sizeof(tEliteOTAAnalyInfo.Reception_OTA_Msg_Legal));

    tEliteOTAAnalyInfo.Rturn_OTA_Msg_Response_Code = 0;
    tEliteOTAAnalyInfo.AddrOffset = 0;   
    memset(&tEliteOTAAnalyInfo.ReceptionData,0,sizeof(tEliteOTAAnalyInfo.ReceptionData));
    tEliteOTAAnalyInfo.ReceptionDataCrc16Before = 0;
    tEliteOTAAnalyInfo.ReceptionDataCrc16Later = 0;
    tEliteOTAAnalyInfo.Block_Remaining = 0;
    /*检测报文长度-------------------------------------------------------*/
    if(rxLength > MAX_LQ_DATA_LEN)
    {
        return FALSE;  
    } 
    /*检测命令字*/
    if(rxBuffer[2] != 0x03   //升级请求//升级前查询版本rxBuffer[2] != 0x02 
        && rxBuffer[2] != 0x04   //升级数据传输
        && rxBuffer[2] != 0x05)  //升级完成
    {
        return FALSE; 
    }
    
    /*检测帧头*/
    if(rxBuffer[length++] != LQ_RequestHEAD)
    {
        tEliteOTAAnalyInfo.Reception_OTA_Msg_Legal.bits.HeadNoLegal = 1;
    }
    /*检测设备号*/
    if(rxBuffer[length++] != LQ_CommToBmsAddr)
    {
        tEliteOTAAnalyInfo.Reception_OTA_Msg_Legal.bits.AddrNoLegal = 1;
    }
    tEliteOTAAnalyInfo.Reception_OTA_Msg_Cmd = rxBuffer[length];    /*存储Cmd*/
    length++;
  
    /*获取Data数据域长度*/
    Datalength = rxBuffer[length];   
    tEliteOTAAnalyInfo.Reception_OTA_Msg_DataLen = Datalength;          /*存储Data域长度*/

    /*----------------------检测CRC--------------------------*/
    //计算校验
    crcCal = CalCRC16(rxBuffer, length + 1 + Datalength);
	length += Datalength + 1;
    //错误检测
    if((crcCal >> 8) != rxBuffer[length++]
        ||(crcCal & 0xFF) != rxBuffer[length])
    {
        tEliteOTAAnalyInfo.Reception_OTA_Msg_Legal.bits.CrcNoLegal = 1;
    }
    /*检测合法性*/
    if(tEliteOTAAnalyInfo.Reception_OTA_Msg_Legal.MsgLegal == 0)
    {
        /*接收数据内容预填充*/  
        if(tEliteOTAAnalyInfo.Reception_OTA_Msg_Cmd == 0x03)
        {
            Deal_length = length - sizeof(tEliteOTAAnalyInfo.FirmwareSize)-1; 
            memcpy(&tEliteOTAAnalyInfo.FirmwareSize, &rxBuffer[Deal_length],sizeof(tEliteOTAAnalyInfo.FirmwareSize)); 
            Deal_length -= sizeof(tEliteOTAAnalyInfo.FirmwareCrc16);
            memcpy(&tEliteOTAAnalyInfo.FirmwareCrc16, &rxBuffer[Deal_length],sizeof(tEliteOTAAnalyInfo.FirmwareCrc16)); 
        }
        if(tEliteOTAAnalyInfo.Reception_OTA_Msg_Cmd == 0x04)
        {
            Deal_length = length - (Datalength -4)-1;
            memcpy(&tEliteOTAAnalyInfo.ReceptionData, &rxBuffer[Deal_length],Datalength-4);
            Deal_length -= sizeof(tEliteOTAAnalyInfo.AddrOffset);
            memcpy(&tEliteOTAAnalyInfo.AddrOffset, &rxBuffer[Deal_length],sizeof(tEliteOTAAnalyInfo.AddrOffset));
        }
    }
    
    return TRUE;
}

//=============================================================================
//函数名称: void LQ_Elite_OTAHandle_PackSendData(uint8_t* sendBuffer, uint8_t *sendLen)
//输入参数: uint8_t *sendBuffer：发送缓冲区
//					uint8_t	*sendLen：发送缓冲区长度
//输出参数: void
//返回值  : void
//功能描述:	装填OTA回复数据
//注意事项: void
//=============================================================================
void LQ_Elite_OTAHandle_PackSendData(uint8_t* sendBuffer, uint8_t *sendLen)
{
    uint16_t length = 0;
    u16 Crc = 0;
    
    /*-------------------装填回应报文--------------------------*/
    //------帧头
    sendBuffer[length++] = LQ_RequestHEAD;			
    //------地址
    sendBuffer[length++] = LQ_CommToMasterAddr;			 
    //------CMD位
    sendBuffer[length++] = tEliteOTAAnalyInfo.Reception_OTA_Msg_Cmd;
    
    //数据长度
    sendBuffer[length++] = 1;   //响应码长度
    //响应码
    sendBuffer[length++] = tEliteOTAAnalyInfo.Rturn_OTA_Msg_Response_Code;

    //校验位
    Crc = CalCRC16(sendBuffer,length);
    sendBuffer[length] = Crc >> 8;
    length++;
    sendBuffer[length] = Crc & 0xFF;
    
    *sendLen = length + 1;
    
    return ;
}

//==============================================================================
//函数名称: uint8_t LQ_Elite_OTAHandle_GetEnterFlag(void)
//输入参数: void
//输出参数: void
//返回值  : TRUE：处于OTA模式中，FALSE：不处于OTA模式中
//功能描述: 获取OTA进入标志
//注意事项:
//==============================================================================
uint8_t LQ_Elite_OTAHandle_GetEnterFlag(void)
{
    return EliteOTAEnterFlag;
}

//==============================================================================
//函数名称: void LQ_Elite_OTA_EnterTimeOut(uint32_t time)
//输入参数: uint32_t time 0:(启动解除OTA标志任务)，非0:设置OTA超时时间。
//输出参数: void
//返回值  : TRUE：处于OTA模式中，FALSE：不处于OTA模式中
//功能描述: 设置OTA超时时间，达到超时时间退出升级流程
//注意事项: 放入1s任务调度周期内
//==============================================================================
void LQ_Elite_OTA_EnterTimeOut(uint32_t time)
{
    static uint32_t remainTime = 0;

    /*time不为0，则更新计时数据--------------------------------*/
    if(time != 0)
    {
        remainTime = time;
    }

    /*解除OTA标志任务------------------------------------------*/
    if(TRUE == EliteOTAEnterFlag)
    {
        if(0 == remainTime)
        {
            //解除阻塞标志
            EliteOTAEnterFlag = FALSE;

            //清空OTA存储参数
            XModem_OTAHandle_ClearData();
        }
        else
        {
            remainTime--;
        }
    }
}

//==============================================================================
//函数名称: void LQ_Elite_OTAHandle_RestAPPOperation(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 控制OTA成功后的复位操作
//注意事项: 放入1s任务调度周期内
//==============================================================================
void LQ_Elite_OTAHandle_RestAPPOperation(void)
{
    static uint8_t count = 0;

    if(EliteOTARestFlag)
    {
        count++;           
        if(count > 1)
        {   
            void BSP_ENTER_CRITICAL(void);
            ResetPro();
        }
    }
    else
    {
        count = 0;
    }

    return ;
}

//=======================================================================================
//静态函数定义
//=======================================================================================
//==============================================================================
//函数名称: static void XModem_OTAHandle_BeforeStateSet(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: OTA升级前的准备工作
//注意事项:
//==============================================================================
static void XModem_OTAHandle_BeforeStateSet(void)
{
    /*OTA*/
    EliteOTAEnterFlag = TRUE;
    LQ_Elite_OTA_EnterTimeOut(5);

    /*回复标记默认为否定*/
    tEliteOTAAnalyInfo.Rturn_OTA_Msg_Response_Code = Rturn_OTA_RSPONSECODE_Fault;
}


//==============================================================================
//函数名称: static void XModem_OTAHandle_ClearData(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 清空升级相关数据
//注意事项: void
//==============================================================================
static void XModem_OTAHandle_ClearData(void)
{   
    Elite_OTAStep = e_Elite_OTAStep_Ready_03;
    
    /*清除上一次报文相关信息*/
    tEliteOTAAnalyInfo.Reception_OTA_Msg_Cmd = 0;
    tEliteOTAAnalyInfo.Reception_OTA_Msg_DataLen = 0;
    memset(&tEliteOTAAnalyInfo.Reception_OTA_Msg_Legal,0,sizeof(tEliteOTAAnalyInfo.Reception_OTA_Msg_Legal));

    tEliteOTAAnalyInfo.Rturn_OTA_Msg_Response_Code = 0;
    tEliteOTAAnalyInfo.AddrOffset = 0;   
    memset(&tEliteOTAAnalyInfo.ReceptionData,0,sizeof(tEliteOTAAnalyInfo.ReceptionData));
    tEliteOTAAnalyInfo.CalculatingCrc16 = 0;
    tEliteOTAAnalyInfo.CalculatingFirmwareSize = 0;
    tEliteOTAAnalyInfo.FirmwareCrc16 = 0;
    tEliteOTAAnalyInfo.FirmwareSize = 0;
    tEliteOTAAnalyInfo.ReceptionDataCrc16Before = 0;
    tEliteOTAAnalyInfo.ReceptionDataCrc16Later = 0;
    tEliteOTAAnalyInfo.Block_Remaining = 0;
    EliteOTARestFlag = FALSE;
}

//========================================FILE END=======================================
