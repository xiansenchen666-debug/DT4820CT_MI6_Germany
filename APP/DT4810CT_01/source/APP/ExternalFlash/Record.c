//==============================================================================
//                           欣旺达电子股份有限公�?
//                               研发中心一�?
//------------------------------------------------------------------------------
//文件名称: Record.c
//文件标识:
//摘要    : 事件记录任务接口函数
//------------------------------------------------------------------------------
//当前版本:
//作�?   :
//完成日期:
//------------------------------------------------------------------------------
//取代版本:
//原作�? :
//完成日期:
//==============================================================================

//==============================================================================
//包含的头文件
//==============================================================================
#include "CommonHead.h"
#include "BSPRTC.h"
#include "BSPCriticalZoom.h"
#include "Data.h"
#include "SOE2.h"
#include "Record.h"
#include "SOC_Interface.h"
#include "CrcLib.h"
#include "BSPExternFlash.h"
#include "UserSOE2.h"
//#include "flash_service.h"

//==============================================================================
//全局变量定义
//==============================================================================
STR_EVENTDATA tChrgStr; //充电开始数�?

u16 sChkEnBits = 0x8001;//（充电或是放电）bit0:充电检查使能位 bit1:充电停止使能�?bit2:满充检查使能位  bit3:电压低使能位 bit15:记录充电开始时数据
//t_Time_NW tLastChrgTimeNW;	//上一次充电时�?
//==============================================================================
//静态函数申�?
//==============================================================================
//==============================================================================
//函数名称: static void RecordLastChrgTime(void)
//输入参数: void
//输出参数: void
//返回�? : void
//功能描述: 记录上次充电开始时�?
//注意事项:
//==============================================================================
static void RecordLastChrgTime(void);

//==============================================================================
//接口函数定义
//==============================================================================
//==============================================================================
//函数名称: void RecordInit(void)
//输入参数: void
//输出参数: void
//返回�? : void
//功能描述: 事件记录任务初始�?
//注意事项:
//==============================================================================
void RecordInit(void)
{
    ReadLastChrgTime();
}

//==============================================================================
//函数名称: void WorkStateEvent(void)
//输入参数: void
//输出参数: void
//返回�? : void
//功能描述: 工作状态事件记�?
//注意事项: 1s执行一�?
//==============================================================================
void WorkStateEvent(void)
{
    volatile static u32  sStateLast = 0;//前一次的保护状�?
    static u16 sChgTCnt = 0;
    static u8  sStopTCnt = 0;
    static u8  sCntDiscEmpty = 0;
    u8 FlgWrtEvt = 0;
    u8 state = 0;

    state = gWorkState;
    switch(state)
    {
    case eIdle:
    case eDISCHRG:
        sChgTCnt = 0;
        SETBIT(sChkEnBits, eNOTE_CHGDATA);

        if(GETBIT(sChkEnBits, eSTOP_CHG))
        {
            sStopTCnt++;
            if(sStopTCnt >= STOP_RCD_TIMER)
            {
                sStopTCnt = 0;

                CLRBIT(sChkEnBits, eSTOP_CHG);
                SETBIT(sChkEnBits, eSTART_CHG);  //开始充电检查使�?
                SETBIT(sChkEnBits, eFULL_CHG);   //满充检查使�?
                //数据记录

                RecordWorkEvtInfo(eSTOP_CHG);
                FlgWrtEvt = 1;

                if(0 == GETBIT(sChkEnBits, eLOW_VOLT)) //如果当前低压检测禁止，重新使能
                {
                    SETBIT(sChkEnBits, eLOW_VOLT);
                }
            }
        }

        if(GETBIT(sChkEnBits, eLOW_VOLT))        //低压检测使�?
        {
            //放空判断
            if((gSOC <= 30))
            {
                sCntDiscEmpty++;
                if((sCntDiscEmpty > 10) && (0 == FlgWrtEvt))
                {
                    CLRBIT(sChkEnBits, eLOW_VOLT);   //禁止低压记录检�?
                    SETBIT(sChkEnBits, eSTART_CHG);  //开始充电检查使�?
                    SETBIT(sChkEnBits, eFULL_CHG);   //满充检查使�?
                    //数据记录
                    RecordWorkEvtInfo(eLOW_VOLT);
                    sCntDiscEmpty = 0;
                    FlgWrtEvt = 1;
                }
            }
            else
            {
                sCntDiscEmpty = 0;
            }
        }
        break;

    case eCHRG:
        sStopTCnt = 0;
        //充电起始数据记录
        if(GETBIT(sChkEnBits, eSTART_CHG))
        {
            sChgTCnt++;
            if(GETBIT(sChkEnBits, eNOTE_CHGDATA) && (gACurValue > CURRENT_LIMIT1)
                    && (sChgTCnt >= 10)) //等充电电流起�?
            {
                //记录充电开始时的数�?
                tChrgStr.EvtStyle = eSTART_CHG;

                tTimeCurrent = GetRTCTime();
                tChrgStr.TimeNW.year = tTimeCurrent.year;
                tChrgStr.TimeNW.month = tTimeCurrent.month;
                tChrgStr.TimeNW.day = tTimeCurrent.day;
                tChrgStr.TimeNW.hour = tTimeCurrent.hour;
                tChrgStr.TimeNW.minute = tTimeCurrent.minute;
                tChrgStr.TimeNW.second = tTimeCurrent.second;

                RecordLastChrgTime();
                tChrgStr.SumVolt = gVoltSum;
                tChrgStr.MaxVolt = gVoltMax;
                tChrgStr.MinVolt = gVoltMin;
                tChrgStr.Current = gCurrent;
                tChrgStr.MaxTemp = gTempMax;
                tChrgStr.MinTemp = gTempMin;
                tChrgStr.CycleCnt = gCycleCount;
                tChrgStr.RemainCap = gRemainingCap;
                tChrgStr.Fcc = gFullChrgCap;
                tChrgStr.State = PRT_STATE;
                tChrgStr.SelfDefine1 = 0;
                tChrgStr.SelfDefine2 = 0;
                CLRBIT(sChkEnBits, eNOTE_CHGDATA);
            }

            if((sChgTCnt >= START_RCD_TIMER) && (0 == FlgWrtEvt))//充电且连续充�?0分钟后，记录刚开始充电时的数�?
            {
                CLRBIT(sChkEnBits, eSTART_CHG);//清除充电开始使能位
                SETBIT(sChkEnBits, eSTOP_CHG);//停止充电使能

                SETBIT32(gCommCmd, eUSR_CHRG_COUNT);//使能写历史充电次�?
                gHistoryChgCount++;//历史充电次数累加1

                //数据记录
                RecordWorkEvtInfo(eSTART_CHG);
                sChgTCnt = 0;
            }
        }
        break;

    default:
        sChgTCnt = 0;
        sStopTCnt = 0;
        break;
    }

    if((PRT_STATE > sStateLast) && (0 == FlgWrtEvt)) //有新的保护出�?
    {
        RecordWorkEvtInfo(eOTHER);
    }
    sStateLast = PRT_STATE;
}

void RecordRtcTime(void)
{
//    u8 result = FALSE;
    u8 i;
    t_RecordRtc RecordRtcData;
    RecordRtcData.RtcTime = GetRTCTime();
    RecordRtcData.CRC8 = GetCRC8((u8*)(&RecordRtcData.RtcTime),sizeof(RecordRtcData.RtcTime));
    
    GD25Q_SPIFLASH_EraseSector(RTC_RECORD_START_ADDR);
    Delay(1000);
    GD25Q_SPIFLASH_EraseSector(RTC_RECORD_COPY_ADDR);
    Delay(1000);
    
    for(i = 0; i < 3; i++)
    {
        Delay(1000);
        if(GD25Q_SPIFLASH_WriteBuffer((u8*)(&RecordRtcData),RTC_RECORD_START_ADDR, sizeof(RecordRtcData)))
        {
            break;
        }
    }
    for(i = 0; i < 3; i++)
    {
        Delay(1000);
        if(GD25Q_SPIFLASH_WriteBuffer((u8*)(&RecordRtcData),RTC_RECORD_COPY_ADDR, sizeof(RecordRtcData)))
        {
            break;
        }
    }
}

void UpdataRtctimeFromFlash(void)
{
    u8 result = FALSE;
    u8 CalCRC8 = 0;
    t_RecordRtc RecordRtcData;
    if(GD25Q_SPIFLASH_ReadBuffer((u8*)(&RecordRtcData), RTC_RECORD_START_ADDR, sizeof(RecordRtcData)))
    {
        CalCRC8 = GetCRC8((u8*)(&RecordRtcData.RtcTime),sizeof(RecordRtcData.RtcTime));
        if(RecordRtcData.CRC8 == CalCRC8)
        {
            result = TRUE;
        }
    }
    
    if(FALSE == result)
    {
        Delay(100);  //稍作延时
        if(GD25Q_SPIFLASH_ReadBuffer((u8*)(&RecordRtcData), RTC_RECORD_COPY_ADDR, sizeof(RecordRtcData)))
        {
            CalCRC8 = GetCRC8((u8*)(&RecordRtcData.RtcTime),sizeof(RecordRtcData.RtcTime));
            if(RecordRtcData.CRC8 == CalCRC8)
            {
                result = TRUE;
            }
        }
    }

    if(TRUE == result)
    {
        SetRTCTime(RecordRtcData.RtcTime);
    }
}
//==============================================================================
//函数名称: void ReadLastChrgTime(void)
//输入参数: void
//输出参数: void
//返回�? : void
//功能描述: 读上次充电时�?
//注意事项:
//==============================================================================
void ReadLastChrgTime(void)
{
//		const u8 defaultTime[6] = {1, 1, 1, 1, 1, 17};
//		t_Time_NW tm;
//		if(TRUE == ReadEepromWithCRC((u8 *)(&tm), sizeof(tm), LAST_CHRG_TIME_EEP_OFFSET))
//    {
//				tChrgStr.TimeNW = tm;
//		}
//    else
//    {
//				memcpy((u8*)&tLastChrgTimeNW, defaultTime, sizeof(tLastChrgTimeNW));
//    }
//
//		if((tLastChrgTimeNW.year < 16)
//			|| (tLastChrgTimeNW.month > 12)
//			|| (tLastChrgTimeNW.day > 31))
//		{
//				memcpy((u8*)&tLastChrgTimeNW, defaultTime, sizeof(tLastChrgTimeNW));
//		}
}

//==============================================================================
//函数名称: void RecordWorkEvtInfo(u8 style)
//输入参数: 记录事件的类�?
//输出参数: void
//返回�? : void
//功能描述: 记录工作状态信�?
//注意事项:
//==============================================================================
void RecordWorkEvtInfo(u8 Style)
{
    if(eSTART_CHG == Style)
    {
        tWrtBuf = tChrgStr;
    }
    else if((eSOC_FullChrg == Style) || (eSOC_FullDisc == Style))	//增加满充满放的记�?
    {
        tWrtBuf.EvtStyle = Style;

        tTimeCurrent = GetRTCTime();
        tWrtBuf.TimeNW.year = tTimeCurrent.year;
        tWrtBuf.TimeNW.month = tTimeCurrent.month;
        tWrtBuf.TimeNW.day = tTimeCurrent.day;
        tWrtBuf.TimeNW.hour = tTimeCurrent.hour;
        tWrtBuf.TimeNW.minute = tTimeCurrent.minute;
        tWrtBuf.TimeNW.second = tTimeCurrent.second;

        tWrtBuf.SumVolt = tSocPackGlobalInfo.U32_gPackHisChgCap;
        tWrtBuf.MaxVolt = tSocPackInputInfo.Vxx_cell_v_max;
        tWrtBuf.MinVolt = tSocPackInputInfo.Vxx_cell_v_min;
        tWrtBuf.Current = tSocPackGlobalInfo.U32_gPackHisDisChgCap;
        tWrtBuf.MaxTemp = tSocPackInputInfo.Vsx_NVMCycNumBusChk_fail;
        tWrtBuf.MinTemp = tSocPackInputInfo.Vsx_NVMSohBusChk_fail;
        tWrtBuf.CycleCnt = gCycleCount;
        tWrtBuf.RemainCap = gRemainingCap;
        tWrtBuf.Fcc = gFullChrgCap;
        tWrtBuf.State = PRT_STATE;
        tWrtBuf.SelfDefine1 = 0;
        tWrtBuf.SelfDefine2 = 0;
    }
    else
    {
        tWrtBuf.EvtStyle = Style;

        tTimeCurrent = GetRTCTime();
        tWrtBuf.TimeNW.year = tTimeCurrent.year;
        tWrtBuf.TimeNW.month = tTimeCurrent.month;
        tWrtBuf.TimeNW.day = tTimeCurrent.day;
        tWrtBuf.TimeNW.hour = tTimeCurrent.hour;
        tWrtBuf.TimeNW.minute = tTimeCurrent.minute;
        tWrtBuf.TimeNW.second = tTimeCurrent.second;

        tWrtBuf.SumVolt = gVoltSum;
        tWrtBuf.MaxVolt = gVoltMax;
        tWrtBuf.MinVolt = gVoltMin;
        tWrtBuf.Current = gCurrent;
        tWrtBuf.MaxTemp = gTempMax;
        tWrtBuf.MinTemp = gTempMin;
        tWrtBuf.CycleCnt = gCycleCount;
        tWrtBuf.RemainCap = gRemainingCap;
        tWrtBuf.Fcc = gFullChrgCap;
        tWrtBuf.State = PRT_STATE;
        tWrtBuf.SelfDefine1 = 0;
        tWrtBuf.SelfDefine2 = 0;
    }

    // 加入CRC校验
    tWrtBuf.SelfDefine2 = GetModbusCRC16((u8 *)&tWrtBuf, (sizeof(tWrtBuf) - 2));
    WriteSOEInfo(); 
}
//==============================================================================
//静态函数定�?
//==============================================================================
//==============================================================================
//函数名称: static void RecordLastChrgTime(void)
//输入参数: void
//输出参数: void
//返回�? : void
//功能描述: 记录上次充电开始时�?
//注意事项:
//==============================================================================
static void RecordLastChrgTime(void)
{
//    FlashService_LoopWrite(eFlashZone_LastCharge_time);
}
