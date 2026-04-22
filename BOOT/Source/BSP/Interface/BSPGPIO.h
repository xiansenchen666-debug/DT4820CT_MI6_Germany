//======================================Copyright(c)===========================================
//                               欣动能源科技股份有限公司
//                                      产品研发部
//                                      软件部 
//--------------------------------------文件信息-----------------------------------------------
//文件名:  BSPGPIO.h
//创建人:  谢皓文
//时  间:  
//功  能:  GPIO驱动模块
//说  明:  对GPIO控制的一些操作
//=============================================================================================
#ifndef __BSPGPIO_H__
#define __BSPGPIO_H__

//=============================================================================================
//包含头文件
//=============================================================================================
#include "n32l40x.h"
#include "n32l40x_gpio.h"
#include "n32l40x_rcc.h"
//=============================================================================================
//宏参数设定
//=============================================================================================	
//=============================================================================================
//定义数据类型
//=============================================================================================
//I/O端口名称
typedef	enum				
{ 							
	PORT_A = 0, 
	PORT_B,
	PORT_C,
	PORT_D,
	PORT_E,
	PORT_F,
	PORT_G,
	PORT_ALL,
	PORT_NUM
}e_PortGroup;

//I/O端口名称
typedef	enum				
{ 							
	BIT0 = 0, 
	BIT1,
	BIT2,
	BIT3,
	BIT4,
	BIT5,
	BIT6,
	BIT7,
	BIT8,
	BIT9,
	BIT10,
	BIT11,
	BIT12,
	BIT13,
	BIT14,
	BIT15,
	BITALL
}e_PortBit;

//I/O端口模式
typedef enum
{
	eIN_A = 0,			//模拟输入
	eIN_FLOATING,		//浮空输入
	eIN_PD,					//下拉输入
	eIN_PU,					//上拉输入
	eOUT_OD,				//开漏输出
	eOUT_PP,				//推挽输出
	eAF_OD,					//开漏复用
	eAF_PP,					//推挽复用
	eAF_PU,					//推挽上拉
	eIN_IT_RISING,	//输入中断模式，上升沿触发
	eIN_IT_FALLING, //输入中断模式，下降沿触发
	eIN_IT_RISING_FALLING,	//输入中断模式，边沿触发
	ePORTMODENUM
}e_PortMode;

//I/O状态
typedef enum
{
    eIO_LOW  = 0,			//低电平
    eIO_HIGH = 1,		    //高电平
	  
    eIOSTATENUM				//IO状态数目
}e_PortLevel;

//外部中断触发方式
typedef enum
{
    eRISE_EDGE = 0,	 //上升沿
		eFALL_EDGE = 1,  //下降沿
		eDOUBLE_EDGE = 2 //双边沿
}e_IntruptTrig;

//输入输出
typedef enum
{
		GPIO_OutPut = 1,
		GPIO_Input = 0,
}e_GPIOCio;

//定义GPIO配置数据类型
typedef struct
{
		GPIO_ModeType paramode; //模拟、输入、输出、复用
		GPIO_PuPdType pupd;		 //浮空、上拉、下拉
}t_GPIOCfg;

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

//=============================================================================================
//声明接口函数
//=============================================================================================
//=============================================================================================
//函数名称	: void GPIORccConfig(void)
//输入参数	: void
//输出参数	: void
//返回值		：void
//函数功能	: 配置初始化GPIO的时钟
//注意事项	:  
//=============================================================================================
extern void GPIORccConfig(void);
//=============================================================================================
//函数名称	: u8 IOSetDir(e_PortGroup port, u8 pin, u8 direct)
//输入参数	: port 端口号
//					pin	 引脚号
//					direct 0：浮空输入 1：推挽输出
//输出参数	: FALSE 配置失败，TRUE 配置成功
//函数功能	: IO引脚初始化
//注意事项	:  
//=============================================================================================
//extern u8 IOSetDir(e_PortGroup port, u8 pin, u8 direct);

//=============================================================================================
//函数名称	: u8 IOSetMultiMode(e_PortGroup port, u8 pin, u32 mode, u32 alt)
//输入参数	: port 端口号
//						pin	 引脚号
//						mode 输入/输出模式
//输出参数	: FALSE 配置失败，TRUE 配置成功
//函数功能	: IO引脚初始化（多重模式）
//注意事项	:  
//=============================================================================================
extern u8 IOSetMultiMode(e_PortGroup port, u8 pin, u32 mode, u32 alt);

////=============================================================================================
////函数名称	: u8 IOGetInputState(e_PortGroup port, u8 pin);
////输入参数	: port 	端口号
////					pin	 	引脚号
////输出参数	: 0:低电平 1:高电平
////函数功能	: 获得输入IO引脚电平状态
////注意事项	:	
////=============================================================================================
//extern u8 IOGetInputState(e_PortGroup port, u8 pin);

////=============================================================================================
////函数名称	: void IOCtrlOutputPort(e_PortGroup port, u8 pin, e_PortLevel state)
////输入参数	: port 	端口号
////					pin	 	引脚号
////					state 电平状态
////输出参数	: void
////函数功能	: 控制输出IO口输出高低电平
////注意事项	: 
////=============================================================================================
//extern void IOCtrlOutputPort(e_PortGroup port, u8 pin, e_PortLevel state);

////=============================================================================================
////函数名称	: u8 IOGetOutputState(e_PortGroup port, u8 pin)
////输入参数	: port 端口号 pin	 引脚号
////输出参数	: 0:低电平 1:高电平
////函数功能	: 获取输出IO口当前电平状态
////注意事项	:	
////=============================================================================================
//extern u8 IOGetOutputState(e_PortGroup port, u8 pin);


extern void BSP_gpioInOutInit(const tGPIOInitType* BSPGPIOInit,u8 len);
#endif	//__BSPGPIO_H__
