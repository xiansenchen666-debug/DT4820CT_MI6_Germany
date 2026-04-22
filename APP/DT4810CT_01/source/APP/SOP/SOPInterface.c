//==============================================================================
//			                 欣旺达电子股份有限公司
//                               研发中心软件部
//------------------------------------------------------------------------------
//文件名称: SOPInterface.c
//文件标识:
//摘要    : SOP模块接口
//------------------------------------------------------------------------------
//当前版本: V1.0
//作者    :
//完成日期:
//------------------------------------------------------------------------------
//取代版本:
//原作者  :
//完成日期:
//==============================================================================

//==============================================================================
//包含的头文件
//==============================================================================
#include "CommonHead.h"
#include "rtwtypes.h"
//#include "SystemInfo.h"
#include "SOC_Interface.h"
#include "SOPInterface.h"
#include "Data.h"
//#include "SSM_Interface.h"
#include "PortCheck.h"
#include "SystemInfo.h"

//==============================================================================
//全局变量定义
//==============================================================================
t_SOPInputDataTypeDef tSOPInputData;
t_SOPOutputDataTypeDef tSOPOutputData;
t_SOPInnerDataTypeDef tSOPInnerData;
//==============================================================================
//静态函数申明
//==============================================================================

//==============================================================================
//接口函数定义
//==============================================================================
//输入参数
s16 Get_Vsx_Tmax(void)
{
    s16 buf;
    buf = (s16)gTempMax;
    tSOPInputData.Vsx_Tmax = 10*buf;
    return tSOPInputData.Vsx_Tmax;
}

s16 Get_Vsx_Tmin(void)
{
    s16 buf;
    buf = (s16)gTempMin;
    tSOPInputData.Vsx_Tmin = 10*buf;
    return tSOPInputData.Vsx_Tmin;
}

//u16 Get_Sxx_tsoc_disp(void)
//{
//    tSOPInputData.Sxx_tsoc_disp = tSocPackOutputInfo.Sxx_tsoc_disp;
//    return tSOPInputData.Sxx_tsoc_disp;
//}

//u8 Get_Vbx_dschgLimit0_req(void)
//{
//    if(PrtUnderVoltAvg || PrtUnderVoltMin  || PrtHardUnderV || PrtDiscLowTLv1 || PrtDiscHighTLv1 || PrtDiscLowTLv2
//        ||PrtDiscHighTLv2 || PrtMosHighTemp||PrtNoBalance || PrtCellInvalid|| PrtDisConnect||PrtDiscMosInvalid )
//    {
//        tSOPInputData.Vbx_dschgLimit0_req = 1;
//    }
//    else
//    {
//        tSOPInputData.Vbx_dschgLimit0_req = 0;
//    }
//    return tSOPInputData.Vbx_dschgLimit0_req;
//    return 1;
//}

u8 Get_Vbx_regenLimit0_req(void)
{
    if(	 (ACTIVE == gChrgPrt)|| (ACTIVE == gBattPrt))
    {
        tSOPInputData.Vbx_regenLimit0_req = 1;	
    }
    else
    {
        tSOPInputData.Vbx_regenLimit0_req = 0;
    }
    return tSOPInputData.Vbx_regenLimit0_req;
}

//u8 Get_Vbx_chgerIn(void)
//{
//    if(gSSM_WorkState == DEF_eWork_Chg)
//    if(eConnect == gChrgSignal )
//    {
//        tSOPInputData.Vbx_chgerIn = 1;
//    }else
//    {
//        tSOPInputData.Vbx_chgerIn = 0;
//    }
//    return tSOPInputData.Vbx_chgerIn;
//}

u16 Get_Vxx_pack_soh_disp(void)
{
    tSOPInputData.Vxx_pack_soh_disp = tSocPackOutputInfo.Vxx_pack_soh_disp;
    return tSOPInputData.Vxx_pack_soh_disp;
}

//u32 Get_Vxx_sleepTime(void)
//{
//    tSOPInputData.Vxx_sleepTime = 0; /* 电池包进入休眠的时长，单位：s */
//	gSleepTime = 0;
//    return tSOPInputData.Vxx_sleepTime;
//}

u16 Get_Vxx_chgCV(void)
{
    tSOPInputData.Vxx_chgCV = 4200;//(ChrgLimitVolt * 10) / 2 + 10;
    return tSOPInputData.Vxx_chgCV;
}

//输出参数
//u16 Get_Vxx_dschgLimt_I(void)
//{
//    return tSOPOutputData.Vxx_dschgLimt_I;
//}

u16 Get_Vxx_regenLimt_I(void)
{
    return tSOPOutputData.Vxx_regenLimt_I;
}

//void Set_Vxx_dschgLimt_I(u16 arg_Vxx_dschgLimt_I)
//{	
//    tSOPOutputData.Vxx_dschgLimt_I = arg_Vxx_dschgLimt_I;
//    DiscLimitCurrValue = tSOPtputData.Vxx_dschgLimt_I;
//}

void Set_Vxx_regenLimt_I(u16 arg_Vxx_regenLimt_I)
{
    tSOPOutputData.Vxx_regenLimt_I = arg_Vxx_regenLimt_I;
//    gRequestCurrValue = arg_Vxx_regenLimt_I*10;
//    ChrgLimitCurrValue = tSOPOutputData.Vxx_regenLimt_I;
//    AllPackChrgLimitCurr = ChrgLimitCurrValue/10;
}

//void Set_Vxx_ChgCurPrt_Thr(u16 arg_Vxx_ChgCurPrt_Thr)
//{
//    tSOPOutputData.Vxx_ChgCurPrt_Thr = arg_Vxx_ChgCurPrt_Thr;
//}


//调试用参数
//s32 Get_S32_consQ(void)
//{
//    return tSOPInnerData.S32_consQ;
//}
//void Set_S32_consQ(s32 arg_S32_consQ)
//{	
//    tSOPInnerData.S32_consQ = arg_S32_consQ;
//}

//s32 Get_S32_peakQL(void)
//{
//    return tSOPInnerData.S32_peakQL;
//}
//void Set_S32_peakQL(s32 arg_S32_peakQL)
//{	
//    tSOPInnerData.S32_peakQL = arg_S32_peakQL;
//}

//s32 Get_S32_peakQM(void)
//{
//    return tSOPInnerData.S32_peakQM;
//}
//void Set_S32_peakQM(s32 arg_S32_peakQM)
//{	
//    tSOPInnerData.S32_peakQM = arg_S32_peakQM;
//}

//s32 Get_S32_peakQH(void)
//{
//    return tSOPInnerData.S32_peakQH;
//}
//void Set_S32_peakQH(s32 arg_S32_peakQH)
//{	
//    tSOPInnerData.S32_peakQH = arg_S32_peakQH;
//}

//s16 Get_Vxx_discMapPeak(void)
//{
//    return tSOPInnerData.Vxx_discMapPeak;
//}
//void Set_Vxx_discMapPeak(s16 arg_Vxx_discMapPeak)
//{	
//    tSOPInnerData.Vxx_discMapPeak = arg_Vxx_discMapPeak;
//}

//s16 Get_Vxx_discMapCons(void)
//{
//    return tSOPInnerData.Vxx_discMapCons;
//}
//void Set_Vxx_discMapCons(s16 arg_Vxx_discMapCons)
//{	
//    tSOPInnerData.Vxx_discMapCons = arg_Vxx_discMapCons;
//}

s16 Get_Vxx_chgerMap(void)
{
    return tSOPInnerData.Vxx_chgerMap;
}
void Set_Vxx_chgerMap(s16 arg_Vxx_chgerMap)
{	
    tSOPInnerData.Vxx_chgerMap = arg_Vxx_chgerMap;
}

//s16 Get_Vxx_chgMapCons(void)
//{
//    return tSOPInnerData.Vxx_chgMapCons;
//}
//void Set_Vxx_chgMapCons(s16 arg_Vxx_chgMapCons)
//{	
//    tSOPInnerData.Vxx_chgMapCons = arg_Vxx_chgMapCons;
//}

//s16 Get_Vxx_chgMapPeak(void)
//{
//    return tSOPInnerData.Vxx_chgMapPeak;
//}
//void Set_Vxx_chgMapPeak(s16 arg_Vxx_chgMapPeak)
//{	
//    tSOPInnerData.Vxx_chgMapPeak = arg_Vxx_chgMapPeak;
//}



