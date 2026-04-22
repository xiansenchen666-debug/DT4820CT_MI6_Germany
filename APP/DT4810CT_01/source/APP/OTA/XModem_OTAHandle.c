//=======================================Copyright(c)===========================================
//                               欣动能源科技股份有限公司
//                                      产品研发部
//                                      软件部
//--------------------------------------文件信息-----------------------------------------------
//文件名:  XModem_OTAHandle.c
//创建人:  谢皓文
//时  间:
//功  能:	 XModem形式的OTA升级流程
//说  明:  无
//=============================================================================================

//=======================================================================================
//头文件
//=======================================================================================
#include "XModem_OTAHandle.h"
#include <string.h>
#include "CrcLib.h"
#include "BSPFlash.h"
#include "UartLoadApp.h"
#include "BSPUart.h"
#include "BSPDriver.h"
#include "AFEManage.h"
#include "BSPExternFlash.h"
#include "Record.h"
//=======================================================================================
//宏参数设定
//=======================================================================================
//=======================================================================================
//常量

//=======================================================================================
/*追觅OTA命令------------------------------------------*/
/*接收相关命令*/
static const char OTAHandle_Order[e_XModemOTAAscii_MaxLength][XMODEM_OTA_ASCII_MAX_LEN] = {
                                                                    "down rd_info\r\0"												//读断点信息
                                                                    ,	"down get_ver\r\0"											//获取版本号命令
                                                                    , "down dfu_active\r\0"											//激活信号
                                                                    , "down nvm_write\0"											//BT发地址信息
                                                                    , "down wr_info\0"												//BT写断点信息
                                                                    , "down dfu_verify\r\0"											//BT固件签名认证
                                                                    , {XMODEM_EOT, '\0'}											//EOT
};

/*发送相关命令*/
static const char OTAHandle_Reply[e_XModemOTAReply_MaxLength][XMODEM_OTA_ASCII_MAX_LEN] = {
    "ok\r\0"                                                            //回复确认
    , "error\r\0"                                                       //回复错误
    , {XMODEM_ACK, '\0'}											//升级回复确认
    , {XMODEM_NAK, '\0'}											//升级回复错误
    , "ok 0000000000\r\0 "										//回应读断点信息
    , "0002\r\0"															//追觅测试-读主控版本号
    , {XMODEM_CAN, '\0'}											//升级取消
    , {"down ok\r\0"}												//升级成功
};

//=======================================================================================
//静态变量声明
//=======================================================================================
static t_XModemOTA_FrameInfoTypeDef tXModemOTAFrameInfo;										/*OTA报文原始信息*/
static t_XModemOTA_AnalyInfoTypeDef tXModemOTAAnalyInfo;										/*OTA报文解析后的信息*/

static uint8_t	xModemOTAEnterFlag = FALSE;																	/*OTA进入标志*/
//u8 OTA_Start_Flag =0;
//TRUE：进入OTA，FLASE：退出OTA

static uint16_t APP2FalshCRC_Arry[60]= {0xFF};//从50改为60，当固件超过100k(50*2)时，该数组会溢出
static uint16_t APPCOMCRC_Arry[60]= {0xFF};//从50改为60，当固件超过100k(50*2)时，该数组会溢出

static uint8_t xModemOTA_C = FALSE;																				/*循环发送"C"标志*/
//TRUE：发送C，FLASE：不发送C

static t_SectionWriteManage tWriteManage;																	/*写Flash管理结构体*/
static t_SectionWriteManage tReadManage;																	/*写Flash管理结构体*/
static uint8_t xModemOTARestFlag = FALSE;																	/*OTA复位标志*/

//=======================================================================================
//静态函数声明
//=======================================================================================
static void XModem_OTAHandle_BeforeStateSet(void);													//OTA升级前的准备工作
static void XModem_OTAHandle_Start(void);																		//OTA升级开始任务
static void XModem_OTAHandle_Check(void);																		//OTA升级开始任务
static void XModem_OTAHandle_Underway(void);																//OTA升级中任务
static uint8_t XModem_OTAHandle_UpgradeControl(void);												//OTA升级管控模块
static uint8_t StoreSectionToWrite(uint32_t addr, 													//OTA写管理函数
                                   uint8_t * buffer,
                                   uint32_t len,
                                   uint8_t finish_flag);

static void WriteManageClear(void);																					//OTA写管理函数清除
static void XModem_OTAHandle_ClearData(void);																//清空OTA数据
static void XModem_OTAHandle_UpgradeFrameFinshHandle(void);									//OTA一帧结束后的处理模块

//=======================================================================================
//接口函数定义
//=======================================================================================
//=============================================================================
//函数名称: uint8_t XModem_OTAHandle_EnterUpgradProce(void)
//输入参数: void
//输出参数: void
//返回值  : TRUE：任务处理完毕允许发送，FALSE：任务处理失败，拒绝发送
//功能描述:	进入OTA升级流程
//注意事项: void
//=============================================================================
uint8_t XModem_OTAHandle_EnterUpgradProce(void)
{
    /*OTA进入前操作*/
    XModem_OTAHandle_BeforeStateSet();

    /*进入OTA升级进程*/
    /*Ascii数据----------------------------------------------*/
    if(e_XModemOTAFrameType_ASCII == tXModemOTAAnalyInfo.eXModemOTAFrameType)
    {
        /*读断点信息*/
        if(e_XModemOTAAscii_ReadBreakpoint == tXModemOTAAnalyInfo.eXModemOTAAsciiType)
        {
            tXModemOTAAnalyInfo.eXModemOTAReplyType = e_XModemOTAReply_RD_INFO;
        }
        /*激活信号*/
        else if(e_XModemOTAAscii_Active == tXModemOTAAnalyInfo.eXModemOTAAsciiType)
        {
            tXModemOTAAnalyInfo.eXModemOTAReplyType = e_XModemOTAReply_OK;
        }
        /*读版本号*/
        else if(e_XModemOTAAscii_GetVersion == tXModemOTAAnalyInfo.eXModemOTAAsciiType)
        {
            tXModemOTAAnalyInfo.eXModemOTAReplyType = e_XModemOTAReply_Version;
        }
        /*BT发地址信息*/
        else if(e_XModemOTAAscii_NVM_Write == tXModemOTAAnalyInfo.eXModemOTAAsciiType)
        {
            tXModemOTAAnalyInfo.eXModemOTAReplyType = e_XModemOTAReply_OK;
            
            xModemOTA_C = TRUE;

        }
        /*BT写断点信息*/
        else if(e_XModemOTAAscii_Wr_Info == tXModemOTAAnalyInfo.eXModemOTAAsciiType)
        {
            tXModemOTAAnalyInfo.eXModemOTAReplyType = e_XModemOTAReply_OK;
        }
        /*BT固件签名认证*/
        else if(e_XModemOTAAscii_DFU_Verify == tXModemOTAAnalyInfo.eXModemOTAAsciiType)
        {
            tXModemOTAAnalyInfo.eXModemOTAReplyType = e_XModemOTAReply_OK;
        }
        /*EOT回复*/
        else if(e_XModemOTAAscii_EOT == tXModemOTAAnalyInfo.eXModemOTAAsciiType)
        {
            tXModemOTAAnalyInfo.eXModemOTAReplyType = e_XModemOTAReply_ACK;
        }
        else
        {
            tXModemOTAAnalyInfo.eXModemOTAReplyType = e_XModemOTAReply_Cancel;
        }
    }
    /*常规帧数据----------------------------------------------*/
    else if(e_XModemOTAFrameType_FREAME == tXModemOTAAnalyInfo.eXModemOTAFrameType)
    {
        xModemOTA_C = FALSE;

        /*升级管控模块*/
        if(FALSE == XModem_OTAHandle_UpgradeControl())
        {
            return TRUE;
        }

        /*正常升级模块*/
        switch(tXModemOTAAnalyInfo.step)
        {
        case e_XModemOTAStep_Start:					//开始升级
        {
            XModem_OTAHandle_Start();
        }
        break;

        case e_XModemOTAStep_Check:				//升级校验位
        {
            XModem_OTAHandle_Check();
        }
        break;

        case e_XModemOTAStep_Underway:			//升级中
        {
            XModem_OTAHandle_Underway();          
            /* 客户协议在升级成功后，不回复，接收到下一帧再回复。（为解决电控与仪表的时序问题，非BMS问题。） */
            if(xModemOTARestFlag == TRUE)
            {
               return FALSE;       
            }
        }
        break;

        default:
        {
            tXModemOTAAnalyInfo.step = e_XModemOTAStep_ASCII;
        }
        break;
        }
        /* 一帧写入完成，处理模块 */
        XModem_OTAHandle_UpgradeFrameFinshHandle();
    }
    /*错误情况----------------------------------------------*/
    else
    {
        tXModemOTAAnalyInfo.eXModemOTAReplyType = e_XModemOTAReply_NAK;
    }
    return TRUE;
}

//=============================================================================
//函数名称: uint8_t XModem_OTAHandle_DataSelect(uint8_t *rxBuffer, uint8_t rxLength)
//输入参数: uint8_t *rxBuffer：接收Buffer的数据
//					uint8_t  rxLength：接收Buffer的长度
//输出参数: void
//返回值  : uint8_t true：是升级数据。false：不是升级数据
//功能描述: 判断数据是否为升级数据
//注意事项: void
//=============================================================================
uint8_t XModem_OTAHandle_DataSelect(uint8_t *rxBuffer, uint8_t rxLength)
{
    uint8_t i = 0;
    uint16_t crcCal = 0xaa;
    uint16_t length = 0;
    uint8_t revAgid = 0xbb;

    /*错误判断-------------------------------------------------------*/
    if(rxLength > 255)
    {
        return FALSE;
    }

    /*ascii命令接收判断----------------------------------------------*/
    if(rxLength <= XMODEM_OTA_ASCII_MAX_LEN)
    {
        for(i = 0; i < e_XModemOTAAscii_MaxLength; ++i)
        {
            if(STRING_EQUALITY == strncmp((const char *)rxBuffer, OTAHandle_Order[i], strlen(OTAHandle_Order[i])))
            {
                tXModemOTAAnalyInfo.eXModemOTAFrameType = e_XModemOTAFrameType_ASCII;
                tXModemOTAAnalyInfo.eXModemOTAAsciiType = (e_XModemOTA_AsciiTypeDef)i;
                return TRUE;
            }
        }
    }

    /*XModem升级命令接收判断---------------------------------------------------*/
    /*装填数据*/
    memset(&tXModemOTAFrameInfo, 0, sizeof(tXModemOTAFrameInfo));
    tXModemOTAFrameInfo.head = rxBuffer[length++];
    if(XMODEM_SOH != tXModemOTAFrameInfo.head)
    {
        return FALSE;
    }
    tXModemOTAFrameInfo.id = rxBuffer[length++];
    tXModemOTAFrameInfo.agid = rxBuffer[length++];
    tXModemOTAFrameInfo.crc16 =  ((uint16_t)rxBuffer[rxLength - length + 1] << 8 & 0xff00)				\
                                 | ((uint16_t)rxBuffer[rxLength - length + 2] & 0x00ff);
    tXModemOTAFrameInfo.dataLen = rxLength - sizeof(tXModemOTAFrameInfo.crc16) - length;
    if(tXModemOTAFrameInfo.dataLen >= XMODEM_OTA_DATA_MAX_LEN)
    {
        return FALSE;
    }
    memcpy(&tXModemOTAFrameInfo.data[0], &rxBuffer[length], tXModemOTAFrameInfo.dataLen);

    /*解析数据*/
    crcCal = CRC16_XMODEM(tXModemOTAFrameInfo.data, tXModemOTAFrameInfo.dataLen);

    /*判断数据是否合规*/

    revAgid = (~tXModemOTAFrameInfo.agid);

    if(	 tXModemOTAFrameInfo.id != revAgid
            || tXModemOTAFrameInfo.crc16 != crcCal)
    {
        return FALSE;
    }

    /*验证成功，装填信息*/
    tXModemOTAAnalyInfo.eXModemOTAFrameType = e_XModemOTAFrameType_FREAME;
    return TRUE;
}

//=============================================================================
//函数名称: void XModem_OTAHandle_PackSendData(uint8_t* sendBuffer, uint8_t *sendLen)
//输入参数: uint8_t *sendBuffer：发送缓冲区
//					uint8_t	*sendLen：发送缓冲区长度
//输出参数: void
//返回值  : void
//功能描述:	装填OTA回复数据
//注意事项: void
//=============================================================================
void XModem_OTAHandle_PackSendData(uint8_t* sendBuffer, uint8_t *sendLen)
{
    int i = 0;

    /*常规回复----------------------------------*/
    for(i = 0; i < strlen(OTAHandle_Reply[tXModemOTAAnalyInfo.eXModemOTAReplyType]); ++i)
    {
        sendBuffer[i] = OTAHandle_Reply[tXModemOTAAnalyInfo.eXModemOTAReplyType][i];
    }

    *sendLen = i;

    return ;
}

//==============================================================================
//函数名称: uint8_t XModem_OTAHandle_GetEnterFlag(void)
//输入参数: void
//输出参数: void
//返回值  : TRUE：处于OTA模式中，FALSE：不处于OTA模式中
//功能描述: 获取OTA进入标志
//注意事项:
//==============================================================================
uint8_t XModem_OTAHandle_GetEnterFlag(void)
{
    return xModemOTAEnterFlag;
}

//==============================================================================
//函数名称: void XModem_OTA_EnterTimeOut(uint32_t time)
//输入参数: uint32_t time 0:(启动解除OTA标志任务)，非0:设置OTA超时时间。
//输出参数: void
//返回值  : TRUE：处于OTA模式中，FALSE：不处于OTA模式中
//功能描述: 设置OTA超时时间，达到超时时间退出升级流程
//注意事项: 放入1s任务调度周期内
//==============================================================================
void XModem_OTA_EnterTimeOut(uint32_t time)
{
    static uint32_t remainTime = 0;

    /*time不为0，则更新计时数据--------------------------------*/
    if(time != 0)
    {
        remainTime = time;
    }

    /*解除OTA标志任务------------------------------------------*/
    if(TRUE == xModemOTAEnterFlag)
    {
        if(0 == remainTime)
        {
            //解除阻塞标志
            xModemOTAEnterFlag = FALSE;

            //清空OTA存储参数
            XModem_OTAHandle_ClearData();
        }
        else
        {
            remainTime--;
        }
    }
    else
    {
        xModemOTA_C = FALSE;
    }

}

//==============================================================================
//函数名称: void XModem_OTAHandle_RestAPPOperation(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 控制OTA成功后的复位操作
//注意事项: 放入1s任务调度周期内
//==============================================================================
void XModem_OTAHandle_RestAPPOperation(void)
{
    static uint8_t count = 0;

    if(xModemOTARestFlag)
    {
        count++; 

        if(count > 2)
        {
            RecordRtcTime();
            ResetPro();
        }
    }
    else
    {
        count = 0;
    }

    return ;
}

//==============================================================================
//函数名称: uint8_t XModem_OTAHandle_GetSendC(void)
//输入参数: void
//输出参数: void
//返回值  : TURE：循环发送C。FALSE：不发送C。
//功能描述: 发送C任务
//注意事项: 放入1s任务调度周期内
//==============================================================================
uint8_t XModem_OTAHandle_GetSendC(void)
{
    return xModemOTA_C;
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
    xModemOTAEnterFlag = TRUE;
    XModem_OTA_EnterTimeOut(10);
//    RecordRtcTime();
    /*回复标记默认为Error*/
    tXModemOTAAnalyInfo.eXModemOTAReplyType = e_XModemOTAReply_Error;

}

//==============================================================================
//函数名称: static void XModem_OTAHandle_Start(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: OTA升级开始任务
//注意事项:
//==============================================================================
static void XModem_OTAHandle_Start(void)
{
  
    uint16_t length = 12;								//有用信息偏移量为12
    uint8_t	 i = 0;
//    uint8_t  PackNumRemainder = 0;

    /*错误判断----------------------------------------------------*/
    if(tXModemOTAFrameInfo.id != 1)
    {
        tXModemOTAAnalyInfo.eXModemOTAReplyType = e_XModemOTAReply_ACK;
        return ;
    }

    /*解析数据------------------------------------------------------*/
    /*解析包大小数据*/
    tXModemOTAAnalyInfo.firmwareSize =  (((uint32_t)tXModemOTAFrameInfo.data[length] << 24) & 0xff000000)
                                        | (((uint32_t)tXModemOTAFrameInfo.data[length+1] << 16) & 0x00ff0000)
                                        |	(((uint32_t)tXModemOTAFrameInfo.data[length+2] << 8) & 0x0000ff00)
                                        |	((uint32_t)tXModemOTAFrameInfo.data[length+3] & 0x000000ff);
    
//    if((tXModemOTAAnalyInfo.firmwareSize % EXFLASH_PAGE_SIZE)>0)
//    {
//        PackNumRemainder = 1;
//    }
//    else
//    {
//        PackNumRemainder = 0;
//    }
    
    tXModemOTAAnalyInfo.firmwarePackNum = (tXModemOTAAnalyInfo.firmwareSize / FLASH_PAGE_SIZE);
    length += 4;

    /*解析包CRC数据*/
    tXModemOTAAnalyInfo.firmwareCrc16 = ((uint16_t)(tXModemOTAFrameInfo.data[length] << 8) & 0xff00)
                                        |	((uint16_t)(tXModemOTAFrameInfo.data[length+1]) & 0x00ff);

    length += 2;
    /*解析版本数据*/
    for(i = 0; i < XMODEM_OTA_VERSION_MAX_LEN; ++i)
    {
            if(0xff == tXModemOTAFrameInfo.data[length])
            {
                    tXModemOTAAnalyInfo.firmwareVersion[i] = '\0';
                   break;
            }
           tXModemOTAAnalyInfo.firmwareVersion[i] = tXModemOTAFrameInfo.data[length++];
   }
    /*回应设置------------------------------------------------------*/
    if(  0 == tXModemOTAAnalyInfo.firmwarePackNum											//包大小为0
            && tXModemOTAAnalyInfo.firmwarePackNum > FLASH_APP_MAX_SIZE)		//包大小超过106KB，不允许升级
    {
   
        tXModemOTAAnalyInfo.eXModemOTAReplyType = e_XModemOTAReply_Cancel;
    }
    else
    {
        tXModemOTAAnalyInfo.eXModemOTAReplyType = e_XModemOTAReply_ACK;
    }
    return ;
}

//==============================================================================
//函数名称: static void XModem_OTAHandle_Check(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: OTA升级校验任务
//注意事项:
//==============================================================================
static void XModem_OTAHandle_Check(void)
{
    const char Manufac_Name_Check[] = "DEPRD5C";								//厂商版本号：DEPR
    //串并数    ：D5（13S5P）
    //硬件版本号：C（ST芯片、亿纬电芯）
    uint16_t length = 0;
    uint8_t i = 0;

    /*累加CRC-----------------------------------------------------*/
    tXModemOTAAnalyInfo.firmwareCalcCrc16 = \
            CRC16_XMODEM_SUM(tXModemOTAAnalyInfo.firmwareCalcCrc16, tXModemOTAFrameInfo.data, tXModemOTAFrameInfo.dataLen);
    
    /*错误判断----------------------------------------------------*/
    if(tXModemOTAFrameInfo.id != 1)
    {
        tXModemOTAAnalyInfo.eXModemOTAReplyType = e_XModemOTAReply_ACK;
        return ;
    }

    /*解析数据------------------------------------------------------*/
    /* 校验厂商版本号 */
    for(i = 0; i < strlen(Manufac_Name_Check); i++)
    {
        if(Manufac_Name_Check[i] != tXModemOTAFrameInfo.data[length])
        {
            //最后一位为芯片校验位，按照与小米约定协议，直接返回升级成功
            if(i == strlen(Manufac_Name_Check) - 1)
            {
                tXModemOTAAnalyInfo.eXModemOTAReplyType = e_XModemOTAReply_Finish;
            }
            else
            {
                tXModemOTAAnalyInfo.eXModemOTAReplyType = e_XModemOTAReply_Cancel;
            }
            return ;
        }
        length += 1;
    }
    /* 接收固件crc */
    /*解析包大小数据*/
    tXModemOTAAnalyInfo.firmwareBinSize =  (((uint32_t)tXModemOTAFrameInfo.data[length] << 24) & 0xff000000)
                                           |    (((uint32_t)tXModemOTAFrameInfo.data[length+1] << 16) & 0x00ff0000)
                                           |    (((uint32_t)tXModemOTAFrameInfo.data[length+2] << 8) & 0x0000ff00)
                                           |    ((uint32_t)tXModemOTAFrameInfo.data[length+3] & 0x000000ff);

    length += 4;

    /*解析包CRC数据*/
    tXModemOTAAnalyInfo.firmwareBinCrc16 = ((uint16_t)(tXModemOTAFrameInfo.data[length] << 8) & 0xff00)
                                           |	((uint16_t)(tXModemOTAFrameInfo.data[length+1]) & 0x00ff);
    length += 2;

    /*回应设置------------------------------------------------------*/
    if(0 != tXModemOTAAnalyInfo.firmwareBinSize%FLASH_PAGE_SIZE)						//包大小必须对4096整除
    {
        tXModemOTAAnalyInfo.eXModemOTAReplyType = e_XModemOTAReply_Cancel;
    }
    else
    {
        tXModemOTAAnalyInfo.eXModemOTAReplyType = e_XModemOTAReply_ACK;
    }

    return;
}

//==============================================================================
//函数名称: static void XModem_OTAHandle_Underway(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: OTA升级中任务
//注意事项:
//==============================================================================
static void XModem_OTAHandle_Underway(void)
{
    uint32_t addr = 0;
    uint16_t crcCal = 0xff;
    uint16_t COM_crcCal = 0xff;
    u_OTA_CheckTypeDef uOTACheck;


    tXModemOTAAnalyInfo.eXModemOTAReplyType = e_XModemOTAReply_NAK;

    /*计算地址*/
    addr = ((tXModemOTAAnalyInfo.currentPackNum - 2) * FLASH_PAGE_SIZE
            + (tXModemOTAAnalyInfo.currentId - 1) * XMODEM_OTA_DATA_LEN);
    /*写入地址*/
    if(TRUE == StoreSectionToWrite(addr, tXModemOTAFrameInfo.data, tXModemOTAFrameInfo.dataLen, FALSE))
    {
        /*设置回复*/
        tXModemOTAAnalyInfo.eXModemOTAReplyType = e_XModemOTAReply_ACK;
        /*累加发送CRC的数据*/
        tXModemOTAAnalyInfo.firmwareCalcCrc16 =     \
            CRC16_XMODEM_SUM(tXModemOTAAnalyInfo.firmwareCalcCrc16, tXModemOTAFrameInfo.data, tXModemOTAFrameInfo.dataLen);

        /*判断地址是否为最后一包*/
        if((tXModemOTAAnalyInfo.currentPackNum == tXModemOTAAnalyInfo.firmwarePackNum + 1)
            && (tXModemOTAAnalyInfo.currentId == 16))//TEST_ZMG
        {
            /*进行整包APP2crc校验*/
            crcCal = CRC16_XMODEM((uint8_t *)APP2FalshCRC_Arry,((tXModemOTAAnalyInfo.currentPackNum-2)*2  ));
            /*进行通信crc校验*/
            COM_crcCal = CRC16_XMODEM((uint8_t *)APPCOMCRC_Arry,((tXModemOTAAnalyInfo.currentPackNum-2) *2));
            if((tXModemOTAAnalyInfo.firmwareCalcCrc16 != tXModemOTAAnalyInfo.firmwareCrc16 )|| crcCal != COM_crcCal)
            {
                /*写入回复*/
                tXModemOTAAnalyInfo.eXModemOTAReplyType = e_XModemOTAReply_Error;
            }
            else
            {
                /*写入校验位*/
                FlashReadSection(FLASH_APP_CHECK, (uint8_t*)uOTACheck.data, sizeof(u_OTA_CheckTypeDef));
                uOTACheck.tOtaCheckTypeDef.app2_crc = crcCal;
                uOTACheck.tOtaCheckTypeDef.app2_size = tXModemOTAAnalyInfo.firmwareBinSize;
                uOTACheck.tOtaCheckTypeDef.appCarryFlag = 1;
                uOTACheck.tOtaCheckTypeDef.crc.bits.crc16 = CRC16_XMODEM(uOTACheck.data, sizeof(u_OTA_CheckTypeDef) - 2);

                if(FALSE == FlashWriteSection(FLASH_APP_CHECK, (uint8_t*)uOTACheck.data, sizeof(u_OTA_CheckTypeDef)))
                {
                    tXModemOTAAnalyInfo.eXModemOTAReplyType = e_XModemOTAReply_Error;
                    return ;
                }
                /*设置复位标志*/
                xModemOTARestFlag = TRUE;
                /*写入回复*/				
                tXModemOTAAnalyInfo.eXModemOTAReplyType = e_XModemOTAReply_Finish;
            }
        }
    }
    else
    {
        addr = addr;
    }
}

//==============================================================================
//函数名称: static uint8_t XModem_OTAHandle_UpgradeControl(void)
//输入参数: void
//输出参数: void
//返回值  : TRUE：允许升级，返回ok，FALSE：静止升级，返回false
//功能描述: OTA升级管控模块，用于管控发送数据的异常退出
//注意事项:
//==============================================================================
static uint8_t XModem_OTAHandle_UpgradeControl(void)
{
    /*初始化升级----------------------------------------------------*/
    if(	 tXModemOTAFrameInfo.id == 1
            && tXModemOTAAnalyInfo.currentPackNum == 0)
    {     
        XModem_OTAHandle_ClearData();
    }

    /*更新ID号与错误管控----------------------------------------*/
    /* 升级成功，统一回复down ok */
    if(TRUE == xModemOTARestFlag)
    {
        tXModemOTAAnalyInfo.eXModemOTAReplyType = e_XModemOTAReply_Finish;
        return FALSE;
    }
    /* 接收id与已处理过的id相同，则返回ACK */
    if(tXModemOTAFrameInfo.id == tXModemOTAAnalyInfo.currentFinishId)
    {
            tXModemOTAAnalyInfo.eXModemOTAReplyType = e_XModemOTAReply_ACK;
            return FALSE;
    } 
    /* id管控模块 */
    if(tXModemOTAFrameInfo.id != ((tXModemOTAAnalyInfo.currentId)%16 + 1))
    {
            tXModemOTAAnalyInfo.eXModemOTAReplyType = e_XModemOTAReply_NAK;
            return FALSE;
    }
    tXModemOTAAnalyInfo.currentId = tXModemOTAFrameInfo.id;
    /*更新包号与流程管控---------------------------------------*/

    /*升级流程管控*/
    if(tXModemOTAAnalyInfo.currentPackNum == 0)
    {
        tXModemOTAAnalyInfo.step = e_XModemOTAStep_Start;				//升级开始
    }
    else if(tXModemOTAAnalyInfo.currentPackNum == 1)
    {
        tXModemOTAAnalyInfo.step = e_XModemOTAStep_Check;				//升级校验
    }
    else if(tXModemOTAAnalyInfo.currentPackNum > 1
            && tXModemOTAAnalyInfo.currentPackNum <= tXModemOTAAnalyInfo.firmwarePackNum)
    {
        tXModemOTAAnalyInfo.step = e_XModemOTAStep_Underway;		    //升级中
    }
    else
    {
        tXModemOTAAnalyInfo.step = e_XModemOTAStep_ASCII;				//退出升级流程
    }

    /*升级包号更新*/

	if(tXModemOTAAnalyInfo.currentId >= 16)
    {
        tXModemOTAAnalyInfo.currentPackNum++;
    }

    return TRUE;
}

//==============================================================================
//函数名称: static uint8_t StoreSectionToWrite(uint32_t addr, uint8_t * buffer, uint32_t len, uint8_t finish_flag)
//输入参数:
//					uint32_t addr				：当前写入的地址
//					uint8_t * buffer		:	写入的数据
//					uint32_t len				:	写入数据的长度
//					uint8_t finish_flag	:	是否完成标志
//输出参数: 无
//返回值  : TRUE：成功。FALSE：失败。
//功能描述: 存储一个扇区的数据，并一次性写入
//注意事项:
//==============================================================================
static uint8_t StoreSectionToWrite(uint32_t addr, uint8_t * buffer, uint32_t len, uint8_t finish_flag)
{
    uint32_t i = 0;
    uint8_t  ret_val = FALSE;
  
    /*检验错误------------------------------------------*/
    if(tWriteManage.offset + len > (uint32_t)FLASH_PAGE_SIZE 	\
            || tWriteManage.remain < len 			\
            || 0 == len 							\
//			|| addr < FLASH_APP_ADDR_START
            || ((finish_flag != TRUE) && (0 != FLASH_PAGE_SIZE % len)))										//当不为最后一帧时，页长必须为，升级数据长度的公倍数
    {
        return FALSE;
    }

    /*记录起始地址-------------------------------------*/
    if(addr % 0x800 == 0)
    {
        tWriteManage.addr = addr;
    }
    /*搬运---------------------------------------------*/
    for (i = 0; i < len; ++i)
    {
        tWriteManage.buffer[tWriteManage.offset + i] = buffer[i];
    }

    /*最后一段检测-------------------------------------*/
   if(TRUE == finish_flag 							\
            || (FLASH_PAGE_SIZE == (tWriteManage.offset + len)))
    {
        /*擦出Flash的空间外面的Flash擦除是按照4K来的*/
        if((tWriteManage.addr % EXFLASH_PAGE_SIZE) == 0)
        {
            GD25Q_SPIFLASH_EraseSector(tWriteManage.addr);  //=================================================================================
            Delay(100);
        }
         /*通讯接收的APP*/
        APPCOMCRC_Arry[(tXModemOTAAnalyInfo.currentPackNum - 3)] = CRC16_XMODEM((uint8_t *)tWriteManage.buffer,sizeof(tWriteManage.buffer));

        /*Flash的空间*/
        ret_val = GD25Q_SPIFLASH_WriteBuffer((u8*)(&tWriteManage.buffer),tWriteManage.addr, tWriteManage.offset + len);

        GD25Q_SPIFLASH_ReadBuffer((u8*)(&tReadManage.buffer),tWriteManage.addr, tWriteManage.offset + len);

        APP2FalshCRC_Arry[(tXModemOTAAnalyInfo.currentPackNum - 3)] = CRC16_XMODEM((uint8_t *)tReadManage.buffer,sizeof(tWriteManage.buffer));

        /*写入成功,则清空WriteManage结构体*///===========================对比接收和回读的CRC======================================================
        if(TRUE == ret_val && (APPCOMCRC_Arry[(tXModemOTAAnalyInfo.currentPackNum - 3)] == APP2FalshCRC_Arry[(tXModemOTAAnalyInfo.currentPackNum - 3)]))
        {
            WriteManageClear();
        }
        else
        {
            /*重发机制*/
            ret_val = GD25Q_SPIFLASH_WriteBuffer((u8*)(&tWriteManage.buffer),tWriteManage.addr, tWriteManage.offset + len);

            GD25Q_SPIFLASH_ReadBuffer((u8*)(&tReadManage.buffer),tWriteManage.addr, tWriteManage.offset + len);

            APP2FalshCRC_Arry[(tXModemOTAAnalyInfo.currentPackNum - 3)] = CRC16_XMODEM((uint8_t *)tReadManage.buffer,sizeof(tWriteManage.buffer));

            if(TRUE == ret_val && (APPCOMCRC_Arry[(tXModemOTAAnalyInfo.currentPackNum - 3)] == APP2FalshCRC_Arry[(tXModemOTAAnalyInfo.currentPackNum - 3)]))
            {
                WriteManageClear();
                return TRUE;
            }
            return FALSE;
        }
    }
    else
    {
        /*更新WriteManage结构体信息--------------------------------*/
        tWriteManage.offset = tWriteManage.offset + len;
        tWriteManage.remain = (uint32_t)FLASH_PAGE_SIZE - tWriteManage.offset;//TEST_ZMG
    }

    return TRUE;
}

//==============================================================================
//函数名称: void MeiTuan_OTA_GetBootSettings()
//输入参数: 无
//输出参数: void
//返回值  : 获取的boot setting结构体（nrf_dfu_settings_t nrf_dfu_settings）
//功能描述: 获取当前bootsetting内容
//注意事项:
//==============================================================================
static void WriteManageClear(void)
{
    //全部清空
    memset(&tWriteManage, 0, sizeof(tWriteManage));

    //特殊需要设定的值
    memset(tReadManage.buffer, 0xff, sizeof(tReadManage.buffer));
    memset(tWriteManage.buffer, 0xff, sizeof(tWriteManage.buffer));
    tWriteManage.remain = FLASH_PAGE_SIZE;//FLASH_PAGE_SIZE;//TEST_ZMG

    return ;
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
    tXModemOTAAnalyInfo.eXModemOTAReplyType = e_XModemOTAReply_OK;
    tXModemOTAAnalyInfo.currentId = 0;
    tXModemOTAAnalyInfo.currentFinishId = 0;
    tXModemOTAAnalyInfo.firmwarePackNum = 0xff;
    tXModemOTAAnalyInfo.firmwareCalcCrc16 = 0;
    tXModemOTAAnalyInfo.firmwareSize = 0;
    tXModemOTAAnalyInfo.firmwareCrc16 = 0;
    tXModemOTAAnalyInfo.firmwareBinSize = 0;
    tXModemOTAAnalyInfo.firmwareBinCrc16 = 0;
    memset(&tXModemOTAAnalyInfo.firmwareVersion, 0, sizeof(tXModemOTAAnalyInfo.firmwareVersion));
    tXModemOTAAnalyInfo.currentPackNum = 0;
    tXModemOTAAnalyInfo.currentFinishPackNum = 0;
    xModemOTARestFlag = FALSE;
    WriteManageClear();
}

//==============================================================================
//函数名称: static void XModem_OTAHandle_UpgradeFrameFinshHandle(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 一帧结束后的处理模块
//注意事项: void
//==============================================================================
static void XModem_OTAHandle_UpgradeFrameFinshHandle(void)
{
    /* 处理成功时， 更新当前完成的ID */
    if( (e_XModemOTAReply_ACK == tXModemOTAAnalyInfo.eXModemOTAReplyType)
            && ((tXModemOTAAnalyInfo.step == e_XModemOTAStep_Start)
                || (tXModemOTAAnalyInfo.step == e_XModemOTAStep_Check)
                || (tXModemOTAAnalyInfo.step == e_XModemOTAStep_Underway)))
    {
        tXModemOTAAnalyInfo.currentFinishId = tXModemOTAAnalyInfo.currentId;
        tXModemOTAAnalyInfo.currentFinishPackNum = tXModemOTAAnalyInfo.currentPackNum;

    }
}
//========================================FILE END=======================================
