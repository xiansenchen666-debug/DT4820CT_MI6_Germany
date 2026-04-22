#include "MosControl.h"
#include "Protect.h"
#include "AFEManage.h"
#include "SSM.h"
#include "EigenValue_Get.h"
#include "SystemInfo.h"
#include "SystemMode.h"
#include "Data.h"
#include "PortCheck.h"
#include "SOC_Interface.h"

//==============================================================================
//全局变量定义
//==============================================================================

//金Ultra项目中，满电状态充电器检测电路失效，且由于C+B+压差较小，无电流无法打开防反MOS。此时插入充电器需要能开启5s防反MOS，用于开启防反mos。
u8 gRechgMosEnable = ENABLE;           //防打火MOS使能开启标志，充电器插入后需要开启5s防反。只有充电器在位移除后，才使能；防反开启后关闭使能。

static u8 sDiscMosAllow = CUT;			//放电MOS开关允许
static u8 sChrgMosAllow = CUT;			//充电MOS开关允许
//static u8 sFirstTime = 0;
//static u8 sDiscStep = eDiscMos_Off;

//==============================================================================
//函数名称: static void CheckMosAllow(void)
//输入参数: void
//输出参数: void
//功能描述: 检测充放电MOS是否允许打开
//注意事项: 执行周期100ms
//==============================================================================
static void CheckMosAllow(void)
{
    sDiscMosAllow = CONNECT;//放电MOS常导通
    
    if((CONNECT == gChrgSignal) && (NO_ACTIVE == Get_Vsx_FullChargeFlag()))//CMOS导通条件：充电器在位 且 非满充
    {
        sChrgMosAllow = CONNECT;
    }
    else//CMOS截断条件：充电器不在位 或 满充
    {
        sChrgMosAllow = CUT;
    }

//    if((CONNECT == gChrgSignal) && (NO_ACTIVE == Get_Vsx_FullChargeFlag()))//CMOS导通条件：充电器在位 且 非满充
//    {
//        sChrgMosAllow = CONNECT;
//    }
//    else//CMOS截断条件：充电器不在位 或 满充
//    {
//        sChrgMosAllow = CUT;
//    }


    /* 充电管控制 ------------------------------------------------ */
    if(	 (ACTIVE == gChrgPrt)
            || (ACTIVE == gBattPrt)
            || (DISABLE == gMosHandle)
            || (ACTIVE == IsFullChg()))
    {
        sChrgMosAllow = CUT;
    }

    /* 放电管控制 ------------------------------------------------ */
    if((ACTIVE == gDiscPrt)
            || (ACTIVE == gBattPrt)
            || (DISABLE == gMosHandle)
            || (ACTIVE == gSleepToWorkByChgFlag)
            ||(CHECK_DET == CUT)
      )

    {
        sDiscMosAllow = CUT;
    }
}

//=============================================================================================
//函数名称:  void  u8 Hard_CHG_FAULT_Detect(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:
//注    意:  AFE硬件充电保护.故障检测 (用于MOS动作前的回读)
//=============================================================================================
static u8 Hard_CHG_FAULT_Detect(void)
{

    u8 gCHGHardFault = 0;
    if(   DirectCmdReg.SafetyStatusA.COV   //过压
            | DirectCmdReg.SafetyStatusA.OCC   //冲电过流
            | DirectCmdReg.SafetyStatusB.UTC   //低温禁充
            | DirectCmdReg.SafetyStatusB.OTC   //高温禁充
      )
    {
        gCHGHardFault = 1;
    }
    else
    {
        gCHGHardFault = 0;
    }

    return gCHGHardFault;
}


//=============================================================================================
//函数名称:  void  u8 BQ769XX_Write_DataTask(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:
//注    意:  AFE硬件放电保护.故障检测 (用于MOS动作前的回读)
//=============================================================================================
static u8 Hard_DSC_FAULT_Detect(void)
{

    u8 gDSCHardFault = 0;

    if( DirectCmdReg.SafetyStatusA.CUV   //过压
            | DirectCmdReg.SafetyStatusA.OCD1   //放电过流1
            | DirectCmdReg.SafetyStatusC.OCD3   //放电过流2
            | DirectCmdReg.SafetyStatusA.SCD	//短路
            | DirectCmdReg.SafetyStatusB.UTD   //低温禁放
            | DirectCmdReg.SafetyStatusB.OTD   //高温禁放
      )
    {
        gDSCHardFault = 1;
    }
    else
    {
        gDSCHardFault = 0;
    }

    return gDSCHardFault;
}
//==============================================================================
//函数名称: static void Read_AFE_MOSSta(void)
//输入参数: void
//输出参数: void
//功能描述: 执行MOS动作前先读前端的MOS状态
//注意事项:
//==============================================================================
static void Read_AFE_MOSSta(void)
{
    static u8 sCntRead = 0;

    sCntRead++;
    if(sCntRead > 5)
    {
        if(AfeReadDirectCommand(BQ769X2_DEV_ADDR, FET_STATUES, (u8 *)(&DirectCmdReg.FETStatus), 1))
        {
            CmosState = DirectCmdReg.FETStatus.CHG_FET;
            DmosState = DirectCmdReg.FETStatus.DSG_FET;
        }
        sCntRead = 0;
    }
}

//==============================================================================
//函数名称: static u8 MosCommand(bFETStatus* FETStat, u8 FETNum, u8 Command)
//输入参数: *FETStat, FETNum, Command
//输出参数: MosCommand
//功能描述: MosCommand output
//注意事项: This function is not fit for BQ76942 if the DDSG or DCHG pin is being used in DDSG/DCHG mode.
//==============================================================================
static u8 MosCommand(bFETStatus* FETStat, u8 FETNum, u8 Command)
{
    u8 Mos_Command = 0;
    u8 Results = 0;

    if(FETStat == NULL)
    {
        Mos_Command = 0xff;				//Error status, cause all FET closed
    }

    if(Command == CONNECT)
    {
        //Get all FET status, and keep other FET status unchanged.
        Mos_Command = (u8)(~(((FETStat->PCHG_FET << 3) & 0xff)
                             |((FETStat->CHG_FET << 2) & 0xff)
                             |((FETStat->PDSG_FET << 1) & 0xff)
                             |((FETStat->DSG_FET << 0) & 0xff)));

        //Change the aim FET Command
        if(FETNum == PCHG_NUM)
        {
            Mos_Command &= 0xf7;
        }
        else if(FETNum == CHG_NUM)
        {
            Mos_Command &= 0xfb;
        }
        else if(FETNum == PDSG_NUM)
        {
            Mos_Command &= 0xfd;
        }
        else if(FETNum == DSG_NUM)
        {
            Mos_Command &= 0xfe;
        }
        else
        {
            Mos_Command = 0xff;				//Error status, cause all FET closed
        }
    }
    else if(Command == CUT)
    {
        //Get all FET status, and keep other FET status unchanged.
        Mos_Command = (u8)(~(((FETStat->PCHG_FET << 3) & 0xff)
                             |((FETStat->CHG_FET << 2) & 0xff)
                             |((FETStat->PDSG_FET << 1) & 0xff)
                             |((FETStat->DSG_FET << 0) & 0xff)));
        //Change the aim FET Command
        if(FETNum == PCHG_NUM)
        {
            Mos_Command |= 0x08;
        }
        else if(FETNum == CHG_NUM)
        {
            Mos_Command |= 0x04;
        }
        else if(FETNum == PDSG_NUM)
        {
            Mos_Command |= 0x02;
        }
        else if(FETNum == DSG_NUM)
        {
            Mos_Command |= 0x01;
        }
        else
        {
            Mos_Command = 0xff;				//Error status, cause all FET closed
        }
    }
    else
    {
        Mos_Command = 0xff;				//Error status, cause all FET closed
    }

    Results = WriteAfeDataMemory(BQ769X2_DEV_ADDR,FET_CONTROL,Mos_Command,1);

    return (Results);
}

//==============================================================================
//函数名称: static u8 ChrgMosControl(void)
//输入参数: void
//输出参数: void
//功能描述: 充电MOS控制
//注意事项:
//==============================================================================
static u8 ChrgMosControl(void)
{
    u8 Results = 1;
    if(sChrgMosAllow == 1 && CmosState==CUT )
    {
        /*允许打开MOS的时候,先要确认一下确实是没有硬件故障才打开*/
        if(!Hard_CHG_FAULT_Detect())
        {
            Results &= MosCommand(&DirectCmdReg.FETStatus, CHG_NUM, CONNECT);
            Delay(500);
        }
    }
    else if(sChrgMosAllow == 0)
    {
        if(CmosState==CONNECT )
        {
            /*不允许打开的时候直接关掉MOS*/
            //关闭充电MOS
            Results &= AfeCommand_onlySubcommandsTable(CHG_PCHG_OFF);
            Delay(500);
        }
    }
    //回检更新MOS状态
    Results &= AfeReadDirectCommand(BQ769X2_DEV_ADDR, FET_STATUES, (u8 *)(&DirectCmdReg.FETStatus), 1);
    CmosState = DirectCmdReg.FETStatus.CHG_FET;


    return Results;
}


//==============================================================================
//函数名称: static u8 DiscMosControl(void)
//输入参数: void
//输出参数: void
//功能描述: 放电MOS控制
//注意事项:
//==============================================================================
static void DiscMosControl(void)
{
    u8 Results = 1;

    if(sDiscMosAllow == 1)                                             //软件的放电MOS逻辑
    {
        if(DmosState == CUT )                                          //实际的MOS状态
        {
            if(!Hard_DSC_FAULT_Detect())                           //前端硬件的检测
            {
                Results &= MosCommand(&DirectCmdReg.FETStatus, DSG_NUM, CONNECT);
                Delay(500);
            }
            //回检MOS状态                                           //100ms 查询                ·
            Results &= AfeReadDirectCommand(BQ769X2_DEV_ADDR, FET_STATUES, (u8 *)(&DirectCmdReg.FETStatus), 1);
            DmosState = DirectCmdReg.FETStatus.DSG_FET;
        }
    }
    else
    {
        /*不允许打开的时候直接关掉MOS*/
        if(DmosState == CONNECT)
        {
            //关闭放电MOS
            Results &= AfeCommand_onlySubcommandsTable(DSG_PDSG_OFF);
            Delay(500);

            //回检MOS状态
            Results &= AfeReadDirectCommand(BQ769X2_DEV_ADDR, FET_STATUES, (u8 *)(&DirectCmdReg.FETStatus), 1);
            DmosState = DirectCmdReg.FETStatus.DSG_FET;
        }
    }
}


//==============================================================================
//函数名称: static u8 DiscMosControl(void)
//输入参数: void
//输出参数: void
//功能描述: MOS故障检测
//注意事项:
//==============================================================================
static void MosErrCheak(void)
{
    static u16 sCntMosErr = 0;

    if(( sDiscMosAllow!= DmosState) || (sChrgMosAllow!= CmosState))
    {
        sCntMosErr++;
        if(sCntMosErr >= 50)
        {
            ErrMosState = 1;
            sCntMosErr = 50;
        }
    }
    else
    {
        sCntMosErr = 0;
        ErrMosState = 0;
    }
}

//===========================================================================
//函数名称: void MosTest(void)
//输入参数: void
//输出参数: void
//功能描述: MOS控制
//注意事项: MOS测试
//===========================================================================
void MosTest(void)
{
    u16 static sCntTestHere = 0;

    sCntTestHere++;
    if(sCntTestHere == 100)
    {
        WriteAfeDataMemory(BQ769X2_DEV_ADDR,FET_CONTROL,0xFC,1);
    }


    if(sCntTestHere == 200)
    {
        WriteAfeDataMemory(BQ769X2_DEV_ADDR,FET_CONTROL,0xFF,1);
        sCntTestHere = 0;
    }

    AfeReadDirectCommand(BQ769X2_DEV_ADDR, FET_STATUES, (u8 *)(&DirectCmdReg.FETStatus), 1);
    CmosState = DirectCmdReg.FETStatus.CHG_FET;
    DmosState = DirectCmdReg.FETStatus.DSG_FET;
}


//===========================================================================
//函数名称: void MosManage(void)
//输入参数: void
//输出参数: void
//功能描述: MOS控制和状态管理
//注意事项: 执行周期100ms
//根据放电MOS的开关允许，操作放电MOS
//根据充电MOS的开关允许，操作充电MOS
//===========================================================================
void MosManage(void)
{
    CheckMosAllow();    //根据系统模式及保护类型，判断各MOS当前的开关允许

    Read_AFE_MOSSta();  //确认各MOS输出状态

    DiscMosControl();   //放电MOS的控制

    ChrgMosControl();

    MosErrCheak();      //防止MOS失效
}
//==============================================================================
//函数名称: void CutMosInShutdownAtOnce(void)
//输入参数: void
//输出参数: void
//功能描述: 立即断开MOS
//注意事项:
//==============================================================================
void CutMosAtOnce(void)
{
    u8 Results = 0 ;
    //断开放电MOS
    Results &= AfeCommand_onlySubcommandsTable(DSG_PDSG_OFF);

    //断开充电MOS
    Results &= AfeCommand_onlySubcommandsTable(CHG_PCHG_OFF);
    Delay(500);

//		sDiscStep = eDiscMos_Off;
}

//==============================================================================
//函数名称: void CutMosInShutdownAtOnce(void)
//输入参数: void
//输出参数: void
//功能描述: 休眠模式下立即断开MOS
//注意事项:
//==============================================================================
void CutMosInSleepAtOnce(void)
{
    u8 Results = 0 ;
    //断开放电MOS
//		Results &= AfeCommand_onlySubcommandsTable(DSG_PDSG_OFF);

    //断开充电MOS
    Results &= AfeCommand_onlySubcommandsTable(CHG_PCHG_OFF);
    Delay(500);

//		sDiscStep = eDiscMos_Off;
}

//==============================================================================
//函数名称: static void FuncMosControl(void)
//输入参数: void
//输出参数: void
//功能描述: 其他功能MOS控制
//注意事项:
//==============================================================================
void FuncMosControl(void)
{
    static u8 sCntMosConnect = 0;
//    static u16 sCntChrgInter = 0;
    static u16 sCntMosCut = 0;


    
    if(CUT == CHECK_EN_CHGH)/* 导通防打火MOS逻辑*/
    {
//        if((DirectCmdReg.PackVolatge > 1950)&&(eCHRG == gWorkState))
        if((DirectCmdReg.PackVolatge > 1950)
            && ((eCHRG == gWorkState) || ((ENABLE == gRechgMosEnable) && (CONNECT == gChrgSignal))) && gSOC != 100)
        {
            sCntMosConnect++;
            if(sCntMosConnect > 60)     //60*10ms
            {
                sCntMosConnect = 0;
                gRechgMosEnable = DISABLE;
//                gChrgInterruptForPreventMos = NO_ACTIVE;
                BSP_GPIOSetPin(GPIOB,GPIO_PIN_14);
            }
        }
        else
        {
            sCntMosConnect = 0;
        }
        sCntMosCut = 0;
    }
    else/* 截止防打火MOS逻辑 */
    {
        if(eCHRG != gWorkState)
        {
            sCntMosCut++;
            if(sCntMosCut > 300)    //500*10ms
            {
                sCntMosCut = 0;
//                sChrgOfflineCnt = 0;
                BSP_GPIOResetPin(GPIOB,GPIO_PIN_14);
            }
        }
        else
        {
            sCntMosCut = 0;
        }
        sCntMosConnect = 0;
    }

    /* 防打火MOS状态自检
     * --------------------------------------------------- */
    if(CHECK_EN_CHGH)
    {
        PreventMosState = CONNECT;
    }
    else
    {
        PreventMosState = CUT;
    }
    return ;
}
