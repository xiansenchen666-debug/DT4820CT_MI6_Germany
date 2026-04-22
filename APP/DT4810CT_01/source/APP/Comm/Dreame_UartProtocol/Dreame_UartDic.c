//=============================================================================
//		            欣旺达电子股份有限公司
//                               研发中心三部			     
//-----------------------------------------------------------------------------
//文件名称: Meituan_UartDic.c
//文件标识:
//摘要    : 追觅-串口协议字典
//-----------------------------------------------------------------------------
//当前版本: V1.0
//作者    : 谢皓文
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
#include "CommonUart.h"
#include "Data.h"
#include "Dreame_UartData.h"
#include "Dreame_UartDic.h"
#include "Dreame_UartTrigfun.h"
#include "Calibrate.h"
#include "UserInfo.h"
#include "EigenValue_Get.h"
#include "UserSOE2.h"
//==============================================================================
//全局变量定义
//==============================================================================


//==============================================================================
//定义寄存器信息
//==============================================================================
static t_Regist Register40[] = 
{
		//属性			单个寄存器大小  寄存器地址				 			 寄存器长度            					写触发函数								  读触发函数
		{WRITEONLY, 1,							(u8*)(&tUserControl),    sizeof(tUserControl), 					Dreame_BasicControlHook, 	  (void *)(NULL)}
};

static t_Regist Register41[] = 
{
		//属性			单个寄存器大小  寄存器地址				 				寄存器长度            				写触发函数								  读触发函数
		{READONLY, 	1,							(u8*)(&tUserClock),       sizeof(tUserClock), 					(void *)(NULL), 					  (void *)(NULL)}
};

static t_Regist Register42[] = 
{
		//属性			单个寄存器大小  寄存器地址				 				寄存器长度            				写触发函数								  读触发函数
		{READONLY,  1,							(u8*)(&tUserSoftVersion), sizeof(tUserSoftVersion), 		(void *)(NULL), 					  (void *)(NULL)}
};

static t_Regist Register43[] = 
{
		//属性			单个寄存器大小  寄存器地址				 				寄存器长度            				写触发函数								  读触发函数
		{READONLY,  1,					(u8*)(&tUserHardVersion),    sizeof(tUserHardVersion),  		(void *)(NULL), 					 Dreame_PackDateOfManufTrigger}
};

static t_Regist Register44[] = 
{
		//属性			单个寄存器大小  寄存器地址				 				寄存器长度            				写触发函数								  读触发函数
		{READONLY,  1,					(u8*)(&tUserEssentialInfo),    sizeof(tUserEssentialInfo), 	(void *)(NULL), 					  (void *)(NULL)}
};

static t_Regist Register45[] = 
{
		//属性			单个寄存器大小  寄存器地址				 				寄存器长度            				写触发函数								  读触发函数
		{READONLY,  1,					(u8*)(&tUserDetailInfo), 			sizeof(tUserDetailInfo), 			(void *)(NULL), 					  (void *)(NULL)}
};

static t_Regist Register46[] = 
{
		//属性			单个寄存器大小  寄存器地址				 				寄存器长度            				写触发函数								  读触发函数
		{READONLY,  1,					(u8*)(gSerialNumber), 				18, 												(void *)(NULL), 					  (void *)(NULL)}
};

static t_Regist Register47[] = 
{
		//属性			单个寄存器大小  寄存器地址				 				寄存器长度            				写触发函数								  读触发函数
		{WRITEONLY,  1,					(u8*)(&tUserClock), 						sizeof(tUserClock), 					Dreame_ClockSet, 					  (void *)(NULL)}
};

static t_Regist Register48[] = 
{
		//属性			单个寄存器大小  寄存器地址				 				寄存器长度            				写触发函数								  读触发函数
		{READONLY,  1,					(u8*)(&gAllTestCRC32), 						sizeof(gAllTestCRC32), 			(void *)(NULL), 				Dreame_ReadAllCRC32}
};

static t_Regist Register49[] = 
{
		//属性			单个寄存器大小  寄存器地址				 				寄存器长度            				写触发函数								  读触发函数
		{READONLY,  1,					(u8*)(UserCellVolt), 									sizeof(UserCellVolt), 												(void *)(NULL), 					  (void *)(NULL)}
};

static t_Regist Register4A[] = 
{
		//属性			单个寄存器大小  寄存器地址				 				寄存器长度            				写触发函数								  读触发函数
		{READONLY,  1,					(u8*)(UserCellTemp), 									sizeof(UserCellTemp), 												(void *)(NULL), 					  (void *)(NULL)}
};

static t_Regist Register4B[] = 
{
		//属性			单个寄存器大小  寄存器地址				 			 寄存器长度            					写触发函数								  读触发函数
		{WRITEONLY,      1,				(u8*)(&tUserControlToShutdown),   sizeof(tUserControlToShutdown), 	Dreame_BasicControlHook, 	  (void *)(NULL)}
};

static t_Regist Register60[] = 
{
		//属性			单个寄存器大小  寄存器地址				 				寄存器长度            				写触发函数								  读触发函数
		{READONLY,  1,					(u8*)(&tUserDetailInfo2), 									sizeof(tUserDetailInfo2), 												(void *)(NULL), 					  (void *)(NULL)}
};
static t_Regist Register61[] = 
{
		//属性			单个寄存器大小  寄存器地址				 				寄存器长度            				写触发函数								  读触发函数
		{READONLY,  1,					(u8*)(&tUserExtremeTimeInfo), 									sizeof(tUserExtremeTimeInfo), 												(void *)(NULL), 					  (void *)(NULL)}
};
static t_Regist Register63[] = 
{
		//属性			单个寄存器大小  寄存器地址				 			 寄存器长度            					写触发函数								  读触发函数
		{WRITEONLY,      1,				(u8*)(&tUserControlClearHisInfo),   sizeof(tUserControlClearHisInfo), 	Dreame_HisInfoClearHook, 	  (void *)(NULL)}
};

static t_Regist Register80[] = 
{
    //属性			单个寄存器大小  寄存器地址				 				寄存器长度            				写触发函数								  读触发函数
    {READONLY,      1,              (u8*)(gUserEvtHead),            sizeof(tUserEvtHead.EvtNum),      (void *)(NULL),                     Dreame_ReadRecordHeadHook}
};
static t_Regist Register81[] = 
{
    //属性			单个寄存器大小  寄存器地址				 				寄存器长度            				写触发函数								  读触发函数
    {READWRITE,      1,              (u8*)(&tReadRecordDataIndex.IndexH),           sizeof(tReadRecordDataIndex),       Dreame_ReadRecordDataHook,          (void *)(NULL)}
};
//=============================================================================
//关联寄存器地址
//=============================================================================
static tRegistList  RegistList[] = 
{		
		{Register40, 0x40},
		{Register41, 0x41},
		{Register42, 0x42},
		{Register43, 0x43},
		{Register44, 0x44},
		{Register45, 0x45},
		{Register46, 0x46},
		{Register47, 0x47},
		{Register48, 0x48},
		{Register49, 0x49},
		{Register4A, 0x4A},
		{Register4B, 0x4B},
        {Register60, 0x60},
        {Register61, 0x61},
        {Register63, 0x63},
        {Register80, 0x80},
        {Register81, 0x81},
};

//==============================================================================
//静态函数定义
//==============================================================================

//==============================================================================
//接口函数定义
//==============================================================================

//=============================================================================
//函数名称: tRegistList* Dreame_RegistTable(u16 RegistAddr,u8* ErrorCode) 
//输入参数: RegistAddr 通信寄存器地址
//输出参数: ErrorCode 错误状态 VAILD_REGIST 表示寄存器存在 INVAILD_REGIST 表示寄存器不存在
//返回值  : tRegistList 寄存器数据结构
//功能描述: 美团通信寄存器索引表
//注意事项: 
//=============================================================================
tRegistList* Dreame_RegistTable(u8 RegistAddr,u8* ErrorCode)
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


//==============================================================================
//静态函数定义
//==============================================================================
