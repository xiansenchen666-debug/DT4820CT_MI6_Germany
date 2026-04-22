//======================================Copyright(c)===========================================
//                               欣动能源科技股份有限公司
//                                      产品研发部
//                                      软件部 
//--------------------------------------文件信息-----------------------------------------------
//文件名:  BSPGPIO.c
//创建人:  谢皓文
//时  间:  
//功  能:  GPIO驱动模块
//说  明:  对GPIO控制的一些操作
//=============================================================================================

//=============================================================================================
//包含头文件
//=============================================================================================

#include "BSPGPIO.h"

//=============================================================================================
//定义全局变量
//=============================================================================================
static const t_GPIOCfg sGpioCfgType[ePORTMODENUM] = {
																							 {GPIO_Mode_Analog,	GPIO_No_Pull},						//模拟输入模式
																							 {GPIO_Mode_Input,	GPIO_No_Pull},						//浮空输入模式
																							 {GPIO_Mode_Input,	GPIO_Pull_Down},	 				//下拉输入模式
																							 {GPIO_Mode_Input,	GPIO_Pull_Up},						//上拉输入模式
																							 {GPIO_Mode_Out_OD, GPIO_No_Pull},						//开漏输出模式
																							 {GPIO_Mode_Out_PP, GPIO_No_Pull},						//推挽输出模式
																							 {GPIO_Mode_AF_OD,	GPIO_No_Pull},						//开漏复用模式
																							 {GPIO_Mode_AF_PP,	GPIO_No_Pull},						//推挽复用模式
																							 {GPIO_Mode_AF_PP,	GPIO_Pull_Up},						//推挽上拉模式
																							 {GPIO_Mode_IT_Rising,	GPIO_No_Pull},				//上升沿输入中断模式
																							 {GPIO_Mode_IT_Falling,	GPIO_No_Pull},				//下降沿输入中断模式
																							 {GPIO_Mode_IT_Rising_Falling,	GPIO_No_Pull}	//边沿输入中断模式	
																							};																					
//============================================================================s=================
//声明静态函数
//=============================================================================================
static GPIO_Module* GetGPIOPort(u8 port);
static u16 GetGPIOPin(u8 pin);

//=============================================================================================
//定义接口函数
//=============================================================================================		
//=============================================================================================
//函数名称	: void GPIORccConfig(void)
//输入参数	: void
//输出参数	: void
//返回值		：void
//函数功能	: 配置初始化GPIO的时钟
//注意事项	:  
//=============================================================================================
void GPIORccConfig(void)
{
		RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOA, ENABLE);		//使能GPIOA时钟
		RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOB, ENABLE);		//使能GPIOB时钟
}
																						
////=============================================================================================
////函数名称	: u8 IOSetDir(eGPIOPORT port, u8 pin, u8 direct)
////输入参数	: eGPIOPORT port 端口号
////						u8 pin	 引脚号
////						u8 direct 0：浮空输入 1：推挽输出
////输出参数	: void
////返回值		：false 配置失败，true 配置成功
////函数功能	: IO引脚初始化
////注意事项	:  
////=============================================================================================
//u8 IOSetDir(e_PortGroup port, u8 pin, u8 direct)
//{
//    GPIO_InitType gpio_InitType;
//		GPIO_ModeType mode = GPIO_Mode_Analog;	
//		GPIO_PuPdType pupd = GPIO_No_Pull;
//    GPIO_Module* gpioport = GPIOA;
//    u16 gpiopin = GPIO_PIN_0;
//		u8 setStartPort = PORT_A;
//		u8 setEndPort = PORT_D;
//		u8 portnum = 0;
//	
//		/*-----------------------错误诊断---------------------------------*/
//    if((port >= PORT_NUM) || (pin >= BITALL) || (direct > 1))//判断IO口是否越界
//    {
//        return false;
//    }
//		/*-----------------------初始化数据---------------------------------*/
//		GPIO_InitStruct(&gpio_InitType);
//	
//		/*-----------------------GPIO配置选择-----------------------------*/
//		/*PIN脚选择*/
//		if(pin == BITALL)//选择引脚
//		{
//				gpiopin = GPIO_PIN_ALL;
//		}
//		else
//		{
//        gpiopin = GetGPIOPin(pin);
//		}

//		/*配置输出方式*/
//    if(direct)
//    {
//        mode = GPIO_Mode_Out_PP;
//				pupd = GPIO_No_Pull;
//    }
//    else
//    {
//        mode = GPIO_Mode_Input;
//				pupd = GPIO_No_Pull;
//    }
//		
//		/*端口选择*/
//		if(port == PORT_ALL)
//		{
//				setStartPort = PORT_A;
//				setEndPort = PORT_D;
//		}
//		else
//		{		
//				setStartPort = port;
//				setEndPort = port;
//		}
//		
//		/*-----------------------GPIO内容配置-----------------------------*/
//		for(portnum = setStartPort; portnum <= setEndPort; portnum++)
//		{
//				gpioport = GetGPIOPort(portnum);
//				gpio_InitType.Pin = gpiopin;							//Pin脚
//				gpio_InitType.GPIO_Mode = mode;						//模式
//				gpio_InitType.GPIO_Pull = pupd;						//上拉方式
//				gpio_InitType.GPIO_Slew_Rate =	GPIO_Slew_Rate_High;	//速率
//				GPIO_InitPeripheral(gpioport, &gpio_InitType);
//		}
//		
//    return true;
//}

//=============================================================================================
//函数名称	: u8 IOSetMultiMode(e_PortGroup port, u8 pin, u32 mode, u32 alt)
//输入参数	: e_PortGroup port 端口号
//						u8 pin	 引脚号
//						u32 mode 输入/输出模式
//						u32 alt 设备端口号
//输出参数	: FALSE 配置失败，TRUE 配置成功
//函数功能	: IO引脚初始化（多重模式）
//注意事项	:  
//=============================================================================================
u8 IOSetMultiMode(e_PortGroup port, u8 pin, u32 mode, u32 alt)
{
    GPIO_InitType gpio_InitType;
    GPIO_Module* gpioport = GPIOA;
    u16 gpiopin = GPIO_PIN_0;
		u8 setStartPort = PORT_A;
		u8 setEndPort = PORT_D;
		u8 portnum = 0;
	
		/*-----------------------错误诊断---------------------------------*/
    if((port >= PORT_NUM) || (pin > BITALL) || (mode >= ePORTMODENUM))	//判断参数是否越界
    {
        return false;
    }
		
		if(ePORTMODENUM <= mode)		//判断当前模式是否存在
		{
				return false;
		}
		/*-----------------------初始化数据---------------------------------*/
		GPIO_InitStruct(&gpio_InitType);
		
		/*-----------------------GPIO配置选择-----------------------------*/
		/*PIN脚选择*/
		if(pin == BITALL)
		{
				gpiopin = GPIO_PIN_ALL;
		}
		else
		{
				gpiopin = GetGPIOPin(pin);
		}
		
		/*端口选择*/
		if(port == PORT_ALL)
		{
				setStartPort = PORT_A;
				setEndPort = PORT_D;
		}
		else
		{		
				setStartPort = port;
				setEndPort = port;
		}

		/*-----------------------GPIO内容配置-----------------------------*/
		for(portnum = setStartPort; portnum <= setEndPort; portnum++)
		{
				gpioport = GetGPIOPort(portnum);
				gpio_InitType.Pin = gpiopin;
				gpio_InitType.GPIO_Mode = sGpioCfgType[mode].paramode;
				gpio_InitType.GPIO_Pull = sGpioCfgType[mode].pupd;
				gpio_InitType.GPIO_Slew_Rate =	GPIO_Slew_Rate_High;
				gpio_InitType.GPIO_Alternate =  alt;
				GPIO_InitPeripheral(gpioport, &gpio_InitType);
		}
		
    return true;
}


////=============================================================================================
////函数名称	: u8 IOGetInputState(GPIO_TypeDef* port, uint16_t pin)
////输入参数	: port 	端口号
////					pin	 	引脚号
////输出参数	: 0:低电平 1:高电平
////函数功能	: 获得输入IO引脚电平状态
////注意事项	:	
////=============================================================================================
//u8 IOGetInputState(e_PortGroup port, u8 pin)
//{
//    GPIO_Module* gpioport = GPIOA;
//    u16 gpiopin = GPIO_PIN_0;
//    u8 state = 0;
//	
//    gpioport = GetGPIOPort(port);
//    gpiopin = GetGPIOPin(pin);				 
//    state = GPIO_ReadInputDataBit(gpioport, gpiopin);	
//		
//    return(state);
//}

////=============================================================================================
////函数名称	: void IOCtrlOutputPort(GPIO_TypeDef* port, uint16_t pin, ENUM_PORT_LEVEL state)
////输入参数	: port 	端口号
////					pin	 	引脚号
////					state 电平状态
////输出参数	: void
////函数功能	: 控制输出IO口输出高低电平
////注意事项	: 
////=============================================================================================
//void IOCtrlOutputPort(e_PortGroup port, u8 pin, e_PortLevel state)
//{
//    GPIO_Module* gpioport = GPIOA;
//    u16 gpiopin = GPIO_PIN_0;
// 
//    gpioport = GetGPIOPort(port);
//    gpiopin = GetGPIOPin(pin);	

//    GPIO_WriteBit(gpioport, gpiopin, (Bit_OperateType)state);	
//}

////=============================================================================================
////函数名称	: u8 IOGetOutputState(eGPIOPORT port, u8 pin)
////输入参数	: port 端口号
////					pin	 引脚号
////输出参数	: 0:低电平 1:高电平
////函数功能	: 获取输出IO口当前电平状态
////注意事项	:	
////=============================================================================================
//u8 IOGetOutputState(e_PortGroup port, u8 pin)
//{
//    GPIO_Module* gpioport = GPIOA;
//    u16 gpiopin = GPIO_PIN_0;
//    u8 state = 0;
//	
//    gpioport = GetGPIOPort(port);
//    gpiopin = GetGPIOPin(pin);		

//		GPIO_ReadOutputDataBit(gpioport, gpiopin);

//    return(state);
//}

//=============================================================================================
//定义静态函数
//=============================================================================================
//=============================================================================================
//函数名称	: static GPIO_TypeDef* GetGPIOPort(u8 port)
//输入参数	: port 输入的port
//输出参数	: gpioport 对应的GPIOPORT GPIOA -- 0x00, GPIOB -- 0x01 ...
//函数功能	: 获取对应的GPIO端口标号
//注意事项	:	
//=============================================================================================
static GPIO_Module* GetGPIOPort(u8 port)
{
    GPIO_Module* gpioport = GPIOA;
		u32 buffer = 0;

		if(port >= PORT_NUM)
		{
				return GPIOA;
		}

		buffer = 0x400 * port; 
	
    gpioport = (GPIO_Module*)(GPIOA_BASE + buffer);
	
    return gpioport;
}

//=============================================================================================
//函数名称	: static u8 GetGPIOPin(uint16_t pin)
//输入参数	: pin 输入的pin
//输出参数	: gpiopin 对应的引脚标号  GPIO_Pin_0 -- 0x00, GPIO_Pin_1 -- 0x01 ...
//函数功能	: 获取对应的GPIO引脚标号
//注意事项	:	
//=============================================================================================
static u16 GetGPIOPin(u8 pin)
{
    u16 gpiopin = 1;
	
    gpiopin = 1 << pin;
	
    return gpiopin;
}
