/**
  ******************************************************************************
  * @file    BSP.h
  * @author  Benjamin Chen
  * @brief
  ******************************************************************************
  * @attention
  *
  *
  ******************************************************************************
  */
#ifndef _BSP_H
#define _BSP_H

#include "stdio.h"
#include "general.h"


/******************************************************************************
  *
  *MACRO DEFINE
  ******************************************************************************
  */
typedef enum
{
    BSP_OK      	=0x0,
    BSP_ERROR   	=0x1,
    BSP_BUSY      =0x2,
    BSP_TIMEOUT   =0x3

} BSP_StatusTypeDef;

typedef struct
{
    u8 NVIC_IRQChn; /*!< Specifies the IRQ channel to be enabled or disabled.
                                  This parameter can be a value of @ref IRQn_Type
                                  (For the complete n32l40x Devices IRQ Channels list, please
                                   refer to n32l40x.h file) */
    u8 NVIC_IRQChnPriority; /*!< Specifies the pre-emption priority for the IRQ channel
                                                specified in NVIC_IRQChannel. This parameter can be a value
                                                between 0 and 15 as described in the table @ref NVIC_Priority_Table */
    u8 NVIC_IRQChnSubPriority; /*!< Specifies the subpriority level for the IRQ channel specified
                                             in NVIC_IRQChannel. This parameter can be a value
                                             between 0 and 15 as described in the table @ref NVIC_Priority_Table */
} BSP_NVIC_InitTypeDef;

extern void BSP_NVICInit(const BSP_NVIC_InitTypeDef  NVIC_InitType);

#include "BSPIWDG.h"
#include "BSPRCC.h"
#include "BSPRTC.h"
#include "BSPGPIO.h"
#include "BSPI2C.h"
#include "BSPUart.h"
#include "BSPFlash.h"
//#include "BSPADC.h"


#endif
