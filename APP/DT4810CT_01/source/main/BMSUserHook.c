//=============================================================================
//				           浙江欣动能源科技有限公司
//                          产品研发部-软件部		     
//-----------------------------------------------------------------------------
/********************************************************************************
* @file    BMSUserHook.c
* @author  Benjamin Chen
* @brief   
******************************************************************************
* @attention
*
*
*******************************************************************************/
//=============================================================================================
//包含头文件
//=============================================================================================
#include "CommonHead.h"
#include "BSPUart.h"
#include "BSPPWR.h"
#include "UartLoadApp.h"
#include "AFEManage.h"
#include "OTPCfg.h"
#include "EigenValue_Get.h"
#include "SSM.h"
#include "Data.h"
#include "SystemCtrl.h"
#include "SOC_Middleware.h"
#include "UserInfo.h"
#include "LoopFlashHandleModule.h"
#include "SOP_charger.h"
#include "SOE2.h"
#include "BSPExternFlash.h"
#include "AFEManage.h"
#include "CrcLib.h"
#include "SOP_charger.h"
#include "Record.h"
//=============================================================================================
//函数名称: void BeforeMainInit_Hook(void)
//输入参数: void 
//输出参数: void 
//函数功能: 最初进行的初始化
//注意事项: 此函数放在程序最前面 
//=============================================================================================
void BeforeMainInit_Hook(void)
{
    SampleInfoInit();
    BootloaderInit();
}

//=============================================================================================
//函数名称: void AfterMainInit_Hook(void)
//输入参数: void 
//输出参数: void 
//函数功能: Main初始化后进行的初始化
//注意事项: 此函数放在main程序初始化结束位置
//=============================================================================================
void AfterMainInit_Hook(void)
{    
    /*默认参数初始化*/
    DefaultParaInit();  
    /*GD25Flash测试验证正常*/
    GD25Q_Init();   
    //履历事件读取与初始化，存储外部Flash
//    SOP_initialize();
    UpdataRtctimeFromFlash();
    SOEModuleInit(); 
    ParameterOffset();                  
    /*loop的Flash的读取*/
    ReadInfoFromFlash();   
    /*SN参数的配置*/
    ParaConfigure();
    /*客户协议参数初始化*/
    UserInfoInit(); 
    /*OTP参数是否正确*/
    Afe_OTP_Programming(); 
    BqGainCalibration();
    Init_Afe_Work(); 
    /*SOP初始化*/
    SOP_charger_initialize();
    /*复位检测功能*/
    SSM_CheckSoftRestToSetFlag();
    /*固件CRC*/
    ReadAllCRC16();
}

