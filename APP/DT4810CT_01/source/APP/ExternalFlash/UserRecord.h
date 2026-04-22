//==============================================================================
//			               
//                            
//------------------------------------------------------------------------------
//文件名称: UserRecord.h
//文件标识:
//摘要    : 履历记录头文件
//------------------------------------------------------------------------------
//当前版本:
//作者    :
//完成日期:
//------------------------------------------------------------------------------
//取代版本:
//原作者  :
//完成日期:
//==============================================================================
#ifndef __USER_RECORD_H
#define __USER_RECORD_H

//==============================================================================
//包含的头文件
//==============================================================================
#include "SOE2.h"
//==============================================================================
//宏定义
//==============================================================================
#define START_RCD_TIMER         1800    //1s时间驱动
#define STOP_RCD_TIMER          5


#define CURRENT_LIMIT1          100//100MA


typedef enum
{
    eRECORD_NOW = 0,
    eRECORD_LAST_1SEC  = 1,
    eRECORD_LAST_2SEC  = 2
} EM_RECORD_TIME;

typedef enum
{
    eRECORD_MCU_RESET = 0,
    eRECORD_PRT_TRIGGER  = 1,
    eRECORD_PRT_RLS  = 2,
    eRECORD_SHUTDOWN  = 3
} EM_RECORD_DATA_TYPE;

#define USER_SOE_STATE   (u16)(((u16)0)                                          /* Bit0 预留 */             \
                | ((u16)0 << 1)                                             /* Bit1 MCU复位 */          \
                | ((u16)0 << 2)                                             /* Bit2 进入SHUTDOWN */     \
                | ((u16)PrtDiscMosInvalid << 3)                             /* Bit3 放电MOS异常 */      \
                | ((u16)PrtChrgMosInvalid << 4)                             /* Bit4 充电MOS异常 */      \
                | ((u16)PrtPackUnderV << 5)                                 /* Bit5 软件整包欠压保护 */ \
                | ((u16)PrtCellHardUnderV << 6)                             /* Bit6 严重欠压 */         \
                | ((u16)(PrtOverV || PrtCellUnderV || AlarmNoBalance) << 7) /* Bit7 单体电芯电压异常 */ \
                | ((u16)0 << 8)                                             /* Bit8 预留 */	            \
                | ((u16)0 << 9)                                             /* Bit9 故障恢复 */         \
                | ((u16)ErrCommBq << 10)                                    /* Bit10前端通讯故障 */     \
                | ((u16)(PrtChrgHighT||PrtChrgLowT||PrtDiscHighT||PrtDiscLowT||PrtMosHighTemp||AlarmCellTempOverTemp|| MosTempDisconn||CellTempDisconn) << 11)/* Bit11 温度异常*/   \
                | ((u16)(PrtChrgOverC || PrtChrgOverC2) << 12)              /* Bit12  充电过流*/        \
                | ((u16)PrtShortCircuit << 13)                              /* Bit13  短路*/            \
                | ((u16)PrtHardDiscOverCur << 14)                           /* Bit14  放电过流2*/       \
                | ((u16)(PrtDiscOverCLv1 || PrtDiscOverCLv2) << 15))        /* Bit15  放电过流1*/


void UserRecordEvtInit(void);
//void UserRecordWorkEvtInfo(u8 recordType);
void UserWorkStateEvent(void);
//void UserEventRecordReset(void);
void UserEventRecordShutdown(void);

#endif
