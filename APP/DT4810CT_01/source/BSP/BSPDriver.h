//=============================================================================
//				           浙江欣动能源科技有限公司
//                          产品研发部-软件部
//-----------------------------------------------------------------------------
/**
  ******************************************************************************
  * @file  BSPDriver.h  BSPDriver.h
  * @author  Benjamin Chen
  * @brief
  ******************************************************************************
  * @attention
  *
  *
  ******************************************************************************
**/
#ifndef _BSPDRIVER_H
#define _BSPDRIVER_H

/******************************************************************************
  *
  *INCLUDE H file
	******************************************************************************
	*/
#include "BSP.h"


/******************************************************************************
  *
  *MACRO DEFINE
	******************************************************************************
	*/

//============================FLASH存储数据地址配置 Begin==========================================
#define  FLASH_APP_CHECK 	       (0x801D800)
#define  FLASH_DATA_FISRTPAGE      (0x801E000)	//配置数据第一页起始地址
#define  FLASH_DATA_SECONDPAGE     (0x801E800)	//配置数据第二页起始地址

#define  FLASH_DATA_SIZE           (2 * FLASH_PAGE_SIZE)	//配置数据大小
#define  FLASH_DATA_END	           (FLASH_BOOT_START + FLASH_DATA_SIZE)	//配置数据结束地址

#define  FLASH_APP_START           (0x8003000)
//============================FLASH存储数据地址配置 End=================================

#define GPIO_INIT_EN          ENABLE
#define RTC_INIT_EN           ENABLE
#define CAN_INIT_EN           DISABLE
#define UART_INIT_EN          ENABLE
#define I2C2_INIT_EN          DISABLE
//#define RTC_INIT_EN           ENABLE


#define I2C_MASTER_ADDR   0x30
#define I2C_SLAVE_ADDR    0xA0


#define  HWIIC_BQ769X0_CHN    I2C2


/******************************************************************************
  *
  *data extern
	******************************************************************************
	*/
//extern const tGPIOInitType  GPIOInOutInit[7];

/******************************************************************************
  *
  *function extern
	******************************************************************************
	*/
#define  BSP_GPIOResetPin(GPIOx,Pin)    GPIOx->PBC = Pin
#define  BSP_GPIOSetPin(GPIOx,Pin) 			GPIOx->PBSC = Pin

void BSP_Init(void);
void BSP_DriverDiagnose(void);

void UartDirectTx(void);
void UartDirectRx(void);

#endif


