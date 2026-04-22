//==============================================================================
//				                  欣动能源
//                            
//------------------------------------------------------------------------------
//文件名称: OTPCfg.c
//文件标识:
//摘要    : 数据池数据准备工作
//------------------------------------------------------------------------------
//当前版本:
//作者    :
//完成日期:
//------------------------------------------------------------------------------
//取代版本:
//原作者  :
//完成日期:
//==============================================================================

//==============================================================================
//包含的头文件
//==============================================================================

#include "AFEManage.h"
#include "OTPCfg.h"

#define OTP_CHECK_NUM      0x8E7D  //OTP修改，对应的OTPCHECK也需要修改
//==============================================================================
//全局变量定义
//==============================================================================
//传输参数结构体
tSettingShutType  SettingShut;		    //0x9231-0x9250: Configuration and power shutdown 
tSecurityProtType SecurityProt;         //0x9251-0x9270: Security and Protections
tSettingProtType  SettingProt;          //0x9271-0x9290: Settings and Protections
tSettingProtTempType SettingProtTemp;   //0x9291-0x92b0: Settings and Temp Protections
tSettingPFType  SettingPF;              //0x92b1-0x92d0: Settings and PF Protections
tSettingPF2Type  SettingPF2;            //0x92d1-0x92f0: Settings and PF Protections
tConfigPinType  ConfigPin;              //0x92f1-0x9310: Settings and Pin Configuration
tCellCheckType  CellCheck;              //0x9311-0x9330: Settings and Cell Check 
tCellBalanceType  CellBalance;          //0x9331-0x9350: Settings and Cell Balancing 

//显示页面参数结构体 
tSettingCfg SettingCfg;
tPowerCfg PowerCfg;
tProtCfg ProtCfg;
tPeFailCfg PeFailCfg;
tSecurityCfg SecurityCfg;
u16 OTPCompleted = 0;

static tOTPRegistList OTPCfgList[] = 
{
    {0x9231, &SettingShut},
    {0x9251, &SecurityProt},
    {0x9271, &SettingProt},
    {0x9291, &SettingProtTemp},
    {0x92B1, &SettingPF},
    {0x92D1, &SettingPF2},
    {0x92F1, &ConfigPin},
    {0x9311, &CellCheck},
    {0x9331, &CellBalance},
};


//===================================================================
//使用函数调用申明
//===================================================================

//==============================================================================
//函数名称: void Init_Default_SettingCfg(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 
//注意事项:   
//==============================================================================

void Init_Default_SettingCfg(void)
{
        /*    参数配置请根据:
          \\dcsb-fs\软件部\部门共享文件夹\BMS外设芯片资料\AFE 
          << BQ76952_数据手册_中文.pdf >>
        */

        /*13.3.1 Settings:Fuse*/
        //Settings:Fuse:Min Blow Fuse Voltage
        gMinBlowFVolt=56000;                       
        //Settings:Fuse:Fuse Blow Timeout
        gFBlowTimeout=30;                          	   

        /*13.3.2 Settings:Configuration*/
        //Settings:Configuration:Power Config
        gPowerCfg=0x28a4;
        //Settings:Configuration:REG12 Config
        gReg12Cfg=0x0d;
        //Settings:Configuration:REG0 Config
        gReg0Cfg=0x01;
        //Settings:Configuration:HWD Regulator Options
        gHWDReg=0x24;
        //Settings:Configuration:Comm Type
        gCommType=0x11;
        //Settings:Configuration:I2C Address
        gI2CAddr=0; 
        //Settings:Configuration:SPI Configuration
        gSPICfg=0x00;
        //Settings:Configuration:Comm Idle Time
        gCommIdleTime=0;
        //Settings:Configuration:CFETOFF Pin Config
        gCFETOFFConfig=0;
        //Settings:Configuration:DFETOFF Pin Config
        gDFETOFFConfig=0;
        //Settings:Configuration:ALERT Pin Config
    gALERTConfig=0xaa;
        //Settings:Configuration:TS1 Config
        gTS1Config=0x07;
        //Settings:Configuration:TS2 Config
        gTS2Config=0;
        //Settings:Configuration:TS3 Config
        gTS3Config=0x00;
        //Settings:Configuration:HDQ Pin Config
        gHDQConfig=0x00;
        //Settings:Configuration:DCHG Pin Config
        gDCHGConfig=0x00;
        //Settings:Configuration:DDSG Pin Config
        gDDSGConfig=0x00;
        //ettings:Configuration:DA Configuration
        gDAConfig=0x06;
        //Settings:Configuration:Vcell Mode
        gVcellMode=0x8FFF; 
        //Settings:Configuration:CC3 Samples
        gCC3Samples=80; 

        /*13.3.3 Settings:Protection*/
        //Settings:Protection:Protection Configuration
        gProtCfg=0x600; 
        //Settings:Protection:Enabled Protections A
        gEnProtA=0xcc;
        //Settings:Protection:Enabled Protections B
        gEnProtB=0x33;
        //Settings:Protection:Enabled Protections C
//    gEnProtC=0x02;
        gEnProtC=0x62;
        //Settings:Protection:CHG FET Protections A
        gCFETProtA=0x98; 
        //Settings:Protection:CHG FET Protections B
        gCFETProtB=0x11;  
        //Settings:Protection:CHG FET Protections C
        gCFETProtC=0x02;
        //Settings:Protection:DSG FET Protections A
        gDFETProtA=0xe4;
        //Settings:Protection:DSG FET Protections B
        gDFETProtB=0x22; 
        //Settings:Protection:DSG FET Protections C
//        gDFETProtC=0x02; 
        gDFETProtC=0x62; 
        //Settings:Protection:Body Diode Threshold
        gBodyDiodeThred=100;     

        /*13.3.4 Settings:Alarm*/
        //Settings:Alarm:Default Alarm Mask
        gDefAlarmMask=0x0001;
        //Settings:Alarm:SF Alert Mask A
        gSFAlertMaskA=0x00;  
        //Settings:Alarm:SF Alert Mask B
        gSFAlertMaskB=0x00;
        // Settings:Alarm:SF Alert Mask C
        gSFAlertMaskC=0x00; 
        //Settings:Alarm:PF Alert Mask A
        gPFAlertMaskA=0x00; 
        //Settings:Alarm:PF Alert Mask B
        gPFAlertMaskB=0x00; 
        //Settings:Alarm:PF Alert Mask C
        gPFAlertMaskC=0x00;
        //Settings:Alarm:PF Alert Mask D
        gPFAlertMaskD=0x00;    

        /*13.3.5 Settings:Permanent Failure*/
        //Settings:Permanent Failure:Enabled PF A
        gEnPFA=0; 
        //Settings:Permanent Failure:Enabled PF B        
        gEnPFB=0; 
        //Settings:Permanent Failure:Enabled PF C
        gEnPFC=0x0f; 
        //Settings:Permanent Failure:Enabled PF D
        gEnPFD=0;         			

        /*13.3.6 Settings:FET*/
        // Settings:FET:FET Options
        gFETOptions=0x2E;
        //Settings:FET:Chg Pump Control
        gChgPumpConfig=0x01;
        //Settings:FET:Precharge Start Voltage
        gpreChgStartVolt=0;
        // Settings:FET:Precharge Stop Voltage
        gpreChgStoptVolt=0;
        //Settings:FET:Predischarge Timeout
        gpreDischgTimeout= 0;
        //Settings:FET:Predischarge Stop Delta
        gpreDischgStopDelta=0;

        /*13.3.7 Settings:Current Thresholds*/
        //Settings:Current Thresholds:Dsg Current Threshold
        gDsgCurrThred=10;
        //Settings:Current Thresholds:Chg Current Threshold
        gChgCurrThred=10;            //userA   √

        /*13.3.8 Settings:Cell Open-Wire*/
        // Settings:Cell Open-Wire:Check Time
        gOpenWireCheckTime=20;

        /*13.3.9 Settings:Interconnect Resistances*/
        //Settings:Interconnect Resistances:Cell 1 Interconnect
        gCell1Interconnect=0;
        //Settings:Interconnect Resistances:Cell 2 Interconnect
        gCell2Interconnect=0;
        //Settings:Interconnect Resistances:Cell 3 Interconnect
        gCell3Interconnect=0;
        //Settings:Interconnect Resistances:Cell 4 Interconnect
        gCell4Interconnect=0;
        //Settings:Interconnect Resistances:Cell 5 Interconnect
        gCell5Interconnect=0;
        //Settings:Interconnect Resistances:Cell 6 Interconnect
        gCell6Interconnect=0;
        //Settings:Interconnect Resistances:Cell 7 Interconnect
        gCell7Interconnect=0;
        //Settings:Interconnect Resistances:Cell 8 Interconnect
        gCell8Interconnect=0;
        //Settings:Interconnect Resistances:Cell 9 Interconnect
        gCell9Interconnect=0;
        //Settings:Interconnect Resistances:Cell 10 Interconnect
        gCell10Interconnect=0;
        
        gCell11Interconnect=0;
        gCell12Interconnect=0;
        gCell13Interconnect=0;
        gCell14Interconnect=0;
        gCell15Interconnect=0;
        gCell16Interconnect=0;
        /*13.3.10 Settings:Manufacturing*/
        //Settings:Manufacturing:Mfg Status Init
        gMfgStatusInit=0x0050;

        /*13.3.11 Settings:Cell Balancing Config*/
        //Settings:Cell Balancing Config:Balancing Configuration
        gBalanceConfig=0x03; //Spike
        //Settings:Cell Balancing Config:Min Cell Temp
        gMinCellTemp=-20;
        //Settings:Cell Balancing Config:Max Cell Temp
        gMaxCellTemp=60;
        //Settings:Cell Balancing Config:Max Internal Temp
        gMaxInternalTemp=70;
        //Settings:Cell Balancing Config:Cell Balance Interval
        gCellBalanceInteval=20;
        //Settings:Cell Balancing Config:Cell Balance Max Cells
        gCellBalanMaxCells=6;
        //Settings:Cell Balancing Config:Cell Balance Min Cell V (Charge)
        gBalanMincellVChg=3800;
        //Settings:Cell Balancing Config:Cell Balance Min Delta (Charge)
        gBalanMinDeltaChg=50;
        //Settings:Cell Balancing Config:Cell Balance Stop Delta (Charge)
        gBalanStopDelta=20;
        //Settings:Cell Balancing Config:Cell Balance Min Cell V (Relax)
        gBalanMinVRelax=3800;
        //Settings:Cell Balancing Config:Cell Balance Min Delta (Relax)
        gBalanMinDeltaRelax=50;
        //Settings:Cell Balancing Config:Cell Balance Stop Delta (Relax)
        gBalanStopDeltaRelax=20;
}

//******************************************************************************
//函数名称: void Init_Default_PowerCfg(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 
//注意事项: 
//******************************************************************************
void Init_Default_PowerCfg(void)
{      
        /*13.4.1 Power:Shutdown*/
        //Power:Shutdown:Shutdown Cell Voltage
        gShutCellVolt=0;
        //Power:Shutdown:Shutdown Stack Voltage
        gShutStackVolt=6000;
        //Power:Shutdown:Low V Shutdown Delay
        gLowVShutDelay=10;
        //Power:Shutdown:Shutdown Temperature
        gShutTemp=85;               
        //Power:Shutdown:Shutdown Temperature Delay
        gShutTempDelay=10;          
        //Power:Shutdown:FET Off Delay
        gFETOffDelay=0;             
        //Power:Shutdown:Shutdown Command Delay
        gShutCmdDelay=0;           
        //Power:Shutdown:Auto Shutdown Time
        gAutoShutTime=0;
        //Power:Shutdown:RAM Fail Shutdown Time
        gRAMFailShutTime=5;          
      
        /*13.4.2 Power:Sleep*/
        //Power:Sleep:Sleep Current
        gSleepCurr=20;
        //Power:Sleep:Voltage Time
        gVoltTime=5; 
        //Power:Sleep:Wake Comparator Current
        gWakeCompaCurr=500;
        //Power:Sleep:Sleep Hysteresis Time
        gSleepHysTime=10;       
        //Power:Sleep:Sleep Charger Voltage Threshold
        gSleepChgVoltThred=30000;
        //Power:Sleep:Sleep Charger PACK-TOS Delta
        gSleepChgPACKTD=100;    
}

//==============================================================================
//函数名称: void Init_Default_ProtCfg(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 
//注意事项:   
//==============================================================================
void Init_Default_ProtCfg(void)
{
        /*13.6.1 Protections:CUV*/
        //Protections:CUV:Threshold
        gCUVProtThred=54;  
        //Protections:CUV:Delay
        gCUVProtDelay=303;
        //Protections:CUV:Recovery Hysteresis
        gCUVProtRecover=11;   
        
        /*13.6.2 Protections:COV*/
        //Protections:COV:Threshold
        gCOVProtThred=84; 
        //Protections:COV:Delay
        gCOVProtDelay=606;
        // Protections:COV:Recovery Hysteresis
        gCOVProtRecover=3;    
        
        /*13.6.3 Protections:COVL*/
        //Protections:COVL:Latch Limit
        gCOVLProtLimit=0;  
        //Protections:COVL:Counter Dec Delay
        gCOVLCountDecDelay=10;  
        //Protections:COVL:Recovery Time
        gCOVLRecoverDelay=15;
      
        /*13.6.4 Protections:OCC*/
        // Protections:OCC:Threshold
        gOCCProtThred=4;    //AFE充电过流4A，2毫欧采样电阻，这里配置为2，放电过流也这样处理
        //Protections:OCC:Delay
        gOCCProtDelay=4;
        //Protections:OCC:Recovery Threshold
        gOCCRecoverThred=-200;  
        //Protections:OCC:PACK-TOS Delta
        gOCCPACKTD=2000;
  
        /*13.6.5 Protections:OCD1*/
        //Protections:OCD1:Threshold
        gOCD1ProtThred=8;         //AFE过流2 58A
        //Protections:OCD1:Delay
        gOCD1ProtDelay=1; 
  
        /*13.6.6 Protections:OCD2*/
        //Protections:OCD2:Thresholda
        gOCD2ProtThred=30; 
        //Protections:OCD2:Delay
        gOCD2ProtDelay=15;    
        
        /*13.6.7 Protections:SCD*/
        //Protections:SCD:Threshold
        gSCDProtThred=5;     //注意
        //Protections:SCD:Delay
        gSCDProtDelay=30; 
        // Protections:SCD:Recovery Time
        gSCDRecoverDelay=6; 
        
        /*13.6.8 Protections:OCD3*/
        //Protections:OCD3:Threshold
        gOCD3ProtThred=-4000;  //-3500  25A  AFE过流1 //5000
        //Protections:OCD3:Delay
        gOCD3ProtDelay=2; 
        /*13.6.9 Protections:OCD*/
        // Protections:OCD:Recovery Threshold
        gOCDRecoverThred= -100;   
        
        /*13.6.10 Protections:OCDL*/
        //Protections:OCDL:Latch Limit
        gOCDLProtLimit=4;//0; 
        //Protections:OCDL:Counter Dec Delay
        gOCDLCountDecDelay=10;
        //Protections:OCDL:Recovery Time
        gOCDLRecoverDelay=30;
        //Protections:OCDL:Recovery Threshold
        gOCDLRecoverThred=100;        

        /*13.6.11 Protections:SCDL*/
        //Protections:SCDL:Latch Limit
        gSCDLProtLimit=4;//0; 
        //Protections:SCDL:Counter Dec Delay
        gSCDLCountDecDelay=10; 
        //Protections:SCDL:Recovery Time
        gSCDLRecoverDelay=30; 
        //Protections:SCDL:Recovery Threshold
        gSCDLRecoverThred=100;
	
        /*13.6.12 Protections:OTC*/
        //Protections:OTC:Threshold
        gOTCProtThred=45; 
        //Protections:OTC:Delay
        gOTCProtDelay=3; 
        //Protections:OTC:Recovery
        gOTCProtRecover=40; 
	
        /*13.6.13 Protections:OTD*/
        //Protections:OTD:Threshold
        gOTDProtThred=65; 
        //Protections:OTD:Delay
        gOTDProtDelay=5;
        //Protections:OTD:Recovery
        gOTDProtRecover=60; 

        /*13.6.14 Protections:OTF*/
        //Protections:OTF:Threshold
        gOTFProtThred=80; 
        //Protections:OTF:Delay
        gOTFProtDelay=2;
        //Protections:OTF:Recovery
        gOTFProtRecover=65; 

        /*13.6.15 Protections:OTINT*/
        //Protections:OTINT:Threshold
        gOTINTProtThred=85; 
        //Protections:OTINT:Delay
        gOTINTProtDelay=2; 
        //Protections:OTINT:Recovery
        gOTINTProtRecover=80;   
		
        /*13.6.16 Protections:UTC*/
        //Protections:UTC:Threshold
        gUTCProtThred=2; 
        //Protections:UTC:Delay
        gUTCProtDelay=3;
        //Protections:UTC:Recovery
        gUTCProtRecover=5;  
		
        /*13.6.17 Protections:UTD*/
        //Protections:UTD:Threshold
        gUTDProtThred=-18; 
        //Protections:UTD:Delay
        gUTDProtDelay=5; 
        //Protections:UTD:Recovery
        gUTDProtRecover=-15;   
	
        /*13.6.18 Protections:UTINT*/
        //Protections:UTINT:Threshold
        gUTINTProtThred=-20;
        //Protections:UTINT:Delay
        gUTINTProtDelay=2;	
        //Protections:UTINT:Recovery
        gUTINTProtRecover=-15;	
        
        /*13.6.19 Protections:Recovery*/
        //Protections:Recovery:Time
        gRecoverTime=2;	
	
        /*13.6.20 Protections:HWD*/
        //Protections:HWD:Delay
        gHWDProtDelay=700;     
	
        /*13.6.21 Protections:Load Detect*/
        //Protections:Load Detect:Active Time
        gLoadActiveTime=0; 
        //Protections:Load Detect:Retry Delay
        gLoadRetryTime=0;
        //Protections:Load Detect:Timeout
        gLoadTimeout=0;  	
	
        /*13.6.22 Protections:PTO*/
        //Protections:PTO:Charge Threshold
        gPTOProtChgThred=250; 
        //Protections:PTO:Delay
        gPTOProtDelay=1800; 
        //Protections:PTO:Reset
        gPTOProtReset=1;
}

//==============================================================================
//函数名称: void Init_Default_PeFailCfg(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 
//注意事项:  
//==============================================================================
void Init_Default_PeFailCfg(void)
{
        //基本保持默认即可 
        /*13.7.1 Permanent Fail:CUDEP*/
        //Permanent Fail:CUDEP:Threshold
        gCUDEPProtThred=1500; 
        //Permanent Fail:CUDEP:Delay
        gCUDEPProtDelay=2; 
        
        /*13.7.2 Permanent Fail:SUV*/
        //Permanent Fail:SUV:Threshold
        gSUVProtThred=2200; 
        //Permanent Fail:SUV:Delay
        gSUVProtDelay=5;  
        
        /*13.7.3 Permanent Fail:SOV*/
        //Permanent Fail:SOV:Threshold   
        gSOVProtThred=4500;
        //Permanent Fail:SOV:Delay
        gSOVProtDelay=5; 
        
        /*13.7.4 Permanent Fail:TOS*/
        //Permanent Fail:TOS:Threshold
        gTOSProtThred=500; 
        //Permanent Fail:TOS:Delay
        gTOSProtDelay=5; 
        
        /*13.7.5 Permanent Fail:SOCC*/
        //Permanent Fail:SOCC:Threshold
        gSOCCProtThred=10000; 
        //Permanent Fail:SOCC:Delay
        gSOCCProtDelay=5; 
        
        /*13.7.6 Permanent Fail:SOCD*/
        //Permanent Fail:SOCD:Threshold
        gSOCDProtThred=-32000;
        //Permanent Fail:SOCD:Delay
        gSOCDProtDelay=5; 
        
        /*13.7.7 Permanent Fail:SOT*/
        //Permanent Fail:SOT:Threshold
        gSOTProtThred=65; 
        //Permanent Fail:SOT:Delay
        gSOTProtDelay=5; 
    
        /*13.7.8 Permanent Fail:SOTF*/
        //Permanent Fail:SOTF:Threshold
        gSOTFProtThred=85; 
        //Permanent Fail:SOTF:Delay
        gSOTFProtDelay=5;
        
        /*13.7.9 Permanent Fail:VIMR*/
        //Permanent Fail:VIMR:Check Voltage
        gVIMRCheckVolt=3500;  
        //Permanent Fail:VIMR:Max Relax Current
        gVIMRMaxRelaxCurr=10;  
        //Permanent Fail:VIMR:Threshold
        gVIMRThred=500;   
        //Permanent Fail:VIMR:Delay
        gVIMRDelay=5; 
        //Permanent Fail:VIMR:Relax Min Duration
        gVIMRminDuration=100;
        
        /*13.7.10 Permanent Fail:VIMA*/
        // Permanent Fail:VIMA:Check Voltage
        gVIMACheckVolt=3700;   
        //Permanent Fail:VIMA:Min Active Current
        gVIMAMinActiveCurr=50;   
        //Permanent Fail:VIMA:Threshold
        gVIMAThred=200; 
        //Permanent Fail:VIMA:Delay
        gVIMADelay=5; 
        
        /*13.7.11 Permanent Fail:CFETF*/
        //Permanent Fail:CFETF:OFF Threshold
        gCFETFOFFThred=20;
        //Permanent Fail:CFETF:OFF Delay
        gCFETFOFFDelay=5;  
        
        /*13.7.12 Permanent Fail:DFETF*/
        //Permanent Fail:DFETF:OFF Threshold
        gDFETFOFFThred=-20;  
        //Permanent Fail:DFETF:OFF Delay
        gDFETFOFFDelay=5;    
    
        /*13.7.13 Permanent Fail:VSSF*/
        //Permanent Fail:VSSF:Fail Threshold
        gVSSFFailThred=100; 
        //Permanent Fail:VSSF:Delay
        gVSSFDelay=5; 
        
        /*13.7.14 Permanent Fail:2LVL*/
        //Permanent Fail:2LVL:Delay
        gLVL2Delay=5;

        /*13.7.15 Permanent Fail:LFOF*/
        //Permanent Fail:LFOF:Delay
        gLFOFDelay=5; 
        
        /*3.7.16 Permanent Fail:HWMX*/
        //Permanent Fail:HWMX:Delay
        gHWMXDelay=5;   
}

//==============================================================================
//函数名称: void Init_Default_SecurityCfg(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 
//注意事项:  
//==============================================================================
void Init_Default_SecurityCfg(void)
{
        /*13.8.1 Security:Settings*/
        //Security:Settings:Security Settings
        gSecuritySettings=0; 

        /*13.8.2 Security:Keys*/
        //Security:Keys:Unseal Key Step 1
        gUnsealKeyStep1=0x0414;     
        //Security:Keys:Unseal Key Step 2
        gUnsealKeyStep2=0x3672;    
        // Security:Keys:Full Access Key Step 1
        gFuAcKeyStep1=0xffff;
        //Security:Keys:Full Access Key Step 2
        gFuAcKeyStep2=0xffff;          //Hex
}


//==============================================================================
//函数名称: void Init_Default_OTPCfg(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 
//注意事项:  
//==============================================================================
void Init_Default_OTPCfg(void)
{
        Init_Default_SettingCfg();
        Init_Default_PowerCfg();
        Init_Default_ProtCfg();
        Init_Default_PeFailCfg();
        Init_Default_SecurityCfg();
}

//***********************************************************************************************
//显示配置参数，转化为地址连续的I2C传输配置参数
//***********************************************************************************************
//==============================================================================
//函数名称: void Init_PackData_Settings(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 
//注意事项:   
//==============================================================================
void Init_PackData_Settings(void)
{
        //Fuse
        SettingShut.MinBlowFVolt = (u16)(gMinBlowFVolt/10);		//10mV  
        SettingShut.FBlowTimeout = gFBlowTimeout;             //s	 

        //Configuration
        SettingShut.PowerCfg = gPowerCfg;                     //Hex   
        SettingShut.Reg12Cfg = gReg12Cfg;                     //Hex	 
        SettingShut.Reg0Cfg = gReg0Cfg;                       //Hex	 
        SettingShut.HWDReg = gHWDReg;                         //Hex	 
        SettingShut.CommType = gCommType;                     ///	 
        SettingShut.I2CAddr = gI2CAddr;                       ///	 
        SettingShut.SPICfg = gSPICfg;                         ///	 
        SettingShut.CommIdleTime = gCommIdleTime;             //s	 
        ConfigPin.CFETOFFConfig = gCFETOFFConfig;    			    //Hex   
        ConfigPin.DFETOFFConfig = gDFETOFFConfig;      	      //Hex	   
        ConfigPin.ALERTConfig = gALERTConfig;                 //Hex   
        ConfigPin.TS1Config = gTS1Config;                     //Hex   
        ConfigPin.TS2Config = gTS2Config;                     //Hex  
        ConfigPin.TS3Config = gTS3Config;                     //Hex  
        ConfigPin.HDQConfig = gHDQConfig;                     //Hex   
        ConfigPin.DCHGConfig = gDCHGConfig;                   //Hex   
        ConfigPin.DDSGConfig = gDDSGConfig;                   //Hex   
        ConfigPin.DAConfig = gDAConfig;                       //Hex    
        ConfigPin.VcellMode = gVcellMode;                     //Hex   
        ConfigPin.CC3Samples = gCC3Samples;                   //Num    

        //Protection
        SecurityProt.ProtCfg = gProtCfg;                      //Hex	 
        SecurityProt.EnProtA = gEnProtA;                      //Hex	  
        SecurityProt.EnProtB = gEnProtB;                      //Hex
        SecurityProt.EnProtC = gEnProtC;                      //Hex
        SecurityProt.CFETProtA = gCFETProtA;                  //Hex   
        SecurityProt.CFETProtB = gCFETProtB;                  //Hex 
        SecurityProt.CFETProtC = gCFETProtC;                  //Hex 
        SecurityProt.DFETProtA = gDFETProtA;              		//Hex   
        SecurityProt.DFETProtB = gDFETProtB;              	  //Hex 
        SecurityProt.DFETProtC = gDFETProtC;              		//Hex
        SettingProt.BodyDiodeThred = gBodyDiodeThred;         //mA   

        //Alarm
        SecurityProt.DefAlarmMask = gDefAlarmMask;            //Hex   
        SecurityProt.SFAlertMaskA = gSFAlertMaskA;        	  //Hex   
        SecurityProt.SFAlertMaskB = gSFAlertMaskB;        		//Hex   
        SettingProt.SFAlertMaskC = gSFAlertMaskC;        		  //Hex    
        SettingPF.PFAlertMaskA = gPFAlertMaskA;               //Hex	 
        SettingPF.PFAlertMaskB = gPFAlertMaskB;               //Hex	  
        SettingPF.PFAlertMaskC = gPFAlertMaskC;               //Hex	  
        SettingPF.PFAlertMaskD = gPFAlertMaskD;               //Hex	  

        //Permanent Failure
        SettingPF.EnPFA = gEnPFA;          				            //Hex	 
        SettingPF.EnPFB = gEnPFB;          				            //Hex	
        SettingPF.EnPFC = gEnPFC;          				            //Hex	  
        SettingPF.EnPFD = gEnPFD;          				            //Hex	

        //FET
        ConfigPin.FETOptions = gFETOptions;                   //Hex    
        ConfigPin.ChgPumpConfig = gChgPumpConfig;             //Hex    
        ConfigPin.preChgStartVolt = gpreChgStartVolt;         //mV   
        ConfigPin.preChgStoptVolt = gpreChgStoptVolt;         //mV   
        ConfigPin.preDischgTimeout = gpreDischgTimeout;       //10ms    
        ConfigPin.preDischgStopDelta = gpreDischgStopDelta;   //10mV   
        ConfigPin.DsgCurrThredlow = (u8)(gDsgCurrThred & 0xff);               //userA	  
        CellCheck.DsgCurrThredhigh = (u8)((gDsgCurrThred >> 8) & 0xff);       //userA			cause issue or not? 
        CellCheck.ChgCurrThred = gChgCurrThred;               //userA	 
        CellCheck.OpenWireCheckTime = gOpenWireCheckTime;     //s    

        CellCheck.Cell1Interconnect = gCell1Interconnect;	    //mΩ   
        CellCheck.Cell2Interconnect = gCell2Interconnect;	    //mΩ
        CellCheck.Cell3Interconnect = gCell3Interconnect;	    //mΩ
        CellCheck.Cell4Interconnect = gCell4Interconnect;	    //mΩ 
        CellCheck.Cell5Interconnect = gCell5Interconnect;	    //mΩ
        CellCheck.Cell6Interconnect = gCell6Interconnect;	    //mΩ 
        CellCheck.Cell7Interconnect = gCell7Interconnect;	    //mΩ
        CellCheck.Cell8Interconnect = gCell8Interconnect;	    //mΩ
        CellCheck.Cell9Interconnect = gCell9Interconnect;	    //mΩ
        CellCheck.Cell10Interconnect = gCell10Interconnect;	  //mΩ
        CellCheck.Cell11Interconnect = gCell11Interconnect;	  //mΩ
        CellCheck.Cell12Interconnect = gCell12Interconnect;	  //mΩ
        CellCheck.Cell13Interconnect = gCell13Interconnect;	  //mΩ
        CellCheck.Cell14Interconnect = gCell14Interconnect;	  //mΩ
        CellBalance.Cell15Interconnect = gCell15Interconnect;	  //mΩ
        CellBalance.Cell16Interconnect = gCell16Interconnect;	  //mΩ
        CellBalance.MfgStatusInit = gMfgStatusInit;	 				  //Hex   

        //Cell Balancing Config
        CellBalance.BalanceConfig = gBalanceConfig;           //Hex   
        CellBalance.MinCellTemp = gMinCellTemp;               //℃   
        CellBalance.MaxCellTemp = gMaxCellTemp;               //℃    
        CellBalance.MaxInternalTemp = gMaxInternalTemp;       //℃   
        CellBalance.CellBalanceInteval = gCellBalanceInteval; //s	   
        CellBalance.CellBalanMaxCells = gCellBalanMaxCells;   //Num   
        CellBalance.BalanMincellVChg = gBalanMincellVChg;     //mV    
        CellBalance.BalanMinDeltaChg = gBalanMinDeltaChg;			//mV   
        CellBalance.BalanStopDelta = gBalanStopDelta;			 		//mV   
        CellBalance.BalanMinVRelax = gBalanMinVRelax;			 		//mV   
        CellBalance.BalanMinDeltaRelax = gBalanMinDeltaRelax; //mV   
        CellBalance.BalanStopDeltaRelax = gBalanStopDeltaRelax; //mV   
}

//==============================================================================
//函数名称: void Init_PackData_Power(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 
//注意事项:   
//==============================================================================
void Init_PackData_Power(void)
{
        SettingShut.ShutCellVolt = gShutCellVolt;             //mV   
        SettingShut.ShutStackVolt = (u16)(gShutStackVolt/10); //10mV   
        SettingShut.LowVShutDelay = gLowVShutDelay;           //s   
        SettingShut.ShutTemp = gShutTemp;                     //℃   
        SettingShut.ShutTempDelay = gShutTempDelay;           //s   
        PowerCfg.FETOffDelay = (u8)(gFETOffDelay*4);          //0.25s	  
        PowerCfg.ShutCmdDelay = (u8)(gShutCmdDelay*4);        //0.25s   

        SecurityProt.AutoShutTime = gAutoShutTime;            //min	  
        SecurityProt.RAMFailShutTime = gRAMFailShutTime;      //s	  
        SettingShut.SleepCurr = gSleepCurr;                   //mA   
        SettingShut.VoltTime = gVoltTime;                     //s   
        SettingShut.WakeCompaCurr = gWakeCompaCurr;           //mA   
        SettingShut.SleepHysTime = gSleepHysTime;             //s   
        SettingShut.SleepChgVoltThred = (u16)(gSleepChgVoltThred/10);               //10mV   
        SettingShut.SleepChgPACKTDlow = (u8)((gSleepChgPACKTD/10) & 0xff);          //10mV  
        SecurityProt.SleepChgPACKTDhigh = (u8)(((gSleepChgPACKTD/10) >> 8) & 0xff); //10mV  
}

//==============================================================================
//函数名称: void Init_PackData_Protections(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 
//注意事项:   
//==============================================================================
void Init_PackData_Protections(void)
{
		SettingProt.CUVProtThred = gCUVProtThred;                  //50.6mV	 
        SettingProt.CUVProtDelay = gCUVProtDelay;                  //3.3ms	 
        SettingProt.CUVProtRecover = gCUVProtRecover;      	       //50.6mV	   5
        SettingProt.COVProtThred = gCOVProtThred;      	     	     //50.6mV	 
        SettingProt.COVProtDelay = gCOVProtDelay;        	         //3.3ms   
        SettingProt.COVProtRecover = gCOVProtRecover;              //50.6mV	 3
        SettingProt.COVLProtLimit = gCOVLProtLimit;                // 
        SettingProt.COVLCountDecDelay = gCOVLCountDecDelay;        //s	 
        SettingProt.COVLRecoverDelay = gCOVLRecoverDelay;          //s	  
        SettingProt.OCCProtThred = (gOCCProtThred/2);              //mV	 
        SettingProt.OCCProtDelay = gOCCProtDelay;       		       //3.3ms	
        SettingProt.OCCRecoverThred = gOCCRecoverThred;  			     //mA	
        SettingProtTemp.OCCPACKTDlow =(u8)((gOCCPACKTD/10) & 0xff);//10mV  
        SettingPF.OCCPACKTDhigh = (u8)(((gOCCPACKTD/10) >> 8) & 0xff);
        SettingProt.OCD1ProtThred = (gOCD1ProtThred/2);            //mV	  
        SettingProt.OCD1ProtDelay = gOCD1ProtDelay;                //3.3ms   
        SettingProt.OCD2ProtThred =(gOCD2ProtThred/2);             //mV   
        SettingProt.OCD2ProtDelay = gOCD2ProtDelay;                //3.3ms   
        SettingProt.SCDProtThred = gSCDProtThred;                  //    
        SettingProt.SCDProtDelay = (gSCDProtDelay+1);         		 //15us  20 15 
        SettingProtTemp.SCDRecoverDelay = gSCDRecoverDelay;        //s   
        SettingProt.OCD3ProtThred = gOCD3ProtThred;                //userA   
        SettingProt.OCD3ProtDelay = gOCD3ProtDelay;                //s   
        SettingProt.OCDRecoverThred = gOCDRecoverThred;            //mA   
        SettingProt.OCDLProtLimit = gOCDLProtLimit;                //    
        SettingProt.OCDLCountDecDelay = gOCDLCountDecDelay;      	 //s   
        SettingProtTemp.OCDLRecoverDelay = gOCDLRecoverDelay;      //s   
        SettingProtTemp.OCDLRecoverThred = gOCDLRecoverThred;      //mA	  
        SettingProtTemp.SCDLProtLimit = gSCDLProtLimit;         	 // 
        SettingProtTemp.SCDLCountDecDelay = gSCDLCountDecDelay;    //s	 
        SettingProtTemp.SCDLRecoverDelay = gSCDLRecoverDelay;      //s	 
        SettingProtTemp.SCDLRecoverThred = gSCDLRecoverThred;      //mA   
        SettingProtTemp.OTCProtThred = gOTCProtThred;        	     //℃	 
        SettingProtTemp.OTCProtDelay = gOTCProtDelay;         	   //s	 
        SettingProtTemp.OTCProtRecover = gOTCProtRecover;          //℃	 
        SettingProtTemp.OTDProtThred = gOTDProtThred;              //℃	 
        SettingProtTemp.OTDProtDelay  = gOTDProtDelay;             //s	  
        SettingProtTemp.OTDProtRecover = gOTDProtRecover;      		 //℃	 
		SettingProtTemp.OTFProtThred = gOTFProtThred;          	 	 //℃	 
		SettingProtTemp.OTFProtDelay = gOTFProtDelay;         		 //s	  
		SettingProtTemp.OTFProtRecover = gOTFProtRecover;          //℃   
		SettingProtTemp.OTINTProtThred = gOTINTProtThred;      		 //℃   
		SettingProtTemp.OTINTProtDelay = gOTINTProtDelay;          //s   
		SettingProtTemp.OTINTProtRecover = gOTINTProtRecover;      //℃    
		SettingProtTemp.UTCProtThred = gUTCProtThred;      				 //℃   
		SettingProtTemp.UTCProtDelay = gUTCProtDelay;  		 				 //s   
		SettingProtTemp.UTCProtRecover =gUTCProtRecover;     	 	 	 //℃   
		SettingProtTemp.UTDProtThred = gUTDProtThred;         	   //℃   
		SettingProtTemp.UTDProtDelay = gUTDProtDelay;        			 //s   
		SettingProtTemp.UTDProtRecover = gUTDProtRecover;          //℃    
		SettingProtTemp.UTINTProtThred = gUTINTProtThred;					 //℃   
		SettingProtTemp.UTINTProtDelay = gUTINTProtDelay;					 //s   
		SettingProtTemp.UTINTProtRecover = gUTINTProtRecover;			 //℃   
		SettingProtTemp.RecoverTime = gRecoverTime;								 //s   	
		SettingPF.HWDProtDelay = gHWDProtDelay;    								 //s	  
		SettingPF.LoadActiveTime = gLoadActiveTime;     		 	 	   //s   
		SettingPF.LoadRetryTime = gLoadRetryTime;     				     //s	 
		SettingPF.LoadTimeout = gLoadTimeout;		   							   //hrs	 
		SettingPF.PTOProtChgThred = gPTOProtChgThred;   			     //mA   
		SettingPF.PTOProtDelay = gPTOProtDelay;     							 //s	 
		SettingPF.PTOProtReset = gPTOProtReset;        					   //userAh
}
//==============================================================================
//函数名称: void Init_PackData_PeFail(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 
//注意事项:   
//==============================================================================
void Init_PackData_PeFail(void)
{
		SettingPF.CUDEPProtThred = gCUDEPProtThred;          //mV   
		SettingPF.CUDEPProtDelay = gCUDEPProtDelay;          //s    
		SettingPF.SUVProtThred = gSUVProtThred;         	   //mV   
		SettingPF.SUVProtDelay = gSUVProtDelay;     			   //s	  
		SettingPF.SOVProtThred = gSOVProtThred;         	   //mV   
		SettingPF.SOVProtDelay = gSOVProtDelay;    		       //s   
		SettingPF2.TOSProtThred = gTOSProtThred;             //mV   
		SettingPF2.TOSProtDelay = gTOSProtDelay;             //s     
		SettingPF2.SOCCProtThred = gSOCCProtThred;           //userA   
		SettingPF2.SOCCProtDelay = gSOCCProtDelay;           //s     
		SettingPF2.SOCDProtThred = gSOCDProtThred;     		   //userA   
		SettingPF2.SOCDProtDelay = gSOCDProtDelay;      	   //s    
		SettingPF2.SOTProtThred = gSOTProtThred;      		   //℃	 
		SettingPF2.SOTProtDelay = gSOTProtDelay; 						 //s	 
		SettingPF2.SOTFProtThred = gSOTFProtThred;      		 //℃	  
		SettingPF2.SOTFProtDelay = gSOTFProtDelay;     	     //s	 
		SettingPF2.VIMRCheckVolt = gVIMRCheckVolt;           //mV	 
		SettingPF2.VIMRMaxRelaxCurr = gVIMRMaxRelaxCurr;     //mA	  
		SettingPF2.VIMRThred = gVIMRThred;            			 //mV	  
		SettingPF2.VIMRDelay = gVIMRDelay;           		 	   //s   
		SettingPF2.VIMRminDuration = gVIMRminDuration;       //s   
		SettingPF2.VIMACheckVolt = gVIMACheckVolt;           //mV   
		SettingPF2.VIMAMinActiveCurr = gVIMAMinActiveCurr;   //mA    
		SettingPF2.VIMAThred = gVIMAThred;           		  	 //mV   
		SettingPF2.VIMADelay = gVIMADelay;        		       //s	  
		SettingPF2.CFETFOFFThred = gCFETFOFFThred;           //mA   
		SettingPF2.CFETFOFFDelay = gCFETFOFFDelay;           //s    
		ConfigPin.DFETFOFFThred = gDFETFOFFThred;            //mA   
		ConfigPin.DFETFOFFDelay = gDFETFOFFDelay;            //s     
		ConfigPin.VSSFFailThred = gVSSFFailThred;            // 
		ConfigPin.VSSFDelay = gVSSFDelay;             		   //s     
		ConfigPin.LVL2Delay = gLVL2Delay;        						 //s   
		ConfigPin.LFOFDelay =  gLFOFDelay;        					 //s    
		ConfigPin.HWMXDelay = gHWMXDelay;     	        		 //s   
}

//==============================================================================
//函数名称: void Init_PackData_Security(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 
//注意事项:   
//==============================================================================
void Init_PackData_Security(void)
{
        SecurityProt.SecuritySettings = gSecuritySettings;    //Hex
        SecurityProt.UnsealKeyStep1 = gUnsealKeyStep1;        //Hex
        SecurityProt.UnsealKeyStep2 = gUnsealKeyStep2;        //Hex
        SecurityProt.FuAcKeyStep1 = gFuAcKeyStep1;            //Hex
        SecurityProt.FuAcKeyStep2 = gFuAcKeyStep2;            //Hex
}
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述:对前端寄存器未定义的变量进行初始化
//注意事项:
//==============================================================================
void Init_Unknown_Parameter(void)
{
    SettingShut.Rsvd1 = 0x04;
    SettingShut.Rsvd2 = 0x01;
    SettingShut.Rsvd3[0] = (0x0262&0xff); 
    SettingShut.Rsvd3[1] = (0x0262>>8)&0xff; 
    SecurityProt.Rsvd1 = 0x00;
    SecurityProt.Rsvd2 = 0x00;
    SecurityProt.Rsvd3 = 0x00;
    SettingProt.Rsvd1 = 0x00;
    SettingPF.Rsvd1[0] =(0x0190&0xff);
    SettingPF.Rsvd1[1] =(0x0190>>8)&0xff;
    ConfigPin.Rsvd1 = 0x00;
    memset( CellBalance.Rsvd2, 0, sizeof( CellBalance.Rsvd2));
}

//==============================================================================
//函数名称: void Init_PackData_OTPCfg(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 
//注意事项:  
//==============================================================================
void Init_PackData_OTPCfg(void)
{
        Init_PackData_Settings();
        Init_PackData_Power();
        Init_PackData_Protections();
        Init_PackData_PeFail();
        Init_PackData_Security();
        Init_Unknown_Parameter();
}

//==============================================================================
//函数名称: void Init_OTPData_Cfg(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 
//注意事项:  
//==============================================================================
void Init_OTPData_Cfg(void)
{

	//显示页面参数初始化配置 
	Init_Default_OTPCfg();
	//显示参数打包成传输参数 
	Init_PackData_OTPCfg();
}

//=============================================================================
//函数名称: static void SwitchCommomType(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 将BQ默认I2C 400K 不带CRC通讯类型转换为目标I2C 100K CRC类型
//注意事项:
//=============================================================================
static void SwitchCommomType(void)
{
    u16 ConfigData = 0;
    //已有OTP烧录的IC，返回值处理？？
    EnterConfigUpdateNoCRC();   // 参数配置前进入 UPDATE_CONFIG
    
    ConfigData = 0x0011;  
    
    BQ769X2_WriteRegisterNoCRC(0, BQ769X2_DEV_ADDR, COMM_TYPE, ConfigData, 2);
    //转换通讯模式
    SwapCommMode();
    ExitConfigUpdateNoCRC();
}

//=============================================================================
//函数名称: static u8 OTPStateCheck(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 检查是否需要做OTP  
//注意事项:
//=============================================================================
static u8 OTPStateCheck(void)
{
	
    /*前端校验和读取*/
    Afe_ParaCheaksum_Get();  
	if(OTP_CHECK_NUM == OTPCompleted)
	{
		  return 1;
	}
	else
	{
      return 0;
	}	
}

////=============================================================================
////函数名称: static u8 OTP_Program_Write(void)
////输入参数: void
////输出参数: void
////返回值  : void
////功能描述: OTP写入流程  
////注意事项:
////=============================================================================
//static u8 OTP_Program_Write(void)
//{
//	u8 ConfigData[32] = {0x00}; 
//	u8 results = 1;

//	for(u8 n=0;n<(sizeof(OTPCfgList)/sizeof(tOTPRegistList));n++)
//	{
//		//每次传输32Byte数据 
//		memcpy(ConfigData, OTPCfgList[n].pOTPCfg, 32);
//		//参数配置前进入 UPDATE_CONFIG
//		results &= AfeCommand_onlySubcommandsTable(SET_CFGUPDATE);	
//        Delay(1000);		  //ms
//		results = BQ769X2_WriteRegister_32BYTE(0, BQ769X2_DEV_ADDR, OTPCfgList[n].RegAddr, ConfigData, 30);
//		if(results != 1)
//        {
//            Delay(1000);		  //ms
//            BQ769X2_WriteRegister_32BYTE(0, BQ769X2_DEV_ADDR, OTPCfgList[n].RegAddr, ConfigData, 30);
//        }
//		//退出设置模式
//		results &= AfeCommand_onlySubcommandsTable(EXIT_CFGUPDATE);
//		Delay(1000);
//	}
//	return 1;
//}

////=============================================================================
////函数名称: static void Execute_OTP(void)
////输入参数: void
////输出参数: void
////返回值  : void
////功能描述: 烧写到OTP
////注意事项:
////=============================================================================
//static u8 Execute_OTP(void)
//{
//	u8 Temp_Data[5]={0};
//	u8 ret=0;
//	u8 results = 1;
//	
//	//参数配置前进入 UPDATE_CONFIG
//	results &= AfeCommand_onlySubcommandsTable(SET_CFGUPDATE);	
//	Delay(30000);		  //13ms

//	if(AfeCommand_onlySubcommandsTable(OTP_WRITE))							   //发送烧录指令
//	{
//			Delay(1000);		  
//			ret = AfeReadDirectCommand(BQ769X2_DEV_ADDR,0x3E , Temp_Data,5);
//			Delay(1000);		 
//	}
//				
//	//读取成功
//	if(ret)
//	{
//		//满足做OTP条件 
//		if(Temp_Data[2]&0x80)            
//		{		
//				//退出设置模式
//				results &= AfeCommand_onlySubcommandsTable(EXIT_CFGUPDATE);
//				Delay(10000);
//				OTPCompleted = true;
//				/*Flash OTP标志写入*/	
//				return 0 ;
//		}
//		//不满足OTP条件，在下面返回1
//	}
//	//读取失败
//	else
//	{
//					//退出设置模式
//		results &= AfeCommand_onlySubcommandsTable(EXIT_CFGUPDATE);
//		Delay(10000);
//		return 1;				              //读取故障，不做OTP 
//	}
//		
//	//不满足OTP条件
//	//退出设置模式
//	results &= AfeCommand_onlySubcommandsTable(EXIT_CFGUPDATE);
//	Delay(10000);
//			
//	return 1;
//}


//=============================================================================
//函数名称: void Afe_OTP_Programming(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: MCU进行Afe OTP烧录 
//注意事项:
//=============================================================================
void Afe_OTP_Programming(void)
{
	//转换通讯类型为I2C 100K 带CRC模式 
    SwitchCommomType();
    Delay(1000);          //OTA的转化
    BqDev_SLEEP_DISABLE(); 
    Delay(10000);    
	//检查是否满足OTP条件 
	if(OTPStateCheck())
	{
		return;
	}
	//初始化OTP参数 
    OTP_SettingData_Compare_Revise();
//    Delay(10000);
//	//进入写入流程 
//    OTP_Program_Write();
//    Delay(5000);
//	//执行烧录指令
//    Execute_OTP();
    Delay(1000);          //OTA的转化
    Afe_ParaCheaksum_Get();
}

////==============================================================================
////函数名称: void OTP_SettingData_Compare(void)
////输入参数: void
////输出参数: void
////返回值  : void
////功能描述: OTP设置参数对比校正
////注意事项:  
////==============================================================================
//u8 OTP_SettingData_Compare_Revise()
//{
//        u8 RDresults = 1;

//    
//    
//        /*烧录的配置参数修改*/				  
//        Init_OTPData_Cfg();			
//        
//        return (RDresults);       
//}

//==============================================================================
//函数名称: void OTP_SettingData_Compare(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: OTP设置参数对比校正
//注意事项: 
//==============================================================================
u8 OTP_SettingData_Compare_Revise(void)
{
    u8 RDresults = 1;
    u8 WRresults = 1;
    static u8 cmp;
    u8 ConfigData[32] = {0x00};
    Init_OTPData_Cfg();
    Delay(500000);  /* 上电后延时等待AFE工作稳定 */

    for(u8 n = 0; n < 9; n++)
    {
        /*1.读取AFE Setting 区域的配置参数*/
        for(u8 j = 0; j < 3; j++)
        {
            RDresults = ReadAfeDataMemory(BQ769X2_DEV_ADDR, OTPCfgList[n].RegAddr, (u16 *)ConfigData, 32);
            Delay(1000);

            if(RDresults == 1)
            {
                j = 3;
            }

            if(RDresults == 0  && j >= 3)
            {
                ErrAfePara = 1;
                RDresults = 1;
            }
        }

        /*2.对比读出的配置参数与设置参数是否相同*/
        cmp = memcmp(ConfigData, OTPCfgList[n].pOTPCfg, 32);

        /*3.不同则写*/
        if(cmp != 0)
        {
            AfeCommand_onlySubcommandsTable(SET_CFGUPDATE);

            for(u8 i = 0; i < 3; i++)
            {
                WRresults = BQ769X2_WriteRegister_32BYTE(0, BQ769X2_DEV_ADDR, OTPCfgList[n].RegAddr, (u8 *)OTPCfgList[n].pOTPCfg, 32);
                Delay(1000); // Delay(10000);

                if(WRresults == 1)
                {
                    i = 3;
                }

                if(WRresults == 0 && i >= 3)
                {
                    ErrAfePara = 1;
                    WRresults = 1;
                }
            }

            AfeCommand_onlySubcommandsTable(EXIT_CFGUPDATE);

        }

        memset(ConfigData, 0, 32);
    }

    return (RDresults | WRresults);
}

