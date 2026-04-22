//=============================================================================
//				           浙江欣动能源科技有限公司
//                          产品研发部-软件部
//-----------------------------------------------------------------------------
/********************************************************************************
* @file    BSP.c
* @author  Benjamin Chen
* @brief   general function
******************************************************************************
* @attention
*
*
*******************************************************************************/
#include "main.h"
#include "BSP.h"


//******************************************************************************
//name: void BSP_NVICInit(const BSP_NVIC_InitTypeDef  NVIC_InitType)
//function:
//input:
//output:
//author:
//caution:
//******************************************************************************
void BSP_NVICInit(const BSP_NVIC_InitTypeDef  NVIC_BSPType)
{
    NVIC_InitType  NVIC_InitStructure;

    /* Enable the USARTz Interrupt */
    NVIC_InitStructure.NVIC_IRQChannel                   = NVIC_BSPType.NVIC_IRQChn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = NVIC_BSPType.NVIC_IRQChnPriority;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = NVIC_BSPType.NVIC_IRQChnSubPriority;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}
