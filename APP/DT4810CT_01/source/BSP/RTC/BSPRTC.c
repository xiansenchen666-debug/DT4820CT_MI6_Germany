//=============================================================================
//				           浙江欣动能源科技有限公司
//                          产品研发部-软件部		     
//-----------------------------------------------------------------------------
/********************************************************************************
* @file    BSPRTC.c
* @author  Benjamin Chen
* @brief   
******************************************************************************
* @attention
*
*
*******************************************************************************/
#include "main.h"
#include "BSPDriver.h"
#include "Data.h"
#include "Systeminfo.h"
#include "SystemCtrl.h"
//=============================================================================
//函数名称: uint32_t getTimeTransDay(uint16_t year, uint8_t month, uint8_t day)
//输入参数: year:年
//			month:月
//			day:日
//输出参数: void
//返回值  : int，天数
//功能描述: 填入年月日用于获取日期为今年的第几天
//注意事项:
//=============================================================================
uint32_t getTimeTransDay(uint16_t year, uint8_t month, uint8_t day)
{
		uint8_t specialMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};		//每月的天数
		uint32_t days = 0;		//返回的天数
		uint8_t i;
		
		for(i = 0; i < month - 1; ++i)
		{
			days += specialMonth[i];
		}
		
		days += day;
		
		if(month > 2)
		{
			days += (((year %4) ==0) && (((year % 100) != 0) || ((year % 400) == 0)));
		}
		
		return days;
}
//=============================================================================
//函数名称: uint32_t getTimeTransDay(uint16_t year, uint8_t month, uint8_t day, uint8_t hours)
//输入参数: uint16_t year :年，>= 2000，<= 3000
//					uint8_t  month:月，1~12范围内
//					uint8_t  day  :日，1~31范围内
//					uint8_t	 hours:时，0~23范围内
//输出参数: void
//返回值  : uint32_t year年的第多少小时，返回0则表示失败
//功能描述: 填入年、月、日、时用于获取日期为今年的第几小时
//注意事项:
//=============================================================================
uint32_t getTimeTransHours(uint16_t year, uint8_t month, uint8_t day, uint8_t hours)
{
		uint32_t retHours = 0;						//返回的小时数
		uint32_t calcDay = 0;
	
		/*错误判断处理*/
		if( (year < 2000 && year >= 3000)
		 || (month < 1 || month > 12)
		 || (day < 1 || day > 31)
		 || (hours > 23))
		{
				return 0;
		}
		
		/*获取一年的第多少天*/
		calcDay = getTimeTransDay(year, month, day);
		
		/*计算一年的第多少小时*/
		retHours = (calcDay - 1) * 24 + hours;
		
		return retHours;
}
//******************************************************************************
//name:   void BSP_RTCClkConfig(void)
//function:  
//input:     
//output:
//author:
//caution:
//******************************************************************************
 static void BSP_RTCClkConfig(void)
 {

    assert_param(IS_CLKSRC_VALUE(ClkSrc));
    assert_param(IS_FLCFG_VALUE(FirstLastCfg));

    /* Enable the PWR clock */
    RCC_EnableAPB1PeriphClk(RCC_APB1_PERIPH_PWR, ENABLE);
    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_AFIO, ENABLE);
    /* Allow access to RTC */
    PWR_BackupAccessEnable(ENABLE); 

    /* Disable RTC clock */
    RCC_EnableRtcClk(DISABLE);

    /* Enable the LSI OSC */
    RCC_EnableLsi(ENABLE);

    while (RCC_GetFlagStatus(RCC_CTRLSTS_FLAG_LSIRD) == RESET)
    {
    }
    RCC_ConfigRtcClk(RCC_RTCCLK_SRC_LSI);

    /* Enable the RTC Clock */
    RCC_EnableRtcClk(ENABLE);
    RTC_WaitForSynchro();

 }
 
//******************************************************************************
//name:   void BSP_RTCConfig(void)
//function:  
//input:     
//output:
//author:
//caution:
//******************************************************************************
static void BSP_RTCConfig(void)
{
    RTC_InitType RTC_InitStructure;
  /* Configure the RTC data register and RTC prescaler */
    RTC_InitStructure.RTC_AsynchPrediv = 0x7F;//AsynchPrediv;//异步预分频
    RTC_InitStructure.RTC_SynchPrediv  = 0x136;//0x120;//SynchPrediv;//同步预分频  40K Fck_apre=Frtclk/（sDIV+1）*(aDIV+1)
    RTC_InitStructure.RTC_HourFormat   = RTC_24HOUR_FORMAT;

    /* Check on RTC init */
    if (RTC_Init(&RTC_InitStructure) == ERROR)
    {
        
    }
}


//******************************************************************************
//name:   void BSP_RTCConfig(void)
//function:  
//input:     
//output:
//author:
//caution:
//******************************************************************************
static void BSP_RTCSetDefualt(void)
{
    RTC_DateType RTC_DateDefault;
    RTC_TimeType RTC_TimeDefault;

    RTC_DateDefault.WeekDay = RTC_WEEKDAY_TUESDAY;
    RTC_DateDefault.Month = RTC_MONTH_AUGUST; 
    RTC_DateDefault.Date = 20;
    RTC_DateDefault.Year = 24;
  
    if (RTC_SetDate(RTC_FORMAT_BIN, &RTC_DateDefault) == ERROR)
    {
      /*do sth for error*/
    }
    RTC_TimeDefault.Hours = 13;
    RTC_TimeDefault.Minutes = 01;
    RTC_TimeDefault.Seconds = 01; 
    RTC_TimeDefault.H12 = RTC_PM_H12; 
    if (RTC_ConfigTime(RTC_FORMAT_BIN, &RTC_TimeDefault) == ERROR)
    {
      /*do sth for error*/
    }
}

//******************************************************************************
//name:   void WakeUpClockSelect(uint8_t WKUPClkSrcSel)
//function:
//input:
//output:
//author:
//caution:
//******************************************************************************
static void WakeUpClockSelect(uint8_t WKUPClkSrcSel)
{
    /* Configure the RTC WakeUp Clock source: CK_SPRE (1Hz) */
    if (WKUPClkSrcSel == 0x01)
        RTC_ConfigWakeUpClock(RTC_WKUPCLK_RTCCLK_DIV16);
    else if (WKUPClkSrcSel == 0x02)
        RTC_ConfigWakeUpClock(RTC_WKUPCLK_RTCCLK_DIV8);
    else if (WKUPClkSrcSel == 0x03)
        RTC_ConfigWakeUpClock(RTC_WKUPCLK_RTCCLK_DIV4);
    else if (WKUPClkSrcSel == 0x04)
        RTC_ConfigWakeUpClock(RTC_WKUPCLK_RTCCLK_DIV2);
    else if (WKUPClkSrcSel == 0x05)
        RTC_ConfigWakeUpClock(RTC_WKUPCLK_CK_SPRE_16BITS);
    else if (WKUPClkSrcSel == 0x06)
        RTC_ConfigWakeUpClock(RTC_WKUPCLK_CK_SPRE_17BITS);
}
//=======================================================================================
//函数名称: static void EXTI20_RTCWKUP_Configuration(FunctionalState Cmd)
//输入参数:
//输出参数: void
//返回值  : void
//功能描述: 
//注意事项: 
//					
//=======================================================================================
 static void EXTI20_RTCWKUP_Configuration(FunctionalState Cmd)
{
    EXTI_InitType EXTI_InitStructure;
    NVIC_InitType NVIC_InitStructure;

    EXTI_ClrITPendBit(EXTI_LINE20);
    EXTI_InitStructure.EXTI_Line = EXTI_LINE20;
    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising;
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_InitPeripheral(&EXTI_InitStructure);

    /* Enable the RTC WakeUp Interrupt */
    NVIC_InitStructure.NVIC_IRQChannel                   = RTC_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = Cmd;
    NVIC_Init(&NVIC_InitStructure);
}
//=======================================================================================
//函数名称: void RTCAlarmWakeUp(u8 alarmTime)
//输入参数: u8 alarmTime 在alarmTime秒之后，触发RTC闹铃中断
//输出参数: void
//返回值  : void
//功能描述: 在alarmTime秒之后，触发RTC闹铃中断	
//注意事项: 闹钟时间（1~25S）
//					
//=======================================================================================
void RTCAlarmWakeUp(u8 alarmTime)
{
  /* wake up clock select */
    WakeUpClockSelect(5);
    /* wake up timer value */
    RTC_SetWakeUpCounter(alarmTime);
    
    EXTI20_RTCWKUP_Configuration(ENABLE);
    /* Clear the Interrupt flag */
    EXTI_ClrITPendBit(EXTI_LINE20);
    /* Enable the RTC Wakeup Interrupt */
    RTC_ConfigInt(RTC_INT_WUT, ENABLE);
    RTC_ClrIntPendingBit(RTC_INT_WUT);
  
    RTC_EnableWakeUp(ENABLE);

    //RCC_EnableAPB1PeriphClk(RCC_APB1_PERIPH_PWR, ENABLE);
    //DBG_ConfigPeriph(DBG_SLEEP, ENABLE);
    
    
}
//=======================================================================================
//函数名称: void RTCStopAlarmWakeUp(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 停止闹钟唤醒
//注意事项: 闹钟时间（1~25S）
//					
//=======================================================================================
void RTCStopAlarmWakeUp(void)
{
	RTC_EnableWakeUp(DISABLE);
}
//=======================================================================================
//????: void BSP_RTCIsr(void)
//????: 
//????: void
//???  : void
//????: 
//????: 
//					
//=======================================================================================
void BSP_RTCIsr(void)
{
    static u16 sCntTimerWake = 0;
    if(RTC_GetITStatus(RTC_INT_WUT) != RESET)
    {
        RTC_ClrIntPendingBit(RTC_INT_WUT);
        EXTI_ClrITPendBit(EXTI_LINE20);
        		//当前为休眠状态，判断当前的定时唤醒为长唤醒还是短唤醒	
        if((eSleep_Stop == gSleepState) && (eSSM_Sleep == gSystemState))	 
		{
			sCntTimerWake += gWakePriod;
			//短唤醒
			if(sCntTimerWake <= SLEEP_LONGWAKE_PREIOD)
			{
				gRTCWake = eTimerShortWake;
			}
			
			//长唤醒
			else
			{
				sCntTimerWake = 0;
				gRTCWake = eTimerLongWake;
			}
		}	
        /*stop RTC wake up*/
        RTC_EnableWakeUp(DISABLE); 
    }
}


//===================================================================
//函数名称: void RTCOnChip_Diagnose(u8 Type)
//输入参数: Type检测类型:0 周期检测，1 单次检测
//输出参数: void
//功能描述: 诊断MCU自带RTC
//注意事项: 未进入休眠前DELAY_CHECK周期检测一次,进入休眠后每一个长唤醒周期检测一次
//===================================================================
void RTCOnChip_Diagnose(u8 Type)
{
		(void)Type;
		tTimeCurrent = GetRTCTime();
}
//=======================================================================================
//函数名称: void GetRTCTime(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 获取当前时间
//注意事项: 
//=======================================================================================
t_Time GetRTCTime(void)
{
    RTC_DateType sDate;
    RTC_TimeType sTime;
		t_Time tm;
	
		RTC_GetDate(RTC_FORMAT_BIN, &sDate);
    RTC_GetTime(RTC_FORMAT_BIN, &sTime);	
		tm.hour = sTime.Hours;
		tm.minute = sTime.Minutes;
		tm.second = sTime.Seconds;
		tm.month = sDate.Month;
		tm.week = sDate.WeekDay;
		tm.day = sDate.Date;
		tm.year = sDate.Year;	
		return tm;
}
//=======================================================================================
//????: void RTC_init(void)
//????: 
//????: void
//???  : void
//????: 
//????: 
//					
//=======================================================================================
void RTC_init(void)
{
    BSP_RTCClkConfig();
    BSP_RTCConfig();
    BSP_RTCSetDefualt();
}
//=======================================================================================
//函数名称: int is_leap_year(u32 year)
//输入参数: 
//输出参数: 
//返回值  : 
//功能描述: 判断闰年
//注意事项: 
//=======================================================================================
int is_leap_year(u32 year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}
//=======================================================================================
//函数名称: u32 days_in_month(u32 year, u32 month)
//输入参数: 
//输出参数: 
//返回值  : 
//功能描述: 判断月份天数
//注意事项: 
//=======================================================================================
u32 days_in_month(u32 year, u32 month) {
    static const u32 days_per_month[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (month == 2 && is_leap_year(year)) {
        return 29;
    } else {
        return days_per_month[month - 1];
    }
}
//=======================================================================================
//函数名称: RTC_Time utc_to_rtc(u32 utc)
//输入参数: 
//输出参数: 
//返回值  : 
//功能描述: UTC时间戳转RTC时间
//注意事项: 
//=======================================================================================
RTC_Time utc_to_rtc(u32 utc) {
    RTC_Time rtc_time;
    u32 days, seconds;
    u32 year = 1970;

    seconds = utc;
    days = seconds / 86400;
    seconds = seconds % 86400;

    rtc_time.hour = seconds / 3600;
    seconds = seconds % 3600;
    rtc_time.minute = seconds / 60;
    rtc_time.second = seconds % 60;

    while (days >= (is_leap_year(year) ? 366 : 365)) {
        days -= is_leap_year(year) ? 366 : 365;
        year++;
    }

    rtc_time.year = year;

    u32 month = 1;
    while (days >= days_in_month(year, month)) {
        days -= days_in_month(year, month);
        month++;
    }

    rtc_time.month = month;
    rtc_time.day = days + 1;

    return rtc_time;
}
//=======================================================================================
//函数名称: u32 rtc_to_utc(RTC_Time rtc_time)
//输入参数: 
//输出参数: 
//返回值  : 
//功能描述: RTC时间转UTC时间戳
//注意事项: 
//=======================================================================================
u32 rtc_to_utc(RTC_Time rtc_time) {
    u32 days = 0;
    u32 seconds = 0;
    u32 year;

    for (year = 1970; year < rtc_time.year; year++) {
        days += is_leap_year(year) ? 366 : 365;
    }

    for (u32 month = 1; month < rtc_time.month; month++) {
        days += days_in_month(rtc_time.year, month);
    }

    days += rtc_time.day - 1;

    seconds = days * 86400;
    seconds += rtc_time.hour * 3600;
    seconds += rtc_time.minute * 60;
    seconds += rtc_time.second;

    return seconds;
}
