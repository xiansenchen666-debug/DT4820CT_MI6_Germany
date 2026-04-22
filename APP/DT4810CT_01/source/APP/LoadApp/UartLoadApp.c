//=======================================Copyright(c)====================================
// 											欣旺达电子股份有限公司
//											研发三部软件小组
//												软件部 
//-------------------------------------------------文件信息------------------------------
//文件名		: mcg.c 
//创建人		: 易行云
//创建日期		:  
//描	述		: MCG模块驱动
//-----------------------------------------------当前版本修订----------------------------
//修改人		:
//版	本		: 
//修改日期		:
//描	述		:
//=======================================================================================

//=======================================================================================
//头文件
//=======================================================================================
#include "CommonHead.h"
#include "BSPFlash.h"
#include "UartLoadApp.h"
#include "BSPRTC.h"
#include "BSPDriver.h"

//=======================================================================================
//宏参数设定
//=======================================================================================

//=======================================================================================
//全局变量定义
//=======================================================================================
u16 gFlashLoadData[e_UARTLOAD_BUF_NUM] = {0};

//=======================================================================================
//静态函数声明
//=======================================================================================
//=======================================================================================
//接口函数定义
//=======================================================================================
//=======================================================================================
//函数名称	: void BootloaderInit(void)
//输入参数	: void  
//输出参数	: void
//静态变量	: void
//功	能	: 初始化CAN烧录参数
//注	意	:  
//=======================================================================================
void BootloaderInit(void)
{
    gFlashLoadData[e_DEVICE_TYPE] = 0xfe;
    gFlashLoadData[e_DEVICE_NUM] = 0xfe;

    gFlashLoadData[e_RUN_STATE] = e_PROGRAME_MODEL;
    gFlashLoadData[e_CANLOAD_STATE] = e_PRORUN_STATE;
    gFlashLoadData[e_SOFT_VERSION] = PRO_VERSION;
    gFlashLoadData[e_BOOT_VERSION] = PRO_BOOT_VERSION;  
}

//=======================================================================================
//函数名称	: void ResetSoftByUpdateCommand(void)
//输入参数	: void
//输出参数	: void
//静态变量	: void
//功	能	: 复位设备
//注	意	:  放在时间任务中进行轮询
//=======================================================================================
void ResetSoftByUpdateCommand(void)
{
    if(gFlashLoadData[e_USER_COMMAND] == e_Cmd_IntoTransmit && gFlashLoadData[e_FLASH_SECTION_NUM] == BOOT_TRANS_FLAG)
    {
        FlashErasePage(FLASH_APP_CHECK);
        ResetPro();
    }
    else if(gFlashLoadData[e_USER_COMMAND] == e_Cmd_Reset && gFlashLoadData[e_FLASH_SECTION_NUM] == BOOT_TRANS_FLAG)
    {
        ResetPro();    
    }
}

//=======================================================================================
//函数名称	: u16* flashUpdateByModbus(u8 fncCode, u8 sciNum, u16 address, u16 data)
//输入参数	: fncCode:功能码 sciNum:串口号 address:地址 data:数据
//输出参数	: void
//静态变量	: void
//功	能	: 接收处理
//注	意	:  
//=======================================================================================
u16* flashUpdateByModbus(u8 fncCode, u8 sciNum, u16 address, u16 data)
{
    u16 *temp = (void *)0;
    u16  arrayIndex = 0;
    
    (void)sciNum;
    (void)data;
    
    switch(fncCode)
    {
        case 0x03:
            if(address >= BOOT_READ_START_ADDR && address <= BOOT_READ_END_ADDR)
            {
                arrayIndex = address - BOOT_READ_START_ADDR;    
                temp = &gFlashLoadData[arrayIndex];  
            }
            break;

        case 0x06:
        case 0x10:
            if(address >= BOOT_CMD_START_ADDR && address <= BOOT_CMD_END_ADDR)
            {
                arrayIndex = address - BOOT_READ_START_ADDR;
                temp = &gFlashLoadData[arrayIndex];
            }
            break;
			
        default:
            break;
    }
    
    ResetSoftByUpdateCommand();

    return (temp);    
}

//=======================================================================================
//函数名称	: static void ResetPro(void)
//输入参数	: void
//输出参数	: void
//静态变量	: void
//功	能	: 软件复位
//注	意	:  
//=======================================================================================
void ResetPro(void)
{  	 
		//RTCAlarmWakeUp(1);			//先进入待机模式，清除寄存器和SRAM值
		//HAL_PWR_EnterSTANDBYMode();
		NVIC_SystemReset(); 
		while(1);
}




//========================================FILE END=======================================
