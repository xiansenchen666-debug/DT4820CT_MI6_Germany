#include "CommonHead.h"
#include "SystemCtrl.h"
#include "SSM.h"
#include "AFEManage.h"
#include "Protect.h"
#include "AFEManage.h"
#include "SOC_Middleware.h"
#include "BSPADC.h"
#include "EigenValue_Get.h"
#include "Systeminfo.h"
#include "BSPDriver.h"
#include "MosControl.h"
#include "PortCheck.h"
#include "BSPSPI.h"
#include "msp_hwi2c.h"
#include "BSPExternFlash.h"
/*Sleep休眠*/
#define IO_WTS1_NUM    16
#define IO_LWTS1_NUM   2
const  tGPIOInitType  GPIO_WorkTOSleep1[IO_WTS1_NUM] =
{

    /*NTC_MOS_EN*/
    {GPIOB, GPIO_PIN_13, GPIO_No_Pull, GPIO_Mode_Analog, Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
    /*NTC_MOS*/
    {GPIOB, GPIO_PIN_0, GPIO_No_Pull, GPIO_Mode_Analog,  Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
    /*NTC_Cell_EN*/
    {GPIOA, GPIO_PIN_2, GPIO_No_Pull, GPIO_Mode_Analog,  Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
    /*NTC_Cell1*/
    {GPIOA, GPIO_PIN_1, GPIO_No_Pull, GPIO_Mode_Analog,  Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
    //AFE-SHUTDOWN(时间大于1s关机，小于1s复位)
    {GPIOB, GPIO_PIN_1, GPIO_No_Pull, GPIO_Mode_Analog,  Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
    /*充电二次保护使能*/
    {GPIOB, GPIO_PIN_15, GPIO_No_Pull, GPIO_Mode_Analog, Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
    /*防反MOS的控制*/
    {GPIOB, GPIO_PIN_14, GPIO_No_Pull, GPIO_Mode_Analog, Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
    /*烧录管脚PA13 PA14	*/
    {GPIOA, GPIO_PIN_13, GPIO_No_Pull, GPIO_Mode_Analog, Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
    {GPIOA, GPIO_PIN_14, GPIO_No_Pull, GPIO_Mode_Analog, Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
    //外挂Flash
//	{GPIOA, GPIO_PIN_3, GPIO_No_Pull, GPIO_Mode_Out_PP,    Bit_SET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},     
    {GPIOA, GPIO_PIN_4, GPIO_Pull_Up, GPIO_Mode_Out_PP,    Bit_SET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},   //这里对应外部Flash的CS片选引脚不能拉低
    {GPIOA, GPIO_PIN_5, GPIO_No_Pull, GPIO_Mode_Analog,    Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
    {GPIOA, GPIO_PIN_6, GPIO_No_Pull, GPIO_Mode_Analog,    Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
    {GPIOA, GPIO_PIN_7, GPIO_No_Pull, GPIO_Mode_Analog,    Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
    /*唤醒源*/
    /*Key检测管脚PA8*/
    {GPIOA, GPIO_PIN_8, GPIO_Pull_Up, GPIO_Mode_IT_Rising_Falling,   Bit_SET,  0,  GPIO_Slew_Rate_Low,  EXTI9_5_IRQn, 0, 0},        //上升/下降沿
    /*关闭串口,改为通讯唤醒*/
    {GPIOB, GPIO_PIN_7, GPIO_Pull_Up, GPIO_Mode_IT_Falling, Bit_RESET,  0,  GPIO_Slew_Rate_Low,  EXTI9_5_IRQn, 0, 0},
    /*充电器检测*/
    {GPIOB, GPIO_PIN_9, GPIO_No_Pull, GPIO_Mode_IT_Falling, Bit_RESET,  0,  GPIO_Slew_Rate_Low,  EXTI9_5_IRQn, 0, 0},        //下降沿
    /*前端的唤醒检测*/
//    {GPIOB, GPIO_PIN_2, GPIO_Pull_Up, GPIO_Mode_IT_Falling, Bit_SET,  0,  GPIO_Slew_Rate_Low,  EXTI2_IRQn, 0, 0},
};
/*长唤醒IO配置*/
const  tGPIOInitType  GPIO_SleepTOLong[IO_LWTS1_NUM] =
{
    /*NTC_MOS_EN*/
    {GPIOB, GPIO_PIN_13, GPIO_No_Pull, GPIO_Mode_Out_PP,  Bit_SET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
    /*NTC_Cell_EN*/
    {GPIOA, GPIO_PIN_2, GPIO_No_Pull, GPIO_Mode_Out_PP,   Bit_SET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
};

//=============================================================================
//函数名称: static void OpenPeripherails(void)
//输入参数: void
//输出参数: void
//返回值  :  void
//功能描述: 开启外设
//注意事项:
//=============================================================================
static void OpenPeripherails(u8 type)
{
    switch(type)
    {
    case eOpenPeriph_SleepShortWake:
    case eOpenPeriph_ShutShortWake:
        break;
    case eOpenPeriph_SleepLongWake:
        /*AFE IIC init*/
        MSP_I2CInit(&gI2C2);
        AfeCommand_onlySubcommandsTable(SLEEP_DISABLE);
        ADC_DMA_DeInit();
        Delay(1600000);             //ADC??????????????100ms
        ADC_DMA_Init();
        ADC_DMA_Start();
        SPIx_DMA_Init();
        GD25Q_SPIFLASH_WakeUp();
        break;
    case eOpenPeriph_ShutLongWake:
    case eOpenPeriph_Wake:
        /*AFE IIC init*/
        MSP_I2CInit(&gI2C2);
        AfeCommand_onlySubcommandsTable(SLEEP_DISABLE);
        ADC_DMA_DeInit();
        Delay(1600000);             //ADC进入休眠唤醒速度很慢需要延时100ms
        ADC_DMA_Init();
        ADC_DMA_Start();
        SPIx_DMA_Init();
        BSPDrv_uart1DMAInit();
        GD25Q_SPIFLASH_WakeUp();
        break;
    default:
        ;
    }
}
//=============================================================================
//函数名称: void EnterShutdown(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 进入shutdown
//注意事项:
//=============================================================================
void EnterShutdown(u8 shutSta)
{
//    u8 Results = 0;
    CutMosAtOnce();					//关闭充放电MOS
    /*
    这里暂时只加拉高Shut引脚操作
    后续详细补充,关闭所有外设,MOS,前端进入Sleep
    防止在满足进入shutdown条件,但有充电器等外部拉高P+
    前端处于SD_CMD不会掉电,等待状态会有很大的功耗
    */
//    for(u8 i=0; i<5; i++)
//    {
//        Results &= AfeCommand_onlySubcommandsTable(SHUTDOWN);
//        Delay(10000);
//    }

}



//=============================================================================
//函数名称: void EnterWork(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 进入工作操作
//注意事项:
//=============================================================================
void EnterWork(void)
{
    /*喂狗*/
    FEEDIWDG();
    BSP_GPIOInit();
    OpenPeripherails(eOpenPeriph_Wake);
}


//=============================================================================
//函数名称: static void ClosePeripherails(u8 Type)
//输入参数: Type关闭外设的类型
//输出参数: void
//功能描述: 关闭外设
//注意事项:
//=============================================================================
static void ClosePeripherails(u8 type)
{
    switch(type)
    {
    case eClosePeriph_SleepShortWake:
        break;
    case eClosePeriph_SleepLongWake:
    /*前端进入Sleep配置*/
    case eClosePeriph_Sleep:
        ADC_DMA_DeInit();
        GD25Q_SPIFLASH_PowerDown();
        SPIx_DMA_DeInit();
        BSPDrv_uart1DMADeInit();
        CutMosInSleepAtOnce();       // MOS控制
        Delay(1600000);             //ADC进入休眠唤醒速度很慢需要延时100ms
        /*前端进入Sleep配置*/
        AfeCommand_onlySubcommandsTable(SLEEP_ENABLE);
//        /*Alert唤醒引脚，需要清除前端Alert引脚的状态*/
//        ClearAlarmStatues();
//        if(AFE_DET != CONNECT)
//        {
//           AfeCommand_onlySubcommandsTable(SLEEP_ENABLE);
//            /*Alert唤醒引脚，需要清除前端Alert引脚的状态*/
//           ClearAlarmStatues();
//        }
        break;
    default:
        break;
    }
}



//=============================================================================
//函数名称: void EnterSleep(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 进入休眠长唤醒
//注意事项:
//=============================================================================
void EnterSleepLongWake(void)
{
    FEEDIWDG();
    BSP_gpioInOutInit(GPIO_SleepTOLong,IO_LWTS1_NUM);
    OpenPeripherails(eOpenPeriph_SleepLongWake);
}

//=============================================================================
//函数名称: void EnterSleep(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 进入休眠短唤醒
//注意事项:
//=============================================================================
void EnterSleepShortWake(void)
{
    /*IIC初始化*/
    FEEDIWDG();

}
//=============================================================================
//函数名称: void EnterSleep(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 进入休眠操作
//注意事项:
//=============================================================================
void EnterSleep(u8 slpSta)
{
    switch(slpSta)
    {
    case eSleep_Wake:
        ClosePeripherails(eClosePeriph_Sleep);
        BSP_gpioInOutInit(GPIO_WorkTOSleep1,IO_WTS1_NUM);
        /* 防打火MOS */
        if (CHECK_EN_CHGH)
        {
            PreventMosState = CUT;
            BSP_GPIOResetPin(GPIOB,GPIO_PIN_14);
        }
        break;
    case eSleep_Stop:
        ClosePeripherails(eClosePeriph_Sleep);
        BSP_gpioInOutInit(GPIO_WorkTOSleep1,IO_WTS1_NUM);
        /* 截止防打火MOS */
        if (CHECK_EN_CHGH)
        {
            PreventMosState = CUT;
            BSP_GPIOResetPin(GPIOB,GPIO_PIN_14);
        }
        break;
    case eSleep_ShortWake:
        /* 截止防打火MOS */
        break;
    case eSleep_LongWake:
        ClosePeripherails(eClosePeriph_SleepLongWake);
        BSP_gpioInOutInit(GPIO_WorkTOSleep1,IO_WTS1_NUM);
        /* 截止防打火MOS */
        if (CHECK_EN_CHGH)
        {
            PreventMosState = CUT;
            BSP_GPIOResetPin(GPIOB,GPIO_PIN_14);
        }
        break;

    default:
        ;
    }
}



//=============================================================================
//函数名称: void EnterSleep(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 进入shutdown的长唤醒
//注意事项: 此模式开启前端、AD、温度采样电路
//=============================================================================
void EnterShutdownLongWake(void)
{
    /*喂狗*/
    FEEDIWDG();
    BSP_GPIOSetPin(GPIOB,GPIO_PIN_15);  //电芯温度采集使能
    BSP_GPIOSetPin(GPIOA,GPIO_PIN_2);   //MOS温度采集使能
    OpenPeripherails(eOpenPeriph_ShutLongWake);         //开启外设
}
