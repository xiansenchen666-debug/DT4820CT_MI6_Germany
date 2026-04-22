//=============================================================================
//                           欣旺达电子股份有限公�?
//                               研发中心软件�?
//-----------------------------------------------------------------------------
//文件名称: SOE.c
//文件标识:
//摘要    : 事件顺序记录功能模块
//-----------------------------------------------------------------------------
//当前版本:
//作�?   :
//完成日期:
//-----------------------------------------------------------------------------
//取代版本:
//原作�? :
//完成日期:
//=============================================================================

//=============================================================================
//包含的头文件
//=============================================================================
#include "SOE2.h"
#include "CrcLib.h"
#include "BSPExternFlash.h"
#include "Calibrate.h"
//=============================================================================
//全局变量定义
//=============================================================================
STR_EVENTHEAD tEvtHead;
STR_EVENTDATA tWrtBuf;
PARAMETERDATA tPARAMETER;


static u8 sErrorSOE = 0;  //SOE错误标志

//=============================================================================
//静态函数申�?
//=============================================================================
//=============================================================================
//函数名称: static u8 WriteEventHead(void)
//输入参数: void
//输出参数: void
//返回�? : 写事件结果，成功TRUE,失败FALSE
//功能描述: 写事件头信息到存储芯�?
//注意事项:
//=============================================================================
static u8 WriteEventHead(void);

//=============================================================================
//函数名称: static u8 ReadEventHead(void)
//输入参数: void
//输出参数: 读事件头结果，成功TRUE,失败FALSE
//返回�? : void
//功能描述: 从存储芯片中读出事件头信�?
//注意事项:
//=============================================================================
static u8 ReadEventHead(void);


static u8 ReadParameterData(void);
static u8 WriteParameterData(void);
//==============================================================================
//接口函数定义
//==============================================================================
//==============================================================================
//函数名称: void SOEModuleInit(void)
//输入参数: void
//输出参数: void
//功能描述: 事件顺序记录模块初始�?
//注意事项:
//==============================================================================
void SOEModuleInit(void)
{   
    if(ReadEventHead() == FALSE)
    {
        Delay(1000);
        ReadEventHead();
    }
    if((tEvtHead.EvtNum > EVENT_MAX_NUM)
            || (tEvtHead.StartAddr < EVENT_START_ADDR) || (tEvtHead.StartAddr > EVENT_END_ADDR)
            || (tEvtHead.EndAddr < EVENT_START_ADDR) || (tEvtHead.EndAddr > EVENT_END_ADDR))
    {
        tEvtHead.EvtNum     = 0;
        tEvtHead.StartAddr  = EVENT_START_ADDR;
        tEvtHead.EndAddr    = EVENT_START_ADDR;
        WriteEventHead();
    } 
}
void ParameterOffset(void)
{
    s32 CRCValue = 0;
    if(ReadParameterData()== FALSE)
    {
        Delay(1000);
        ReadParameterData(); 
    }
     CRCValue =GetModbusCRC16((u8 *)&tPARAMETER, (sizeof(tPARAMETER) - 4));
    if(tPARAMETER.ParaDataCrc == CRCValue)
    {
      gTempoffset = tPARAMETER.TempOffset;
    }
}
void CalibrateTemperature(void)
{
    s32 CRCValue = 0;
    if(WriteParameterData()== FALSE)
    {
        Delay(1000);
        WriteParameterData(); 
    }
    CRCValue =GetModbusCRC16((u8 *)&tPARAMETER, (sizeof(tPARAMETER) - 4));
    if(tPARAMETER.ParaDataCrc != CRCValue)
    {
      gTempoffset = 0;
    } 
}

//==============================================================================
//函数名称: u8 WriteSOEInfo(STR_EVENTDATA* tWrtEvtInfo)
//输入参数: tWrtEvtInfo写事件信息的缓存
//输出参数: 写结果，成功TRUE,失败FALSE
//功能描述: 将事件信息写入存储芯�?
//注意事项:
//==============================================================================
u8 WriteSOEInfo()
{
    u16 PageCnt =0;
    u8  Pagesize =0;
    u8 Count = 3;

    //检查写地址是否有效，若无效则说明有异常，重新记�?
    if((tEvtHead.StartAddr < EVENT_START_ADDR) || (tEvtHead.StartAddr > EVENT_END_ADDR)
            || (tEvtHead.EndAddr < EVENT_START_ADDR) || (tEvtHead.EndAddr > EVENT_END_ADDR))
    {
        tEvtHead.EvtNum    = 0;
        tEvtHead.StartAddr = EVENT_START_ADDR;
        tEvtHead.EndAddr   = EVENT_START_ADDR;
    }
    /*判断写入区域是否空白，如果为擦除先擦除再写入*/
    if(tEvtHead.EndAddr%4096 == 0)
    {
            GD25Q_SPIFLASH_EraseSector(tEvtHead.EndAddr);
            Delay(1000);
    }
    while(Count--)
    {
        //写数�?
        if(TRUE ==  GD25Q_SPIFLASH_WriteBuffer((u8*)(&tWrtBuf),tEvtHead.EndAddr, EVENT_INFO_LEN))
        {
            break;
        }
        else
        {
            Delay(500);  //稍作延时再写一�?
            if(0 == Count) //3次写入失败，返回
            {
                return FALSE;
            }
        }
    }

    tEvtHead.EvtNum += 1;
    if(tEvtHead.EvtNum > EVENT_MAX_NUM)  //记录事件数已�?
    {
        tEvtHead.EvtNum = 0;
        tEvtHead.StartAddr += EVENT_INFO_LEN;
        if(tEvtHead.StartAddr >= EVENT_END_ADDR)
        {
            tEvtHead.StartAddr = EVENT_START_ADDR;
        }
        if(EVENT_END_ADDR % 4096)
        {
          Pagesize =1;
        }
        for(PageCnt =0;PageCnt < ((EVENT_END_ADDR/4096)+Pagesize);PageCnt++)
        {
          GD25Q_SPIFLASH_EraseSector(EVENT_START_ADDR+(4096*PageCnt));
        }
    }
    tEvtHead.EndAddr += EVENT_INFO_LEN;
    if(tEvtHead.EndAddr >= EVENT_END_ADDR)
    {
        tEvtHead.EndAddr = EVENT_START_ADDR;
    }

    //更新事件包头信息
    WriteEventHead();
   
    return TRUE;
}

//==============================================================================
//函数名称: u8 ReadEvent(u32 addr)
//输入参数:	事件地址
//输出参数: 读结果，成功TRUE,失败FALSE
//功能描述: 读事�?
//注意事项:
//==============================================================================
u8 ReadEvent(u32 addr)
{
    u8 Result =0;
    Result = GD25Q_SPIFLASH_ReadBuffer((u8*)(&tWrtBuf),addr, EVENT_INFO_LEN);
    if(FALSE == Result)
    {
        Delay(100);  //稍作延时
        Result = GD25Q_SPIFLASH_ReadBuffer((u8*)(&tWrtBuf),addr, EVENT_INFO_LEN);
    }
    if(tWrtBuf.SelfDefine2 == GetModbusCRC16((u8 *)&tWrtBuf, (sizeof(tWrtBuf) - 2)))
    {
        tWrtBuf.SelfDefine1 = 1;		// 校验成功
        return FALSE;
    }
    else
    {
        tWrtBuf.SelfDefine1 = 0;		// 校验失败
        return TRUE;
    }
}

//==============================================================================
//函数名称: u8 ReadSOEInfo(u8 Style)
//输入参数: Style读日志事件的类型:0为第一条日志事�?1为其他日志事�?
//输出参数: 读结果，成功TRUE,失败FALSE
//功能描述: 读取事件记录信息
//注意事项:
//==============================================================================
u8 ReadSOEInfo(u8 Style)
{
    u8 i = 0;
    static u32 sAddrLast = EVENT_START_ADDR; //上一次读取日志的地址

    //读出事件头信�?
    if(FIRST_SOE_INFO == Style)
    {
        if(ReadEventHead() == FALSE)
        {
            Delay(500);
            ReadEventHead();
        }
    }

    if(0 == tEvtHead.EvtNum)
    {
        return FALSE;
    }

    if(OTHER_SOE_INFO == Style)
    {
        sAddrLast += EVENT_INFO_LEN;
        if(sAddrLast >= EVENT_END_ADDR)
        {
            sAddrLast = EVENT_START_ADDR;
        }
    }
    else if(FIRST_SOE_INFO == Style)
    {
        sAddrLast = tEvtHead.StartAddr;
    }
    else
    {
        return FALSE;
    }

    for(i = 0; i < 3; i++)
    {
           
        if(ReadEvent(sAddrLast))
        {
            break;
        }
        Delay(200);
    }

    if(i<3)
    {
        return TRUE;
    }
    else
    {
        return FALSE;
    }
}

//==============================================================================
//函数名称: u8 GetSOEErrorHook(void)
//输入参数: void
//输出参数: SOE错误标志
//功能描述: 获取SOE错误标志
//注意事项:
//==============================================================================
u8 GetSOEErrorHook(void)
{
    return (sErrorSOE);
}

//=============================================================================
//静态函数定�?
//=============================================================================
//=============================================================================
//函数名称: static u8 WriteEventHead(void)
//输入参数: void
//输出参数: void
//返回�? : 写事件结果，成功TRUE,失败FALSE
//功能描述: 写事件头信息到存储芯�?
//注意事项:
//=============================================================================
static u8 WriteEventHead(void)
{
    u8 Result = 0;
    
    GD25Q_SPIFLASH_EraseSector(HEAD_START_ADDR);
    
    tEvtHead.EvtHeadCrc = GetModbusCRC16((u8 *)&tEvtHead, (sizeof(tEvtHead) - 4));

     Result = GD25Q_SPIFLASH_WriteBuffer((u8*)(&tEvtHead),HEAD_START_ADDR, EVENT_HEAD_LEN);

    if(FALSE == Result)
    {
        Delay(1000);  //稍作延时
        Result = GD25Q_SPIFLASH_WriteBuffer((u8*)(&tEvtHead),HEAD_START_ADDR, EVENT_HEAD_LEN);
    }
    return Result;
}

//=============================================================================
//函数名称: static u8 ReadEventHead(void)
//输入参数: void
//输出参数: 读事件头结果，成功TRUE,失败FALSE
//返回�? : void
//功能描述: 从存储芯片中读出事件头信�?
//注意事项:
//=============================================================================
static u8 ReadEventHead(void)
{
    u8 Result = 0;
    u32 TempCM = 0;

    Result = GD25Q_SPIFLASH_ReadBuffer((u8*)(&tEvtHead),HEAD_START_ADDR, EVENT_HEAD_LEN);
    if(FALSE == Result)
    {
        Delay(100);  //稍作延时
        Result = GD25Q_SPIFLASH_ReadBuffer((u8*)(&tEvtHead),HEAD_START_ADDR, EVENT_HEAD_LEN);
    }
    if(Result == TRUE)
    {
        TempCM =GetModbusCRC16((u8 *)&tEvtHead, (sizeof(tEvtHead) - 4));
        if(tEvtHead.EvtHeadCrc == TempCM)
        {
            Result = TRUE;
        }
        else
        {
            Result = FALSE;
        }
    }

    return Result;
}
static u8 ReadParameterData(void)
{
    u8 Result = 0;
    u32 TempCM = 0;
    Result = GD25Q_SPIFLASH_ReadBuffer((u8*)(&tPARAMETER),Parameter_ADDR, External_PARAMETER_LEN);
    if(FALSE == Result)
    {
        Delay(100);  //稍作延时
        Result = GD25Q_SPIFLASH_ReadBuffer((u8*)(&tPARAMETER),Parameter_ADDR, External_PARAMETER_LEN);
    }
    if(Result == TRUE)
    {
        TempCM =GetModbusCRC16((u8 *)&tPARAMETER, (sizeof(tPARAMETER) - 4));
        if(tPARAMETER.ParaDataCrc == TempCM)
        {
            Result = TRUE;
        }
        else
        {
            Result = FALSE;
        }
    }
    return Result;
}
static u8 WriteParameterData(void)
{
    u8 Result = 0;
    GD25Q_SPIFLASH_EraseSector(Parameter_ADDR);
    tPARAMETER.ParaDataCrc = GetModbusCRC16((u8 *)&tPARAMETER, (sizeof(tPARAMETER) - 4));
     Result = GD25Q_SPIFLASH_WriteBuffer((u8*)(&tPARAMETER),Parameter_ADDR, External_PARAMETER_LEN);
    if(FALSE == Result)
    {
        Delay(1000);  //稍作延时
        Result = GD25Q_SPIFLASH_WriteBuffer((u8*)(&tPARAMETER),Parameter_ADDR, External_PARAMETER_LEN);
    }
    return Result;
}
