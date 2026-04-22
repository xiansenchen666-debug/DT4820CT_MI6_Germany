//=======================================Copyright(c)===========================================
//                               欣动能源科技股份有限公司
//                                      产品研发部
//                                      软件部
//--------------------------------------文件信息-----------------------------------------------
//文件名:  LoopFlashHandleModule.c
//创建人:  谢皓文
//时  间:
//功  能:  循环写入内存管理模块
//说  明:  为延长Flash使用寿命
//=============================================================================================
#ifndef __LOOPFLASHHANDLEMODULE_H__
#define __LOOPFLASHHANDLEMODULE_H__
//=============================================================================================
//头文件
//=============================================================================================
#include "BSPFlash.h"

//系统切换相关头文件
#include "n32l40x.h"
#include "SOC_Middleware.h"
#include "AFEManage.h"
#include "ChgIntervalHandle.h"
#include "Calibrate.h"										//历史次数记录
#include "Protect.h"
//引入存储结构体头文件

//=============================================================================================
//宏定义
//=============================================================================================
#define 	LOOPFLASH_CHECKFLAG						((uint8_t)0xaa)

//=============================================================================================
//定义数据类型
//=============================================================================================
 
//循环存储结构体
typedef struct
{
    tNVM_SOXType                    NVM_SOC;                              /*SOC存储数据*/
    t_ChgIntervalHandle				tChgInHandle;						                		/*充电时间间隔数据*/
    t_CalibrateInfoTypeDef		    tCalibrateInfoTypeDef;						      /*历史次数记录*/
    t_ErrorInfoTypeDef 				errorInfo;                                  /*错误掉电存储*/
//    t_EULawsInfoTypeDef             EULawsInfo;
} s_LoopFlashData;

////循环存储结构体
//typedef struct
//{
//    
//}s_EUL_LoopFlashData;

//=========================不对外开===============================
//=============================================================================================
//枚举
//=============================================================================================

//循环存储区域时区域选择枚举
typedef enum
{
    e_LoopFlash_Region_Source = 0,														/*源存储区域*/
    e_LoopFlash_Region_copy	= 1																/*拷贝存储区域*/
} e_LoopFlash_Region;

//=============================================================================================
//联合体
//=============================================================================================

//crc处理联合体
typedef union
{
    uint32_t	crcHandle;
    struct
    {
        uint32_t	reserve:16;
        uint32_t 	crc16:16;
    } bits;
} u_LoopFlashCRC;

//=============================================================================================
//结构体
//=============================================================================================

//循环存储处理结构体
#pragma pack(4)
typedef struct
{
    uint32_t 					head;																			/*存储校验头*/
    s_LoopFlashData 	loopFlashData;														/*需存储的数据封装*/
    u_LoopFlashCRC 		crc;																			/*存储crc校验*/
//    t_EULawsInfoTypeDef             EULawsInfo;
} s_LoopFlashHandle;
#pragma pack()

#define LOOPFALSH_DATA_SIZE 			((uint16_t)(sizeof(s_LoopFlashHandle)))			//循环存储处理结构体的长度define

//实际存储联合体
typedef union
{
    uint8_t data[LOOPFALSH_DATA_SIZE];												/*实际存储的数据byte*/
    s_LoopFlashHandle loopFlashHandle;												/*循环存储处理结构体*/
} u_LoopFlashHandle;



//----------------------------------------------------------------------------------------------------------------------------------
#pragma pack(1)
typedef struct
{
    u32 	hisDisEnergy;									/**/
    u32 	hisDisCapacity;										/**/
    u32		selfDiscRate;										/**/
    u32		extremeChrgTime;										/**/
    u32		extremeStore_SecSum;
    u16     userResetParaCount;                             /*客户用指令重置欧规相关参数的次数*/
    u16		crc16;
} t_EULawsInfoTypeDef;//新欧规增加参数
#pragma pack()
#pragma pack(4)
typedef struct
{
    uint32_t                head;                                           /*存储校验头*/
    t_EULawsInfoTypeDef     EULawsData;                                     /*需存储的数据封装*/
//    uint16_t 		        crc;                                            /*存储crc校验*/
    u_LoopFlashCRC 		crc;
} s_LoopFlashEUL;
#pragma pack()

#define LOOPFALSH_EUL_SIZE 			((uint8_t)(sizeof(s_LoopFlashEUL)))			//循环存储处理结构体的长度define
//实际存储联合体
typedef union
{
    uint8_t data[LOOPFALSH_EUL_SIZE];												/*实际存储的数据byte*/
    s_LoopFlashEUL  EULawsInfo;												/*循环存储处理结构体*/
} u_LoopFlashEUL;

//=============================================================================================
//声明全局变量
//=============================================================================================

//=============================================================================================
//函数声明
//=============================================================================================

//=============================================================================================
//函数名称: uint8_t LoopFlash_write(s_LoopFlashHandleData data)
//输入参数: s_LoopFlashHandleData data：需要循环写入的结构体
//输出参数: void
//返回值  : [uint8_t] true：写入成功；false：写入失败
//功能描述: 写入Flash，循环写入Flash方式，用于提高Flash寿命
//注意事项: void
//=============================================================================================
extern uint8_t LoopFlash_write(s_LoopFlashData data);

//=======================================================================================
//函数名称	: s_LoopFlashHandleData LoopFlash_read(uint8_t LoopFlash_read(s_LoopFlashHandleData * sLoopFlashData))
//输入参数	: void
//输出参数	: s_LoopFlashHandleData 读取循环写入的内存
//静态变量	: void
//返回值		：[u8] true：读取成功，false：读取失败
//功	能	: 读取最新存入的结构体
//注	意	:
//=======================================================================================
extern uint8_t LoopFlash_read(s_LoopFlashData * sLoopFlashData);
//extern uint8_t LoopFlash_read(s_LoopFlashHandle * sLoopFlashData);
extern uint8_t LoopFlash_writeEUL(t_EULawsInfoTypeDef data);
extern uint8_t LoopFlash_readEUL(t_EULawsInfoTypeDef * sLoopFlashData);
//===================================================================
//函数名称: u8 WriteInfoToFlash(t_ErrorInfoTypeDef tErrorInfoTypeDef)
//输入参数: t_ErrorInfoTypeDef* tErrorInfoTypeDef：数据错误存储结构体
//输出参数: void
//返回值  : TRUE：成功，FALSE：失败
//功能描述:	写Flash存储的保护项
//注意事项:
//===================================================================
extern u8 WriteInfoToFlash(void);

//===================================================================
//函数名称: u8 ReadInfoFromFlash(void)
//输入参数: t_ErrorInfoTypeDef* tErrorInfoTypeDef：数据错误存储结构体
//输出参数: void
//返回值  : TRUE：成功，FALSE：失败
//功能描述: 读Flash存储的保护项
//注意事项:
//===================================================================
extern void ReadInfoFromFlash(void);

//===================================================================
//函数名称: u8 ReadErrorInfoToFlash(t_ErrorInfoTypeDef* tErrorInfoTypeDef);
//输入参数: void
//输出参数: void
//返回值  : TRUE：成功，FALSE：失败
//功能描述: 读Flash存储的保护项
//注意事项:
//===================================================================
extern u8 ReadErrorInfoToFlash(void);

//===================================================================
//函数名称: u8 WriteErrorInfoToFlash(t_ErrorInfoTypeDef tErrorInfoTypeDef)
//输入参数: t_ErrorInfoTypeDef* tErrorInfoTypeDef：数据错误存储结构体
//输出参数: void
//返回值  : TRUE：成功，FALSE：失败
//功能描述:	写Flash存储的保护项
//注意事项:
//===================================================================
extern u8 WriteErrorInfoToFlash(void);

#endif

//-----------------------------------------File END--------------------------------------------
