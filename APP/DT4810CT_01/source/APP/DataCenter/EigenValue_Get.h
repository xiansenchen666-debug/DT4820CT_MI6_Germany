//=============================================================================
//				           浙江欣动能源科技有限公司
//                          产品研发部-软件部
//-----------------------------------------------------------------------------
/**
  ******************************************************************************
  * @file    EigenValue_Get.h
  * @author  Chris Tian
  * @brief
  ******************************************************************************
  * @attention   特征值获取，包括两部分：
  * 1.从BQ,ADC获取的电池原始数据_电压—温度-电流。
  * 2.由原始数据计算得出的极值等。
  ******************************************************************************
**/


#ifndef _EIGENVALUE_GET_H_
#define _EIGENVALUE_GET_H_
#include "CommonHead.h"

//温度对照表
#define LEN_TEMP_TABLE    131
#define MAX_TEMP_TABLE    100
#define MIN_TEMP_TABLE    ((s8)(-30))
#define TEMP_ZERO_OFFSET  30

#define CELL_NUM  13            //电芯串数
#define TEMP_NUM  2            //NTC数量     
#define CELL_PARA_NUM    2		//电池并数

#define CELL_DISCONNECT_OFFSET_LOW	    800
#define CELL_DISCONNECT_OFFSET_HIGH		700
#define CELL_DISCONNECT_DEVIA_RECOV		300
#define CELL_DISCONNECT_LAST_LOW	    1000

#define  SCELL_DISCONNECT_NEGATIVE  0
#define  CUR_SWITCH   100 //工作状态切换电流，100mA

/*SOC 相关参数*/
#define SOC_FULLCHG_VOLT		4080//SOC满充电压
#define	SOC_FULLCHG_CURR		120	//SOC满充截止电流
#define	SOC_EMPTY_VOLT			2930//SOC满放截止电压   //2950
#define	SOC_FULLCHG_DLY			200
#define	SOC_EMPTY_DLY			200

#define SELF_DISC_RATE_UPDATE_DAY       15      //15天
#define NORMAL_MAX_VOLTSUM              (u32)54600   //54.6V
#define NORMAL_MIN_VOLTSUM              (u32)36400   //36.4V
#define SEC_IN_1MIN              (60)   //
#define SEC_IN_1HOUR             (60*60)   //
#define SEC_IN_1DAY              (60*60*24)   //
#define SEC_IN_1MON              (60*60*24*30)   //
#define SEC_IN_1YEAR             (60*60*24*30*12)   //

#define TotalEnergy             477//额定能量477Wh
#define TypicalCapacity         10000//典型容量10000mAh
//=============================================================================
//数据结构声明
//=============================================================================
typedef struct
{
    u32 SumVolt;
    u16 AvgVolt;
    u16 MinVolt;
    u16 MaxVolt;
    u8  MinVoltCh;
    u8  MaxVoltCh;
    u16 Reserve;
} STR_CELLVOLT;

typedef struct
{
    s8 AvgTemp;
    s8 MinTemp;
    s8 MaxTemp;
    u8 MinTempCh;
    u8 MaxTempCh;
    u8 Reserve1;
    u16 Reserve2;
} STR_CELLTEMP;

typedef struct
{
    u8 year;
    u8 mon;
    u8 day;
    u8 hour;
    u8 min;
    u8 sec;
} STR_STORE_TIME;


extern u16   gVolt[CELL_NUM];
extern s8    gTemp[TEMP_NUM];
extern s8    gInternalTemp;
extern u32 	 gChargerVolt;
//extern u32 	 gRealChgVolt;

extern u8 gSoxInitCheckFlag_HisEng;
extern u8 gSoxInitCheckFlag_HisCap;

extern u8    gNomarlCharger;

extern void Get_RealData_Volt_Curr_Temp(void);

extern void Get_MOS_Temp_VOLT(void);
extern void Get_Cell_Temp_VOLT(void);

extern void DefaultParaInit(void);

extern void EigenValue_Get(void);
extern void TempValue_Get(void);
extern s8 TempSearchTab(u16 code);
//1s任务
void HisDiscEnergy_Get(void);
//1s任务
void HisDiscCapacity_Get(void);
//1s任务
void SelfDiscRate_Get(void);
//1s任务
void ExtremeStoreTime_Get(void);
//100ms任务
void ExtremeChrgTime_Get(void);
//=============================================================================
//函数名称: void DealCellTemp(s8* Temperature, u8 Length, STR_CELLTEMP* tCharact);
//输入参数: *Temperature 单通道采集电芯温度存放缓存，Length电芯温度采集通道数，
//*tCharact 温度特征信息存放缓存，包括平均温度、最低温度、最高温度、最低温度通道、
//最高温度通道
//输出参数: void
//功能描述: 由采样的电芯温度整理出的温度特征信息
//注意事项: void
//===================================================================
void DealCellTemp(s8* Temperature, u8 Length, STR_CELLTEMP* tCharact);

//=============================================================================
//函数名称: void SaveVoltToExternData(void)
//输入参数: void
//输出参数: void
//功能描述: 将特征信息保存到对外输出数据中
//注意事项: void
//=============================================================================
void SaveVoltToExternData(void);

//=============================================================================
//函数名称: void SaveTempToExternData(void)
//输入参数: void
//输出参数: void
//功能描述: 将特征温度保存到对外输出数据中
//注意事项: void
//=============================================================================
void SaveTempToExternData(void);
s32 Current_average(s32 current);
#endif
