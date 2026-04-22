//=============================================================================
//                           欣旺达电子股份有限公�?
//                               研发中心一�?       
//-----------------------------------------------------------------------------
//文件名称: Bq769X2_Drv.c
//文件标识:
//摘要    : 
//-----------------------------------------------------------------------------
//当前版本:	
//作�?   : 孔凡�?
//完成日期: 2021-03-19
//-----------------------------------------------------------------------------
//取代版本:
//原作�? :
//完成日期: 
//=============================================================================
 
//=============================================================================
//包含的头文件
//=============================================================================
#include "AFEManage.h"
#include "BQ769X2_Drv.h"
#include "BSPCriticalZoom.h"
#include "OTPCfg.h"
//=============================================================================
//全局变量定义
//=============================================================================

//============================================================================
//静态函数声�?
//=============================================================================
static u8 BQ769X2_WriteRegister(u8 Channal, u8 DeviceAddr, u8 RegAddr, u8 *CfgData, u8 Length);
static u8 BQ769X2_ReadRegister(u8 Channal, u8 DeviceAddr, u8 RegAddr, u8 *RecData, u8 Length);

//=============================================================================
//函数名称: u8 BQ769x2ParaConfig(void)
//输入参数: �?
//输出参数: �?
//功能描述: 
//注意事项: AFE 参数配置
//=============================================================================
u8 BQ769x2ParaConfig(void);
//=============================================================================================
//函数名称: unsigned char Checksum(unsigned char *ptr, unsigned char len)
//�?   �? void
//�?   �? void
//静态变�?
//�?   �? 
//�?   �? 
//=============================================================================================
unsigned char Checksum(unsigned char *ptr, unsigned char len)
{
	unsigned char i;
	unsigned char checksum = 0;
	
	for(i=0; i<len; i++)
		checksum += ptr[i];

	checksum = 0xff & ~checksum;

	return(checksum);
}
//=============================================================================
//函数名称: u8 BQ769X0_IIC_Read(u8 devAddr, u16 regAddr, u8 regLen, u8 *pBuffer, u8 bufLen)
//输入参数: port 端口 pin 引脚
//输出参数: TRUE 成功 FALSE 失败
//返回�? : void
//功能描述: BQ769X0 IIC�?
//注意事项: 根据前端类型确定是否要带CRC的IIC驱动
//=============================================================================
u8 BQ769X0_IIC_Read(u8 devAddr, u16 regAddr, u8 regLen, u8 *pBuffer, u8 bufLen)
{
	return BQ769X2_ReadRegister(0, devAddr, regAddr, pBuffer, bufLen);
}
//=============================================================================
//函数名称: u8 BQ769X0_IIC_Write(u8 devAddr, u16 regAddr, u8 regLen, u8 *pBuffer, u8 bufLen)
//输入参数: port 端口 pin 引脚
//输出参数: TRUE 成功 FALSE 失败
//返回�? : void
//功能描述: BQ769X0 IIC�?
//注意事项: 根据前端类型确定是否要带CRC的IIC驱动
//=============================================================================
u8 BQ769X0_IIC_Write(u8 devAddr, u16 regAddr, u8 regLen, u8 *pBuffer, u8 bufLen)
{		
	return BQ769X2_WriteRegister(0, devAddr, regAddr, pBuffer, bufLen);
}

//=============================================================================
//函数名称: u8 AfeWriteDirectCommand(u8 DevAddr, u8 CmdAddr, u16 CmdData, u8 DataLen) 
//输入参数: DevAddr:设备地址 CmdAddr：命令地址   CmdData：要写入数据   DataLen：数据长�?
//（调用前要先查看数据手册看下总共几个字节�?
//输出参数: TRUE/FALSE
//功能描述: 发送直接命令控制设备（只写�?
//注意事项: 只适用于Direct Command中命�?
//=============================================================================
u8 AfeWriteDirectCommand(u8 DevAddr, u8 CmdAddr, u16 CmdData, u8 DataLen)    
{	
	u8 TxCmdByte[2] = {0};
	TxCmdByte[0] = (u8)(CmdData&0x00FF);
	TxCmdByte[1] = (u8)((CmdData&0xFF00)>>8);
	if(BQ769X0_IIC_Write(DevAddr, CmdAddr, 1, TxCmdByte, DataLen)==0)
    {
        return 0;
    }
    Delay(1000);
    return 1;
}
//=============================================================================
//函数名称: u8 AfeReadDirectCommand(u8 DevAddr, u8 CmdAddr, u8 *RXBuffer, u8 DataLen)
//输入参数: DevAddr:设备地址 CmdAddr：命令地址   *RXBuffer：要写入数据   DataLen：数据长�?
//输出参数: TRUE/FALSE
//功能描述: 发送直接命�?操作BQ769x2
//注意事项: 
//=============================================================================
u8 AfeReadDirectCommand(u8 DevAddr, u8 CmdAddr, u8 *RXBuffer, u8 DataLen)   	
{
    return BQ769X0_IIC_Read(DevAddr, CmdAddr, 1, RXBuffer, DataLen);	    
}
//=============================================================================
//函数名称: u8 WriteAfeDataMemory(u8 DevAddr, u16 CmdAddr, u16 CmdData, u8 DataLen)
//输入参数: DevAddr：设备地址 CmdAddr：命令地址   CmdData：命令数�?  DataLen：数据长�?
//输出参数: �?
//功能描述: 配置参数
//注意事项: CmdAddr范围�?x9180~0x923F     CmdData：对寄存按位配置   DataLen取值一般为1�?
//=============================================================================
u8 WriteAfeDataMemory(u8 DevAddr, u16 CmdAddr, u16 CmdData, u8 DataLen)
{	
	u8 TxCmdByte[4] = {0};
	u8 TxDataByte[2] = {0};	
	TxCmdByte[0] = (u8)(CmdAddr&0x00FF);
	TxCmdByte[1] = (u8)((CmdAddr&0xFF00)>>8);
	TxCmdByte[2] = (u8)(CmdData&0x00FF);
	TxCmdByte[3] = (u8)((CmdData&0xFF00)>>8);	
	if(BQ769X0_IIC_Write(DevAddr, 0x3E, 1, TxCmdByte, 2+DataLen)==0)                      
	{
		return 0;
	}	
    Delay(1000);
	TxDataByte[0] = Checksum(TxCmdByte, 2+DataLen); 
	TxDataByte[1] = 2+DataLen+2; 	
	if(BQ769X0_IIC_Write(DevAddr, 0x60, 1, TxDataByte, 2)==0)
    {
        return 0;
    }	
	Delay(1000);
	return 1;
}
//=============================================================================
//函数名称: u8 ReadAfeDataMemory(u8 DevAddr, u16 CmdAddr, u16 *RXBuffer, u8 RxLen)
//输入参数: DevAddr：设备地址 CmdAddr：命令地址   *RXBuffer：读到的数据   RxLen：数据长�?
//（调用前要先查看数据手册看下总共几个字节�?
//输出参数: �?
//功能描述: 发送子命令控制设备（只读）
//注意事项: 只适用于Subcommands Table�?x0001~....）中命令
//=============================================================================
u8 ReadAfeDataMemory(u8 DevAddr, u16 CmdAddr, u16 *CmdData, u8 RxLen)    
{	
	u8 TxCmdByte[4] = {0};
	u16 TempData = 0;
	
	TempData = (*CmdData);
	TxCmdByte[0] = (u8)(CmdAddr&0x00FF);
	TxCmdByte[1] = (u8)((CmdAddr&0xFF00)>>8);
	TxCmdByte[2] = (u8)(TempData&0x00FF);
	TxCmdByte[3] = (u8)((TempData&0xFF00)>>8);
	if(BQ769X0_IIC_Write(DevAddr, 0x3E, 1, TxCmdByte, 2)== 0)
    {
        return 0;
    }	   
    Delay(4000);		
	if(BQ769X0_IIC_Read(DevAddr, 0x40, 1, (u8 *)CmdData, RxLen) == 0)
	{
		return 0;
	}
    Delay(1000);
	return 1;
}
//=============================================================================
//函数名称: u8 AfeReadSubcommands_Table(u8 DevAddr, u16 CmdAddr, u8 *RXBuffer, u8 RxLen)
//输入参数: DevAddr：设备地址 CmdAddr：命令地址   *RXBuffer：读到的数据   RxLen：数据长�?
//（调用前要先查看数据手册看下总共几个字节�?
//输出参数: �?
//功能描述: 发送子命令控制设备（只读）
//注意事项: 只适用于Subcommands Table�?x0001~....）中命令
//=============================================================================
u8 AfeReadSubcommands_Table(u8 DevAddr, u16 CmdAddr, u8 *RXBuffer, u8 RxLen)    
{	
	u8 TxCmdByte[2] = {0};	
	TxCmdByte[0] = (u8)(CmdAddr&0x00FF);
	TxCmdByte[1] = (u8)((CmdAddr&0xFF00)>>8);	
	if(BQ769X0_IIC_Write(DevAddr, 0x3E, 1, TxCmdByte, 2)==0)	
	{
		return 0;
	}	
    Delay(1000);	
	if(BQ769X0_IIC_Read(DevAddr, 0x40, 1, RXBuffer, RxLen)==0)		
	{
		return 0;
	}	
    Delay(1000);
	return 1;
}

//=============================================================================
//函数名称: u8 AfeCommand_onlySubcommandsTable(u16 CmdAddr)
//输入参数: CmdAddr：命令地址   CmdData：命令数�?  数据长度：DataLen
//输出参数: �?
//功能描述: 发送子命令控制设备（只写）
//注意事项: 只适用于Command-only Subcommands Table�?x000E~0x7C40）中命令
//=============================================================================
u8 AfeCommand_onlySubcommandsTable(u16 CmdAddr)    
{	
	u8 TxCmdByte[2] = {0};
	TxCmdByte[0] = (u8)(CmdAddr&0x00FF);
	TxCmdByte[1] = (u8)((CmdAddr&0xFF00)>>8);
	if(BQ769X0_IIC_Write(BQ769X2_DEV_ADDR, 0x3E, 1, TxCmdByte, 2)==0)
    {
       return 0; 
    }
    Delay(1000);
	return 1;
}

//=============================================================================
//函数名称: u8 AfeCommand_onlySubcommandsTableNoCRC(u16 CmdAddr)
//输入参数: CmdAddr：命令地址   CmdData：命令数�?  数据长度：DataLen
//输出参数: �?
//功能描述: 发送子命令控制设备（只写）
//注意事项: 只适用于Command-only Subcommands Table�?x000E~0x7C40）中命令
//=============================================================================
u8 AfeCommand_onlySubcommandsTableNoCRC(u16 CmdAddr)    
{	
	u8 TxCmdByte[2] = {0};
	TxCmdByte[0] = (u8)(CmdAddr&0x00FF);
	TxCmdByte[1] = (u8)((CmdAddr&0xFF00)>>8);
	
	if(HWIIC_Write_NoCRC(HWIIC_BQ769X0_CHN, BQ769X2_DEV_ADDR, 0x3E, TxCmdByte, 2)==0)                      
	{
		return 0;
	}	
		
  Delay(1000);
	return 1;
}

//=============================================================================
//函数名称: u8 EnterConfigUpdateNoCRC(void)
//输入参数: void
//输出参数: �?
//功能描述: 进入CONFIG_UPDATE模式
//注意事项: 配置参数前要先进入CONFIG_UPDATE模式（Command 0x0090�?
//=============================================================================
u8 EnterConfigUpdateNoCRC(void)
{   
    u8 ConfigCmdOk; 
    Delay(10000);
//    while(1)
//    {
        ConfigCmdOk=AfeCommand_onlySubcommandsTableNoCRC(SET_CFGUPDATE);
//        if(ConfigCmdOk != 0)
//        {
//            break;
//        }
//    }
    Delay(10000);
    return ConfigCmdOk;
}

//=============================================================================
//函数名称: u8 EnterConfigUpdate(void)
//输入参数: void
//输出参数: �?
//功能描述: 进入CONFIG_UPDATE模式
//注意事项: 配置参数前要先进入CONFIG_UPDATE模式（Command 0x0090�?
//=============================================================================
u8 EnterConfigUpdate(void)
{   
    u8 ConfigCmdOk; 
	ConfigCmdOk=AfeCommand_onlySubcommandsTable(SET_CFGUPDATE);	
    Delay(10000);
    return ConfigCmdOk;
}

//=============================================================================
//函数名称: u8 ExitConfigUpdateNoCRC(void)
//输入参数: void
//输出参数: �?
//功能描述: 退出CONFIG_UPDATE模式
//注意事项: 配置完成要退出CONFIG_UPDATE模式（Command 0x0092�?
//=============================================================================
u8 ExitConfigUpdateNoCRC(void)
{
    u8 ConfigCmdOk; 
	ConfigCmdOk=AfeCommand_onlySubcommandsTableNoCRC(EXIT_CFGUPDATE);
    Delay(10000);
    return ConfigCmdOk;
}

//=============================================================================
//函数名称: u8 ExitConfigUpdate(void)
//输入参数: void
//输出参数: �?
//功能描述: 退出CONFIG_UPDATE模式
//注意事项: 配置完成要退出CONFIG_UPDATE模式（Command 0x0092�?
//=============================================================================
u8 ExitConfigUpdate(void)
{
    u8 ConfigCmdOk; 
	ConfigCmdOk=AfeCommand_onlySubcommandsTable(EXIT_CFGUPDATE);
    Delay(10000);
    return ConfigCmdOk;
}

//=============================================================================
//函数名称: u8 SwapCommMode(void)
//输入参数: void
//输出参数: �?
//功能描述: 退出CONFIG_UPDATE模式
//注意事项: 配置完成要退出CONFIG_UPDATE模式（Command 0x0092�?
//=============================================================================
u8 SwapCommMode(void)
{
    u8 ConfigCmdOk; 
	ConfigCmdOk=AfeCommand_onlySubcommandsTableNoCRC(SWAP_COMM_MODE);
    Delay(10000);
    return ConfigCmdOk;
}

//=============================================================================
//函数名称: u8 CheckCommMode(void)
//输入参数: void
//输出参数: �?
//功能描述: Check检测是否还可以烧写
//注意事项: 配置完成要退出CONFIG_UPDATE模式（Command 0x00A0�?
//=============================================================================
u8 CheckCommMode(void)
{
    u8 ConfigCmdOk; 
	
	  ConfigCmdOk=AfeCommand_onlySubcommandsTable(OTP_WR_CHECK);
    Delay(10000);
	
    return ConfigCmdOk;
}

//=============================================================================
//函数名称: u8 ResetBqDev(void)
//输入参数: void
//输出参数: �?
//功能描述: 复位前端设备
//注意事项: 复位设备后，配置恢复默认�?
//=============================================================================
u8 ResetBqDev(void)
{
	return AfeCommand_onlySubcommandsTable(RESET);		
}

//=============================================================================
//函数名称: u8 BqDev_Enter_DEEPSLEEP(void)
//输入参数: void
//输出参数: �?
//功能描述: 
//注意事项: 进入深度休眠
//=============================================================================
u8 BqDev_Enter_DEEPSLEEP(void)
{
    u8 Results = 1;
    
    Results &= AfeCommand_onlySubcommandsTable(DEEPSLEEP);
    Delay(10000);
    Results &= AfeCommand_onlySubcommandsTable(DEEPSLEEP);
    
	return Results;
}

//=============================================================================
//函数名称: u8 BqDev_SLEEP_ENABLE(void)
//输入参数: void
//输出参数: �?
//功能描述: 
//注意事项: 使能休眠
//=============================================================================
u8 BqDev_SLEEP_ENABLE(void)
{
	return AfeCommand_onlySubcommandsTable(SLEEP_ENABLE);
}

//=============================================================================
//函数名称: u8 BqDev_SLEEP_DISABLE(void)
//输入参数: void
//输出参数: �?
//功能描述: 
//注意事项: 失能休眠
//=============================================================================
u8 BqDev_SLEEP_DISABLE(void)
{
	return AfeCommand_onlySubcommandsTable(SLEEP_DISABLE);
}
//=============================================================================
//函数名称: u8 ClearAlarmStatues(void)
//输入参数: void
//输出参数: �?
//功能描述: 清除告警状�?
//注意事项: 
//=============================================================================
u8 ClearAlarmStatues(void)
{
    u8 Results =1;
    Results&= AfeWriteDirectCommand(BQ769X2_DEV_ADDR, ALARM_STATUES, 0xFFFF, 2);
	Results&= AfeWriteDirectCommand(BQ769X2_DEV_ADDR, ALARM_RAW_STATUES, 0xFFFF, 2);	
    return Results;
}
//=============================================================================
//函数名称: u8 AfeMosCtrl(eChrgerDisChrgTypeDef ChgStaCtrl)
//输入参数: void
//输出参数: �?
//功能描述: MOS控制
//注意事项: 
//=============================================================================
u8 AfeMosCtrl(eChrgerDisChrgTypeDef ChgStaCtrl)
{
    u8 Results =1;
    u8 Manu_Status[2];
    u8 FET_EN_Status = 0;
    
    AfeReadSubcommands_Table(BQ769X2_DEV_ADDR, MANUFACTURING_STATUS, Manu_Status, 2);
    FET_EN_Status = (u8)((Manu_Status[0] >> 4) & 0x01);
    if(FET_EN_Status == 0)
    {
        Results&=AfeCommand_onlySubcommandsTable(FET_ENABLE);
    }

    if(ChgStaCtrl == eChgStatusCtrl)
    {
        if(Results&=AfeReadDirectCommand(BQ769X2_DEV_ADDR, FET_STATUES, (u8 *)(&DirectCmdReg.FETStatus), 1))
        {
//            if(DirectCmdReg.FETStatus.DCHG_PIN == CONNECT)
//            {
//                CmosState = CONNECT;
//            }
            if(DirectCmdReg.FETStatus.DSG_FET == CONNECT)
            {
                DmosState = CONNECT;
            }
        }
    }
    else if(ChgStaCtrl == eDisStatusCtrl)
    {
        //Results&=AfeCommand_onlySubcommandsTable(PDSGTEST);
        //vTaskDelay(500 / portTICK_RATE_MS);
        //Results&=AfeCommand_onlySubcommandsTable(DSG_PDSG_OFF);
//        if(Results&=AfeCommand_onlySubcommandsTable(DSGTEST))
//        if(Results&=AfeReadDirectCommand(BQ769X2_DEV_ADDR, FET_STATUES, (u8 *)(&DirectCmdReg.FETStatus), 1))
//        {
//            DmosState = CONNECT;
//        }
    }
    else
    {
        if(Results&=AfeCommand_onlySubcommandsTable(ALL_FETS_OFF))
        if(Results&=AfeReadDirectCommand(BQ769X2_DEV_ADDR, FET_STATUES, (u8 *)(&DirectCmdReg.FETStatus), 1))
        {
            if(DirectCmdReg.FETStatus.DCHG_PIN == CUT)
            {
                CmosState = CUT;
            }
            if(DirectCmdReg.FETStatus.DSG_FET == CUT)
            {
                DmosState = CUT;
            }
        }
    }
    return Results;
}

//=============================================================================
//接口函数定义
//=============================================================================
//=============================================================================
//函数名称: u8 BQ769x2_MosDrvActive(void)
//输入参数: �?
//输出参数: �?
//功能描述: 
//注意事项: AFE 初始�?
//=============================================================================
u8 BQ769x2_MosDrvActive(void)
{
     return AfeCommand_onlySubcommandsTable(ALL_FETS_ON);
}
//=============================================================================
//函数名称: u8 BQ769x2Init(void)
//输入参数: �?
//输出参数: �?
//功能描述: 
//注意事项: AFE 初始�?
//=============================================================================
u8 BQ769x2InitMosCtr(void)
{
    //Set_DFETOFF(1);							//Reserved, this is not used in present project. 
    //Set_CFETOFF(1);							//Reserved, this is not used in present project. 
    return BQ769x2_MosDrvActive();
}
#if 0
//=============================================================================
//函数名称: u8 BQ769x2ParaConfig(void)
//输入参数: �?
//输出参数: �?
//功能描述: 
//注意事项: AFE 参数配置
//=============================================================================
u8 void BQ769x2ParaConfig(void)
{
	//u16 ConfigData = 0;
	//u8 VoltTemp[2] = {0};
	//u8 ret = TRUE;
	
#if 0
	EnterConfigUpdate();   // 参数配置前进�?UPDATE_CONFIG
	
    Delay(50000);
#if (BQ_VERSION == PRODUCTION_VERSION)
	// 配置Power Config
	ConfigData = 0x2982; 
	ret = WriteAfeDataMemory(BQ769X2_DEV_ADDR, POWER_CONFIG, ConfigData, 2);
    
	// 使能REG12
	ConfigData = 0x000D;   // 使能REG1，输出电压为3.3V，失能REG2
	ret = WriteAfeDataMemory(BQ769X2_DEV_ADDR, REG12_CONFIG, ConfigData, 1);
    
    ConfigData = 0x0001;   // 使能pre-regulator for REG1和REG2
	ret = WriteAfeDataMemory(BQ769X2_DEV_ADDR, REG0_CONFIG, ConfigData, 1);

	Delay(50000);
	// 使能REG0
	ConfigData = 0x0021;   // 使能pre-regulator for REG1和REG2
	ret = WriteAfeDataMemory(BQ769X2_DEV_ADDR, HWD_REG_OPTION, ConfigData, 1);
	
#if   1
  Delay(50000);
	// 通信类型配置  默认I2C 400K不带CRC模式 测试时配置为I2C 100K 带CRC模式  
	ConfigData = 0x0011;   // 使能pre-regulator for REG1和REG2
	ret = WriteAfeDataMemory(BQ769X2_DEV_ADDR, COMM_TYPE, ConfigData, 1);
#endif 

	// CFETOFF Pin Config配置
	ConfigData = 0x0002;   // 使能CFETOFF为GPO功能，高电平有效，REG1上拉
	WriteAfeDataMemory(BQ769X2_DEV_ADDR, CFETOFF_CONFIG, ConfigData, 1);
	
	// DFETOFF Pin Config配置
	ConfigData = 0x0002;   // 使能DFETOFF为GPO功能，高电平有效，REG1上拉
	WriteAfeDataMemory(BQ769X2_DEV_ADDR, DFETOFF_CONFIG, ConfigData, 1);
	
	Delay(50000);
//	// ALERT Pin Config配置
	ConfigData = 0x002A;   // 使能ALERT为ALERT功能，高电平有效，REG18上拉
	WriteAfeDataMemory(BQ769X2_DEV_ADDR, ALERT_CONFIG, ConfigData, 1);
	
		// Set 温度 to measure Cell Temperature
	ConfigData = 0x0007;   // 使能TS1为温度采样，上拉18K，温度不作为保护
	ret = WriteAfeDataMemory(BQ769X2_DEV_ADDR, TS1_CONFIG, ConfigData, 1);
	
	// Set 温度 to measure Cell Temperature
	ConfigData = 0x0000;   // 使能TS1为温度采样，上拉18K，温度不作为保护
	ret = WriteAfeDataMemory(BQ769X2_DEV_ADDR, TS2_CONFIG, ConfigData, 1);
	
	Delay(50000);
	ConfigData = 0x0007;   // 使能TS3为温度采样，上拉18K，温度不作为保护
	WriteAfeDataMemory(BQ769X2_DEV_ADDR, TS3_CONFIG, ConfigData, 1);
	
	ConfigData = 0x0007;   // 使能HDQ为温度采样，上拉18K，温度不作为保护
	WriteAfeDataMemory(BQ769X2_DEV_ADDR, HDQ_CONFIG, ConfigData, 1);
	
	ConfigData = 0x0007;   // 使能DCHG为温度采样，上拉18K，温度不作为保护
	WriteAfeDataMemory(BQ769X2_DEV_ADDR, DCHG_CONFIG, ConfigData, 1);
	
	Delay(50000);
	ConfigData = 0x0007;   // 使能DDSG为温度采样，上拉18K，温度不作为保护
	WriteAfeDataMemory(BQ769X2_DEV_ADDR, DDSG_CONFIG, ConfigData, 1);
	
	ConfigData = 0x0006;   
	WriteAfeDataMemory(BQ769X2_DEV_ADDR, DA_CONFIG, ConfigData, 1);
//	AfeReadSubcommands_Table(BQ769X2_DEV_ADDR, DA_CONFIG, VoltTemp, 1);
	
	// 配置VCell Mode
	ConfigData = 0xCFFF;   // 失能VC13  VC14脚保�?CFFF
	ret = WriteAfeDataMemory(BQ769X2_DEV_ADDR, VCELL_MODE, ConfigData, 2);
//	AfeReadSubcommands_Table(BQ769X2_DEV_ADDR, VCELL_MODE, VoltTemp, 2);
//	
    Delay(50000);
//	ConfigData = 0x0021;   // 
//	ret = WriteAfeDataMemory(BQ769X2_DEV_ADDR, CC3_SAMPLES, ConfigData, 1);
//	
//	// Enabled Protections ABC
	ConfigData = 0x0712;   //  保护寄存器A配置0x00CC
	WriteAfeDataMemory(BQ769X2_DEV_ADDR, PROTECTION_CONFIG, ConfigData, 2);
	ConfigData = 0x00FC;   //  保护寄存器A配置0x00CC
	WriteAfeDataMemory(BQ769X2_DEV_ADDR, EN_PROTECTION_A, ConfigData, 1);
	
	Delay(50000);
	ConfigData = 0x00F7;   //  保护寄存器B配置
	WriteAfeDataMemory(BQ769X2_DEV_ADDR, EN_PROTECTION_B, ConfigData, 1);
    ConfigData = 0x00F2;   //  保护寄存器C配置0x00F0
	WriteAfeDataMemory(BQ769X2_DEV_ADDR, EN_PROTECTION_C, ConfigData, 1);
////	

	
	//DEF_ALARM_MASK
	ConfigData = 0xF882;   //
	WriteAfeDataMemory(BQ769X2_DEV_ADDR, DEF_ALARM_MASK, ConfigData, 2);	   // 设置哪些故障可以触发ALERT Pin
	
//	ConfigData = 0x1800;   //
//	WriteAfeDataMemory(BQ769X2_DEV_ADDR, DEF_ALARM_MASK, ConfigData, 2);	   // 设置哪些故障可以触发ALERT Pin
	
	Delay(50000);
	ConfigData = 0x000C;   //  配置过压和欠压都可以触发ALERT PIN输出高电�?
	WriteAfeDataMemory(BQ769X2_DEV_ADDR, SF_ALERT_MASK_A, ConfigData, 1);	   // 设置哪些故障可以触发ALERT Pin
	ConfigData = 0x0003;   //
	WriteAfeDataMemory(BQ769X2_DEV_ADDR, PF_ALERT_MASK_A, ConfigData, 1);
	
//	AfeReadDirectCommand(BQ769X2_DEV_ADDR, BATTERY_STATUES, VoltTemp1111111111, 2);	//??
//	
#elif(BQ_VERSION == RD_VERSION)
    // 配置Power Config
	ConfigData = 0x0002; 
	ret = WriteAfeDataMemory(BQ769X2_DEV_ADDR, POWER_CONFIG, ConfigData, 2);
	
		// 使能REG12
	ConfigData = 0x000D;   // 使能REG1，输出电压为3.3V，失能REG2
	ret = WriteAfeDataMemory(BQ769X2_DEV_ADDR, REG12_CONFIG, ConfigData, 1);

	// 使能REG0
	ConfigData = 0x0001;   // 使能pre-regulator for REG1和REG2
	ret = WriteAfeDataMemory(BQ769X2_DEV_ADDR, REG0_CONFIG, ConfigData, 1);
	
	Delay(50000);
	// 使能REG0
	ConfigData = 0x0021;   // 使能pre-regulator for REG1和REG2
	ret = WriteAfeDataMemory(BQ769X2_DEV_ADDR, HWD_REG_OPTION, ConfigData, 1);
	
	// CFETOFF Pin Config配置
	ConfigData = 0x0002;   // 使能CFETOFF为GPO功能，高电平有效，REG1上拉
	WriteAfeDataMemory(BQ769X2_DEV_ADDR, CFETOFF_CONFIG, ConfigData, 1);
	
	// DFETOFF Pin Config配置
	ConfigData = 0x0002;   // 使能DFETOFF为GPO功能，高电平有效，REG1上拉
	WriteAfeDataMemory(BQ769X2_DEV_ADDR, DFETOFF_CONFIG, ConfigData, 1);
	
	Delay(50000);
//	// ALERT Pin Config配置
	ConfigData = 0x002A;   // 使能ALERT为ALERT功能，高电平有效，REG18上拉
	WriteAfeDataMemory(BQ769X2_DEV_ADDR, ALERT_CONFIG, ConfigData, 1);
	
		// Set 温度 to measure Cell Temperature
	ConfigData = 0x0007;   // 使能TS1为温度采样，上拉18K，温度不作为保护
	ret = WriteAfeDataMemory(BQ769X2_DEV_ADDR, TS1_CONFIG, ConfigData, 1);
	
	// Set 温度 to measure Cell Temperature
	ConfigData = 0x0000;   // 使能TS1为温度采样，上拉18K，温度不作为保护
	ret = WriteAfeDataMemory(BQ769X2_DEV_ADDR, TS2_CONFIG, ConfigData, 1);
	
	Delay(50000);
	ConfigData = 0x0007;   // 使能TS3为温度采样，上拉18K，温度不作为保护
	WriteAfeDataMemory(BQ769X2_DEV_ADDR, TS3_CONFIG, ConfigData, 1);
	
	ConfigData = 0x0007;   // 使能HDQ为温度采样，上拉18K，温度不作为保护
	WriteAfeDataMemory(BQ769X2_DEV_ADDR, HDQ_CONFIG, ConfigData, 1);
	
	ConfigData = 0x0007;   // 使能DCHG为温度采样，上拉18K，温度不作为保护
	WriteAfeDataMemory(BQ769X2_DEV_ADDR, DCHG_CONFIG, ConfigData, 1);
	
	Delay(50000);
	ConfigData = 0x0007;   // 使能DDSG为温度采样，上拉18K，温度不作为保护
	WriteAfeDataMemory(BQ769X2_DEV_ADDR, DDSG_CONFIG, ConfigData, 1);
	
	ConfigData = 0x0006;   
	WriteAfeDataMemory(BQ769X2_DEV_ADDR, DA_CONFIG, ConfigData, 1);
//	AfeReadSubcommands_Table(BQ769X2_DEV_ADDR, DA_CONFIG, VoltTemp, 1);
	
	// 配置VCell Mode
	ConfigData = 0xCFFF;   // 失能VC13  VC14脚保�?CFFF
	ret = WriteAfeDataMemory(BQ769X2_DEV_ADDR, VCELL_MODE, ConfigData, 2);
//	AfeReadSubcommands_Table(BQ769X2_DEV_ADDR, VCELL_MODE, VoltTemp, 2);
//	
    Delay(50000);
//	ConfigData = 0x0021;   // 
//	ret = WriteAfeDataMemory(BQ769X2_DEV_ADDR, CC3_SAMPLES, ConfigData, 1);
//	
//	// Enabled Protections ABC
	ConfigData = 0x0712;   //  保护寄存器A配置0x00CC
	WriteAfeDataMemory(BQ769X2_DEV_ADDR, PROTECTION_CONFIG, ConfigData, 2);
	ConfigData = 0x00FC;   //  保护寄存器A配置0x00CC
	WriteAfeDataMemory(BQ769X2_DEV_ADDR, EN_PROTECTION_A, ConfigData, 1);
	
	Delay(50000);
	ConfigData = 0x00F7;   //  保护寄存器B配置
	WriteAfeDataMemory(BQ769X2_DEV_ADDR, EN_PROTECTION_B, ConfigData, 1);
	ConfigData = 0x00F2;   //  保护寄存器C配置0x00F0
	WriteAfeDataMemory(BQ769X2_DEV_ADDR, EN_PROTECTION_C, ConfigData, 1);
////	

	
	//DEF_ALARM_MASK
//	ConfigData = 0xFEFF;   //
//	WriteAfeDataMemory(BQ769X2_DEV_ADDR, DEF_ALARM_MASK, ConfigData, 2);	   // 设置哪些故障可以触发ALERT Pin
	
	ConfigData = 0x1800;   //
	WriteAfeDataMemory(BQ769X2_DEV_ADDR, DEF_ALARM_MASK, ConfigData, 2);	   // 设置哪些故障可以触发ALERT Pin
	
	Delay(50000);
	ConfigData = 0x000C;   //  配置过压和欠压都可以触发ALERT PIN输出高电�?
	WriteAfeDataMemory(BQ769X2_DEV_ADDR, SF_ALERT_MASK_A, ConfigData, 1);	   // 设置哪些故障可以触发ALERT Pin
	ConfigData = 0x0003;   //
	WriteAfeDataMemory(BQ769X2_DEV_ADDR, PF_ALERT_MASK_A, ConfigData, 1);
	
//	AfeReadDirectCommand(BQ769X2_DEV_ADDR, BATTERY_STATUES, VoltTemp1111111111, 2);	//??
    
#endif

    Delay(50000);
	ExitConfigUpdate();     // 配置完成后退�?UPDATE_CONFIG模式
	
#endif
		
}
#endif
//=============================================================================
//函数名称: u8 BQ769X2_ReadDevNum(u16 *DevNumber)
//输入参数: *Current：电流�?单位mA（可配置�?
//输出参数: 采样结果（TRUE/FALSE�?
//功能描述: 
//注意事项: 读设备号�?x0001指令�?
//=============================================================================
u8 BQ769X2_ReadDevNum(u16 *DevNumber)
{
		u8 DevValue[2] = {0};
		
		u8 ret = TRUE;
		if(FALSE == AfeReadSubcommands_Table(BQ769X2_DEV_ADDR, DEVICE_NUMBER, DevValue, 2))
		{
				ret = FALSE;			
				*DevNumber = 0;
		}
		else
		{
				*DevNumber = (u16)((u16)(DevValue[1]<<8)| DevValue[0]);
		}
		
		return ret;
}

//=============================================================================
//函数名称: u8 BQ769X2_WriteRegister_32BYTE(u8 Channal, u8 DeviceAddr, u16 RegAddr, u8 *CfgData, u8 Length)
//输入参数: DeviceAddr:设备地址，RegAddr寄存器地址, *CfgData需要配置成的值，Length配置的长�?
//输出参数: 写入结果(TRUE成功 FALSE失败)
//功能描述: 写BQ769X2寄存器�?不带CRC)
//注意事项: 
//=============================================================================
u8 BQ769X2_WriteRegister_32BYTE(u8 Channal, u8 DeviceAddr, u16 RegAddr, u8 *CfgData, u8 Length)
{				
	  u8 TxCmdByte[20] = {0};
		u8 TxDataByte[2] = {0};	
		u8	i=0;
		
		(void)Channal;
		//按照BQ上位机写入方�?
		TxCmdByte[0] = (u8)(RegAddr&0x00FF);
		TxCmdByte[1] = (u8)((RegAddr&0xFF00)>>8);
		while(i<15)   //15个字节的数据
		{
			TxCmdByte[i+2] =CfgData[i];
			i++;
		}
		if(HWIIC_Write(HWIIC_BQ769X0_CHN, DeviceAddr, 0x3E, TxCmdByte, 2+15)==0)   	
		{
			return 0;
		}	
		Delay(30000);			
		TxDataByte[0] = Checksum(TxCmdByte, 2+15); 
		TxDataByte[1] = 2+15+2; 	
		if(HWIIC_Write(HWIIC_BQ769X0_CHN, DeviceAddr, 0x60, TxDataByte, 2)==0)
		{
				return 0;
		}	
//		Delay(500000);
		Delay(10000);
		i=0;
		TxCmdByte[0] = (u8)((RegAddr + 0x0F)&0x00FF);
		TxCmdByte[1] = (u8)(((RegAddr + 0x0F)&0xFF00)>>8);
		while(i<15)   //15个字节的数据
		{
			TxCmdByte[i+2] =CfgData[i+15];
			i++;
		}
		if(HWIIC_Write(HWIIC_BQ769X0_CHN, DeviceAddr, 0x3E, TxCmdByte, 2+15)==0)   	
		{
			return 0;
		}	
		Delay(30000);			//
		TxDataByte[0] = Checksum(TxCmdByte, 2+15); 
		TxDataByte[1] = 2+15+2; 	
		if(HWIIC_Write(HWIIC_BQ769X0_CHN, DeviceAddr, 0x60, TxDataByte, 2)==0)
		{
				return 0;
		}	
//		Delay(500000);
    Delay(10000);
		i=0;
		TxCmdByte[0] = (u8)((RegAddr + 0x1E)&0x00FF);
		TxCmdByte[1] = (u8)(((RegAddr + 0x1E)&0xFF00)>>8);
		while(i<2)   //2个字节的数据
		{
			TxCmdByte[i+2] =CfgData[i+30];
			i++;
		}
		if(HWIIC_Write(HWIIC_BQ769X0_CHN, DeviceAddr, 0x3E, TxCmdByte, 2+2)==0)   	
		{
			return 0;
		}	
    Delay(10000);
		TxDataByte[0] = Checksum(TxCmdByte, 2+2); 
		TxDataByte[1] = 2+2+2; 	
		if(HWIIC_Write(HWIIC_BQ769X0_CHN, DeviceAddr, 0x60, TxDataByte, 2)==0)
		{
				return 0;
		}	
//		Delay(500000);
		Delay(10000);
		return 1;
}

//=============================================================================
//函数名称: u8 BQ769X2_WriteRegisterNoCRC(u8 Channal, u8 DeviceAddr, u16 RegAddr, u16 CfgData, u8 Length)
//输入参数: DeviceAddr:设备地址，RegAddr寄存器地址, *CfgData需要配置成的值，Length配置的长�?
//输出参数: 写入结果(TRUE成功 FALSE失败)
//功能描述: 写B1769X2寄存器�?不带CRC)
//注意事项: 
//=============================================================================
u8 BQ769X2_WriteRegisterNoCRC(u8 Channal, u8 DeviceAddr, u16 RegAddr, u16 CfgData, u8 Length)
{				
	  u8 TxCmdByte[4] = {0};
		u8 TxDataByte[2] = {0};	
		
		(void)Channal;
		TxCmdByte[0] = (u8)(RegAddr&0x00FF);
		TxCmdByte[1] = (u8)((RegAddr&0xFF00)>>8);
		TxCmdByte[2] = (u8)(CfgData&0x00FF);
		TxCmdByte[3] = (u8)((CfgData&0xFF00)>>8);	
		if(HWIIC_Write_NoCRC(HWIIC_BQ769X0_CHN, DeviceAddr, 0x3E, TxCmdByte, 4)==0)                      
		{
			return 0;
		}	
		Delay(1000);
		
		TxDataByte[0] = Checksum(TxCmdByte, 2+Length); 
		TxDataByte[1] = 2+Length+2; 	
		if(HWIIC_Write_NoCRC(HWIIC_BQ769X0_CHN, DeviceAddr, 0x60, TxDataByte, 2)==0)
		{
				return 0;
		}	
		Delay(1000);
		return 1;
}

//=============================================================================
//函数名称: static u8 BQ769X0_WriteRegister(u8 DeviceAddr, u8 RegAddr, u8 *CfgData, u8 Length)
//输入参数: DeviceAddr:设备地址，RegAddr寄存器地址, *CfgData需要配置成的值，Length配置的长�?
//输出参数: 写入结果(TRUE成功 FALSE失败)
//功能描述: 写B1769X0寄存器�?
//注意事项: 
//=============================================================================
static u8 BQ769X2_WriteRegister(u8 Channal, u8 DeviceAddr, u8 RegAddr, u8 *CfgData, u8 Length)
{				
    //Channal = e_IICCh2;
    if(HWIIC_Write(HWIIC_BQ769X0_CHN, DeviceAddr, RegAddr, CfgData, Length))
    {
        return 1;
    }
    if(HWIIC_Write(HWIIC_BQ769X0_CHN, DeviceAddr, RegAddr, CfgData, Length))
    {
        return 1;
    }
    return 0;
}

//=============================================================================
//函数名称: static u8 BQ769X0_ReadRegister(u8 DeviceAddr, u8 RegAddr, u8 *CfgData, u8 Length)
//输入参数: DeviceAddr:设备地址，RegAddr寄存器地址, *CfgData需要配置成的值，Length配置的长�?
//输出参数: 读结�?TRUE成功 FALSE失败)
//功能描述: 读BQ769X0寄存器�?
//注意事项: 
//=============================================================================
static u8 BQ769X2_ReadRegister(u8 Channal, u8 DeviceAddr, u8 RegAddr, u8 *RecData, u8 Length)
{   
    //Channal=e_IICCh2;
    if(HWIIC_Read(HWIIC_BQ769X0_CHN,DeviceAddr,RegAddr,RecData,Length))
    {
        return 1;
    }  
    if(HWIIC_Read(HWIIC_BQ769X0_CHN,DeviceAddr,RegAddr,RecData,Length))
    {
        return 1;
    } 
    return 0;
}

////=============================================================================
////函数名称: u8 BQ769x2Init(void)
////输入参数: �?
////输出参数: �?
////功能描述: 
////注意事项: AFE 初始�?
////=============================================================================
//u8 BQ769x2Init(void)
//{
//  u8 Results =1;  
////	u16 ConfigData = 0;
//	//Set_Afe_Wake();								//Reserved, this is not used in present project. 
//    // 复位设备，使其恢复默认�?
//	//ResetBqDev();   
//    // 清除告警状�?
//	//ClearAlarmStatues();   
//     SwapCommMode();
////    EnterConfigUpdateNoCRC();   // 参数配置前进�?UPDATE_CONFIG   
//    Delay(1000);    
//	Results&=BqDev_SLEEP_DISABLE();    
//	Delay(10000);
//    Afe_OTP_Programming();
//   
////根据配置设置模拟前端
//// 配置Power Config

////	EnterConfigUpdate();   // 参数配置前进�?UPDATE_CONFIG          
////	ConfigData = 0x05DC;   // 使能DCHG为CMOS控制 
////	WriteAfeDataMemory(BQ769X2_DEV_ADDR, FuseMInVoltafe, ConfigData, 2);
////  Delay(10000);	
////  WriteAfeDataMemory(BQ769X2_DEV_ADDR, FuseMInTime, 0, 1);
////  Delay(10000);	
////  WriteAfeDataMemory(BQ769X2_DEV_ADDR, PF_A, 0x12, 1);
////    ExitConfigUpdate();
//  
////	ConfigData = 0x003C;   // 配置前端看门狗时间为60S 
////	WriteAfeDataMemory(BQ769X2_DEV_ADDR, HWD_RTS_DEL, ConfigData, 2);

////	Delay(10000);
//    //根据配置设置模拟前端
//    #ifdef SUPPOSE_CFG_AFE_PARA
////	Results&=Init_Write_AfePrt();  
//    #endif
//	Results&=AfeMosCtrl(eChgStatusCtrl);
//  
//    return Results;
//}

