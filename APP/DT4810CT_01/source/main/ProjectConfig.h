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
#ifndef __PROJECTCONFIG_H
#define __PROJECTCONFIG_H


// <<< Use Configuration Wizard in Context Menu >>>\n
#ifdef USE_APP_CONFIG
#include "app_config.h"
#endif

//====================芯片封装选择======================================
// <h> 封装选择 
// <o> BSP_CHIP_TYPE  - 芯片封装类型
// <0=> 32-PIN
// <1=> Default 48-PIN
// <2=> 64-PIN
// <3=> 80-PIN
#ifndef BSP_CHIP_TYPE
#define BSP_CHIP_TYPE 1
#endif
// </h> 
//===================芯片封装选择=======================================

//====================时钟模块开始======================================
// <h> 时钟模块 
// <e> BSP_RCC_EN - 时钟模块使能
#ifndef BSP_RCC_EN
#define BSP_RCC_EN 1
#endif

// <o> BSP_RCC_OSC_TYPE  - 时钟源，晶振类型
// <0=> Default 内部晶振
// <1=> 外部晶振
#ifndef BSP_RCC_OSC_TYPE
#define BSP_RCC_OSC_TYPE 0
#endif

// <o> BSP_RCC_OSC_FREQ  - 外部晶振频率选择,选用内部晶振时无效
// <0=> Default 8M
// <1=> 16M 
// <2=> 32M 
#ifndef BSP_RCC_OSC_FREQ
#define BSP_RCC_OSC_FREQ 0
#endif

// <o> BSP_RCC_BUS_FREQ  - 总线频率设置
// <0=> Default 8M
// <1=> 16M
// <2=> 32M
// <3=> 48M
#ifndef BSP_RCC_BUS_FREQ
#define BSP_RCC_BUS_FREQ 2
#endif

// </e>
// </h> 
//===================时钟模块结束=======================================


//===================GPIO模块开始=======================================
//说明：1、只用于输入/输出/中断，不做其他外设的IO配置===================
//======2、GPIO模式中未使用上升沿、下降沿、双边沿事件模式===============
//======================================================================
// <h> GPIO模块 

//----------------------------------------------------------------------
//------------------------------GPIOA开始-------------------------------
// <e> BSP_GPIOA_EN - GPIOA使能

#ifndef BSP_GPIOA_EN
#define BSP_GPIOA_EN 1
#endif
//**********************************************************************
//*******************************PA0************************************
// <e> BSP_PA0_EN - PA0使能：功能
#ifndef BSP_PA0_EN
#define BSP_PA0_EN 0
#endif
// <o> BSP_PA0_PULL  - PA0上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PA0_PULL
#define BSP_PA0_PULL 1
#endif
// <o> BSP_PA0_MODE  - PA0模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PA0_MODE
#define BSP_PA0_MODE 2
#endif
// <o> BSP_PA0_INITSTA  - PA0初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PA0_INITSTA
#define BSP_PA0_INITSTA 1
#endif
// <o> BSP_PA0_AF  - PA0复用口
// <0=> Default AF0
#ifndef BSP_PA0_AF
#define BSP_PA0_AF 0
#endif
// <o> BSP_PA0_SPEED  - PA0速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PA0_SPEED
#define BSP_PA0_SPEED 0
#endif
// <o> BSP_PA0_PP  - PA0抢占优先级
// <0=> Default 0
#ifndef BSP_PA0_PP
#define BSP_PA0_PP 0
#endif
// <o> BSP_PA0_SP  - PA0子优先级
// <0=> Default 0
#ifndef BSP_PA0_SP
#define BSP_PA0_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PA1************************************
// <e> BSP_PA1_EN - PA1使能：功能
#ifndef BSP_PA1_EN
#define BSP_PA1_EN 0
#endif

// <o> BSP_PA1_PULL  - PA1上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PA1_PULL
#define BSP_PA1_PULL 1
#endif

// <o> BSP_PA1_MODE  - PA1模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PA1_MODE
#define BSP_PA1_MODE 2
#endif

// <o> BSP_PA1_INITSTA  - PA1初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PA1_INITSTA
#define BSP_PA1_INITSTA 1
#endif

// <o> BSP_PA1_AF  - PA1复用口
// <0=> Default AF0
#ifndef BSP_PA1_AF
#define BSP_PA1_AF 0
#endif

// <o> BSP_PA1_SPEED  - PA1速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PA1_SPEED
#define BSP_PA1_SPEED 0
#endif

// <o> BSP_PA1_PP  - PA1抢占优先级
// <0=> Default 0
#ifndef BSP_PA1_PP
#define BSP_PA1_PP 0
#endif

// <o> BSP_PA1_SP  - PA1子优先级
// <0=> Default 0
#ifndef BSP_PA1_SP
#define BSP_PA1_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PA2************************************
// <e> BSP_PA2_EN - PA2使能：功能
#ifndef BSP_PA2_EN
#define BSP_PA2_EN 1
#endif

// <o> BSP_PA2_PULL  - PA2上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PA2_PULL
#define BSP_PA2_PULL 0
#endif

// <o> BSP_PA2_MODE  - PA2模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PA2_MODE
#define BSP_PA2_MODE 2
#endif

// <o> BSP_PA2_INITSTA  - PA2初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PA2_INITSTA
#define BSP_PA2_INITSTA 0
#endif

// <o> BSP_PA2_AF  - PA2复用口
// <0=> Default AF0
#ifndef BSP_PA2_AF
#define BSP_PA2_AF 0
#endif

// <o> BSP_PA2_SPEED  - PA2速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PA2_SPEED
#define BSP_PA2_SPEED 0
#endif

// <o> BSP_PA2_PP  - PA2抢占优先级
// <0=> Default 0
#ifndef BSP_PA2_PP
#define BSP_PA2_PP 0
#endif

// <o> BSP_PA2_SP  - PA2子优先级
// <0=> Default 0
#ifndef BSP_PA2_SP
#define BSP_PA2_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PA3************************************
// <e> BSP_PA3_EN - PA3使能：功能
#ifndef BSP_PA3_EN
#define BSP_PA3_EN 0
#endif

// <o> BSP_PA3_PULL  - PA3上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PA3_PULL
#define BSP_PA3_PULL 0
#endif

// <o> BSP_PA3_MODE  - PA3模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PA3_MODE
#define BSP_PA3_MODE 0
#endif

// <o> BSP_PA3_INITSTA  - PA3初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PA3_INITSTA
#define BSP_PA3_INITSTA 0
#endif

// <o> BSP_PA3_AF  - PA3复用口
// <0=> Default AF0
#ifndef BSP_PA3_AF
#define BSP_PA3_AF 0
#endif

// <o> BSP_PA3_SPEED  - PA3速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PA3_SPEED
#define BSP_PA3_SPEED 0
#endif

// <o> BSP_PA3_PP  - PA3抢占优先级
// <0=> Default 0
#ifndef BSP_PA3_PP
#define BSP_PA3_PP 0
#endif

// <o> BSP_PA3_SP  - PA3子优先级
// <0=> Default 0
#ifndef BSP_PA3_SP
#define BSP_PA3_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PA4************************************
// <e> BSP_PA4_EN - PA4使能：功能
#ifndef BSP_PA4_EN
#define BSP_PA4_EN 0
#endif

// <o> BSP_PA4_PULL  - PA4上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PA4_PULL
#define BSP_PA4_PULL 0
#endif

// <o> BSP_PA4_MODE  - PA4模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PA4_MODE
#define BSP_PA4_MODE 0
#endif

// <o> BSP_PA4_INITSTA  - PA4初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PA4_INITSTA
#define BSP_PA4_INITSTA 0
#endif

// <o> BSP_PA4_AF  - PA4复用口
// <0=> Default AF0
#ifndef BSP_PA4_AF
#define BSP_PA4_AF 0
#endif

// <o> BSP_PA4_SPEED  - PA4速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PA4_SPEED
#define BSP_PA4_SPEED 0
#endif

// <o> BSP_PA4_PP  - PA4抢占优先级
// <0=> Default 0
#ifndef BSP_PA4_PP
#define BSP_PA4_PP 0
#endif

// <o> BSP_PA4_SP  - PA4子优先级
// <0=> Default 0
#ifndef BSP_PA4_SP
#define BSP_PA4_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PA5************************************
// <e> BSP_PA5_EN - PA5使能：功能
#ifndef BSP_PA5_EN
#define BSP_PA5_EN 1
#endif

// <o> BSP_PA5_PULL  - PA5上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PA5_PULL
#define BSP_PA5_PULL 0
#endif

// <o> BSP_PA5_MODE  - PA5模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PA5_MODE
#define BSP_PA5_MODE 1
#endif

// <o> BSP_PA5_INITSTA  - PA5初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PA5_INITSTA
#define BSP_PA5_INITSTA 0
#endif

// <o> BSP_PA5_AF  - PA5复用口
// <0=> Default AF0
#ifndef BSP_PA5_AF
#define BSP_PA5_AF 0
#endif

// <o> BSP_PA5_SPEED  - PA5速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PA5_SPEED
#define BSP_PA5_SPEED 0
#endif

// <o> BSP_PA5_PP  - PA5抢占优先级
// <0=> Default 0
#ifndef BSP_PA5_PP
#define BSP_PA5_PP 0
#endif

// <o> BSP_PA5_SP  - PA5子优先级
// <0=> Default 0
#ifndef BSP_PA5_SP
#define BSP_PA5_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PA6************************************
// <e> BSP_PA6_EN - PA6使能：功能
#ifndef BSP_PA6_EN
#define BSP_PA6_EN 0
#endif

// <o> BSP_PA6_PULL  - PA6上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PA6_PULL
#define BSP_PA6_PULL 1
#endif

// <o> BSP_PA6_MODE  - PA6模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PA6_MODE
#define BSP_PA6_MODE 2
#endif

// <o> BSP_PA6_INITSTA  - PA6初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PA6_INITSTA
#define BSP_PA6_INITSTA 0
#endif

// <o> BSP_PA6_AF  - PA6复用口
// <0=> Default AF0
#ifndef BSP_PA6_AF
#define BSP_PA6_AF 0
#endif

// <o> BSP_PA6_SPEED  - PA6速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PA6_SPEED
#define BSP_PA6_SPEED 0
#endif

// <o> BSP_PA6_PP  - PA6抢占优先级
// <0=> Default 0
#ifndef BSP_PA6_PP
#define BSP_PA6_PP 0
#endif

// <o> BSP_PA6_SP  - PA6子优先级
// <0=> Default 0
#ifndef BSP_PA6_SP
#define BSP_PA6_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PA7************************************
// <e> BSP_PA7_EN - PA7使能：功能
#ifndef BSP_PA7_EN
#define BSP_PA7_EN 0
#endif

// <o> BSP_PA7_PULL  - PA7上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PA7_PULL
#define BSP_PA7_PULL 0
#endif

// <o> BSP_PA7_MODE  - PA7模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PA7_MODE
#define BSP_PA7_MODE 0
#endif

// <o> BSP_PA7_INITSTA  - PA7初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PA7_INITSTA
#define BSP_PA7_INITSTA 0
#endif

// <o> BSP_PA7_AF  - PA7复用口
// <0=> Default AF0
#ifndef BSP_PA7_AF
#define BSP_PA7_AF 0
#endif

// <o> BSP_PA7_SPEED  - PA7速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PA7_SPEED
#define BSP_PA7_SPEED 0
#endif

// <o> BSP_PA7_PP  - PA7抢占优先级
// <0=> Default 0
#ifndef BSP_PA7_PP
#define BSP_PA7_PP 0
#endif

// <o> BSP_PA7_SP  - PA7子优先级
// <0=> Default 0
#ifndef BSP_PA7_SP
#define BSP_PA7_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PA8************************************
// <e> BSP_PA8_EN - PA8使能：功能
#ifndef BSP_PA8_EN
#define BSP_PA8_EN 0
#endif

// <o> BSP_PA8_PULL  - PA8上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PA8_PULL
#define BSP_PA8_PULL 0
#endif

// <o> BSP_PA8_MODE  - PA8模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PA8_MODE
#define BSP_PA8_MODE 0
#endif

// <o> BSP_PA8_INITSTA  - PA8初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PA8_INITSTA
#define BSP_PA8_INITSTA 0
#endif

// <o> BSP_PA8_AF  - PA8复用口
// <0=> Default AF0
#ifndef BSP_PA8_AF
#define BSP_PA8_AF 0
#endif

// <o> BSP_PA8_SPEED  - PA8速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PA8_SPEED
#define BSP_PA8_SPEED 0
#endif

// <o> BSP_PA8_PP  - PA8抢占优先级
// <0=> Default 0
#ifndef BSP_PA8_PP
#define BSP_PA8_PP 0
#endif

// <o> BSP_PA8_SP  - PA8子优先级
// <0=> Default 0
#ifndef BSP_PA8_SP
#define BSP_PA8_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PA9************************************
// <e> BSP_PA9_EN - PA9使能：功能
#ifndef BSP_PA9_EN
#define BSP_PA9_EN 0
#endif

// <o> BSP_PA9_PULL  - PA9上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PA9_PULL
#define BSP_PA9_PULL 0
#endif

// <o> BSP_PA9_MODE  - PA9模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PA9_MODE
#define BSP_PA9_MODE 0
#endif

// <o> BSP_PA9_INITSTA  - PA9初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PA9_INITSTA
#define BSP_PA9_INITSTA 0
#endif

// <o> BSP_PA9_AF  - PA9复用口
// <0=> Default AF0
#ifndef BSP_PA9_AF
#define BSP_PA9_AF 0
#endif

// <o> BSP_PA9_SPEED  - PA9速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PA9_SPEED
#define BSP_PA9_SPEED 0
#endif

// <o> BSP_PA9_PP  - PA9抢占优先级
// <0=> Default 0
#ifndef BSP_PA9_PP
#define BSP_PA9_PP 0
#endif

// <o> BSP_PA9_SP  - PA9子优先级
// <0=> Default 0
#ifndef BSP_PA9_SP
#define BSP_PA9_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PA10************************************
// <e> BSP_PA10_EN - PA10使能：功能
#ifndef BSP_PA10_EN
#define BSP_PA10_EN 0
#endif

// <o> BSP_PA10_PULL  - PA10上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PA10_PULL
#define BSP_PA10_PULL 0
#endif

// <o> BSP_PA10_MODE  - PA10模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PA10_MODE
#define BSP_PA10_MODE 0
#endif

// <o> BSP_PA10_INITSTA  - PA10初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PA10_INITSTA
#define BSP_PA10_INITSTA 0
#endif

// <o> BSP_PA10_AF  - PA10复用口
// <0=> Default AF0
#ifndef BSP_PA10_AF
#define BSP_PA10_AF 0
#endif

// <o> BSP_PA10_SPEED  - PA10速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PA10_SPEED
#define BSP_PA10_SPEED 0
#endif

// <o> BSP_PA10_PP  - PA10抢占优先级
// <0=> Default 0
#ifndef BSP_PA10_PP
#define BSP_PA10_PP 0
#endif

// <o> BSP_PA10_SP  - PA10子优先级
// <0=> Default 0
#ifndef BSP_PA10_SP
#define BSP_PA10_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PA11************************************
// <e> BSP_PA11_EN - PA11使能：功能
#ifndef BSP_PA11_EN
#define BSP_PA11_EN 0
#endif

// <o> BSP_PA11_PULL  - PA11上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PA11_PULL
#define BSP_PA11_PULL 0
#endif

// <o> BSP_PA11_MODE  - PA11模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PA11_MODE
#define BSP_PA11_MODE 0
#endif

// <o> BSP_PA11_INITSTA  - PA11初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PA11_INITSTA
#define BSP_PA11_INITSTA 0
#endif

// <o> BSP_PA11_AF  - PA11复用口
// <0=> Default AF0
#ifndef BSP_PA11_AF
#define BSP_PA11_AF 0
#endif

// <o> BSP_PA11_SPEED  - PA11速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PA11_SPEED
#define BSP_PA11_SPEED 0
#endif

// <o> BSP_PA11_PP  - PA11抢占优先级
// <0=> Default 0
#ifndef BSP_PA11_PP
#define BSP_PA11_PP 0
#endif

// <o> BSP_PA11_SP  - PA11子优先级
// <0=> Default 0
#ifndef BSP_PA11_SP
#define BSP_PA11_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PA12************************************
// <e> BSP_PA12_EN - PA12使能：功能
#ifndef BSP_PA12_EN
#define BSP_PA12_EN 0
#endif

// <o> BSP_PA12_PULL  - PA12上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PA12_PULL
#define BSP_PA12_PULL 0
#endif

// <o> BSP_PA12_MODE  - PA12模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PA12_MODE
#define BSP_PA12_MODE 0
#endif

// <o> BSP_PA12_INITSTA  - PA12初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PA12_INITSTA
#define BSP_PA12_INITSTA 0
#endif

// <o> BSP_PA12_AF  - PA12复用口
// <0=> Default AF0
#ifndef BSP_PA12_AF
#define BSP_PA12_AF 0
#endif

// <o> BSP_PA12_SPEED  - PA12速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PA12_SPEED
#define BSP_PA12_SPEED 0
#endif

// <o> BSP_PA12_PP  - PA12抢占优先级
// <0=> Default 0
#ifndef BSP_PA12_PP
#define BSP_PA12_PP 0
#endif

// <o> BSP_PA12_SP  - PA12子优先级
// <0=> Default 0
#ifndef BSP_PA12_SP
#define BSP_PA12_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PA13************************************
// <e> BSP_PA13_EN - PA13使能：功能
#ifndef BSP_PA13_EN
#define BSP_PA13_EN 0
#endif

// <o> BSP_PA13_PULL  - PA13上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PA13_PULL
#define BSP_PA13_PULL 0
#endif

// <o> BSP_PA13_MODE  - PA13模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PA13_MODE
#define BSP_PA13_MODE 0
#endif

// <o> BSP_PA13_INITSTA  - PA13初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PA13_INITSTA
#define BSP_PA13_INITSTA 0
#endif

// <o> BSP_PA13_AF  - PA13复用口
// <0=> Default AF0
#ifndef BSP_PA13_AF
#define BSP_PA13_AF 0
#endif

// <o> BSP_PA13_SPEED  - PA13速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PA13_SPEED
#define BSP_PA13_SPEED 0
#endif

// <o> BSP_PA13_PP  - PA13抢占优先级
// <0=> Default 0
#ifndef BSP_PA13_PP
#define BSP_PA13_PP 0
#endif

// <o> BSP_PA13_SP  - PA13子优先级
// <0=> Default 0
#ifndef BSP_PA13_SP
#define BSP_PA13_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PA14************************************
// <e> BSP_PA14_EN - PA14使能：功能
#ifndef BSP_PA14_EN
#define BSP_PA14_EN 0
#endif

// <o> BSP_PA14_PULL  - PA14上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PA14_PULL
#define BSP_PA14_PULL 0
#endif

// <o> BSP_PA14_MODE  - PA14模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PA14_MODE
#define BSP_PA14_MODE 0
#endif

// <o> BSP_PA14_INITSTA  - PA14初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PA14_INITSTA
#define BSP_PA14_INITSTA 0
#endif

// <o> BSP_PA14_AF  - PA14复用口
// <0=> Default AF0
#ifndef BSP_PA14_AF
#define BSP_PA14_AF 0
#endif

// <o> BSP_PA14_SPEED  - PA14速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PA14_SPEED
#define BSP_PA14_SPEED 0
#endif

// <o> BSP_PA14_PP  - PA14抢占优先级
// <0=> Default 0
#ifndef BSP_PA14_PP
#define BSP_PA14_PP 0
#endif

// <o> BSP_PA14_SP  - PA14子优先级
// <0=> Default 0
#ifndef BSP_PA14_SP
#define BSP_PA14_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PA15************************************
// <e> BSP_PA15_EN - PA15使能：功能
#ifndef BSP_PA15_EN
#define BSP_PA15_EN 0
#endif

// <o> BSP_PA15_PULL  - PA15上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PA15_PULL
#define BSP_PA15_PULL 0
#endif

// <o> BSP_PA15_MODE  - PA15模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PA15_MODE
#define BSP_PA15_MODE 0
#endif

// <o> BSP_PA15_INITSTA  - PA15初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PA15_INITSTA
#define BSP_PA15_INITSTA 0
#endif

// <o> BSP_PA15_AF  - PA15复用口
// <0=> Default AF0
#ifndef BSP_PA15_AF
#define BSP_PA15_AF 0
#endif

// <o> BSP_PA15_SPEED  - PA15速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PA15_SPEED
#define BSP_PA15_SPEED 0
#endif

// <o> BSP_PA15_PP  - PA15抢占优先级
// <0=> Default 0
#ifndef BSP_PA15_PP
#define BSP_PA15_PP 0
#endif

// <o> BSP_PA15_SP  - PA15子优先级
// <0=> Default 0
#ifndef BSP_PA15_SP
#define BSP_PA15_SP 0
#endif
// </e>
// </e>
//-------------------GPIOA结束------------------------------------------
//------------------------------GPIOB开始-------------------------------
// <e> BSP_GPIOB_EN - GPIOB使能

#ifndef BSP_GPIOB_EN
#define BSP_GPIOB_EN 1
#endif
//**********************************************************************
//*******************************PB0************************************
// <e> BSP_PB0_EN - PB0使能：功能
#ifndef BSP_PB0_EN
#define BSP_PB0_EN 0
#endif
// <o> BSP_PB0_PULL  - PB0上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PB0_PULL
#define BSP_PB0_PULL 0
#endif
// <o> BSP_PB0_MODE  - PB0模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PB0_MODE
#define BSP_PB0_MODE 0
#endif
// <o> BSP_PB0_INITSTA  - PB0初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PB0_INITSTA
#define BSP_PB0_INITSTA 0
#endif
// <o> BSP_PB0_AF  - PB0复用口
// <0=> Default AF0
#ifndef BSP_PB0_AF
#define BSP_PB0_AF 0
#endif
// <o> BSP_PB0_SPEED  - PB0速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PB0_SPEED
#define BSP_PB0_SPEED 0
#endif
// <o> BSP_PB0_PP  - PB0抢占优先级
// <0=> Default 0
#ifndef BSP_PB0_PP
#define BSP_PB0_PP 0
#endif
// <o> BSP_PB0_SP  - PB0子优先级
// <0=> Default 0
#ifndef BSP_PB0_SP
#define BSP_PB0_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PB1************************************
// <e> BSP_PB1_EN - PB1使能：功能
#ifndef BSP_PB1_EN
#define BSP_PB1_EN 0
#endif

// <o> BSP_PB1_PULL  - PB1上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PB1_PULL
#define BSP_PB1_PULL 0
#endif

// <o> BSP_PB1_MODE  - PB1模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PB1_MODE
#define BSP_PB1_MODE 0
#endif

// <o> BSP_PB1_INITSTA  - PB1初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PB1_INITSTA
#define BSP_PB1_INITSTA 0
#endif

// <o> BSP_PB1_AF  - PB1复用口
// <0=> Default AF0
#ifndef BSP_PB1_AF
#define BSP_PB1_AF 0
#endif

// <o> BSP_PB1_SPEED  - PB1速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PB1_SPEED
#define BSP_PB1_SPEED 0
#endif

// <o> BSP_PB1_PP  - PB1抢占优先级
// <0=> Default 0
#ifndef BSP_PB1_PP
#define BSP_PB1_PP 0
#endif

// <o> BSP_PB1_SP  - PB1子优先级
// <0=> Default 0
#ifndef BSP_PB1_SP
#define BSP_PB1_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PB2************************************
// <e> BSP_PB2_EN - PB2使能：功能
#ifndef BSP_PB2_EN
#define BSP_PB2_EN 1
#endif

// <o> BSP_PB2_PULL  - PB2上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PB2_PULL
#define BSP_PB2_PULL 0
#endif

// <o> BSP_PB2_MODE  - PB2模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PB2_MODE
#define BSP_PB2_MODE 2
#endif

// <o> BSP_PB2_INITSTA  - PB2初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PB2_INITSTA
#define BSP_PB2_INITSTA 0
#endif

// <o> BSP_PB2_AF  - PB2复用口
// <0=> Default AF0
#ifndef BSP_PB2_AF
#define BSP_PB2_AF 0
#endif

// <o> BSP_PB2_SPEED  - PB2速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PB2_SPEED
#define BSP_PB2_SPEED 0
#endif

// <o> BSP_PB2_PP  - PB2抢占优先级
// <0=> Default 0
#ifndef BSP_PB2_PP
#define BSP_PB2_PP 0
#endif

// <o> BSP_PB2_SP  - PB2子优先级
// <0=> Default 0
#ifndef BSP_PB2_SP
#define BSP_PB2_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PB3************************************
// <e> BSP_PB3_EN - PB3使能：功能
#ifndef BSP_PB3_EN
#define BSP_PB3_EN 1
#endif

// <o> BSP_PB3_PULL  - PB3上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PB3_PULL
#define BSP_PB3_PULL 0
#endif

// <o> BSP_PB3_MODE  - PB3模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PB3_MODE
#define BSP_PB3_MODE 2
#endif

// <o> BSP_PB3_INITSTA  - PB3初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PB3_INITSTA
#define BSP_PB3_INITSTA 0
#endif

// <o> BSP_PB3_AF  - PB3复用口
// <0=> Default AF0
#ifndef BSP_PB3_AF
#define BSP_PB3_AF 0
#endif

// <o> BSP_PB3_SPEED  - PB3速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PB3_SPEED
#define BSP_PB3_SPEED 0
#endif

// <o> BSP_PB3_PP  - PB3抢占优先级
// <0=> Default 0
#ifndef BSP_PB3_PP
#define BSP_PB3_PP 0
#endif

// <o> BSP_PB3_SP  - PB3子优先级
// <0=> Default 0
#ifndef BSP_PB3_SP
#define BSP_PB3_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PB4************************************
// <e> BSP_PB4_EN - PB4使能：功能
#ifndef BSP_PB4_EN
#define BSP_PB4_EN 1
#endif

// <o> BSP_PB4_PULL  - PB4上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PB4_PULL
#define BSP_PB4_PULL 0
#endif

// <o> BSP_PB4_MODE  - PB4模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PB4_MODE
#define BSP_PB4_MODE 2
#endif

// <o> BSP_PB4_INITSTA  - PB4初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PB4_INITSTA
#define BSP_PB4_INITSTA 0
#endif

// <o> BSP_PB4_AF  - PB4复用口
// <0=> Default AF0
#ifndef BSP_PB4_AF
#define BSP_PB4_AF 0
#endif

// <o> BSP_PB4_SPEED  - PB4速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PB4_SPEED
#define BSP_PB4_SPEED 0
#endif

// <o> BSP_PB4_PP  - PB4抢占优先级
// <0=> Default 0
#ifndef BSP_PB4_PP
#define BSP_PB4_PP 0
#endif

// <o> BSP_PB4_SP  - PB4子优先级
// <0=> Default 0
#ifndef BSP_PB4_SP
#define BSP_PB4_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PB5************************************
// <e> BSP_PB5_EN - PB5使能：功能
#ifndef BSP_PB5_EN
#define BSP_PB5_EN 1
#endif

// <o> BSP_PB5_PULL  - PB5上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PB5_PULL
#define BSP_PB5_PULL 0
#endif

// <o> BSP_PB5_MODE  - PB5模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PB5_MODE
#define BSP_PB5_MODE 2
#endif

// <o> BSP_PB5_INITSTA  - PB5初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PB5_INITSTA
#define BSP_PB5_INITSTA 0
#endif

// <o> BSP_PB5_AF  - PB5复用口
// <0=> Default AF0
#ifndef BSP_PB5_AF
#define BSP_PB5_AF 0
#endif

// <o> BSP_PB5_SPEED  - PB5速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PB5_SPEED
#define BSP_PB5_SPEED 0
#endif

// <o> BSP_PB5_PP  - PB5抢占优先级
// <0=> Default 0
#ifndef BSP_PB5_PP
#define BSP_PB5_PP 0
#endif

// <o> BSP_PB5_SP  - PB5子优先级
// <0=> Default 0
#ifndef BSP_PB5_SP
#define BSP_PB5_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PB6************************************
// <e> BSP_PB6_EN - PB6使能：功能
#ifndef BSP_PB6_EN
#define BSP_PB6_EN 1
#endif

// <o> BSP_PB6_PULL  - PB6上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PB6_PULL
#define BSP_PB6_PULL 0
#endif

// <o> BSP_PB6_MODE  - PB6模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PB6_MODE
#define BSP_PB6_MODE 2
#endif

// <o> BSP_PB6_INITSTA  - PB6初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PB6_INITSTA
#define BSP_PB6_INITSTA 0
#endif

// <o> BSP_PB6_AF  - PB6复用口
// <0=> Default AF0
#ifndef BSP_PB6_AF
#define BSP_PB6_AF 0
#endif

// <o> BSP_PB6_SPEED  - PB6速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PB6_SPEED
#define BSP_PB6_SPEED 0
#endif

// <o> BSP_PB6_PP  - PB6抢占优先级
// <0=> Default 0
#ifndef BSP_PB6_PP
#define BSP_PB6_PP 0
#endif

// <o> BSP_PB6_SP  - PB6子优先级
// <0=> Default 0
#ifndef BSP_PB6_SP
#define BSP_PB6_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PB7************************************
// <e> BSP_PB7_EN - PB7使能：功能
#ifndef BSP_PB7_EN
#define BSP_PB7_EN 0
#endif

// <o> BSP_PB7_PULL  - PB7上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PB7_PULL
#define BSP_PB7_PULL 0
#endif

// <o> BSP_PB7_MODE  - PB7模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PB7_MODE
#define BSP_PB7_MODE 0
#endif

// <o> BSP_PB7_INITSTA  - PB7初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PB7_INITSTA
#define BSP_PB7_INITSTA 0
#endif

// <o> BSP_PB7_AF  - PB7复用口
// <0=> Default AF0
#ifndef BSP_PB7_AF
#define BSP_PB7_AF 0
#endif

// <o> BSP_PB7_SPEED  - PB7速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PB7_SPEED
#define BSP_PB7_SPEED 0
#endif

// <o> BSP_PB7_PP  - PB7抢占优先级
// <0=> Default 0
#ifndef BSP_PB7_PP
#define BSP_PB7_PP 0
#endif

// <o> BSP_PB7_SP  - PB7子优先级
// <0=> Default 0
#ifndef BSP_PB7_SP
#define BSP_PB7_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PB8************************************
// <e> BSP_PB8_EN - PB8使能：功能
#ifndef BSP_PB8_EN
#define BSP_PB8_EN 0
#endif

// <o> BSP_PB8_PULL  - PB8上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PB8_PULL
#define BSP_PB8_PULL 0
#endif

// <o> BSP_PB8_MODE  - PB8模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PB8_MODE
#define BSP_PB8_MODE 0
#endif

// <o> BSP_PB8_INITSTA  - PB8初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PB8_INITSTA
#define BSP_PB8_INITSTA 0
#endif

// <o> BSP_PB8_AF  - PB8复用口
// <0=> Default AF0
#ifndef BSP_PB8_AF
#define BSP_PB8_AF 0
#endif

// <o> BSP_PB8_SPEED  - PB8速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PB8_SPEED
#define BSP_PB8_SPEED 0
#endif

// <o> BSP_PB8_PP  - PB8抢占优先级
// <0=> Default 0
#ifndef BSP_PB8_PP
#define BSP_PB8_PP 0
#endif

// <o> BSP_PB8_SP  - PB8子优先级
// <0=> Default 0
#ifndef BSP_PB8_SP
#define BSP_PB8_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PB9************************************
// <e> BSP_PB9_EN - PB9使能：功能
#ifndef BSP_PB9_EN
#define BSP_PB9_EN 0
#endif

// <o> BSP_PB9_PULL  - PB9上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PB9_PULL
#define BSP_PB9_PULL 0
#endif

// <o> BSP_PB9_MODE  - PB9模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PB9_MODE
#define BSP_PB9_MODE 0
#endif

// <o> BSP_PB9_INITSTA  - PB9初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PB9_INITSTA
#define BSP_PB9_INITSTA 0
#endif

// <o> BSP_PB9_AF  - PB9复用口
// <0=> Default AF0
#ifndef BSP_PB9_AF
#define BSP_PB9_AF 0
#endif

// <o> BSP_PB9_SPEED  - PB9速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PB9_SPEED
#define BSP_PB9_SPEED 0
#endif

// <o> BSP_PB9_PP  - PB9抢占优先级
// <0=> Default 0
#ifndef BSP_PB9_PP
#define BSP_PB9_PP 0
#endif

// <o> BSP_PB9_SP  - PB9子优先级
// <0=> Default 0
#ifndef BSP_PB9_SP
#define BSP_PB9_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PB10************************************
// <e> BSP_PB10_EN - PB10使能：功能
#ifndef BSP_PB10_EN
#define BSP_PB10_EN 0
#endif

// <o> BSP_PB10_PULL  - PB10上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PB10_PULL
#define BSP_PB10_PULL 0
#endif

// <o> BSP_PB10_MODE  - PB10模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PB10_MODE
#define BSP_PB10_MODE 2
#endif

// <o> BSP_PB10_INITSTA  - PB10初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PB10_INITSTA
#define BSP_PB10_INITSTA 0
#endif

// <o> BSP_PB10_AF  - PB10复用口
// <0=> Default AF0
#ifndef BSP_PB10_AF
#define BSP_PB10_AF 0
#endif

// <o> BSP_PB10_SPEED  - PB10速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PB10_SPEED
#define BSP_PB10_SPEED 0
#endif

// <o> BSP_PB10_PP  - PB10抢占优先级
// <0=> Default 0
#ifndef BSP_PB10_PP
#define BSP_PB10_PP 0
#endif

// <o> BSP_PB10_SP  - PB10子优先级
// <0=> Default 0
#ifndef BSP_PB10_SP
#define BSP_PB10_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PB11************************************
// <e> BSP_PB11_EN - PB11使能：功能
#ifndef BSP_PB11_EN
#define BSP_PB11_EN 0
#endif

// <o> BSP_PB11_PULL  - PB11上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PB11_PULL
#define BSP_PB11_PULL 0
#endif

// <o> BSP_PB11_MODE  - PB11模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PB11_MODE
#define BSP_PB11_MODE 0
#endif

// <o> BSP_PB11_INITSTA  - PB11初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PB11_INITSTA
#define BSP_PB11_INITSTA 0
#endif

// <o> BSP_PB11_AF  - PB11复用口
// <0=> Default AF0
#ifndef BSP_PB11_AF
#define BSP_PB11_AF 0
#endif

// <o> BSP_PB11_SPEED  - PB11速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PB11_SPEED
#define BSP_PB11_SPEED 0
#endif

// <o> BSP_PB11_PP  - PB11抢占优先级
// <0=> Default 0
#ifndef BSP_PB11_PP
#define BSP_PB11_PP 0
#endif

// <o> BSP_PB11_SP  - PB11子优先级
// <0=> Default 0
#ifndef BSP_PB11_SP
#define BSP_PB11_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PB12************************************
// <e> BSP_PB12_EN - PB12使能：功能
#ifndef BSP_PB12_EN
#define BSP_PB12_EN 0
#endif

// <o> BSP_PB12_PULL  - PB12上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PB12_PULL
#define BSP_PB12_PULL 0
#endif

// <o> BSP_PB12_MODE  - PB12模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PB12_MODE
#define BSP_PB12_MODE 0
#endif

// <o> BSP_PB12_INITSTA  - PB12初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PB12_INITSTA
#define BSP_PB12_INITSTA 0
#endif

// <o> BSP_PB12_AF  - PB12复用口
// <0=> Default AF0
#ifndef BSP_PB12_AF
#define BSP_PB12_AF 0
#endif

// <o> BSP_PB12_SPEED  - PB12速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PB12_SPEED
#define BSP_PB12_SPEED 0
#endif

// <o> BSP_PB12_PP  - PB12抢占优先级
// <0=> Default 0
#ifndef BSP_PB12_PP
#define BSP_PB12_PP 0
#endif

// <o> BSP_PB12_SP  - PB12子优先级
// <0=> Default 0
#ifndef BSP_PB12_SP
#define BSP_PB12_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PB13************************************
// <e> BSP_PB13_EN - PB13使能：功能
#ifndef BSP_PB13_EN
#define BSP_PB13_EN 0
#endif

// <o> BSP_PB13_PULL  - PB13上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PB13_PULL
#define BSP_PB13_PULL 0
#endif

// <o> BSP_PB13_MODE  - PB13模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PB13_MODE
#define BSP_PB13_MODE 0
#endif

// <o> BSP_PB13_INITSTA  - PB13初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PB13_INITSTA
#define BSP_PB13_INITSTA 0
#endif

// <o> BSP_PB13_AF  - PB13复用口
// <0=> Default AF0
#ifndef BSP_PB13_AF
#define BSP_PB13_AF 0
#endif

// <o> BSP_PB13_SPEED  - PB13速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PB13_SPEED
#define BSP_PB13_SPEED 0
#endif

// <o> BSP_PB13_PP  - PB13抢占优先级
// <0=> Default 0
#ifndef BSP_PB13_PP
#define BSP_PB13_PP 0
#endif

// <o> BSP_PB13_SP  - PB13子优先级
// <0=> Default 0
#ifndef BSP_PB13_SP
#define BSP_PB13_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PB14************************************
// <e> BSP_PB14_EN - PB14使能：功能
#ifndef BSP_PB14_EN
#define BSP_PB14_EN 1
#endif

// <o> BSP_PB14_PULL  - PB14上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PB14_PULL
#define BSP_PB14_PULL 0
#endif

// <o> BSP_PB14_MODE  - PB14模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PB14_MODE
#define BSP_PB14_MODE 2
#endif

// <o> BSP_PB14_INITSTA  - PB14初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PB14_INITSTA
#define BSP_PB14_INITSTA 0
#endif

// <o> BSP_PB14_AF  - PB14复用口
// <0=> Default AF0
#ifndef BSP_PB14_AF
#define BSP_PB14_AF 0
#endif

// <o> BSP_PB14_SPEED  - PB14速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PB14_SPEED
#define BSP_PB14_SPEED 0
#endif

// <o> BSP_PB14_PP  - PB14抢占优先级
// <0=> Default 0
#ifndef BSP_PB14_PP
#define BSP_PB14_PP 0
#endif

// <o> BSP_PB14_SP  - PB14子优先级
// <0=> Default 0
#ifndef BSP_PB14_SP
#define BSP_PB14_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PB15************************************
// <e> BSP_PB15_EN - PB15使能：功能
#ifndef BSP_PB15_EN
#define BSP_PB15_EN 0
#endif

// <o> BSP_PB15_PULL  - PB15上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PB15_PULL
#define BSP_PB15_PULL 0
#endif

// <o> BSP_PB15_MODE  - PB15模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PB15_MODE
#define BSP_PB15_MODE 0
#endif

// <o> BSP_PB15_INITSTA  - PB15初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PB15_INITSTA
#define BSP_PB15_INITSTA 0
#endif

// <o> BSP_PB15_AF  - PB15复用口
// <0=> Default AF0
#ifndef BSP_PB15_AF
#define BSP_PB15_AF 0
#endif

// <o> BSP_PB15_SPEED  - PB15速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PB15_SPEED
#define BSP_PB15_SPEED 0
#endif

// <o> BSP_PB15_PP  - PB15抢占优先级
// <0=> Default 0
#ifndef BSP_PB15_PP
#define BSP_PB15_PP 0
#endif

// <o> BSP_PB15_SP  - PB15子优先级
// <0=> Default 0
#ifndef BSP_PB15_SP
#define BSP_PB15_SP 0
#endif
// </e>
// </e>
//-------------------GPIOB结束------------------------------------------
//------------------------------GPIOC开始-------------------------------
// <e> BSP_GPIOC_EN - GPIOC使能

#ifndef BSP_GPIOC_EN
#define BSP_GPIOC_EN 0
#endif
//**********************************************************************
//*******************************PC0************************************
// <e> BSP_PC0_EN - PC0使能：功能
#ifndef BSP_PC0_EN
#define BSP_PC0_EN 0
#endif
// <o> BSP_PC0_PULL  - PC0上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PC0_PULL
#define BSP_PC0_PULL 0
#endif
// <o> BSP_PC0_MODE  - PC0模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PC0_MODE
#define BSP_PC0_MODE 0
#endif
// <o> BSP_PC0_INITSTA  - PC0初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PC0_INITSTA
#define BSP_PC0_INITSTA 0
#endif
// <o> BSP_PC0_AF  - PC0复用口
// <0=> Default AF0
#ifndef BSP_PC0_AF
#define BSP_PC0_AF 0
#endif
// <o> BSP_PC0_SPEED  - PC0速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PC0_SPEED
#define BSP_PC0_SPEED 0
#endif
// <o> BSP_PC0_PP  - PC0抢占优先级
// <0=> Default 0
#ifndef BSP_PC0_PP
#define BSP_PC0_PP 0
#endif
// <o> BSP_PC0_SP  - PC0子优先级
// <0=> Default 0
#ifndef BSP_PC0_SP
#define BSP_PC0_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PC1************************************
// <e> BSP_PC1_EN - PC1使能：功能
#ifndef BSP_PC1_EN
#define BSP_PC1_EN 0
#endif

// <o> BSP_PC1_PULL  - PC1上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PC1_PULL
#define BSP_PC1_PULL 0
#endif

// <o> BSP_PC1_MODE  - PC1模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PC1_MODE
#define BSP_PC1_MODE 0
#endif

// <o> BSP_PC1_INITSTA  - PC1初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PC1_INITSTA
#define BSP_PC1_INITSTA 0
#endif

// <o> BSP_PC1_AF  - PC1复用口
// <0=> Default AF0
#ifndef BSP_PC1_AF
#define BSP_PC1_AF 0
#endif

// <o> BSP_PC1_SPEED  - PC1速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PC1_SPEED
#define BSP_PC1_SPEED 0
#endif

// <o> BSP_PC1_PP  - PC1抢占优先级
// <0=> Default 0
#ifndef BSP_PC1_PP
#define BSP_PC1_PP 0
#endif

// <o> BSP_PC1_SP  - PC1子优先级
// <0=> Default 0
#ifndef BSP_PC1_SP
#define BSP_PC1_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PC2************************************
// <e> BSP_PC2_EN - PC2使能：功能
#ifndef BSP_PC2_EN
#define BSP_PC2_EN 0
#endif

// <o> BSP_PC2_PULL  - PC2上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PC2_PULL
#define BSP_PC2_PULL 0
#endif

// <o> BSP_PC2_MODE  - PC2模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PC2_MODE
#define BSP_PC2_MODE 0
#endif

// <o> BSP_PC2_INITSTA  - PC2初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PC2_INITSTA
#define BSP_PC2_INITSTA 0
#endif

// <o> BSP_PC2_AF  - PC2复用口
// <0=> Default AF0
#ifndef BSP_PC2_AF
#define BSP_PC2_AF 0
#endif

// <o> BSP_PC2_SPEED  - PC2速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PC2_SPEED
#define BSP_PC2_SPEED 0
#endif

// <o> BSP_PC2_PP  - PC2抢占优先级
// <0=> Default 0
#ifndef BSP_PC2_PP
#define BSP_PC2_PP 0
#endif

// <o> BSP_PC2_SP  - PC2子优先级
// <0=> Default 0
#ifndef BSP_PC2_SP
#define BSP_PC2_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PC3************************************
// <e> BSP_PC3_EN - PC3使能：功能
#ifndef BSP_PC3_EN
#define BSP_PC3_EN 0
#endif

// <o> BSP_PC3_PULL  - PC3上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PC3_PULL
#define BSP_PC3_PULL 0
#endif

// <o> BSP_PC3_MODE  - PC3模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PC3_MODE
#define BSP_PC3_MODE 0
#endif

// <o> BSP_PC3_INITSTA  - PC3初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PC3_INITSTA
#define BSP_PC3_INITSTA 0
#endif

// <o> BSP_PC3_AF  - PC3复用口
// <0=> Default AF0
#ifndef BSP_PC3_AF
#define BSP_PC3_AF 0
#endif

// <o> BSP_PC3_SPEED  - PC3速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PC3_SPEED
#define BSP_PC3_SPEED 0
#endif

// <o> BSP_PC3_PP  - PC3抢占优先级
// <0=> Default 0
#ifndef BSP_PC3_PP
#define BSP_PC3_PP 0
#endif

// <o> BSP_PC3_SP  - PC3子优先级
// <0=> Default 0
#ifndef BSP_PC3_SP
#define BSP_PC3_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PC4************************************
// <e> BSP_PC4_EN - PC4使能：功能
#ifndef BSP_PC4_EN
#define BSP_PC4_EN 0
#endif

// <o> BSP_PC4_PULL  - PC4上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PC4_PULL
#define BSP_PC4_PULL 0
#endif

// <o> BSP_PC4_MODE  - PC4模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PC4_MODE
#define BSP_PC4_MODE 0
#endif

// <o> BSP_PC4_INITSTA  - PC4初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PC4_INITSTA
#define BSP_PC4_INITSTA 0
#endif

// <o> BSP_PC4_AF  - PC4复用口
// <0=> Default AF0
#ifndef BSP_PC4_AF
#define BSP_PC4_AF 0
#endif

// <o> BSP_PC4_SPEED  - PC4速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PC4_SPEED
#define BSP_PC4_SPEED 0
#endif

// <o> BSP_PC4_PP  - PC4抢占优先级
// <0=> Default 0
#ifndef BSP_PC4_PP
#define BSP_PC4_PP 0
#endif

// <o> BSP_PC4_SP  - PC4子优先级
// <0=> Default 0
#ifndef BSP_PC4_SP
#define BSP_PC4_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PC5************************************
// <e> BSP_PC5_EN - PC5使能：功能
#ifndef BSP_PC5_EN
#define BSP_PC5_EN 0
#endif

// <o> BSP_PC5_PULL  - PC5上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PC5_PULL
#define BSP_PC5_PULL 0
#endif

// <o> BSP_PC5_MODE  - PC5模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PC5_MODE
#define BSP_PC5_MODE 0
#endif

// <o> BSP_PC5_INITSTA  - PC5初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PC5_INITSTA
#define BSP_PC5_INITSTA 0
#endif

// <o> BSP_PC5_AF  - PC5复用口
// <0=> Default AF0
#ifndef BSP_PC5_AF
#define BSP_PC5_AF 0
#endif

// <o> BSP_PC5_SPEED  - PC5速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PC5_SPEED
#define BSP_PC5_SPEED 0
#endif

// <o> BSP_PC5_PP  - PC5抢占优先级
// <0=> Default 0
#ifndef BSP_PC5_PP
#define BSP_PC5_PP 0
#endif

// <o> BSP_PC5_SP  - PC5子优先级
// <0=> Default 0
#ifndef BSP_PC5_SP
#define BSP_PC5_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PC6************************************
// <e> BSP_PC6_EN - PC6使能：功能
#ifndef BSP_PC6_EN
#define BSP_PC6_EN 0
#endif

// <o> BSP_PC6_PULL  - PC6上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PC6_PULL
#define BSP_PC6_PULL 0
#endif

// <o> BSP_PC6_MODE  - PC6模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PC6_MODE
#define BSP_PC6_MODE 0
#endif

// <o> BSP_PC6_INITSTA  - PC6初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PC6_INITSTA
#define BSP_PC6_INITSTA 0
#endif

// <o> BSP_PC6_AF  - PC6复用口
// <0=> Default AF0
#ifndef BSP_PC6_AF
#define BSP_PC6_AF 0
#endif

// <o> BSP_PC6_SPEED  - PC6速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PC6_SPEED
#define BSP_PC6_SPEED 0
#endif

// <o> BSP_PC6_PP  - PC6抢占优先级
// <0=> Default 0
#ifndef BSP_PC6_PP
#define BSP_PC6_PP 0
#endif

// <o> BSP_PC6_SP  - PC6子优先级
// <0=> Default 0
#ifndef BSP_PC6_SP
#define BSP_PC6_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PC7************************************
// <e> BSP_PC7_EN - PC7使能：功能
#ifndef BSP_PC7_EN
#define BSP_PC7_EN 0
#endif

// <o> BSP_PC7_PULL  - PC7上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PC7_PULL
#define BSP_PC7_PULL 0
#endif

// <o> BSP_PC7_MODE  - PC7模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PC7_MODE
#define BSP_PC7_MODE 0
#endif

// <o> BSP_PC7_INITSTA  - PC7初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PC7_INITSTA
#define BSP_PC7_INITSTA 0
#endif

// <o> BSP_PC7_AF  - PC7复用口
// <0=> Default AF0
#ifndef BSP_PC7_AF
#define BSP_PC7_AF 0
#endif

// <o> BSP_PC7_SPEED  - PC7速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PC7_SPEED
#define BSP_PC7_SPEED 0
#endif

// <o> BSP_PC7_PP  - PC7抢占优先级
// <0=> Default 0
#ifndef BSP_PC7_PP
#define BSP_PC7_PP 0
#endif

// <o> BSP_PC7_SP  - PC7子优先级
// <0=> Default 0
#ifndef BSP_PC7_SP
#define BSP_PC7_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PC8************************************
// <e> BSP_PC8_EN - PC8使能：功能
#ifndef BSP_PC8_EN
#define BSP_PC8_EN 0
#endif

// <o> BSP_PC8_PULL  - PC8上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PC8_PULL
#define BSP_PC8_PULL 0
#endif

// <o> BSP_PC8_MODE  - PC8模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PC8_MODE
#define BSP_PC8_MODE 0
#endif

// <o> BSP_PC8_INITSTA  - PC8初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PC8_INITSTA
#define BSP_PC8_INITSTA 0
#endif

// <o> BSP_PC8_AF  - PC8复用口
// <0=> Default AF0
#ifndef BSP_PC8_AF
#define BSP_PC8_AF 0
#endif

// <o> BSP_PC8_SPEED  - PC8速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PC8_SPEED
#define BSP_PC8_SPEED 0
#endif

// <o> BSP_PC8_PP  - PC8抢占优先级
// <0=> Default 0
#ifndef BSP_PC8_PP
#define BSP_PC8_PP 0
#endif

// <o> BSP_PC8_SP  - PC8子优先级
// <0=> Default 0
#ifndef BSP_PC8_SP
#define BSP_PC8_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PC9************************************
// <e> BSP_PC9_EN - PC9使能：功能
#ifndef BSP_PC9_EN
#define BSP_PC9_EN 0
#endif

// <o> BSP_PC9_PULL  - PC9上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PC9_PULL
#define BSP_PC9_PULL 0
#endif

// <o> BSP_PC9_MODE  - PC9模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PC9_MODE
#define BSP_PC9_MODE 0
#endif

// <o> BSP_PC9_INITSTA  - PC9初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PC9_INITSTA
#define BSP_PC9_INITSTA 0
#endif

// <o> BSP_PC9_AF  - PC9复用口
// <0=> Default AF0
#ifndef BSP_PC9_AF
#define BSP_PC9_AF 0
#endif

// <o> BSP_PC9_SPEED  - PC9速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PC9_SPEED
#define BSP_PC9_SPEED 0
#endif

// <o> BSP_PC9_PP  - PC9抢占优先级
// <0=> Default 0
#ifndef BSP_PC9_PP
#define BSP_PC9_PP 0
#endif

// <o> BSP_PC9_SP  - PC9子优先级
// <0=> Default 0
#ifndef BSP_PC9_SP
#define BSP_PC9_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PC10************************************
// <e> BSP_PC10_EN - PC10使能：功能
#ifndef BSP_PC10_EN
#define BSP_PC10_EN 0
#endif

// <o> BSP_PC10_PULL  - PC10上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PC10_PULL
#define BSP_PC10_PULL 0
#endif

// <o> BSP_PC10_MODE  - PC10模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PC10_MODE
#define BSP_PC10_MODE 0
#endif

// <o> BSP_PC10_INITSTA  - PC10初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PC10_INITSTA
#define BSP_PC10_INITSTA 0
#endif

// <o> BSP_PC10_AF  - PC10复用口
// <0=> Default AF0
#ifndef BSP_PC10_AF
#define BSP_PC10_AF 0
#endif

// <o> BSP_PC10_SPEED  - PC10速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PC10_SPEED
#define BSP_PC10_SPEED 0
#endif

// <o> BSP_PC10_PP  - PC10抢占优先级
// <0=> Default 0
#ifndef BSP_PC10_PP
#define BSP_PC10_PP 0
#endif

// <o> BSP_PC10_SP  - PC10子优先级
// <0=> Default 0
#ifndef BSP_PC10_SP
#define BSP_PC10_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PC11************************************
// <e> BSP_PC11_EN - PC11使能：功能
#ifndef BSP_PC11_EN
#define BSP_PC11_EN 0
#endif

// <o> BSP_PC11_PULL  - PC11上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PC11_PULL
#define BSP_PC11_PULL 0
#endif

// <o> BSP_PC11_MODE  - PC11模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PC11_MODE
#define BSP_PC11_MODE 0
#endif

// <o> BSP_PC11_INITSTA  - PC11初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PC11_INITSTA
#define BSP_PC11_INITSTA 0
#endif

// <o> BSP_PC11_AF  - PC11复用口
// <0=> Default AF0
#ifndef BSP_PC11_AF
#define BSP_PC11_AF 0
#endif

// <o> BSP_PC11_SPEED  - PC11速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PC11_SPEED
#define BSP_PC11_SPEED 0
#endif

// <o> BSP_PC11_PP  - PC11抢占优先级
// <0=> Default 0
#ifndef BSP_PC11_PP
#define BSP_PC11_PP 0
#endif

// <o> BSP_PC11_SP  - PC11子优先级
// <0=> Default 0
#ifndef BSP_PC11_SP
#define BSP_PC11_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PC12************************************
// <e> BSP_PC12_EN - PC12使能：功能
#ifndef BSP_PC12_EN
#define BSP_PC12_EN 0
#endif

// <o> BSP_PC12_PULL  - PC12上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PC12_PULL
#define BSP_PC12_PULL 0
#endif

// <o> BSP_PC12_MODE  - PC12模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PC12_MODE
#define BSP_PC12_MODE 0
#endif

// <o> BSP_PC12_INITSTA  - PC12初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PC12_INITSTA
#define BSP_PC12_INITSTA 0
#endif

// <o> BSP_PC12_AF  - PC12复用口
// <0=> Default AF0
#ifndef BSP_PC12_AF
#define BSP_PC12_AF 0
#endif

// <o> BSP_PC12_SPEED  - PC12速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PC12_SPEED
#define BSP_PC12_SPEED 0
#endif

// <o> BSP_PC12_PP  - PC12抢占优先级
// <0=> Default 0
#ifndef BSP_PC12_PP
#define BSP_PC12_PP 0
#endif

// <o> BSP_PC12_SP  - PC12子优先级
// <0=> Default 0
#ifndef BSP_PC12_SP
#define BSP_PC12_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PC13************************************
// <e> BSP_PC13_EN - PC13使能：功能
#ifndef BSP_PC13_EN
#define BSP_PC13_EN 0
#endif

// <o> BSP_PC13_PULL  - PC13上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PC13_PULL
#define BSP_PC13_PULL 0
#endif

// <o> BSP_PC13_MODE  - PC13模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PC13_MODE
#define BSP_PC13_MODE 0
#endif

// <o> BSP_PC13_INITSTA  - PC13初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PC13_INITSTA
#define BSP_PC13_INITSTA 0
#endif

// <o> BSP_PC13_AF  - PC13复用口
// <0=> Default AF0
#ifndef BSP_PC13_AF
#define BSP_PC13_AF 0
#endif

// <o> BSP_PC13_SPEED  - PC13速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PC13_SPEED
#define BSP_PC13_SPEED 0
#endif

// <o> BSP_PC13_PP  - PC13抢占优先级
// <0=> Default 0
#ifndef BSP_PC13_PP
#define BSP_PC13_PP 0
#endif

// <o> BSP_PC13_SP  - PC13子优先级
// <0=> Default 0
#ifndef BSP_PC13_SP
#define BSP_PC13_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PC14************************************
// <e> BSP_PC14_EN - PC14使能：功能
#ifndef BSP_PC14_EN
#define BSP_PC14_EN 0
#endif

// <o> BSP_PC14_PULL  - PC14上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PC14_PULL
#define BSP_PC14_PULL 0
#endif

// <o> BSP_PC14_MODE  - PC14模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PC14_MODE
#define BSP_PC14_MODE 0
#endif

// <o> BSP_PC14_INITSTA  - PC14初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PC14_INITSTA
#define BSP_PC14_INITSTA 0
#endif

// <o> BSP_PC14_AF  - PC14复用口
// <0=> Default AF0
#ifndef BSP_PC14_AF
#define BSP_PC14_AF 0
#endif

// <o> BSP_PC14_SPEED  - PC14速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PC14_SPEED
#define BSP_PC14_SPEED 0
#endif

// <o> BSP_PC14_PP  - PC14抢占优先级
// <0=> Default 0
#ifndef BSP_PC14_PP
#define BSP_PC14_PP 0
#endif

// <o> BSP_PC14_SP  - PC14子优先级
// <0=> Default 0
#ifndef BSP_PC14_SP
#define BSP_PC14_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PC15************************************
// <e> BSP_PC15_EN - PC15使能：功能
#ifndef BSP_PC15_EN
#define BSP_PC15_EN 0
#endif

// <o> BSP_PC15_PULL  - PC15上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PC15_PULL
#define BSP_PC15_PULL 0
#endif

// <o> BSP_PC15_MODE  - PC15模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PC15_MODE
#define BSP_PC15_MODE 0
#endif

// <o> BSP_PC15_INITSTA  - PC15初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PC15_INITSTA
#define BSP_PC15_INITSTA 0
#endif

// <o> BSP_PC15_AF  - PC15复用口
// <0=> Default AF0
#ifndef BSP_PC15_AF
#define BSP_PC15_AF 0
#endif

// <o> BSP_PC15_SPEED  - PC15速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PC15_SPEED
#define BSP_PC15_SPEED 0
#endif

// <o> BSP_PC15_PP  - PC15抢占优先级
// <0=> Default 0
#ifndef BSP_PC15_PP
#define BSP_PC15_PP 0
#endif

// <o> BSP_PC15_SP  - PC15子优先级
// <0=> Default 0
#ifndef BSP_PC15_SP
#define BSP_PC15_SP 0
#endif
// </e>
// </e>
//-------------------GPIOC结束------------------------------------------
//------------------------------GPIOD开始-------------------------------
// <e> BSP_GPIOD_EN - GPIOD使能

#ifndef BSP_GPIOD_EN
#define BSP_GPIOD_EN 0
#endif
//**********************************************************************
//*******************************PD0************************************
// <e> BSP_PD0_EN - PD0使能：功能
#ifndef BSP_PD0_EN
#define BSP_PD0_EN 0
#endif
// <o> BSP_PD0_PULL  - PD0上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PD0_PULL
#define BSP_PD0_PULL 0
#endif
// <o> BSP_PD0_MODE  - PD0模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PD0_MODE
#define BSP_PD0_MODE 0
#endif
// <o> BSP_PD0_INITSTA  - PD0初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PD0_INITSTA
#define BSP_PD0_INITSTA 0
#endif
// <o> BSP_PD0_AF  - PD0复用口
// <0=> Default AF0
#ifndef BSP_PD0_AF
#define BSP_PD0_AF 0
#endif
// <o> BSP_PD0_SPEED  - PD0速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PD0_SPEED
#define BSP_PD0_SPEED 0
#endif
// <o> BSP_PD0_PP  - PD0抢占优先级
// <0=> Default 0
#ifndef BSP_PD0_PP
#define BSP_PD0_PP 0
#endif
// <o> BSP_PD0_SP  - PD0子优先级
// <0=> Default 0
#ifndef BSP_PD0_SP
#define BSP_PD0_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PD1************************************
// <e> BSP_PD1_EN - PD1使能：功能
#ifndef BSP_PD1_EN
#define BSP_PD1_EN 0
#endif

// <o> BSP_PD1_PULL  - PD1上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PD1_PULL
#define BSP_PD1_PULL 0
#endif

// <o> BSP_PD1_MODE  - PD1模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PD1_MODE
#define BSP_PD1_MODE 0
#endif

// <o> BSP_PD1_INITSTA  - PD1初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PD1_INITSTA
#define BSP_PD1_INITSTA 0
#endif

// <o> BSP_PD1_AF  - PD1复用口
// <0=> Default AF0
#ifndef BSP_PD1_AF
#define BSP_PD1_AF 0
#endif

// <o> BSP_PD1_SPEED  - PD1速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PD1_SPEED
#define BSP_PD1_SPEED 0
#endif

// <o> BSP_PD1_PP  - PD1抢占优先级
// <0=> Default 0
#ifndef BSP_PD1_PP
#define BSP_PD1_PP 0
#endif

// <o> BSP_PD1_SP  - PD1子优先级
// <0=> Default 0
#ifndef BSP_PD1_SP
#define BSP_PD1_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PD2************************************
// <e> BSP_PD2_EN - PD2使能：功能
#ifndef BSP_PD2_EN
#define BSP_PD2_EN 0
#endif

// <o> BSP_PD2_PULL  - PD2上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PD2_PULL
#define BSP_PD2_PULL 0
#endif

// <o> BSP_PD2_MODE  - PD2模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PD2_MODE
#define BSP_PD2_MODE 0
#endif

// <o> BSP_PD2_INITSTA  - PD2初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PD2_INITSTA
#define BSP_PD2_INITSTA 0
#endif

// <o> BSP_PD2_AF  - PD2复用口
// <0=> Default AF0
#ifndef BSP_PD2_AF
#define BSP_PD2_AF 0
#endif

// <o> BSP_PD2_SPEED  - PD2速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PD2_SPEED
#define BSP_PD2_SPEED 0
#endif

// <o> BSP_PD2_PP  - PD2抢占优先级
// <0=> Default 0
#ifndef BSP_PD2_PP
#define BSP_PD2_PP 0
#endif

// <o> BSP_PD2_SP  - PD2子优先级
// <0=> Default 0
#ifndef BSP_PD2_SP
#define BSP_PD2_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PD3************************************
// <e> BSP_PD3_EN - PD3使能：功能
#ifndef BSP_PD3_EN
#define BSP_PD3_EN 0
#endif

// <o> BSP_PD3_PULL  - PD3上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PD3_PULL
#define BSP_PD3_PULL 0
#endif

// <o> BSP_PD3_MODE  - PD3模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PD3_MODE
#define BSP_PD3_MODE 0
#endif

// <o> BSP_PD3_INITSTA  - PD3初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PD3_INITSTA
#define BSP_PD3_INITSTA 0
#endif

// <o> BSP_PD3_AF  - PD3复用口
// <0=> Default AF0
#ifndef BSP_PD3_AF
#define BSP_PD3_AF 0
#endif

// <o> BSP_PD3_SPEED  - PD3速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PD3_SPEED
#define BSP_PD3_SPEED 0
#endif

// <o> BSP_PD3_PP  - PD3抢占优先级
// <0=> Default 0
#ifndef BSP_PD3_PP
#define BSP_PD3_PP 0
#endif

// <o> BSP_PD3_SP  - PD3子优先级
// <0=> Default 0
#ifndef BSP_PD3_SP
#define BSP_PD3_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PD4************************************
// <e> BSP_PD4_EN - PD4使能：功能
#ifndef BSP_PD4_EN
#define BSP_PD4_EN 0
#endif

// <o> BSP_PD4_PULL  - PD4上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PD4_PULL
#define BSP_PD4_PULL 0
#endif

// <o> BSP_PD4_MODE  - PD4模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PD4_MODE
#define BSP_PD4_MODE 0
#endif

// <o> BSP_PD4_INITSTA  - PD4初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PD4_INITSTA
#define BSP_PD4_INITSTA 0
#endif

// <o> BSP_PD4_AF  - PD4复用口
// <0=> Default AF0
#ifndef BSP_PD4_AF
#define BSP_PD4_AF 0
#endif

// <o> BSP_PD4_SPEED  - PD4速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PD4_SPEED
#define BSP_PD4_SPEED 0
#endif

// <o> BSP_PD4_PP  - PD4抢占优先级
// <0=> Default 0
#ifndef BSP_PD4_PP
#define BSP_PD4_PP 0
#endif

// <o> BSP_PD4_SP  - PD4子优先级
// <0=> Default 0
#ifndef BSP_PD4_SP
#define BSP_PD4_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PD5************************************
// <e> BSP_PD5_EN - PD5使能：功能
#ifndef BSP_PD5_EN
#define BSP_PD5_EN 0
#endif

// <o> BSP_PD5_PULL  - PD5上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PD5_PULL
#define BSP_PD5_PULL 0
#endif

// <o> BSP_PD5_MODE  - PD5模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PD5_MODE
#define BSP_PD5_MODE 0
#endif

// <o> BSP_PD5_INITSTA  - PD5初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PD5_INITSTA
#define BSP_PD5_INITSTA 0
#endif

// <o> BSP_PD5_AF  - PD5复用口
// <0=> Default AF0
#ifndef BSP_PD5_AF
#define BSP_PD5_AF 0
#endif

// <o> BSP_PD5_SPEED  - PD5速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PD5_SPEED
#define BSP_PD5_SPEED 0
#endif

// <o> BSP_PD5_PP  - PD5抢占优先级
// <0=> Default 0
#ifndef BSP_PD5_PP
#define BSP_PD5_PP 0
#endif

// <o> BSP_PD5_SP  - PD5子优先级
// <0=> Default 0
#ifndef BSP_PD5_SP
#define BSP_PD5_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PD6************************************
// <e> BSP_PD6_EN - PD6使能：功能
#ifndef BSP_PD6_EN
#define BSP_PD6_EN 0
#endif

// <o> BSP_PD6_PULL  - PD6上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PD6_PULL
#define BSP_PD6_PULL 0
#endif

// <o> BSP_PD6_MODE  - PD6模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PD6_MODE
#define BSP_PD6_MODE 0
#endif

// <o> BSP_PD6_INITSTA  - PD6初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PD6_INITSTA
#define BSP_PD6_INITSTA 0
#endif

// <o> BSP_PD6_AF  - PD6复用口
// <0=> Default AF0
#ifndef BSP_PD6_AF
#define BSP_PD6_AF 0
#endif

// <o> BSP_PD6_SPEED  - PD6速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PD6_SPEED
#define BSP_PD6_SPEED 0
#endif

// <o> BSP_PD6_PP  - PD6抢占优先级
// <0=> Default 0
#ifndef BSP_PD6_PP
#define BSP_PD6_PP 0
#endif

// <o> BSP_PD6_SP  - PD6子优先级
// <0=> Default 0
#ifndef BSP_PD6_SP
#define BSP_PD6_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PD7************************************
// <e> BSP_PD7_EN - PD7使能：功能
#ifndef BSP_PD7_EN
#define BSP_PD7_EN 0
#endif

// <o> BSP_PD7_PULL  - PD7上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PD7_PULL
#define BSP_PD7_PULL 0
#endif

// <o> BSP_PD7_MODE  - PD7模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PD7_MODE
#define BSP_PD7_MODE 0
#endif

// <o> BSP_PD7_INITSTA  - PD7初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PD7_INITSTA
#define BSP_PD7_INITSTA 0
#endif

// <o> BSP_PD7_AF  - PD7复用口
// <0=> Default AF0
#ifndef BSP_PD7_AF
#define BSP_PD7_AF 0
#endif

// <o> BSP_PD7_SPEED  - PD7速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PD7_SPEED
#define BSP_PD7_SPEED 0
#endif

// <o> BSP_PD7_PP  - PD7抢占优先级
// <0=> Default 0
#ifndef BSP_PD7_PP
#define BSP_PD7_PP 0
#endif

// <o> BSP_PD7_SP  - PD7子优先级
// <0=> Default 0
#ifndef BSP_PD7_SP
#define BSP_PD7_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PD8************************************
// <e> BSP_PD8_EN - PD8使能：功能
#ifndef BSP_PD8_EN
#define BSP_PD8_EN 0
#endif

// <o> BSP_PD8_PULL  - PD8上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PD8_PULL
#define BSP_PD8_PULL 0
#endif

// <o> BSP_PD8_MODE  - PD8模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PD8_MODE
#define BSP_PD8_MODE 0
#endif

// <o> BSP_PD8_INITSTA  - PD8初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PD8_INITSTA
#define BSP_PD8_INITSTA 0
#endif

// <o> BSP_PD8_AF  - PD8复用口
// <0=> Default AF0
#ifndef BSP_PD8_AF
#define BSP_PD8_AF 0
#endif

// <o> BSP_PD8_SPEED  - PD8速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PD8_SPEED
#define BSP_PD8_SPEED 0
#endif

// <o> BSP_PD8_PP  - PD8抢占优先级
// <0=> Default 0
#ifndef BSP_PD8_PP
#define BSP_PD8_PP 0
#endif

// <o> BSP_PD8_SP  - PD8子优先级
// <0=> Default 0
#ifndef BSP_PD8_SP
#define BSP_PD8_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PD9************************************
// <e> BSP_PD9_EN - PD9使能：功能
#ifndef BSP_PD9_EN
#define BSP_PD9_EN 0
#endif

// <o> BSP_PD9_PULL  - PD9上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PD9_PULL
#define BSP_PD9_PULL 0
#endif

// <o> BSP_PD9_MODE  - PD9模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PD9_MODE
#define BSP_PD9_MODE 0
#endif

// <o> BSP_PD9_INITSTA  - PD9初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PD9_INITSTA
#define BSP_PD9_INITSTA 0
#endif

// <o> BSP_PD9_AF  - PD9复用口
// <0=> Default AF0
#ifndef BSP_PD9_AF
#define BSP_PD9_AF 0
#endif

// <o> BSP_PD9_SPEED  - PD9速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PD9_SPEED
#define BSP_PD9_SPEED 0
#endif

// <o> BSP_PD9_PP  - PD9抢占优先级
// <0=> Default 0
#ifndef BSP_PD9_PP
#define BSP_PD9_PP 0
#endif

// <o> BSP_PD9_SP  - PD9子优先级
// <0=> Default 0
#ifndef BSP_PD9_SP
#define BSP_PD9_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PD10************************************
// <e> BSP_PD10_EN - PD10使能：功能
#ifndef BSP_PD10_EN
#define BSP_PD10_EN 0
#endif

// <o> BSP_PD10_PULL  - PD10上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PD10_PULL
#define BSP_PD10_PULL 0
#endif

// <o> BSP_PD10_MODE  - PD10模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PD10_MODE
#define BSP_PD10_MODE 0
#endif

// <o> BSP_PD10_INITSTA  - PD10初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PD10_INITSTA
#define BSP_PD10_INITSTA 0
#endif

// <o> BSP_PD10_AF  - PD10复用口
// <0=> Default AF0
#ifndef BSP_PD10_AF
#define BSP_PD10_AF 0
#endif

// <o> BSP_PD10_SPEED  - PD10速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PD10_SPEED
#define BSP_PD10_SPEED 0
#endif

// <o> BSP_PD10_PP  - PD10抢占优先级
// <0=> Default 0
#ifndef BSP_PD10_PP
#define BSP_PD10_PP 0
#endif

// <o> BSP_PD10_SP  - PD10子优先级
// <0=> Default 0
#ifndef BSP_PD10_SP
#define BSP_PD10_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PD11************************************
// <e> BSP_PD11_EN - PD11使能：功能
#ifndef BSP_PD11_EN
#define BSP_PD11_EN 0
#endif

// <o> BSP_PD11_PULL  - PD11上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PD11_PULL
#define BSP_PD11_PULL 0
#endif

// <o> BSP_PD11_MODE  - PD11模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PD11_MODE
#define BSP_PD11_MODE 0
#endif

// <o> BSP_PD11_INITSTA  - PD11初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PD11_INITSTA
#define BSP_PD11_INITSTA 0
#endif

// <o> BSP_PD11_AF  - PD11复用口
// <0=> Default AF0
#ifndef BSP_PD11_AF
#define BSP_PD11_AF 0
#endif

// <o> BSP_PD11_SPEED  - PD11速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PD11_SPEED
#define BSP_PD11_SPEED 0
#endif

// <o> BSP_PD11_PP  - PD11抢占优先级
// <0=> Default 0
#ifndef BSP_PD11_PP
#define BSP_PD11_PP 0
#endif

// <o> BSP_PD11_SP  - PD11子优先级
// <0=> Default 0
#ifndef BSP_PD11_SP
#define BSP_PD11_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PD12************************************
// <e> BSP_PD12_EN - PD12使能：功能
#ifndef BSP_PD12_EN
#define BSP_PD12_EN 0
#endif

// <o> BSP_PD12_PULL  - PD12上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PD12_PULL
#define BSP_PD12_PULL 0
#endif

// <o> BSP_PD12_MODE  - PD12模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PD12_MODE
#define BSP_PD12_MODE 0
#endif

// <o> BSP_PD12_INITSTA  - PD12初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PD12_INITSTA
#define BSP_PD12_INITSTA 0
#endif

// <o> BSP_PD12_AF  - PD12复用口
// <0=> Default AF0
#ifndef BSP_PD12_AF
#define BSP_PD12_AF 0
#endif

// <o> BSP_PD12_SPEED  - PD12速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PD12_SPEED
#define BSP_PD12_SPEED 0
#endif

// <o> BSP_PD12_PP  - PD12抢占优先级
// <0=> Default 0
#ifndef BSP_PD12_PP
#define BSP_PD12_PP 0
#endif

// <o> BSP_PD12_SP  - PD12子优先级
// <0=> Default 0
#ifndef BSP_PD12_SP
#define BSP_PD12_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PD13************************************
// <e> BSP_PD13_EN - PD13使能：功能
#ifndef BSP_PD13_EN
#define BSP_PD13_EN 0
#endif

// <o> BSP_PD13_PULL  - PD13上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PD13_PULL
#define BSP_PD13_PULL 0
#endif

// <o> BSP_PD13_MODE  - PD13模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PD13_MODE
#define BSP_PD13_MODE 0
#endif

// <o> BSP_PD13_INITSTA  - PD13初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PD13_INITSTA
#define BSP_PD13_INITSTA 0
#endif

// <o> BSP_PD13_AF  - PD13复用口
// <0=> Default AF0
#ifndef BSP_PD13_AF
#define BSP_PD13_AF 0
#endif

// <o> BSP_PD13_SPEED  - PD13速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PD13_SPEED
#define BSP_PD13_SPEED 0
#endif

// <o> BSP_PD13_PP  - PD13抢占优先级
// <0=> Default 0
#ifndef BSP_PD13_PP
#define BSP_PD13_PP 0
#endif

// <o> BSP_PD13_SP  - PD13子优先级
// <0=> Default 0
#ifndef BSP_PD13_SP
#define BSP_PD13_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PD14************************************
// <e> BSP_PD14_EN - PD14使能：功能
#ifndef BSP_PD14_EN
#define BSP_PD14_EN 0
#endif

// <o> BSP_PD14_PULL  - PD14上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PD14_PULL
#define BSP_PD14_PULL 0
#endif

// <o> BSP_PD14_MODE  - PD14模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PD14_MODE
#define BSP_PD14_MODE 0
#endif

// <o> BSP_PD14_INITSTA  - PD14初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PD14_INITSTA
#define BSP_PD14_INITSTA 0
#endif

// <o> BSP_PD14_AF  - PD14复用口
// <0=> Default AF0
#ifndef BSP_PD14_AF
#define BSP_PD14_AF 0
#endif

// <o> BSP_PD14_SPEED  - PD14速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PD14_SPEED
#define BSP_PD14_SPEED 0
#endif

// <o> BSP_PD14_PP  - PD14抢占优先级
// <0=> Default 0
#ifndef BSP_PD14_PP
#define BSP_PD14_PP 0
#endif

// <o> BSP_PD14_SP  - PD14子优先级
// <0=> Default 0
#ifndef BSP_PD14_SP
#define BSP_PD14_SP 0
#endif
// </e>
//**********************************************************************
//*******************************PD15************************************
// <e> BSP_PD15_EN - PD15使能：功能
#ifndef BSP_PD15_EN
#define BSP_PD15_EN 0
#endif

// <o> BSP_PD15_PULL  - PD15上下拉定义
// <0=> Default No_Pull
// <1=> Pull_Up
// <2=> Pull_Down
#ifndef BSP_PD15_PULL
#define BSP_PD15_PULL 0
#endif

// <o> BSP_PD15_MODE  - PD15模式定义
// <0=> Default 模拟输入 Analog
// <1=> 浮空输入 Floating
// <2=> 推挽输出 Out_PP
// <3=> 开漏输出 Out_OD
// <4=> 推挽复用 AF_PP
// <5=> 开漏复用 AF_OD
// <6=> 中断上升沿 IT_Rising
// <7=> 中断下降沿 IT_Falling
// <8=> 中断双边沿 IT_Rising_Falling
#ifndef BSP_PD15_MODE
#define BSP_PD15_MODE 0
#endif

// <o> BSP_PD15_INITSTA  - PD15初始状态（仅输出模式使用）
// <0=> Default 低电平
// <1=> 高电平
#ifndef BSP_PD15_INITSTA
#define BSP_PD15_INITSTA 0
#endif

// <o> BSP_PD15_AF  - PD15复用口
// <0=> Default AF0
#ifndef BSP_PD15_AF
#define BSP_PD15_AF 0
#endif

// <o> BSP_PD15_SPEED  - PD15速率
// <0=> Default 高速
// <1=> 低速
#ifndef BSP_PD15_SPEED
#define BSP_PD15_SPEED 0
#endif

// <o> BSP_PD15_PP  - PD15抢占优先级
// <0=> Default 0
#ifndef BSP_PD15_PP
#define BSP_PD15_PP 0
#endif

// <o> BSP_PD15_SP  - PD15子优先级
// <0=> Default 0
#ifndef BSP_PD15_SP
#define BSP_PD15_SP 0
#endif
// </e>
// </e>
//-------------------GPIOD结束------------------------------------------
// </h> 
//===================GPIO模块结束=======================================

//===================UART模块开始=======================================
//说明：默认不使用CTS、RTS、CK==========================================
// <h> UART模块 

// <e> BSP_UART1_EN - UART1模块使能
#ifndef BSP_UART1_EN
#define BSP_UART1_EN 0
#endif
// <o> BSP_UART1_TX_GPIO  - UART1_TX管脚选择
// <0=> Default PA4
// <1=> PA9
// <2=> PB6
// <3=> PB8
#ifndef BSP_UART1_TX_GPIO
#define BSP_UART1_TX_GPIO 0
#endif
// <o> BSP_UART1_RX_GPIO  - UART1_RX管脚选择
// <0=> Default PA5
// <1=> PA10
// <2=> PB7
#ifndef BSP_UART1_RX_GPIO
#define BSP_UART1_RX_GPIO 0
#endif
// </e>

// <e> BSP_UART2_EN -UART2模块使能
#ifndef BSP_UART2_EN
#define BSP_UART2_EN 0
#endif
// <o> BSP_UART2_TX_GPIO  - UART2_TX管脚选择
// <0=> Default PA2
// <1=> PB4
// <2=> PD14
#ifndef BSP_UART2_TX_GPIO
#define BSP_UART2_TX_GPIO 0
#endif
// <o> BSP_UART2_RX_GPIO  - UART2_RX管脚选择
// <0=> Default PA3
// <1=> PB5
// <2=> PD15
#ifndef BSP_UART2_RX_GPIO
#define BSP_UART2_RX_GPIO 0
#endif
// </e>

// <e> BSP_UART3_EN -UART3模块使能
#ifndef BSP_UART3_EN
#define BSP_UART3_EN 0
#endif
// <o> BSP_UART3_TX_GPIO  - UART3_TX管脚选择
// <0=> Default PB10
// <1=> PC10
#ifndef BSP_UART3_TX_GPIO
#define BSP_UART3_TX_GPIO 0
#endif
// <o> BSP_UART3_RX_GPIO  - UART3_RX管脚选择
// <0=> Default PB11
// <1=> PC11
#ifndef BSP_UART3_RX_GPIO
#define BSP_UART3_RX_GPIO 0
#endif
// </e>

// <e> BSP_UART4_EN -UART4模块使能
#ifndef BSP_UART4_EN
#define BSP_UART4_EN 0
#endif
// <o> BSP_UART4_TX_GPIO  - UART4_TX管脚选择
// <0=> Default PB0
// <1=> PB14
// <2=> PC10
// <3=> PD13
#ifndef BSP_UART4_TX_GPIO
#define BSP_UART4_TX_GPIO 0
#endif
// <o> BSP_UART4_RX_GPIO  - UART4_RX管脚选择
// <0=> Default PB1
// <1=> PB15
// <2=> PC11
// <3=> PD12
#ifndef BSP_UART4_RX_GPIO
#define BSP_UART4_RX_GPIO 0
#endif
// </e>

// <e> BSP_UART5_EN -UART5模块使能
#ifndef BSP_UART5_EN
#define BSP_UART5_EN 1
#endif
// <o> BSP_UART5_TX_GPIO  - UART5_TX管脚选择
// <0=> Default PB4
// <1=> PB8
// <2=> PC12
#ifndef BSP_UART5_TX_GPIO
#define BSP_UART5_TX_GPIO 1
#endif
// <o> BSP_UART5_RX_GPIO  - UART5_RX管脚选择
// <0=> Default PB5
// <1=> PB9
// <2=> PD2
#ifndef BSP_UART5_RX_GPIO
#define BSP_UART5_RX_GPIO 1
#endif
// </e>

// </h>
//===================UART模块结束=======================================



//===================CAN模块开始========================================
//说明：CAN中断、FIFO、PP、SP等待待优化=================================
// <h> CAN模块 
// <e> BSP_CAN_EN -CAN模块使能
#ifndef BSP_CAN_EN
#define BSP_CAN_EN 0
#endif

// <o> BSP_CAN_RX_GPIO - CAN_RX管脚
// <0=> Default PA11
// <1=> PB8
#ifndef BSP_CAN_RX_GPIO
#define BSP_CAN_RX_GPIO 0
#endif

// <o> BSP_CAN_TX_GPIO - CAN_TX管脚
// <0=> Default PA12
// <1=> PB9
#ifndef BSP_CAN_TX_GPIO
#define BSP_CAN_TX_GPIO 0
#endif

// <o> BSP_CAN_AF - CAN复用
// <0=> Default GPIO_AF1_CAN
// <1=> GPIO_AF5_CAN
#ifndef BSP_CAN_AF
#define BSP_CAN_AF 0
#endif



// <o> BSP_CAN_BAUDRATE - CAN波特率
// <0=> 100K
// <1=> 125K
// <2=> Default 250K
// <3=> 500K
// <4=> 1M
#ifndef BSP_CAN_BAUDRATE
#define BSP_CAN_BAUDRATE 2
#endif

// </e>
// </h>
//===================CAN模块结束========================================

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
#define BSP_ADC_IN2_EN 0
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
#define BSP_ADC_IN7_EN 1
#endif
// </e>
// <e> BSP_ADC_IN8_EN - 通道8(PA7)使能，功能：
#ifndef BSP_ADC_IN8_EN
#define BSP_ADC_IN8_EN 1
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

//===================FLASH模块开始======================================
// <h> FLASH模块
// <e> BSP_FLASH_EN - FLASH模块使能
#ifndef BSP_FLASH_EN
#define BSP_FLASH_EN 1
#endif
// </e>
// </h>
//===================FLASH模块结束======================================

//===================HWI2C模块开始======================================
//说明：非SMBus模式，未使用I2C_SMBA=====================================
// <h> HWI2C模块 - 硬件I2C

// <o> BSP_HWI2C_TIMEOUT_CNT - HWI2C超时计数：具体值待测试，目前设成0x1000
#ifndef BSP_HWI2C_TIMEOUT_CNT
#define BSP_HWI2C_TIMEOUT_CNT 4096
#endif

// <e> BSP_HWI2C1_EN - HWI2C1模块使能
#ifndef BSP_HWI2C1_EN
#define BSP_HWI2C1_EN 0
#endif

// <o> BSP_HWI2C1_BAUDRATE  - HWI2C1波特率
// <0=> Default 100K
// <1=> 250K
// <2=> 400K
#ifndef BSP_HWI2C1_BAUDRATE
#define BSP_HWI2C1_BAUDRATE 0
#endif

// <o> BSP_HWI2C1_MASTER_ADDR - HWI2C1做主机时的地址，0~127 (预留)
#ifndef BSP_HWI2C1_MASTER_ADDR
#define BSP_HWI2C1_MASTER_ADDR 0
#endif

// <o> BSP_HWI2C1_SCL_GPIO  - HWI2C1_SCL管脚选择
// <0=> Default PA4
// <1=> PA15
// <2=> PB6
// <3=> PB8
// <4=> PC0
// <5=> PC4
// <6=> PD13
#ifndef BSP_HWI2C1_SCL_GPIO
#define BSP_HWI2C1_SCL_GPIO 0
#endif

// <o> BSP_HWI2C1_SDA_GPIO  - HWI2C1_SDA管脚选择
// <0=> Default PA5
// <1=> PA14
// <2=> PB7
// <3=> PB9
// <4=> PC1
// <5=> PC5
// <6=> PD12
#ifndef BSP_HWI2C1_SDA_GPIO
#define BSP_HWI2C1_SDA_GPIO 0
#endif

// </e>

// <e> BSP_HWI2C2_EN - HWI2C2模块使能
#ifndef BSP_HWI2C2_EN
#define BSP_HWI2C2_EN 1
#endif

// <o> BSP_HWI2C2_BAUDRATE  - HWI2C2波特率
// <0=> Default 100K
// <1=> 250K
// <2=> 400K
#ifndef BSP_HWI2C2_BAUDRATE
#define BSP_HWI2C2_BAUDRATE 0
#endif

// <o> BSP_HWI2C2_MASTER_ADDR - HWI2C2做主机时的地址，0~127 (预留)
#ifndef BSP_HWI2C2_MASTER_ADDR
#define BSP_HWI2C2_MASTER_ADDR 0
#endif

// <o> BSP_HWI2C2_SCL_GPIO  - HWI2C2_SCL管脚选择
// <0=> Default PA3
// <1=> PA9
// <2=> PB10
// <3=> PB13
// <4=> PD15
#ifndef BSP_HWI2C2_SCL_GPIO
#define BSP_HWI2C2_SCL_GPIO 1
#endif

// <o> BSP_HWI2C2_SDA_GPIO  - HWI2C2_SDA管脚选择
// <0=> Default PA2
// <1=> PA8
// <2=> PA10
// <3=> PB11
// <4=> PB14
// <5=> PD14
#ifndef BSP_HWI2C2_SDA_GPIO
#define BSP_HWI2C2_SDA_GPIO 2
#endif


// </e>
// </h>
//===================HWI2C模块结束======================================

//===================IWDG模块开始=======================================
// <h> IWDG模块 - 内部看门狗
// <e> BSP_IWDG_EN - IWDG模块使能
#ifndef BSP_IWDG_EN
#define BSP_IWDG_EN 1
#endif
// </e>
// </h>
//===================IWDG模块结束=======================================


// <<< end of configuration section >>>
#endif //PROJECTCONFIG_H

