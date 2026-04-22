
//==============================================================================
//包含的头文件
//==============================================================================
#include "UserRecord.h"
#include "UserSOE2.h"
#include "UserInfo.h"
#include "EigenValue_Get.h"
#include "AFEManage.h"
#include "CrcLib.h"

#define FORMAT_CHANGE_S8(x)     (x >= 0 ? x :  ((-x) | (u8)(1 << 7)))
#define FORMAT_CHANGE_S16(x)    (x >= 0 ? x :  ((-x) | (u16)(1 << 15)))

USER_STR_EVENTDATA gUserSoeData[3] = {0};

static u8 sResetFlag = NO_ACTIVE;

static void UserRecordWorkEvtInfo(u8* recordType);
static void UserEventRecordReset(void);
    
//==============================================================================
//函数名称: void UserWorkStateEvent(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 客户工作状态事件记录
//注意事项: 1s执行一次
//==============================================================================
void UserRecordEvtInit(void)
{
    memset(gUserSoeData,0,sizeof(USER_STR_EVENTDATA)*3);
    sResetFlag = ACTIVE;
}

//==============================================================================
//函数名称: void UserWorkStateEvent(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 客户工作状态事件记录
//注意事项: 1s执行一次
//==============================================================================
void UserWorkStateEvent(void)
{
    static u8 sRecordType = 0xFF;
//    static u8 sRecordDelay = 0;
    static u16 sStateLast = 0;
//    static u8 sEvtRecordFlag = 0;
    
    if(USER_SOE_STATE > sStateLast )//触发故障
    {
        sRecordType = eRECORD_PRT_TRIGGER;
    }
    else if(USER_SOE_STATE < sStateLast)//故障恢复
    {
        sRecordType = eRECORD_PRT_RLS;
    }

    sStateLast = USER_SOE_STATE;
    UserEventRecordReset();
    UserRecordWorkEvtInfo(&sRecordType);
}


void UserEventRecordShutdown(void)
{
    u8 RecordType = eRECORD_SHUTDOWN;
    UserRecordWorkEvtInfo(&RecordType); 
}


//==============================================================================
//函数名称: void RecordWorkEvtInfo(u8 style)
//输入参数: 记录事件的类型
//输出参数: void
//返回值  : void
//功能描述: 记录工作状态信息
//注意事项:
//==============================================================================
static void UserRecordWorkEvtInfo(u8* recordType)
{
    static u8 sRecordNum = 0;
    static u8 sRecordCount = 0;
    u16 tempBuf = 0;

    tTimeCurrent = GetRTCTime();
    memcpy(&gUserSoeData[eRECORD_LAST_2SEC],&gUserSoeData[eRECORD_LAST_1SEC],sizeof(USER_STR_EVENTDATA));
    memcpy(&gUserSoeData[eRECORD_LAST_1SEC],&gUserSoeData[eRECORD_NOW],sizeof(USER_STR_EVENTDATA));
    gUserSoeData[eRECORD_NOW].Time.Year = tTimeCurrent.year;
    gUserSoeData[eRECORD_NOW].Time.Mon = tTimeCurrent.month;
    gUserSoeData[eRECORD_NOW].Time.Day = tTimeCurrent.day;
    gUserSoeData[eRECORD_NOW].Time.Hour = tTimeCurrent.hour;
    gUserSoeData[eRECORD_NOW].Time.Min = tTimeCurrent.minute;
    gUserSoeData[eRECORD_NOW].Time.Sec = tTimeCurrent.second;
    gUserSoeData[eRECORD_NOW].State1 = 0;
    gUserSoeData[eRECORD_NOW].State2 = 0;
    gUserSoeData[eRECORD_NOW].ChVoltMax = gChVoltMax;
    gUserSoeData[eRECORD_NOW].CellVoltMaxH = (u8)(gVoltMax>>8);
    gUserSoeData[eRECORD_NOW].CellVoltMaxL = (u8)gVoltMax;
    gUserSoeData[eRECORD_NOW].ChVoltMin = gChVoltMin;
    gUserSoeData[eRECORD_NOW].CellVoltMinH = (u8)(gVoltMin>>8);
    gUserSoeData[eRECORD_NOW].CellVoltMinL = (u8)gVoltMin;
    gUserSoeData[eRECORD_NOW].CellTemp1 = FORMAT_CHANGE_S8(gTemp[0]);  
    gUserSoeData[eRECORD_NOW].CellTemp2 = FORMAT_CHANGE_S8(gTemp[1]);
    gUserSoeData[eRECORD_NOW].MosTemp = FORMAT_CHANGE_S8(gMosTemp);
    
    tempBuf = FORMAT_CHANGE_S16(gCurrent/10);
    gUserSoeData[eRECORD_NOW].CurrentH = (u8)(tempBuf>>8);
    gUserSoeData[eRECORD_NOW].CurrentL = (u8)tempBuf;
    gUserSoeData[eRECORD_NOW].SOC = gSOC;
    
    tempBuf = 10* DirectCmdReg.PackVolatge;
    gUserSoeData[eRECORD_NOW].PackinVoltH = (u8)(tempBuf>>8);
    gUserSoeData[eRECORD_NOW].PackinVoltL = (u8)tempBuf;
//    gUserSoeData[eRECORD_NOW].Version[0] = gExternalSoftVersion[2];
//    gUserSoeData[eRECORD_NOW].Version[1] = gExternalSoftVersion[3]; 
    switch(*recordType)
    {
        case eRECORD_MCU_RESET:
            sRecordNum = 1;
            gUserSoeData[eRECORD_NOW].State1 = 0x02;
            gUserSoeData[eRECORD_NOW].State2 = 0x00;
            break;
        case eRECORD_PRT_TRIGGER:
            sRecordNum = 3;
            gUserSoeData[eRECORD_NOW].State1 = (u8)USER_SOE_STATE;
            gUserSoeData[eRECORD_NOW].State2 = (u8)(USER_SOE_STATE>>8);

            break;
        case eRECORD_PRT_RLS:
            sRecordNum = 1;
            gUserSoeData[eRECORD_NOW].State1 = (u8)USER_SOE_STATE;
            gUserSoeData[eRECORD_NOW].State2 = (u8)(USER_SOE_STATE>>8);
            gUserSoeData[eRECORD_NOW].State2 |= ((u16)1 << (1));
            break;
        case eRECORD_SHUTDOWN:
            sRecordNum = 1;
            gUserSoeData[eRECORD_NOW].State1 = 0x04;
            gUserSoeData[eRECORD_NOW].State2 = 0x00;

            break;
        default:
            sRecordCount = 0;
            sRecordNum =0;
            *recordType = 0xFF;
            break;
    }
    gUserSoeData[eRECORD_NOW].CRC8 = GetCRC8(&gUserSoeData[eRECORD_NOW].Time.Year, sizeof(USER_STR_EVENTDATA)-1);
    if(sRecordCount < sRecordNum)
    {
        sRecordCount++;
    }
    else
    {
        sRecordCount = 0;
        sRecordNum = 0;
        *recordType = 0xFF;
    }

    if(0xFF != *recordType)
    {
        UserWriteSOEInfo(gUserSoeData[sRecordNum-1]);
    }
}

static void UserEventRecordReset(void)
{
    u8 RecordType = eRECORD_MCU_RESET;
    static u8 OvertimeCnt = 0;
    
//    sResetFlag = ACTIVE;//======================================
    
    if(sResetFlag)
    {
        if(Get_BQ769X2_ReadyState())
        {
            OvertimeCnt = 0;
            sResetFlag = NO_ACTIVE;
            UserRecordWorkEvtInfo(&RecordType); 
        }
        else
        {
            OvertimeCnt++;
            if(OvertimeCnt > 5)
            {
                OvertimeCnt = 0;
                sResetFlag = NO_ACTIVE;
                UserRecordWorkEvtInfo(&RecordType); 
            }
        }
    }
}
