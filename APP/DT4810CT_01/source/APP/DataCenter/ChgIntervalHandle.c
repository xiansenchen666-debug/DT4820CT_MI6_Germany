//==============================================================================
//			                欣旺达电子股份有限公司
//                               研发中心软件部
//------------------------------------------------------------------------------
//文件名称:	ChgIntervalHandle.c
//文件标识:
//摘要    : 记录充电间隔时间、历史最大充电间隔时间
//------------------------------------------------------------------------------
//当前版本:
//作者    :
//完成日期:
//------------------------------------------------------------------------------
//取代版本:
//原作者  :	谢皓文
//完成日期:
//==============================================================================


//==============================================================================
//包含的头文件
//==============================================================================
#include "ChgIntervalHandle.h"
#include "LoopFlashHandleModule.h"
#include "BSPRTC.h"
#include "SystemInfo.h"
#include "CrcLib.h"

//==============================================================================
//宏定义
//==============================================================================
static uint16_t const CHG_INTERVAL_RECORD_TIME = 10;			//充电持续时间，用于记录充电状态，单位：s
static uint16_t const CHG_CUTOFF_RECORD_TIME = 10;				//充电结束时间，用于记录充电结束状态，单位：s

//==============================================================================
//数据结构声明
//==============================================================================

//==============================================================================
//全局变量声明
//==============================================================================
extern t_ChgIntervalHandle sTChgIntervalData ;			//充电处理数据----------
//==============================================================================
//静态变量声明
//==============================================================================

//说明：无

uint8_t	sChgCalibratFlag = FALSE;							//校准充电间隔时间标志--
//说明：TURE：校准。FALSE：不校准

//==============================================================================
//静态函数声明
//==============================================================================
//static void RecordChgCalibratTime(void);								//校准当前时间
static void RecordChgIntervalTime(void);								//开始充电时，记录最大间隔时间
static void RecordChgCutOffTime(void);									//断开充电时，记录断开时的时间

//==============================================================================
//接口函数声明
//==============================================================================


//=============================================================================
//函数名称: void CheckChgRecord(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 时间间隔处理函数
//注意事项: 放入1s周期函数内
//=============================================================================
void CheckChgRecord(void)
{
    static e_ChgRecordStatus 	step 	   = e_ChgRecordStatus_WaitChg;	//初始状态设置为等待充电停止状态
    static e_ChgRecordStatus 	beforeStep = e_ChgRecordStatus_WaitChg;	//校准时间前的状态

    static uint16_t sCntChgContinueTime = 0;													//记录充电持续时间
    static uint16_t sCntChgCutOffTime 	= 0;													//移除充电器时间
    static uint8_t	sCntChgCalibraTime = 0;														//清空充电间隔时间

    switch(step)
    {
    /*等待充电状态-------------------------------------*/
    case e_ChgRecordStatus_WaitChg:
    {
        //充电
        if(eSysMode_Chrg == gSystemMode)
        {
            sCntChgContinueTime++;
            if(sCntChgContinueTime >= CHG_INTERVAL_RECORD_TIME)
            {
                sCntChgContinueTime = 0;
                RecordChgIntervalTime();								//记录最大充电间隔时间
                step = e_ChgRecordStatus_WaitChgStop;
            }
        }
        else
        {
            sCntChgContinueTime = 0;
        }
        //校准充电时间间隔
        if(TRUE == sChgCalibratFlag)
        {
            sCntChgCalibraTime++;
            if(sCntChgCalibraTime >= 2)
            {
                sChgCalibratFlag = FALSE;
                sCntChgCalibraTime = 0;
                beforeStep = step;
                step = e_ChgRecordStatus_ChgCalibraTime;
            }
        }
        else
        {
            sCntChgCalibraTime = 0;
        }
    }
    break;

    /*等待充电停止状态---------------------------------*/
    case e_ChgRecordStatus_WaitChgStop:
    {
        if(eSysMode_Chrg != gSystemMode)
        {
            sCntChgCutOffTime++;
            if(sCntChgCutOffTime >= CHG_CUTOFF_RECORD_TIME)
            {
                sCntChgCutOffTime = 0;
                RecordChgCutOffTime();									//记录断开充电器的时间
                step = e_ChgRecordStatus_WaitChg;
            }
        }
        else
        {
            sCntChgCutOffTime = 0;
        }

        //校准充电时间间隔
        if(TRUE == sChgCalibratFlag)
        {
            sCntChgCalibraTime++;
            if(sCntChgCalibraTime >= 2)
            {
                sChgCalibratFlag = FALSE;
                sCntChgCalibraTime = 0;
                beforeStep = step;
                step = e_ChgRecordStatus_ChgCalibraTime;
            }
        }
        else
        {
            sCntChgCalibraTime = 0;
        }
    }
    break;

    /*清空充电间隔时间状态-----------------------------*/
    case e_ChgRecordStatus_ChgCalibraTime:
    {
        RecordChgCalibratTime();
        step = beforeStep;
    }
    break;

    /*异常状态-----------------------------------------*/
    default:
    {
        beforeStep = e_ChgRecordStatus_WaitChg;
        step = e_ChgRecordStatus_WaitChg;
    }
    break;
    }

}
//=============================================================================
//函数名称: uint32_t GetCurtChgIntervalTime(void)
//输入参数: void
//输出参数: void
//返回值  : uint32_t，间隔时间，单位：h
//功能描述: 获取当前未充电间隔时间，单位：h
//注意事项:
//=============================================================================
uint32_t GetCurtChgIntervalTime(void)
{
    uint32_t currtHours 		= 0;								//当前时间，h
    uint32_t hisHours 			= 0;								//历史结束充电时间，h
    uint32_t currtYearHours = 0;								//当前年换算时间，h
    uint32_t hisYearHours 	= 0;								//记录的年换算时间，h
    uint16_t currtYear 			= 0;								//当前时间,2000年后，year

    uint16_t i = 0;

    tTimeCurrent = GetRTCTime();
    currtYear 	 = tTimeCurrent.year + 2000;

    /*计算年转换为小时--------------------------------------------*/
    for(i = 2000; i < currtYear; ++i)
    {
        if(((i %4) ==0) && (((i % 100) != 0) || ((i % 400) == 0)))				//平年闰年判断
        {
            currtYearHours += 366 * 24;
        }
        else
        {
            currtYearHours += 365 * 24;
        }
    }

    for(i = 2000; i < sTChgIntervalData.tChgIntervalRecordTime.year; ++i)
    {
        if(((i %4) ==0) && (((i % 100) != 0) || ((i % 400) == 0)))				//平年闰年判断
        {
            hisYearHours += 366 * 24;
        }
        else
        {
            hisYearHours += 365 * 24;
        }
    }

    /*获取当前、上一次充电时间，换算后的小时数--------------------------------------------*/
		currtHours = currtYearHours + getTimeTransHours((uint32_t)(tTimeCurrent.year + 2000), tTimeCurrent.month, tTimeCurrent.day, tTimeCurrent.hour);
		hisHours 	 = hisYearHours + getTimeTransHours(sTChgIntervalData.tChgIntervalRecordTime.year,
																									sTChgIntervalData.tChgIntervalRecordTime.month,
																									sTChgIntervalData.tChgIntervalRecordTime.day,
																									sTChgIntervalData.tChgIntervalRecordTime.hour);

    return currtHours > hisHours ? (currtHours - hisHours) : (0);
}

//=============================================================================
//函数名称: uint32_t GetHisChgIntervalTime(void)
//输入参数: void
//输出参数: void
//返回值  : uint32_t，间隔时间，单位：h
//功能描述: 获取历史未充电间隔时间，单位：h
//注意事项:
//=============================================================================
uint32_t GetHisChgIntervalTime(void)
{
    /*当前时间与历史时间，选择最大的返回*/
    return sTChgIntervalData.chgHistMaxIntervalTime;
}

//=============================================================================
//函数名称: void setsChgCalibratFlag(uint8_t chgCalibratFlag)
//输入参数: uint8_t chgCalibratFlag：允许校准标志
//输出参数: void
//返回值  : void
//功能描述: 设置校准充电间隔时间标志
//注意事项:
//=============================================================================
void setsChgCalibratFlag(uint8_t chgCalibratFlag)
{
    if( chgCalibratFlag != FALSE
            && chgCalibratFlag != TRUE)
    {
        return ;
    }

    sChgCalibratFlag = chgCalibratFlag;
    return ;
}

//=============================================================================
//静态函数定义
//=============================================================================
//=============================================================================
//函数名称: static void RecordChgCalibratTime(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 校准当前时间
//注意事项:
//=============================================================================
void RecordChgCalibratTime(void)
{
    s_LoopFlashData sLoopFlashData = {0};

    u8 i = 0;

    /* 获取数据 */
    for(i = 0; i < 3; i++)
    {
        if(TRUE == LoopFlash_read(&sLoopFlashData))
        {
            break;
        }
    }

    tTimeCurrent = GetRTCTime();
    sLoopFlashData.tChgInHandle.tChgIntervalRecordTime.year  = tTimeCurrent.year + 2000;
    sLoopFlashData.tChgInHandle.tChgIntervalRecordTime.month = tTimeCurrent.month;
    sLoopFlashData.tChgInHandle.tChgIntervalRecordTime.day 	= tTimeCurrent.day;
    sLoopFlashData.tChgInHandle.tChgIntervalRecordTime.hour 	= tTimeCurrent.hour;
    sLoopFlashData.tChgInHandle.chgHistMaxIntervalTime = 0;
    sLoopFlashData.tChgInHandle.crc16 = GetModbusCRC16((u8 *)&sLoopFlashData.tChgInHandle, (sizeof(sLoopFlashData.tChgInHandle) - 2));

    LoopFlash_write(sLoopFlashData);					//写入Flash

    /*更新结构体*/
    sTChgIntervalData = sLoopFlashData.tChgInHandle;
}
//=============================================================================
//函数名称: static void RecordChgIntervalTime(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 开始充电时，记录最大间隔时间
//注意事项:
//=============================================================================
static void RecordChgIntervalTime(void)
{
    uint32_t currentHours 	= 0;					//当前未充电时间
    s_LoopFlashData sLoopFlashData = {0};			//LoopFlash存储结构体
    u8 i = 0;

    currentHours = GetCurtChgIntervalTime();

    /*对比数据，如果当前间隔时间，大于最大间隔时间则存储--------------------------*/

    if(currentHours > sTChgIntervalData.chgHistMaxIntervalTime)
    {
        /* 获取数据 */
        for(i = 0; i < 3; i++)
        {
            if(TRUE == LoopFlash_read(&sLoopFlashData))
            {
                break;
            }
        }

        sLoopFlashData.tChgInHandle.chgHistMaxIntervalTime = currentHours;
        sLoopFlashData.tChgInHandle.crc16 = GetModbusCRC16((u8 *)&sLoopFlashData.tChgInHandle, (sizeof(sLoopFlashData.tChgInHandle) - 2));
        LoopFlash_write(sLoopFlashData);
        /*更新结构体*/
        sTChgIntervalData = sLoopFlashData.tChgInHandle;
    }

    return ;
}

//=============================================================================
//函数名称: static void RecordChgCutOffTime(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 断开充电时，记录断开时的时间
//注意事项:
//=============================================================================
static void RecordChgCutOffTime(void)
{
    s_LoopFlashData sLoopFlashData = {0};			//LoopFlash存储结构体
//    s_LoopFlashHandle sLoopFlashData = {0};			//LoopFlash存储结构体
    u8 i = 0;

    /* 获取数据 */
    for(i = 0; i < 3; i++)
    {
        if(TRUE == LoopFlash_read(&sLoopFlashData))
        {
            break;
        }
    }

    tTimeCurrent = GetRTCTime();

    /*填入当前时间到Flash*/
    sLoopFlashData.tChgInHandle.tChgIntervalRecordTime.year 	= tTimeCurrent.year + 2000;
    sLoopFlashData.tChgInHandle.tChgIntervalRecordTime.month 	= tTimeCurrent.month;
    sLoopFlashData.tChgInHandle.tChgIntervalRecordTime.day 		= tTimeCurrent.day;
    sLoopFlashData.tChgInHandle.tChgIntervalRecordTime.hour 	= tTimeCurrent.hour;
    sLoopFlashData.tChgInHandle.crc16 = GetModbusCRC16((u8 *)&sLoopFlashData.tChgInHandle, (sizeof(sLoopFlashData.tChgInHandle) - 2));

    LoopFlash_write(sLoopFlashData);

    /*更新结构体*/
    sTChgIntervalData = sLoopFlashData.tChgInHandle;
}
