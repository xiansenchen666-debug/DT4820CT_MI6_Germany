//======================================Copyright(c)===========================================
//                               欣动能源科技股份有限公司
//                                      产品研发部
//                                      软件部 
//--------------------------------------文件信息-----------------------------------------------
//文件名:  BSPFlash.h
//创建人:  谢皓文
//时  间:  
//功  能:  FLASH驱动模块
//说  明:  控制FLASH的读取写入操作
//=============================================================================================
#ifndef __DE_POWER_BSPFALSH_H__
#define __DE_POWER_BSPFALSH_H__

//=============================================================================================
//包含头文件
//=============================================================================================
#include "n32l40x.h"
#include "n32l40x_flash.h"
//=============================================================================================
//宏参数设定
//=============================================================================================

//MCU FLASH 信息
#define 	FLASH_PAGE_NUM									 ((uint8_t)64)													/*flash块数目(1块2KB大小) 请根据芯片实际FLASH配置*/
#define  	FLASH_PAGE_SIZE       		                    ((uint16_t)0x800)											/*页大小*/
#define 	FLASH_ADDR_START					 			 ((uint32_t)0x8000000) 									/*FLASH起始地址*/
#define 	FLASH_ADDR_END									 ((uint32_t)0x801FFFF)									/*FLASH结束地址*/
//BOOT区域定义
#define 	FLASH_BOOT_ADDR_START					 	 	 ((uint32_t)0x8000000)               									/*BOOT起始地址*/ 
#define 	FLASH_BOOT_SIZE									 ((uint16_t)0x3000)																		/*BOOT大小*/
#define 	FLASH_BOOT_ADDR_END						 	 	 ((uint32_t)(FLASH_BOOT_ADDR_START + FLASH_BOOT_SIZE))	/*BOOT结束地址*/

//APP区域定义
#define  	FLASH_APP_ADDR_START          	 				 ((uint32_t)0x8003000)            											/*APP起始地址*/ 
#define 	FLASH_APP_SIZE									 ((uint32_t)0x19800)																		/*APP大小*/
#define 	FLASH_APP_ADDR_END							 	 ((uint32_t)(FLASH_APP_ADDR_START + FLASH_APP_SIZE))		/*APP结束地址*/
#define  	FLASH_APP_PAGE_NUM           		 			 ((uint8_t)28)

//升级包的限制
#define  FLASH_APP_MAX_SIZE				 (102)					//单位：KB 


//外部Flash擦除扇区大小
#define  	EXFLASH_PAGE_SIZE       		       ((uint16_t)0x1000)											/*页大小*/
//校验APP区域
#define  	FLASH_APP_ADDR_CHECK 	         	 ((uint32_t)0x801D800)			/*APP校验地址*/	

#define     FLASH_APP_ADDR_FAU_OTP				 ((uint32_t)0x801E800)          	
//SOC_LoopData及备份区域
#define 	LOOPFLASH_SIZE						 ((uint16_t)0x800)				//循环写入内存空间大小
#define 	LOOPFLASH_START_ADDR				 ((uint32_t)0x801F000)			//循环写入起始地址
#define 	LOOPFLASH_END_ADDR					 ((uint32_t)((LOOPFLASH_START_ADDR + LOOPFLASH_SIZE) - 1))	//循环写入结束地址
#define 	LOOPFLASH_START_ADDR_COPY			 ((uint32_t)0x801F800)			//循环写入起始地址-拷贝
#define 	LOOPFLASH_END_ADDR_COPY				 ((uint32_t)((LOOPFLASH_START_ADDR_COPY + LOOPFLASH_SIZE) - 1))	//循环写入结束地址-拷贝

//EUL_LoopData及备份区域
#define 	LOOPFLASH_EUL_SIZE						 ((uint16_t)0x800)				//循环写入内存空间大小
#define 	LOOPFLASH_EUL_START_ADDR				 ((uint32_t)0x801C800)			//循环写入起始地址
#define 	LOOPFLASH_EUL_END_ADDR					 ((uint32_t)((LOOPFLASH_EUL_START_ADDR + LOOPFLASH_EUL_SIZE) - 1))	//循环写入结束地址
#define 	LOOPFLASH_EUL_START_ADDR_COPY			 ((uint32_t)0x801D000)			//循环写入起始地址-拷贝
#define 	LOOPFLASH_EUL_END_ADDR_COPY				 ((uint32_t)((LOOPFLASH_EUL_START_ADDR_COPY + LOOPFLASH_EUL_SIZE) - 1))	//循环写入结束地址-拷贝
//=============================================================================================
//定义数据类型
//=============================================================================================

//=============================================================================================
//声明接口函数
//=============================================================================================
//=================================================================================================
//函数名称  : uint8_t FlashInit(void)
//输入参数  : void
//输出参数  : void
//返回值 		: true:初始化成功。false：初始化失败
//函数功能  : 初始化FLASH驱动模块
//注意事项	:
//=================================================================================================
extern uint8_t FlashInit(void);

//=================================================================================================
//函数名称  : uint8_t FlashErasePage(uint32_t addr);
//输入参数  : uint32_t addr 页起始地址
//输出参数  : void
//返回值		：true:成功 true:失败
//函数功能  : 擦除FLASH页，从传入的地址addr按页擦除
//注意事项  : 擦除按页擦除
//=================================================================================================
extern uint8_t FlashErasePage(u32 addr);

//=======================================================================================
//函数名称：uint8_t BSP_FlashErase(uint32_t addr, uint16_t size)
//输入参数：uint32_t addr	页起始地址
//					uint8_t	 size  页大小
//输出参数：void
//返回值	：true：成功 	false：失败
//功能描述：void
//注	意：
//=======================================================================================
extern uint8_t FlashErase(uint32_t addr, uint16_t size);

//=======================================================================================
//函数名称：u8 FlashWriteSection(uint32_t addr, uint8_t* pData, uint16_t len);
//输入参数：uint32_t addr	需要写入的地址		
//					uint8_t* pData	需要写入的内容(缓冲) 		
//					uint16_t len	需要写入的内容大小
//输出参数：void
//返回值：true:成功 false:失败
//功能描述：flash写操作
//注意事项:	写入的len必须为2的倍数
//=======================================================================================
extern uint8_t FlashWriteSection(uint32_t addr, uint8_t* pData, uint16_t len);

//=======================================================================================
//函数名称：uint8_t FlashReadbyte(uint32_t addr)
//输入参数：uint32_t addr:读取地址  
//输出参数：对应地址的1byte数据
//函数功能：Flash连续读出1byte数据
//注意事项：void
//=======================================================================================
extern uint8_t FlashReadbyte(uint32_t addr);

//=======================================================================================
//函数名称：uint8_t FlashReadSection(uint32_t addr, uint8_t* pData, uint16_t len)
//输入参数：uint32_t addr:读取地址  
//					uint8_t *pData:读出的数据指针 
//					uint16_t len:读取数据的个数
//输出参数：对应地址的字数据
//函数功能：Flash连续读出数据
//注意事项：void
//=======================================================================================
extern uint8_t FlashReadSection(uint32_t addr, uint8_t* pData, uint16_t len);

//=======================================================================================
//函数名称：uint8_t FlashAddrCopy(uint32_t srcAddr, uint32_t destAddr, uint16_t len)
//输入参数：uint32_t srcAddr：拷贝的源地址
//					uint32_t destAddr：拷贝的目的地址
//					uint16_t len：需要拷贝的长度
//输出参数：void
//返回值	：[uint8_t] true：拷贝成功，false：拷贝失败
//函数功能：从源地址拷贝内容到目的地址
//注意事项：void
//=======================================================================================
extern uint8_t FlashAddrCopy(uint32_t srcAddr, uint32_t destAddr, uint16_t len);
 
 
#endif		//end of __DE_POWER_BSPFALSH_H__

