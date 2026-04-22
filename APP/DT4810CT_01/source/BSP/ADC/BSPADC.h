//==============================================================================
//				            浙江欣动能源科技有限公司
//                               产品研发部-软件部
//------------------------------------------------------------------------------
//文件名称:
//文件标识:
//摘要:
//------------------------------------------------------------------------------
//当前版本:
//作者:
//完成日期:
//------------------------------------------------------------------------------
//取代版本:
//原作者:
//完成日期:
//==============================================================================

#ifndef __BSPADC_H_
#define __BSPADC_H_

//=============================================================================================
//包含头文件
//=============================================================================================
#include "CommonHead.h"

// <<< Use Configuration Wizard in Context Menu >>>\n
//===================ADC模块开始========================================
//说明：N32L40x只有1路ADC无0、17、18通道================================
// <h> ADC模块 
// <e> BSP_ADC_EN - ADC模块使能，功能：
#ifndef BSP_ADC_EN
#define BSP_ADC_EN 1
#endif

// <o> BSP_ADC_DMA_HCLK - ADC_HCLK分频系数，涉及功耗，所以预留，待实际测试
// <0=> Default /1
// <1=> /2
// <2=> /4
// <3=> /6
// <4=> /8
// <5=> /10
// <6=> /12
// <7=> /16
// <8=> /32
#ifndef BSP_ADC_DMA_HCLK
#define BSP_ADC_DMA_HCLK 2
#endif

// <o> BSP_ADC_DMA_CHANNEL - ADC_DMA通道
// <0=> Default DMA_CH1
// <1=> DMA_CH2
// <2=> DMA_CH3
// <3=> DMA_CH4
// <4=> DMA_CH5
// <5=> DMA_CH6
// <6=> DMA_CH7
// <7=> DMA_CH8
#ifndef BSP_ADC_DMA_CHANNEL
#define BSP_ADC_DMA_CHANNEL 2
#endif

// <e> BSP_ADC_IN1_EN - 通道1(PA0)使能，功能：
#ifndef BSP_ADC_IN1_EN
#define BSP_ADC_IN1_EN 0
#endif
// </e>
// <e> BSP_ADC_IN2_EN - 通道2(PA1)使能，功能：
#ifndef BSP_ADC_IN2_EN
#define BSP_ADC_IN2_EN 1
#endif
// </e>
// <e> BSP_ADC_IN3_EN - 通道3(PA2)使能，功能：
#ifndef BSP_ADC_IN3_EN
#define BSP_ADC_IN3_EN 0
#endif
// </e>
// <e> BSP_ADC_IN4_EN - 通道4(PA3)使能，功能：
#ifndef BSP_ADC_IN4_EN
#define BSP_ADC_IN4_EN 0
#endif
// </e>
// <e> BSP_ADC_IN5_EN - 通道5(PA4)使能，功能：
#ifndef BSP_ADC_IN5_EN
#define BSP_ADC_IN5_EN 0
#endif
// </e>
// <e> BSP_ADC_IN6_EN - 通道6(PA5)使能，功能：
#ifndef BSP_ADC_IN6_EN
#define BSP_ADC_IN6_EN 0
#endif
// </e>
// <e> BSP_ADC_IN7_EN - 通道7(PA6)使能，功能：
#ifndef BSP_ADC_IN7_EN
#define BSP_ADC_IN7_EN 0
#endif
// </e>
// <e> BSP_ADC_IN8_EN - 通道8(PA7)使能，功能：
#ifndef BSP_ADC_IN8_EN
#define BSP_ADC_IN8_EN 0
#endif
// </e>
// <e> BSP_ADC_IN9_EN - 通道9(PB0)使能，功能：
#ifndef BSP_ADC_IN9_EN
#define BSP_ADC_IN9_EN 1
#endif
// </e>
// <e> BSP_ADC_IN10_EN - 通道10(PB1)使能，功能：
#ifndef BSP_ADC_IN10_EN
#define BSP_ADC_IN10_EN 0
#endif
// </e>
// <e> BSP_ADC_IN11_EN - 通道11(PC0)使能，功能：
#ifndef BSP_ADC_IN11_EN
#define BSP_ADC_IN11_EN 0
#endif
// </e>
// <e> BSP_ADC_IN12_EN - 通道12(PC1)使能，功能：
#ifndef BSP_ADC_IN12_EN
#define BSP_ADC_IN12_EN 0
#endif
// </e>
// <e> BSP_ADC_IN13_EN - 通道13(PC2)使能，功能：
#ifndef BSP_ADC_IN13_EN
#define BSP_ADC_IN13_EN 0
#endif
// </e>
// <e> BSP_ADC_IN14_EN - 通道14(PC3)使能，功能：
#ifndef BSP_ADC_IN14_EN
#define BSP_ADC_IN14_EN 0
#endif
// </e>
// <e> BSP_ADC_IN15_EN - 通道15(PC4)使能，功能：
#ifndef BSP_ADC_IN15_EN
#define BSP_ADC_IN15_EN 0
#endif
// </e>
// <e> BSP_ADC_IN16_EN - 通道16(PC5)使能，功能：
#ifndef BSP_ADC_IN16_EN
#define BSP_ADC_IN16_EN 0
#endif
// </e>
// </e>
// </h>
//===================ADC模块结束========================================
// <<< end of configuration section >>>



//=============================================================================================
//宏参数设定
//=============================================================================================
#define NUM_ADC     BSP_ADC_IN1_EN + BSP_ADC_IN2_EN + BSP_ADC_IN3_EN + BSP_ADC_IN4_EN \
                    + BSP_ADC_IN5_EN + BSP_ADC_IN6_EN + BSP_ADC_IN7_EN + BSP_ADC_IN8_EN \
                    + BSP_ADC_IN9_EN + BSP_ADC_IN10_EN + BSP_ADC_IN11_EN + BSP_ADC_IN12_EN \
                    + BSP_ADC_IN13_EN + BSP_ADC_IN14_EN + BSP_ADC_IN15_EN + BSP_ADC_IN16_EN

#if BSP_ADC_IN1_EN | BSP_ADC_IN2_EN | BSP_ADC_IN3_EN | BSP_ADC_IN4_EN \
    | BSP_ADC_IN5_EN | BSP_ADC_IN6_EN | BSP_ADC_IN7_EN | BSP_ADC_IN8_EN
    #define ADC_GPIOA_EN 1
#endif
#if BSP_ADC_IN9_EN | BSP_ADC_IN10_EN
    #define ADC_GPIOB_EN 1
#endif
#if (BSP_ADC_IN11_EN | BSP_ADC_IN12_EN | BSP_ADC_IN13_EN | BSP_ADC_IN14_EN \
    | BSP_ADC_IN15_EN | BSP_ADC_IN16_EN)
    #define ADC_GPIOC_EN 1
#endif

#if BSP_ADC_DMA_CHANNEL == 0
    #define ADC_DMA_CH DMA_CH1
#elif BSP_ADC_DMA_CHANNEL == 1
    #define ADC_DMA_CH DMA_CH2
#elif BSP_ADC_DMA_CHANNEL == 2
    #define ADC_DMA_CH DMA_CH3
#elif BSP_ADC_DMA_CHANNEL == 3
    #define ADC_DMA_CH DMA_CH4
#elif BSP_ADC_DMA_CHANNEL == 4
    #define ADC_DMA_CH DMA_CH5
#elif BSP_ADC_DMA_CHANNEL == 5
    #define ADC_DMA_CH DMA_CH6
#elif BSP_ADC_DMA_CHANNEL == 6
    #define ADC_DMA_CH DMA_CH7
#elif BSP_ADC_DMA_CHANNEL == 7
    #define ADC_DMA_CH DMA_CH8
#else
    #error ADC DMA_CH ERROR!!!
#endif

#define PRES_VOLTAGE_ADC_CHANNEL 0   
#define PRES_VOLTAGE_ADC1_CHANNEL 1  
//=============================================================================================
//定义数据类型
//=============================================================================================
typedef struct
{
    GPIO_Module*    gpio;									
    u16             pin;				
    u8              channel;			
}t_ADCInitType;
//=============================================================================================
//全局变量定义
//=============================================================================================
extern u8 sADCWorkState;

//=============================================================================================
//声明接口函数
//=============================================================================================
//=============================================================================================
//函数名称	: 
//输入参数	: 
//输出参数	: 
//函数功能	: 
//注意事项	: 
//=============================================================================================
void ADC_DMA_Init(void);

//=============================================================================================
//函数名称	: 
//输入参数	: 
//输出参数	: 
//函数功能	: 
//注意事项	: 
//=============================================================================================
u8 ADC_DMA_Start(void);

//=============================================================================================
//函数名称	: 
//输入参数	: 
//输出参数	: 
//函数功能	: 
//注意事项	: 
//=============================================================================================
u16 ADC_DMA_GetSampleData(u8 index);

u8 ADC_DMA_DeInit(void);

uint8_t GetADCWorkState(void);

#endif		

