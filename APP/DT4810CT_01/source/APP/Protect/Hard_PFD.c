//=============================================================================
//				           浙江欣动能源科技有限公司
//                          产品研发部-软件部
//-----------------------------------------------------------------------------
/**
  ******************************************************************************
  * @file    Hard_PFD.c
  * @author  Chris Tian
  * @brief
  ******************************************************************************
  * @attention   硬件保护、故障诊断模块
	*
  *
  ******************************************************************************
**/

#include "Hard_PFD.h"
#include "Protect.h"
#include "Portcheck.h"
#include "AFEManage.h"
#include "BSPDriver.h"
#include "EigenValue_Get.h"
#include "Data.h"
//前端硬件保护状态 标志定义  AFE Hard Protect
AFE_Prt_Flag	 AfeHPrt_Sta;



//===================================================================
//函数名称: void AFE_Cell_CUV(void))
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述:
//注意事项:  前端严重欠压保护状态  100ms
//===================================================================
void AFE_Cell_CUV(void)
{
    static u8 sCntUVPrtRls = 0;
    //硬件欠压保护释放
    if(1 == PrtCellHardUnderV)
    {
//				if((eCHRG == gWorkState) && (gACurValue >= CUR_SWITCH))
//				{
//						PrtCellHardUnderV = 0;
//						sCntUVPrtRls = 0;
//				}
//				else if(gVoltMin >= gVoltCellHardUVPrtRls)
        if(gVoltMin >= gVoltCellHardUVPrtRls)
        {
            sCntUVPrtRls++;
            if(sCntUVPrtRls >= gDelayCellHardUVPrtRls)
            {

                PrtCellHardUnderV = 0;
                sCntUVPrtRls = 0;
            }
        }
        else
        {
            sCntUVPrtRls = 0;
        }
    }

}
//===================================================================
//函数名称: void AFE_Cell_CUV(void))
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述:
//注意事项: 前端严重过压保护  100ms
//===================================================================
void AFE_Cell_COV(void)
{
    static u8 sCntOVPrtRls = 0;
    //硬件过压保护释放
    if(PrtHardOverV == 1)
    {
        if(DirectCmdReg.BatteryStatus.FUSE == 0)
        {
            sCntOVPrtRls++;
            if(sCntOVPrtRls >= gDelayHardOVPrtRls)//同阈值
            {
                PrtHardOverV = 0;
                sCntOVPrtRls = 0;
            }
        }
        else
        {
            sCntOVPrtRls = 0;
        }
    }
    //bq前端配置COV过压保护
    if(PrtOverV2 == 1)
    {
        if(DirectCmdReg.SafetyStatusA.COV == 0)
        {
            PrtOverV2 = 0;
        }
        else
        {
        
        }
    }
}

//===================================================================
//函数名称: void Hard_Afe_Protect_Get(void))
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述:
//注意事项:  前端保护状态获取  100ms
//===================================================================
void  Hard_Afe_Protect_Get(void)
{
    static  u8  PrtHardOverVTime = 0;
    static  u16 PrtHardOCDLTime = 0;
    static  u16 PrtHardSCDLTime = 0;
    
    /*前端硬件欠压保护*/
    if(DirectCmdReg.SafetyStatusA.CUV && (PrtCellHardUnderV == 0))
    {
        if((0 == GETBIT32(gCommCmd, eUSR_UV_COUNT))&&(0 == PrtCellHardUnderV))
        {
            SETBIT32(gCommCmd, eUSR_UV_COUNT);
            gHistoryUVCount++;
        }
        PrtCellHardUnderV = 1;
        AfeCommand_onlySubcommandsTable(DSG_PDSG_OFF);
    }
    else
    {


    }
    /*软件过压二级保护*/
    if(DirectCmdReg.SafetyStatusA.COV)
    {
        PrtOverV2 = 1; 
        AfeCommand_onlySubcommandsTable(CHG_PCHG_OFF);
    }
    else
    {
    }  
    /*前端硬件过压保护*/
    if(DirectCmdReg.BatteryStatus.FUSE && (0 == PrtHardOverV))
    {
      PrtHardOverVTime ++ ;
      if(PrtHardOverVTime > 20)         //2S
      {
        PrtHardOverV=1;
        PrtHardOverVTime = 0;
        AfeCommand_onlySubcommandsTable(CHG_PCHG_OFF);
      }    
    }
    else
    {
      PrtHardOverVTime = 0;
    }

    /*前端硬件充电过流保护*/
    if(DirectCmdReg.SafetyStatusA.OCC)
    {
        HAfePrtOCC=1;
    }
    else
    {

    }
    /*前端硬件二级放电过流保护*/
    if(DirectCmdReg.SafetyStatusA.OCD2 && (0 == PrtHardDiscOverCur))
    {
        PrtHardDiscOverCur=1;
        AfeCommand_onlySubcommandsTable(DSG_PDSG_OFF);
    }
    else
    {
        //HAfePrtOCD1=0;
        //按键解除
    }

    /*前端硬件一级放电过流保护*/
    if(DirectCmdReg.SafetyStatusC.OCD3)
    {
        HAfePrtOCD3=1;

    }
    else
    {
        HAfePrtOCD3=0;

    }

    /*前端硬件短路保护*/
    if(DirectCmdReg.SafetyStatusA.SCD && PrtShortCircuit == 0)
    {
      	SETBIT32(gCommCmd, eUSR_SC_COUNT);
        PrtShortCircuit=1;
        AfeCommand_onlySubcommandsTable(DSG_PDSG_OFF);
    }
    else
    {
        //HAfePrtSCD=0;
        //按键解除
    }
    
        /*前端硬件放电过流锁死*/
//    if(DirectCmdReg.SafetyStatusC.OCDL && PrtHardOCDL == 0)
//    {
//        PrtHardOCDL = 1;
//        AfeCommand_onlySubcommandsTable(DSG_PDSG_OFF);
//    }

//    if(((eCut == gLoadSignal||eCHRG == gWorkState)) && PrtHardOCDL)
//    {
//        AfeCommand_onlySubcommandsTable(OCDL_RECOVER);
//        PrtHardOCDL = 0;
//    }
    
    /*前端硬件短路锁死*/
//    if(DirectCmdReg.SafetyStatusC.SCDL && PrtHardSCDL == 0)
//    {
//        PrtHardSCDL = 1;
//        AfeCommand_onlySubcommandsTable(DSG_PDSG_OFF);
//    }

//    if((eCut == gLoadSignal)&&(PrtHardSCDL))
 //   if(((eCut == gLoadSignal||eCHRG == gWorkState)) && PrtHardSCDL)
 //   {
//        AfeCommand_onlySubcommandsTable(SCDL_RECOVER);
//        PrtHardSCDL = 0;
//    }
     /*前端硬件放电过流保护锁*/
    if(1 == DirectCmdReg.SafetyStatusC.OCDL && PrtHardOCDL == 0)
    {
        PrtHardOCDL = 1;
    }
    else if(0 == DirectCmdReg.SafetyStatusC.OCDL)
    {
        PrtHardOCDL = 0;
    }
     /*前端硬件短路保护锁*/
    if(1 == DirectCmdReg.SafetyStatusC.SCDL && PrtHardSCDL == 0)
    {
        PrtHardSCDL = 1;
    }
    else if(0 == DirectCmdReg.SafetyStatusC.SCDL)
    {
        PrtHardSCDL = 0;
    }
    /*DET不在位后 清除掉过流锁死*/
    if(1 == PrtHardOCDL && eCut == CHECK_DET)
    {
        PrtHardOCDLTime++;
        if(PrtHardOCDLTime >= 100 )
        {
            PrtHardOCDLTime = 0;
            AfeCommand_onlySubcommandsTable(OCDL_RECOVER);
            PrtHardOCDL = 0;
        }
    }
    else
    {
        PrtHardOCDLTime = 0; 
    }
    if(1 == PrtHardSCDL && eCut == CHECK_DET)
    {
        PrtHardSCDLTime++;
        if(PrtHardSCDLTime >= 100 )
        {
            PrtHardSCDLTime = 0;
            AfeCommand_onlySubcommandsTable(SCDL_RECOVER);
            PrtHardSCDL = 0;
        }
    }
    else
    {
        PrtHardSCDLTime = 0; 
    }  

    /*前端硬件低温禁充保护*/
    if(DirectCmdReg.SafetyStatusB.UTC && PrtChrgLowT==0 && gChrgSignal == eConnect)
    {
        PrtChrgLowT = 1;
        HAfePrtUTC=1;
    }
    else if(DirectCmdReg.SafetyStatusB.UTC == 0)
    {
        HAfePrtUTC=0;
    }

    /*前端硬件低温禁放保护*/
    if(DirectCmdReg.SafetyStatusB.UTD && PrtDiscLowT ==0)
    {
        PrtDiscLowT = 1;
        HAfePrtUTD=1;
    }
    else if(DirectCmdReg.SafetyStatusB.UTD == 0)
    {
        HAfePrtUTD=0;
    }

    /*前端硬件高温禁充保护*/
    if(DirectCmdReg.SafetyStatusB.OTC && PrtChrgHighT==0 && gChrgSignal == eConnect)
    {
        PrtChrgHighT =1;
        HAfePrtOTC=1;
    }
    else if(DirectCmdReg.SafetyStatusB.OTC ==0)
    {
        HAfePrtOTC=0;
    }

    /*前端硬件高温禁放保护*/
    if(DirectCmdReg.SafetyStatusB.OTD && PrtDiscHighT == 0)
    {
        PrtDiscHighT = 1;
        HAfePrtOTD=1;
    }
    else if(DirectCmdReg.SafetyStatusB.OTD == 0)
    {
        HAfePrtOTD=0;
    }

    /*前端MOS高温禁放保护*/
    if(DirectCmdReg.SafetyStatusB.OTF)
    {
        HAfePrtOTMOS=1;
    }
    else
    {
        HAfePrtOTMOS=0;
    }
}



//===================================================================
//函数名称: void  Hard_Others_Protect_Get(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述:
//注意事项: 其他硬件保护状态获取  100ms
//===================================================================
void Hard_Others_Protect_Get(void)
{
//    SWarnIICErr = ErrCommBq|ErrInitAfe;
}


