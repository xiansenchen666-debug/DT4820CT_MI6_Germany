//======================================Copyright(c)===========================================
//                                      欣旺达电子股份有限公司
//                                      欣动一部
//                                      软件部 
//--------------------------------------文件信息-----------------------------------------------
//文件名:  BQ769X2_Data.h
//创建人:  孔凡国
//时  间:  
//功  能:  BQ769xx驱动模块
//说  明:  
//=============================================================================================

//=============================================================================================
#ifndef _BQ769X2_DATA_H
#define _BQ769X2_DATA_H
#include "CommonHead.h"

//=============================================================================================
#define  CONTROL_STATUES    	 0x00  		//  2个字节     可读可写
#define  SAFETY_ALERT_A      	 0x02  		//  1个字节     只读
#define  SAFETY_STATUES_A        0x03  		//  1个字节     只读
#define  SAFETY_ALERT_B      	 0x04  		//  1个字节     只读
#define  SAFETY_STATUES_B        0x05  		//  1个字节     只读
#define  SAFETY_ALERT_C      	 0x06  		//  1个字节     只读
#define  SAFETY_STATUES_C        0x07  		//  1个字节     只读
#define  PF_ALERT_A      	 	 0x0A  		//  1个字节     只读
#define  PF_STATUES_A      	 	 0x0B  		//  1个字节     只读
#define  PF_ALERT_B      	 	 0x0C  		//  1个字节     只读
#define  PF_STATUES_B      	 	 0x0D  		//  1个字节     只读
#define  PF_ALERT_C      	 	 0x0E  		//  1个字节     只读
#define  PF_STATUES_C      	 	 0x0F  		//  1个字节     只读
#define  PF_ALERT_D      	 	 0x10  		//  1个字节     只读
#define  PF_STATUES_D      	 	 0x11  		//  1个字节     只读
#define  BATTERY_STATUES         0x12  		//  2个字节     只读
#define  CELL_VOLT_1      	 	 0x14  		//  2个字节     只读
#define  CELL_VOLT_2      	 	 0x16  		//  2个字节     只读
#define  CELL_VOLT_3      	 	 0x18  		//  2个字节     只读
#define  CELL_VOLT_4      	 	 0x1A  		//  2个字节     只读
#define  CELL_VOLT_5      	 	 0x1C  		//  2个字节     只读
#define  CELL_VOLT_6      	 	 0x1E  		//  2个字节     只读
#define  CELL_VOLT_7      	 	 0x20  		//  2个字节     只读
#define  CELL_VOLT_8      	 	 0x22  		//  2个字节     只读
#define  CELL_VOLT_9      	 	 0x24  		//  2个字节     只读
#define  CELL_VOLT_10      	 	 0x26  		//  2个字节     只读
#define  CELL_VOLT_11      	 	 0x28  		//  2个字节     只读
#define  CELL_VOLT_12      	 	 0x2A  		//  2个字节     只读
#define  CELL_VOLT_13      	 	 0x2C  		//  2个字节     只读
#define  CELL_VOLT_14      	 	 0x2E  		//  2个字节     只读
#define  CELL_VOLT_15      	 	 0x30  		//  2个字节     只读
#define  CELL_VOLT_16      	 	 0x32  		//  2个字节     只读
#define  STACK_VOLT      	 	 0x34  		//  2个字节     只读
#define  PACK_VOLT      	 	 0x36  		//  2个字节     只读
#define  LD_VOLT        	 	 0x38  		//  2个字节     只读
#define  CC2_CURRENT      	 	 0x3A  		//  2个字节     只读
#define  ALARM_STATUES      	 0x62  		//  2个字节     只读
#define  ALARM_RAW_STATUES       0x64  		//  2个字节     只读
#define  ALARM_ENABLE      	     0x66  		//  2个字节     只读
#define  INT_TEMP      	         0x68  		//  2个字节     只读
#define  CFETOFF_TEMP      	     0x6A  		//  2个字节     只读
#define  DFETOFF_TEMP      	     0x6C  		//  2个字节     只读
#define  ALERT_TEMP      	     0x6E  		//  2个字节     只读
#define  TS1_TEMP      	     	 0x70  		//  2个字节     只读
#define  TS2_TEMP      	     	 0x72  		//  2个字节     只读
#define  TS3_TEMP      	     	 0x74  		//  2个字节     只读
#define  HDQ_TEMP      	     	 0x76  		//  2个字节     只读
#define  DCHG_TEMP      	     0x78  		//  2个字节     只读
#define  DDSG_TEMP      	     0x7A  		//  2个字节     只读
#define  FET_STATUES      	     0x7F  		//  1个字节   

//***********************************************************************
//Data Memory Table 地址
//***********************************************************************
//***********************************************************************
#define  PACK_GAIN              0x91A0
#define  TOS_GAIN               0x91A2
#define  LD_GAIN                0x91A4
#define  ADC_GAIN               0x91A6
#define  CC_GAIN                0x91A8
#define  CAP_GAIN               0x91AC
#define  VCELL_OFFSET           0x91B0
#define  VDIV_OFFSET            0x91B2
//电芯欠压保护硬件参数
//***********************************************************************
#define  CUV_VOL_PRT                0x9275
#define  CUV_PRT_DLY                0x9276
#define  CUV_VOL_RTS                0x927B
//***********************************************************************
//电芯过压保护硬件参数
//***********************************************************************
#define  COV_VOL_PRT                0x9278
#define  COV_PRT_DLY                0x9279
#define  COV_VOL_RTS                0x927C
//***********************************************************************
//充电过流参数保护硬件参数
//***********************************************************************
#define  OCC_CUR_PRT                0x9280
#define  OCC_PRT_DLY                0x9281
#define  OCC_CUR_RTS                0x9288
#define  OCC_CUR_DELTA              0x92B0
//***********************************************************************
//放电电过流参数保护硬件参数
//***********************************************************************
#define  OCD1_CUR_PRT               0x9282
#define  OCD1_PRT_DLY               0x9283

#define  OCD2_CUR_PRT               0x9284
#define  OCD2_PRT_DLY               0x9285

#define  OCD3_CUR_PRT               0x928A
#define  OCD3_PRT_DLY               0x928C

#define  OCD_CUR_RTS                0x928D
//***********************************************************************
//放电短路保护硬件参数
//***********************************************************************
#define  SCD_CUR_PRT                0x9286
#define  SCD_PRT_DLY                0x9287
#define  SCD_RTS_DEL                0x9294
//***********************************************************************
//充电过温保护硬件参数
//***********************************************************************
#define  OTC_TEM_PRT                0x929A
#define  OTC_PRT_DLY                0x929B
#define  OTC_TEM_RTS                0x929C
//***********************************************************************
//充电欠温保护硬件参数
//***********************************************************************
#define  UTC_TEM_PRT                0x92A6
#define  UTC_PRT_DLY                0x92A7
#define  UTC_TEM_RTS                0x92A8
//***********************************************************************
//放电过温保护硬件参数
//***********************************************************************
#define  OTD_TEM_PRT                0x929D
#define  OTD_PRT_DLY                0x929E
#define  OTD_TEM_RTS                0x929F
//***********************************************************************
//放电欠温保护硬件参数
//***********************************************************************
#define  UTD_TEM_PRT                0x92A9
#define  UTD_PRT_DLY                0x92AA
#define  UTD_TEM_RTS                0x92AB

//***********************************************************************
//芯片高温保护硬件参数
//***********************************************************************
#define  OTINT_TEM_PRT              0x92A3
#define  OTINT_PRT_DLY              0x92A4
#define  OTINT_TEM_RTS              0x92A5
//***********************************************************************
//芯片低温保护硬件参数
//***********************************************************************
#define  UTINT_TEM_PRT              0x92AC
#define  UTINT_PRT_DLY              0x92AD
#define  UTINT_TEM_RTS              0x92AE

//***********************************************************************
//MOS高温保护硬件参数
//***********************************************************************
#define  OTF_TEM_PRT                0x92A0
#define  OTF_PRT_DLY                0x92A1
#define  OTF_TEM_RTS                0x92A2
//***********************************************************************
//保护硬件恢复时间参数
//***********************************************************************
#define  PRT_RTS_DEL                0x92AF
#define  HWD_RTS_DEL                0x92B2


//***********************************************************************
//硬件保护设置
//***********************************************************************
//**********************************************************************
//Enabled Protections B Register
//**********************************************************************
#define  SET_PRT_EN_A              0x9261

#define  PTR_ENA_SCD              0x80
#define  PTR_ENA_OCD1             0x40
#define  PTR_ENA_OCD2             0x20
#define  PTR_ENA_OCC              0x10

#define  PTR_ENA_COV              0x08
#define  PTR_ENA_CUV              0x04
//#define  PTR_ENA_RSVD           0x02
//#define  PTR_ENA_RSVD           0x01
//**********************************************************************
//Enabled Protections B Register
//**********************************************************************
#define  SET_PRT_EN_B               0x9262

#define  PTR_ENB_OTF                0x80
#define  PTR_ENB_OTINT              0x40
#define  PTR_ENB_OTD                0x20
#define  PTR_ENB_OTC                0x10

//#define  PTR_ENB_RSVD             0x08
#define  PTR_ENB_UTINT              0x04
#define  PTR_ENB_UTD                0x02
#define  PTR_ENB_UTC                0x01
//**********************************************************************
//Enabled Protections C Register
//**********************************************************************
#define  SET_PRT_EN_C               0x9263

#define  PTR_ENC_OCD3               0x80
#define  PTR_ENC_SCDL               0x40
#define  PTR_ENC_OCDL               0x20
#define  PTR_ENC_COVL               0x10
//#define  PTR_ENC_RSVD             0x08
#define  PTR_ENC_PTO                0x04
#define  PTR_ENC_HWDF               0x02
//#define  PTR_ENC_RSVD             0x01
//=============================================================================================
//定义前端指针函数
//=============================================================================================
typedef struct
{
   u8  (*AfeFun)(void);
}sAfeFun; 
//==============================================================================================
//定义数据压缩存放开始
//=============================================================================================
#pragma pack(1)
//=============================================================================================
//定义前端每个寄存器
//=============================================================================================
typedef struct
{
    uint16_t  LD_ON      :1;
    uint16_t  LD_Timeout :1;
    uint16_t  DeepSleep  :1;
    uint16_t  RSVD       :13;    
}bControlStatus;

typedef struct
{
    uint8_t  RSVD       :2;
    uint8_t  CUV        :1;
    uint8_t  COV        :1;
    uint8_t  OCC        :1;
    uint8_t  OCD1       :1;
    uint8_t  OCD2       :1;
    uint8_t  SCD        :1;
}bSafetyAlertA;

typedef struct
{
    uint8_t  RSVD       :2;
    uint8_t  CUV        :1;
    uint8_t  COV        :1;
    uint8_t  OCC        :1;
    uint8_t  OCD1       :1;
    uint8_t  OCD2       :1;
    uint8_t  SCD        :1;
}bSafetyStatusA;

typedef struct
{
    uint8_t  UTC        :1;
    uint8_t  UTD        :1;
    uint8_t  UTINT      :1;
    uint8_t  RSVD       :1;

    uint8_t  OTC        :1;
    uint8_t  OTD        :1;
    uint8_t  OTINT      :1;
    uint8_t  OTF        :1;
}bSafetyAlertB;

typedef struct
{
    uint8_t  UTC        :1;
    uint8_t  UTD        :1;
    uint8_t  UTINT      :1;
    uint8_t  RSVD       :1;

    uint8_t  OTC        :1;
    uint8_t  OTD        :1;
    uint8_t  OTINT      :1;
    uint8_t  OTF        :1;
}bSafetyStatusB;

typedef struct
{
    uint8_t  RSVD       :3;
    uint8_t  PTOS       :1;
    
    uint8_t  COVL       :1;
    uint8_t  OCDL       :1;
    uint8_t  SCDL       :1;
    uint8_t  OCD3       :1;
}bSafetyAlertC;

typedef struct
{
    uint8_t  RSVD        :1;
    uint8_t  HWDF        :1;
    uint8_t  PTONT       :1;
    uint8_t  RSVD1       :1;

    uint8_t  COVL        :1;
    uint8_t  OCDL        :1;
    uint8_t  SCDL        :1;
    uint8_t  OCD3        :1;
}bSafetyStatusC;

typedef struct
{
    uint8_t  SUV       :1;
    uint8_t  SOV       :1;
    uint8_t  SOCC      :1;
    uint8_t  SOCD      :1;

    uint8_t  SOT       :1;
    uint8_t  RSVD      :1;
    uint8_t  SOTF      :1;
    uint8_t  CUDEP     :1;
}bPFAlertA;

typedef struct
{
    uint8_t  SUV       :1;
    uint8_t  SOV       :1;
    uint8_t  SOCC      :1;
    uint8_t  SOCD      :1;

    uint8_t  SOT       :1;
    uint8_t  RSVD      :1;
    uint8_t  SOTF      :1;
    uint8_t  CUDEP     :1;
}bPFStatusA;


typedef struct
{
    uint8_t  CFETF       :1;
    uint8_t  DFETF       :1;
    uint8_t  LVL2        :1;
    uint8_t  VIMR        :1;

    uint8_t  VIMA        :1;
    uint8_t  RSVD1       :1;  
    uint8_t  RSVD2       :1;  
    uint8_t  SCDL        :1;
}bPFAlertB;

typedef struct
{
    uint8_t  CFETF       :1;
    uint8_t  DFETF       :1;
    uint8_t  LVL2        :1;
    uint8_t  VIMR        :1;

    uint8_t  VIMA        :1;
    uint8_t  RSVD1       :1;
    uint8_t  RSVD2       :1;
    uint8_t  SCDL        :1;
}bPFStatusB;

typedef struct
{
    uint8_t  RSVD       :3;
    uint8_t  LFOF       :1;
    
    uint8_t  VREF       :1;
    uint8_t  VSSF       :1;
    uint8_t  HWMXA      :1;
    uint8_t  RSVD1      :1;    
}bPFAlertC;

typedef struct
{
    uint8_t  OTPF        :1;
    uint8_t  DRMF        :1;
    uint8_t  IRMF        :1;
    uint8_t  LFOF        :1;

    uint8_t  VREF        :1;
    uint8_t  VSSF        :1;
    uint8_t  HWMX        :1;
    uint8_t  CMDF        :1;
}bPFStatusC;


typedef struct
{
    uint8_t  TOSF        :1;
    uint8_t  RSVD        :7;
    
}bPFAlertD;

typedef struct
{
    uint8_t  TOSF       :1;
    uint8_t  RSVD       :7;
  
}bPFStatusD;

typedef struct
{
    uint16_t  CFGUPDATE   :1;
    uint16_t  PCHG_MODE   :1;
    uint16_t  SLEEP_EN    :1;
    uint16_t  POR         :1;

    uint16_t  WD          :1;
    uint16_t  COW_CHK     :1;
    uint16_t  OTPW        :1;
    uint16_t  OTPB        :1;

    uint16_t  SEC0        :1;
    uint16_t  SEC1        :1;
    uint16_t  FUSE        :1;
    uint16_t  SS          :1;

    uint16_t  PF          :1;
    uint16_t  SD_CMD      :1;
    uint16_t  RSVD        :1;
    uint16_t  SLEEP       :1;
}bBatteryStatus;

typedef struct
{
    uint16_t  WAKE        :1;
    uint16_t  ADSCAN      :1;
    uint16_t  CB          :1;
    uint16_t  FUSE        :1;

    uint16_t  SHUTV       :1;
    uint16_t  XDSG        :1;
    uint16_t  XCHG        :1;
    uint16_t  FULLSCAN    :1;

    uint16_t  RSVD        :1;
    uint16_t  INITCOMP    :1;
    uint16_t  INITSTART   :1;
    uint16_t  MSK_PFALERT :1;

    uint16_t  MSK_SFALERT :1;
    uint16_t  PF          :1;
    uint16_t  SSA         :1;
    uint16_t  SSBC        :1;
}bAlarmStatus;


typedef struct
{
    uint16_t  WAKE        :1;
    uint16_t  ADSCAN      :1;
    uint16_t  CB          :1;
    uint16_t  FUSE        :1;

    uint16_t  SHUTV       :1;
    uint16_t  XDSG        :1;
    uint16_t  XCHG        :1;
    uint16_t  FULLSCAN    :1;

    uint16_t  RSVD        :1;
    uint16_t  INITCOMP    :1;
    uint16_t  INITSTART   :1;
    uint16_t  MSK_PFALERT :1;

    uint16_t  MSK_SFALERT :1;
    uint16_t  PF          :1;
    uint16_t  SSA         :1;
    uint16_t  SSBC        :1;
}bAlarmRawStatus;


typedef struct
{
    uint16_t  WAKE        :1;
    uint16_t  ADSCAN      :1;
    uint16_t  CB          :1;
    uint16_t  FUSE        :1;

    uint16_t  SHUTV       :1;
    uint16_t  XDSG        :1;
    uint16_t  XCHG        :1;
    uint16_t  FULLSCAN    :1;

    uint16_t  RSVD        :1;
    uint16_t  INITCOMP    :1;
    uint16_t  INITSTART   :1;
    uint16_t  MSK_PFALERT :1;

    uint16_t  MSK_SFALERT :1;
    uint16_t  PF          :1;
    uint16_t  SSA         :1;
    uint16_t  SSBC        :1;
}bAlarmEable;

typedef struct
{
    uint8_t  CHG_FET     :1;
    uint8_t  PCHG_FET    :1;
    uint8_t  DSG_FET     :1;
    uint8_t  PDSG_FET    :1;

    uint8_t  DCHG_PIN    :1;
    uint8_t  DDSG_PIN    :1;
    uint8_t  ALRT_PIN    :1;
    uint8_t  RSVD        :1;

}bFETStatus;

typedef struct
{
    uint8_t  DSG_OFF     :1;
    uint8_t  PDSG_OFF    :1;
    uint8_t  CHG_OGG     :1;
    uint8_t  PCHG_OFF    :1;

    uint8_t  RSVD        :4;   
}bFetControl;
//=============================================================================================
//定义模拟前端映射寄存器
//=============================================================================================
typedef struct
{
    bControlStatus      ControlStatus;
    
    bSafetyAlertA       SafetyAlertA;
    bSafetyStatusA      SafetyStatusA;
    
    bSafetyAlertB       SafetyAlertB;
    bSafetyStatusB      SafetyStatusB;

    bSafetyAlertC       SafetyAlertC;
    bSafetyStatusC      SafetyStatusC;

    bPFAlertA           PFAlertA;
    bPFStatusA          PFStatusA;
    
    bPFAlertB           PFAlertB;
    bPFStatusB          PFStatusB;

    bPFAlertC           PFAlertC;
    bPFStatusC          PFStatusC;

    bPFAlertD           PFAlertD;
    bPFStatusD          PFStatusD;

    bBatteryStatus      BatteryStatus;
    uint16_t            CellVolatage[16];
    uint16_t            StatckVoltage;
    uint16_t            PackVolatge;
    uint16_t            LDPinVoltage;
    uint16_t            CC2Current;
    
    bAlarmStatus        AlarmStatus;
    bAlarmRawStatus     AlarmRawStatus;
    bAlarmEable         AlarmEable;

    uint16_t            IntTemp;
    uint16_t            CFETOFFTemp;
    uint16_t            DFETOFFTemp;
    uint16_t            ALERTTemp;
    uint16_t            TS1Temp;
    uint16_t            TS2Temp;
    uint16_t            TS3Temp;

    uint16_t            HDQTemp;
    uint16_t            DCHGTemp;
    uint16_t            DDSGTemp;
    
    bFETStatus          FETStatus;

}bDirectCmdReg;


typedef union			
{
    uint64_t byte;
    struct
    {
        //安全保护定义  
        //Safety Status A
        uint64_t SCD        :1;
        uint64_t OCD1       :1;
        uint64_t OCD2       :1;                
        uint64_t OCC        :1;
        uint64_t COV        :1;
        uint64_t CUV        :1;                       
        //Safety Status B
        uint64_t OTF        :1;
        uint64_t OTINT      :1;
        uint64_t OTD        :1;             
        uint64_t OTC        :1;
        uint64_t UTINT      :1;
        uint64_t UTD        :1;
        uint64_t UTC        :1;
        //Safety Status C
        uint64_t OCD3       :1;
        uint64_t SCDL       :1;
        uint64_t OCDL       :1;
        uint64_t COVL       :1;               
        uint64_t PTO        :1;
        uint64_t HWDF       :1;               				              
        //永久失败定义
        //PF Status A
        uint64_t CUDEP      :1;
        uint64_t SOTF       :1;
        uint64_t SOT        :1;
        uint64_t SOCD       :1; 
        uint64_t SOCC       :1;
        uint64_t SOV        :1; 
        uint64_t SUV        :1;
        //PF Status B
        //uint64_t SCDL    :1;
        uint64_t TOS        :1;
        uint64_t VIMR       :1;
        uint64_t VIMA       :1;
        uint64_t LVL2       :1;
        uint64_t DFETF      :1;
        uint64_t CFETF      :1; 
        //PF Status C            
        uint64_t CMDF       :1;
        uint64_t HWMX       :1;
        uint64_t VSSF       :1;
        uint64_t VREF       :1;
        uint64_t LFOF       :1;
        uint64_t IRMF       :1;
        uint64_t DRMF       :1;
        uint64_t OTPF       :1;
        //PF Status D
        uint64_t TOSF       :1;               
        //Battery Status
        uint64_t SLEEP      :1;                               
        uint64_t PF         :1;    //永久失效汇总状态                                           
        uint64_t SS         :1;    //安全保护汇总状态  
        uint64_t FUSE       :1;                              
        //FET Status
        uint64_t ALRT_PIN   :1;
        uint64_t DDSG_PIN   :1;
        uint64_t DCHG_PIN   :1;
        uint64_t PDSG_FET   :1;
        uint64_t DSG_FET    :1;
        uint64_t PCHG_FET   :1;
        uint64_t CHG_FET    :1;                                                                                                         
    }bits;
}Hardware_TypeDef;
//==============================================================================================
//定义数据压缩存放结束
//=============================================================================================
#pragma pack()
//=============================================================================================
//外部使用映射寄存器数据
//=============================================================================================
extern bDirectCmdReg        DirectCmdReg;
extern Hardware_TypeDef     HardwarePrt;
extern Hardware_TypeDef     HardwareWrn;
//=============================================================================================
//函数名称:  u8 BQ769XX_COMM_ERROR(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  读写AFE数据发送错误 返回1
//=============================================================================================
extern u8 BQ769XX_COMM_ERROR(void);

//=============================================================================================
//函数名称:  u8 BQ769X2_Read_BatteryStatus(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意: 
//=============================================================================================
extern u8 BQ769X2_Read_BatteryStatus(void);
//=============================================================================================
//函数名称:  u8 BQ769X2_Read_ControlStatus(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意: 
//=============================================================================================
//extern u8 BQ769X2_Read_ControlStatus(void);
    
//=============================================================================================
//函数名称:  void  u8 BQ769X2_Read_Current(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//=============================================================================================
extern u8 BQ769X2_Read_Current(void);

//=============================================================================================
//函数名称:  void Bal_Manage_Task(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  Bal_Manage_Task
//注    意:  1000ms Cycling
//=============================================================================================
extern void Bal_Manage_Task(void);

//=============================================================================================
//函数名称:  void  BQ769XX_Read_DataTask(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//=============================================================================================
extern void  BQ769XX_Read_DataTask(void);
//=============================================================================================
//函数名称:  void  u8 BQ769XX_Write_DataTask(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  有写数据事件，返回1；反之返回 0
//=============================================================================================
//extern u8 BQ769XX_Write_DataTask(void);
    
#endif

