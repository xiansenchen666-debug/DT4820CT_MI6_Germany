//==============================================================================================
//				           浙江欣动能源科技有限公司
//                             研发软件部
//----------------------------------------------------------------------------------------------
//文件名称: OTPCfg.h
//文件标识:
//摘要    : 数据池数据准备工作
//----------------------------------------------------------------------------------------------
//当前版本:
//作者    :Jackie Zeng, Enming zheng
//完成日期:2021.10.14
//----------------------------------------------------------------------------------------------
//取代版本:
//原作者  :
//完成日期:
//==============================================================================================

//==============================================================================================
//包含的头文件
//==============================================================================================
#ifndef __OTPCFG_H
#define __OTPCFG_H

#include "BSPRTC.h"
#include "CommonHead.h"
//************************************************************************************************
//定义变量和结构体在内存压缩存放 开始
//************************************************************************************************
#pragma pack(1)
//***********************************************************************************************
//定义BQ信息传输结构体 
//***********************************************************************************************
//0x9231-0x9250
typedef struct
{
        u16 MinBlowFVolt;           //熔断保险丝的最小电压   2byte
        u8 FBlowTimeout;            //	1byte
        u16 PowerCfg;               //  2byte
        u8 Reg12Cfg;                //	1byte
        u8 Reg0Cfg;                 //	1byte
        u8 HWDReg;                  //	1byte
        u8 CommType;                //	1byte
        u8 I2CAddr;                 //	1byte
        u8 Rsvd1;                   //	1byte 0x923B
        u8 SPICfg;                  //	1byte
        u8 CommIdleTime;            //	1byte
        u8 Rsvd2;                   //	1byte 0x923E
        u16 ShutCellVolt;           //  2byte
        u16 ShutStackVolt;          //  2byte
        u8 LowVShutDelay;           //  1byte
        u8 ShutTemp;                //  1byte
        u8 ShutTempDelay;           //  1byte
        u8 Rsvd3[2];                //	2byte 0x9246
        u16 SleepCurr;              //  2byte
        u8 VoltTime;                //  1byte
        u16 WakeCompaCurr;          //  2byte
        u8 SleepHysTime;            //  1byte
        u16 SleepChgVoltThred;      //  2byte
        u8 SleepChgPACKTDlow;       //  1byte
}tSettingShutType;

//0x9251-0x9270
typedef struct
{
        u8 SleepChgPACKTDhigh;      //  1byte
        u8 FETOffDelay;             //	1byte
        u8 ShutCmdDelay;            //  1byte
        u8 AutoShutTime;            //	1byte
        u8 RAMFailShutTime;         //	1byte
        u8 SecuritySettings;        //	1byte
        u16 UnsealKeyStep1;         //	2byte
        u16 UnsealKeyStep2;         //	2byte
        u16 FuAcKeyStep1;           //	2byte
        u16 FuAcKeyStep2;           //	2byte
        u16 ProtCfg;                //	2byte
        u8 EnProtA;                 //	1byte 
        u8 EnProtB;                 //	1byte
        u8 EnProtC;                 //	1byte
        u8 Rsvd1;                   //	1byte 0x9264
        u8 CFETProtA;               //  1byte
        u8 CFETProtB;               //  1byte
        u8 CFETProtC;               //  1byte
        u8 Rsvd2;                	//  1byte 0x9268
        u8 DFETProtA;         		//  1byte
        u8 DFETProtB;               //	1byte 
        u8 DFETProtC;             	//  1byte
        u8 Rsvd3;            		//  1byte
        u16 DefAlarmMask;           //  2byte
        u8 SFAlertMaskA;      	    //  1byte
        u8 SFAlertMaskB;       		//  1byte
}tSecurityProtType;

//0x9271-0x9290
typedef struct
{
        u8 SFAlertMaskC;      	    //  1byte
        u8 Rsvd1;      			    //	1byte 0x9272
        u16 BodyDiodeThred;         //  2byte
        u8 CUVProtThred;            //	1byte
        u16 CUVProtDelay;           //	2byte
        u8 COVProtThred;      		//	1byte
        u16 COVProtDelay;        	//  2byte
        u8 CUVProtRecover;      	//	1byte
        u8 COVProtRecover;          //	1byte
        u8 COVLProtLimit;           //	1byte
        u8 COVLCountDecDelay;       //	1byte
        u8 COVLRecoverDelay;        //	1byte 
        u8 OCCProtThred;            //	1byte
        u8 OCCProtDelay;            //	1byte
        u8 OCD1ProtThred;           //	1byte 
        u8 OCD1ProtDelay;           //  1byte
        u8 OCD2ProtThred;           //  1byte
        u8 OCD2ProtDelay;           //  1byte
        u8 SCDProtThred;            //  1byte 
        u8 SCDProtDelay;         	//  1byte
        s16 OCCRecoverThred;        //	2byte 
        s16 OCD3ProtThred;         	//  2byte
        u8 OCD3ProtDelay;           //  1byte
        s16 OCDRecoverThred;        //  2byte
        u8 OCDLProtLimit;           //  1byte 
        u8 OCDLCountDecDelay;      	//  1byte
}tSettingProtType;

//0x9291-0x92B0
typedef struct
{
        u8 OCDLRecoverDelay;      	//  1byte
        s16 OCDLRecoverThred;      	//	2byte 
        u8 SCDRecoverDelay;         //  1byte
        u8 SCDLProtLimit;           //	1byte
        u8 SCDLCountDecDelay;       //	1byte
        u8 SCDLRecoverDelay;      	//	1byte
        s16 SCDLRecoverThred;       //  2byte
        s8 OTCProtThred;        	//	1byte
        u8 OTCProtDelay;         	//	1byte
        s8 OTCProtRecover;          //	1byte
        s8 OTDProtThred;            //	1byte
        u8 OTDProtDelay;            //	1byte 
        s8 OTDProtRecover;          //	1byte
        u8 OTFProtThred;            //	1byte
        u8 OTFProtDelay;            //	1byte 
        u8 OTFProtRecover;          //  1byte
        s8 OTINTProtThred;          //  1byte
        u8 OTINTProtDelay;          //  1byte
        s8 OTINTProtRecover;        //  1byte 
        s8 UTCProtThred;            //  1byte
        u8 UTCProtDelay;       		//  1byte
        s8 UTCProtRecover;         	//  1byte
        s8 UTDProtThred;            //  1byte
        u8 UTDProtDelay;            //  1byte
        s8 UTDProtRecover;          //  1byte 
        s8 UTINTProtThred;			//  1byte
        u8 UTINTProtDelay;			//  1byte
        s8 UTINTProtRecover;		//  1byte
        u8 RecoverTime;				//  1byte
        u8 OCCPACKTDlow;			//  1byte
}tSettingProtTempType;

//0x92B1-0x92D0
typedef struct
{
        u8 OCCPACKTDhigh;         	//  1byte
        u16 HWDProtDelay;         	//	2byte 
        u8 LoadActiveTime;          //  1byte
        u8 LoadRetryTime;           //	1byte
        u16 LoadTimeout;  		    //	2byte
        u8 Rsvd1[2];    		    //	2byte 0x92B8
        s16 PTOProtChgThred;        //  2byte
        u16 PTOProtDelay;        	//	2byte
        u16 PTOProtReset;           //	2byte
        u8 EnPFA;      				//	1byte
        u8 EnPFB;    			    //	1byte
        u8 EnPFC;      				//	1byte 
        u8 EnPFD;         			//	1byte
        u8 PFAlertMaskA;            //	1byte
        u8 PFAlertMaskB;            //	1byte 
        u8 PFAlertMaskC;            //  1byte
        u8 PFAlertMaskD;            //  1byte
        u16 CUDEPProtThred;         //  2byte
        u8 CUDEPProtDelay;          //  1byte 
        u16 SUVProtThred;         	//  2byte
        u8 SUVProtDelay;            //	2byte 
        u16 SOVProtThred;         	//  2byte
        u8 SOVProtDelay;            //  1byte
}tSettingPFType;

//0x92D1-0x92F0
typedef struct
{
        u16 TOSProtThred;           //  2byte
        u8 TOSProtDelay;            //  1byte  
        s16 SOCCProtThred;          //  2byte
        u8 SOCCProtDelay;           //  1byte  
        s16 SOCDProtThred;          //  2byte
        u8 SOCDProtDelay;           //  1byte 
        s8 SOTProtThred;      		//	1byte
        u8 SOTProtDelay;    		//	1byte
        u8 SOTFProtThred;      		//	1byte 
        u8 SOTFProtDelay;           //	1byte
        u16 VIMRCheckVolt;          //	2byte
        u16 VIMRMaxRelaxCurr;       //	2byte 
        u16 VIMRThred;              //	2byte 
        u8 VIMRDelay;               //  1byte
        u16 VIMRminDuration;        //  2byte
        u16 VIMACheckVolt;          //  2byte
        u16 VIMAMinActiveCurr;      //  2byte 
        u16 VIMAThred;             	//  2byte
        u8 VIMADelay;               //	2byte 
        u16 CFETFOFFThred;          //  2byte
        u8 CFETFOFFDelay;           //  1byte 
}tSettingPF2Type;

//0x92F1-0x9310
typedef struct
{
        s16 DFETFOFFThred;           //  2byte
        u8 DFETFOFFDelay;            //  1byte  
        u16 VSSFFailThred;           //  2byte
        u8 VSSFDelay;                //  1byte  
        u8 LVL2Delay;         		 //  1byte
        u8 LFOFDelay;          		 //  1byte 
        u8 HWMXDelay;      	         //  1byte
        u8 CFETOFFConfig;    		 //  1byte
        u8 DFETOFFConfig;      		 //	 1byte 
        u8 ALERTConfig;              //  1byte
        u8 TS1Config;                //  1byte
        u8 TS2Config;                //	 1byte 
        u8 TS3Config;                //  1byte 
        u8 HDQConfig;                //  1byte
        u8 DCHGConfig;               //  1byte
        u8 DDSGConfig;               //  1byte
        u8 DAConfig;                 //  1byte
        u16 VcellMode;               //  2byte
        u8 Rsvd1;                    //  1byte 0x9306
        u8 CC3Samples;               //  1byte 
        u8 FETOptions;               //  1byte 
        u8 ChgPumpConfig;            //  1byte 
        u16 preChgStartVolt;         //  2byte
        u16 preChgStoptVolt;         //  2byte
        u8 preDischgTimeout;         //  1byte 
        u8 preDischgStopDelta;       //  1byte
        u8 DsgCurrThredlow;          //	 1byte 
}tConfigPinType;

//0x9311-0x9330
typedef struct
{
        u8 DsgCurrThredhigh;         //	 1byte 
        u16 ChgCurrThred;            //  2byte
        u8 OpenWireCheckTime;        //  1byte 
        u16 Cell1Interconnect;		 //  2byte
        u16 Cell2Interconnect;		 //  2byte
        u16 Cell3Interconnect;		 //  2byte
        u16 Cell4Interconnect;		 //  2byte
        u16 Cell5Interconnect;		 //  2byte
        u16 Cell6Interconnect;		 //  2byte
        u16 Cell7Interconnect;		 //  2byte
        u16 Cell8Interconnect;		 //  2byte
        u16 Cell9Interconnect;		 //  2byte
        u16 Cell10Interconnect;		 //  2byte
        u16 Cell11Interconnect;		 //  2byte
        u16 Cell12Interconnect;		 //  2byte
        u16 Cell13Interconnect;		 //  2byte
        u16 Cell14Interconnect;		 //  2byte
}tCellCheckType; 

//0x9331-0x9350
typedef struct
{
        u16 Cell15Interconnect;		 //  2byte
        u16 Cell16Interconnect;		 //  2byte  
        u8  BalanceConfig;           //  1byte
        s8  MinCellTemp;             //  1byte
        s8  MaxCellTemp;             //  1byte 
        s8  MaxInternalTemp;         //  1byte
        u8  CellBalanceInteval;      //	 1byte 
        u8  CellBalanMaxCells;       //  1byte
        u16  BalanMincellVChg;       //  2byte 
        u8  BalanMinDeltaChg;		 //  1byte
        u8  BalanStopDelta;			 //  1byte
        u16 BalanMinVRelax;			 //  2byte
        u8 BalanMinDeltaRelax;		 //  1byte
        u8 BalanStopDeltaRelax;		 //  1byte
        u16 MfgStatusInit;	 		 //  2byte
        u8  Rsvd2[12];               //  12byte   9345-9250
}tCellBalanceType;

//************************************************************************************************
//定义传输结构体结束
//************************************************************************************************
#pragma pack()

#pragma pack(1)
//************************************************************************************************
//定义配置显示结构体
//************************************************************************************************
typedef struct
{
        //Fuse
        u16 MinBlowFVolt;           //熔断保险丝的最小电压   2byte
        u8 FBlowTimeout;            //	1byte

        //Configuration
        u16 PowerCfg;               //  2byte
        u8 Reg12Cfg;                //	1byte
        u8 Reg0Cfg;                 //	1byte
        u8 HWDReg;                  //	1byte
        u8 CommType;                //	1byte
        u8 I2CAddr;                 //	1byte
        u8 SPICfg;                  //	1byte
        u8 CommIdleTime;            //	1byte
        u8 CFETOFFConfig;    			   //  1byte
        u8 DFETOFFConfig;      		   //	 1byte 
        u8 ALERTConfig;              //  1byte
        u8 TS1Config;                //  1byte
        u8 TS2Config;                //	 1byte 
        u8 TS3Config;                //  1byte 
        u8 HDQConfig;                //  1byte
        u8 DCHGConfig;               //  1byte
        u8 DDSGConfig;               //  1byte
        u8 DAConfig;                 //  1byte
        u16 VcellMode;               //  2byte
        u8 CC3Samples;               //  1byte 
		
        //Protection
        u16 ProtCfg;                //	2byte
        u8 EnProtA;                 //	1byte 
        u8 EnProtB;                 //	1byte
        u8 EnProtC;                 //	1byte
        u8 CFETProtA;               //  1byte
        u8 CFETProtB;               //  1byte
        u8 CFETProtC;               //  1byte
        u8 DFETProtA;         		  //  1byte
        u8 DFETProtB;               //	1byte 
        u8 DFETProtC;             	//  1byte
        u16 BodyDiodeThred;         //  2byte

        //Alarm
        u16 DefAlarmMask;         	//  1byte
        u8 SFAlertMaskA;      			//  1byte
        u8 SFAlertMaskB;       			//  1byte
        u8 SFAlertMaskC;      			//  1byte
        u8 PFAlertMaskA;            //	1byte
        u8 PFAlertMaskB;            //	1byte 
        u8 PFAlertMaskC;            //  1byte
        u8 PFAlertMaskD;            //  1byte
		
		//Permanent Failure
        u8 EnPFA;      				      //	1byte
        u8 EnPFB;    							  //	1byte
        u8 EnPFC;      							//	1byte 
        u8 EnPFD;         				  //	1byte

        //FET
        u8 FETOptions;               //  1byte 
        u8 ChgPumpConfig;            //  1byte 
        u16 preChgStartVolt;         //  2byte
        u16 preChgStoptVolt;         //  2byte
        u8 preDischgTimeout;         //  1byte 
        u8 preDischgStopDelta;       //  1byte

        u16 DsgCurrThred;            //	 2byte 
        u16 ChgCurrThred;            //  2byte
        u8 OpenWireCheckTime;        //  1byte 

        u16 Cell1Interconnect;			 //  2byte
        u16 Cell2Interconnect;			 //  2byte
        u16 Cell3Interconnect;			 //  2byte
        u16 Cell4Interconnect;			 //  2byte
        u16 Cell5Interconnect;			 //  2byte
        u16 Cell6Interconnect;			 //  2byte
        u16 Cell7Interconnect;			 //  2byte
        u16 Cell8Interconnect;			 //  2byte
        u16 Cell9Interconnect;			 //  2byte
        u16 Cell10Interconnect;			 //  2byte
        u16 Cell11Interconnect;			 //  2byte
        u16 Cell12Interconnect;			 //  2byte
        u16 Cell13Interconnect;			 //  2byte
        u16 Cell14Interconnect;			 //  2byte
        u16 Cell15Interconnect;			 //  2byte
        u16 Cell16Interconnect;			 //  2byte
        u16 MfgStatusInit;	 				 //  2byte
		
		//Cell Balancing Config
        u8  BalanceConfig;           //  1byte
        s8  MinCellTemp;             //  1byte
        s8  MaxCellTemp;             //  1byte 
        s8  MaxInternalTemp;         //  1byte
        u8  CellBalanceInteval;      //	 1byte 
        u8  CellBalanMaxCells;       //  1byte
        u16  BalanMincellVChg;       //  2byte 
        u8  BalanMinDeltaChg;	     //  1byte
        u8  BalanStopDelta;			 //  1byte
        u16 BalanMinVRelax;			 //  2byte
        u8 BalanMinDeltaRelax;		 //  1byte
        u8 BalanStopDeltaRelax;		 //  1byte
}tSettingCfg;

typedef struct
{
        u16 ShutCellVolt;            //  2byte
        u16 ShutStackVolt;           //  2byte
        u8 LowVShutDelay;            //  1byte
        u8 ShutTemp;                 //  1byte
        u8 ShutTempDelay;            //  1byte
        u8 FETOffDelay;              //	 1byte
        u8 ShutCmdDelay;             //  1byte
        u8 AutoShutTime;             //	 1byte
        u8 RAMFailShutTime;          //	 1byte
        u16 SleepCurr;               //  2byte
        u8 VoltTime;                 //  1byte
        u16 WakeCompaCurr;           //  2byte
        u8 SleepHysTime;             //  1byte
        u16 SleepChgVoltThred;       //  2byte
        u16 SleepChgPACKTD;          //  2byte
}tPowerCfg;

typedef struct
{
        u8 CUVProtThred;             //	1byte
        u16 CUVProtDelay;        		 //	2byte
        u8 CUVProtRecover;      	   //	1byte
        u8 COVProtThred;      		   //	1byte
        u16 COVProtDelay;        	   //  2byte
        u8 COVProtRecover;           //	1byte
        u8 COVLProtLimit;            //	1byte
        u8 COVLCountDecDelay;        //	1byte
        u8 COVLRecoverDelay;         //	1byte 
        u8 OCCProtThred;             //	1byte
        u8 OCCProtDelay;             //	1byte
        s16 OCCRecoverThred;         //	2byte
        u16 OCCPACKTD;				   		 // 2byte
        u8 OCD1ProtThred;            //	1byte 
        u8 OCD1ProtDelay;            //  1byte
        u8 OCD2ProtThred;            //  1byte
        u8 OCD2ProtDelay;            //  1byte
        u8 SCDProtThred;             //  1byte 
        u8 SCDProtDelay;         		 //  1byte
        u8 SCDRecoverDelay;          //  1byte
        s16 OCD3ProtThred;           //  2byte
        u8 OCD3ProtDelay;            //  1byte
        s16 OCDRecoverThred;         //  2byte
        u8 OCDLProtLimit;            //  1byte 
        u8 OCDLCountDecDelay;      	 //  1byte
        u8 OCDLRecoverDelay;      	//  1byte
        s16 OCDLRecoverThred;      	//	2byte 
	  
        u8 SCDLProtLimit;           //	1byte
        u8 SCDLCountDecDelay;       //	1byte
        u8 SCDLRecoverDelay;      	//	1byte
        s16 SCDLRecoverThred;       //  2byte
        s8 OTCProtThred;        	  //	1byte
        u8 OTCProtDelay;         	  //	1byte
        s8 OTCProtRecover;          //	1byte
        s8 OTDProtThred;            //	1byte
        u8 OTDProtDelay;            //	1byte 
        s8 OTDProtRecover;          //	1byte
        u8 OTFProtThred;            //	1byte
        u8 OTFProtDelay;            //	1byte 
        u8 OTFProtRecover;          //  1byte
        s8 OTINTProtThred;          //  1byte
        u8 OTINTProtDelay;          //  1byte
        s8 OTINTProtRecover;        //  1byte 
        s8 UTCProtThred;         		//  1byte
        u8 UTCProtDelay;       		  //  1byte
        s8 UTCProtRecover;         	//  1byte
        s8 UTDProtThred;            //  1byte
        u8 UTDProtDelay;            //  1byte
        s8 UTDProtRecover;          //  1byte 
        s8 UTINTProtThred;					//  1byte
        u8 UTINTProtDelay;					//  1byte
        s8 UTINTProtRecover;				//  1byte
        u8 RecoverTime;							//  1byte
		
        u16 HWDProtDelay;         	//	2byte 
        u8 LoadActiveTime;          //  1byte
        u8 LoadRetryTime;           //	1byte
        u16 LoadTimeout;  		      //	2byte
        s16 PTOProtChgThred;        //  2byte
        u16 PTOProtDelay;        	  //	2byte
        u16 PTOProtReset;           //	2byte
}tProtCfg;

typedef struct
{
        u16 CUDEPProtThred;         //  2byte
        u8 CUDEPProtDelay;          //  1byte 
        u16 SUVProtThred;         	//  2byte
        u8 SUVProtDelay;            //	2byte 
        u16 SOVProtThred;         	//  2byte
        u8 SOVProtDelay;            //  1byte
        u16 TOSProtThred;           //  2byte
        u8 TOSProtDelay;            //  1byte  
        s16 SOCCProtThred;          //  2byte
        u8 SOCCProtDelay;           //  1byte  
        s16 SOCDProtThred;          //  2byte
        u8 SOCDProtDelay;           //  1byte 
        s8 SOTProtThred;      		  //	1byte
        u8 SOTProtDelay;    				//	1byte
        u8 SOTFProtThred;      			//	1byte 
        u8 SOTFProtDelay;           //	1byte
        u16 VIMRCheckVolt;          //	2byte
        u16 VIMRMaxRelaxCurr;       //	2byte 
        u16 VIMRThred;              //	2byte 
        u8 VIMRDelay;               //  1byte
        u16 VIMRminDuration;        //  2byte
        u16 VIMACheckVolt;          //  2byte
        u16 VIMAMinActiveCurr;      //  2byte 
        u16 VIMAThred;             	//  2byte
        u8 VIMADelay;               //	2byte 
        u16 CFETFOFFThred;          //  2byte
        u8 CFETFOFFDelay;           //  1byte 
        s16 DFETFOFFThred;           //  2byte
        u8 DFETFOFFDelay;            //  1byte  
        u16 VSSFFailThred;           //  2byte
        u8 VSSFDelay;                //  1byte  
        u8 LVL2Delay;         			 //  1byte
        u8 LFOFDelay;          			 //  1byte 
        u8 HWMXDelay;      	         //  1byte
}tPeFailCfg;

typedef struct
{
        u8 SecuritySettings;        //	1byte
        u16 UnsealKeyStep1;         //	2byte
        u16 UnsealKeyStep2;         //	2byte
        u16 FuAcKeyStep1;           //	2byte
        u16 FuAcKeyStep2;           //	2byte
}tSecurityCfg;

#pragma pack()
//************************************************************************************************
//定义配置显示结构体结束
//************************************************************************************************
extern  tSettingShutType  SettingShut;		      //0x9231-0x9250: Configuration and power shutdown 
extern  tSecurityProtType SecurityProt;         //0x9251-0x9270: Security and Protections
extern  tSettingProtType  SettingProt;          //0x9271-0x9290: Settings and Protections
extern  tSettingProtTempType SettingProtTemp;		//0x9291-0x92b0: Settings and Temp Protections
extern  tSettingPFType  SettingPF;              //0x92b1-0x92d0: Settings and PF Protections
extern  tSettingPF2Type  SettingPF2;            //0x92d1-0x92f0: Settings and PF Protections
extern  tConfigPinType  ConfigPin;              //0x92f1-0x9310: Settings and Pin Configuration
extern  tCellCheckType  CellCheck;              //0x9311-0x9330: Settings and Cell Check 
extern  tCellBalanceType  CellBalance;          //0x9331-0x9350: Settings and Cell Balancing 

//*************************************************************************************************
//Settings页参数定义 
//**************************************************************************************************
#define gMinBlowFVolt           SettingCfg.MinBlowFVolt              
#define gFBlowTimeout           SettingCfg.FBlowTimeout            
#define gPowerCfg               SettingCfg.PowerCfg
#define gReg12Cfg	            SettingCfg.Reg12Cfg
#define gReg0Cfg                SettingCfg.Reg0Cfg        
#define gHWDReg                 SettingCfg.HWDReg
#define gCommType               SettingCfg.CommType                 //	 
#define gI2CAddr                SettingCfg.I2CAddr                  //	 
#define gSPICfg                 SettingCfg.SPICfg                   //	 
#define gCommIdleTime           SettingCfg.CommIdleTime             //	 
#define gCFETOFFConfig          SettingCfg.CFETOFFConfig     			   //   
#define gDFETOFFConfig          SettingCfg.DFETOFFConfig       		   //	   
#define gALERTConfig            SettingCfg.ALERTConfig               //   
#define gTS1Config              SettingCfg.TS1Config                 //   
#define gTS2Config              SettingCfg.TS2Config                 //	   
#define gTS3Config              SettingCfg.TS3Config                 //    
#define gHDQConfig              SettingCfg.HDQConfig                 //   
#define gDCHGConfig             SettingCfg.DCHGConfig                //   
#define gDDSGConfig             SettingCfg.DDSGConfig                //   
#define gDAConfig               SettingCfg.DAConfig                  //   
#define gVcellMode              SettingCfg.VcellMode                //   
#define gCC3Samples             SettingCfg.CC3Samples                //    
//Protection
#define gProtCfg                SettingCfg.ProtCfg                 //	 
#define gEnProtA                SettingCfg.EnProtA                  //	  
#define gEnProtB                SettingCfg.EnProtB                  //	 
#define gEnProtC                SettingCfg.EnProtC                  //	 
#define gCFETProtA              SettingCfg.CFETProtA                //   
#define gCFETProtB              SettingCfg.CFETProtB                //   
#define gCFETProtC              SettingCfg.CFETProtC                //   
#define gDFETProtA              SettingCfg.DFETProtA          		  //   
#define gDFETProtB              SettingCfg.DFETProtB                //	  
#define gDFETProtC              SettingCfg.DFETProtC              	//   
#define gBodyDiodeThred         SettingCfg.BodyDiodeThred          //   
//Alarm
#define gDefAlarmMask           SettingCfg.DefAlarmMask          	  //   
#define gSFAlertMaskA           SettingCfg.SFAlertMaskA       			//   
#define gSFAlertMaskB           SettingCfg.SFAlertMaskB        			//   
#define gSFAlertMaskC           SettingCfg.SFAlertMaskC       			//   
#define gPFAlertMaskA           SettingCfg.PFAlertMaskA             //	 
#define gPFAlertMaskB           SettingCfg.PFAlertMaskB             //	  
#define gPFAlertMaskC           SettingCfg.PFAlertMaskC             //   
#define gPFAlertMaskD           SettingCfg.PFAlertMaskD             //   
//Permanent Failure
#define gEnPFA                  SettingCfg.EnPFA       				      //	 
#define gEnPFB                  SettingCfg.EnPFB     							  //	 
#define gEnPFC                  SettingCfg.EnPFC       							//	  
#define gEnPFD                  SettingCfg.EnPFD          				  //	 
//FET
#define gFETOptions             SettingCfg.FETOptions                //    
#define gChgPumpConfig          SettingCfg.ChgPumpConfig             //    
#define gpreChgStartVolt        SettingCfg.preChgStartVolt          //   
#define gpreChgStoptVolt        SettingCfg.preChgStoptVolt          //   
#define gpreDischgTimeout       SettingCfg.preDischgTimeout          //    
#define gpreDischgStopDelta     SettingCfg.preDischgStopDelta        //   
#define gDsgCurrThred           SettingCfg.DsgCurrThred             //	   
#define gChgCurrThred           SettingCfg.ChgCurrThred             //   
#define gOpenWireCheckTime      SettingCfg.OpenWireCheckTime         //    
		
#define gCell1Interconnect      SettingCfg.Cell1Interconnect 			 //   
#define gCell2Interconnect      SettingCfg.Cell2Interconnect 			 //   
#define gCell3Interconnect      SettingCfg.Cell3Interconnect 			 //   
#define gCell4Interconnect      SettingCfg.Cell4Interconnect 			 //   
#define gCell5Interconnect      SettingCfg.Cell5Interconnect 			 //   
#define gCell6Interconnect      SettingCfg.Cell6Interconnect 			 //   
#define gCell7Interconnect      SettingCfg.Cell7Interconnect 			 //   
#define gCell8Interconnect      SettingCfg.Cell8Interconnect 			 //   
#define gCell9Interconnect      SettingCfg.Cell9Interconnect 			 //   
#define gCell10Interconnect     SettingCfg.Cell10Interconnect 			 //   
#define gCell11Interconnect     SettingCfg.Cell11Interconnect 			 // 
#define gCell12Interconnect     SettingCfg.Cell12Interconnect 			 // 
#define gCell13Interconnect     SettingCfg.Cell13Interconnect 			 // 
#define gCell14Interconnect     SettingCfg.Cell14Interconnect 			 // 
#define gCell15Interconnect     SettingCfg.Cell15Interconnect 			 //
#define gCell16Interconnect     SettingCfg.Cell16Interconnect 			 //
#define gMfgStatusInit          SettingCfg.MfgStatusInit 	 				 //   
//Cell Balancing Config
#define gBalanceConfig          SettingCfg.BalanceConfig            //   
#define gMinCellTemp            SettingCfg.MinCellTemp              //   
#define gMaxCellTemp            SettingCfg.MaxCellTemp              //    
#define gMaxInternalTemp        SettingCfg.MaxInternalTemp          //   
#define gCellBalanceInteval     SettingCfg.CellBalanceInteval       //	   
#define gCellBalanMaxCells      SettingCfg.CellBalanMaxCells        //   
#define gBalanMincellVChg       SettingCfg.BalanMincellVChg         //    
#define gBalanMinDeltaChg       SettingCfg.BalanMinDeltaChg 			 	 //   
#define gBalanStopDelta         SettingCfg.BalanStopDelta 			 		 //   
#define gBalanMinVRelax         SettingCfg.BalanMinVRelax 			 		 //   
#define gBalanMinDeltaRelax     SettingCfg.BalanMinDeltaRelax 			 //   
#define gBalanStopDeltaRelax    SettingCfg.BalanStopDeltaRelax 			 //   
//=================================================================================================
//Power页参数定义 
//=================================================================================================
#define gShutCellVolt           PowerCfg.ShutCellVolt             //   
#define gShutStackVolt          PowerCfg.ShutStackVolt            //   
#define gLowVShutDelay          PowerCfg.LowVShutDelay             //   
#define gShutTemp               PowerCfg.ShutTemp                  //   
#define gShutTempDelay          PowerCfg.ShutTempDelay             //   
#define gFETOffDelay            PowerCfg.FETOffDelay               //	  
#define gShutCmdDelay           PowerCfg.ShutCmdDelay              //   
#define gAutoShutTime           PowerCfg.AutoShutTime              //	  
#define gRAMFailShutTime        PowerCfg.RAMFailShutTime           //	  
#define gSleepCurr              PowerCfg.SleepCurr                //   
#define gVoltTime               PowerCfg.VoltTime                  //   
#define gWakeCompaCurr          PowerCfg.WakeCompaCurr            //   
#define gSleepHysTime           PowerCfg.SleepHysTime              //   
#define gSleepChgVoltThred      PowerCfg.SleepChgVoltThred        //   
#define gSleepChgPACKTD         PowerCfg.SleepChgPACKTD           // 
//************************************************************************************************
//Protections页参数定义 
//************************************************************************************************
#define gCUVProtThred           ProtCfg.CUVProtThred            //	 
#define gCUVProtDelay           ProtCfg.CUVProtDelay         		//	 
#define gCUVProtRecover         ProtCfg.CUVProtRecover       	  //	 
#define gCOVProtThred           ProtCfg.COVProtThred       		  //	 
#define gCOVProtDelay           ProtCfg.COVProtDelay         	  //   
#define gCOVProtRecover         ProtCfg.COVProtRecover          //	 
#define gCOVLProtLimit          ProtCfg.COVLProtLimit           //	 
#define gCOVLCountDecDelay      ProtCfg.COVLCountDecDelay       //	 
#define gCOVLRecoverDelay       ProtCfg.COVLRecoverDelay        //	  
#define gOCCProtThred           ProtCfg.OCCProtThred            //	 
#define gOCCProtDelay           ProtCfg.OCCProtDelay            //	 
#define gOCCRecoverThred        ProtCfg.OCCRecoverThred         //	 
#define gOCCPACKTD              ProtCfg.OCCPACKTD 				      //  
#define gOCD1ProtThred          ProtCfg.OCD1ProtThred           //	  
#define gOCD1ProtDelay          ProtCfg.OCD1ProtDelay           //   
#define gOCD2ProtThred          ProtCfg.OCD2ProtThred           //   
#define gOCD2ProtDelay          ProtCfg.OCD2ProtDelay           //   
#define gSCDProtThred           ProtCfg.SCDProtThred            //    
#define gSCDProtDelay           ProtCfg.SCDProtDelay          	//   
#define gSCDRecoverDelay        ProtCfg.SCDRecoverDelay         //   
#define gOCD3ProtThred          ProtCfg.OCD3ProtThred           //   
#define gOCD3ProtDelay          ProtCfg.OCD3ProtDelay           //   
#define gOCDRecoverThred        ProtCfg.OCDRecoverThred         //   
#define gOCDLProtLimit          ProtCfg.OCDLProtLimit           //    
#define gOCDLCountDecDelay      ProtCfg.OCDLCountDecDelay       //   
#define gOCDLRecoverDelay       ProtCfg.OCDLRecoverDelay       	//   
#define gOCDLRecoverThred       ProtCfg.OCDLRecoverThred       	//	  
	  
#define gSCDLProtLimit          ProtCfg.SCDLProtLimit           //	 
#define gSCDLCountDecDelay      ProtCfg.SCDLCountDecDelay       //	 
#define gSCDLRecoverDelay       ProtCfg.SCDLRecoverDelay       	//	 
#define gSCDLRecoverThred       ProtCfg.SCDLRecoverThred        //   
#define gOTCProtThred           ProtCfg.OTCProtThred         	  //	 
#define gOTCProtDelay           ProtCfg.OTCProtDelay          	//	 
#define gOTCProtRecover         ProtCfg.OTCProtRecover          //	 
#define gOTDProtThred           ProtCfg.OTDProtThred            //	 
#define gOTDProtDelay           ProtCfg.OTDProtDelay            //	  
#define gOTDProtRecover         ProtCfg.OTDProtRecover          //	 
#define gOTFProtThred           ProtCfg.OTFProtThred            //	 
#define gOTFProtDelay           ProtCfg.OTFProtDelay            //	  
#define gOTFProtRecover         ProtCfg.OTFProtRecover          //   
#define gOTINTProtThred         ProtCfg.OTINTProtThred          //   
#define gOTINTProtDelay         ProtCfg.OTINTProtDelay          //   
#define gOTINTProtRecover       ProtCfg.OTINTProtRecover        //    
#define gUTCProtThred           ProtCfg.UTCProtThred            //   
#define gUTCProtDelay           ProtCfg.UTCProtDelay        	  //   
#define gUTCProtRecover         ProtCfg.UTCProtRecover          //   
#define gUTDProtThred           ProtCfg.UTDProtThred            //   
#define gUTDProtDelay           ProtCfg.UTDProtDelay            //   
#define gUTDProtRecover         ProtCfg.UTDProtRecover          //    
#define gUTINTProtThred         ProtCfg.UTINTProtThred 					//   
#define gUTINTProtDelay         ProtCfg.UTINTProtDelay 					//   
#define gUTINTProtRecover       ProtCfg.UTINTProtRecover 				//   
#define gRecoverTime            ProtCfg.RecoverTime 						//   
		
#define gHWDProtDelay           ProtCfg.HWDProtDelay          	//	  
#define gLoadActiveTime         ProtCfg.LoadActiveTime          //   
#define gLoadRetryTime          ProtCfg.LoadRetryTime           //	 
#define gLoadTimeout            ProtCfg.LoadTimeout   		      //	 
#define gPTOProtChgThred        ProtCfg.PTOProtChgThred         //   
#define gPTOProtDelay           ProtCfg.PTOProtDelay         	  //	 
#define gPTOProtReset           ProtCfg.PTOProtReset            //	 
//**************************************************************************************************
//Permanent Fail页参数定义 
//**************************************************************************************************
#define gCUDEPProtThred         PeFailCfg.CUDEPProtThred          //   
#define gCUDEPProtDelay         PeFailCfg.CUDEPProtDelay          //    
#define gSUVProtThred           PeFailCfg.SUVProtThred          	//   
#define gSUVProtDelay           PeFailCfg.SUVProtDelay            //	  
#define gSOVProtThred           PeFailCfg.SOVProtThred          	//   
#define gSOVProtDelay           PeFailCfg.SOVProtDelay            //   
#define gTOSProtThred           PeFailCfg.TOSProtThred            //   
#define gTOSProtDelay           PeFailCfg.TOSProtDelay            //     
#define gSOCCProtThred          PeFailCfg.SOCCProtThred           //   
#define gSOCCProtDelay          PeFailCfg.SOCCProtDelay           //     
#define gSOCDProtThred          PeFailCfg.SOCDProtThred           //   
#define gSOCDProtDelay          PeFailCfg.SOCDProtDelay           //    
#define gSOTProtThred           PeFailCfg.SOTProtThred       		  //	 
#define gSOTProtDelay           PeFailCfg.SOTProtDelay     				//	 
#define gSOTFProtThred          PeFailCfg.SOTFProtThred       		//	  
#define gSOTFProtDelay          PeFailCfg.SOTFProtDelay           //	 
#define gVIMRCheckVolt          PeFailCfg.VIMRCheckVolt           //	 
#define gVIMRMaxRelaxCurr       PeFailCfg.VIMRMaxRelaxCurr        //	  
#define gVIMRThred              PeFailCfg.VIMRThred               //	  
#define gVIMRDelay              PeFailCfg.VIMRDelay               //   
#define gVIMRminDuration        PeFailCfg.VIMRminDuration         //   
#define gVIMACheckVolt          PeFailCfg.VIMACheckVolt           //   
#define gVIMAMinActiveCurr      PeFailCfg.VIMAMinActiveCurr       //    
#define gVIMAThred              PeFailCfg.VIMAThred              	//   
#define gVIMADelay              PeFailCfg.VIMADelay               //	  
#define gCFETFOFFThred          PeFailCfg.CFETFOFFThred           //   
#define gCFETFOFFDelay          PeFailCfg.CFETFOFFDelay           //    
#define gDFETFOFFThred          PeFailCfg.DFETFOFFThred           //   
#define gDFETFOFFDelay          PeFailCfg.DFETFOFFDelay           //     
#define gVSSFFailThred          PeFailCfg.VSSFFailThred           //   
#define gVSSFDelay              PeFailCfg.VSSFDelay               //     
#define gLVL2Delay              PeFailCfg.LVL2Delay          			//   
#define gLFOFDelay              PeFailCfg.LFOFDelay           		//    
#define gHWMXDelay              PeFailCfg.HWMXDelay       	      //   
//*************************************************************************************************
//Security页参数定义 
//*************************************************************************************************
#define gSecuritySettings       SecurityCfg.SecuritySettings        //	
#define gUnsealKeyStep1         SecurityCfg.UnsealKeyStep1          //	
#define gUnsealKeyStep2         SecurityCfg.UnsealKeyStep2          //	
#define gFuAcKeyStep1           SecurityCfg.FuAcKeyStep1            //
#define gFuAcKeyStep2           SecurityCfg.FuAcKeyStep2            //
//**************************************************************************************************
//**************************************************************************************************

/* OTP状态存储结构体 */
typedef struct
{
		u8 	OTPState;						      /*OTP状态*/
		u16 crc16;										/*CRC16*/
}t_OTPInfoTypeDef;

typedef struct
{
	  u16 RegAddr;
	  void* pOTPCfg;
}tOTPRegistList;

extern u16 OTPCompleted;
//=============================================================================
//接口函数申明
//=============================================================================
//==============================================================================
//函数名称: void Init_OTPData_Cfg(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 
//注意事项:  
//==============================================================================
void Init_OTPData_Cfg(void);
void Afe_OTP_Programming(void);
u8 OTP_SettingData_Compare_Revise(void);
#endif 
//**************************************************************************************************
