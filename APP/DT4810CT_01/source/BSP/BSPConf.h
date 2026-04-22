/**
  ******************************************************************************
  * @file    BSPConf.h
  * @author  Benjamin Chen
  * @brief
  ******************************************************************************
  * @attention
  *
  *
  ******************************************************************************
  */
#ifndef _BSPCONF_H
#define _BSPCONF_H

#include "stm32f3xx_hal.h"
//#include "BSP.h"
//******************************************************************
//RCC configuration
#define    BSP_Oscillator

#define    BSP_HSE_State         RCC_HSE_OFF       //RCC_HSE_Config HSE Config
#define    BSP_HSI_State				 RCC_HSI_ON        //RCC_HSI_Config HSI Config

#define    BSP_LSE_State				 RCC_LSE_ON       //RCC_LSE_Config LSE Config
#define    BSP_LSI_State				 RCC_LSI_OFF      //RCC_LSI_Config LSI Config

#define    BSP_PLL_State				 RCC_PLL_ON
#define    BSP_PLL_SOURCE        RCC_PLLSOURCE_HSI//RCC_PLL_Clock_Source PLL Clock Source,[RCC_PLLSOURCE_HSI: HSI clock divided by 2]
#define    BSP_PLL_PLLMUL				 RCC_PLL_MUL16

#define    BSP_ClockType         (RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK \
																 | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2)//RCC_System_Clock_Type System Clock Type
#define    BSP_SYSCLKSource			 RCC_SYSCLKSOURCE_PLLCLK  //RCC_System_Clock_Source System Clock Source
#define    BSP_AHBCLKDivider		 RCC_SYSCLK_DIV1
#define    BSP_APB1CLKDivider		 RCC_HCLK_DIV2    //APB1CLK maximun allowed frequency is 36M
#define    BSP_APB2CLKDivider	   RCC_HCLK_DIV1    //APB2CLK maximun allowed frequency is 72M
//******************************************************************
//I2C configuration

#define   I2C1_ENABLE        1
#define   I2C1_PORT          BSP_GPIOF	            //
#define   I2C1_PIN           I2C1_PIN_PA14_PA15     //
//#define   I2C1_PIN1 //



#endif