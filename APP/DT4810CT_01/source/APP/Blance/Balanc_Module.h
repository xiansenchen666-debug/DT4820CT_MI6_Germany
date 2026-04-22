#ifndef __BALANC_MODULE_H
#define __BALANC_MODULE_H

#include "general.h"

//均衡参数设置
// <<< Use Configuration Wizard in Context Menu >>>\n

//<h>均衡寄存器配置
		 // <o>前端级联个数
				#define		AFE_NUM		1 
		// <o>采样通道数
				#define		SAMP_CHANNEL	10
		// <e>前端为BQ769X2 
		#define 	AFE_BQ769X2 		1
		
#if(AFE_BQ769X2)
				// <o> 均衡方式选择
				// <i> BalanceType :  允许休眠均衡
				// <01U => MCU控制的充电均衡_MCU控制
				// <04U => 允许休眠均衡_MCU控制
				// <08U => 禁止休眠均衡_MCU控制
				// <14U => 允许休眠均衡_自主均衡
				#define BALANC_TYPE		1

				// <o>电芯低温停止均衡阈值(负温度值(-20) = 256+实际负温度(-20))
						#define	CELL_LT_STOPBLA			236     /*正数就填正数,负数就填(256-零下温度) 例:20℃就填20 , -20℃ 就填 256 -20 =236*/
				// <o>电芯高温停止均衡阈值
						#define	CELL_HT_STOPBLA			60
				// <o>芯片高温停止均衡阈值
						#define	INTERNAL_HT_STOPBLA		70
				// <o>均衡定时器(S)
						// <i> 定时器溢出,均衡停止,发送均衡子命令刷新
						#define	BALANC_TIMER		23
                // <o>均衡最多通道        
                        #define BALANC_NUM          3
				/*********************************BQ76942均衡寄存器定义********************/
				#define SET_BLA_CFG			    0x9335			//均衡方式配置
				#define	SET_BLA_CELL_LT			0x9336			//均衡电芯低温停止
				#define	SET_BLA_CELL_HT			0x9337			//均衡电芯高温停止
				#define	SET_BLA_INTER_HT		0x9338			//均衡内部高温停止
				#define	SET_BLA_TIMER			0x9339			//均衡定时器
                #define	SET_BLA_NUM			    0x933A			//均衡定时器
				#define	CB_ACTIVE_CELLS			0x0083
				#define	CB_SET_LVL				0x0084
				/**************************************************************************/
#endif
		//</e>	

		//<e> 前端为BQ769X0 
		#define 	AFE_BQ769X0 		0
#if(AFE_BQ769X0)		
				/*********************************BQ76942均衡寄存器定义********************/
				#define ADDR_BQ769X0			0x08				// BQ769X0设备地址
				#define CELLBAL1      			0x01				// 均衡寄存器
				/**************************************************************************/
#endif		
		//</e>	
						
//</h>

//<h>均衡参数设置

		// <o> 是否允许静置均衡
		// <i> gAllowRelaxBalanc : 允许静置均衡
		// <00U => 允许静置均衡
		// <01U => 仅充电均衡
				#define ONLY_CHGBAL		1
		// <o>均衡开启最低电压(mV)
				#define		BLA_STR_MINCELLV	3800 
		// <o>均衡开启压差(mV)
				#define		BLA_STR_DIFCELLV	50
		// <o>均衡停止压差(mV)
				#define		BLA_END_DIFCELLV	30		
//</h>


// <<< end of configuration section >>>

//#define AFE_BALANCE_PASSIVE_FUNC //AFE被动均衡


extern const u16 gBqConnect[AFE_NUM];  //BQ769X0电压采集通道连接方式
//extern u16 SleepBalChan; //静置休眠时要用到的均衡通道参数


u8 BalancInit(void);
u8 SleepMode_BalancCfg(void);
void BQ_VoltBalance( void );
u8 Stop_VoltBalance(void);


#endif
