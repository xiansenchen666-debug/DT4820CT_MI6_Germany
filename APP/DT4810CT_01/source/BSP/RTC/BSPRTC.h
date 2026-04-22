/********************************************************************************
* @file    BSPRTC.h
* @author  Benjamin Chen
* @brief   
******************************************************************************
* @attention
*
*
*******************************************************************************/
#ifndef _BSPRTC_H
#define _BSPRTC_H
#include "n32l40x.h"

//=======================================================================================
//数据结构定义
//=======================================================================================
typedef struct
{
    u8 second;
    u8 minute;
    u8 hour;
    u8 day;
    u8 month;
    u8 year;
	u8 week;
}t_Time;

typedef struct
{
    u8 second;
    u8 minute;
    u8 hour;
    u8 day;
    u8 month;
    u8 year;
}t_Time_NW;

typedef struct {
    u32 year;
    u32 month;
    u32 day;
    u32 hour;
    u32 minute;
    u32 second;
} RTC_Time;

void RTCAlarmWakeUp(u8 alarmTime);
void RTCStopAlarmWakeUp(void);
void BSP_RTCIsr(void);
void RTC_init(void);

void BSP_ClearRTCWakeFlg(void);
//===================================================================
//函数名称: void RTCOnChip_Diagnose(u8 Type)
//输入参数: Type检测类型:0 周期检测，1 单次检测
//输出参数: void
//功能描述: 诊断MCU自带RTC
//注意事项: 未进入休眠前DELAY_CHECK周期检测一次,进入休眠后每一个长唤醒周期检测一次
//===================================================================
void RTCOnChip_Diagnose(u8 Type);
//=======================================================================================
//函数名称: t_Time GetRTCTime(void)
//输入参数: void
//输出参数: void
//返回值  : t_Time 当前的时间
//功能描述: 获取当前时间
//注意事项: 
//=======================================================================================
t_Time GetRTCTime(void);

//=============================================================================
//函数名称: uint32_t getTimeTransDay(uint16_t year, uint8_t month, uint8_t day)
//输入参数: year:年
//			month:月
//			day:日
//输出参数: void
//返回值  : int，本日的天数
//功能描述: 填入年月日用于获取日期为今年的第几天
//注意事项:
//=============================================================================
extern uint32_t getTimeTransDay(uint16_t year, uint8_t month, uint8_t day);
//=============================================================================
//函数名称: uint32_t getTimeTransDay(uint16_t year, uint8_t month, uint8_t day, uint8_t hours)
//输入参数: uint16_t year :年，> 0	
//					uint8_t  month:月，1~12范围内
//					uint8_t  day  :日，1~31范围内
//					uint8_t	 hours:时，0~23范围内
//输出参数: void
//返回值  : uint32_t year年的第多少小时，返回0则表示失败
//功能描述: 填入年、月、日、时用于获取日期为今年的第几小时
//注意事项:
//=============================================================================
extern uint32_t getTimeTransHours(uint16_t year, uint8_t month, uint8_t day, uint8_t hours);
extern u32 rtc_to_utc(RTC_Time rtc_time);
extern RTC_Time utc_to_rtc(u32 utc);
#endif

