//==============================================================================
//				           欣旺达电子股份有限公司
//                               研发中心三部
//------------------------------------------------------------------------------
//文件名称: BikeBms_UartTrigfun.c
//文件标识:
//摘要    : BikeBms串口通信协议触发函数
//------------------------------------------------------------------------------
//当前版本:	V1.0
//作者    : 谢仲羿 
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
#include "CommonUart.h"
#include "BSPRTC.h"
#include "BikeBms_UartData.h"
#include "BikeBms_UartDic.h"
#include "BikeBms_UartTrigfun.h"
#include "BSPExternFlash.h"
#include "Calibrate.h"
#include "SOE2.h"
#include "SSM.h"
#include "MosControl.h"
#include "Data.h"
#include "CrcLib.h"
#include "ChgIntervalHandle.h"
//#include "flash_service.h"
#include "Calibrate.h"
#include "BSPADC.h"
#include "EigenValue_Get.h"
#include "UartLoadApp.h"
#include "Record.h"
//==============================================================================
//全局变量定义
//==============================================================================
//==============================================================================
//定义寄存器信息
//==============================================================================

//=============================================================================
//关联寄存器地址
//=============================================================================

//==============================================================================
//静态函数定义
//==============================================================================

//==============================================================================
//接口函数定义
//==============================================================================
//=============================================================================
//函数名称: void BikeBms_WritePackBSOC(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 写电池包SOC标定参数：PackBSOC
//注意事项: 
//=============================================================================
void BikeBms_WritePackBSOC(void)
{
		SETBIT(gSocCaliCmd, eSOC_CALIB_PackBSOC);
}

//=============================================================================
//函数名称: void BikeBms_WriteHisSumCycNum(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 写电池包SOC标定参数：HisSumCycNum
//注意事项: 
//=============================================================================
void BikeBms_WriteHisSumCycNum(void)
{
		SETBIT(gSocCaliCmd, eSOC_CALIB_HisSumCycNum);
}

//=============================================================================
//函数名称: void BikeBms_WritePackHisChgCap(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 写电池包SOC标定参数：PackHisChgCap
//注意事项: 
//=============================================================================
void BikeBms_WritePackHisChgCap(void)
{
		SETBIT(gSocCaliCmd, eSOC_CALIB_PackHisChgCap);
}

//=============================================================================
//函数名称: void BikeBms_WritePackHisDisChgCap(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 写电池包SOC标定参数：PackHisDisChgCap
//注意事项: 
//=============================================================================
void BikeBms_WritePackHisDisChgCap(void)
{
		SETBIT(gSocCaliCmd, eSOC_CALIB_PackHisDisChgCap);
}

//=============================================================================
//函数名称: void BikeBms_WriteSOH_FCC(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 写电池包SOC标定参数：SOH_FCC
//注意事项: 
//=============================================================================
void BikeBms_WriteSOH_FCC(void)
{
		SETBIT(gSocCaliCmd, eSOC_CALIB_SOH_FCC);
}

//=============================================================================
//函数名称: void BikeBms_WriteSOH_FCC_Coefficient(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 写电池包SOC标定参数：SOH_FCC_Coefficient
//注意事项: 
//=============================================================================
void BikeBms_WriteSOH_FCC_Coefficient(void)
{
		SETBIT(gSocCaliCmd, eSOC_CALIB_SOH_FCC_Coefficient);
}

//=============================================================================
//函数名称: void BikeBms_WritePackTSOCDisp(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 写电池包SOC标定参数：PackTSOCDisp
//注意事项: 
//=============================================================================
void BikeBms_WritePackTSOCDisp(void)
{
		SETBIT(gSocCaliCmd, eSOC_CALIB_PackTSOCDisp);
}

//=============================================================================
//函数名称: void BikeBms_WritePackHisChgEng(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 写电池包SOC标定参数：PackHisChgEng
//注意事项: 
//=============================================================================
void BikeBms_WritePackHisChgEng(void)
{
		SETBIT(gSocCaliCmd, eSOC_CALIB_PackHisChgEng);
}

//=============================================================================
//函数名称: void BikeBms_WritePackHisDisChgEng(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 写电池包SOC标定参数：PackHisDisChgEng
//注意事项: 
//=============================================================================
void BikeBms_WritePackHisDisChgEng(void)
{
		SETBIT(gSocCaliCmd, eSOC_CALIB_PackHisDisChgEng);
}

//=============================================================================
//函数名称: void BikeBms_WritePackParaHook(void) 
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 写电池包配置参数
//注意事项: 
//=============================================================================
void BikeBms_WritePackParaHook(void) 
{
		SETBIT(gConfigParaTask, eConfigPack);
}

//=============================================================================
//函数名称: void BikeBms_WriteVoltParaHook(void) 
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 写电压保护配置参数
//注意事项: 
//=============================================================================
void BikeBms_WriteVoltParaHook(void) 
{
		SETBIT(gConfigParaTask, eConfigVolt);
}

//=============================================================================
//函数名称: void BikeBms_WriteCurParaHook(void) 
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 写电流保护配置参数
//注意事项: 
//=============================================================================
void BikeBms_WriteCurParaHook(void) 
{
		SETBIT(gConfigParaTask, eConfigCur);
}

//=============================================================================
//函数名称: void BikeBms_WriteTempParaHook(void) 
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 写温度保护配置参数
//注意事项: 
//=============================================================================
void BikeBms_WriteTempParaHook(void) 
{
		SETBIT(gConfigParaTask, eConfigTemp);
}

//=============================================================================
//函数名称: void BikeBms_WriteSOCParaHook(void) 
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 写SOC配置参数
//注意事项: 
//=============================================================================
void BikeBms_WriteSOCParaHook(void) 
{
		SETBIT(gConfigParaTask, eConfigSOC);
}

//=============================================================================
//函数名称: void BikeBms_WriteManuParaHook(void) 
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 写生产配置参数
//注意事项: 
//=============================================================================
void BikeBms_WriteManuParaHook(void) 
{
		SETBIT(gConfigParaTask, eConfigManu);
}

//=============================================================================
//函数名称: void BikeBms_CalibrateZeroCurHook(void) 
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 校准电流零飘
//注意事项: 
//=============================================================================
void BikeBms_CalibrateZeroCurHook(void) 
{
		SETBIT(gCommCmd, eZEROCUR_CALIB);
}

//=============================================================================
//函数名称: void BikeBms_CalibrateSmallCurHook(void) 
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 校准小电流
//注意事项: 
//=============================================================================
void BikeBms_CalibrateSmallCurHook(void) 
{
		SETBIT(gCommCmd, eSMALLCUR_CALIB);
}

//=============================================================================
//函数名称: void BikeBms_CalibrateLargeCurHook(void) 
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 校准大电流
//注意事项: 
//=============================================================================
void BikeBms_CalibrateLargeCurHook(void) 
{

}

//=============================================================================
//函数名称: void BikeBms_ReadRTCHook(void) 
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 读RTC时钟
//注意事项: 
//=============================================================================
void BikeBms_ReadRTCHook(void) 
{
		tTimeCurrent = GetRTCTime();
}

//=============================================================================
//函数名称: void BikeBms_CalibrateRTCHook(void) 
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 校准RTC
//注意事项: 
//=============================================================================
void BikeBms_CalibrateRTCHook(void) 
{
		t_Time tTimeRef;
		tTimeRef = tTimeCurrent;
		SetRTCTime(tTimeRef);
		/*设置LoopFlash校准------------------------------------------*/
		setsChgCalibratFlag(TRUE);
        RecordRtcTime();
}

//=============================================================================
//函数名称: void BikeBms_CalibrateVoltHook(void) 
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 校准电压
//注意事项: 
//=============================================================================
void BikeBms_CalibrateVoltHook(void) 
{

}

//=============================================================================
void BikeBms_CalibrateTempHook(void) 
{
    u16 tcellAdvalue = 0;
    if((gTempMax - gTempMin)<= 3)
    { 
        tcellAdvalue = ADC_DMA_GetSampleData( PRES_VOLTAGE_ADC_CHANNEL );
      
        gTempoffset = gTemp[0] - TempSearchTab(tcellAdvalue*3300/4096);
     
        CalibrateTemperature();
    }
    else
    {
        gTempoffset = 0;
    }
}
//函数名称: void BikeBms_WriteSerialNumber(void) 
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 写条形码
//注意事项: 
//=============================================================================
void BikeBms_WriteSerialNumberHook(void) 
{
		SETBIT(gConfigParaTask, eConfigManu);	
}

//=============================================================================
//函数名称: void UserHisChgCount_ConfigHook(void) 
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 初始化用户的历史信息
//注意事项: 
//=============================================================================
void UserHisChgCount_ConfigHook(void) 
{
		SETBIT32(gCommCmd, eUSR_CHRG_COUNT);
}

//=============================================================================
//函数名称: void UserHisUVCount_ConfigHook(void) 
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 初始化用户的历史信息
//注意事项: 
//=============================================================================
void UserHisUVCount_ConfigHook(void) 
{
		SETBIT32(gCommCmd, eUSR_UV_COUNT);
}

//=============================================================================
//函数名称: void UserHisSCCount_ConfigHook(void) 
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 初始化用户的历史信息
//注意事项: 
//=============================================================================
void UserHisSCCount_ConfigHook(void) 
{
    SETBIT32(gCommCmd, eUSR_SC_COUNT);
}

//=============================================================================
//函数名称: void UserHisTempMax_ConfigHook(void) 
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 初始化用户的历史信息
//注意事项: 
//=============================================================================
void UserHisTempMax_ConfigHook(void) 
{
//	SETBIT16(gUserHisInfoConfig, eUSR_HISTORY_TEMPMAX_CONFIG);
}

//=============================================================================
//函数名称: void BikeBms_ClrRecordHook(void) 
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 清除履历记录
//注意事项: 
//=============================================================================
void BikeBms_ClrRecordHook(void) 
{
    u8 Result= 0;
    tEvtHead.StartAddr = EVENT_START_ADDR;
    tEvtHead.EndAddr   = EVENT_START_ADDR;
    tEvtHead.EvtNum    = 0;
  
    Result = GD25Q_SPIFLASH_WriteBuffer((u8*)(&tEvtHead),HEAD_START_ADDR, EVENT_HEAD_LEN);
    if(FALSE == Result)
    {
        Delay(1000);  //稍作延时
        Result = GD25Q_SPIFLASH_WriteBuffer((u8*)(&tEvtHead),HEAD_START_ADDR, EVENT_HEAD_LEN);
    }
}

//=============================================================================
//函数名称: void BikeBms_ReadFirstRecordHook(void) 
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 读第一条履历
//注意事项: 
//=============================================================================
void BikeBms_ReadFirstRecordHook(void) 
{
		ReadSOEInfo(FIRST_SOE_INFO);
}

//=============================================================================
//函数名称: void BikeBms_ReadOtherRecordHook(void) 
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 读其余履历
//注意事项: 
//=============================================================================
void BikeBms_ReadOtherRecordHook(void) 
{
		ReadSOEInfo(OTHER_SOE_INFO);
}

//=============================================================================
//函数名称: void BikeBms_ReadTestData(void) 
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 读测试数据
//注意事项: 
//=============================================================================
void BikeBms_ReadTestData(void) 
{
	
}

//=============================================================================
//函数名称: void (void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 
//注意事项: 
//=============================================================================
void BikeBms_WriteResetHook(void)
{
    if(1 == sResetCmd)
    {
        sResetCmd = 0;
        ResetPro();
    }
    
}

//=============================================================================
//函数名称: void BikeBms_ReadBootCRC32(void) 
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: BOOT中FLASH的CRC32校验
//注意事项: 
//=============================================================================
void BikeBms_ReadBootCRC32(void) 
{
		gBootTestCRC32 = CRC32_softCalc((uint8_t *)FLASH_BOOT_ADDR_START, FLASH_BOOT_SIZE, 0x00);
}

//==============================================================================
//静态函数定义
//==============================================================================

