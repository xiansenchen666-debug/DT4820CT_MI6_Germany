//=============================================================================
//				           欣旺达电子股份有限公司
//                               研发中心三部
//-----------------------------------------------------------------------------
//文件名称: SystemInfo.c
//文件标识:
//摘要    : 系统状态相关数据
//-----------------------------------------------------------------------------
//当前版本: V1.00
//作者    : xzy
//完成日期:
//-----------------------------------------------------------------------------
//取代版本:
//原作者  :
//完成日期:
//=============================================================================
//=============================================================================
//包含的头文件
//=============================================================================
#include "CommonHead.h"
//#include "UserInfo.h"
//#include "Sleep.h"
#include "SystemInfo.h"
#include "Data.h"
#include "SystemCtrl.h"

//==============================================================================
//数据结构声明
//==============================================================================
//=============================================================================
//全局变量定义
//=============================================================================
volatile u8 gSystemState = eSSM_Work;							//系统状态
volatile u8 gSleepState = eSleep_Stop;							//休眠状态
volatile u8 gShutdownState = eShutdown_Stop;					//存储状态
volatile u8 gSystemMode = eSysMode_NoChrg;						//工作模式
volatile u8 gIdleMode = eIdleMode_WaitMosOff;					//空闲模式
volatile u8 gChrgMode = eChrgMode_WaitChrgCurr;					//充电状态
volatile u8 gDiscPlusMode = eDiscPlus_DerictOutput;				//放电状态
volatile u8 gRunPermission = eRunPerm_AllRun;	                //运行权限

u8 gMosHandle = DISABLE;
u8 gRTCWake = eTimerNoWake;

u8 gVoltSampleState = ACTIVE;

u8 gPrtState = NO_ACTIVE;
u8 gRecoverFault = NO_ACTIVE;
u8 gPermanentFault = NO_ACTIVE;

u8 gChrgPrt = NO_ACTIVE;
u8 gDiscPrt = NO_ACTIVE;
u8 gBattPrt = NO_ACTIVE;

u8 gWakePriod = 0;

//=============================================================================
//静态函数声明
//=============================================================================

//=============================================================================
//接口函数定义
//=============================================================================
//=============================================================================
//函数名称: void SystemInfoInit(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 系统数据初始化
//注意事项:
//=============================================================================
void SystemInfoInit(void)
{

}

//=============================================================================
//函数名称: void CheckPrtType(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 检测保护类型
//注意事项:	在MOS控制前调用
//=============================================================================
void CheckPrtType(void)
{
    if(PrtNoBalance 			//判断电池故障：此故障模式下，不能充放电
            | PrtCellInvalid
            | PrtChrgMosInvalid
            | PrtDiscMosInvalid
            | PrtDisConnect
            | PrtMosHighTemp
            | MosTempDisconn
            | CellTempDisconn
            | ErrCommBq)
    {
        gBattPrt = ACTIVE;
    }
    else
    {
        gBattPrt = NO_ACTIVE;
    }
    if(PrtCellUnderV			//判断放电故障：此故障模式下，不能放电
            | PrtPackUnderV
            | PrtCellHardUnderV
            | PrtDiscOverCLv1
            | PrtDiscOverCLv2
            | PrtHardDiscOverCur
            | PrtShortCircuit
            | PrtDiscHighT
            | PrtDiscLowT
            | PrtHardOCDL
            | PrtHardSCDL)
    {
        gDiscPrt = ACTIVE;
    }
    else
    {
        gDiscPrt = NO_ACTIVE;
    }

    if(PrtOverV						//判断充电故障：此故障模式下，不能充电
            | PrtOverV2
            | PrtHardOverV
            | PrtChrgOverC
            | PrtChrgOverC2
            | PrtChrgHighT
            | PrtChrgLowT)
    {
        gChrgPrt = ACTIVE;
    }
    else
    {
        gChrgPrt = NO_ACTIVE;
    }

    if(gBattPrt | gDiscPrt | gChrgPrt) //判断是否发生故障
    {
        gPrtState = ACTIVE;
    }
    else
    {
        gPrtState = NO_ACTIVE;
    }

    if(PrtNoBalance 		//判断机械或永久性故障
            | PrtCellInvalid
            | PrtChrgMosInvalid
            | PrtDiscMosInvalid
            | PrtDisConnect
//			| BalTempDisconn
            | MosTempDisconn
            | CellTempDisconn
            | ErrCommBq)
    {
        gPermanentFault = ACTIVE;
    }
    else
    {
        gPermanentFault = NO_ACTIVE;
    }

    if(
//			 PrtBalHighTemp		//判断可恢复故障
        PrtMosHighTemp
        | gChrgPrt
        | gDiscPrt)
    {
        gRecoverFault = ACTIVE;
    }
    else
    {
        gRecoverFault = NO_ACTIVE;
    }
}

//=============================================================================
//函数名称: void ClearRTCWake(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 清除RTC唤醒标志
//注意事项:
//=============================================================================
void ClearRTCWake(void)
{
    gRTCWake = eTimerNoWake;
    return ;
}

//=============================================================================
//静态函数定义
//=============================================================================

