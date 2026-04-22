//==============================================================================
//				           欣旺达电子股份有限公司
//                               研发中心一部
//------------------------------------------------------------------------------
//文件名称:
//文件标识:
//摘要    :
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
#include "CommonHead.h"
#include "Data.h"
#include "SOC_Interface.h"
#include "Calibrate.h"
#include "LoopFlashHandleModule.h"
#include "CrcLib.h"

//==============================================================================
//全局变量定义
//==============================================================================
//电流校准真实值
u16 gAccSmallRef = 0;       //w小电流校准真实值
u16 gAccLargeRef = 0;       //w大电流校准真实值

//电压校准真实值
u16 gTotalVoltRef = 0;      // w总电压校准真实值，实际用的是平均电压

s8 gTempoffset = 0;
//校准状态
u8  gCalibState = 0;		//r/w校正电流状态
u8  gClrCalibState = 0;

//电流修正系数
s16 gACurOffset = 0;		//积分电流零漂
u32 gACurGainSmall = 0;		//积分小电流增益修正系数
u32 gACurGainLarge = 0;		//积分大电流增益修正系数
u16 gSmallAccThreshold = 0;	//积分小电流阈值

u32 gICurGainSmall = 0;		//实时小电流增益修正系数
u32 gICurGainLarge = 0;		//实时大电流增益修正系数
u16 gSmallIccThreshold = 0;		//实时小电流阈值

//电压校准系数
u32 gVoltGain = 0;

t_SocPackGlobalInfoTypeDef tSocPackGlobalPara;

//恢复出厂设置标志
u8 gFactoryResetFlag = FALSE;			//FALSE：不做出厂设置。TRUE：执行出厂设置任务

//用于校验的CRC32标志
u32 gBootTestCRC32 = 0;

//用于校验BOOT+APP的CRC16值
u16 gAllTestCRC16 = 0;

//==============================================================================
//静态函数定义
//==============================================================================
static u8 RecordCalibrateToFlash(e_CommCmd eCommCmd);							//分类记录需存储的数据到Flash中
static u8 RecordCalibrateEULToFlash(e_CommCmd eCommCmd);
//==============================================================================
//接口函数定义
//==============================================================================
//==============================================================================
//函数名称: void CalibrateInit(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 校正数据初始化
//注意事项:
//==============================================================================
void CalibrateInit(void)
{
    u8 result = FALSE;
    u16 calCrc = 0;
    s_LoopFlashData sLoopFlashData;
    t_EULawsInfoTypeDef sLoopFlashEUL;
    u8 i = 0;

    /* 获取数据 */
    for(i = 0; i < 3; i++)
    {
        result = LoopFlash_read(&sLoopFlashData);
        if(TRUE == result)
        {
            break;
        }
    }
    calCrc = GetModbusCRC16((u8 *)&sLoopFlashData.tCalibrateInfoTypeDef, sizeof(sLoopFlashData.tCalibrateInfoTypeDef) - 2);
    if(	 FALSE == result
            || calCrc != sLoopFlashData.tCalibrateInfoTypeDef.crc16)
    {
        /*发生异常，初始数据*/
        sLoopFlashData.tCalibrateInfoTypeDef.historyChgCount = 0;
        sLoopFlashData.tCalibrateInfoTypeDef.historySCCount = 0;
        sLoopFlashData.tCalibrateInfoTypeDef.historyUVCount = 0;
        sLoopFlashData.tCalibrateInfoTypeDef.historyTempMax = 25;
//        sLoopFlashData.tCalibrateInfoTypeDef.hisDisEnergy = 0;
//        sLoopFlashData.tCalibrateInfoTypeDef.hisDisCapacity = 0;
//        sLoopFlashData.tCalibrateInfoTypeDef.selfDiscRate = 120;//默认值120%%，万分之120
//        sLoopFlashData.tCalibrateInfoTypeDef.extremeChrgTime = 0;
//        sLoopFlashData.tCalibrateInfoTypeDef.extremeStore_SecSum = 0;
//        sLoopFlashData.tCalibrateInfoTypeDef.userResetParaCount = 0;
        
        sLoopFlashData.tCalibrateInfoTypeDef.crc16 = GetModbusCRC16((u8 *)&sLoopFlashData.tCalibrateInfoTypeDef, sizeof(sLoopFlashData.tCalibrateInfoTypeDef) - 2);
        LoopFlash_write(sLoopFlashData);
    }
    else
    {
        /*读取正常*/
        gHistoryChgCount = sLoopFlashData.tCalibrateInfoTypeDef.historyChgCount;
        gHistoryUVCount = sLoopFlashData.tCalibrateInfoTypeDef.historyUVCount;
        gHistorySCCount = sLoopFlashData.tCalibrateInfoTypeDef.historySCCount;
        gHistoryTempMax = sLoopFlashData.tCalibrateInfoTypeDef.historyTempMax;
//        gHisDisEnergy = sLoopFlashData.tCalibrateInfoTypeDef.hisDisEnergy;
//        gHisDisCapacity = sLoopFlashData.tCalibrateInfoTypeDef.hisDisCapacity;
//        gSelfDiscRate = sLoopFlashData.tCalibrateInfoTypeDef.selfDiscRate;
//        gExtremeChrgTime = sLoopFlashData.tCalibrateInfoTypeDef.extremeChrgTime;
//        gExtremeStore_SecSum = sLoopFlashData.tCalibrateInfoTypeDef.extremeStore_SecSum;
//        gResetParaCount = sLoopFlashData.tCalibrateInfoTypeDef.userResetParaCount;
    }
    
    for(i = 0; i < 3; i++)
    {
        result = LoopFlash_readEUL(&sLoopFlashEUL);
        if(TRUE == result)
        {
            break;
        }
    }
    calCrc = GetModbusCRC16((u8 *)&sLoopFlashEUL, sizeof(sLoopFlashEUL) - 2);
    if(	 FALSE == result
            || calCrc != sLoopFlashEUL.crc16)
    {
        /*发生异常，初始数据*/

        sLoopFlashEUL.hisDisEnergy = 0;
        sLoopFlashEUL.hisDisCapacity = 0;
        sLoopFlashEUL.selfDiscRate = 120;//默认值120%%，万分之120
        sLoopFlashEUL.extremeChrgTime = 0;
        sLoopFlashEUL.extremeStore_SecSum = 0;
        sLoopFlashEUL.userResetParaCount = 0;
        
        sLoopFlashEUL.crc16 = GetModbusCRC16((u8 *)&sLoopFlashEUL, sizeof(sLoopFlashEUL) - 2);
        LoopFlash_writeEUL(sLoopFlashEUL);
    }
    else
    {
        /*读取正常*/
        gHisDisEnergy = sLoopFlashEUL.hisDisEnergy;
        gHisDisCapacity = sLoopFlashEUL.hisDisCapacity;
        gSelfDiscRate = sLoopFlashEUL.selfDiscRate;
        gExtremeChrgTime = sLoopFlashEUL.extremeChrgTime;
        gExtremeStore_SecSum = sLoopFlashEUL.extremeStore_SecSum;
        gResetParaCount = sLoopFlashEUL.userResetParaCount;
    }
    
}

//==============================================================================
//函数名称: void RecordHistoryChrgCount(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 记录历史充电次数
//注意事项:
//==============================================================================
void RecordHistoryChrgCount(void)
{
    if(GETBIT32(gCommCmd, eUSR_CHRG_COUNT))
    {
        if(TRUE == RecordCalibrateToFlash(eUSR_CHRG_COUNT))
        {
            CLRBIT32(gCommCmd, eUSR_CHRG_COUNT);
        }
    }
}

//==============================================================================
//函数名称: void RecordHistoryUvCount(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 记录历史过放次数
//注意事项:
//==============================================================================
void RecordHistoryUvCount(void)
{
    if(GETBIT32(gCommCmd, eUSR_UV_COUNT))
    {
        if(TRUE == RecordCalibrateToFlash(eUSR_UV_COUNT))
        {
            CLRBIT32(gCommCmd, eUSR_UV_COUNT);
        }
    }
}

//==============================================================================
//函数名称: void RecordHistoryScCount(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 记录历史短路次数
//注意事项:
//==============================================================================
void RecordHistoryScCount(void)
{
    if(GETBIT32(gCommCmd, eUSR_SC_COUNT))
    {
        if(TRUE == RecordCalibrateToFlash(eUSR_SC_COUNT))
        {
            CLRBIT32(gCommCmd, eUSR_SC_COUNT);
        }
    }
}

//==============================================================================
//函数名称: void RecordHistoryTempMaxCount(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 记录历史最高温度
//注意事项:
//==============================================================================
void RecordHistoryTempMaxCount(void)
{
    if(GETBIT32(gCommCmd, eUSR_HISTORY_TEMPMAX))
    {
        if(TRUE == RecordCalibrateToFlash(eUSR_HISTORY_TEMPMAX))
        {
            CLRBIT32(gCommCmd, eUSR_HISTORY_TEMPMAX);
        }
    }
}
//==============================================================================
//函数名称: void RecordHistoryEnergy(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 
//注意事项:
//==============================================================================
void RecordHistoryEnergy(void)
{
    if(GETBIT32(gCommCmd, eUSR_HISTORY_ENERGY))
    {
        if(TRUE == RecordCalibrateEULToFlash(eUSR_HISTORY_ENERGY))
        {
            CLRBIT32(gCommCmd, eUSR_HISTORY_ENERGY);
        }
    }
}

//==============================================================================
//函数名称: void RecordHistoryCapacity(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 
//注意事项:
//==============================================================================
void RecordHistoryCapacity(void)
{
    if(GETBIT32(gCommCmd, eUSR_HISTORY_CAPACITY))
    {
        if(TRUE == RecordCalibrateEULToFlash(eUSR_HISTORY_CAPACITY))
        {
            CLRBIT32(gCommCmd, eUSR_HISTORY_CAPACITY);
        }
    }
}
//==============================================================================
//函数名称: void RecordHistorySelfrate(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 
//注意事项:
//==============================================================================
void RecordHistorySelfrate(void)
{
    if(GETBIT32(gCommCmd, eUSR_HISTORY_SELFRATE))
    {
        if(TRUE == RecordCalibrateEULToFlash(eUSR_HISTORY_SELFRATE))
        {
            CLRBIT32(gCommCmd, eUSR_HISTORY_SELFRATE);
        }
    }
}
//==============================================================================
//函数名称: void RecordHistoryExtremeChrg(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 
//注意事项:
//==============================================================================
void RecordHistoryExtremeChrg(void)
{
    if(GETBIT32(gCommCmd, eUSR_HISTORY_EXTREME_CHRG))
    {
        if(TRUE == RecordCalibrateEULToFlash(eUSR_HISTORY_EXTREME_CHRG))
        {
            CLRBIT32(gCommCmd, eUSR_HISTORY_EXTREME_CHRG);
        }
    }
}
//==============================================================================
//函数名称: void RecordHistoryExtremeStore(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 
//注意事项:
//==============================================================================
void RecordHistoryExtremeStore(void)
{
    if(GETBIT32(gCommCmd, eUSR_HISTORY_EXTREME_STORE))
    {
        if(TRUE == RecordCalibrateEULToFlash(eUSR_HISTORY_EXTREME_STORE))
        {
            CLRBIT32(gCommCmd, eUSR_HISTORY_EXTREME_STORE);
        }
    }
}
//==============================================================================
//函数名称: void RecordParaResetCount(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 
//注意事项:
//==============================================================================
void RecordParaResetCount(void)
{
    if(GETBIT32(gCommCmd, eUSR_RESET_PARA_COUNT))
    {
        if(TRUE == RecordCalibrateEULToFlash(eUSR_RESET_PARA_COUNT))
        {
            CLRBIT32(gCommCmd, eUSR_RESET_PARA_COUNT);
        }
    }
}
//=============================================================================
//函数名称: void RecordFactoryResetHook(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 恢复出厂设置
//注意事项:
//=============================================================================
void RecordFactoryResetHook(void)
{
    u8 i = 0;
    u8 result = 0;
    s_LoopFlashData sLoopFlashData;
    static u8 count = 0;
    static u8 step = 0;

    /* 标志不使能则不启用 */
    if(FALSE == gFactoryResetFlag)
    {
        return ;
    }

    switch(step)
    {
    /* 清除历史数据
    *---------------------------------------------------------*/
    case 0:
    {
        /* 获取数据 */
        for(i = 0; i < 3; i++)
        {
            result = LoopFlash_read(&sLoopFlashData);
            if(TRUE == result)
            {
                break;
            }
        }

        /* 清除数据 - 暂为全清除 */
        memset(&sLoopFlashData, 0, sizeof(sLoopFlashData));

        /* 写入数据 */
        result = LoopFlash_write(sLoopFlashData);

        /* 成功或写入10次不成功便跳转 */
        count++;

        if(result == TRUE || count >= 10)
        {
            count = 0;
            step = 1;
        }
    }
    break;

    /* 执行复位
    *---------------------------------------------------------*/
    case 1:
    {
        step = 0;
//        gFactoryResetFlag = FALSE;
//        RTCAlarmWakeUp(1);			//先进入待机模式，清除寄存器和SRAM值
        NVIC_SystemReset();
        while(1);
//						HAL_PWR_EnterSTANDBYMode();
//						NVIC_SystemReset();
    }
//    break;

    default:
    {
        step = 0;
    }
    break;
    }

}
//==============================================================================
//静态函数定义
//==============================================================================
//==============================================================================
//函数名称: static u8 RecordCalibrateToFlash(e_CommCmd eCommCmd)
//输入参数: e_CommCmd eCommCmd：写入数据的命令码
//输出参数: void
//返回值  : TRUE：成功；FLASE：失败。
//功能描述: 记录需存储的数据到Flash中
//注意事项:
//==============================================================================
static u8 RecordCalibrateToFlash(e_CommCmd eCommCmd)
{
    u16 calCrc = 0;
    u8  result = FALSE;
    s_LoopFlashData sLoopFlashData;
    u8 i = 0;

    /* 获取数据 */
    for(i = 0; i < 3; i++)
    {
        result = LoopFlash_read(&sLoopFlashData);
        if(TRUE == result)
        {
            break;
        }
    }

    if(TRUE == result)
    {
        calCrc = GetModbusCRC16((u8 *)&sLoopFlashData.tCalibrateInfoTypeDef, sizeof(sLoopFlashData.tCalibrateInfoTypeDef) - 2);

        if(calCrc != sLoopFlashData.tCalibrateInfoTypeDef.crc16)
        {
            /*校验数据失败，初始化数据------------------------------------*/
            sLoopFlashData.tCalibrateInfoTypeDef.historyChgCount = 0;
            sLoopFlashData.tCalibrateInfoTypeDef.historySCCount = 0;
            sLoopFlashData.tCalibrateInfoTypeDef.historyUVCount = 0;
            sLoopFlashData.tCalibrateInfoTypeDef.historyTempMax = 25;
        }

        /*对数据进行分类装填--------------------------------------------*/
        if(eUSR_CHRG_COUNT == eCommCmd)
        {
            /*写入历史充电次数*/
            sLoopFlashData.tCalibrateInfoTypeDef.historyChgCount = gHistoryChgCount;
        }
        else if(eUSR_UV_COUNT == eCommCmd)
        {
            /*写入历史过放次数*/
            sLoopFlashData.tCalibrateInfoTypeDef.historyUVCount = gHistoryUVCount;
        }
        else if(eUSR_SC_COUNT == eCommCmd)
        {
            /*写入历史短路次数*/
            sLoopFlashData.tCalibrateInfoTypeDef.historySCCount = gHistorySCCount;
        }
        else if(eUSR_HISTORY_TEMPMAX == eCommCmd)
        {
            /*写入历史最高温度*/
            sLoopFlashData.tCalibrateInfoTypeDef.historyTempMax = gHistoryTempMax;
        }
        
    }

    /*写入实际Flash------------------------------*/
    sLoopFlashData.tCalibrateInfoTypeDef.crc16 = GetModbusCRC16((u8 *)&sLoopFlashData.tCalibrateInfoTypeDef, sizeof(sLoopFlashData.tCalibrateInfoTypeDef) - 2);
    result = LoopFlash_write(sLoopFlashData);

    
    return result;
}
//==============================================================================
//函数名称: static u8 RecordCalibrateToFlash(e_CommCmd eCommCmd)
//输入参数: e_CommCmd eCommCmd：写入数据的命令码
//输出参数: void
//返回值  : TRUE：成功；FLASE：失败。
//功能描述: 记录需存储的数据到Flash中
//注意事项:
//==============================================================================
static u8 RecordCalibrateEULToFlash(e_CommCmd eCommCmd)
{
    u16 calCrc = 0;
    u8  result = FALSE;
    t_EULawsInfoTypeDef sLoopFlashEULData;
    u8 i = 0;

    /* 获取数据 */
    for(i = 0; i < 3; i++)
    {
        result = LoopFlash_readEUL(&sLoopFlashEULData);
        if(TRUE == result)
        {
            break;
        }
    }

    if(TRUE == result)
    {
        calCrc = GetModbusCRC16((u8 *)&sLoopFlashEULData, sizeof(sLoopFlashEULData) - 2);

        if(calCrc != sLoopFlashEULData.crc16)
        {
            /*校验数据失败，初始化数据------------------------------------*/
            sLoopFlashEULData.hisDisEnergy = 0;
            sLoopFlashEULData.hisDisCapacity = 0;
            sLoopFlashEULData.selfDiscRate = 120;//默认值120%%，万分之120
            sLoopFlashEULData.extremeChrgTime = 0;
            sLoopFlashEULData.extremeStore_SecSum = 0;
            sLoopFlashEULData.userResetParaCount = 0;
        }

        /*对数据进行分类装填--------------------------------------------*/
        if(eUSR_HISTORY_ENERGY == eCommCmd)
        {
            /*写入历史最高温度*/
            sLoopFlashEULData.hisDisEnergy = gHisDisEnergy;
        }
        else if(eUSR_HISTORY_CAPACITY == eCommCmd)
        {
            /*写入历史最高温度*/
            sLoopFlashEULData.hisDisCapacity = gHisDisCapacity;
        }
        else if(eUSR_HISTORY_SELFRATE == eCommCmd)
        {
            /*写入历史最高温度*/
            sLoopFlashEULData.selfDiscRate = gSelfDiscRate;
        }
        else if(eUSR_HISTORY_EXTREME_CHRG == eCommCmd)
        {
            /*写入历史最高温度*/
            sLoopFlashEULData.extremeChrgTime = gExtremeChrgTime;
        }
        else if(eUSR_HISTORY_EXTREME_STORE == eCommCmd)
        {
            /*写入历史最高温度*/
            sLoopFlashEULData.extremeStore_SecSum = gExtremeStore_SecSum;
        }
        else if(eUSR_RESET_PARA_COUNT == eCommCmd)
        {
            sLoopFlashEULData.userResetParaCount = gResetParaCount;
        }
    }

    /*写入实际Flash------------------------------*/
    sLoopFlashEULData.crc16 = GetModbusCRC16((u8 *)&sLoopFlashEULData, sizeof(sLoopFlashEULData) - 2);
    result = LoopFlash_writeEUL(sLoopFlashEULData);

    
    return result;
}

//=============================================================================
//函数名称: void ReadAllCRC32(void)
//输入参数: void
//输出参数: void
//返回值  : CRC
//功能描述: 计算当前固件crc(boot区域 + 当前准备运行的APP区域)
//注意事项: 
//=============================================================================
void ReadAllCRC16(void)
{
    u32 readLength = 0;
    readLength = FLASH_APP_SIZE + FLASH_BOOT_SIZE;        //运行的APP大小 + boot大小
    gAllTestCRC16 = CRC32_softCalc((uint8_t *)FLASH_ADDR_START, readLength,0x00);
    return ;		
}

