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
#include "n32l40x.h"
#include "BSPFlash.h"

//=============================================================================================
//枚举
//=============================================================================================
typedef enum
{
		e_LoopFlash_Region_Source = 0,
		e_LoopFlash_Region_copy	= 1
}e_LoopFlash_Region;

//=============================================================================================
//宏定义
//=============================================================================================
#define 	LOOPFLASH_CHECKFLAG						((uint8_t)0xaa)

#define 	LOOPFLASH_SIZE								((uint16_t)0x800)					//循环写入内存空间大小
#define 	LOOPFLASH_START_ADDR					((uint32_t)0x800D000)			//循环写入起始地址
#define 	LOOPFLASH_END_ADDR						((uint32_t)((LOOPFLASH_START_ADDR + LOOPFLASH_SIZE) - 1))	//循环写入结束地址
#define 	LOOPFLASH_START_ADDR_COPY			((uint32_t)0x800D800)			//循环写入起始地址-拷贝
#define 	LOOPFLASH_END_ADDR_COPY				((uint32_t)((LOOPFLASH_START_ADDR_COPY + LOOPFLASH_SIZE) - 1))	//循环写入结束地址-拷贝

//=============================================================================================
//定义数据类型
//=============================================================================================
//循环存储结构体
typedef struct
{
		uint8_t Data[128];		//测试
}s_LoopFlashData;

//=========================不对外开===============================
#pragma pack(4)
typedef struct
{
		uint8_t head;
		s_LoopFlashData loopFlashData;
		uint16_t crc;
}s_LoopFlashHandle;
#pragma pack()


#define LOOPFALSH_DATA_SIZE 			((uint16_t)(sizeof(s_LoopFlashHandle)))	

#pragma pack(4)
typedef union
{
		uint8_t data[LOOPFALSH_DATA_SIZE];
		s_LoopFlashHandle loopFlashHandle;
}u_LoopFlashHandle;

#pragma pack()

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

//===========================================================================
//函数名称	: static uint16_t LoopFlash_Crc16Calc(uint8_t *data_arr, uint32_t data_len)
//输入参数	: data_arr: 指向需要验证的ModBus消息帧的指针
//					: data_len: 要效验的消息帧字节数，不包含效验码CRC
//输出参数	: UINT16: 效验码CRC	
//静态变量	: 
//功	能	: 计算LoopFlash中的crc计算
//注	意	:  
//===========================================================================
extern uint16_t LoopFlash_Crc16Calc(uint8_t *data_arr, uint32_t data_len);


#endif

//-----------------------------------------File END--------------------------------------------
