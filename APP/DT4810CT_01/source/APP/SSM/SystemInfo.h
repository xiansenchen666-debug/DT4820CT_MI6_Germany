//==============================================================================
//			                欣旺达电子股份有限公司
//                               研发中心软件部
//------------------------------------------------------------------------------
//文件名称: SystemInfo.h
//文件标识:
//摘要    : 系统数据模块
//------------------------------------------------------------------------------
//当前版本:
//作者    :
//完成日期:
//------------------------------------------------------------------------------
//取代版本:
//原作者  :
//完成日期:
//==============================================================================
#ifndef __SYSTEMINFO_H
#define __SYSTEMINFO_H

//==============================================================================
//包含的头文件
//==============================================================================
#include <General.h>
//==============================================================================
//宏定义
//==============================================================================

//==============================================================================
//数据结构声明
//==============================================================================
typedef enum
{
    eSSM_Work = 0,
    eSSM_Sleep = 1,
    eSSM_CheckExternWake = 2,
    eSSM_Shutdwon = 3,
    eSSM_OTA = 4,
    eMaxSSMNum
} e_SSMType;

typedef enum
{
    eSleep_Wake = 0,
    eSleep_Stop = 1,
    eSleep_ShortWake = 2,
    eSleep_LongWake = 3,
    eMaxSleepNum
} e_SleepType;

typedef enum
{
    eShutdown_Wake = 0,
    eShutdown_Stop = 1,
    eShutdown_ShortWake = 2,
    eShutdown_LongWake = 3,
    eMaxShutdownNum
} e_ShutdownType;

typedef enum
{
    eSysMode_NoChrg = 0,
    eSysMode_Chrg = 1,
//    eSysMode_Disc = 2,
    eMaxSysModeNum
} e_SysModeType;

typedef enum
{
    eIdleMode_WaitMosOff = 0,
    eIdleMode_Exchange = 1,
    eMaxIdleModeNum
} e_SysIdleSubModeType;

typedef enum
{
    eChrgMode_WaitChrgCurr = 0,
    eChrgMode_Chrging = 1,
    eChrgMode_FullChrg = 2,
    eMaxChrgModeNum
} e_SysChrgSubModeType;

typedef enum
{
    eDiscPlus_DerictOutput = 0,
    eDiscPlus_StopDisc = 1,
    eDiscPlus_Discing = 2,			//指令放电模式
    eMaxDiscPlusNum
} e_SysDiscPlusSubModeType;

typedef enum	//运行权限
{
    eRunPerm_AllRun = 0,			//所有模块运行
    eRunPerm_LongWake = 1,	  //长唤醒模式，停止通讯模块
    eRunPerm_ExternalWake = 2,//外部唤醒模式，停止采样和通讯模块
    eRunPerm_AllStop = 3,			//所有模块停止
    eRunPerm_OTAStatus = 4,		//OTA状态
    eRunPerm_EnterShut = 5
} e_RunPermissionType;

//==============================================================================
//全局变量声明
//==============================================================================
extern volatile u8 gSystemState;
extern volatile u8 gSleepState;
extern volatile u8 gShutdownState;
extern volatile u8 gSystemMode;
extern volatile u8 gIdleMode;
extern volatile u8 gChrgMode;
extern volatile u8 gDiscPlusMode;
extern volatile u8 gRunPermission;	//运行权限

extern u8 gMosHandle;
extern u8 gRTCWake;

extern u8 gVoltSampleState;

extern u8 gPrtState;
extern u8 gRecoverFault;
extern u8 gPermanentFault;

extern u8 gChrgPrt;
extern u8 gDiscPrt;
extern u8 gBattPrt;

extern u8 gWakePriod;

//==============================================================================
//接口函数声明
//==============================================================================
//=============================================================================
//函数名称: void CheckPrtType(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 检测保护类型
//注意事项:	在MOS控制前调用
//=============================================================================
void CheckPrtType(void);

//=============================================================================
//函数名称: void ClearRTCWake(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 清除RTC唤醒标志
//注意事项:
//=============================================================================
void ClearRTCWake(void);

#endif /* SYSTEMINFO_H_ */
