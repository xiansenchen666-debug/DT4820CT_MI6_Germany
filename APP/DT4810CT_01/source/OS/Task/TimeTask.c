//==============================================================================
//				           欣旺达电子股份有限公司
//                             研发中心软件部
//------------------------------------------------------------------------------
//文件名称: TimeTask.c
//文件标识:
//摘要    : 定时任务
//------------------------------------------------------------------------------
//当前版本:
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
#include "stdio.h"
#include "TimeTask.h"
#include "AFEManage.h"
#include "EigenValue_Get.h"
#include "Protect.h"
#include "MosControl.h"
#include "CommonUart.h"
#include "SystemCtrl.h"
#include "SSM.h"
#include "BSPDriver.h"
#include "SOC_Middleware.h"
#include "Data.h"
#include "Systeminfo.h"
#include "SystemMode.h"
#include  "Portcheck.h"
#include "UserInfo.h"
#include "SOC.h"
#include "Record.h"
#include "OTPCfg.h"
#include "CrcLib.h"
#include "Calibrate.h"
#include "ChgIntervalHandle.h"
#include "msp_hwi2c.h"
#include "E_Lite_OTAHandle.h"
#include "SOP_charger.h"
//==============================================================================
//全局变量定义
//==============================================================================
//静态函数声明
//==============================================================================

//==============================================================================
//接口函数定义
//==============================================================================
//==============================================================================
//函数名称:	void Task1ms(void)
//输入参数: void
//输出参数: void
//功能描述:	10ms驱动的10ms周期任务
//注意事项:
//==============================================================================
void Task1ms(void)
{
    if(eRunPerm_AllRun == gRunPermission || eRunPerm_ExternalWake ==gRunPermission || eRunPerm_OTAStatus == gRunPermission)
    {
        UART1_TxDMATask();
        CommonUartRxTask();
    }
}

//==============================================================================
//函数名称:	void Task10ms(void)
//输入参数: void
//输出参数: void
//功能描述:	10ms驱动的10ms周期任务
//注意事项:
//==============================================================================
void Task10ms(void)
{
    /*系统状态机*/
    SystemStateMachine();
    /*工作状态管理*/
    SystemModeManage();
    SOC_Integral_task();

    if(eRunPerm_AllRun == gRunPermission || gRunPermission == eRunPerm_LongWake )
    {
        /*SOC唤醒任务*/
        SocWakeCalcTask();
        /*充电防反mos有效*/
//        ChrgPreventMosScan();
        /*故障检测*/
        CheckPrtType();
        /*二次防止打火MOS*/
        FuncMosControl();
        /*前端数据的获取*/
        Afe_Work_Task();
        //==================TEST==========================
//        ChargeCheckTask();
    } 
    if((eRunPerm_AllRun == gRunPermission)
            || (eRunPerm_LongWake == gRunPermission)
            || (eRunPerm_ExternalWake == gRunPermission))
    {
        /*充电器识别*/
        ChargerScan();
    }
}

//==============================================================================
//函数名称:	void Task50msBy10ms_1(void)
//输入参数: void
//输出参数: void
//功能描述:	10ms驱动的50ms周期任务
//注意事项:
//==============================================================================
void Task50msBy10ms_1(void)
{
    if(gConfigParaTask)
    {      
        /*工厂配置参数*/
        ParaConfigure();
    }
}

//==============================================================================
//函数名称:	void Task50msBy10ms_2(void)
//输入参数: void
//输出参数: void
//功能描述:	10ms驱动的50ms周期任务
//注意事项:
//==============================================================================
void Task50msBy10ms_2(void)
{
    if((eRunPerm_AllRun == gRunPermission)
            || (eRunPerm_LongWake == gRunPermission))
    {
        /*校准SOC标定参数*/
        CalcSOCPara();
        DreamCalcSOCPara();
        //通讯判断
        ScanCommunicationFlag();  
        if(ACTIVE == gStoreFlag)
        {
            gStoreFlag = NO_ACTIVE;
            /*实际SOC的LoopFlash的存储*/
            SOC_WriteEEPareTask();
        }
    }
}

//==============================================================================
//函数名称:	void Task50msBy10ms_3(void)
//输入参数: void
//输出参数: void
//功能描述:	10ms驱动的50ms周期任务
//注意事项:
//==============================================================================
void Task50msBy10ms_3(void)
{
    if(eRunPerm_AllRun == gRunPermission || gRunPermission == eRunPerm_LongWake )
    {
//        /*前端采集的原始数据读取任务*/
//        Afe_Work_Task();
    }
}

//==============================================================================
//函数名称:	void Task50msBy10ms_4(void)
//输入参数: void
//输出参数: void
//功能描述:	10ms驱动的50ms周期任务
//注意事项:
//==============================================================================
void Task50msBy10ms_4(void)
{

}

//==============================================================================
//函数名称:	void Task50msBy10ms_5(void)
//输入参数: void
//输出参数: void
//功能描述:	10ms驱动的50ms周期任务
//注意事项:
//==============================================================================
void Task50msBy10ms_5(void)
{
    if((eRunPerm_AllRun == gRunPermission) || (eRunPerm_LongWake == gRunPermission))
    {
        /*获取实时电压，电流，温度*/
        Get_RealData_Volt_Curr_Temp();
        /*获取电压电流温度等特征值,模式的判断*/
        EigenValue_Get();
    }
}
//==============================================================================
//函数名称:	void Task100ms(void)
//输入参数: void
//输出参数: void
//功能描述:	100ms驱动的100ms周期任务
//注意事项: 1.12ms
//==============================================================================
void Task100ms(void)
{
    if((eRunPerm_AllRun == gRunPermission)
            || (eRunPerm_LongWake == gRunPermission)
            || (eRunPerm_ExternalWake == gRunPermission))
    {
        /*负载检测*/
        LoadScan();
        /*充电器识别*/
        //ChargerScan();//转移到10ms任务
    }
    if((eRunPerm_AllRun == gRunPermission)
            || (eRunPerm_LongWake == gRunPermission)
      )
    {
        /*MOS控制*/
        MosManage();
    }
}

//==============================================================================
//函数名称:	void Task100msBy10ms_1(void)
//输入参数: void
//输出参数: void
//功能描述:	10ms驱动的100ms周期任务
//注意事项:
//==============================================================================
void Task100msBy10ms_1(void)
{
     MSP_I2C_FeedDog(&gI2C2);
    
}

//==============================================================================
//函数名称:	void Task100msBy10ms_2(void)
//输入参数: void
//输出参数: void
//功能描述:	10ms驱动的100ms周期任务
//注意事项:
//==============================================================================
void Task100msBy10ms_2(void)
{
    if((eRunPerm_AllRun == gRunPermission)
      || (eRunPerm_LongWake == gRunPermission)
      )
    {
        /*硬件保护状态获取*/
        Hard_Protect_Get_Task();
        /*硬件保护任务*/
        AFR_Err_Task();
        /*软件告警检测任务*/
        Soft_Warn_Task();
        /*软件保护检测任务*/
        Soft_Protect_Task();
        /*软件故障检测任务*/
        Soft_Fault_Task();
    }
     if(eRunPerm_AllRun == gRunPermission || eRunPerm_ExternalWake ==gRunPermission || eRunPerm_OTAStatus == gRunPermission  || (eRunPerm_LongWake == gRunPermission))
     {
        FEEDIWDG();
    }
   
}

//==============================================================================
//函数名称:	void Task100msBy10ms_3(void)
//输入参数: void
//输出参数: void
//功能描述:	10ms驱动的100ms周期任务
//注意事项:
//==============================================================================
void Task100msBy10ms_3(void)
{
    if((eRunPerm_AllRun == gRunPermission)|| (eRunPerm_LongWake == gRunPermission))
    {
        /*复位检测*/
//			CheckSystemRest();
        Fcn_SOPcurrentLimit_100ms();
    }
}

//==============================================================================
//函数名称:	void Task100msBy10ms_4(void)
//输入参数: void
//输出参数: void
//功能描述:	10ms驱动的100ms周期任务
//注意事项:
//==============================================================================
void Task100msBy10ms_4(void)
{
    if((eRunPerm_AllRun == gRunPermission)
            || (eRunPerm_LongWake == gRunPermission))
    {
        UserDataUpdate();
        ExtremeChrgTime_Get();
    }
}

//==============================================================================
//函数名称:	void Task100msBy10ms_5(void)
//输入参数: void
//输出参数: void
//功能描述:	10ms驱动的100ms周期任务
//注意事项:
//==============================================================================
void Task100msBy10ms_5(void)
{
    if((eRunPerm_AllRun == gRunPermission)
            || (eRunPerm_LongWake == gRunPermission))
    {
        tTimeCurrent = GetRTCTime();
        UserDataUpdate();
    }
    
    if(	 eRunPerm_AllRun == gRunPermission
            || eRunPerm_OTAStatus == gRunPermission)
    {
         /*OTA复位任务*/
        LQ_Elite_OTAHandle_RestAPPOperation();
    }
}

//==============================================================================
//函数名称:	void Task100msBy10ms_6(void)
//输入参数: void
//输出参数: void
//功能描述:	10ms驱动的100ms周期任务
//注意事项:
//==============================================================================
void Task100msBy10ms_6(void)
{

}

//==============================================================================
//函数名称:	void Task100msBy10ms_7(void)
//输入参数: void
//输出参数: void
//功能描述:	10ms驱动的100ms周期任务
//注意事项:
//==============================================================================
void Task100msBy10ms_7(void)
{

}

//==============================================================================
//函数名称:	void Task100msBy10ms_8(void)
//输入参数: void
//输出参数: void
//功能描述:	10ms驱动的100ms周期任务
//注意事项:
//==============================================================================
void Task100msBy10ms_8(void)
{

}

//==============================================================================
//函数名称:	void Task100msBy10ms_9(void)
//输入参数: void
//输出参数: void
//功能描述:	10ms驱动的100ms周期任务
//注意事项:
//==============================================================================
void Task100msBy10ms_9(void)
{

}

//==============================================================================
//函数名称:	void Task100msBy10ms_10(void)
//输入参数: void
//输出参数: void
//功能描述:	10ms驱动的100ms周期任务
//注意事项:
//==============================================================================
void Task100msBy10ms_10(void)
{

}

//==============================================================================
//函数名称:	void Task500msBy100ms_1(void)
//输入参数: void
//输出参数: void
//功能描述:	100ms驱动的500ms周期任务
//注意事项:
//==============================================================================
void Task500msBy100ms_1(void)
{
    
    if((eRunPerm_AllRun == gRunPermission)
    || (eRunPerm_LongWake == gRunPermission)
    || (eRunPerm_EnterShut == gRunPermission))//增加进入SHUTDOWN前的状态，防止IIC在写SHUTDOWN指令时出现异常导致SHUTDOWN失败
    { 
        MSP_I2CResetTask(&gI2C2);
        BQ769X2_ReadyCheck();
    }
}

//==============================================================================
//函数名称:	void Task500msBy100ms_2(void)
//输入参数: void
//输出参数: void
//功能描述:	100ms驱动的400ms周期任务
//注意事项:
//==============================================================================
void Task500msBy100ms_2(void)
{
}

//==============================================================================
//函数名称:	void Task500msBy100ms_3(void)
//输入参数: void
//输出参数: void
//功能描述:	100ms驱动的500ms周期任务
//注意事项:
//==============================================================================
void Task500msBy100ms_3(void)
{

}

//==============================================================================
//函数名称:	void Task500msBy100ms_4(void)
//输入参数: void
//输出参数: void
//功能描述:	100ms驱动的400ms周期任务
//注意事项: 540us
//==============================================================================
void Task500msBy100ms_4(void)
{  
    ADSampleManage();
}

//==============================================================================
//函数名称:	void Task1sBy100ms_1(void)
//输入参数: void
//输出参数: void
//功能描述:	100ms驱动的1s周期任务
//注意事项:
//==============================================================================
void Task1sBy100ms_1(void)
{
#ifndef AFE_BALANCE_PASSIVE_FUNC
    if(eRunPerm_AllRun == gRunPermission)
    {
        /*均衡管控*/
        Bal_Manage_Task();              
    }
    if((eRunPerm_AllRun == gRunPermission)
            || (eRunPerm_LongWake == gRunPermission)
            || (eRunPerm_ExternalWake == gRunPermission))
    {
        SocMidTask_UpdataRelaxTime_1s();
    }
#endif
}

//==============================================================================
//函数名称:	void Task1sBy100ms_2(void)
//输入参数: void
//输出参数: void
//功能描述:	100ms驱动的1s周期任务
//注意事项:
//==============================================================================
void Task1sBy100ms_2(void)
{
    if((eRunPerm_AllRun == gRunPermission)||(eRunPerm_LongWake == gRunPermission))
    {  
        /*满充检测*/
        FullChrgCheck();
        HisDiscEnergy_Get();
        HisDiscCapacity_Get();
        SelfDiscRate_Get();
        ExtremeStoreTime_Get();
    }
}

//==============================================================================
//函数名称:	void Task1sBy100ms_3(void)
//输入参数: void
//输出参数: void
//功能描述:	100ms驱动的1s周期任务
//注意事项:
//==============================================================================
void Task1sBy100ms_3(void)
{
    if((eRunPerm_AllRun == gRunPermission)
            || (eRunPerm_LongWake == gRunPermission))
    {
        /*温度数据处理*/
        TempValue_Get();
    }
}

//==============================================================================
//函数名称:	void Task1sBy100ms_4(void)
//输入参数: void
//输出参数: void
//功能描述:	100ms驱动的1s周期任务
//注意事项:
//==============================================================================
void Task1sBy100ms_4(void)
{

}

//==============================================================================
//函数名称:	void Task1sBy100ms_5(void)
//输入参数: void
//输出参数: void
//功能描述:	100ms驱动的1s周期任务
//注意事项:
//==============================================================================
void Task1sBy100ms_5(void)
{
    if((eRunPerm_AllRun == gRunPermission)
            || (eRunPerm_LongWake == gRunPermission)
            || (eRunPerm_ExternalWake == gRunPermission))
    {
        if(gSocWakeCalcFinish == 1)
        {
            Fcn_FCCCalcTask_1s_3();
        }
    }
}

//==============================================================================
//函数名称:	void Task1sBy100ms_6(void)
//输入参数: void
//输出参数: void
//功能描述:	100ms驱动的1s周期任务
//注意事项:
//==============================================================================
void Task1sBy100ms_6(void)
{
    if((eRunPerm_AllRun == gRunPermission)
            || (eRunPerm_LongWake == gRunPermission)
            || (eRunPerm_ExternalWake == gRunPermission))
    {
        /*工作状态事件记录*/
        WorkStateEvent();

        if(gSocWakeCalcFinish == 1)
        {
            Fcn_SOHCalcTask_1s_4();
        }
    }

}

//==============================================================================
//函数名称:	void Task1sBy100ms_7(void)
//输入参数: void
//输出参数: void
//功能描述:	100ms驱动的1s周期任务
//注意事项:
//==============================================================================
void Task1sBy100ms_7(void)
{
    if((eRunPerm_AllRun == gRunPermission)
            || (eRunPerm_LongWake == gRunPermission)
            || (eRunPerm_ExternalWake == gRunPermission))
    {
        if(gSocWakeCalcFinish == 1)
        {
            SocMidTask_FullFlag_1s();
        }
    }
}

//==============================================================================
//函数名称:	void Task1sBy100ms_8(void)
//输入参数: void
//输出参数: void
//功能描述:	100ms驱动的1s周期任务
//注意事项:
//==============================================================================
void Task1sBy100ms_8(void)
{
    if((eRunPerm_AllRun == gRunPermission)
            || (eRunPerm_LongWake == gRunPermission))
    {
        
        /*前端故障诊断*/
        Afe_Diagnose();
        /*主频时钟的初始化/诊断*/
//		Diagnose();
        /*/RTC获取当前时间*/
        RTCOnChip_Diagnose(0);
    }
}

//==============================================================================
//函数名称:	void Task1sBy100ms_9(void)
//输入参数: void
//输出参数: void
//功能描述:	100ms驱动的1s周期任务
//注意事项:
//==============================================================================
void Task1sBy100ms_9(void)
{
    if((eRunPerm_AllRun == gRunPermission)
            || (eRunPerm_LongWake == gRunPermission)
            || (eRunPerm_ExternalWake == gRunPermission))
    {
        if(gSocWakeCalcFinish == 1)
        {
            Fcn_DataStoreNVMTask_1s_7();
        }
    }
}
  
  
//==============================================================================
//函数名称:	void Task1sBy100ms_10(void)
//输入参数: void
//输出参数: void
//功能描述:	100ms驱动的1s周期任务
//注意事项:
//==============================================================================
void Task1sBy100ms_10(void)
{
 
                                        
}

//==============================================================================
//函数名称:	void Task500ms(void)
//输入参数: void
//输出参数: void
//功能描述:	500ms驱动的500ms周期任务
//注意事项:
//==============================================================================
void Task500ms(void)
{
    /*OTA相关处理任务-------------------------------------------*/
    if(	 eRunPerm_AllRun == gRunPermission
            || eRunPerm_OTAStatus == gRunPermission)
    {
        /*OTA计时清除标志*/
        LQ_Elite_OTA_EnterTimeOut(0);

        /*OTA运行权限判断*/
        gRunPermission = 												\
                LQ_Elite_OTAHandle_GetEnterFlag() == TRUE ?eRunPerm_OTAStatus : eRunPerm_AllRun  ;

        /*OTA复位任务*/
        LQ_Elite_OTAHandle_RestAPPOperation();
    }
}


//==============================================================================
//函数名称:	void Task1sBy500ms_1(void)
//输入参数: void
//输出参数: void
//功能描述:	500ms驱动的500ms周期任务
//注意事项:
//==============================================================================
void Task1sBy500ms_1(void)
{
    if((eRunPerm_AllRun == gRunPermission)
            || (eRunPerm_LongWake == gRunPermission)
      )
    {
        /*IIC诊断*/
        BSP_DriverDiagnose();  
    }
}

//==============================================================================
//函数名称:	void Task1sBy500ms_2(void)
//输入参数: void
//输出参数: void
//功能描述:	500ms驱动的500ms周期任务
//注意事项:
//==============================================================================
void Task1sBy500ms_2(void)
{
}

//==============================================================================
//函数名称:	void Task2sBy500ms_1(void)
//输入参数: void
//输出参数: void
//功能描述:	500ms驱动的2s周期任务
//注意事项:
//==============================================================================
void Task2sBy500ms_1(void)
{
    if(eRunPerm_AllRun == gRunPermission)
    {
        /*记录保护故障的次数*/
        RecordHistoryChrgCount();
        RecordHistoryUvCount();
        RecordHistoryScCount();
        RecordHistoryTempMaxCount();
        
        RecordHistoryEnergy();
        RecordHistoryCapacity();
        RecordHistorySelfrate();
        RecordHistoryExtremeChrg();
        RecordHistoryExtremeStore();
        RecordParaResetCount();
    }
}

//==============================================================================
//函数名称:	void Task2sBy500ms_2(void)
//输入参数: void
//输出参数: void
//功能描述:	500ms驱动的2s周期任务
//注意事项:
//==============================================================================
void Task2sBy500ms_2(void)
{
    if(eRunPerm_AllRun == gRunPermission)
    {
        if( OTPCompleted == 0xFFFF || OTPCompleted == 0x0000 ) //上电读取失败
        {
            Afe_ParaCheaksum_Get();                   //重新获取OTPCheck
        }
    }
}

//==============================================================================
//函数名称:	void Task2sBy500ms_3(void)
//输入参数: void
//输出参数: void
//功能描述:	500ms驱动的2s周期任务
//注意事项:
//==============================================================================
void Task2sBy500ms_3(void)
{
}

//==============================================================================
//函数名称:	void Task2sBy500ms_4(void)
//输入参数: void
//输出参数: void
//功能描述:	500ms驱动的2s周期任务
//注意事项:
//==============================================================================
void Task2sBy500ms_4(void)
{

}

//===================================FILED END=================================================
