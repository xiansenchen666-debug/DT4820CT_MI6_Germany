//=============================================================================
//				           欣旺达电子股份有限公司
//                             研发中心软件部
//-----------------------------------------------------------------------------
//文件名称: PortCheck.c
//文件标识:
//摘要    : 端口检测
//-----------------------------------------------------------------------------
//当前版本:
//作者    :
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
#include "CommonUart.h"
#include "BSPGPIO.h"
#include "SystemInfo.h"
#include "Data.h"
#include "PortCheck.h"
#include "AFEManage.h"
#include  "Soft_PFD.h"
#include "MosControl.h"
//=============================================================================
//全局变量定义
//=============================================================================
volatile u8 gChrgInterrupt = NO_ACTIVE;
//volatile u8 gChrgerPreventMos = NO_ACTIVE;
//volatile u8 gChrgerCheckFlag = NO_ACTIVE;
volatile u8 gDetInterrupt = NO_ACTIVE;
volatile u8 gComInterrupt = NO_ACTIVE;

u8 gAfeWorkSignal = eCut;	//前端工作信号
u8 gLoadSignal = eCut;	    //放电MOS断开时，检测有效
u8 gChrgSignal = eCut; 	    //仅在保护后检测
u8 gDetSignal = eCut;
//u8 gChrgPreventMosSignal = eCut;	//用于判断防打火MOS开启的充电有效信号

//=============================================================================
//静态函数声明
//=============================================================================

//=============================================================================
//接口函数定义
//=============================================================================
//=============================================================================
//函数名称: void AfeWorkScan(void)
//输入参数: void
//输出参数: void
//功能描述: 前端工作检测
//注意事项: 100ms执行一次
//=============================================================================
void AfeWorkScan(void)
{
    gAfeWorkSignal = eConnect;

//		static u8 sCntWork = 0;
//		static u8 sCntNoWork = 0;
//
//		if(ACTIVE == CHECK_BQWORK)
//		{
//				sCntWork++;
//				if(sCntWork > 3)
//				{
//						sCntWork = 0;
//				}
//				sCntNoWork = 0;
//		}
//		else
//		{
//				sCntNoWork++;
//				if(sCntNoWork > 3)
//				{
//						sCntNoWork = 0;
//						gAfeWorkSignal = eCut;
//				}
//				sCntWork = 0;
//		}
}

//=============================================================================
//函数名称: void ChargerScan(void)
//输入参数: void
//输出参数: void
//功能描述: 充电器在位信号检测
//注意事项: 10ms执行一次
//=============================================================================
void ChargerScan(void)
{
    static u8 sCntChgConnect = 0;
    static u16 sCntNoChgCut1 = 0;

    static u32 sVpack_in = 0;

    gPackVolt = DirectCmdReg.PackVolatge;
    sVpack_in = 10* DirectCmdReg.PackVolatge;
    //充电器在位信号检测
    if(CUT == gChrgSignal)
    {
        if((CUT == PreventMosState) && (sVpack_in+1500 >= gVoltSum))//防反接断开且C+电压＞19.5V，持续600ms
        {
            sCntChgConnect++;
            if(sCntChgConnect > 60)
            {
                sCntChgConnect = 0;
                gChrgSignal = CONNECT;
            }
        }
        else
        {
            sCntChgConnect = 0;
        }
        sCntNoChgCut1 = 0;
    }
    else
    {
        if((sVpack_in + 1500 < gVoltSum)&&(eCHRG != gWorkState))//无电流且C+电压≤19.5V，持续5s
        {
            sCntNoChgCut1++;
            if(sCntNoChgCut1 > 100)
            {
				gRechgMosEnable = ENABLE;//使能防反MOS在充电器插入时开启一次
                gChrgSignal = CUT;
                sCntNoChgCut1 = 0;
            }
        }
        else
        {
            sCntNoChgCut1 = 0;
        }
        sCntChgConnect = 0;
    }
}


//=============================================================================
//函数名称: void LoadScan(void)
//输入参数: void
//输出参数: void
//功能描述: 负载扫描
//注意事项: 100ms执行一次 1S标志置起或复位
//=============================================================================
void LoadScan(void)
{
    static u8 sCntLoad = 0;
    static u8 sCntNoLoad = 0;
    u8 Check_load =0;
    
    gLdVolt = DirectCmdReg.LDPinVoltage;
    if(gSystemState == eSSM_Work && sCntDOCRls >= 3)
//    if(gSystemState == eSSM_Work && ((sCntDOCRls >= 3)||PrtHardOCDL||PrtHardSCDL) )
    { 
        /*开启负载检测功能*/
        AfeCommand_onlySubcommandsTable(LOAD_DETECT_ON);
        if((DirectCmdReg.LDPinVoltage)*10 < 4000)          //Bq配置的USer为10mV 没有开值很小
        {
            Check_load = 1;
        }
        else
        {
            Check_load = 0;   
        }
        if(DmosState == CUT)
        {
            if(CONNECT == Check_load)
            {
                sCntLoad++;
                if(sCntLoad > 10)
                {
                    sCntLoad = 0;
                    gLoadSignal = eConnect;
                }
                sCntNoLoad = 0;
            }
            else
            {
                sCntNoLoad++;
                if(sCntNoLoad > 10)
                {
                    sCntNoLoad = 0;
                    gLoadSignal = eCut;  //负载移除了
                }
                sCntLoad = 0;
            }
        }
        else
        {
            sCntLoad = 0;
            sCntNoLoad = 0;
            gLoadSignal = eUnknow;
        }
    }
    else
    {
        AfeCommand_onlySubcommandsTable(LOAD_DETECT_OFF);
        sCntLoad = 0;
        sCntNoLoad = 0;
        gLoadSignal = eUnknow;
    }
}

//=============================================================================
//函数名称: void ChargerPulseScan(void)
//输入参数: void
//输出参数: void
//功能描述: 充电器脉冲扫描
//注意事项: 10ms执行一次 2S内无脉冲，则检测为无脉冲输入；有连续两次脉冲，则认为有脉冲输入
//=============================================================================
//void ChargerPulseScan(void)
//{
//    static u8 sFalseTriggeringCount = 0;
//    static u16 sTimeoutCount = 0;

////    if((CUT == gChrgSignal)||(gFastChargStep != eStep_ChargeCheck))
////    {
////        gHandshakeEventFlag = eHandshake_Default;
////        sFalseTriggeringCount = 0;
////        sTimeoutCount = 0;
////        gFastChrgerInterrupt = NO_ACTIVE;
////        gFastChrgFlag = NO_ACTIVE;
////        return;
////    }
//    
//    if(gFastChargStep != eStep_ChargeCheck)
//    {
//        gHandshakeEventFlag = eHandshake_Default;
//        sFalseTriggeringCount = 0;
//        sTimeoutCount = 0;
//        gFastChrgerInterrupt = NO_ACTIVE;
//        gFastChrgFlag = NO_ACTIVE;
//        return;
//    }   

//    //触发一次中断100ms后，gFastChrgerCheckCount才能再次在中断中累加，防止干扰信号短时间内多次触发中断
//    if(ACTIVE == gFastChrgerInterrupt)
//    {
//        sTimeoutCount = 0;//触发中断，清除超时计数
//        sFalseTriggeringCount++;
//        if(sFalseTriggeringCount > 10)
//        {
//            sFalseTriggeringCount = 0;
//            gFastChrgerInterrupt = NO_ACTIVE;
//        }
//    }
//    else
//    {
//        sFalseTriggeringCount = 0;
//    }
//    
//    //检测到2次脉冲，认为有快充充电器接入事件触发
//    if(gFastChrgerCheckCount >= 2)
//    {
//        gChargeType = eChargeType_Fast;
//        gFastChrgerCheckCount = 0;
//        gFastChrgFlag = ACTIVE;
//        sTimeoutCount = 0;
//    }
//    else//检测到充电器接入后的2s内未检测到2次脉冲，清空脉冲计数，并进入盲充模式
//    {
//        sTimeoutCount++;
//        if(sTimeoutCount > 200)
//        {
//            gChargeType = eChargeType_Common;
//            gHandshakeEventFlag = eHandshake_Fail;
//            gFastChrgerCheckCount = 0;
//            sTimeoutCount = 0;
//        }
//    }
//    
//    if(CUT == gChrgSignal)
//    {
//        gHandshakeEventFlag = eHandshake_Default;
////        sFalseTriggeringCount = 0;
////        sTimeoutCount = 0;
//        gFastChrgerInterrupt = NO_ACTIVE;
//        gFastChrgFlag = NO_ACTIVE;
//    }

//}



//=============================================================================
//函数名称: void DetScan(void)
//输入参数: void
//输出参数: void
//功能描述: DET在位检测,
//注意事项: 100ms执行一次
//=============================================================================
void DetScan(void)
{
    static u8 sCntDet = 0;
    static u8 sCntNoDet = 0;

    if(CONNECT == CHECK_DET)	//DET防抖1S
    {
        sCntDet++;
        if(sCntDet > 10)
        {
            sCntDet = 0;
            gDetSignal = eConnect;
        }
        sCntNoDet = 0;
    }
    else
    {
        sCntNoDet++;
        if(sCntNoDet > 10)
        {
            sCntNoDet = 0;
            gDetSignal = eCut;
        }
        sCntDet = 0;
    }
}

//=============================================================================
//函数名称: void ChrgPreventMosScan(void)
//输入参数: void
//输出参数: void
//功能描述: 充电防反mos有效(用于判断防反MOS开启的扫描)
//注意事项: 10ms执行一次
//=============================================================================
//void ChrgPreventMosScan(void)
//{
//    static u8 sCntChg = 0;
//    static u8 sCntChgRls = 0;

//    /* 防打火MOS中断触发时，滤波300ms开启，延时2s关闭
//    * --------------------------------------------- */
//    if((CUT == CHECK_CHARGE && gChrgerPreventMos == ACTIVE)||((DirectCmdReg.PackVolatge)>=5300))/* 接入信号有效 && 有充电器接入中断 */
//    {
//        /* 滤波300ms允许开启防打火MOS标志 */
//        sCntChg++;
//        if(sCntChg > 30)
//        {
//            sCntChg = 0;
//            gChrgPreventMosSignal = eConnect;
//            gChrgerPreventMos = NO_ACTIVE;
//        }
//        sCntChgRls = 0;
//    }
//    else
//    {
//        gChrgerPreventMos = NO_ACTIVE;

//        /* 延时2s关闭允许开启防打火MOS标志 */
//        sCntChgRls++;
//        if(sCntChgRls > 200)
//        {
//            sCntChgRls = 0;
//            gChrgPreventMosSignal = eCut;
//        }
//        sCntChg = 0;
//    }
//}


