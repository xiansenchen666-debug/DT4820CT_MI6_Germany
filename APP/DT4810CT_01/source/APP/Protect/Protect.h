//==============================================================================
//			                 欣旺达电子股份有限公司
//                               研发中心软件部
//------------------------------------------------------------------------------
//文件名称: Protect.c
//文件标识:
//摘要    : 告警保护策略
//------------------------------------------------------------------------------
//当前版本: V1.0
//作者    : ni.tianyi
//完成日期:
//------------------------------------------------------------------------------
//取代版本:
//原作者  :
//完成日期:
//==============================================================================

//==============================================================================
//包含的头文件
//==============================================================================
#ifndef _PROTECT_H_
#define _PROTECT_H_
#include "CommonHead.h"
#include "general.h"

#pragma pack(1)
extern u8 gClearErrorFlag;

typedef struct
{
    u8 	prtCellInvalid;						        /*电芯失效保护*/
    u16 crc16;										/*CRC16*/
} t_ErrorInfoTypeDef;

//前端保护标志
typedef union
{
    u16 PrtAFE;
    struct
    {
        u16 	hAfePrtCUV		    :1;//AFE欠压保护
        u16 	hAfePrtCOV			:1;//AFE过压保护
        u16 	hAfePrtOCC			:1;//AFE充电过流保护
        u16 	hAfePrtOCD3			:1;//AFE放电过流1保护
        u16 	hAfePrtOCD2			:1;//AFE放电过流2保护
        u16 	hAfePrtSCD			:1;//AFE短路保护
        u16 	hAfePrtUTC			:1;//AFE低温禁充电保护
        u16 	hAfePrtUTD			:1;//AFE低温禁放电保护
        u16 	hAfePrtOTC			:1;//AFE高温禁充电保护
        u16 	hAfePrtOTD			:1;//AFE高温禁放电保护
        u16 	hAfePrtOTMOS		:1;//AFEMOS高温保护
        u16    rsvd			    :5;//预留
    } PrtAfe_Bits;
} AFE_Prt_Flag;
#pragma pack()
extern AFE_Prt_Flag	 AfeHPrt_Sta;
//AE前端保护
#define	 HAfePrtCUV					AfeHPrt_Sta.PrtAfe_Bits.hAfePrtCUV
#define	 HAfePrtCOV					AfeHPrt_Sta.PrtAfe_Bits.hAfePrtCOV
#define	 HAfePrtOCC					AfeHPrt_Sta.PrtAfe_Bits.hAfePrtOCC
#define	 HAfePrtOCD3				AfeHPrt_Sta.PrtAfe_Bits.hAfePrtOCD3
#define	 HAfePrtOCD2				AfeHPrt_Sta.PrtAfe_Bits.hAfePrtOCD2
#define	 HAfePrtSCD					AfeHPrt_Sta.PrtAfe_Bits.hAfePrtSCD
#define	 HAfePrtUTC					AfeHPrt_Sta.PrtAfe_Bits.hAfePrtUTC
#define	 HAfePrtUTD					AfeHPrt_Sta.PrtAfe_Bits.hAfePrtUTD
#define	 HAfePrtOTC					AfeHPrt_Sta.PrtAfe_Bits.hAfePrtOTC
#define	 HAfePrtOTD					AfeHPrt_Sta.PrtAfe_Bits.hAfePrtOTD
#define	 HAfePrtOTMOS				AfeHPrt_Sta.PrtAfe_Bits.hAfePrtOTMOS


#define CUR_MOS_INVALID             1000 		// 1A
#define DELAY_DISC_MOS_INVAL        300			//((u16)10 * 60) 放电MOS失效延时时间//单位s
#define DELAY_CHG_MOS_INVAL   	    300			//((u16)10 * 60) 充电MOS失效延时时间//单位s
#define DELAY_CELL_DISCONNECT_PRT	100
#define DELAY_CELL_DISCONNECT_RLS	50

//#define CELL_DISCONNECT_LOW			1500
//#define CELL_DISCONNECT_HIGH		4500
#define VOLT_STOP_NOBALANCE			3100 //亿纬电芯专用


extern void AFR_Err_Task(void);

extern void Soft_Warn_Task(void);
extern void Soft_Protect_Task(void);
extern void Soft_Fault_Task(void);
extern void Hard_Protect_Get_Task(void);
//===================================================================
//函数名称: void InvalidAlarmProtect(void)
//输入参数: void
//输出参数: void
//功能描述: 放电过流保护清除
//注意事项:
//===================================================================
void ClearOverCur(void);


#endif
