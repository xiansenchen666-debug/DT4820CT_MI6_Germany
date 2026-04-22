//======================================Copyright(c)===========================================
//                               欣动能源科技股份有限公司
//                                      产品研发部
//                                      软件部 
//--------------------------------------文件信息-----------------------------------------------
//文件名:  BSPUART.c
//创建人:  谢皓文
//时  间:  
//功  能:  Uart驱动，循环读取
//说  明:  
//=============================================================================================

//=============================================================================================
//包含头文件
//=============================================================================================
#include "BSPUart.h"
#include "BSPGPIO.h"

//=============================================================================================
//定义全局变量
//=============================================================================================
static USART_Module* sUartInstance[eUartMaxNum] = {USART1, USART2, USART3, UART4, UART5};
USART_InitType gUartHandle[eUartMaxNum];

//=============================================================================================
//声明静态函数
//=============================================================================================
static u8 UartClkConfig(e_UartChannel UartCh);
static u8 UartGPIOConfig(e_UartChannel UartCh);
static u8 UartModeConfig(e_UartChannel UartCh, u32 wordlen, u8 parity, u32 rate);
static u8 UartClkUnConfig(e_UartChannel UartCh);

//=============================================================================================
//定义接口函数
//=============================================================================================
//=============================================================================================
//函数名称	: u8 UartInit(e_UartChannel UartCh, u32 rate, u32 wordlen, u8 parity)
//输入参数	:	e_UartChannel UartCh通道号 
//						u32 rate:通讯波特率 
//						u32 wordlen: 字长 
//						u8 parity：校验
//输出参数	: 初始化结果 TRUE:成功 FALSE:失败
//函数功能	: Uart驱动模块初始化
//注意事项	:
//=============================================================================================
u8 UartInit(e_UartChannel UartCh, u32 rate, u32 wordlen, u8 parity)
{
    u8 result = true;
		
    if(UartCh >= eUartMaxNum)
    {
        return false;
    }
		
		result &= UartClkConfig(UartCh);
		result &= UartGPIOConfig(UartCh);
    result &= UartModeConfig(UartCh, wordlen, parity, rate);
		
    return (result);
}

//=============================================================================================
//函数名称	: u8 UartUnInit(e_UartChannel UartCh)
//输入参数	:	e_UartChannel UartCh通道号 
//输出参数	: void
//返回值		：初始化结果 TRUE:成功 FALSE:失败
//函数功能	: Uart驱动模块初始化
//注意事项	:
//=============================================================================================
u8 UartUnInit(e_UartChannel UartCh)
{
    u8 result = true;
	
    if(UartCh >= eUartMaxNum)
    {
        return false;
    }

		result &= UartClkUnConfig(UartCh);
		USART_DeInit(sUartInstance[UartCh]);

		return result;
}

//=============================================================================
//函数名称: u8 UartSendData(e_UartChannel UartCh, u8 *pData, u16 Size, u32 Timeout)
//输入参数: e_UartChannel UartCh：串口号
//					u8 *pData：发送的数据内容
//					u16 Size：发送的数据大小
//					u32 Timeout：超时时间
//输出参数: void
//返回值  : void
//功能描述: 串口发送任务查询
//注意事项: 1ms周期执行
//=============================================================================
u8 UartSendData(e_UartChannel UartCh, u8 *pData, u16 Size, u32 Timeout)
{
		u32 timeOutTick = 0U;				//超时计数器
		u16 sendSize = 0;						//发送计数

		/*------------------错误处理-------------------------*/
    if((UartCh >= eUartMaxNum)			//不在规定的串口范围内
			||(pData == (void*)0) 				//数据为空
			|| (Size == 0U))							//大小为空
    {
				return  false;
    }

		/*------------------循环发送字节---------------------*/
    while (sendSize < Size)
    {
				timeOutTick = 0;
				/*发送单字节*/
				USART_SendData(sUartInstance[UartCh], (*pData++ & (uint8_t)0xFFU));
				
				/*超时判断*/
				while(USART_GetFlagStatus(sUartInstance[UartCh], USART_FLAG_TXDE) == RESET)
				{
						timeOutTick++;
						if(timeOutTick > Timeout)
						{
								return false;
						}
				}
				sendSize++;
    }
		
    return true;
}

//=============================================================================================
//函数名称	: u8 UartGetRxStatus(e_UartChannel UartCh)
//输入参数	: e_UartChannel UartCh : 通道号 
//输出参数	: 
//返回值		：初始化结果 TURE:就绪 FALSE:未就绪
//函数功能	: 查看串口的接收标志
//注意事项	:
//=============================================================================================
u8 UartGetRxStatus(e_UartChannel UartCh)
{
		return USART_GetFlagStatus(sUartInstance[UartCh], USART_FLAG_RXDNE) == SET;
}

//=============================================================================================
//函数名称	: u8 USART_ReceiveData(e_UartChannel UartCh)
//输入参数	: sciNum:Uart通道号
//输出参数	: void
//返回值		：u8 接收数据（单位：byte）
//函数功能	: 获取Uart接收数据
//注意事项	:
//=============================================================================================
u8 UartReceiveData(e_UartChannel UartCh)
{
		return USART_ReceiveData(sUartInstance[UartCh]);
}

//=============================================================================================
//函数名称	: void USART_ClearRxFlag(e_UartChannel UartCh)
//输入参数	: sciNum:Uart通道号
//输出参数	: void
//函数功能	: 清除Uart接收标志
//注意事项	:
//=============================================================================================
void UartClearRxFlag(e_UartChannel UartCh)
{
		USART_ClrFlag(sUartInstance[UartCh], USART_FLAG_RXDNE);
}

//=============================================================================================
//定义静态函数
//=============================================================================================
//=============================================================================================
//函数名称	: static u8 UartClkConfig(e_UartChannel UartCh)
//输入参数	: sciNum:Uart通道号
//输出参数	: TRUE:成功 FALSE:失败
//函数功能	: 配置串口模式
//注意事项	: 
//=============================================================================================
static u8 UartClkConfig(e_UartChannel UartCh)
{
		switch(UartCh)
		{
				case eUart1:
					RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOB, ENABLE);		//使能GPIOB时钟
					RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_USART1, ENABLE);	//使能串口1的时钟
					break;							
				
				default:
					return false;
		}
		
		return true;	
}

//=============================================================================================
//函数名称	: static u8 UartClkUnConfig(e_UartChannel UartCh)
//输入参数	: sciNum:Uart通道号
//输出参数	:	void 
//返回值		：TRUE:成功 FALSE:失败
//函数功能	: 反配置串口模式
//注意事项	: 
//=============================================================================================
static u8 UartClkUnConfig(e_UartChannel UartCh)
{
		switch(UartCh)
		{
				case eUart1:
					RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOB, DISABLE);		//使能GPIOB时钟
					RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_USART1, DISABLE);	//使能串口1的时钟
					break;
				
				case eUart2:
					RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOB, DISABLE);		//使能GPIOB时钟
					RCC_EnableAPB1PeriphClk(RCC_APB1_PERIPH_USART2, DISABLE);	//使能串口2的时钟
					break;
				
				case eUart3:
					RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOB, DISABLE);		//使能GPIOB时钟
					RCC_EnableAPB1PeriphClk(RCC_APB1_PERIPH_USART3, DISABLE);	//使能串口3的时钟
					break;
				
				case eUart4:
					RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOB, DISABLE);		//使能GPIOB时钟
					RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_UART4, DISABLE);		//使能串口4的时钟
					break;
				
				case eUart5:
					RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOB, DISABLE);		//使能GPIOB时钟
					RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_UART5, DISABLE);		//使能串口5的时钟
					break;				
				
				default:
					return false;
		}
		
		return true;
}

//=============================================================================================
//函数名称	: static u8 UartGPIOConfig(e_UartChannel UartCh)
//输入参数	: sciNum:Uart通道号
//输出参数	: TRUE:成功 FALSE:失败
//函数功能	: 配置串口模式
//注意事项	: 
//=============================================================================================
static u8 UartGPIOConfig(e_UartChannel UartCh)
{
		u8 result = true;
	
		if(UartCh > eUartMaxNum)												//串口不存在
		{
				result = false;
		}
		else
		{
				IOSetMultiMode(PORT_B, BIT6, eAF_PP, GPIO_AF0_USART1);
				IOSetMultiMode(PORT_B, BIT7, eAF_PU, GPIO_AF0_USART1);
		}
		
		return result;
}

//=============================================================================================
//函数名称	: static u8 UartModeConfig(e_UartChannel UartCh,u32 rate, u32 wordlen, u8 parity)
//输入参数	: e_UartChannel sciNum:Uart通道号
//						u32 rate:波特率 
//						u32 wordlen:字长 
//						u8 parity: 校验位
//输出参数	: TRUE:成功 FALSE:失败
//函数功能	: 配置串口模式
//注意事项	: 
//=============================================================================================
static u8 UartModeConfig(e_UartChannel UartCh, u32 wordlen, u8 parity, u32 rate)
{
		u8  result = true;
	
		if(UartCh > eUartMaxNum)													//串口不存在
		{
				result = false;
		}
		else
		{
				gUartHandle[UartCh].BaudRate = rate;						//波特率
				gUartHandle[UartCh].WordLength = wordlen;
				gUartHandle[UartCh].Parity = parity;
			
				gUartHandle[UartCh].StopBits = USART_STPB_1;
				gUartHandle[UartCh].Mode = USART_MODE_RX | USART_MODE_TX;
				gUartHandle[UartCh].HardwareFlowControl = USART_HFCTRL_NONE;

				USART_DeInit(sUartInstance[UartCh]);
				
				USART_Init(sUartInstance[UartCh], &gUartHandle[UartCh]);
				USART_Enable(sUartInstance[UartCh], ENABLE);
		}
		
		return result;
}
