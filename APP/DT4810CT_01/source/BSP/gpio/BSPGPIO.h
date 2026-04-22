/**
******************************************************************************
* @file    BSPGPIO.h
* @author  Benjamin Chen
* @brief   
******************************************************************************
* @attention
*
*
******************************************************************************
*/
#ifndef _BSPGPIO_H
#define _BSPGPIO_H

#include "n32l40x.h"

/******************************************************************************
* @attention
*
*
*******************************************************************************/

#pragma pack(1)

typedef struct
{
	GPIO_Module* GPIOx;
	u16 pin;
	GPIO_PuPdType GPIO_Pull;
	GPIO_ModeType GPIO_Mode;
	Bit_OperateType BitCmd;
	uint32_t GPIO_Alternate;
	GPIO_SpeedType GPIO_Slew_Rate;
	u8 NVIC_IRQChn;
	u8 NVIC_IRQPrio;
	u8 NVIC_IRQSubPrio;
	
}tGPIOInitType;



#pragma pack()

extern void BSP_GPIOInit(void);
extern void BSP_setAllGPIOAnaInput(void);
extern void BSP_SetGPIODir(GPIO_Module* GPIOx,u8 pin, GPIO_PuPdType GPIO_Pull,GPIO_ModeType GPIO_Mode);
extern void BSP_gpioInOutInit(const tGPIOInitType* BSPGPIOInit,u8 len);

#endif




