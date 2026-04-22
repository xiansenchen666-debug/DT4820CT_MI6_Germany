#include "BSPPWR.h"
#include "n32l40x_pwr.h"



//==============================================================================
//函数名称: void Power_Monitoring_Init(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 电源监测
//注意事项:   
//==============================================================================
void Power_Monitoring_Init(void)
{
    /* Configure EXTI Line to generate an interrupt on falling edge */
    EXTI_InitType EXTI_InitStructure;
    
    /* NVIC configuration */
    NVIC_InitType NVIC_InitStructure;

    /* Configure EXTI Line16(PVD Output) to generate an interrupt on rising and
       falling edges */
    EXTI_ClrITPendBit(EXTI_LINE16);
    EXTI_InitStructure.EXTI_Line    = EXTI_LINE16;
    EXTI_InitStructure.EXTI_Mode    = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising_Falling;
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_InitPeripheral(&EXTI_InitStructure);
    
//    /* Configure one bit for preemption priority */
//    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);

    /* Enable the PVD Interrupt */
    NVIC_InitStructure.NVIC_IRQChannel                   = PVD_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    /* Configure the PVD Level to 2.7V */
    PWR_PVDLevelConfig(PWR_PVDLEVEL_2V7);

    /* Enable the PVD Output */
    PWR_PvdEnable(ENABLE);
}

