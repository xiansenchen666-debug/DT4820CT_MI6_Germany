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
#ifndef __PROJECTCONFIGERROR_H
#define __PROJECTCONFIGERROR_H

#include "CommonHead.h"

//32PIN MCU没有的GPIO
#define ERROR_PB_EN_32PIN   BSP_PB2_EN || BSP_PB8_EN || BSP_PB9_EN || BSP_PB10_EN || BSP_PB11_EN || BSP_PB12_EN \
                            || BSP_PB13_EN || BSP_PB14_EN || BSP_PB15_EN
                            
#define ERROR_PC_EN_32PIN   BSP_PC0_EN || BSP_PC1_EN || BSP_PC2_EN || BSP_PC3_EN || BSP_PC4_EN || BSP_PC5_EN \
                            || BSP_PC6_EN || BSP_PC7_EN || BSP_PC8_EN || BSP_PC9_EN || BSP_PC10_EN || BSP_PC11_EN \
                            || BSP_PC12_EN || BSP_PC13_EN || BSP_PC14_EN || BSP_PC15_EN

#define ERROR_PD_EN_32PIN   BSP_PD1_EN ||BSP_PD2_EN || BSP_PD3_EN || BSP_PD4_EN || BSP_PD5_EN || BSP_PD6_EN || BSP_PD7_EN \
                            || BSP_PD8_EN || BSP_PD9_EN || BSP_PD10_EN || BSP_PD11_EN || BSP_PD12_EN || BSP_PD13_EN

//48PIN MCU没有的GPIO
#define ERROR_PC_EN_48PIN   BSP_PC0_EN || BSP_PC1_EN || BSP_PC2_EN || BSP_PC3_EN || BSP_PC4_EN || BSP_PC5_EN \
                            || BSP_PC6_EN || BSP_PC7_EN || BSP_PC8_EN || BSP_PC9_EN || BSP_PC10_EN || BSP_PC11_EN \
                            || BSP_PC12_EN
                            
#define ERROR_PD_EN_48PIN   BSP_PD1_EN ||BSP_PD2_EN || BSP_PD3_EN || BSP_PD4_EN || BSP_PD5_EN || BSP_PD6_EN || BSP_PD7_EN \
                            || BSP_PD8_EN || BSP_PD9_EN || BSP_PD10_EN || BSP_PD11_EN || BSP_PD12_EN || BSP_PD13_EN
//64PIN MCU没有的GPIO
#define ERROR_PD_EN_64PIN   BSP_PD1_EN || BSP_PD3_EN || BSP_PD4_EN || BSP_PD5_EN || BSP_PD6_EN || BSP_PD7_EN \
                            || BSP_PD8_EN || BSP_PD9_EN || BSP_PD10_EN || BSP_PD11_EN || BSP_PD12_EN || BSP_PD13_EN


//===================配置故障判断=====================================================================================

#if BSP_CHIP_TYPE == 2

#if BSP_GPIOD_EN 
#if ERROR_PD_EN_64PIN    
#error GPIO PIN EN ERROR!!!
#endif
#endif

#endif /*BSP_CHIP_TYPE == 2*/

#if BSP_CHIP_TYPE == 1

#if BSP_GPIOC_EN
#if ERROR_PC_EN_48PIN
#error GPIO PIN EN ERROR!!!
#endif
#endif 

#if BSP_GPIOD_EN
#if ERROR_PD_EN_48PIN
#error GPIO PIN EN ERROR!!!
#endif
#endif 

#endif /*BSP_CHIP_TYPE == 1*/

#if BSP_CHIP_TYPE == 0

#if BSP_GPIOB_EN
#if ERROR_PB_EN_32PIN
#error GPIO PIN EN ERROR!!!
#endif
#endif

#if BSP_GPIOC_EN
#if ERROR_PC_EN_32PIN
#error GPIO PIN EN ERROR!!!
#endif
#endif

#if BSP_GPIOD_EN
#if ERROR_PD_EN_32PIN
#error GPIO PIN EN ERROR!!!
#endif
#endif

#endif /*BSP_CHIP_TYPE == 0*/

#endif //__PROJECTCONFIGERROR_H

