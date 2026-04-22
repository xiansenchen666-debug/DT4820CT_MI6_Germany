//======================================Copyright(c)===========================================
//                               欣动能源科技股份有限公司
//                                      产品研发部
//                                      软件部 
//--------------------------------------文件信息-----------------------------------------------
//文件名:  main.c
//创建人:  谢皓文
//时  间:  
//功  能:  主函数
//说  明: 	
//=============================================================================================

//=============================================================================================
//头文件定义
//=============================================================================================
#include "main.h"
#include "Uart_Implement.h"
#include "GPIO_Implement.h"
#include "BSPIWDG.h"
#include "BSPRCC.h"
#include "YiDongAppUpgrade.h"
#include "SkipHandleModule.h"
#include "CRC_Arithmetic.h"
#include "BSPSPI.h"
//============================================================================================
//声明静态函数
//=============================================================================================
static void DeviceInit(void);
static void InitLoadParameter(void);
static void JumpJudge(void);
static void RestJudge(void);
static void UartCanLoaderTask(void);
//static void MainTest(void);

/**
 * @brief  Reports the name of the source file and the source line number
 *         where the assert_param error has occurred.
 * @param file pointer to the source file name
 * @param line assert_param error line source number
 */
void assert_failed(const uint8_t* expr, const uint8_t* file, uint32_t line)
{
    /* User can add his own implementation to report the file name and line number,
       ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */

    /* Infinite loop */
    while (1)
    {
    }
}

//=============================================================================================
//函数名称: int main(void)
//输入参数: 
//输出参数: 
//函数功能:	主函数
//注意事项:
//=============================================================================================
int main(void)
{
    InitLoadParameter();							        //参数初始化
    DeviceInit();											//设备初始化
    while(1)
    {					
		    UartCanLoaderTask();
			RestJudge();									//允许复位判定
		    IWTDFeed();											
    }
}

//==========================================================================r===================
//定义静态函数
//=============================================================================================

//=============================================================================
//函数名称: static void UartRxCheckTask(void)
//输入参数: 
//输出参数:
//返回值  : 
//功能描述: 串口是否接收完成一帧数据检测
//注意事项: void
//=============================================================================
static void UartCanLoaderTask(void)
{
		u16 crc = 0xff;
		u16 RxCrc = 0;
		static u16 sTime = 0;
		static u8 sRxFlag = false;
	
		/*----------------------接收数据----------------------------*/
		if(UartGetRxStatus(UART_CHANNEL))
		{
				gRxBuf[gRxlength] = UartReceiveData(UART_CHANNEL);
				UartClearRxFlag(UART_CHANNEL);  										//清除接收完成标志
				
				gRxlength++;
				
				if(gRxlength >= RX_BUF_LENGTH)
				{		
						gRxlength = 0;
				}		
				sRxFlag  = true;					//接收完成标志
				sTime = 0;
		}
		else
		{
				sTime++;	
		}
		
		/*----------------------处理接收数据处理----------------------------*/
		if((sRxFlag == true) && (sTime >= 3000))//表示接收完成一帧数据					15000 / 16Mhz/s	 = 0.9ms
		{		
				sRxFlag = false;	
				sTime = 0;
				//数据长度>2证明接收到了有效数据
				if(gRxlength > 2
					&& gRxlength < RX_BUF_LENGTH)
				{			
						//计算、处理自用的上位机数据
						crc = MbRtuCheckCode(gRxBuf,(gRxlength - 2));	
						RxCrc = (gRxBuf[gRxlength - 2] << 8) + gRxBuf[gRxlength-1];
						
						//YiDong上位机升级crc
						if(crc == RxCrc && 0x6e == gRxBuf[0])
						{
								UartRxMsgDeal();
						}
				}
				gRxlength = 0;
		}
}

//=============================================================================
//函数名称: static void InitLoadParameter(void)
//输入参数: void
//输出参数: void
//功能描述: 参数初始化
//注意事项: 
//=============================================================================
static void InitLoadParameter(void)
{
		InitYiDongParameter();
}
//=============================================================================
//函数名称: static void DeviceInit(void)
//输入参数: void
//输出参数: void
//功能描述: 设备初始化
//注意事项: 
//=============================================================================
static void DeviceInit(void)
{
//		/* RCC外部时钟初始化*/
//		RCCPllInit();

		/* GPIO配置与初始化*/
		IODeviceConfiguration();
	
		/* 看门狗初始化 */
		IWTDInit(0xFFF);		

		/* FLASH初始化*/
		FlashInit();
	    /* Initialize the SPI FLASH driver */
        SPIx_DMA_Init();
    
		JumpJudge();											//跳转判定
	
		/* 串口初始化 */
        UartImplementInit();
			
}


//=============================================================================
//函数名称: static void JumpJudge(void)
//输入参数: void
//输出参数: void
//功能描述: 判断是否需要跳转至APP
//注意事项: 
//=============================================================================
static void JumpJudge(void)
{
		//加入CRC校验，检查程序完整性		
		if(true == Is_APP_Ready())
		{						
				jump_app();//直接跳转到APP
		}	
}

//=============================================================================
//函数名称: static void RestJudge(void)
//输入参数: void
//输出参数: void
//功能描述: 判断是否需要跳转至APP
//注意事项: 
//=============================================================================
static void RestJudge(void)
{
		if(true == GetYiDongsRestFlag()	 )					//YiDong复位标志置起						
		{
				ResetPro();
		}
}

////=============================================================================
////函数名称: static void MainTest(void)
////输入参数: void
////输出参数: void
////功能描述: 测试窗口
////注意事项: 
////=============================================================================
//static void MainTest(void)
//{
//		//--------------------UartTest----------------------------------
//		static u32 i = 0;

//		u8 text[5] = {1, 2, 3, 4, 5};

//		if(50000 == i)
//		{
//				UartSendData(eUart3, text, sizeof(text), 5000);
//				i = 0;
//		}
//		else
//		{
//				i++;
//		}

//}



