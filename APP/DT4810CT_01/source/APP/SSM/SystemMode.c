//=============================================================================
//				           欣旺达电子股份有限公司
//                               研发中心三部
//-----------------------------------------------------------------------------
//文件名称: SystemMode.c
//文件标识:
//摘要    : 系统模式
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
#include "Data.h"
#include "SystemInfo.h"
#include "UserInfo.h"
#include "SystemMode.h"
#include "Systeminfo.h"
#include "Data.h"
#include "PortCheck.h"
#include "SOC_Interface.h"
//=============================================================================
//全局变量定义
//=============================================================================
//static u8 sCurrentState = eCurr_Idle;
//static u8 sCntMosOff = 0;
//static u8 sCntChrg = 0;
//static u16 sCntChrgRls = 0;
static u8 gFullChrgWaitFlag = 0;

//=============================================================================
//静态函数声明
//=============================================================================
static void WorkModeManage(void);
//static void CheckSystemModeCurrState(void);
//static void IdleModeManage(void);
//static void ChrgModeManage(void);

//=============================================================================
//接口函数定义
//=============================================================================
//=============================================================================
//函数名称: void SystemModeManage(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 系统模式管理
//注意事项: 周期10mS
//=============================================================================
void SystemModeManage(void)
{
//    CheckSystemModeCurrState();	//用于判断系统模式的电流状态需滤波1S

    if(eSSM_Work == gSystemState || eSSM_OTA == gSystemState ||eSSM_Sleep == gSystemState )	//判断工作状态下的系统模式
    {
        gMosHandle = ENABLE;
        WorkModeManage();																			//工作状态下的系统模式判断
    }
    else
    {
        gMosHandle = DISABLE;
    }

    gSystemModel = gSystemMode;
    gUserChrgModel = gChrgMode;

}

//=============================================================================
//函数名称: void FullChrgWaitCheck(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 满充后，充电器插入无法再充电
//注意事项: 周期1S
//=============================================================================
void FullChrgCheck(void)
{
    static u8 sCntFullChrgRls = 0;
    if(gSOC == 100 && gChrgSignal == eConnect)
    {
        gFullChrgWaitFlag = ACTIVE;
        sCntFullChrgRls = 0;
    }
    else
    {
        if(gSOC != 100)
        {
            sCntFullChrgRls++;
            if(sCntFullChrgRls > 5)
            {
                gFullChrgWaitFlag = NO_ACTIVE;
                sCntFullChrgRls = 0;
            }
        }
    }
}

//=============================================================================
//函数名称: u8 IsFullChg(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 满充标志判断
//注意事项:
//=============================================================================
u8 IsFullChg(void)
{
    return gFullChrgWaitFlag;
}

//=============================================================================
//静态函数定义
//=============================================================================
//=============================================================================
//函数名称: static void WorkModeManage(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 工作状态的模式管理
//注意事项: 周期100mS
//=============================================================================
static void WorkModeManage(void)
{
    static u8 sCntNoCurr = 0;
    
    switch(gSystemMode)
    {
        case eSysMode_NoChrg:
            //充电器在位且充电电流＞100mA，进入充电状态
            if((CONNECT == gChrgSignal)&&(eCHRG == gWorkState))
            {
                gSystemMode = eSysMode_Chrg;
            }
            break;
            
        case eSysMode_Chrg:
            //满充 或 无充电电流持续5s，退出充电状态
            if(ACTIVE == Get_Vsx_FullChargeFlag())
            {
                gSystemMode = eSysMode_NoChrg;
                sCntNoCurr = 0;
            }
            else if(eCHRG != gWorkState)
            {
                sCntNoCurr++;
                if(sCntNoCurr > 50)//50*100ms
                {
                    sCntNoCurr = 0;
                    gSystemMode = eSysMode_NoChrg;
                }
            }
            else
            {
                sCntNoCurr = 0;
            }
            break;
            
        default:
            gSystemMode = eSysMode_NoChrg;
        break;
    }
}

//=============================================================================
//函数名称: static void CheckSystemModeCurrState(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 检测系统模式下的电流状态
//注意事项: 此模式电流状态滤波1S
//=============================================================================
//static void CheckSystemModeCurrState(void)
//{
//    static u8 sCntIdle = 0;
//    static u8 sCntRun = 0;

//    if(eIdle == gWorkState)
//    {
//        sCntIdle++;
//        sCntRun = 0;
//        if(sCntIdle >= 100)
//        {
//            sCntIdle = 0;
//            sCurrentState = eCurr_Idle;
//        }
//    }
//    else
//    {
//        sCntIdle =0;
//        sCntRun++;
//        if(sCntRun >= 100)
//        {
//            sCntRun = 0;
//            sCurrentState = eCurr_Run;
//        }
//    }
//}

//=============================================================================
//函数名称: static void IdleModeManage(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 空闲模式管理，等待100ms后允许模式切换
//注意事项: 防止MOS高频切换
//=============================================================================
//static void IdleModeManage(void)
//{
//    switch(gIdleMode)
//    {
//    case eIdleMode_WaitMosOff:
//        sCntMosOff++;
//        if(sCntMosOff >= 1)
//        {
//            sCntMosOff = 0;
//            gIdleMode = eIdleMode_Exchange;
//        }
//        break;

//    case eIdleMode_Exchange:
//        break;

//    default:
//        sCntMosOff = 0;
//        gIdleMode = eIdleMode_WaitMosOff;
//    }
//}

//=============================================================================
//函数名称: static void ChrgModeManage(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 充电模式管理
//注意事项:
//=============================================================================
//static void ChrgModeManage(void)
//{
//    switch(gChrgMode)
//    {
//    case eChrgMode_WaitChrgCurr:	//检测充电状态，此模式用于检测充电器是否插入
//        if(gFullChrgWaitFlag)
//        {
//            gChrgMode = eChrgMode_FullChrg;
//        }
//        else if(eCHRG == gWorkState)	//检测充电电流持续1.5s，进入正在充电状态
//        {
//            sCntChrg++;
//            if(sCntChrg >= 150)
//            {
//                sCntChrg = 0;
//                gChrgMode = eChrgMode_Chrging;
//            }
//        }
//        else
//        {
//            sCntChrg = 0;
//        }
//        break;

//    case eChrgMode_Chrging:		//此模式为正常充电模式

//        if(gFullChrgWaitFlag)
//        {
//            gChrgMode = eChrgMode_FullChrg;
//        }
////         else if(eConnect != gChrgSignal)	//未检测到充电电流持续5s
//        else if(eCHRG != gWorkState)	//未检测到充电电流持续5s
//        {
//            sCntChrgRls++;
//            if(sCntChrgRls >= 500)
//            {
//                sCntChrgRls = 0;
//                gChrgMode = eChrgMode_WaitChrgCurr;
//            }
//        }
//        else
//        {
//            sCntChrgRls = 0;
//        }


//        break;

//    case eChrgMode_FullChrg:

//        if(0 == gFullChrgWaitFlag)
//        {
//            gChrgMode = eChrgMode_Chrging;
//        }
//        break;

//    default:
//        ;
//    }
//}



