//=============================================================================
//		            欣旺达电子股份有限公司
//                               研发中心三部			     
//-----------------------------------------------------------------------------
//文件名称: Modbus_UartDic.c
//文件标识:
//摘要    : Modbus串口协议字典
//-----------------------------------------------------------------------------
//当前版本: V1.0
//作者    : 谢仲羿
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
#include "Modbus_UartData.h"
#include "Modbus_UartDic.h"
#include "Modbus_UartTrigfun.h"

#include "UartLoadApp.h"
//==============================================================================
//全局变量定义
//==============================================================================
static t_Regist Register_LoadAppRead[] = 
{
		{READONLY,  2,(u8*)gFlashLoadData, BOOT_READ_END_ADDR - BOOT_READ_START_ADDR + 1, (void *)(NULL),(void *)(NULL)}
};

static t_Regist Register_LoadAppCmd[] = 
{
		{WRITEONLY, 2,(u8*)(gFlashLoadData + (BOOT_CMD_START_ADDR - BOOT_READ_START_ADDR)), BOOT_CMD_END_ADDR - BOOT_CMD_START_ADDR + 1, Modbus_WriteLoadAppHook,(void *)(NULL)}
};

//=============================================================================
//关联寄存器地址
//=============================================================================
static tRegistList  RegistList[] = 
{		
		{Register_LoadAppRead, BOOT_READ_START_ADDR},
		{Register_LoadAppCmd, BOOT_CMD_START_ADDR},
};

//==============================================================================
//静态函数定义
//==============================================================================

//==============================================================================
//接口函数定义
//==============================================================================
//=============================================================================
//函数名称: tRegistList* Modbus_RegistTable(u16 RegistAddr,u8* ErrorCode) 
//输入参数: RegistAddr 通信寄存器地址
//输出参数: ErrorCode 错误状态 VAILD_REGIST 表示寄存器存在 INVAILD_REGIST 表示寄存器不存在
//返回值  : tRegistList 寄存器数据结构
//功能描述: MODBUS通信寄存器索引表
//注意事项: 
//=============================================================================
tRegistList* Modbus_RegistTable(u16 RegistAddr,u8* ErrorCode) 
{
		u16 i;
		tRegistList* pRet = NULL;
	
		*ErrorCode = INVAILD_REGIST;	
	
		//查询寄存器列表中所有寄存器地址，当输入地址在某一寄存器范围内，则返回该寄存器首地址
		for(i = 0; i < sizeof(RegistList)/sizeof(tRegistList); i++)
		{
				if(RegistAddr >= RegistList[i].RegistNum 	
					&& RegistAddr < RegistList[i].RegistNum + RegistList[i].pRegist->RegMaxLen)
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
