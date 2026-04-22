//=============================================================================
//                                 欣动能源
//                                      
//-----------------------------------------------------------------------------
//文件名称: AFEManage.c
//文件标识:
//摘要    : AFE应用管理
//-----------------------------------------------------------------------------
//当前版本:	
//作者    :	
//完成日期:
//-----------------------------------------------------------------------------
//取代版本:
//原作者  :
//完成日期:
//=============================================================================
 
//=============================================================================
//包含的头文件
//=============================================================================
#include "CommonHead.h"
#include "AFEManage.h"
#include "OTPCfg.h"
#include "BSPDriver.h"
#include "EigenValue_Get.h"
#include "Data.h"
#include "SSM.h"
#include "BQ769X2_Drv.h"
#include "BSPADC.h"
#include "msp_hwi2c.h"
//=============================================================================
//全局变量定义
//=============================================================================
wBqMosSta           wBqMosState;
wBqErroSta		    wBqErroState;
uSystemInfo_SampleFlagTypeDef uSysInfo_SampleFlag;

u8  BqReadyState = false;


//=============================================================================
//接口函数定义
//=============================================================================
//=============================================================================
//函数名称: void SystemInfoInit(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 系统数据初始化
//注意事项:
//=============================================================================
void SampleInfoInit(void)
{
		//------电芯采样错误初始设置------
		uSysInfo_SampleFlag.BitData.VoltFlag = NO_ACTIVE;
		uSysInfo_SampleFlag.BitData.CurrFlag = NO_ACTIVE;
		uSysInfo_SampleFlag.BitData.TempFlag = NO_ACTIVE;
		uSysInfo_SampleFlag.BitData.ADFlag = NO_ACTIVE;
	
		//------ADC采样温度初始设置-------
		gBalTemp = 25;
		gMosTemp = 25;
}
//=============================================================================
//函数名称: void ADSampleManage(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: AD采样管理
//注意事项: 周期400ms
//=============================================================================
void ADSampleManage(void)
{
		static u8 sCnt = 0;
	
		if(NO_ACTIVE == GetADCWorkState())                              //ADC采集功能是否打开
		{
				sCnt = 0;
				uSysInfo_SampleFlag.BitData.ADFlag = ACTIVE;            //告警ADC采集失败
		}
		else 
		{
				if(ACTIVE == uSysInfo_SampleFlag.BitData.ADFlag)
				{
						sCnt++;
						if(sCnt >= 3)
						{
								sCnt = 0;
								uSysInfo_SampleFlag.BitData.ADFlag = NO_ACTIVE;
						}
				}
				else
				{
						sCnt = 0;
				}
		}
		if(NO_ACTIVE == uSysInfo_SampleFlag.BitData.ADFlag)
		{
		    /*获取MOS的温度电压*/
            Get_MOS_Temp_VOLT();
            /*获取电芯的温度电压*/
            Get_Cell_Temp_VOLT();
		}
}



//=============================================================================================
//函数名称: void  Afe_Work_Task(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  读写模拟前端数据任务
//注    意:  50ms 执行二次。
//=============================================================================================
void  Afe_Work_Task(void)
{
//    if(BQ769XX_Write_DataTask()==0)
//    {
        BQ769XX_Read_DataTask();
//    }
}
//=============================================================================
//函数名称: void BQ769X2_ReadyCheck(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: BQ采样就绪检测
//注意事项: 执行周期500mS，2S就绪
//=============================================================================
void BQ769X2_ReadyCheck(void)
{
    static u8 sCntReady = 0;
    static u8 sCntReadyRls = 0;

    //MCU和BQ通讯运行2S，BQ采样可就绪
    if(BQ769X2_Read_BatteryStatus())
    {
        sCntReadyRls = 0;
        if(++sCntReady >= 4)
        {
            sCntReady = 0;
            BqReadyState = 1;
        }
    }
    else
    {
        sCntReady = 0;
        //和bq通讯断开2S bqReadyState置0：如 进入Sleep模式等I2C_DeInit情况
        if(++sCntReadyRls >= 4)
        {
            sCntReadyRls = 0;
            BqReadyState = 0;
        }
    }
}
//=============================================================================
//函数名称: u8 Get_BQ769X2_ReadyState(void)
//输入参数: void
//输出参数: u8
//返回值  : 1:BQ采样就绪  0：BQ采样未就绪
//功能描述: BQ采样就绪状态获取
//注意事项:
//=============================================================================
u8 Get_BQ769X2_ReadyState(void)
{
    return (BqReadyState);
}

//=============================================================================
//函数名称: void Afe_ParaCheaksum_Get(void)
//输入参数: 
//输出参数: 
//返回值  :
//功能描述:
//注意事项:
//=============================================================================
void Afe_ParaCheaksum_Get(void)
{
    u8 OTP_CrcTemp[2] = {0};
    u8 ret = 0;
    u8 Read_OTPCheck_Times = 0;
    ret = AfeReadSubcommands_Table(BQ769X2_DEV_ADDR, STATIC_CFG_SIG, OTP_CrcTemp, 2);
       if(ret)   
       {
                OTPCompleted = (OTP_CrcTemp[1] << 8);
                OTPCompleted |=  (OTP_CrcTemp[0]&0x00ff);
       }
     
	if(ret == 0)
    {
        for(Read_OTPCheck_Times = 0;Read_OTPCheck_Times < 3; Read_OTPCheck_Times++)
        {
          ret = AfeReadSubcommands_Table(BQ769X2_DEV_ADDR, STATIC_CFG_SIG, OTP_CrcTemp, 2);
          if(ret)
          {
               OTPCompleted = (OTP_CrcTemp[1] << 8);
               OTPCompleted |=  (OTP_CrcTemp[0]&0x00ff);
               break;
          }
          else
          {
                OTPCompleted = 0;
          }
        }
	}
}

/***********************************************************************************************************/
/*********************************************AFE初始化*****************************************************/
//=============================================================================
//函数名称: u8 BQ769x2Init(void)
//输入参数: 无
//输出参数: 无
//功能描述: 
//注意事项: AFE 初始化
//=============================================================================
static u8 BQ769x2Init(void)
{
    u8 Results =1;
 
//    /*OTP固化参数对比*/
//    Results&= OTP_SettingData_Compare_Revise();
//    WriteAfeDataMemory(BQ769X2_DEV_ADDR, HWDDELAY,300, 2);
    /*退出休眠模式*/     
    Results&=AfeCommand_onlySubcommandsTable(SLEEP_DISABLE);  
    return Results;
}

//=============================================================================
//函数名称: void Init_Afe_Work(void)
//输入参数: void
//输出参数: void
//返回值  : 初始化结果
//功能描述: BQ769X0上电初始化
//注意事项:
//=============================================================================
void Init_Afe_Work(void)
{
    u8 sCntInit = 0;    
    while(1)
    {       
        if(BQ769x2Init())
        {
            ErrInitAfe = 0;           
            return;
        }
        else
        {            
            ErrInitAfe = 1;		 	       
            if(++sCntInit >= 2)
            {				              
                return;
			}          
        }
    }
}
//=============================================================================
//函数名称: void Bq769x2CalibrationPackgain(void)
//输入参数: void
//输出参数: void
//返回值  : 
//功能描述: 校准PACKgain，若超过范围，给定初值34000
//注意事项:
//=============================================================================
static void PackgainCalibration(void)
{
    u8 i;
    u16 packGain = 0;
    
    for(i = 0; i < 3; i++)
    {
        if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, PACK_GAIN, &packGain, 2))
        {
            gPackGain = packGain;
            if((packGain<(34000-2000)) || (packGain>(34000+2000)))
            {
                packGain = 34000;
                if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, PACK_GAIN, packGain, 2))
                {
                    return;
                }
            }
            else
            {
                return;
            }
        }
    }
}
//=============================================================================
//函数名称: void Bq769x2CalibrationPackgain(void)
//输入参数: void
//输出参数: void
//返回值  : 
//功能描述: 校准TOSgain，若超过范围，给定初值34000
//注意事项:
//=============================================================================
static void TosgainCalibration(void)
{
    u8 i;
    u16 tosGain = 0;
    
    for(i = 0; i < 3; i++)
    {
        if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, TOS_GAIN, &tosGain, 2))
        {
            gTosGain = tosGain;
            if((tosGain<(34000-2000)) || (tosGain>(34000+2000)))
            {
                tosGain = 34000;
                if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, TOS_GAIN, tosGain, 2))
                {
                    return;
                }
            }
            else
            {
                return;
            }
        }
    }
}
//=============================================================================
//函数名称: void Bq769x2CalibrationPackgain(void)
//输入参数: void
//输出参数: void
//返回值  : 
//功能描述: 校准LDgain，若超过范围，给定初值34000
//注意事项:
//=============================================================================
static void LdgainCalibration(void)
{
    u8 i;
    u16 ldGain = 0;
    
    for(i = 0; i < 3; i++)
    {
        if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, LD_GAIN, &ldGain, 2))
        {
            gLdGain = ldGain;
            if((ldGain<(34000-2000)) || (ldGain>(34000+2000)))
            {
                ldGain = 34000;
                if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, LD_GAIN, ldGain, 2))
                {
                    return;
                }
            }
            else
            {
                return;
            }
        }
    }
}
//=============================================================================
//函数名称: void Bq769x2CalibrationPackgain(void)
//输入参数: void
//输出参数: void
//返回值  : 
//功能描述: 读取VdivOffset，用于出厂对比拦截
//注意事项:
//=============================================================================
static void VdivOffsetGet(void)
{
    u8 i;
    u16 vdivOffset = 0;
    
    for(i = 0; i < 3; i++)
    {
        if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, VDIV_OFFSET, &vdivOffset, 2))
        {
            gVdivOffset = vdivOffset;
            return;
        }
    }
}
//=============================================================================
//函数名称: void BqGainCalibration(void)
//输入参数: void
//输出参数: void
//返回值  : 
//功能描述: 校准PACKgain、TOSgain和LDgain，若超过范围，给定初值34000
//注意事项:
//=============================================================================
void BqGainCalibration(void)
{
    PackgainCalibration();
    TosgainCalibration();
    LdgainCalibration();
    VdivOffsetGet();
}
/***********************************************************************************************************/
//==============================================================================
//函数名称: void BQ769X2_CommErr(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: Bq769x2通讯故障诊断
//注意事项:  
//==============================================================================
static void BQ769X2_CommErr(void)
{
  static u8 sCntCommErr = 0;
    static u8 ErrBQFlag = 0;
    static u8 BqResetCnt =0;
    if(BQ769XX_COMM_ERROR())
    {
       
        if(++sCntCommErr >= 5)
        {   
            //复位MCU的IIC模块
            sCntCommErr = 0;
            MSP_I2CInit(&gI2C2);         
            Delay(500);
            ErrBQFlag =1;
            ErrCommBq = 1;
        }
        else if(ErrBQFlag == 1 && sCntCommErr > 2)   
        {
            BSP_GPIOSetPin(GPIOB,GPIO_PIN_1);
            Delay(500);  
            BSP_GPIOResetPin(GPIOB,GPIO_PIN_1);     //复位小于1S硬件复位
            if(BqResetCnt < 3)
            {              
                BQ769x2Init();
            }
            else if(BqResetCnt >= 4)                     //预留两秒进入关机
            {
               gOrderWorkToShutdown = TRUE;              //内部关机指令
                BqResetCnt = 0;
            }
            BqResetCnt++;
        }
    }
    else
    {
        BqResetCnt = 0;
        ErrBQFlag = 0;
        ErrCommBq = 0;
        sCntCommErr = 0;
    }
	
}
//==============================================================================
//函数名称: void BQ769X2_NoWorkErr(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: Bq769x0没有工作诊断
//注意事项:  
//==============================================================================
static void BQ769X2_NoWorkErr(void)
{
    static u8 sCntNoWork = 0;
    if(ErrInitAfe)
    {              
        if(++sCntNoWork >= 5)
        {
            sCntNoWork = 0;		
            MSP_I2CInit(&gI2C2);     		
            Delay(500);		
            if(BQ769x2Init())
            {
                ErrInitAfe = 0;                      
            }
        }
    }
    else
    {       
        sCntNoWork = 0;
    }
}

//==============================================================================
//函数名称: void Afe_Diagnose(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: Ba769x2故障诊断
//注意事项:  执行周期1S
//==============================================================================
void Afe_Diagnose(void)
{
        BQ769X2_CommErr();
        BQ769X2_NoWorkErr();
}
