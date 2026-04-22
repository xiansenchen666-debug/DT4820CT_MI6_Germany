//=============================================================================
//				           浙江欣动能源科技有限公司
//                          产品研发部-软件部
//-----------------------------------------------------------------------------
/**
  ******************************************************************************
  * @file    Soft_PFD.h
  * @author  Chris Tian
  * @brief
  ******************************************************************************
  * @attention   软件告警、保护、故障诊断模块
	*
  *
  ******************************************************************************
**/

#ifndef _SOFT_PFD_H_
#define _SOFT_PFD_H_
#include "CommonHead.h"

/**********软件告警**************/
void Warn_CellUV(void);
void Warn_PACK_UV(void);
void Warn_DISCOC(void);
void Warn_DISCHT(void);
void Warn_DISCLT(void);
void Warn_MOSOT(void);
void Warn_CELLOT(void);
void Warn_chargeUTAlarm(void);
void Warn_chargeOTAlarm(void);

/**********软件保护**************/
void SPFD_Protct_CellOV(void);
void SPFD_Protct_CellUV(void);
void SPFD_Protct_PackUV(void);
void SPFD_Protct_ChgOT(void);
void SPFD_Protct_ChgUT(void);
void SPFD_Protct_DISUT(void);
void SPFD_Protct_DISOT(void);
void SPFD_Protct_MOSOT(void);
void SPFD_Protct_CHGOC(void);
void SPFD_Protct_DISCOC(void);

/**********电池保护***********/
void SPFD_Fault_CellInvalid(void);
void SPFD_Fault_NoBalance(void);
void SPFD_Fault_ChgMOSInvalid(void);
void SPFD_Fault_DischgMOSInvalid(void);
void SPFD_Fault_VoltDisconnect(void);
void SPFD_Fault_TempDisconnect(void);
void SPFD_Fault_MOSTempDisconnect(void);

extern u8 sCntDOCRls;

#endif


