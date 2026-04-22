//==============================================================================
//包含的头文件
//==============================================================================
#include "UserSOE2.h"
#include "CrcLib.h"
#include "BSPExternFlash.h"
#include "Calibrate.h"

USER_EVENT_INDEX tReadRecordDataIndex;
USER_STR_EVENTHEAD tUserEvtHead;
USER_STR_EVENTDATA tUserEvtBuf;
u8 gUserEvtHead[2] = {0};

static u8 UserReadEventHead(void);
static u8 UserWriteEventHead(void);

static u8 UserReadEvent(u32 addr);

void UserSOEModuleInit(void)
{   
    if(UserReadEventHead() == FALSE)
    {
        Delay(1000);
        UserReadEventHead();
    }
    if((tUserEvtHead.EvtNum > USER_EVENT_MAX_NUM)
            || (tUserEvtHead.StartAddr < USER_EVENT_START_ADDR) || (tUserEvtHead.StartAddr > USER_EVENT_END_ADDR)
            || (tUserEvtHead.EndAddr < USER_EVENT_START_ADDR) || (tUserEvtHead.EndAddr > USER_EVENT_END_ADDR))
    {
        tUserEvtHead.EvtNum     = 0;
        tUserEvtHead.StartAddr  = USER_EVENT_START_ADDR;
        tUserEvtHead.EndAddr    = USER_EVENT_START_ADDR;
        UserWriteEventHead();
    } 
}

void UserSOEClear(void)
{
    tUserEvtHead.StartAddr = USER_EVENT_START_ADDR;
    tUserEvtHead.EndAddr   = USER_EVENT_START_ADDR;
    tUserEvtHead.EvtNum    = 0;

    if(FALSE == GD25Q_SPIFLASH_WriteBuffer((u8*)(&tUserEvtHead),USER_HEAD_START_ADDR, USER_EVENT_HEAD_LEN))
    {
        Delay(1000);  //稍作延时
        (void)GD25Q_SPIFLASH_WriteBuffer((u8*)(&tUserEvtHead),USER_HEAD_START_ADDR, USER_EVENT_HEAD_LEN);
    }
}

u8 UserWriteSOEInfo(USER_STR_EVENTDATA WrtBuf)
{
//    u16 PageCnt =0;
//    u8  Pagesize =0;
    u8 Count = 3;

    //检查写地址是否有效，若无效则说明有异常，重新记录
    if((tUserEvtHead.StartAddr < USER_EVENT_START_ADDR) || (tUserEvtHead.StartAddr > USER_EVENT_END_ADDR)
            || (tUserEvtHead.EndAddr < USER_EVENT_START_ADDR) || (tUserEvtHead.EndAddr > USER_EVENT_END_ADDR))
    {
        tUserEvtHead.EvtNum    = 0;
        tUserEvtHead.StartAddr = USER_EVENT_START_ADDR;
        tUserEvtHead.EndAddr   = USER_EVENT_START_ADDR;
    }
    /*判断写入区域是否空白，如果为空白先擦除再写入*/
    if(tUserEvtHead.EndAddr%4096 == 0)
    {
        GD25Q_SPIFLASH_EraseSector(tUserEvtHead.EndAddr);
        Delay(1000);
    }
    while(Count--)
    {
        //写数据
        if(TRUE ==  GD25Q_SPIFLASH_WriteBuffer((u8*)(&WrtBuf),tUserEvtHead.EndAddr, USER_EVENT_INFO_LEN))
        {
            break;
        }
        else
        {
            Delay(500);  //稍作延时再写一次
            if(0 == Count) //3次写入失败，返回
            {
                return FALSE;
            }
        }
    }

    tUserEvtHead.EvtNum += 1;
    if(tUserEvtHead.EvtNum > USER_EVENT_MAX_NUM)            //记录事件数已满
    {
        //删除最前面的一个扇区
        GD25Q_SPIFLASH_EraseSector(tUserEvtHead.StartAddr);
        tUserEvtHead.EvtNum -= 4096/USER_EVENT_INFO_LEN;
        tUserEvtHead.StartAddr += 4096;
        
        if(tUserEvtHead.StartAddr >= USER_EVENT_END_ADDR)
        {
            tUserEvtHead.StartAddr = USER_EVENT_START_ADDR;
        }
    }
    
    tUserEvtHead.EndAddr += USER_EVENT_INFO_LEN;
    if(tUserEvtHead.EndAddr >= USER_EVENT_END_ADDR)
    {
        tUserEvtHead.EndAddr = USER_EVENT_START_ADDR;
    }

    //更新事件包头信息
    UserWriteEventHead();
   
    return TRUE;
}


void UserReadSOEInfo(u8 Style, u16 Index)
{
    u8 i = 0;
    u32 Addr = 0;

    //读出事件头信息
    if(USER_SOE_HEAD == Style)
    {
        if(UserReadEventHead() == FALSE)
        {
            Delay(500);
            UserReadEventHead();
        }
    }

    if(0 == tUserEvtHead.EvtNum)
    {
        return ;
    }

    if(USER_SOE_DATA == Style)
    {
        for(i = 0; i < 3; i++)
        {
//            Addr = tUserEvtHead.StartAddr+USER_EVENT_INFO_LEN*Index;
//            if(Addr >= USER_EVENT_END_ADDR)
//            {
//                Addr = USER_EVENT_START_ADDR + USER_EVENT_END_ADDR - tUserEvtHead.StartAddr
//            }
//            USER_EVENT_END_ADDR - tUserEvtHead.StartAddr//已记录
//            USER_EVENT_START_ADDR+USER_EVENT_INFO_LEN*Index-(USER_EVENT_END_ADDR - tUserEvtHead.StartAddr)
            
            if((tUserEvtHead.StartAddr+USER_EVENT_INFO_LEN*Index) >= USER_EVENT_END_ADDR)
            {
                Addr = USER_EVENT_START_ADDR+USER_EVENT_INFO_LEN*Index-(USER_EVENT_END_ADDR - tUserEvtHead.StartAddr);
            }
            else
            {
                Addr = tUserEvtHead.StartAddr+USER_EVENT_INFO_LEN*Index;
            }
            
            
            
            if(UserReadEvent(USER_EVENT_START_ADDR+USER_EVENT_INFO_LEN*Index))
            if(UserReadEvent(Addr))
            {
                break;
            }
            Delay(200);
        }
    }
}

static u8 UserReadEventHead(void)
{
    u8 Result = 0;
    u32 TempCM = 0;

    Result = GD25Q_SPIFLASH_ReadBuffer((u8*)(&tUserEvtHead),USER_HEAD_START_ADDR, USER_EVENT_HEAD_LEN);
    if(FALSE == Result)
    {
        Delay(100);  //稍作延时
        Result = GD25Q_SPIFLASH_ReadBuffer((u8*)(&tUserEvtHead),USER_HEAD_START_ADDR, USER_EVENT_HEAD_LEN);
    }
    if(Result == TRUE)
    {
        TempCM =GetModbusCRC16((u8 *)&tUserEvtHead, (sizeof(tUserEvtHead) - 4));
        if(tUserEvtHead.EvtHeadCrc == TempCM)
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
static u8 UserWriteEventHead(void)
{
    u8 Result = 0;
    
    GD25Q_SPIFLASH_EraseSector(USER_HEAD_START_ADDR);
    
    tUserEvtHead.EvtHeadCrc = GetModbusCRC16((u8 *)&tUserEvtHead, (sizeof(tUserEvtHead) - 4));

     Result = GD25Q_SPIFLASH_WriteBuffer((u8*)(&tUserEvtHead),USER_HEAD_START_ADDR, USER_EVENT_HEAD_LEN);

    if(FALSE == Result)
    {
        Delay(1000);  //稍作延时
        Result = GD25Q_SPIFLASH_WriteBuffer((u8*)(&tUserEvtHead),USER_HEAD_START_ADDR, USER_EVENT_HEAD_LEN);
    }
    return Result;
}

static u8 UserReadEvent(u32 addr)
{
    u8 Result =0;
    Result = GD25Q_SPIFLASH_ReadBuffer((u8*)(&tUserEvtBuf),addr, USER_EVENT_INFO_LEN);
    if(FALSE == Result)
    {
        Delay(100);  //稍作延时
        (void)GD25Q_SPIFLASH_ReadBuffer((u8*)(&tUserEvtBuf),addr, USER_EVENT_INFO_LEN);
    }
    if(tUserEvtBuf.CRC8 == GetCRC8((u8 *)&tUserEvtBuf, (sizeof(tUserEvtBuf) - 1)))
    {
        Result = FALSE;
    }
    else
    {
        Result = TRUE;
    }
    return Result;
}
