//=============================================================================
//				           浙江欣动能源科技有限公司
//                          产品研发部-软件部
//-----------------------------------------------------------------------------
/********************************************************************************
* @file    BSPDiver.c
* @author  Benjamin Chen
* @brief
******************************************************************************
* @attention
*
*
*******************************************************************************/
#include "main.h"
#include "BSPDriver.h"
#include "BSPADC.h"
#include "msp_hwi2c.h"
#include "BSPSPI.h"

//============================FLASH存储数据地址配置 Begin==========================================
#define  FLASH_DATA_FISRTPAGE      (0x801E000)	//配置数据第一页起始地址
#define  FLASH_DATA_SECONDPAGE     (0x801E800)	//配置数据第二页起始地址
#define  FLASH_DATA_SIZE           (2 * FLASH_PAGE_SIZE)	//配置数据大小
#define  FLASH_DATA_END	           (FLASH_BOOT_START + FLASH_DATA_SIZE)	//配置数据结束地址
//============================FLASH存储数据地址配置 End=================================




#define IO_INIT_NUM  32
const tGPIOInitType  GPIOInOutInit[IO_INIT_NUM] =
{
    /*晶振引脚*/
    {GPIOC, GPIO_PIN_14, GPIO_No_Pull, GPIO_Mode_Analog,     Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
    {GPIOC, GPIO_PIN_15, GPIO_No_Pull, GPIO_Mode_Analog,     Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
    {GPIOD, GPIO_PIN_14, GPIO_No_Pull, GPIO_Mode_Analog,     Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
    {GPIOD, GPIO_PIN_15, GPIO_No_Pull, GPIO_Mode_Analog,     Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},

    /*NTC_MOS_EN*/
    {GPIOB, GPIO_PIN_13, GPIO_No_Pull, GPIO_Mode_Out_PP,  Bit_SET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
    /*NTC_MOS*/
    {GPIOB, GPIO_PIN_0, GPIO_No_Pull, GPIO_Mode_Analog,     Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
    /*NTC_Cell_EN*/
    {GPIOA, GPIO_PIN_2, GPIO_No_Pull, GPIO_Mode_Out_PP,     Bit_SET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
    /*NTC_Cell1*/
    {GPIOA, GPIO_PIN_1, GPIO_No_Pull, GPIO_Mode_Analog,     Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
    //外挂Flash
//	{GPIOA, GPIO_PIN_3, GPIO_No_Pull, GPIO_Mode_Out_PP,    Bit_SET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
//	{GPIOA, GPIO_PIN_4, GPIO_No_Pull, GPIO_Mode_Analog,    Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
//	{GPIOA, GPIO_PIN_5, GPIO_No_Pull, GPIO_Mode_Analog,    Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
//	{GPIOA, GPIO_PIN_6, GPIO_No_Pull, GPIO_Mode_Analog,    Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
//	{GPIOA, GPIO_PIN_7, GPIO_No_Pull, GPIO_Mode_Analog,    Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},

    //AFE-SHUTDOWN(时间大于1s关机，小于1s复位)
    {GPIOB, GPIO_PIN_1, GPIO_No_Pull, GPIO_Mode_Out_PP,    Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
     /*前端的唤醒检测*/
    {GPIOB, GPIO_PIN_2, GPIO_No_Pull, GPIO_Mode_Analog,    Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
    /*DET KEY*/
    {GPIOA, GPIO_PIN_8, GPIO_No_Pull, GPIO_Mode_IT_Rising,    Bit_RESET,  0,  GPIO_Slew_Rate_Low,  EXTI9_5_IRQn, 0, 0},        //下降沿
    /*充电器信号*/
    {GPIOB, GPIO_PIN_9, GPIO_No_Pull, GPIO_Mode_IT_Rising,    Bit_RESET,  0,  GPIO_Slew_Rate_Low,  EXTI9_5_IRQn, 0, 0},        //下降沿

    /*充电二次保护使能*/
    {GPIOB, GPIO_PIN_15, GPIO_No_Pull, GPIO_Mode_Out_PP,  Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},

    /*防反MOS的控制*/
    {GPIOB, GPIO_PIN_14, GPIO_No_Pull, GPIO_Mode_Out_PP,  Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},

    /*烧录管脚PA13 PA14	*/
    {GPIOA, GPIO_PIN_13, GPIO_Pull_Up, GPIO_Mode_AF_PP, Bit_SET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
    {GPIOA, GPIO_PIN_14, GPIO_Pull_Down, GPIO_Mode_AF_PP, Bit_SET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},


    /*悬空*/
    {GPIOC, GPIO_PIN_13, GPIO_No_Pull, GPIO_Mode_Analog,    Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
    {GPIOA, GPIO_PIN_0, GPIO_No_Pull, GPIO_Mode_Analog,    Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
    {GPIOB, GPIO_PIN_10, GPIO_No_Pull, GPIO_Mode_Analog,    Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
    {GPIOB, GPIO_PIN_11, GPIO_No_Pull, GPIO_Mode_Analog,    Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
    {GPIOB, GPIO_PIN_8, GPIO_No_Pull, GPIO_Mode_Analog,    Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
    {GPIOB, GPIO_PIN_3, GPIO_No_Pull, GPIO_Mode_Analog,    Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
    {GPIOA, GPIO_PIN_15, GPIO_No_Pull, GPIO_Mode_Analog,    Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
    {GPIOA, GPIO_PIN_11, GPIO_No_Pull, GPIO_Mode_Analog,    Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
    {GPIOA, GPIO_PIN_12, GPIO_No_Pull, GPIO_Mode_Analog,    Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
    {GPIOB, GPIO_PIN_12, GPIO_No_Pull, GPIO_Mode_Analog,    Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
    /*后面可能用于智能充电*/
    {GPIOB, GPIO_PIN_4, GPIO_No_Pull, GPIO_Mode_Analog,    Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
    {GPIOB, GPIO_PIN_5, GPIO_No_Pull, GPIO_Mode_Analog,    Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0}
};

//******************************************************************************
//name:     void BSP_GPIOSetPin(GPIO_Module* GPIOx, uint16_t Pin)
//function:
//input:
//output:
//author:
//caution:
//******************************************************************************
void BSP_GPIOInit(void)
{
    BSP_setAllGPIOAnaInput();
    BSP_gpioInOutInit(GPIOInOutInit,IO_INIT_NUM);
}


//******************************************************************************
//name:     void BSP_Init(void)
//function:
//input:
//output:
//author:
//caution:
//******************************************************************************
void BSP_Init(void)
{
   /*RCC SysTick init*/
    BSP_RCCConfig();
    BSP_sysTickConfig();
    /*RTC初始化*/
    RTC_init();
    /*GPIO init*/
    BSP_GPIOInit();
    /*AFE IIC init*/
    MSP_I2CInit(&gI2C2);
    /*USATR Init*/
    BSPDrv_uart1DMAInit();
    //================TEST==============
//    BSP_OnewireRx_EXTI_Disable();
//    BSPDrv_uart3DMAInit();

    /*ADC Init*/
    ADC_DMA_Init();
    ADC_DMA_Start();
    /*Flash init*/
    FlashInit();
    /* Initialize the SPI FLASH driver */
    SPIx_DMA_Init();
    /*IWTD init*/
    IWTDInit(0xFFF);
    FEEDIWDG();

}

//******************************************************************************
//name:     void BSP_DriverDiagnose(void)
//function:
//input:
//output:
//author:
//caution:
//******************************************************************************
void BSP_DriverDiagnose(void)
{
    I2C2Diagnose();
}

//******************************************************************************
//name:     void BSP_DriverDiagnose(void)
//function:
//input:
//output:
//author:
//caution:
//******************************************************************************

