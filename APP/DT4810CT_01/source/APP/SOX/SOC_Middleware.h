#ifndef SOC_MIDDLEWARE_H
#define SOC_MIDDLEWARE_H

#include <stdint.h>
#include "n32l40x.h"
/*
* ???????
*/

#define CNT_FULL_FLAG_RLS		20

#pragma pack(1)     //
typedef struct
{
    uint32_t 	HisChgSumCap;
    uint32_t 	HisDisChgSumCap;
    uint32_t  HisSumCycNum;
    uint32_t  CycNum_FCC;
    uint16_t 	delta_tsoc_Cyc;
    uint16_t 	soh_FCC;
    uint16_t 	soh_FCC_Coefficient;
    uint16_t 	chkSum;
} tNVM_SOXType;
#pragma pack()

extern unsigned char gSocWakeCalcFinish;

extern unsigned int gRelaxTime;

extern u8 gStoreFlag;

/*
* 全局信号（标定量）声明
*/
//extern int32_T Get_S32_gPackBSOC(void);

/*
* 输入信号声明
*/
//extern uint8_T Get_Vsx_NVMsocbusChk_fail(void);


/*
* 输出信号声明
*/
//extern void Set_Vsx_gSOCInitCalcStartFlag(uint8_T);


//=============================================================================================
//函数名称	: void SocWakeCalcTask(void)
//输入参数	: void
//输出参数	: void
//函数功能	: SOC唤醒计算任务
//注意事项	: 100ms任务
//=============================================================================================
void SocWakeCalcTask(void);

//==============================================================================
//函数名称: void SOC_WriteEEPare(void)
//输入参数: void
//输出参数: void
//功能描述: 将参数写入EEPROM
//注意事项:
//==============================================================================
void SOC_WriteEEPareTask(void);
//=============================================================================================
//函数名称	: void DreamCalcSOCPara(void)
//输入参数	: void
//输出参数	: void
//函数功能	: 客户校准SOC标定参数
//注意事项	: 100ms任务
//=============================================================================================
void DreamCalcSOCPara(void);
//=============================================================================================
//函数名称	: void CalcSOCPara(void)
//输入参数	: void
//输出参数	: void
//函数功能	: 校准SOC标定参数
//注意事项	: 100ms任务
//=============================================================================================
void CalcSOCPara(void);

//==============================================================================
//函数名称: void SOC_Integral_task(void)
//输入参数: void
//输出参数: void
//功能描述: SOC积分任务，timer1 10ms执行
//注意事项:
//==============================================================================
void SOC_Integral_task(void);

void SocMidTask_SetUpCrctCMD(void);
void SocMidTask_ClearUpCrct_CMD(void);
void SocMidTask_SetLowCrct_CMD(void);
void SocMidTask_ClearLowCrct_CMD(void);

void SocMidTask_FullFlag_1s(void);

void SocMidTask_UpdataRelaxTime_1s(void);

void SocMid_setBSOC(s32 tempBSOC);
void SocMid_setTSOC(unsigned short tempTSOC);

void InitSocPackInfo(void);

#endif
