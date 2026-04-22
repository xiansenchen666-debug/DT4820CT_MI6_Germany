//==============================================================================
//				           欣旺达电子股份有限公司
//                               研发中心三部
//------------------------------------------------------------------------------
//文件名称: Dreame_UartTrigfun.c
//文件标识:
//摘要    : 追觅-串口通信协议触发函数
//------------------------------------------------------------------------------
//当前版本:	V1.0
//作者    : 谢皓文 
//完成日期:  
//------------------------------------------------------------------------------
//取代版本:
//原作者  :
//完成日期:
//==============================================================================

//==============================================================================
//包含的头文件
//==============================================================================
#include "CommonUart.h"
#include "UserInfo.h"
#include "Dreame_UartData.h"
#include "Dreame_UartDic.h"
#include "Dreame_UartTrigfun.h"
#include "Calibrate.h"
#include "ChgIntervalHandle.h"
#include "crclib.h"
#include "BSPFlash.h"
#include "LoopFlashHandleModule.h"
#include "Data.h"
#include "UserSOE2.h"
#include "Record.h"

//==============================================================================
//全局变量定义
//==============================================================================
extern t_ChgIntervalHandle sTChgIntervalData ;			//充电处理数据----------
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
//函数名称: void Dreame_BasicControlHook(void) 
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 设置基本内容（开关机、锁车与否）
//注意事项: 
//=============================================================================
void Dreame_BasicControlHook(void) 
{
	
}	
//=============================================================================
//函数名称: void Dreame_HisInfoClearHook(void) 
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 
//注意事项: 
//=============================================================================
void Dreame_HisInfoClearHook(void) 
{
    if(1 == tUserControlClearHisInfo.clearHisInfo)
    {
        
        
        
        tUserControlClearHisInfo.clearHisInfo = 0;
        
        tSocPackGlobalPara.U32_gHisSumCycNum = 0;
        //SETBIT16(gSocCaliCmd, eSOC_CALIB_HisSumCycNum);
        
        tSocPackGlobalPara.U16_gSOH_FCC = 1000;
        //SETBIT16(gSocCaliCmd, eSOC_CALIB_SOH_FCC);
        gDreamSocCaliCmd = 1;
		
        RecordChgCalibratTime();
        
        PrtCellInvalid = 0;
        WriteErrorInfoToFlash();
        UserSOEClear();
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
	
}	

//=============================================================================
//函数名称: void Dreame_ReadRecordHeadHook(void) 
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 
//注意事项: 
//=============================================================================
void Dreame_ReadRecordHeadHook(void) 
{
    UserReadSOEInfo(USER_SOE_HEAD, 0);
    gUserEvtHead[0] = tUserEvtHead.EvtNum>>8;
    gUserEvtHead[1] = tUserEvtHead.EvtNum;
}

//=============================================================================
//函数名称: void Dreame_ReadRecordHeadHook(void) 
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 
//注意事项: 
//=============================================================================
void Dreame_ReadRecordDataHook(void) 
{
    u16 index;
    index = ((u16)tReadRecordDataIndex.IndexH<<8)+tReadRecordDataIndex.IndexL;
    UserReadSOEInfo(USER_SOE_DATA, index);
}

//=============================================================================
//函数名称: void Dreame_ClockSet(void) 
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 设置时钟内容
//注意事项: 
//=============================================================================
void Dreame_ClockSet(void)
{
		t_Time tTimeRef;
		u8 delHours;															//处理后小时时间，用于设置RTC时间	

		//--------------------如收到12小时制，转换为24小时制-----------------------------
		if(eHoursMode_12 == tUserClock.hour.bits.mode)
		{
			delHours = (eHoursApm_pm == tUserClock.hour.bits.ampm ? 12:0)			\
									+ tUserClock.hour.bits.hours;
		}
		else
		{
				delHours = tUserClock.hour.bits.hours;
		}
	
		/*设置用户设置的RTC时间---------------------------------------*/
		tTimeRef.day = tUserClock.day;
		tTimeRef.hour = delHours;
		tTimeRef.minute = tUserClock.minute;
		tTimeRef.month = tUserClock.weekAndMonth.bits.Month;
		tTimeRef.second = tUserClock.second;
		tTimeRef.week = tUserClock.weekAndMonth.bits.week;
		tTimeRef.year = (u8)(((((u16)tUserClock.yearH << 8) & 0xff00) | (((u16)tUserClock.yearL) & 0x00ff)) - 2000);
		SetRTCTime(tTimeRef);
		
		/*设置LoopFlash校准------------------------------------------*/
		setsChgCalibratFlag(TRUE);
        RecordRtcTime();
}

//=============================================================================
//函数名称: void Dreame_PackDateOfManufTrigger(void) 
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 追觅生产日期装填函数
//注意事项: 
//=============================================================================
void Dreame_PackDateOfManufTrigger(void)
{
		tUserHardVersion.day 		= (uint8_t)(gFactureDate & 0x001F);
		tUserHardVersion.month	= (uint8_t)((gFactureDate >> 5) & 0x000F);
		tUserHardVersion.year 	= (uint8_t)((gFactureDate >> 9) & 0x00FF);
}

//=============================================================================
//函数名称: void Dreame_ReadAllCRC32(void) 
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 追觅读BOOT+APP的CRC32校验
//注意事项: 
//=============================================================================
void Dreame_ReadAllCRC32(void)
{
		u_OTA_CheckTypeDef uOTACheckTypeDef;
		u32 readLength = 0;
		
		/* 初始化数据
	   * ----------------------------------------------- */
		memset(&uOTACheckTypeDef, 0, sizeof(uOTACheckTypeDef));
		
		/* 读取APP1区域的大小，获得有效的长度数据
	   * ----------------------------------------------- */
		FlashReadSection(FLASH_APP_CHECK, (uint8_t*)uOTACheckTypeDef.data, sizeof(u_OTA_CheckTypeDef));

		/* 判断- 是否满足 (读取的APP1的大小 < APP1最大的大小) && (FLASH_APP_CHECK的数据为有效的)*/
		if((uOTACheckTypeDef.tOtaCheckTypeDef.app1_size < ((FLASH_APP_MAX_SIZE/2) * FLASH_PAGE_SIZE))
		 && (uOTACheckTypeDef.tOtaCheckTypeDef.crc.bits.crc16 == CRC16_XMODEM(uOTACheckTypeDef.data, sizeof(u_OTA_CheckTypeDef) - 2)))
		{
				/* 满足，装填实际APP1大小 + BOOT的大小 */
				readLength = uOTACheckTypeDef.tOtaCheckTypeDef.app1_size + FLASH_BOOT_SIZE;
		}
		else
		{
				/* 不满足，装填最大的APP大小 + BOOT的大小 */
				readLength = (FLASH_APP_MAX_SIZE/2) * FLASH_PAGE_SIZE + FLASH_BOOT_SIZE;
		}
		
		/* 计算CRC32的数据
	   * ----------------------------------------------- */
		gAllTestCRC32 = CRC32_softCalc((uint8_t *)FLASH_ADDR_START, readLength, 0x00);
		
		return ;		
}

//==============================================================================
//静态函数定义
//==============================================================================

