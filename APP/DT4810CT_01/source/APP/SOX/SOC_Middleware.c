//=============================================================================
//				           欣旺达电子股份有限公�?
//                               研发中心软件�?
//-----------------------------------------------------------------------------
//文件名称: SOC_Middleware.c
//文件标识:
//摘要    : 新SOC模块 �?原平台之间的中间�?
//-----------------------------------------------------------------------------
//当前版本:
//作�?   :
//完成日期:
//-----------------------------------------------------------------------------
//取代版本:
//原作�? :
//完成日期:
//=============================================================================
#include "General.h"
#include "rtwtypes.h"
#include "SOC_Middleware.h"
#include "SOC_Interface.h"
#include "SOC.h"
#include "Data.h"
#include "time.h"
#include "BSPRTC.h"
#include "Calibrate.h"
#include "CrcLib.h"
#include "SystemInfo.h"
#include "BSPFlash.h"
#include "LoopFlashHandleModule.h"
#include "Data.h"
#include "record.h"
#include "EigenValue_Get.h"
#define EEPROM_FUIL



// 当前时间转化�?秒数�?
//static u32 CurrentTimeToNum(void);

static u8 CheckBattDataReady(void);

static u8 SOX_ReadFlash(void);


static u8 SOX_WriteFlash(void);

static u8 SocMid_setCycleCnt(u32 CycCnt);
static u8 SocMid_setSOH(u16 tempSOH, u8 tempSOH_Coe);
static u8 SocMid_setHisCap(u32 tempHisChrgCap, u32 tempHisDiscCap);
//static u8 SocMid_setHisEng(u16 tempHisChrgEng, u8 tempHisDiscEng);

static u8 ReInitSocFlag = 0;		// 重新初始化标�?

unsigned char gSocWakeCalcFinish = 0;

unsigned int gRelaxTime = 0;

u8 gStoreFlag = NO_ACTIVE;



/*
* 输入信号声明
*/
// 从控数据接收完成标志 0：正�?1：失�?

//=============================================================================================
//函数名称	: void SocWakeCalcTask(void)
//输入参数	: void
//输出参数	: void
//函数功能	: SOC唤醒计算任务
//注意事项	: 10ms任务
//=============================================================================================
void SocWakeCalcTask(void)
{
    static u8 step = 0;
    static u16 sCnt = 0;
    static u8 sCntTimeOut = 0;

    // 写入循环次数后需要重新初始化
    if(1 == ReInitSocFlag)
    {
        ReInitSocFlag = 0;
        step = 0;
        gSocWakeCalcFinish = 0;
    }

    switch(step)
    {
    case 0://初始化参�?并读取EEP中的参数�?
        SOC_initialize();
        SOX_ReadFlash();

        step = 1;
        break;

    case 1: // 500ms检测一次，等待数据接收完成�?s超时
        sCnt++;
        if(sCnt > 50)
        {
            sCnt = 0;
            if(TRUE == CheckBattDataReady())
            {
                sCntTimeOut = 0;
                tSocPackInputInfo.Vsx_rcvSCU_fail = 0;
                step = 2;
            }
            else
            {
                sCntTimeOut++;
                if(sCntTimeOut >= 10)
                {
                    sCntTimeOut = 0;
                    tSocPackInputInfo.Vsx_rcvSCU_fail = 1;
                    step = 3;
                }
            }
        }
        break;

    case 2://数据接收完成后等�?s，进入下一状�?
        sCnt++;
        if(sCnt > 100)
        {
            sCnt = 0;
            step = 3;
        }
        break;

    case 3: //计算唤醒SOC
        Fcn_SOCInitTask_WkUp();
        step = 4;
        break;

    case 4: //流程结束
        gSocWakeCalcFinish = 1;
        break;

    default:
        step = 0;
    }
}
//=============================================================================================
//函数名称	: void DreamCalcSOCPara(void)
//输入参数	: void
//输出参数	: void
//函数功能	: 客户校准SOC标定参数
//注意事项	: 100ms任务
//=============================================================================================
void DreamCalcSOCPara(void)
{
//    if(GETBIT16(gDreamSocCaliCmd, eSOC_CALIB_SOH_FCC))
//    {
//        CLRBIT16(gDreamSocCaliCmd, eSOC_CALIB_SOH_FCC);
//        SocMid_setBSOC(tSocPackGlobalPara.S32_gPackBSOC);
//    }
//    if(GETBIT16(gDreamSocCaliCmd, eSOC_CALIB_HisSumCycNum))
//    {
//        CLRBIT16(gDreamSocCaliCmd, eSOC_CALIB_HisSumCycNum);
//        SocMid_setCycleCnt(tSocPackGlobalPara.U32_gHisSumCycNum);		
//    }
    
    u8 i = 0;
	s_LoopFlashData sloopFlashData = {0};
    
    if(1 == gDreamSocCaliCmd)
    {
        /* 获取数据 */
        for(i = 0; i < 3; i++)
        {
            if(TRUE == LoopFlash_read(&sloopFlashData))
            {
                break;
            }
        }
        sloopFlashData.NVM_SOC.HisSumCycNum = tSocPackGlobalPara.U32_gHisSumCycNum;
        sloopFlashData.NVM_SOC.CycNum_FCC = tSocPackGlobalPara.U32_gHisSumCycNum;//tSocPackOutputInfo.Sxx_CycNum_FCC;
        sloopFlashData.NVM_SOC.delta_tsoc_Cyc = (u16)0;//tSocPackOutputInfo.Sxx_delta_tsoc_Cyc;
        sloopFlashData.NVM_SOC.soh_FCC = tSocPackGlobalPara.U16_gSOH_FCC;
        sloopFlashData.NVM_SOC.soh_FCC_Coefficient = tSocPackOutputInfo.Sxx_soh_FCC_Coefficient;
        
        sloopFlashData.NVM_SOC.HisChgSumCap = tSocPackOutputInfo.Sxx_HisChgSumCap;
        sloopFlashData.NVM_SOC.HisDisChgSumCap = tSocPackOutputInfo.Sxx_HisDisChgSumCap;
        sloopFlashData.NVM_SOC.chkSum = GetModbusCRC16((u8 *)&sloopFlashData.NVM_SOC, (sizeof(sloopFlashData.NVM_SOC) - 2));
        
        // 写入EEPROM
        for(i = 0; i < 3; i++)
        {
          if(LoopFlash_write(sloopFlashData))
          {
            if(LoopFlash_read(&sloopFlashData))
            {
                ReInitSocFlag = 1;
                Set_U32_gHisSumCycNum(sloopFlashData.NVM_SOC.HisSumCycNum);
                Set_U16_gSOH_FCC(sloopFlashData.NVM_SOC.soh_FCC);
                gDreamSocCaliCmd = 0;
//                CLRBIT16(gDreamSocCaliCmd, eSOC_CALIB_HisSumCycNum);
                return;
            }
          }
        }
    }
}
//=============================================================================================
//函数名称	: void CalcSOCPara(void)
//输入参数	: void
//输出参数	: void
//函数功能	: 校准SOC标定参数
//注意事项	: 100ms任务
//=============================================================================================
void CalcSOCPara(void)
{
    //u32 buffer = 0;

    if(GETBIT16(gSocCaliCmd, eSOC_CALIB_PackBSOC))
    {
        CLRBIT16(gSocCaliCmd, eSOC_CALIB_PackBSOC);
        SocMid_setBSOC(tSocPackGlobalPara.S32_gPackBSOC);
    }

    if(GETBIT16(gSocCaliCmd, eSOC_CALIB_HisSumCycNum))
    {
        CLRBIT16(gSocCaliCmd, eSOC_CALIB_HisSumCycNum);
        SocMid_setCycleCnt(tSocPackGlobalPara.U32_gHisSumCycNum);
    }

    if(GETBIT16(gSocCaliCmd, eSOC_CALIB_PackHisChgCap))
    {
        CLRBIT16(gSocCaliCmd, eSOC_CALIB_PackHisChgCap);
        SocMid_setHisCap(tSocPackGlobalPara.U32_gPackHisChgCap, tSocPackGlobalInfo.U32_gPackHisDisChgCap);
    }

    if(GETBIT16(gSocCaliCmd, eSOC_CALIB_PackHisDisChgCap))
    {
        CLRBIT16(gSocCaliCmd, eSOC_CALIB_PackHisDisChgCap);
        SocMid_setHisCap(tSocPackGlobalInfo.U32_gPackHisChgCap, tSocPackGlobalPara.U32_gPackHisDisChgCap);
    }

    if(GETBIT16(gSocCaliCmd, eSOC_CALIB_SOH_FCC))
    {
        CLRBIT16(gSocCaliCmd, eSOC_CALIB_SOH_FCC);
        SocMid_setSOH(tSocPackGlobalPara.U16_gSOH_FCC, tSocPackGlobalInfo.U8_gSOH_FCC_Coefficient);
    }

    if(GETBIT16(gSocCaliCmd, eSOC_CALIB_SOH_FCC_Coefficient))
    {
        CLRBIT16(gSocCaliCmd, eSOC_CALIB_SOH_FCC_Coefficient);
        SocMid_setSOH(tSocPackGlobalInfo.U16_gSOH_FCC, tSocPackGlobalPara.U8_gSOH_FCC_Coefficient);
    }

    if(GETBIT16(gSocCaliCmd, eSOC_CALIB_PackTSOCDisp))
    {
        CLRBIT16(gSocCaliCmd, eSOC_CALIB_PackTSOCDisp);
        SocMid_setTSOC(tSocPackGlobalPara.U16_gPackTSOCDisp);
    }

}

// 1s
void SocMidTask_FullFlag_1s()
{
    static u8 sCntLowVolt = 0;
    static u16 sCntChrgFull = 0;
    static u8 sCntChrgOverVolt = 0;
    static u8 sCntChrgFullRls = 0;
    static u8 sCntDischrgFullRls = 0;
    static u8 sCntBqErr = 0;
    static u16 sStartRecordChrg = 0;
    static u16 sStartRecordDisc = 0;

    if(PrtDisConnect)
    {
        sCntLowVolt = 0;
        sCntChrgFull = 0;
        sCntChrgFullRls = 0;
        sCntDischrgFullRls = 0;
        return;
    }

    if(((gWorkState == eIdle) || (gWorkState == eDISCHRG))	//非充电情况，检测放空条�?且此时最大电压小�?.25V
            && (gVoltMax < 4250))
    {
        if((PrtCellUnderV | PrtCellHardUnderV | PrtPackUnderV) && (NO_ACTIVE == gErrAFE.BYTE))	//发生放电欠压，认为放�?
        {
            sCntBqErr++;
            if(sCntBqErr > gDiscEndTime)
            {
                sCntLowVolt = 0;
                sCntBqErr = 0;
                tSocPackInputInfo.Vsx_FullDischargeFlag = 1;
            }
        }
        else if(((gVoltMin <= gDiscEndCellVolt) 	//检测放空条�?
                 || (gVoltAvg <= gDiscEndAvgVolt)) && (NO_ACTIVE == gErrAFE.BYTE))
        {
            sCntBqErr = 0;
            sCntLowVolt++;
            if(sCntLowVolt >= gDiscEndTime)
            {
                sCntLowVolt = 0;
                tSocPackInputInfo.Vsx_FullDischargeFlag = 1;
            }
        }
        else
        {
            sCntBqErr = 0;
            sCntLowVolt = 0;
        }
    }
    else
    {
        sCntBqErr = 0;
        sCntLowVolt = 0;
    }

    if(((gWorkState == eIdle) || (gWorkState == eCHRG))	//非放电情况，检测充满条�?且此时最小电压大�?.6V，平均电压大�?V
            && (gVoltMin >= 3600)
            && (gVoltAvg >= 4000))
    {
        if(PrtOverV | PrtHardOverV | PrtOverV2)	//发生过压，认为充�?
        {
            sCntChrgOverVolt++;
            if(sCntChrgOverVolt > 10)
            {
                sCntChrgOverVolt = 0;
                sCntChrgFull = 0;
                tSocPackInputInfo.Vsx_FullChargeFlag = 1;
            }
        }
        else if((gVoltMax >= gChrgEndCellVolt) //当充电器插入充电时，检测充电截止条�?
                && ( gACurValue <= gChrgEndCurrent
                     && (gWorkState == eCHRG)))
        {
            sCntChrgFull++;
            sCntChrgOverVolt = 0;
            if(sCntChrgFull >= gChrgEndTime)
            {
                sCntChrgFull = 0;
                //置充满标志，且剩余容量等于满充容量FCC
                tSocPackInputInfo.Vsx_FullChargeFlag = 1;
            }
        }
        else
        {
            sCntChrgOverVolt = 0;
            sCntChrgFull = 0;
        }
    }
    else
    {
        sCntChrgOverVolt = 0;
        sCntChrgFull = 0;
    }

    // 释放
    if(1 == tSocPackInputInfo.Vsx_FullDischargeFlag)
    {
        sCntDischrgFullRls++;
        if(sCntDischrgFullRls >= CNT_FULL_FLAG_RLS)
        {
            tSocPackInputInfo.Vsx_FullDischargeFlag = 0;
        }
    }
    else
    {
        sCntDischrgFullRls = 0;
    }

    if(1 == tSocPackInputInfo.Vsx_FullChargeFlag)
    {
        sCntChrgFullRls++;
        if(sCntChrgFullRls >= CNT_FULL_FLAG_RLS)
        {
            tSocPackInputInfo.Vsx_FullChargeFlag = 0;
        }
    }
    else
    {
        sCntChrgFullRls = 0;
    }

    if(tSocPackGlobalInfo.U16_gPackTSOCDisp <= 9500)
    {
        sStartRecordChrg = 1;
    }

    if(tSocPackGlobalInfo.U16_gPackTSOCDisp >= 500)
    {
        sStartRecordDisc = 1;
    }

    if(1 == sStartRecordChrg)
    {
        if(1 == tSocPackInputInfo.Vsx_FullChargeFlag)
        {
            sStartRecordChrg = 0;
            RecordWorkEvtInfo(eSOC_FullChrg);
        }
    }

    if(1 == sStartRecordDisc)
    {
        if(1 == tSocPackInputInfo.Vsx_FullDischargeFlag)
        {
            sStartRecordDisc = 0;
            RecordWorkEvtInfo(eSOC_FullDisc);
        }
    }
}

void SocMidTask_UpdataRelaxTime_1s(void)
{
    static u8 sCntChrg = 0;
    static u8 sCntDischrg = 0;
    //static u8 sRecordRelax = 0;

    if(eCHRG == gWorkState)
    {
        sCntChrg++;
        sCntDischrg = 0;

        if(sCntChrg > 5)
        {
            sCntChrg = 0;
            gRelaxTime = 0;
        }
    }
    else if(eDISCHRG == gWorkState)
    {
        sCntDischrg++;
        sCntChrg = 0;

        if(sCntDischrg > 5)
        {
            sCntDischrg = 0;
            gRelaxTime = 0;
        }
    }
    else
    {
        sCntChrg = 0;
        sCntDischrg = 0;
        gRelaxTime++;
    }

}

//==============================================================================
//函数名称: void SOC_Integral_task(void)
//输入参数: void
//输出参数: void
//功能描述: SOC积分任务，timer1 10ms执行
//注意事项:
//==============================================================================
void SOC_Integral_task(void)
{
    static u8 sState = 0;

    if((eRunPerm_AllRun == gRunPermission)
            || (eRunPerm_LongWake == gRunPermission)
            || (eRunPerm_ExternalWake == gRunPermission))
    {
        if(gSocWakeCalcFinish == 1)
        {
            Fcn_BSOC_IntgTask_10ms();
            switch (sState)
            {
            default:
                sState = 0;
                break;

            case 0:
                Fcn_HisCapCalcTask_100ms_1();
                break;

            case 1:
                Fcn_BSOCCalcTask_100ms_2();
                break;

            case 2:
                Fcn_TSOCCalcTask_100ms_3();
                break;

            case 3:
                Fcn_TSOCDispCalcTask_100ms_4();
                break;

            case 4:
                Fcn_EDVCorrectionTask_100ms_5();
                break;

            case 5:
                Fcn_CycNumCalcTask_100ms_6();
                break;

            case 6:
                //Fcn_AvgCurrentCalcTask_100ms_7();
                break;

            case 7:
                break;

            case 8:
                break;

            case 9:
                break;
            }

            sState++;
            if(sState >= 10)
            {
                sState = 0;
            }
        }
    }

}


//=============================================================================================
//函数名称	:  u8 CheckBattDataReady(void)
//输入参数	:  void
//输出参数	:  TRUE 就绪 FALSE 未就�?
//函数功能	:  检测电池数据就�?
//注意事项	:
//=============================================================================================
static u8 CheckBattDataReady(void)
{
//前端电流正常工作的判�?
    if((BqReadyState == 0)
            || (gVoltMin <= 2000)
            || (gVoltMax >= 4500)
            || (gTempMin <= -40)
            || (gTempMax >= 100))
    {
        return FALSE;
    }

    return TRUE;
}
//==============================================================================
//函数名称: void SOC_WriteEEPare(void)
//输入参数: void
//输出参数: void
//功能描述: 将参数写入EEPROM
//注意事项:
//==============================================================================
void SOC_WriteEEPareTask(void)
{
    if(1 == tSocPackOutputInfo.Vsx_NVMStoreFlag)
    {
        SOX_WriteFlash();
    }
}
//=============================================================================================
//函数名称	:  void InitSocPackInfo(void)
//输入参数	:  void
//输出参数	:  void
//返回�?	�?void
//函数功能	:  初始化电芯参数数�?
//注意事项	:
//=============================================================================================
void InitSocPackInfo(void)
{
    tSocPackGlobalInfo.S32_gPackBSOC	= 0;				    // 用于标定的全局变量：PackBSOC_1e5
    tSocPackGlobalInfo.U32_gHisSumCycNum = 0;					// 用于标定的全局变量：历史充放电循环次数
    tSocPackGlobalInfo.U32_gPackHisChgCap = 0;				    // 用于标定的全局变量：历史充电总容�?
    tSocPackGlobalInfo.U32_gPackHisDisChgCap = 0;			    // 用于标定的全局变量：历史放电总容�?
    tSocPackGlobalInfo.U16_gSOH_FCC = 0;						// 用于标定的全局变量：FCC对应的SOH
    tSocPackGlobalInfo.U8_gSOH_FCC_Coefficient = 0;
    tSocPackGlobalInfo.U16_gPackTSOCDisp = 0;					// 用于标定的全局变量：PackTSOC_disp

    tSocPackInputInfo.Vsx_rcvSCU_fail = 0;                      //从控数据接收完成标志 0：正�?1：失�?
    tSocPackInputInfo.Vxx_cell_v_max = 0;                       //单体电压最大�?
    tSocPackInputInfo.Vxx_cell_v_min = 0;                       //单体电压最小�?
    tSocPackInputInfo.Vxx_temp_min = 0;                         //单体温度最小�?
    tSocPackInputInfo.Vsx_NVMHisSumCapBusChk_fail = 0;          //NVM中历史充/放电总容量总线数据校验标志 0：正�?1：失�?
    tSocPackInputInfo.Mxx_HisChgSumCap = 0;                     //NVM中历史充电总容�?
    tSocPackInputInfo.Mxx_HisDisChgSumCap = 0;                  //NVM中历史放电总容�?
    tSocPackInputInfo.Vsx_NVMCycNumBusChk_fail = 0 ;            //NVM中历史充/放电循环次数总线数据校验标志 0：正�?1：失�?
    tSocPackInputInfo.Mxx_HisSumCycNum = 0;                     //NVM中累计循环次�?
    tSocPackInputInfo.Mxx_delta_tsoc_Cyc = 0;                   //NVM中当次循环TSOC_disp变化�?
    tSocPackInputInfo.Vsx_NVMSohBusChk_fail = 0;                //NVM中SOH相关总线数据校验标志 0：正�?1：失�?
    tSocPackInputInfo.Mxx_soh_FCC = 0;                          //NVM中通过满充容量计算的SOH
    tSocPackInputInfo.Mxx_soh_FCC_Coefficient = 0;              //NVM中通过满充容量计算的SOH在PackSOH计算中的权重
    tSocPackInputInfo.Vxx_pack_current = 0;                     //电池包电流，单位�?.1A  单位改为mA
    tSocPackInputInfo.Vsx_FullChargeFlag = 0;                   //电池包满充标志位 0：未满充 1：充�?
    tSocPackInputInfo.Vxx_SmallCurrentRelaxTime = 0;            //电池包小电流静置时间 单位：min
    tSocPackInputInfo.Vsx_FullDischargeFlag = 0;                //电池包满放标志位 0：未放空 1：放�?
    tSocPackInputInfo.Vxx_BOL_soh_FCC = 0;                      //BOL阶段Pack的相对于电芯总容量的SOH

    memset(&tSocPackOutputInfo, 0, sizeof(tSocPackOutputInfo));
}

static u8 SOX_ReadFlash(void)
{
    u8 i = 0;
    s_LoopFlashData sloopFlashData = {0};
    u8 result = 0;

    /* 获取数据 */
    for(i = 0; i < 3; i++)
    {
        result = LoopFlash_read(&sloopFlashData);
        if(TRUE == result)
        {
            break;
        }
    }

    //for(i = 0; i < 3; i++)
    {
        if(TRUE == result)
        {
            if(sloopFlashData.NVM_SOC.chkSum == GetModbusCRC16((u8 *)&sloopFlashData.NVM_SOC, (sizeof(sloopFlashData.NVM_SOC) - 2)))
            {
                tSocPackInputInfo.Mxx_HisChgSumCap = sloopFlashData.NVM_SOC.HisChgSumCap;
                tSocPackInputInfo.Mxx_HisDisChgSumCap = sloopFlashData.NVM_SOC.HisDisChgSumCap;
                tSocPackInputInfo.Vsx_NVMHisSumCapBusChk_fail = 0;

                if(sloopFlashData.NVM_SOC.HisSumCycNum >= 60000)
                {
                    tSocPackInputInfo.Mxx_HisSumCycNum = 0;
                }
                else
                {
                    tSocPackInputInfo.Mxx_HisSumCycNum = sloopFlashData.NVM_SOC.HisSumCycNum;
                }

                if(sloopFlashData.NVM_SOC.HisSumCycNum >= 60000)
                {
                    tSocPackInputInfo.Mxx_HisSumCycNum = 0;
                }
                else
                {
                    tSocPackInputInfo.Mxx_HisSumCycNum = sloopFlashData.NVM_SOC.HisSumCycNum;
                }
                tSocPackInputInfo.Mxx_CycNum_FCC = sloopFlashData.NVM_SOC.CycNum_FCC;
                tSocPackInputInfo.Mxx_delta_tsoc_Cyc = sloopFlashData.NVM_SOC.delta_tsoc_Cyc;
                tSocPackInputInfo.Vsx_NVMCycNumBusChk_fail = 0;

                if((sloopFlashData.NVM_SOC.soh_FCC > 1000) || (sloopFlashData.NVM_SOC.soh_FCC < 300))
                {
                    tSocPackInputInfo.Mxx_soh_FCC = 1000;
                    tSocPackInputInfo.Vsx_NVMSohBusChk_fail = 1;
                }
                else
                {
                    tSocPackInputInfo.Mxx_soh_FCC = sloopFlashData.NVM_SOC.soh_FCC;
                    tSocPackInputInfo.Vsx_NVMSohBusChk_fail = 0;
                }
                tSocPackInputInfo.Mxx_soh_FCC_Coefficient = sloopFlashData.NVM_SOC.soh_FCC_Coefficient;

                gSoxInitCheckFlag_HisEng = 1;
                gSoxInitCheckFlag_HisCap = 1;
                return(1);
            }

        }
        tSocPackInputInfo.Mxx_HisChgSumCap = 0;
        tSocPackInputInfo.Mxx_HisDisChgSumCap = 0;
        tSocPackInputInfo.Vsx_NVMHisSumCapBusChk_fail = 1;


        tSocPackInputInfo.Mxx_HisSumCycNum = 0;
        tSocPackInputInfo.Mxx_delta_tsoc_Cyc = 0;
        tSocPackInputInfo.Vsx_NVMCycNumBusChk_fail = 1;

        tSocPackInputInfo.Mxx_soh_FCC = 0;
        tSocPackInputInfo.Mxx_soh_FCC_Coefficient = 0;
        tSocPackInputInfo.Vsx_NVMSohBusChk_fail = 1;
    }

    return(0);
}
static u8 SOX_WriteFlash(void)
{
    u8 i = 0;
    s_LoopFlashData sloopFlashData = {0};

    /* 获取数据 */
    for(i = 0; i < 3; i++)
    {
        if(TRUE == LoopFlash_read(&sloopFlashData))
        {
            break;
        }
    }
    sloopFlashData.NVM_SOC.HisSumCycNum = tSocPackOutputInfo.Sxx_HisSumCycNum;
    sloopFlashData.NVM_SOC.HisChgSumCap = tSocPackOutputInfo.Sxx_HisChgSumCap;
    sloopFlashData.NVM_SOC.HisDisChgSumCap = tSocPackOutputInfo.Sxx_HisDisChgSumCap;
    sloopFlashData.NVM_SOC.CycNum_FCC = tSocPackOutputInfo.Sxx_CycNum_FCC;
    sloopFlashData.NVM_SOC.delta_tsoc_Cyc = tSocPackOutputInfo.Sxx_delta_tsoc_Cyc;
    sloopFlashData.NVM_SOC.soh_FCC = tSocPackOutputInfo.Sxx_soh_FCC;
    sloopFlashData.NVM_SOC.soh_FCC_Coefficient = tSocPackOutputInfo.Sxx_soh_FCC_Coefficient;
    sloopFlashData.NVM_SOC.chkSum = GetModbusCRC16((u8 *)&sloopFlashData.NVM_SOC, (sizeof(sloopFlashData.NVM_SOC) - 2));

    for(i = 0; i < 3; i++)
    {
        if(LoopFlash_write(sloopFlashData))
        {
            return(1);
        }
    }
    return(0);
}

static u8 SocMid_setCycleCnt(u32 CycCnt)
{
    u8 i = 0;

    s_LoopFlashData sloopFlashData = {0};

    /* 获取数据 */
    for(i = 0; i < 3; i++)
    {
        if(TRUE == LoopFlash_read(&sloopFlashData))
        {
            break;
        }
    }

    sloopFlashData.NVM_SOC.HisChgSumCap = tSocPackOutputInfo.Sxx_HisChgSumCap;
    sloopFlashData.NVM_SOC.HisDisChgSumCap = tSocPackOutputInfo.Sxx_HisDisChgSumCap;
    sloopFlashData.NVM_SOC.HisSumCycNum = CycCnt;
    sloopFlashData.NVM_SOC.HisSumCycNum = CycCnt;
    sloopFlashData.NVM_SOC.delta_tsoc_Cyc = (u16)0;
    sloopFlashData.NVM_SOC.soh_FCC = tSocPackOutputInfo.Sxx_soh_FCC;
    sloopFlashData.NVM_SOC.soh_FCC_Coefficient = tSocPackOutputInfo.Sxx_soh_FCC_Coefficient;
    sloopFlashData.NVM_SOC.chkSum = GetModbusCRC16((u8 *)&sloopFlashData.NVM_SOC, (sizeof(sloopFlashData.NVM_SOC) - 2));
    // 写入EEPROM

    for(i = 0; i < 3; i++)
    {
        if(LoopFlash_write(sloopFlashData))
        {
            if(LoopFlash_read(&sloopFlashData))
            {
                ReInitSocFlag = 1;
                Set_U32_gHisSumCycNum(sloopFlashData.NVM_SOC.HisSumCycNum);
                Set_U32_gHisSumCycNum(sloopFlashData.NVM_SOC.HisSumCycNum);
                return(1);
            }
        }
    }
    return(0);

}

static u8 SocMid_setSOH(u16 tempSOH, u8 tempSOH_Coe)
{
    u8 i = 0;

    s_LoopFlashData sloopFlashData = {0};

    /* 获取数据 */
    for(i = 0; i < 3; i++)
    {
        if(TRUE == LoopFlash_read(&sloopFlashData))
        {
            break;
        }
    }

    //FlashReadSection(SOX_NVM_ADD,(u8*)(&NVM_SOC), sizeof(tNVM_SOXType));
    sloopFlashData.NVM_SOC.HisChgSumCap = tSocPackOutputInfo.Sxx_HisChgSumCap;
    sloopFlashData.NVM_SOC.HisDisChgSumCap = tSocPackOutputInfo.Sxx_HisDisChgSumCap;
    sloopFlashData.NVM_SOC.HisSumCycNum = tSocPackOutputInfo.Sxx_HisSumCycNum;
    sloopFlashData.NVM_SOC.delta_tsoc_Cyc = tSocPackOutputInfo.Sxx_delta_tsoc_Cyc;
    sloopFlashData.NVM_SOC.soh_FCC = tempSOH;
    sloopFlashData.NVM_SOC.soh_FCC_Coefficient = tempSOH_Coe;
    sloopFlashData.NVM_SOC.chkSum = GetModbusCRC16((u8 *)&sloopFlashData.NVM_SOC, (sizeof(sloopFlashData.NVM_SOC) - 2));
    // 写入EEPROM

    for(i = 0; i < 3; i++)
    {
        if(LoopFlash_write(sloopFlashData))
        {
            if(LoopFlash_read(&sloopFlashData))
            {
                ReInitSocFlag = 1;
                Set_U16_gSOH_FCC(sloopFlashData.NVM_SOC.soh_FCC);
                Set_U8_gSOH_FCC_Coefficient(sloopFlashData.NVM_SOC.soh_FCC_Coefficient);
                return(1);
            }
        }
    }
    return(0);
}

static u8 SocMid_setHisCap(u32 tempHisChrgCap, u32 tempHisDiscCap)
{
    u8 i = 0;
    s_LoopFlashData sloopFlashData = {0};

    /* 获取数据 */
    for(i = 0; i < 3; i++)
    {
        if(TRUE == LoopFlash_read(&sloopFlashData))
        {
            break;
        }
    }
    //FlashReadSection(SOX_NVM_ADD,(u8*)(&NVM_SOC), sizeof(tNVM_SOXType));
    sloopFlashData.NVM_SOC.HisChgSumCap = tempHisChrgCap;
    sloopFlashData.NVM_SOC.HisDisChgSumCap = tempHisDiscCap;
    sloopFlashData.NVM_SOC.HisSumCycNum = tSocPackOutputInfo.Sxx_HisSumCycNum;
    sloopFlashData.NVM_SOC.delta_tsoc_Cyc = tSocPackOutputInfo.Sxx_delta_tsoc_Cyc;
    sloopFlashData.NVM_SOC.soh_FCC = tSocPackOutputInfo.Sxx_soh_FCC;
    sloopFlashData.NVM_SOC.soh_FCC_Coefficient = tSocPackOutputInfo.Sxx_soh_FCC_Coefficient;
    sloopFlashData.NVM_SOC.chkSum = GetModbusCRC16((u8 *)&sloopFlashData.NVM_SOC, (sizeof(sloopFlashData.NVM_SOC) - 2));

    // 写入EEPROM
    for(i = 0; i < 3; i++)
    {
        if(LoopFlash_write(sloopFlashData))
        {
            if(LoopFlash_read(&sloopFlashData))
            {
                ReInitSocFlag = 1;
                Set_U32_gPackHisChgCap(sloopFlashData.NVM_SOC.HisChgSumCap);
                Set_U32_gPackHisDisChgCap(sloopFlashData.NVM_SOC.HisDisChgSumCap);
                return(1);
            }
        }
    }
    return(0);
}

void SocMid_setBSOC(s32 tempBSOC)
{
    Set_S32_gPackBSOC(tempBSOC);
}

void SocMid_setTSOC(u16 tempTSOC)
{
    Set_U16_gPackTSOCDisp(tempTSOC);
}
