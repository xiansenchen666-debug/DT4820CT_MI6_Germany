/*****************************************************************************
 * Copyright (c) 2019, Nations Technologies Inc.
 *
 * All rights reserved.
 * ****************************************************************************
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * - Redistributions of source code must retain the above copyright notice,
 * this list of conditions and the disclaimer below.
 *
 * Nations' name may not be used to endorse or promote products derived from
 * this software without specific prior written permission.
 *
 * DISCLAIMER: THIS SOFTWARE IS PROVIDED BY NATIONS "AS IS" AND ANY EXPRESS OR
 * IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
 * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NON-INFRINGEMENT ARE
 * DISCLAIMED. IN NO EVENT SHALL NATIONS BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA,
 * OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
 * LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
 * NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 * ****************************************************************************/

/**
 * @file n32l40x_it.c
 * @author Nations
 * @version v1.0.0
 *
 * @copyright Copyright (c) 2019, Nations Technologies Inc. All rights reserved.
 */
#include "n32l40x_it.h"
#include "main.h"
#include "COS.h"
#include "BSPDriver.h"
#include "SSM.h"
#include "PortCheck.h"
#include "msp_hwi2c.h"
#include "TimeTask.h"
/** @addtogroup N32L40X_StdPeriph_Template
 * @{
 */

/******************************************************************************/
/*            Cortex-M4 Processor Exceptions Handlers                         */
/******************************************************************************/

/**
 * @brief  This function handles NMI exception.
 */
void NMI_Handler(void)
{
}

/**
 * @brief  This function handles Hard Fault exception.
 */
void HardFault_Handler(void)
{
    /* Go to infinite loop when Hard Fault exception occurs */
    while (1)
    {
    }
}

/**
 * @brief  This function handles Memory Manage exception.
 */
void MemManage_Handler(void)
{
    /* Go to infinite loop when Memory Manage exception occurs */
    while (1)
    {
    }
}

/**
 * @brief  This function handles Bus Fault exception.
 */
void BusFault_Handler(void)
{
    /* Go to infinite loop when Bus Fault exception occurs */
    while (1)
    {
    }
}

/**
 * @brief  This function handles Usage Fault exception.
 */
void UsageFault_Handler(void)
{
    /* Go to infinite loop when Usage Fault exception occurs */
    while (1)
    {
    }
}

/**
 * @brief  This function handles SVCall exception.
 */
void SVC_Handler(void)
{
}

/**
 * @brief  This function handles Debug Monitor exception.
 */
void DebugMon_Handler(void)
{
}

/**
 * @brief  This function handles SysTick Handler.
 */
void SysTick_Handler(void)
{
//	static uint16_t sTickingCounter_10Ms = 0;
//	static uint16_t sTickingCounter_100Ms = 0;
//	static uint16_t sTickingCounter_1S = 0;

	CosRefur();
	
}

/******************************************************************************/
/*                 N32L40X Peripherals Interrupt Handlers                     */
/*  Add here the Interrupt Handler for the used peripheral(s) (PPP), for the  */
/*  available peripheral interrupt handler's name please refer to the startup */
/*  file (startup_n32l40x.s).                                                 */
/******************************************************************************/

/**
 * @brief  This function handles PPP interrupt request.
 */
/*void PPP_IRQHandler(void)
{
}*/

/**
 * @}
 */

///**
// * @brief  This function handles USART2 global interrupt request.
// */

///**
// * @brief  This function handles DMA CHN4 global interrupt request.
// */

/**
 * @brief  This function handles USART2 global interrupt request.
 */
 

 
 void I2C2_EV_IRQHandler(void)
{
	if(gI2C2.I2C_EV_irqHandle != NULL)
	{
		gI2C2.I2C_EV_irqHandle(&gI2C2);
	}
	else
	{
		MSP_I2CDeInit(gI2C2.initStruct);
	}

}
void I2C2_ER_IRQHandler(void)
{
	if(gI2C2.I2C_ER_irqHandle != NULL)
	{
		gI2C2.I2C_ER_irqHandle(&gI2C2);
	}
	else
	{
		MSP_I2CDeInit(gI2C2.initStruct);
	}
}
void USART1_IRQHandler(void)
{
  //UART1_DMACircularIdleIsr();  
  UART1_DMAIdleIsr();
}
/**
 * @brief  This function handles DMA CHN4 global interrupt request.
 */
void DMA_Channel7_IRQHandler(void)
{
  DMA_UART1_IRQHandler();
}

void RTC_WKUP_IRQHandler(void)
{
   BSP_RTCIsr();
}

void EXTI0_IRQHandler(void)
{
	if (RESET != EXTI_GetITStatus(EXTI_LINE0))
    {
            EXTI_ClrITPendBit(EXTI_LINE0);
    }
}
void EXTI4_IRQHandler(void)
{
	if (RESET != EXTI_GetITStatus(EXTI_LINE4))
    {
		EXTI_ClrITPendBit(EXTI_LINE4);
    }
}

//void EXTI2_IRQHandler(void)
//{
//    /*PB2 电流唤醒*/
//    if(RESET != EXTI_GetITStatus(EXTI_LINE2))
//    {
//        if(CONNECT == AFE_DET)
//        {
//          gAFEInterrupt = ACTIVE;
//        }
//    } 
//    EXTI_ClrITPendBit(EXTI_LINE2);
//}

void EXTI9_5_IRQHandler(void)
{

	/*PB7 通讯信号*/
	if(RESET != EXTI_GetITStatus(EXTI_LINE7))
	{
		gComInterrupt ++;
        if( gComInterrupt >=10)  
		{
            gComInterrupt =10;
            BSP_Uart_IO_EXTI_Config();                 //关闭IO下降沿中断      
		}
	}

	/*PA8 DET信号 */
    if (RESET != EXTI_GetITStatus(EXTI_LINE8))
    {
        
		gDetInterrupt = ACTIVE;

    }
	
	/*PB9 充电器信号*/
	if (RESET != EXTI_GetITStatus(EXTI_LINE9))
    {
    gChrgInterrupt = ACTIVE;
//		gChrgerCheckFlag = ACTIVE;
//		gChrgerPreventMos = ACTIVE;
    }
        EXTI_ClrITPendBit(EXTI_LINE7);
		EXTI_ClrITPendBit(EXTI_LINE8);
		EXTI_ClrITPendBit(EXTI_LINE9);
}



/**
 * @brief  This function handles DMA CHN4 global interrupt request.
 */
//void EXTI15_10_IRQHandler(void)
//{
//}
