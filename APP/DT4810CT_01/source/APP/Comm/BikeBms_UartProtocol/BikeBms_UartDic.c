//=============================================================================
//		            欣旺达电子股份有限公司
//                               研发中心三部			     
//-----------------------------------------------------------------------------
//文件名称: BikeBms_UartDic.c
//文件标识:
//摘要    : BikeBms串口协议字典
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
#include "CommonUart.h"
#include "BikeBms_UartData.h"
#include "BikeBms_UartDic.h"
#include "BikeBms_UartTrigfun.h"
#include "BSPFLASH.h"
#include "SOE2.h"
#include "AFEManage.h"
#include "EigenValue_Get.h"
#include "SOC_Interface.h"
#include "Calibrate.h"
#include "SSM.h"
#include "Data.h"
#include "OTPCFG.h"
#include "BSPExternFlash.h"
#include "UserSOE2.h"
//==============================================================================
//全局变量定义
//==============================================================================
const static u8 sAckData[2] = {0x55, 0xAA};
const static u8 sProtocolType[2] = {0x02, 0x01};
static u8 sSealCmd[2] = {0x11, 0x22};
u8 sResetCmd = 0;
u8 tempData = 0;
//==============================================================================
//定义寄存器信息
//==============================================================================
static t_Regist Register32[] = 
{
		//属性			单个寄存器大小  寄存器地址				 寄存器长度            写触发函数								  读触发函数
		{READWRITE, 1,							(u8*)&tSocPackGlobalPara.S32_gPackBSOC, sizeof(tSocPackGlobalPara.S32_gPackBSOC), BikeBms_WritePackBSOC,(void *)(NULL)}
};

static t_Regist Register33[] = 
{
		//属性			单个寄存器大小  寄存器地址				 寄存器长度            写触发函数								  读触发函数
		{READWRITE, 1,							(u8*)&tSocPackGlobalPara.U32_gHisSumCycNum, sizeof(tSocPackGlobalPara.U32_gHisSumCycNum), BikeBms_WriteHisSumCycNum,(void *)(NULL)}
};

static t_Regist Register34[] = 
{
		//属性			单个寄存器大小  寄存器地址				 寄存器长度            写触发函数								  读触发函数
		{READWRITE, 1,							(u8*)&tSocPackGlobalPara.U32_gPackHisChgCap, sizeof(tSocPackGlobalPara.U32_gPackHisChgCap), BikeBms_WritePackHisChgCap,(void *)(NULL)}
};

static t_Regist Register35[] = 
{
		//属性			单个寄存器大小  寄存器地址				 寄存器长度            写触发函数								  读触发函数
		{READWRITE, 1,							(u8*)&tSocPackGlobalPara.U32_gPackHisDisChgCap, sizeof(tSocPackGlobalPara.U32_gPackHisDisChgCap), BikeBms_WritePackHisDisChgCap,(void *)(NULL)}
};

static t_Regist Register36[] = 
{
		//属性			单个寄存器大小  寄存器地址				 寄存器长度            写触发函数								  读触发函数
		{READWRITE, 1,							(u8*)&tSocPackGlobalPara.U16_gSOH_FCC, sizeof(tSocPackGlobalPara.U16_gSOH_FCC), BikeBms_WriteSOH_FCC,(void *)(NULL)}
};

static t_Regist Register37[] = 
{
		//属性			单个寄存器大小  寄存器地址				 寄存器长度            写触发函数								  读触发函数
		{READWRITE, 1,							(u8*)&tSocPackGlobalPara.U8_gSOH_FCC_Coefficient, sizeof(tSocPackGlobalPara.U8_gSOH_FCC_Coefficient), BikeBms_WriteSOH_FCC_Coefficient,(void *)(NULL)}
};

static t_Regist Register38[] = 
{
		//属性			单个寄存器大小  寄存器地址				 寄存器长度            写触发函数								  读触发函数
		{READWRITE, 1,							(u8*)&tSocPackGlobalPara.U16_gPackTSOCDisp, sizeof(tSocPackGlobalPara.U16_gPackTSOCDisp), BikeBms_WritePackTSOCDisp,(void *)(NULL)}
};

//static t_Regist Register39[] = 
//{
//		//属性			单个寄存器大小  寄存器地址				 寄存器长度            写触发函数								  读触发函数
//		{READWRITE, 1,							(u8*)&tSocPackGlobalPara.U32_gPackHisChgEng, sizeof(tSocPackGlobalPara.U32_gPackHisChgEng), BikeBms_WritePackHisChgEng,(void *)(NULL)}
//};

//static t_Regist Register3A[] = 
//{
//		//属性			单个寄存器大小  寄存器地址				 寄存器长度            写触发函数								  读触发函数
//		{READWRITE, 1,							(u8*)&tSocPackGlobalPara.U32_gPackHisDisChgEng, sizeof(tSocPackGlobalPara.U32_gPackHisDisChgEng), BikeBms_WritePackHisDisChgEng,(void *)(NULL)}
//};

static t_Regist Register50[] = 
{
		//属性			单个寄存器大小  寄存器地址				 寄存器长度            写触发函数								  读触发函数
		{READONLY, 1,							(u8*)&sPackParaCfg, sizeof(sPackParaCfg), BikeBms_WritePackParaHook,(void *)(NULL)}
};

static t_Regist Register51[] = 
{
		{READONLY, 1,							(u8*)&sVoltParaCfg, sizeof(sVoltParaCfg), BikeBms_WriteVoltParaHook,(void *)(NULL)}
};

static t_Regist Register52[] = 
{
		{READONLY, 1,							(u8*)&sCurParaCfg, sizeof(sCurParaCfg), BikeBms_WriteCurParaHook,(void *)(NULL)}
};

static t_Regist Register53[] = 
{
		{READONLY, 1,							(u8*)&sTempParaCfg, sizeof(sTempParaCfg), BikeBms_WriteTempParaHook,(void *)(NULL)}
};

static t_Regist Register54[] = 
{
		{READONLY, 1,							(u8*)&sSOCParaCfg, sizeof(sSOCParaCfg), BikeBms_WriteSOCParaHook,(void *)(NULL)}
};

static t_Regist Register55[] = 
{
		{READWRITE, 1,							(u8*)gManuParaCfg, sizeof(gManuParaCfg), BikeBms_WriteManuParaHook,(void *)(NULL)}
};

static t_Regist Register60[] = 
{
		{WRITEONLY, 1,							(u8*)&gAccSmallRef, sizeof(gAccSmallRef), BikeBms_CalibrateZeroCurHook,(void *)(NULL)}
};

static t_Regist Register61[] = 
{
		{WRITEONLY, 1,							(u8*)&gAccSmallRef, sizeof(gAccSmallRef), BikeBms_CalibrateSmallCurHook,(void *)(NULL)}
};

static t_Regist Register62[] = 
{
		{WRITEONLY, 1,							(u8*)&gAccLargeRef, sizeof(gAccLargeRef), BikeBms_CalibrateLargeCurHook,(void *)(NULL)}
};

static t_Regist Register63[] = 
{
		{READWRITE, 1,							(u8*)&tTimeCurrent, sizeof(tTimeCurrent) - 1, BikeBms_CalibrateRTCHook, BikeBms_ReadRTCHook}
};

static t_Regist Register64[] = 
{
		{WRITEONLY, 1,							(u8*)&gTotalVoltRef, sizeof(gTotalVoltRef), BikeBms_CalibrateVoltHook,(void *)(NULL)}
};
static t_Regist Register65[] = 
{
		{WRITEONLY, 1,							(u8*)&gTempoffset, sizeof(gTempoffset), BikeBms_CalibrateTempHook,(void *)(NULL)}
};

static t_Regist Register70[] = 
{
		{READWRITE, 1,							(u8*)gSerialNumber, 30, BikeBms_WriteSerialNumberHook,(void *)(NULL)}
};

static t_Regist Register71[] = 
{
		{READONLY,  1,							(u8*)&gExternalVersion, sizeof(gExternalVersion), (void *)(NULL),(void *)(NULL)}
};

static t_Regist Register72[] = 
{
		{WRITEONLY, 1,							(u8*)&tEvtHead.EvtNum, sizeof(tEvtHead.EvtNum), BikeBms_ClrRecordHook,(void *)(NULL)}
};

static t_Regist Register73[] = 
{
		{READONLY,  1,							(u8*)&tEvtHead.EvtNum, sizeof(tEvtHead.EvtNum), (void *)(NULL),(void *)(NULL)}
};

static t_Regist Register74[] = 
{
		{READONLY,  1,							(u8*)&tWrtBuf, sizeof(tWrtBuf), (void *)(NULL),BikeBms_ReadFirstRecordHook}
};

static t_Regist Register75[] = 
{
		{READONLY,  1,							(u8*)&tWrtBuf, sizeof(tWrtBuf), (void *)(NULL),BikeBms_ReadOtherRecordHook}
};

static t_Regist Register7F[] = 
{
		{READONLY,  1,							(u8*)&gInternalVersion, sizeof(gInternalVersion), (void *)(NULL),(void *)(NULL)}
};

static t_Regist Register80[] = 
{
		{READONLY,  1,							(u8*)gVolt, sizeof(gVolt), (void *)(NULL),(void *)(NULL)}
};

static t_Regist Register81[] = 
{
		{READONLY,  1,							(u8*)gTemp, sizeof(gTemp), (void *)(NULL),(void *)(NULL)}
};

static t_Regist Register90[] = 
{
		{READONLY,  1,							(u8*)gPackData, sizeof(gPackData), (void *)(NULL),(void *)(NULL)}
};

static t_Regist Register91[] = 
{
		{READONLY,  1,							(u8*)gVoltData, sizeof(gVoltData), (void *)(NULL),(void *)(NULL)}
};

static t_Regist Register92[] = 
{
		{READONLY,  1,							(u8*)gCurData, sizeof(gCurData), (void *)(NULL),(void *)(NULL)}
};

static t_Regist Register93[] = 
{
		{READONLY,  1,							(u8*)gTempData, sizeof(gTempData), (void *)(NULL),(void *)(NULL)}
}; 

static t_Regist Register94[] = 
{
		{READONLY,  1,							(u8*)gSOCData, sizeof(gSOCData), (void *)(NULL),(void *)(NULL)}
};

static t_Regist Register95[] = 
{
		{READONLY,  1,							(u8*)&uSysInfo_SampleFlag, sizeof(uSysInfo_SampleFlag), (void *)(NULL),(void *)(NULL)} //前端通讯情况标志
};

static t_Regist RegisterA0[] = 
{
		{READONLY,  1,							(u8*)&gUserTestData, sizeof(gUserTestData), (void *)(NULL), BikeBms_ReadTestData}					//用户测试信息
};

static t_Regist RegisterA1[] = 
{
		{READONLY,  1,							(u8*)&tSocPackGlobalInfo, sizeof(tSocPackGlobalInfo), (void *)(NULL), (void *)(NULL)}		//SOC标定参数
};

static t_Regist RegisterA2[] = 
{
		{READONLY,  1,							(u8*)&tSocPackInputInfo, sizeof(u8)*21, (void *)(NULL), (void *)(NULL)}		//SOC输入参数1
};

static t_Regist RegisterA3[] = 
{
		{READONLY,  1,							(u8*)&tSocPackInputInfo.Mxx_delta_tsoc_Cyc, sizeof(u8)*22, (void *)(NULL), (void *)(NULL)}		//SOC输入参数2
};

static t_Regist RegisterA4[] = 
{
		{READONLY,  1,							(u8*)&tSocPackOutputInfo,  sizeof(u8)*23, (void *)(NULL), (void *)(NULL)}		//SOC输出参数
};

static t_Regist RegisterA5[] = 
{
		{READONLY,  1,							(u8*)(&tSocPackOutputInfo.Sxx_HisChgSumCap),   sizeof(u8)*24, (void *)(NULL), (void *)(NULL)}		//SOC输出参数
};

static t_Regist RegisterA6[] = 
{
		{READONLY,  1,							(u8*)(&tSocPackOutputInfo.Sxx_HisSumCycNum), sizeof(u8)*38, (void *)(NULL), (void *)(NULL)}		//SOC输出参数
};

static t_Regist RegisterB0[] = 
{
	   {WRITEONLY,  1,							(u8*)sSealCmd, sizeof(sSealCmd), (void *)(NULL), (void *)(NULL)}		//测试数据
};

static t_Regist RegisterB1[] = 
{
		{WRITEONLY,  1,							(u8*)sSealCmd, sizeof(sSealCmd), (void *)(NULL), (void *)(NULL)}		//测试数据
};

static t_Regist RegisterC0[] = 
{
		{WRITEONLY, 1,							(u8*)(&gHistoryChgCount), 2, UserHisChgCount_ConfigHook,(void *)(NULL)}
};

static t_Regist RegisterC1[] = 
{
		{WRITEONLY, 1,							(u8*)(&gHistoryUVCount), 2, UserHisUVCount_ConfigHook,(void *)(NULL)}
};

static t_Regist RegisterC2[] = 
{
		{WRITEONLY, 1,							(u8*)(&gHistorySCCount), 2, UserHisSCCount_ConfigHook,(void *)(NULL)}
};

static t_Regist RegisterC3[] = 
{
		{WRITEONLY, 1,							(u8*)(&gHistoryTempMax), 2, UserHisTempMax_ConfigHook,(void *)(NULL)}
};

static t_Regist RegisterE6[] = 
{
		{READONLY,  1,							(u8*)sAckData, sizeof(sAckData), (void *)(NULL),(void *)(NULL)}
};

static t_Regist RegisterE7[] = 
{
		{READONLY,  1,							(u8*)sProtocolType, sizeof(sProtocolType), (void *)(NULL),(void *)(NULL)}
};

static t_Regist RegisterE8[] = 
{
		{WRITEONLY, 1, 							(u8*)(&gFactoryResetFlag), sizeof(gFactoryResetFlag), (void *)(NULL), (void*)(NULL)}
};

static t_Regist RegisterE9[] = 
{
		{READONLY, 1, 							(u8*)(&gBootTestCRC32), sizeof(gBootTestCRC32), (void *)(NULL), BikeBms_ReadBootCRC32}
};

static t_Regist RegisterEA[] = 
{
		{WRITEONLY, 1, 							(u8*)(&gOrderWorkToShutdown), sizeof(gOrderWorkToShutdown), (void *)(NULL), (void *)(NULL)}
};
static t_Regist RegisterEB[] = 
{
		{READONLY, 1, 							(u8*)(&OTPCompleted), sizeof(OTPCompleted), (void *)(NULL), (void *)(NULL)}
};
static t_Regist RegisterEC[] = 
{
		{READONLY, 1, 							(u8*)(&GD25QStatus), sizeof(GD25QStatus), (void *)(NULL), (void *)(NULL)}
};

static t_Regist RegisterED[] = 
{
		{WRITEONLY, 1, 							(u8*)(&sResetCmd), sizeof(sResetCmd), BikeBms_WriteResetHook, (void *)(NULL)}
};

static t_Regist RegisterEF[] = 
{
		{WRITEONLY, 1, 							(u8*)(&gOrderWorkToSleep), sizeof(gOrderWorkToSleep), (void *)(NULL), (void *)(NULL)}
};
static t_Regist RegisterF0[] = 
{
		{READONLY, 1, 							(u8*)&gInternalRecognition, sizeof(gInternalRecognition), (void *)(NULL), (void *)(NULL)}
};
static t_Regist RegisterF1[] = 
{
		{READONLY, 1, 							(u8*)(&gAllTestCRC16), sizeof(gAllTestCRC16), (void *)(NULL), (void *)(NULL)}
};
//=============================================================================
//关联寄存器地址
//=============================================================================
static tRegistList  RegistList[] = 
{		
		{Register32, 0x32},
		{Register33, 0x33},
		{Register34, 0x34},
		{Register35, 0x35},
		{Register36, 0x36},
		{Register37, 0x37},
		{Register38, 0x38},
//		{Register39, 0x39},
//		{Register3A, 0x3A},		
		
		{Register50, 0x50},
		{Register51, 0x51},
		{Register52, 0x52},
		{Register53, 0x53},
		{Register54, 0x54},
		{Register55, 0x55},

		{Register60, 0x60},
		{Register61, 0x61},
		{Register62, 0x62},
		{Register63, 0x63},
		{Register64, 0x64},
        {Register65, 0x65},
		{Register70, 0x70},
		{Register71, 0x71},
		{Register72, 0x72},
		{Register73, 0x73},
		{Register74, 0x74},
		{Register75, 0x75},
		{Register7F, 0x7F},

		{Register80, 0x80},
		{Register81, 0x81},
		
		{Register90, 0x90},
		{Register91, 0x91},
		{Register92, 0x92},
		{Register93, 0x93},
		{Register94, 0x94},
		{Register95, 0x95},
		
		{RegisterA0, 0xA0},
		{RegisterA1, 0xA1},
		{RegisterA2, 0xA2},
		{RegisterA3, 0xA3},
		{RegisterA4, 0xA4},
		{RegisterA5, 0xA5},
		{RegisterA6, 0xA6},
		
		{RegisterB0, 0xB0},
		{RegisterB1, 0xB1},
		
		{RegisterC0, 0xC0},
		{RegisterC1, 0xC1},
		{RegisterC2, 0xC2},
		{RegisterC3, 0xC3},
		
		{RegisterE6, 0xE6},
		{RegisterE7, 0xE7},
		{RegisterE8, 0xE8},
		{RegisterE9, 0xE9},
		{RegisterEA, 0xEA},
        {RegisterEB, 0xEB},
        {RegisterEC, 0xEC},
        {RegisterED, 0xED},
        {RegisterEF, 0xEF},
		{RegisterF0, 0xF0},
        {RegisterF1, 0xF1},
};

//==============================================================================
//静态函数定义
//==============================================================================

//==============================================================================
//接口函数定义
//==============================================================================

//=============================================================================
//函数名称: tRegistList* BikeBms_RegistTable(u16 RegistAddr,u8* ErrorCode) 
//输入参数: RegistAddr 通信寄存器地址
//输出参数: ErrorCode 错误状态 VAILD_REGIST 表示寄存器存在 INVAILD_REGIST 表示寄存器不存在
//返回值  : tRegistList 寄存器数据结构
//功能描述: 电动自行车BMS通信寄存器索引表
//注意事项: 
//=============================================================================
tRegistList* BikeBms_RegistTable(u16 RegistAddr,u8* ErrorCode) 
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
