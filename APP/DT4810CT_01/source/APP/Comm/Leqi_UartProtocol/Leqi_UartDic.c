//=============================================================================
//				           浙江欣动能源科技有限公司
//                          产品研发部-软件部		     
//-----------------------------------------------------------------------------
/********************************************************************************
* @file    Leqi_UartDic.c
* @author  Benjamin Chen
* @brief   
******************************************************************************
* @attention
*
*
*******************************************************************************/
#include "Leqi_UartTrigFun.h"
#include "Leqi_UartDic.h"
#include "Leqi_UartData.h"
#include "CrcLib.h"
#include "UserInfo.h"
//==============================================================================
//定义寄存器信息
//==============================================================================
static t_Regist Register02[] = 
{
		//属性		单个寄存器大小		寄存器地址				 			 	寄存器长度            					写触发函数						读触发函数
		{READONLY, 		1,				(u8*)(&tUserCMD_02_UpVersion_Msg),    		sizeof(tUserCMD_02_UpVersion_Msg), 		(void *)(NULL), 	  (void *)(NULL)}
};
static t_Regist Register06[] = 
{
		//属性		单个寄存器大小		寄存器地址				 			 	寄存器长度            					写触发函数						读触发函数
		{READONLY, 		1,				(u8*)(&tUserCMD_06_ProtocolVersion_Msg),    sizeof(tUserCMD_06_ProtocolVersion_Msg),    (void *)(NULL), 	  (void *)(NULL)}
};
static t_Regist Register20[] = 
{
		//属性		单个寄存器大小		寄存器地址				 			 	寄存器长度            					写触发函数						读触发函数
		{READONLY, 		1,				(u8*)(&tUserCMD_20_Look_UTC_Time_Msg),    		sizeof(tUserCMD_20_Look_UTC_Time_Msg), 		(void *)(NULL), 	  (void *)(NULL)}
};
static t_Regist Register21[] = 
{
		//属性		单个寄存器大小		寄存器地址				 			 	寄存器长度            					写触发函数						读触发函数
		{READONLY, 		1,				(u8*)(&tUserCMD_21_Cali_UTC_Time_Msg),    		sizeof(tUserCMD_21_Cali_UTC_Time_Msg), 		(void *)(NULL), 	  (void *)(NULL)}
};
static t_Regist Register22[] = 
{
		//属性		单个寄存器大小		寄存器地址				 			 	寄存器长度            					写触发函数						读触发函数
		{READONLY, 		1,				(u8*)(&tUserCMD_22_BmsVersionData_Msg),    		sizeof(tUserCMD_22_BmsVersionData_Msg), 		(void *)(NULL), 	  (void *)(NULL)}
};
static t_Regist Register23[] = 
{
		//属性		单个寄存器大小		寄存器地址				 			 	寄存器长度            					写触发函数						读触发函数
		{READONLY, 		1,				(u8*)(&tUserCMD_23_BmsParameter_Msg),    		sizeof(tUserCMD_23_BmsParameter_Msg), 		(void *)(NULL), 	  (void *)(NULL)}
};
static t_Regist Register24[] = 
{
		//属性		单个寄存器大小		寄存器地址				 			 	寄存器长度            					写触发函数						读触发函数
		{READONLY, 		1,				(u8*)(&tUserCMD_24_BMS_SN_Msg),    		sizeof(tUserCMD_24_BMS_SN_Msg), 		(void *)(NULL), 	  (void *)(NULL)}
};
static t_Regist Register25[] = 
{
		//属性		单个寄存器大小		寄存器地址				 			 	寄存器长度            					写触发函数						读触发函数
		{READONLY, 		1,  (u8*)(&tUserCMD_25_BMS_ValueRest.ReturnValue), sizeof(tUserCMD_25_BMS_ValueRest.ReturnValue),(void *)(NULL), 	  EU_Value_Rest_Handle}
};
static t_Regist Register26[] = 
{
		//属性		单个寄存器大小		寄存器地址				 			 	寄存器长度            					写触发函数						读触发函数
		{READONLY, 		1,              (u8*)(&tUserCMD_26_BMS_CellVol.LqCellVol), sizeof(tUserCMD_26_BMS_CellVol.LqCellVol),(void *)(NULL), 	  (void *)(NULL)}
};
//=============================================================================
//关联寄存器地址
//=============================================================================
static tRegistList  RegistList[] = 
{		
	{Register02, 0x02}, 
    {Register06, 0x06}, 
    {Register20, 0x20},
    {Register21, 0x21},
    {Register22, 0x22},
    {Register23, 0x23},
    {Register24, 0x24},
    {Register25, 0x25},
    {Register26, 0x26},
};

//==============================================================================
//静态函数定义
//==============================================================================

//==============================================================================
//接口函数定义
//==============================================================================

//=============================================================================
//函数名称: tRegistList* LQ_RegistTable(u16 RegistAddr,u8* ErrorCode) 
//输入参数: RegistAddr 通信寄存器地址
//输出参数: ErrorCode 错误状态 VAILD_REGIST 表示寄存器存在 INVAILD_REGIST 表示寄存器不存在
//返回值  : tRegistList 寄存器数据结构
//功能描述: 美团通信寄存器索引表
//注意事项: 
//=============================================================================
tRegistList* LQ_RegistTable(u8 RegistAddr,u8* ErrorCode)
{
		u16 i;
		tRegistList* pRet = NULL;
	
		*ErrorCode = INVAILD_REGIST;	
	
		//查询寄存器列表中所有寄存器地址，当输入地址对应到某一寄存器时，则返回该寄存器地址
		for(i = 0; i < sizeof(RegistList)/sizeof(tRegistList); i++)
		{
				if(RegistAddr == RegistList[i].RegistNum)	
				{
						*ErrorCode = VAILD_REGIST;
						pRet = &RegistList[i];
						break;
				}
		}

		return pRet;	
}

