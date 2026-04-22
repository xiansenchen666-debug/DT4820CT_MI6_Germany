//======================================Copyright(c)===========================================
//                               欣动能源科技股份有限公司
//                                      产品研发部
//                                      软件部 
//--------------------------------------文件信息-----------------------------------------------
//文件名:  YiDongAppUpgrade.h
//创建人:  谢皓文
//时  间:  
//功  能:  Uart驱动，循环读取
//说  明:  
//=============================================================================================
#ifndef __YIDONGAPPUPGRADE_H__
#define __YIDONGAPPUPGRADE_H__
//=============================================================================================
//头文件
//=============================================================================================
#include "n32l40x.h"
#include "BSPFlash.h"

//=============================================================================================
//宏定义
//=============================================================================================

/*----------------------------YiDong上位机升级存储数据地址配置----------------------*/
#define BOOT_VERSION        (0x100)         /*Boot软件板本号*/
#define BOOT_TRANS_FLAG     (0x5AA5)        /*转发标志*/
#define BOOT_PRO_FLAG       (0x5AA5)        /*应用程序标志*/
#define BOOT_PRO_TRY_FLAG   (0x5AA5)        /*已经尝试的标志*/


//MOSBUS相关配置
#define PROTUES_TYPE                (0)         		//0Modbus协议
#define MODBUS_BOOTStart_ADDR       (33)    				//BOOT段烧录起始地址
#define MODBUS_BOOTSTATE_LEN        (9)
#define MODBUS_BOOTEnd_ADDR         (MODBUS_BOOTStart_ADDR + MODBUS_BOOTSTATE_LEN - 1)

#define MODBUS_CMD_ADDR             (MODBUS_BOOTStart_ADDR + MODBUS_BOOTSTATE_LEN)
#define MODBUS_CMD_LEN              (2)

#define MODBUS_LOAD_ADDR            (MODBUS_CMD_ADDR + MODBUS_CMD_LEN)
#define MODBUS_LOAD_LEN             (1028)

//数据BUF长度
#define ADDR_SELF    			0x6E        //UART2作为MODBUS通讯的从机地址

//功能码
#define READ_CODE    			0x03        //读指令     
#define WRITE_SINGLE_CODE		0x06        //单个写指令
#define WRITE_CODE   			0x10        //多个写指令



extern u8 buffer[FLASH_PAGE_SIZE] ;
extern uint16_t  ReBack_CalCrc[40];
//=============================================================================================
//定义数据类型
//=============================================================================================
typedef enum _BOOT_STATE_INFO
{
    e_PRO_TYPE     = 0,            //协议类型
    e_DEVICE_TYPE  = 1,            //设备类型
    e_DEVICE_NUM   = 2,            //设备号
    e_CHIP_TYPE    = 3,            //芯片类型
    e_SOFT_VERSION = 4,             //软件版本号
    e_BOOT_VERSION = 5,             //BOOT版本号
    e_CANLOAD_STATE = 6,            //烧录状态
    e_RUN_STATE     = 7,            //运行状态
    e_LOADING_NUM   = 8,            //正在烧写的段号
    e_LOAD_BUF_NUM  = 9           //数据段长度
}E_BOOT_STATE;

typedef enum _MCU_TYPE_
{
			e_FREESCALE_DZ60 = 0,       //芯片类型
			e_FREESCALE_XEQ512 = 1,
			e_COMTEX_TM4C129ENDPT = 2,
			e_STM32_BMS = 3,
      e_STM32_MASTER = 4,
}E_MCU_TYPE;

typedef enum _RUNMODEL_ENUM_
{
    e_TRANSMIT_MODEL = 0,    //转发模式
    e_CANLOAD_MODEL = 1,     //烧录模式
    e_PROGRAME_MODEL = 2,    //应用程序运行模式   
}E_RUNMODEL;

typedef enum _RUNMODEL_STATE_
{
    e_LOADTRANSMIT_STATE    = 0,            /*无应用程序转发状态*/
    e_PROTRANSMIT_STATE     = 1,            /*应用程序转发状态*/
    e_CANLOADREADY_OK       = 2,            /*烧录准备*/
    e_CANLOADREADY_FAIL     = 3,            /*烧录准备失败*/
   // e_CANLOADPRE_OK         = 4,            /*烧录就绪*/
    e_CANLOADTRANSMITING    = 5,            /*正在传输*/   
    e_CANLOADTRANSMIT_FAIL  = 6,            /*传输失败*/
 //   e_CANLOADTRANSMIT_OK    = 7,            /*传输成功*/
    e_CANLOADFLASH_FAIL     = 8,            /*烧录失败*/
    e_CANLOADFLASH_OK       = 9,             /*烧录成功*/
    e_PRORUN_STATE          = 10,           /*应用程序运行状态*/
}E_RUNMODEL_STATE;

typedef enum _MESSAGE_TYPE_
{
    e_Cmd_IntoTransmit      = 0xE0,                 /*进入转发模式*/
    e_Cmd_ExitTransmit      = 0xE1,                 /*退出转发模式*/
    e_Cmd_Reset             = 0xE2,                 /*请求复位*/
    e_Cmd_IntoLoad          = 0xE3,                 /*请求烧录*/
    e_Cmd_ExitLoad          = 0xE4,                 /*退出烧录*/
    e_Cmd_FinishLoad        = 0xE5,                 /*烧录完成*/
}E_MESSAGE_TYPE;

typedef enum _BOOT_FLAG_ADDR_               /*起始地址为0xD600*/
{
    e_BOOT_TRANSMIT_FLAG_ADDR = 6,          /*转发模志存放地址*/
    e_BOOT_CRC_ADDR = 8,                    /*应用程序CRC存放地址*/
    e_BOOT_PRO_FLAG_ADDR = 10,              /*应用程序标志*/
    e_BOOT_PRO_TRY_FLAG_ADDR = 12,          /*尝试运行标志*/
    e_BOOT_PRO_VERSION_ADDR = 14,           /*应用程序版本号*/ 
    e_BOOT_SOTE_VERION_ADDR = 16,           /*Boot软件版本号存储地址*/
    e_BOOT_NETECU_FLAG = 20,               /*设备号及设备类型标志存放地址*/
		e_BOOT_NET_ADDR = 22,                  /*设备类型存放地址*/
    e_BOOT_ECU_ADDR = 24,                  /*设备号存放地址*/

}E_BOOT_FLAG_ADDR;

//=============================================================================================
//声明全局变量
//=============================================================================================

//=============================================================================================
//函数声明
//=============================================================================================

//=======================================================================================
//函数名称	: void InitYiDongParameter(void)
//输入参数	: void  
//输出参数	: void
//静态变量	: void
//功	能	:     初始化Load烧录参数
//注	意	:  
//=======================================================================================
extern void InitYiDongParameter(void);

//=============================================================================================
//函数名称: u8 UartRxMsgDeal(void)
//输入参数: 
//输出参数: 
//返回值  : 
//功能描述: 串口接收信息处理
//注意事项: void
//=============================================================================================
extern u8 UartRxMsgDeal(void);

//=============================================================================================
//函数名称: u8 Is_APP_Ready(void)
//输入参数: 
//输出参数: 
//返回值  : 
//功能描述: 查询APP是否已经存在
//注意事项: void
//=============================================================================================
extern u8 Is_APP_Ready(void);

//=============================================================================================
//函数名称: u8 GetUpgradeFinshFlag(void)
//输入参数: 
//输出参数: 
//返回值  : true：升级完成。false：升级未完成
//功能描述: 返回升级完成标志
//注意事项: void
//=============================================================================================
extern u8 GetUpgradeFinshFlag(void);

//=============================================================================================
//函数名称: u8 GetYiDongsRestFlag(void)
//输入参数: 
//输出参数: 
//返回值  : 
//功能描述: 获取复位标志
//注意事项: void
//=============================================================================================
extern u8 GetYiDongsRestFlag(void);


#endif

//-----------------------------------------File END--------------------------------------------
