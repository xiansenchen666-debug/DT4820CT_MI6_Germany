//=============================================================================
//				           浙江欣动能源科技有限公司
//                          产品研发部-软件部		     
//-----------------------------------------------------------------------------
/********************************************************************************
* @file    Leqi_UartTrigFun.c
* @author  Benjamin Chen
* @brief   
******************************************************************************
* @attention
*
*
*******************************************************************************/
#include "Leqi_UartDic.h"
#include "CrcLib.h"
#include "Leqi_UartData.h"
#include "Data.h"
#include "ChgIntervalHandle.h"
#include "LoopFlashHandleModule.h"
#include "UserInfo.h"
/********************************************************************************************************************
 * @name       EU_Value_Rest_Handle
 * @param      None
 * @brief      欧盟新法规参数重置命令
 *******************************************************************************************************************/ 
void EU_Value_Rest_Handle(void)
{  
    /* 写入flash*/
//    if(NVMModule_Update())
//    {
        tUserCMD_25_BMS_ValueRest.ReturnValue = 1; 
//    }
//    else
//    {
//        tUserCMD_25_BMS_ValueRest.ReturnValue = 0;
//    }

    /*坦途参数清除*/
    tSocPackGlobalPara.U32_gHisSumCycNum = 0;
    //SETBIT16(gSocCaliCmd, eSOC_CALIB_HisSumCycNum);
    
    tSocPackGlobalPara.U16_gSOH_FCC = 1000;
    //SETBIT16(gSocCaliCmd, eSOC_CALIB_SOH_FCC);
    gDreamSocCaliCmd = 1;
    
    RecordChgCalibratTime();
    
    PrtCellInvalid = 0;
    WriteErrorInfoToFlash();
    
    gHistoryUVCount = 0;
    SETBIT32(gCommCmd, eUSR_UV_COUNT);
    gHisDisEnergy = 0;
    SETBIT32(gCommCmd, eUSR_HISTORY_ENERGY);
    gHisDisCapacity = 0;
    SETBIT32(gCommCmd, eUSR_HISTORY_CAPACITY);
    gSelfDiscRate = 120;
    SETBIT32(gCommCmd, eUSR_HISTORY_SELFRATE);
    gExtremeChrgTime = 0;
    SETBIT32(gCommCmd, eUSR_HISTORY_EXTREME_CHRG);
    gExtremeStore_SecSum = 0;
    SETBIT32(gCommCmd, eUSR_HISTORY_EXTREME_STORE);
    if(gResetParaCount < 60000)
    {
        gResetParaCount++;
    }
    SETBIT32(gCommCmd,eUSR_RESET_PARA_COUNT);
}
