//==============================================================================
//			                欣旺达电子股份有限公司
//                               研发中心软件部
//------------------------------------------------------------------------------
//文件名称: UserInfo.h
//文件标识:
//摘要    : 客户协议数据模块
//------------------------------------------------------------------------------
//当前版本:
//作者    :
//完成日期:
//------------------------------------------------------------------------------
//取代版本:
//原作者  :
//完成日期:
//==============================================================================
#ifndef __USERINFO_H
#define __USERINFO_H

//==============================================================================
//包含的头文件
//==============================================================================
#include "General.h"
//==============================================================================
//宏定义
//==============================================================================
#define YIWEI    0x05
#define BAK      0x06
#define LISHEN   0x07

//==============================================================================
//数据结构声明
//==============================================================================
#pragma pack(1)

/*********************CMD_02_查询设备固件版本*************************/
typedef struct    
{
    struct 
    {
       uint8_t _1;          
       uint8_t _2;          
       uint8_t _3;          
       uint8_t _4;
    }SoftVersion;           /*版本号为 0.1.2.3，则数据为 0x00 0x01 0x02 0x03*/
   struct 
    {
        uint8_t _1;          
        uint8_t _2;          
        uint8_t _3;          
        uint8_t _4;
    }HardVersion;           /*版本号为 0.1.2.3，则数据为 0x00 0x01 0x02 0x03*/
   struct
    {
       uint8_t _1;        
       uint8_t _2;
       uint8_t _3;
    }Model_number;          /*ASCII  如 0x47 0x31 0x6D 即为字符串 G1m */
} t_LqProtocolCMD_0X02 ;
/*********************CMD_06_查询设备通讯协议版本*************************/
typedef struct    
{
    struct 
    {
       uint8_t _1;          
       uint8_t _2;          
    }ProtocolVersion;       /*版本号为 0.3，则数据为 0x00  0x03*/
} t_LqProtocolCMD_0X06 ;
/******************************CMD_20_查询UTC时间戳******************************/
typedef struct   
{ 
    struct 
    {
       uint8_t _1;          
       uint8_t _2;          
       uint8_t _3;          
       uint8_t _4;
    }Query_UTC_Time;        /*查UTC时间戳*/
}t_LqProtocolCMD_0X20;

/******************************CMD_21_校准UTC时间戳******************************/
typedef struct   
{ 
    struct 
    {
       uint8_t _1;          
       uint8_t _2;          
       uint8_t _3;          
       uint8_t _4;
    }cali_UTC_Time;         /*校准UTC时间戳*/      
}t_LqProtocolCMD_0X21;
/******************************CMD_22_查询BMS版本号及生产日期命令******************************/
typedef struct   
{ 
    struct 
    {
       uint8_t _1;          
       uint8_t _2;          
       uint8_t _3;          
       uint8_t _4;
    }SoftVersion;           /*版本号为 0.1.2.3，则数据为 0x00 0x01 0x02 0x03*/
    struct 
    {
        uint8_t _1;          
        uint8_t _2;          
        uint8_t _3;          
        uint8_t _4;
    }HardVersion;           /*版本号为 0.1.2.3，则数据为 0x00 0x01 0x02 0x03*/
    struct
    {
       uint8_t _1;        
       uint8_t _2;
       uint8_t _3;
    }Model_number;          /*ASCII  如 0x47 0x31 0x6D 即为字符串 G1m */
    struct
    {
       uint8_t year;          
       uint8_t month;
       uint8_t day;
    }DateOfManufacture;     /*生产日期 年-月-日 如2020年则为0X14 */
    
}t_LqProtocolCMD_0X22;
/******************************CMD_23_BMS参数******************************/
typedef struct   
{  
    struct 
    {
        uint8_t Reserve         :4;  
        uint8_t ChargerState    :1;     /*充电器在位状态-bit4*/
        uint8_t FullChgerState  :1;     /*客户特殊满电状态-bit5---------------充电器在位 且 满电(SOC100)*/
        uint8_t BmsHealthState  :1;     /*健康状态-bit6*/
        uint8_t BmsChgState     :1;     /*充电状态-bit7*/      
    }BatteryStatus;         
    uint8_t SOC;                        /*SOC 0~100,单位1%*/
    struct 
    {
        uint8_t Reserve         :1;  
        uint8_t BmsDOTFault     :1;     /*放电高温-bit1*/
        uint8_t BmsDUTFault     :1;     /*放电低温-bit2*/
        uint8_t BmsCOTFault     :1;     /*充电高温-bit3*/
        uint8_t BmsCUTFault     :1;     /*充电低温-bit4*/
        uint8_t BmsNtcFault     :1;     /*温感损坏-bit5*/
        uint8_t BmsOVFault      :1;     /*电池过压-bit6*/
        uint8_t BmsCommFault    :1;     /*通讯故障-bit7*/      
    }BatteryFault; 
    int8_t CellTemp;                    /*电芯温度---暂时算平均值负数：负温度 正数：正温度*/
    struct 
    {
       uint8_t HigtByte;          
       uint8_t LowByte;
    }RemainingCap;                      /*剩余容量 单位10mAh*/         
    /*自放电率  计算方式：对电流积分，累加*/                              
   /*K(%)/每月 K范围0~100 步进0.4% 出场默认1.2% 静置15天进行更新：检测电池B+电压 计算15天电池静置压降 估算自放电率*/
    uint8_t  RateofSelfDischarge; 
    struct 
    {
       uint8_t HigtByte;          
       uint8_t LowByte;
    }Capacity;                          /*容量吞吐量 单位：1Ah，未到1Ah则四舍五入*/
    struct 
    {
       uint8_t HigtByte;          
       uint8_t MidHigtByte;
       uint8_t MidLowByte ;
       uint8_t LowByte;
    }Energy;                            /*能量吞吐量 单位：1Wh，计算方式：对电压*电流积分，累加*/                              
    struct 
    {
       uint8_t HigtByte;          
       uint8_t LowByte;
    }CycleCount;                        /*循环次数 次*/  
    struct 
    {
        uint8_t HigtByte;          
        uint8_t MidHigtByte;
        uint8_t MidLowByte ;
        uint8_t LowByte;
    }ChargingDurationTempExtremes;      /* 极端温度充电持续时间，单位s */
    struct 
    {
        uint8_t HigtByte;          
        uint8_t MidHigtByte;
        uint8_t MidLowByte ;
        uint8_t LowByte;
    }DurationTempExtremes;              /* 极端温度持续时间，单位s */
    struct 
    {
        uint8_t HigtByte;          
        uint8_t LowByte;
    }UV_ProtectCount;                   /* 过放电次数-硬件欠压保护次数 */
    struct 
    {
       uint8_t _1;          
       uint8_t _2;          
       uint8_t _3;          
       uint8_t _4;
    }Query_UTC_Time;                    /*查UTC时间戳*/
    uint8_t SOH;                        /*SOH 0~100,单位1%*/
}t_LqProtocolCMD_0X23;
/******************************CMD_24_产品序列号******************************/
typedef struct   
{
    u8 SerialNumber[24];                /*条形码*/  
}t_LqProtocolCMD_0X24;

/******************************CMD_25_重置欧盟参数指令******************************/
typedef struct   
{
    u8 ReturnValue;                     /*重置结果*/  
}t_LqProtocolCMD_0X25;
/******************************CMD_26_单节电压信息******************************/
typedef struct   
{
    struct 
    {
        uint8_t HigtByte;          
        uint8_t LowByte;
    }LqCellVol[13];                     /*单节电压信息*/  
}t_LqProtocolCMD_0X26;
#pragma pack()

//*************************************************************************

typedef enum
{
    eHoursMode_12 = 0x00,											/*12小时制*/
    eHoursMode_24 = 0x01											/*24小时制*/
} e_HoursModeType;

typedef enum
{
    eHoursApm_am = 0x00,											/*AM：上午*/
    eHoursApm_pm = 0x01												/*PM：下午*/
} e_HoursApmType;

typedef union			//星期和月
{
    u8 weekAndMonth;
    struct
    {
        u8 Month :4;
        u8 week :4;
    } bits;
} u_UserWeekAndMonthTypeDef;

typedef union
{
    u8 modeAndHours;
    struct
    {
        u8 hours: 6;
        e_HoursApmType  ampm:	1;
        e_HoursModeType mode:	1;
    } bits;
} u_UserModeAndHoursTypeDef;

typedef union
{
    u16 cellStatus;
    struct
    {
        //高八位 从下到上
        u16 ChgHighTempAlarm : 1;					/*充电高温保护*/
        u16 ChgLowTempProtect : 1;				/*充电低温保护*/
        u16 DisChgHighTempAlarm : 1;			/*放电高温告警*/
        u16 DisChgLowTempAlarm : 1;				/*放电低温告警*/
        u16 ChgOverCurrProtect : 1;				/*充电过流保护*/
        u16 DisChgOverCurrAlarm : 1;			/*放电过流告警*/
        u16 OverVoltChgProtect	: 1;			/*过充保护（电池过压保护）*/
        u16 LowVoltDisChgAlarm : 1;				/*过放告警（电池欠压告警）*/

        //低八位	从下到上
        u16 CellTempOverAlarm : 1;				/*电芯温差过大告警*/
        u16 NTCError : 1;									/*NTC短路/断路*/
        u16 AFECommunicatError : 1;				/*AFE通讯异常/失败*/
        u16 CellEqualization : 1;					/*电芯压差过大（均衡状态）*/
        u16 CellFullFalg : 1;							/*电池满充状态*/
        u16 AdapterFalg : 1;							/*适配器在位*/
        u16 DisChgStatus : 1;							/*放电状态*/
        u16 ChgStatus : 1;								/*充电状态*/
    } bits;
} u_CellStatusTypeDef;

#pragma pack(1)

//【0x40】BLDC向BMS发送控制信号
typedef struct
{
    u8 switchSignal;								/*开关信号*/
    // 0x00：关机；		0x01：开机
    u8 lockSignal;									/*锁车信号*/
    // 0x00：未锁车		0x01：锁车
} t_UserControlTypeDef;


//【0x41】时钟校准
typedef struct
{
    u8 													yearH;									/*年高位*/
    u8													yearL;									/*年*/
    u_UserWeekAndMonthTypeDef 	weekAndMonth;						/*星期与月*/
    u8 													day;										/*日*/
    u_UserModeAndHoursTypeDef 	hour;										/*模式与时*/
    u8													minute;									/*分*/
    u8													second;									/*秒*/
} t_UserClockTypeDef;

//【0x42】软件版本号
typedef struct
{
    u8	version[4];
    u8 	year;
    u8	month;
    u8	day;
} t_UserSoftVersion;

//【0x43】硬件版本号
typedef struct
{
    u8	version[4];
    u8 	year;
    u8	month;
    u8	day;
} t_UserHardVersion;

//【0x44】电池基本信息
typedef struct
{
    u8	cellMaxVolt;									  /* 单体最大电压 */
    //单位：10mV，最大电压/10 - 250，如4000mV，4000/10 - 250 = 150
    u8	soc;														/*电量百分比*/

    u8	cellVoltH;											/*当前电压高*/
    //单位：1mV
    u8	cellVoltL;											/*当前电压低*/
    //单位：1mV

    u8	cellCurrH;											/*当前电流高*/
    //单位：10mA
    u8	cellCurrL;											/*当前电流低*/
    //单位：10mA

    s8	cellTemp;											/*当前温度*/
    //单位：1℃
    u_CellStatusTypeDef	cellStatus;		                    /*当前电池状态*/
    //详见联合体  u_CellStatusTypeDef
} t_UserEssentialInfo;

//【0x45】电池详细信息
typedef struct
{
    u8 loopTimeH;											/*循环次数高*/
    //单位：次
    u8 loopTimeL;											/*循环次数低*/
    //单位：次

    u8 cellRemainCapaH;								/*剩余容量高*/
    //单位：10mAh
    u8 cellRemainCapaL;								/*剩余容量低*/
    //单位：10mAh

    u8	cellFullCapaH;									/*满电容量高*/
    //单位：10mAh
    u8	cellFullCapaL;									/*满电容量低*/
    //单位：10mAh

    u8 betweenChargeH;								/*充电间隔时间高*/
    //单位：h
    u8 betweenChargeL;								/*充电间隔时间低*/
    //单位：h

    u8	maxBetweenChargeH;							/*历史最大充电间隔时间高*/
    //单位：h
    u8	maxBetweenChargeL;							/*历史最大充电间隔时间低*/
    //单位：h

    u8	FullVoltH;											/*满电电压高*/
    //单位：mV
    u8	FullVoltL;											/*满电电压低*/
    //单位：mV
    u8  SOH;														/* SOH电池健康 */

} t_UserDetailInfo;

//【0x4B】电池详细信息
typedef struct
{
		u8 shutdownSignal;			/*shutdown信号*/
		// 0x00：不进入Powerdown Mode(shutdown Mode)；		0x01：进入Powerdown Mode(shutdown Mode)
}t_UserControlToShutdownTypeDef;

//【0x60】电池详细信息2
typedef struct
{
    u8 hisDisEnergyH;											/**/
    u8 hisDisEnergyM;											/**/
    u8 hisDisEnergyL;											/**/
    //单位：
    u8 hisDisCapacityH;											/**/
    u8 hisDisCapacityL;											/**/
    //单位：
    u8 hisUVCountH;											/**/
    u8 hisUVCountL;											/**/
    //单位：
    u8 selfDiscRate;											/**/
    //单位：
    u8 ratedCapacityH;											/**/
    u8 ratedCapacityL;											/**/
    //单位：   
} t_UserDetailInfo2;

//【0x61】电池极端状态时间
typedef struct
{
    u8 extremeStoreTime_Year;											/**/
    u8 extremeStoreTime_Mon;											/**/
    u8 extremeStoreTime_Day;											/**/
    u8 extremeStoreTime_Hour;											/**/
    u8 extremeStoreTime_Min;											/**/
    u8 extremeStoreTime_Sec;											/**/
    //单位：
    u8 extremeChrgTimeH;											/**/
    u8 extremeChrgTimeL;											/**/
    //单位：   
} t_UserExtremeTimeInfo;
//【0x63】电池历史数据清除
typedef struct
{
		u8 clearHisInfo;
		// 0x00：不清除；		0x01：清除
}t_UserControlClearHisInfo;

#pragma pack()


//==============================================================================
//全局变量声明
//==============================================================================
extern t_LqProtocolCMD_0X02     tUserCMD_02_UpVersion_Msg;
extern t_LqProtocolCMD_0X06     tUserCMD_06_ProtocolVersion_Msg;
extern t_LqProtocolCMD_0X20     tUserCMD_20_Look_UTC_Time_Msg;
extern t_LqProtocolCMD_0X21     tUserCMD_21_Cali_UTC_Time_Msg;
extern t_LqProtocolCMD_0X22     tUserCMD_22_BmsVersionData_Msg;
extern t_LqProtocolCMD_0X23     tUserCMD_23_BmsParameter_Msg;
extern t_LqProtocolCMD_0X24     tUserCMD_24_BMS_SN_Msg;
extern t_LqProtocolCMD_0X25     tUserCMD_25_BMS_ValueRest;
extern t_LqProtocolCMD_0X26     tUserCMD_26_BMS_CellVol;

//==============================================================================
//接口函数声明
//==============================================================================
//=============================================================================
//函数名称: void SystemInfoInit(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 用户数据初始化
//注意事项:
//=============================================================================
void UserInfoInit(void);

//=============================================================================
//函数名称: static void UserDataUpdate(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 用户数据更新
//注意事项:	周期100mS
//=============================================================================
void UserDataUpdate(void);


////=============================================================================
////函数名称: void UserOTAUpdate(void)
////输入参数: void
////输出参数: void
////返回值  : void
////功能描述: OTA升级处理
////注意事项:	周期100ms
////=============================================================================
//void UserOTAUpdate(void);



#endif /* SYSTEMINFO_H_ */
