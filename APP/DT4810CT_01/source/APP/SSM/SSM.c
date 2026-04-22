//=============================================================================
//				           欣旺达电子股份有限公司
//                               研发中心三部
//-----------------------------------------------------------------------------
//文件名称: SystemMode.c
//文件标识:
//摘要    : 系统模式
//-----------------------------------------------------------------------------
//当前版本: V1.00
//作者    : xzy
//完成日期:
//-----------------------------------------------------------------------------
//取代版本:
//原作者  :
//完成日期:
//=============================================================================
//=============================================================================
//包含的头文件
//=============================================================================
#include "Protect.h"
#include "BSPADC.h"
#include "msp_hwi2c.h"
#include "SystemCtrl.h"
#include "EigenValue_Get.h"
#include "BSPDriver.h"
#include "AFEManage.h"
#include "SystemInfo.h"
#include "UserInfo.h"
#include "SSM.h"
#include "CommonUart.h"
#include "Data.h"
#include "PortCheck.h"
#include "SOC_Middleware.h"
#include "SystemMode.h"
#include "Record.h"
#include "BSPSPI.h"
#include "E_Lite_OTAHandle.h"
//=============================================================================
//全局变量定义
//=============================================================================
u8 gOrderWorkToShutdown = FALSE;
u8 gOrderWorkToSleep = FALSE;
/* 充电激活标志
 * 作用：客户需求，表示从Sleep到Work状态使用充电器激活，当此标志置起时，放电MOS截止。
 * -------------------------------------------------------------- */
u8 gSleepToWorkByChgFlag = NO_ACTIVE;

static u16 sCntStopBreakTimeOut = 0;

static u16 sCntLongWakeTimeOut = 0;

const tGPIOInitType  I2C2_Sleep_SDAInit =
{
    GPIOA, GPIO_PIN_10,GPIO_No_Pull, GPIO_Mode_Analog,Bit_SET, GPIO_AF6_I2C2, GPIO_Slew_Rate_High,  0, 0, 0
};
const tGPIOInitType  I2C2_Sleep_SCLInit =
{
    GPIOA, GPIO_PIN_9, GPIO_No_Pull, GPIO_Mode_Analog,Bit_SET, GPIO_AF6_I2C2, GPIO_Slew_Rate_High,  0, 0, 0
};

const tGPIOInitType  SleepToShutdown_RstshutInit[2] =
{
    {GPIOB, GPIO_PIN_1, GPIO_No_Pull, GPIO_Mode_Out_PP,    Bit_RESET,  0,  GPIO_Slew_Rate_Low,  0, 0, 0},
    {GPIOB, GPIO_PIN_9, GPIO_No_Pull, GPIO_Mode_IT_Falling, Bit_RESET,  0,  GPIO_Slew_Rate_Low,  EXTI9_5_IRQn, 0, 0},
};

/* 与SOC相关的长唤醒次数记录
 * 说明：当SOC < SLEEPTOSHUTDOWN_SOCINDEX后，LongWake的次数
 * -------------------------------------------------------------- */
static u32 sCntSleepToShutdownBySOC = 0;
static u32 sCntSelfDiscRate = 0;
static u32 sSotreVoltSum = 0;

extern u8 gRechgMosEnable;
//=============================================================================
//静态函数声明
//=============================================================================
//=============================================================================
//函数名称: static void SleepStateMachine(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 休眠状态机
//注意事项:
//=============================================================================
static void SleepStateMachine(void);

//=============================================================================
//函数名称: static void ShutdownStateMachine(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: Shutdown状态机
//注意事项:
//=============================================================================
static void ShutdownStateMachine(void);

//=============================================================================
//函数名称: static void EnterStopMode(u8 wakePriod)
//输入参数: wakePriod 唤醒周期
//输出参数: void
//功能描述: 进入STOP模式
//注意事项:
//=============================================================================
static void EnterStopMode(u8 wakePriod);

//=============================================================================
//函数名称: static void ClearError()
//输入参数: void
//输出参数: void
//功能描述: 错误清除函数
//注意事项:
//=============================================================================
static void ClearError(void);

//=============================================================================
//函数名称: static u8 GetChgInSleepToWorkStatus(void)
//输入参数: void
//输出参数: void
//返回值	：TRUE：允许。FLASE：不允许
//功能描述: 是否允许在检测到充电器插入时，使Sleep进入Work的状态
//注意事项:
//=============================================================================
static u8 GetChgInSleepToWorkStatus(void);

//=============================================================================
//函数名称: static void self_BeforeExcuteWork(void)
//输入参数: void
//输出参数: void
//返回值  ：void
//功能描述:	判断是否满足，低电量Sleep进入Shutdown的条件
//注意事项: void
//=============================================================================
static void self_BeforeExcuteWork(void);

//=============================================================================
//函数名称: static u8 self_getSleepToShutDownBySOCAlow(void)
//输入参数: void
//输出参数: void
//返回值  ：[u8]：TRUE：允许进入。FALSE：不允许
//功能描述:	判断是否满足，低电量Sleep进入Shutdown的条件
//注意事项: void
//=============================================================================
static u8 self_getSleepToShutDownBySOCAlow(void);

//=============================================================================
//函数名称: void EnterSleep(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 进入休眠长唤醒
//注意事项:
//=============================================================================
void EnterSleepLongWake(void);

//=============================================================================
//函数名称: void EnterSleep(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 进入休眠短唤醒
//注意事项:
//=============================================================================
void EnterSleepShortWake(void);

//=============================================================================
//函数名称: void EnterSleep(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 进入休眠操作
//注意事项:
//=============================================================================
void EnterSleep(u8 slpSta);

//=============================================================================
//接口函数定义
//=============================================================================
//=============================================================================
//函数名称: void SystemStateMachine(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 系统状态机
//注意事项: 周期10ms
//=============================================================================
void SystemStateMachine(void)
{
    static u32 sCntEnterSleep = 0;
    static u16 sCntEnterSleepLowVolt = 0;
    static u16 sCntEnterShutdown = 0;
    static u16 sCntCheckExWakeTimeOut = 0;
    static u16 sCntSleepToShutdown = 0;
    static u16 sCntChekcExWakeToWork = 0;
    static u16 sCntChekcExWakeToWorkBT = 0;

//    static u16 sCntShutDownRest = 0;
    static u16 sCntSleepToWorkByChgFlagClr = 0;

    
    static u16 sCntLdVoltCheck = 0;
    static u16 sCntShutToWakeByChrg = 0;
    
    switch(gSystemState)
    {
    /*-----------------------------工作状态:运行模式-----------------------------*/
    case eSSM_Work:
    {
        gRunPermission = eRunPerm_AllRun;

        self_BeforeExcuteWork();

        /* 判断进入OTA模式
        * ------------------------------------------------ */
        if(LQ_Elite_OTAHandle_GetEnterFlag())
        {
            gSystemState = eSSM_OTA;
            break;
        }

        /* 特殊检测：判断按键信号持续xms，清除充电激活标志标志
        * ------------------------------------------------ */
        if(ACTIVE == gSleepToWorkByChgFlag
                && CHECK_DET == CONNECT)                    //DET信号移除和插入
        {
            sCntSleepToWorkByChgFlagClr++;
            if(sCntSleepToWorkByChgFlagClr > 4)		/* 持续40ms */
            {
                gSleepToWorkByChgFlag = NO_ACTIVE;	/* 清除充电激活标志 */
            }
        }
        else
        {
            sCntSleepToWorkByChgFlagClr = 0;
        }
        //判断进入Sleep条件1：指令关机
        if(eCHRG != gWorkState &&  gOrderWorkToSleep == TRUE)								//&&指令关机
        {
            gOrderWorkToSleep = FALSE;
            sCntEnterSleep = 0;
            sCntEnterSleepLowVolt = 0;
            sCntEnterShutdown = 0;
            gSystemState = eSSM_Sleep;
            gSleepState = eSleep_Wake;
            gDetInterrupt = NO_ACTIVE;                                  //Key的中断信号----需要添加
        }
        //判断进入shutdonw条件：严重欠压关闭
        else if((TRUE == gOrderWorkToShutdown)							//内部指令进入shutdown
                || ((NO_ACTIVE == gChrgInterrupt)							//无充电插入中断
                && (eIdle == gWorkState)									//&& 无电流
                && (ACTIVE == PrtCellHardUnderV)))							//&& 单节严重欠压
        {
            sCntEnterShutdown++;
            if((sCntEnterShutdown >= 3000) || (TRUE == gOrderWorkToShutdown))									//持续30S
            {
                sCntEnterSleep = 0;
                sCntEnterSleepLowVolt = 0;
                sCntEnterShutdown = 0;
//                sCntShutDownRest = 0;
                gOrderWorkToShutdown = FALSE;
                RecordRtcTime();
                gSystemState = eSSM_Shutdwon;
                gShutdownState = eShutdown_Wake;
            }
        }
        //判断进入sleep条件3：欠压休眠
        else if(((PrtCellUnderV == TRUE) || (PrtPackUnderV == TRUE)) //电芯单体(整包)欠压
//                && (eSysMode_Disc != gSystemMode)													 //&& 不处于放电状态
                && (NO_ACTIVE == gChrgInterrupt)													 //&& 无充电中断
//                && (NO_ACTIVE == gDetInterrupt)													 //&& 无DET中断
                && (eIdle == gWorkState))															 //&& 无电流
        {
            sCntEnterSleepLowVolt++;
            if(sCntEnterSleepLowVolt >= 12000)		//持续2min
            {
                sCntEnterSleep = 0;
                sCntEnterSleepLowVolt = 0;
                sCntEnterShutdown = 0;
                gSystemState = eSSM_Sleep;
                gSleepState = eSleep_Wake;
            }
        }
        //判断进入sleep条件4：静置休眠
        else if(GetCommunicationFlag() == FALSE			                //无通讯
                && (NO_ACTIVE == gChrgInterrupt)					    //无充电中断信号
                && (eIdle == gWorkState))								//无电流
        {
            sCntEnterSleep++;
            if(sCntEnterSleep >= 3000)							//持续30S
            {
                sCntEnterSleep = 0;
                sCntEnterSleepLowVolt = 0;
                sCntEnterShutdown = 0;
                gSystemState = eSSM_Sleep;
                gSleepState = eSleep_Wake;
            }
        }
        //不满足切换条件，则清除相关判断数据
        else
        {
            gChrgInterrupt = NO_ACTIVE;
            gDetInterrupt = NO_ACTIVE;
            sCntEnterShutdown = 0;
            sCntEnterSleep = 0;
            sCntEnterSleepLowVolt = 0;
        }
    }
    break;

    /*-----------------------------工作状态:休眠模式-----------------------------*/
    case eSSM_Sleep:
    {
        ClearError();											//清除错误函数
        if((TRUE == GetChgInSleepToWorkStatus())               //满充没有意义
                || (ACTIVE == gChrgInterrupt)
                || (ACTIVE == gDetInterrupt)
                || (gComInterrupt >= 3)
                || (gACurValue > 200))
        {
            sCntSleepToShutdown = 0;
            gSystemState = eSSM_CheckExternWake;
            /*USATR Init*/
            BSP_Uart_IO_EXTI_Config();                           //关闭IO的复用
        }
        else
        {
            if((ACTIVE == PrtCellHardUnderV)||(TRUE == self_getSleepToShutDownBySOCAlow()))
            {
                sCntSleepToShutdown++;
                if(sCntSleepToShutdown >= 500 || (TRUE == self_getSleepToShutDownBySOCAlow()))
                {
                    EnterShutdownLongWake();
//                    sCntShutDownRest = 0;
                    sCntSleepToShutdown = 0;
                    RecordRtcTime();
                    gSystemState = eSSM_Shutdwon;
                    gShutdownState = eShutdown_Wake;
                }
            }
            else
            {
                
                sCntSleepToShutdown = 0;
            }
            gComInterrupt =0;
            SleepStateMachine();
        }
    }
    break;

    /*-----------------------------工作状态:外部唤醒模式-----------------------------*/
    case eSSM_CheckExternWake:
    {
        gRunPermission = eRunPerm_ExternalWake;             //权限

        sCntCheckExWakeTimeOut++;
        if(sCntCheckExWakeTimeOut >= 500)	                //检测唤醒超时（5S），重新进入Sleep
        {
            sCntCheckExWakeTimeOut = 0;
            sCntChekcExWakeToWork = 0;
            sCntChekcExWakeToWorkBT = 0;
            gSystemState = eSSM_Sleep;
            gSleepState = eSleep_Wake;
//            gAFEInterrupt = NO_ACTIVE;
            gChrgInterrupt = NO_ACTIVE;
            gComInterrupt = 0;
        }
        else
        {
            /*若满足唤醒条件之一：1、充电器插入有效电平；2、按键有效电平；3、通讯唤醒有效 4、放电唤醒或有故障唤醒*/
            if(
                gDetInterrupt == ACTIVE
                || (gComInterrupt >=3)
                || (gACurValue > 200))
            {
                sCntChekcExWakeToWork++;
                if(sCntChekcExWakeToWork >= 4)	//持续40ms，进入工作状态
                {
                    gSleepToWorkByChgFlag = NO_ACTIVE;		/* 清除充电激活标志 */
                    sCntCheckExWakeTimeOut = 0;
                    sCntChekcExWakeToWork = 0;
                    sCntChekcExWakeToWorkBT = 0;
                    EnterWork();								//进入工作状态
                    gDetInterrupt = NO_ACTIVE;
                    gChrgInterrupt = NO_ACTIVE;
//                    gAFEInterrupt = NO_ACTIVE;
                    gComInterrupt = 0;
                    gSystemState = eSSM_Work;
                }
            }
            else
            {
                sCntChekcExWakeToWork = 0;
            }
//            if(CONNECT == CHECK_CHARGE)
            if((CONNECT == CHECK_CHARGE)||(CONNECT == gChrgSignal)) //新增充电器在位唤醒
            {
                sCntChekcExWakeToWorkBT++;
                if(sCntChekcExWakeToWorkBT >= 5)
                {
//                    if(CONNECT == gChrgSignal)
//                    {
                        gRechgMosEnable = ENABLE;//使能防反MOS在长唤醒状态充电器在位时开启5s
//                    }
                    gSleepToWorkByChgFlag = ACTIVE;		/* 置起充电激活标志 */
                    sCntCheckExWakeTimeOut = 0;
                    sCntChekcExWakeToWork = 0;
                    sCntChekcExWakeToWorkBT = 0;
                    EnterWork();								//进入工作状态
                    gDetInterrupt = NO_ACTIVE;
                    gChrgInterrupt = NO_ACTIVE;
//                    gAFEInterrupt = NO_ACTIVE;
                    gComInterrupt = 0;
                    gSystemState = eSSM_Work;
                }
            }
            else
            {
                sCntChekcExWakeToWorkBT = 0;
            }
        }
    }
    break;

    /*-----------------------------工作状态:Shutdown模式-----------------------------*/
    case eSSM_Shutdwon:
    {
        static u16 sCntChrgTimeout = 0;//充电检测超时

        gRunPermission = eRunPerm_EnterShut;//增加进入SHUTDOWN前的状态，检查IIC和前端通讯情况，防止通讯异常，shutdown失败
        ShutdownStateMachine(); 
        FEEDIWDG();
        BSP_gpioInOutInit(SleepToShutdown_RstshutInit,2);

        (void)AfeCommand_onlySubcommandsTable(LOAD_DETECT_OFF);
        Delay(10000);
        AfeReadDirectCommand(BQ769X2_DEV_ADDR, LD_VOLT, (u8 *)(&DirectCmdReg.LDPinVoltage),2);
        Delay(10000);
		//外部负载电压未降下来，进行指令/电平关机，前端会拉低3.3V输出导致MCU复位
        if((DirectCmdReg.LDPinVoltage) < 40)//40*10mV，规格书800mV，实测LD-pin电压＜400mV，可以进行关机
        {
            sCntLdVoltCheck++;
            if(sCntLdVoltCheck > 500)
            {
                sCntLdVoltCheck = 0;
                BSP_GPIOSetPin(GPIOB,GPIO_PIN_1);
                Delay(5000000); //1.1S
                (void)AfeCommand_onlySubcommandsTable(SHUTDOWN);
                Delay(10000);
                (void)AfeCommand_onlySubcommandsTable(SHUTDOWN);
            }
        }
        else
        {
            sCntLdVoltCheck = 0;
        }
        
        if(ACTIVE == gChrgInterrupt)
        {
            sCntChrgTimeout++;
            if(sCntChrgTimeout > 500)
            {
                sCntChrgTimeout = 0;
                gChrgInterrupt = NO_ACTIVE;
            }
            if(CONNECT == CHECK_CHARGE)                       //前端退出软关机返回正常工作模式
            {
                sCntShutToWakeByChrg++;
                if(sCntShutToWakeByChrg >= 5)
                {
                    sCntShutToWakeByChrg = 0;
                    gChrgInterrupt = NO_ACTIVE;
                    EnterWork();
                    gSystemState = eSSM_Work;
                    BSP_GPIOSetPin(GPIOB,GPIO_PIN_1);
                    Delay(10000);
                    BSP_GPIOResetPin(GPIOB,GPIO_PIN_1);
                   (void)AfeCommand_onlySubcommandsTable(RESET);
                    Delay(10000); 
                   (void)AfeCommand_onlySubcommandsTable(RESET);
                }
            }
            else
            {
                sCntShutToWakeByChrg = 0;
            }
        }
        else
        {
            sCntChrgTimeout = 0;
            sCntShutToWakeByChrg = 0;
        }
    }
    break;

    /*-----------------------------工作状态:OTA模式-----------------------------*/
    case eSSM_OTA:
    {
        gRunPermission = eRunPerm_OTAStatus;

        if(!LQ_Elite_OTAHandle_GetEnterFlag())
        {
            gSystemState = eSSM_Work;
            break;
        }
    }
    break;

    /*-----------------------------默认-----------------------------*/
    default:
    {
        gSystemState = eSSM_Work;
    }
    break;
    }
}

//=============================================================================
//函数名称: void SSM_CheckSoftRestToSetFlag(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 检测软件复位时需要设置的标志
//注意事项: 上电时启用
//=============================================================================
void SSM_CheckSoftRestToSetFlag(void)
{
    u8 PrtSystem = 0;
    /* 软件复位时，清除充电激活标志位 */
    PrtSystem = (u8)((RCC->CTRLSTS >> 24) & 0xff);
    if(PrtSystem!=0)//
    {
        gSleepToWorkByChgFlag = NO_ACTIVE;	/* 清除充电激活标志 */
    }
    else
    {
        gSleepToWorkByChgFlag = ACTIVE;		/* 置起充电激活标志 */

    }
    return ;
}
//=============================================================================
//函数名称: void SlefDiscRate(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 自放电率计算
//注意事项: 
//=============================================================================
void SlefDiscRate(void)
{
    u32 thdCnt = 0;
    u32 DeltaVolt = 0;

    /* 根据设定的天数，计算设定的数值 （86400 = 一天中的秒数）*/
    thdCnt = (SELF_DISC_RATE_UPDATE_DAY * 86400) / SLEEP_LONGWAKE_PREIOD;//静置超过15天，更新

    if(sCntSelfDiscRate >= thdCnt)
    {
        sCntSelfDiscRate = 0;
        if(sSotreVoltSum > gVoltSum)
        {
            DeltaVolt = sSotreVoltSum - gVoltSum;
            gSelfDiscRate = DeltaVolt*10000/(NORMAL_MAX_VOLTSUM - NORMAL_MIN_VOLTSUM);   //18200
            if(gSelfDiscRate < 40)
            {
                gSelfDiscRate = 40;
            }
            if(gSelfDiscRate > 10000)
            {
                gSelfDiscRate = 10000;
            }
            SETBIT32(gCommCmd, eUSR_HISTORY_SELFRATE);
        }
        else
        {
            sSotreVoltSum = gVoltSum;
        }
    }
}

//=============================================================================
//静态函数定义
//=============================================================================
//=============================================================================
//函数名称: static void SleepStateMachine(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 休眠状态机
//注意事项: 周期10ms
//=============================================================================
static void SleepStateMachine(void)
{
    static u8 eReadAfeOnceFlag = 2;
    static u8 sCntShortWakeEnterStop = 0;
    switch(gSleepState)
    {
    /*执行进入休眠操作关闭所有外设*/
    case eSleep_Wake:
        gRechgMosEnable = DISABLE;
        gRunPermission = eRunPerm_AllStop;
        EnterSleep(eSleep_Wake);
        gSleepState = eSleep_Stop;
        EnterStopMode(SLEEP_SHORTWAKE_PERIOD);
        break;

    case eSleep_Stop:
        gRunPermission = eRunPerm_AllStop;
        if(eTimerLongWake == gRTCWake)
        {
            gRTCWake = NO_ACTIVE;
            EnterSleepLongWake();		    //执行长唤醒外设操作
            sCntSleepToShutdownBySOC++;		/* 低电量Sleep进入Shutdown的计数自增 */
            sCntSelfDiscRate++;             /* 自放电率计算的计数自增 */
            gSleepState = eSleep_LongWake;
            sCntStopBreakTimeOut = 0;
        }
        else if(eTimerShortWake == gRTCWake)
        {
            gRTCWake = NO_ACTIVE;
            EnterSleepShortWake();        	//执行短唤醒外设操作
            gSleepState = eSleep_ShortWake;
            sCntStopBreakTimeOut = 0;
        }
        else
        {
            sCntStopBreakTimeOut++;	           	//意外唤醒持续60s则复位
            if(sCntStopBreakTimeOut >= 6000)//10)
            {
                sCntStopBreakTimeOut = 0;
                RTCAlarmWakeUp(1);			      //先进入待机模式，清除寄存器和SRAM值
                RecordWorkEvtInfo(eFaultReset);   //记录履历
                NVIC_SystemReset();
            }
        }
        break;
    case eSleep_ShortWake:
        gRunPermission = eSleep_ShortWake;
        sCntShortWakeEnterStop++;
        if(sCntShortWakeEnterStop > 5) // 50ms
        {
            eReadAfeOnceFlag = 2;
            sCntShortWakeEnterStop = 0;
            gRunPermission = eRunPerm_AllStop;
            EnterSleep(eSleep_ShortWake);		        //执行进入休眠操作
            gSleepState = eSleep_Stop;
            EnterStopMode(SLEEP_SHORTWAKE_PERIOD);
        }
        if(eReadAfeOnceFlag == 0)
        {
            BQ769X2_Read_Current();
            Get_RealData_Volt_Curr_Temp();
        }
        eReadAfeOnceFlag--;
        break;

    case eSleep_LongWake:
        gRunPermission = eRunPerm_LongWake;
        sCntLongWakeTimeOut++;
        if(sCntLongWakeTimeOut >= 700)              //持续7S再次进入休眠
        {
            gRunPermission = eRunPerm_AllStop;
            sCntLongWakeTimeOut = 0;
            EnterSleep(eSleep_LongWake);            //执行进入休眠操作
            gSleepState = eSleep_Stop;
            EnterStopMode(SLEEP_SHORTWAKE_PERIOD);
        }
        break;

    default:
        ;
    }
}

//=============================================================================
//函数名称: static void ShutdownStateMachine(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: Shutdown状态机
//注意事项: 周期10ms
//=============================================================================
static void ShutdownStateMachine(void)
{
    EnterShutdown(eShutdown_Wake);
}

//=============================================================================
//函数名称: static void ClearError()
//输入参数: void
//输出参数: void
//功能描述: 错误清除函数
//注意事项:
//=============================================================================
static void ClearError(void)
{
    ClearOverCur();		//清除放电保护错误信息
//    /*清除开关机锁车标志------------------------*/
//    tUserControl.lockSignal = FALSE;
}
//=============================================================================
//函数名称: static void EnterStopMode(u8 wakePriod)
//输入参数: wakePriod 唤醒周期
//输出参数: void
//功能描述: 进入STOP模式
//注意事项:
//=============================================================================
static void EnterStopMode(u8 wakePriod)
{
    u16 scnt = 0;
    /*设置RTC闹钟*/
    RTCAlarmWakeUp(wakePriod);																					//设置RTC闹钟
    MSP_I2CDeInit(gI2C2.initStruct);
    gWakePriod = wakePriod;
    gRelaxTime += wakePriod;
    /*喂狗*/
    FEEDIWDG();
    while(1)
    {
        BSP_stopSysTick();
        scnt++;
        //连续超过60000次进入stop模式失败，则退出循环
        if(scnt > 60000)
        {
            scnt = 0;
            break;
        }
        /*进入STOP2模式,进入STOP2模式后会停在这里,等中断唤醒后会从这里继续执行*/
        PWR_EnterSTOP2Mode(PWR_STOPENTRY_WFI,PWR_CTRL3_RAM1RET);
        Delay(160);

        if((eTimerShortWake == gRTCWake) || (eTimerLongWake == gRTCWake)||gComInterrupt||gDetInterrupt||gChrgInterrupt)
        {
            break;
        }
    }
    /*喂狗*/
    FEEDIWDG();
    /*时钟初配置*/
    BSP_RCCConfig();
    BSP_gpioInOutInit(&I2C2_Sleep_SDAInit,1);
    BSP_gpioInOutInit(&I2C2_Sleep_SCLInit,1);
    MSP_I2CInit(&gI2C2);
    BSP_sysTickConfig();
}

//=============================================================================
//函数名称: static u8 GetChgInSleepToWorkStatus(void)
//输入参数: void
//输出参数: void
//返回值	：TRUE：允许。FLASE：不允许
//功能描述: 是否允许在检测到充电器插入时，使Sleep进入Work的状态
//注意事项:
//=============================================================================
static u8 GetChgInSleepToWorkStatus(void)
{
    if(gChrgSignal == eConnect 											//未满充时长唤醒检测到充电信号
            && eRunPerm_LongWake == gRunPermission
            && ACTIVE != IsFullChg()
            && ACTIVE != gChrgPrt
            && ACTIVE != gBattPrt)
    {
        return TRUE;
    }
    return FALSE;
}
//=============================================================================
//函数名称: static u8 self_getSleepToShutDownBySOCAlow(void)
//输入参数: void
//输出参数: void
//返回值  ：[u8]：TRUE：能。FALSE：不能
//功能描述:	判断是否满足，低电量Sleep进入Shutdown的条件
//注意事项: void
//=============================================================================
static u8 self_getSleepToShutDownBySOCAlow(void)
{
    u32 thdCnt = 0;

    /* 根据设定的天数，计算设定的数值 （86400 = 一天中的秒数）*/
    thdCnt = (SLEEPTOSHUTDOWN_TIMEOUT_SET * 86400) / SLEEP_LONGWAKE_PREIOD;

    /* 判断 - 清除SOC条件*/
    if (gSOC <= SLEEPTOSHUTDOWN_SOCINDEX)						/* SOC小于等于设定阈值时 */
    {
        if(sCntSleepToShutdownBySOC >= thdCnt)				/* 次数大于既定次数 */
        {
            sCntSleepToShutdownBySOC = thdCnt;			/* 设定禁止自增防止溢出清除 */
            return TRUE;
        }
    }
    else
    {
        sCntSleepToShutdownBySOC = 0;
    }

    return FALSE;
}

//=============================================================================
//函数名称: static void self_BeforeExcuteWork(void)
//输入参数: void
//输出参数: void
//返回值  ：void
//功能描述:	判断是否满足，低电量Sleep进入Shutdown的条件
//注意事项: void
//=============================================================================
static void self_BeforeExcuteWork(void)
{
    /* 清除低电量下，sleep到shutdown的计数
    * -------------------------------------------------------- */
    sCntSleepToShutdownBySOC = 0;
    /* */
    /* 更新存储前的电压值*/
    sSotreVoltSum = gVoltSum;
    sCntSelfDiscRate = 0;
}
