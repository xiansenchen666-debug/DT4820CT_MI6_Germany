//==============================================================================
//			                 欣旺达电子股份有限公司
//                               研发中心软件部
//------------------------------------------------------------------------------
//文件名称: SOPInterface.h
//文件标识:
//摘要    : SOP模块接口
//------------------------------------------------------------------------------
//当前版本: V1.0
//作者    : 
//完成日期:
//------------------------------------------------------------------------------
//取代版本:
//原作者  :
//完成日期:
//==============================================================================
#ifndef __SOPINTERFACE_H
#define __SOPINTERFACE_H

//=============================================================================
//包含的头文件
//=============================================================================
#include "CommonHead.h"

#define DEF_SOPSWITCH_UP_COE     10
#define DEF_SOPSWITCH_DOWN_COE   3
//=============================================================================
//数据结构声明
//=============================================================================
#pragma pack(1)
typedef struct	//SOP输入信号
{
    s16 Vsx_Tmax;           //单体温度最大值，0.1℃
    s16 Vsx_Tmin;           //单体温度最小值，0.1℃
//    u16 Sxx_tsoc_disp;      //输出显示的TSOC，%%
//    u8 Vbx_dschgLimit0_req; //放电电流限制到0标志
    u8 Vbx_regenLimit0_req; //充电/回馈电流限制到0标志
    s32 Vxx_pack_current;   //电池包电流，mA
    u8 Vbx_chgerIn;         //充电器充电标志
    u16 Vxx_cell_v_max;     //单体电压最大值，mV
    u16 Vxx_cell_v_min;     //单体电压最小值，mV
    u16 Vxx_pack_soh_disp;  //Pack_SOH_disp，%%
//    u32 Vxx_sleepTime;      //电池包进入休眠的时长，单位：s
    u16 Vxx_chgCV;          //充电器充电时Vmax恒压点，mV
}t_SOPInputDataTypeDef;

typedef struct	//SOP输出信号
{
//    u16 Vxx_dschgLimt_I;		//放电电流限制值,单位：0.1A
    u16 Vxx_regenLimt_I;		//回馈电流限制值，单位：0.1A
//    u16 Vxx_ChgCurPrt_Thr;      //回馈电流保护阈值，单位：0.1A
}t_SOPOutputDataTypeDef;

typedef struct	//SOP调试信号
{
//    s32 S32_consQ;	            //Qr 恒流转脉冲积分值，As
//    s32 S32_peakQL;             //Q_L 脉冲转恒流积分值，As
//    s32 S32_peakQM;             //Q_M 脉冲转恒流积分值，As
//    s32 S32_peakQH;             //Q_H 脉冲转恒流积分值，As
//    s16 Vxx_discMapPeak;        //放电最大峰值电流，0.1A
//    s16 Vxx_discMapCons;        //放电最大恒流电流，0.1A
    s16 Vxx_chgerMap;           //允许充电器充电最大电流，0.1A
//    s16 Vxx_chgMapCons;         //充电最大恒流电流，0.1A
//    s16 Vxx_chgMapPeak;         //充电最大峰值电流，0.1A
}t_SOPInnerDataTypeDef;

#pragma pack()

//=============================================================================
//宏定义
//=============================================================================
#define  DEF_AH_STEP					(uint16_T)100     /* 积分时间步长(unit:ms) */
//=============================================================================
//全局变量声明
//=============================================================================
extern t_SOPInputDataTypeDef tSOPInputData;
extern t_SOPOutputDataTypeDef tSOPOutputData;
extern t_SOPInnerDataTypeDef tSOPInnerData;

//=============================================================================
//接口函数声明
//=============================================================================
//输入参数
//s16 Get_Sxx_pack_bsoc(void);
s16 Get_Vsx_Tmax(void);
s16 Get_Vsx_Tmin(void);
//u16 Get_Sxx_tsoc_disp(void);
//u8 Get_Vbx_dschgLimit0_req(void);
u8 Get_Vbx_regenLimit0_req(void);
//u16 Get_Vxx_dschgLimt_I(void);
u16 Get_Vxx_regenLimt_I(void);
//u8 Get_Vbx_chgerIn(void);
u16 Get_Vxx_pack_soh_disp(void);
//u32 Get_Vxx_sleepTime(void);
u16 Get_Vxx_chgCV(void);

//输出参数
//void Set_Vxx_dschgLimt_I(u16 arg_Vxx_dschgLimt_I);
void Set_Vxx_regenLimt_I(u16 arg_Vxx_regenLimt_I);
//void Set_Vxx_ChgCurPrt_Thr(u16 arg_Vxx_ChgCurPrt_Thr);

//调试用参数
//s32 Get_S32_consQ(void);
//void Set_S32_consQ(s32 arg_S32_consQ);
//s32 Get_S32_peakQL(void);
//void Set_S32_peakQL(s32 arg_S32_peakQL);
//s32 Get_S32_peakQM(void);
//void Set_S32_peakQM(s32 arg_S32_peakQM);
//s32 Get_S32_peakQH(void);
//void Set_S32_peakQH(s32 arg_S32_peakQH);
//s16 Get_Vxx_discMapPeak(void);
//void Set_Vxx_discMapPeak(s16 arg_Vxx_discMapPeak);
//s16 Get_Vxx_discMapCons(void);
//void Set_Vxx_discMapCons(s16 arg_Vxx_discMapCons);
s16 Get_Vxx_chgerMap(void);
void Set_Vxx_chgerMap(s16 arg_Vxx_chgerMap);
//s16 Get_Vxx_chgMapCons(void);
//void Set_Vxx_chgMapCons(s16 arg_Vxx_chgMapCons);
//s16 Get_Vxx_chgMapPeak(void);
//void Set_Vxx_chgMapPeak(s16 arg_Vxx_chgMapPeak);


#endif 
