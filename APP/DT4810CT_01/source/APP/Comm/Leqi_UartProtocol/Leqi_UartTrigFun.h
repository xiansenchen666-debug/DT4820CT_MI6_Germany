//=============================================================================
//				           浙江欣动能源科技有限公司
//                          产品研发部-软件部		     
//-----------------------------------------------------------------------------
/********************************************************************************
* @file    Leqi_UartTrigFun.h
* @author  Benjamin Chen
* @brief   
******************************************************************************
* @attention
*
*
*******************************************************************************/
#ifndef  __LEQIUARTTRIGFUN_H
#define  __LEQIUARTTRIGFUN_H
#include "CommonHead.h"

void LQ_GetSysState(u8* pParameterOut,u8* outLen);
void LQ_GetCellVolt(u8* pParameterOut,u8* outLen);
void LQ_GetTemp(u8* pParameterOut,u8* outLen);
void LQ_GetBatInfo(u8* pParameterOut,u8* outLen);
void LQ_GetBatAlarmPrt(u8* pParameterOut,u8* outLen);
void LQ_GetDesignInfo(u8* pParameterOut,u8* outLen);
void LQ_GetSOPInfo(u8* pParameterOut,u8* outLen);
extern void EU_Value_Rest_Handle(void);

#endif


