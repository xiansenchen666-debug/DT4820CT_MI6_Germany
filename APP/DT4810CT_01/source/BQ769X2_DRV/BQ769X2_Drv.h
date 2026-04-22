//======================================Copyright(c)===========================================
//                                      欣旺达电子股份有限公司
//                                      欣动一部
//                                      软件部 
//--------------------------------------文件信息-----------------------------------------------
//文件名:  
//创建人:  
//时  间:  
//功  能: 驱动模块
//说  明:  
//=============================================================================================

//=============================================================================================
#ifndef _BQ769X2_H
#define _BQ769X2_H
#include "CommonHead.h"

#define  	BQ769X2_DEV_ADDR     0x08

typedef enum	//充电器信号状态
{
		eIdleStatus = 0,	    //空闲
		eChgStatusCtrl = 1,		//充电
		eDisStatusCtrl = 2,		//放电
		eChrgDisStatusMaxNum
}eChrgerDisChrgTypeDef;



#define  PCHG_NUM            (0x03)
#define  CHG_NUM             (0x02)
#define  PDSG_NUM            (0x01)
#define  DSG_NUM             (0x00)

#define  BALSTOP_COMMAND         (0x0000)
#define  BAL_DISABLED            (0x00)
#define  BAL_ENABLED             (0x03)
/* Subcommands Table  */
#define  DEVICE_NUMBER    	 	 0x0001  		//  2个字节     只读
#define  FW_VERSION      	 	 0x0002  		//  6个字节     只读
#define  HW_VERSION      	 	 0x0003  		//  2个字节     只读
#define  IROM_SIG      	 		 0x0004  		//  2个字节     只读
#define  STATIC_CFG_SIG      	 0x0005  		//  2个字节     只读
#define  PREV_MACWRITE      	 0x0007  		//  2个字节     只读
#define  DROM_SIG      	 		 0x0009  		//  2个字节     只读
#define  SECURITY_KEYS      	 0x0035  		//  8个字节     可读可写
#define  PF_STATUS      	 	 0x0053  		//  5个字节     只读
#define  MANUFACTURING_STATUS    0x0057  		//  2个字节     只读
#define  MANU_DATA      	 	 0x0070  		//  32个字节    可读可写
#define  DASTATUS1      	 	 0x0071 		//  32个字节    只读
#define  DASTATUS2      	 	 0x0072 		//  32个字节    只读
#define  DASTATUS3      	 	 0x0073 		//  32个字节    只读
#define  DASTATUS4      	 	 0x0074 		//  32个字节    只读
#define  DASTATUS5      	     0x0075  		//  32个字节    只读
#define  DASTATUS6      	     0x0076  		//  16个字节    只读
#define  CUV_SNAPSHOT      	     0x0080  		//  32个字节    只读
#define  COV_SNAPSHOT      	     0x0081  		//  32个字节    只读
#define  CB_ACTIVE_CELL      	 0x0083  		//  1个字节     可读可写
#define  CB_SET_LVL      	     0x0084  		//  2个字节     只写
#define  CBSTATUS1      	     0x0085  		//  2个字节     只读
#define  CBSTATUS2      	     0x0086  		//  32个字节    只读
#define  CBSTATUS3      	     0x0087  		//  32个字节    只读
#define  FET_CONTROL      	     0x0097  		//  1个字节     只写
#define  REG12_CONTROL      	 0x0098  		//  1个字节     只写
#define  OTP_WR_CHECK      	     0x00a0  		//  3个字节     只读
#define  OTP_WRITE      	     0x00a1  		//  3个字节     只读
#define  READ_CAL1      	     0xf081  		//  12个字节    只读

/* Command-only Subcommands Table  */
#define  EXIT_DEEPSLEEP    	 	 0x000E        	// Exit DEEPSLEEP mode.
#define  DEEPSLEEP    	 	 	 0x000F    		// Enter DEEPSLEEP mode. Must be sent twice in a row within 4s to take effect.
#define  SHUTDOWN     		 	 0x0010    		// Start SHUTDOWN sequence. Must be sent twice in a row within 4s to take effect if sealed. If sent twice while unsealed, the shutdown delays are skipped.
#define  RESET      		 	 0x0012    		// Resets the device.
#define  PDSGTEST      	 	     0x001C    		// In FET Test mode, toggle the PCHG FET enable.
#define  FUSE_TOGGLE     	     0x001D    		// Toggle FUSE state.
#define  PCHGTEST                0x001E    		// In FET Test mode, toggle the PCHG FET enable.
#define  CHGTEST          	     0x001F    		// In FET Test mode, toggle the CHG FET enable.
#define  DSGTEST          	     0x0020    		// In FET Test mode, toggle the DSG FET enable.
#define  FET_ENABLE              0x0022   		// Toggle FET_EN in Manufacturing Status. FET_EN = 0 means FET Test Mode. FET_EN = 1 means Firmware FET Control.
#define  PF_ENABLE         	     0x0024   		// Toggle PF_EN in Manufacturing Status.
#define  PF_RESET                0x0029    		// Clear PF status.
#define  SEAL          		     0x0030    		// Places the device in SEALED mode.
#define  RESET_PASSQ    	     0x0082  		// 
#define  SET_CFGUPDATE     	     0x0090  		// Enters CONFIG_UPDATE mode.  
#define  EXIT_CFGUPDATE   	     0x0092  		// Exits CONFIG_UPDATE mode. This also clears the Battery Status()[POR] and Battery Status()[WD] bits.
#define  DSG_PDSG_OFF    	     0x0093  		// 
#define  CHG_PCHG_OFF      	     0x0094  		// 
#define  ALL_FETS_OFF            0x0095  		// 
#define  ALL_FETS_ON      	     0x0096  		// 
#define  FET_CONTROL      	     0x0097  		// 
#define  SLEEP_ENABLE            0x0099  		// 
#define  SLEEP_DISABLE           0x009A  		// 
#define  OCDL_RECOVER            0x009B  		// 
#define  SCDL_RECOVER            0x009C  		// 
#define  LOAD_DETECT_ON          0x009E
#define  LOAD_DETECT_OFF         0x009F
#define  DCHG_LOW                0x2807  		// 
#define  DCHG_HIGH               0x2817  		// 
#define  FuseMInVoltafe          0x9231          //最小烧保险丝电压
#define  FuseMInTime             0x9233          //最小烧时间


/* Data Memory Settings  */
#define  POWER_CONFIG         0x9234 			// 转换速度配置 
#define  REG12_CONFIG    	    0x9236          // 配置REG1 输出电压
#define  REG0_CONFIG    	    0x9237    		// 配置REG0 输出电压
#define  HWD_REG_OPTION	         0x9238	        // 看门狗触发后REG电源状态
#define  COMM_TYPE			     0x9239	        // 通讯类型配置	
#define  I2C_ADDR			        0x923A	        // IIC通讯地址
#define  CFETOFF_CONFIG         0x92FA    		// 配置CFETOFF 引脚功能
#define  DFETOFF_CONFIG         0x92FB    		// 配置DFETOFF 引脚功能
#define  ALERT_CONFIG      	    0x92FC    		// 配置ALERT 引脚功能
#define  TS1_CONFIG     	    0x92FD    		// 配置TS1 引脚功能
#define  TS2_CONFIG             0x92FE    		// 配置TS2 引脚功能
#define  TS3_CONFIG             0x92FF    		// 配置TS3 引脚功能
#define  HDQ_CONFIG             0x9300    		// 配置HDQ 引脚功能
#define  DCHG_CONFIG            0x9301   		// 配置DCHG 引脚功能
#define  DDSG_CONFIG            0x9302   		// 配置DDSG 引脚功能
#define  DA_CONFIG              0x9303    		// 配置DA 引脚功能
#define  VCELL_MODE             0x9304    		// 配置单串电芯未连接是否保护
#define  CC3_SAMPLES            0x9307
#define  FET_OPTION             0x9308    		// 配置单串电芯未连接是否保护
#define  DCURRENT_THRESHOLD     0x9310          // 放电电流阈值
#define  CCURRENT_THRESHOLD     0x9312          // 充电电流阈值
#define  BALANCING_CONFIG       0x9335          // 充电电流阈值
#define  PROTECTION_CONFIG      0x925F  		// 
#define  EN_PROTECTION_A        0x9261  		// 配置是否使能保护寄存器A
#define  EN_PROTECTION_B        0x9262  		// 配置是否使能保护寄存器B  
#define  EN_PROTECTION_C        0x9263  		// 配置是否使能保护寄存器C 
#define  DEF_ALARM_MASK         0x926D  		// 配置默认告警屏蔽寄存器
#define  SF_ALERT_MASK_A        0x926F  		// 
#define  PF_ALERT_MASK_A        0x92C4  		// 
#define  PF_A                   0x92C0      // A寄存器永久故障
#define  SWAP_COMM_MODE         0x29BC  		// 

//=============================================================================
//函数名称: u8 AfeWriteDirectCommand(u8 DevAddr, u8 CmdAddr, u16 CmdData, u8 DataLen) 
//输入参数: DevAddr:设备地址 CmdAddr：命令地址   CmdData：要写入数据   DataLen：数据长度
//（调用前要先查看数据手册看下总共几个字节）
//输出参数: TRUE/FALSE
//功能描述: 发送直接命令控制设备（只写）
//注意事项: 只适用于Direct Command中命令
//=============================================================================
u8 AfeWriteDirectCommand(u8 DevAddr, u8 CmdAddr, u16 CmdData, u8 DataLen);
//=============================================================================
//函数名称: u8 AfeReadDirectCommand(u8 DevAddr, u8 CmdAddr, u8 *RXBuffer, u8 DataLen)
//输入参数: DevAddr:设备地址 CmdAddr：命令地址   *RXBuffer：要写入数据   DataLen：数据长度
//输出参数: TRUE/FALSE
//功能描述: 发送直接命令 操作BQ769x2
//注意事项: 
//=============================================================================
u8 AfeReadDirectCommand(u8 DevAddr, u8 CmdAddr, u8 *RXBuffer, u8 DataLen);
//=============================================================================
//函数名称: u8 WriteAfeDataMemory(u8 DevAddr, u16 CmdAddr, u16 CmdData, u8 DataLen)
//输入参数: DevAddr：设备地址 CmdAddr：命令地址   CmdData：命令数据   DataLen：数据长度
//输出参数: 无
//功能描述: 配置参数
//注意事项: CmdAddr范围为0x9180~0x923F     CmdData：对寄存按位配置   DataLen取值一般为1或2
//=============================================================================
u8 WriteAfeDataMemory(u8 DevAddr, u16 CmdAddr, u16 CmdData, u8 DataLen);
//=============================================================================
//函数名称: u8 ReadAfeDataMemory(u8 DevAddr, u16 CmdAddr, u16 *RXBuffer, u8 RxLen)
//输入参数: DevAddr：设备地址 CmdAddr：命令地址   *RXBuffer：读到的数据   RxLen：数据长度
//（调用前要先查看数据手册看下总共几个字节）
//输出参数: 无
//功能描述: 发送子命令控制设备（只读）
//注意事项: 只适用于Subcommands Table（0x0001~....）中命令
//=============================================================================
u8 ReadAfeDataMemory(u8 DevAddr, u16 CmdAddr, u16 *CmdData, u8 RxLen);    
//=============================================================================
//函数名称: u8 AfeReadSubcommands_Table(u8 DevAddr, u16 CmdAddr, u8 *RXBuffer, u8 RxLen)
//输入参数: DevAddr：设备地址 CmdAddr：命令地址   *RXBuffer：读到的数据   RxLen：数据长度
//（调用前要先查看数据手册看下总共几个字节）
//输出参数: 无
//功能描述: 发送子命令控制设备（只读）
//注意事项: 只适用于Subcommands Table（0x0001~....）中命令
//=============================================================================
u8 AfeReadSubcommands_Table(u8 DevAddr, u16 CmdAddr, u8 *RXBuffer, u8 RxLen);
//=============================================================================
//函数名称: u8 AfeCommand_onlySubcommandsTable(u16 CmdAddr)
//输入参数: CmdAddr：命令地址   CmdData：命令数据   数据长度：DataLen
//输出参数: 无
//功能描述: 发送子命令控制设备（只写）
//注意事项: 只适用于Command-only Subcommands Table（0x000E~0x7C40）中命令
//=============================================================================
u8 AfeCommand_onlySubcommandsTable(u16 CmdAddr);

//=============================================================================
//函数名称: u8 BQ769X2_WriteRegisterNoCRC(u8 Channal, u8 DeviceAddr, u16 RegAddr, u16 CfgData, u8 Length)
//输入参数: DeviceAddr:设备地址，RegAddr寄存器地址, *CfgData需要配置成的值，Length配置的长度
//输出参数: 写入结果(TRUE成功 FALSE失败)
//功能描述: 写B1769X2寄存器值(不带CRC)
//注意事项: 
//=============================================================================
u8 BQ769X2_WriteRegisterNoCRC(u8 Channal, u8 DeviceAddr, u16 RegAddr, u16 CfgData, u8 Length);

//=============================================================================
//函数名称: u8 EnterConfigUpdateNoCRC(void)
//输入参数: void
//输出参数: 无
//功能描述: 进入CONFIG_UPDATE模式
//注意事项: 配置参数前要先进入CONFIG_UPDATE模式（Command 0x0090）
//=============================================================================
u8 EnterConfigUpdateNoCRC(void);

//=============================================================================
//函数名称: void EnterConfigUpdate(void)
//输入参数: void
//输出参数: 无
//功能描述: 进入CONFIG_UPDATE模式
//注意事项: 配置参数前要先进入CONFIG_UPDATE模式（Command 0x0090）
//=============================================================================
u8 EnterConfigUpdate(void);

//=============================================================================
//函数名称: u8 ExitConfigUpdateNoCRC(void)
//输入参数: void
//输出参数: 无
//功能描述: 退出CONFIG_UPDATE模式
//注意事项: 配置完成要退出CONFIG_UPDATE模式（Command 0x0092）
//=============================================================================
u8 ExitConfigUpdateNoCRC(void);

//=============================================================================
//函数名称: void ExitConfigUpdate(void)
//输入参数: void
//输出参数: 无
//功能描述: 退出CONFIG_UPDATE模式
//注意事项: 配置完成要退出CONFIG_UPDATE模式（Command 0x0092）
//=============================================================================
u8 ExitConfigUpdate(void);

//=============================================================================
//函数名称: u8 SwapCommMode(void)
//输入参数: void
//输出参数: 无
//功能描述: 退出CONFIG_UPDATE模式
//注意事项: 配置完成要退出CONFIG_UPDATE模式（Command 0x0092）
//=============================================================================
u8 SwapCommMode(void);
	
//=============================================================================
//函数名称: u8 CheckCommMode(void)
//输入参数: void
//输出参数: 无
//功能描述: Check检测是否还可以烧写
//注意事项: 配置完成要退出CONFIG_UPDATE模式（Command 0x00A0）
//=============================================================================
u8 CheckCommMode(void);

//=============================================================================
//函数名称: u8 ResetBqDev(void)
//输入参数: void
//输出参数: 无
//功能描述: 复位前端设备
//注意事项: 复位设备后，配置恢复默认值
//=============================================================================
u8 ResetBqDev(void);

//=============================================================================
//函数名称: u8 BqDev_Enter_DEEPSLEEP(void)
//输入参数: void
//输出参数: 无
//功能描述: 
//注意事项: 进入深度休眠
//=============================================================================
u8 BqDev_Enter_DEEPSLEEP(void);
    
//=============================================================================
//函数名称: u8 BqDev_SLEEP_ENABLE(void)
//输入参数: void
//输出参数: 无
//功能描述: 
//注意事项: 使能休眠
//=============================================================================
u8 BqDev_SLEEP_ENABLE(void);

//=============================================================================
//函数名称: u8 BqDev_SLEEP_DISABLE(void)
//输入参数: void
//输出参数: 无
//功能描述: 
//注意事项: 失能休眠
//=============================================================================
u8 BqDev_SLEEP_DISABLE(void);

//=============================================================================
//函数名称: u8 ClearAlarmStatues(void)
//输入参数: void
//输出参数: 无
//功能描述: 清除告警状态
//注意事项: 
//=============================================================================
u8 ClearAlarmStatues(void);
//=============================================================================
//函数名称: u8 BQ769x2_MosDrvActive(void)
//输入参数: 无
//输出参数: 无
//功能描述: 
//注意事项: AFE 初始化
//=============================================================================
extern u8 BQ769x2_MosDrvActive(void);
//=============================================================================
//函数名称: u8 AfeMosCtrl(eChrgerDisChrgTypeDef ChgStaCtrl)
//输入参数: void
//输出参数: 无
//功能描述: MOS控制
//注意事项: 
//=============================================================================
u8 AfeMosCtrl(eChrgerDisChrgTypeDef ChgStaCtrl);

////=============================================================================
////函数名称: u8 BQ769x2Init(void)
////输入参数: 无
////输出参数: 无
////功能描述: 
////注意事项: AFE 初始化
////=============================================================================
//u8 BQ769x2Init(void);

//=============================================================================
//函数名称: u8 BQ769X2_ReadDevNum(u16 *DevNumber)
//输入参数: *Current：电流值 单位mA（可配置）
//输出参数: 采样结果（TRUE/FALSE）
//功能描述: 
//注意事项: 读设备号（0x0001指令）
//=============================================================================
u8 BQ769X2_ReadDevNum(u16 *DevNumber);

//=============================================================================
//函数名称: u8 BQ769X2_WriteRegister_32BYTE(u8 Channal, u8 DeviceAddr, u16 RegAddr, u8 *CfgData, u8 Length)
//输入参数: DeviceAddr:设备地址，RegAddr寄存器地址, *CfgData需要配置成的值，Length配置的长度
//输出参数: 写入结果(TRUE成功 FALSE失败)
//功能描述: 写BQ769X2寄存器值(不带CRC)
//注意事项: 
//=============================================================================
u8 BQ769X2_WriteRegister_32BYTE(u8 Channal, u8 DeviceAddr, u16 RegAddr, u8 *CfgData, u8 Length);


#endif
