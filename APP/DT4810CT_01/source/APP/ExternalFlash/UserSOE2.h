//==============================================================================
//                          欣旺达电子股份有限公司
//                               研发中心软件部
//------------------------------------------------------------------------------
//文件名称: SOE2.h
//文件标识:
//摘要    : 事件顺序记录文件
//------------------------------------------------------------------------------
//当前版本:
//作者    :
//完成日期:
//------------------------------------------------------------------------------
//取代版本:
//原作者  :
//完成日期:
//==============================================================================
#ifndef __USERSOE2_H
#define __USERSOE2_H

//==============================================================================
//包含的头文件
//==============================================================================
#include "BSPRTC.h"

//==============================================================================
//数据结构声明
//==============================================================================
#pragma pack(1)
//日志事件头记录数据结构
typedef struct
{
    u16 EvtNum;
    u32 StartAddr;
    u32 EndAddr;
    u32 EvtHeadCrc;
} USER_STR_EVENTHEAD;

typedef struct
{
    u8 Year;
    u8 Mon;
    u8 Day;
    u8 Hour;
    u8 Min;
    u8 Sec;
}t_UserSoeTime;

typedef struct
{
//    t_UserSoeTime Time;
//    u16 State;
//    
//    u8 ChVoltMax;
//    u16 CellVoltMax;
//    u8 ChVoltMin;
//    u16 CellVoltMin;
//    
//    u8 CellTemp1;
//    u8 CellTemp2;
//    u8 MosTemp;
//    u16 Current;
//    u8 SOC;
//    u16 PackinVolt;
//    u8 Version[2];
//    u8 CRC8;
    t_UserSoeTime Time;
    u8 State1;
    u8 State2;
    u8 ChVoltMax;
    u8 CellVoltMaxH;
    u8 CellVoltMaxL;
    u8 ChVoltMin;
    u8 CellVoltMinH;
    u8 CellVoltMinL;
    u8 CellTemp1;
    u8 CellTemp2;
    u8 MosTemp;
    u8 CurrentH;
    u8 CurrentL;
    u8 SOC;
    u8 PackinVoltH;
    u8 PackinVoltL;
    u8 Version[2];
    u8 CRC8;
}USER_STR_EVENTDATA;

typedef struct
{
    u8 IndexH;
    u8 IndexL;
} USER_EVENT_INDEX;

#pragma pack()



#define USER_HEAD_START_ADDR     0x040000  //记录重要事件头的开始地址
//说明:以下四个地址只是存放事件区域的起始和结束地址,
//不是事件信息的起始地址(存放最早事件的地址)和结束地址(存放最新事件的地址),
//当区域记录事件满了后,覆盖最早的事件,起始地址将会比结束地址大一个事件长度的地址

//每条32字节  每扇区128条  共512条 4个扇区
//0x41000~0x44FFF
#define USER_EVENT_START_ADDR    0x041000  //记录重要事件信息存放区域的开始地址


#define USER_EVENT_HEAD_LEN      (sizeof(USER_STR_EVENTHEAD))    //事件头长度
#define USER_EVENT_INFO_LEN     (32)                            //事件信息长度

#define USER_EVENT_MAX_NUM      512     // 数目小于1500
#define USER_EVENT_END_ADDR			(USER_EVENT_START_ADDR + (USER_EVENT_MAX_NUM * USER_EVENT_INFO_LEN))

#define RTC_RECORD_START_ADDR    0x050000  //记录实时RTC地址
#define RTC_RECORD_COPY_ADDR    0x051000  //记录实时RTC备份地址
//读取日志事件类型
#define USER_SOE_HEAD      0    //
#define USER_SOE_DATA      1    //

extern USER_EVENT_INDEX tReadRecordDataIndex;;
extern USER_STR_EVENTHEAD tUserEvtHead;
extern u8 gUserEvtHead[2];
extern USER_STR_EVENTDATA tUserEvtBuf;

void UserSOEModuleInit(void);
u8 UserWriteSOEInfo(USER_STR_EVENTDATA tWrtBuf);
void UserReadSOEInfo(u8 Style, u16 Index);

#if(USER_EVENT_MAX_NUM > 1500)
#error"履历地址越界"
#endif

#endif
