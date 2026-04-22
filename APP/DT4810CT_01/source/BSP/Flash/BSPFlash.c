//======================================Copyright(c)===========================================
//                               欣动能源科技股份有限公司
//                                      产品研发部
//                                      软件部 
//--------------------------------------文件信息-----------------------------------------------
//文件名:  BSPFlash.c
//创建人:  谢皓文
//时  间:  
//功  能:  FLASH驱动模块
//说  明:  控制FLASH的读取写入操作
//=============================================================================================

//=============================================================================================
//包含头文件
//=============================================================================================
#include <math.h>
#include "BSPFlash.h"

//=============================================================================================
//定义全局变量
//=============================================================================================

//=============================================================================================
//声明静态函数
//=============================================================================================

//=================================================================================================
// 函数定义
//=================================================================================================
//=================================================================================================
//函数名称  : u8 FlashInit(void)
//输入参数  : void
//输出参数  : void
//返回值 		: true:初始化成功。false：初始化失败
//函数功能  : 初始化FLASH驱动模块
//注意事项	:
//=================================================================================================
u8 FlashInit(void)
{
    /* Configures the Internal High Speed oscillator */
    if(FLASH_HSICLOCK_DISABLE == FLASH_ClockInit())
    {
				return false;
    }	
		return true;
}

//=================================================================================================
//函数名称  : u8 FlashErasePage(u32 addr);
//输入参数  : u32 addr 页起始地址
//输出参数  : void
//返回值		：true:成功 true:失败
//函数功能  : 擦除FLASH页，从传入的地址addr按页擦除
//注意事项  : 擦除按页擦除
//=================================================================================================
u8 FlashErasePage(u32 addr)
{	
		/*----------------错误检测-------------------*/
		if(	 (addr % FLASH_PAGE_SIZE) != 0			//	 必须为页的倍数
			|| (addr >= FLASH_ADDR_END	|| addr < FLASH_APP_ADDR_START))		//限制APP的起始区域与结束区域	
		{
        return false;
    }
	
		/*----------------擦除一页FLASH操作-------------------*/
    FLASH_Unlock();			//解锁FALSH

		/*擦除*/
    if (FLASH_COMPL != FLASH_EraseOnePage(addr))
    {
				return false;
    }
		
		FLASH_Lock();				//锁定FALSH
		
		return true;
}

//=======================================================================================
//函数名称：u8 FlashErase(u32 addr, u8 size)
//输入参数：u32 addr	页起始地址
//					u8	 size  页大小
//输出参数：void
//返回值	：true：成功 	false：失败
//功能描述：void
//注	意：
//=======================================================================================
u8 FlashErase(u32 addr, u16 size)
{	
		u16 i = 0;

		/*----------------循环擦除-------------------*/
		for(i = 0;i < size;i++)
		{
				if(false == FlashErasePage(addr))
				{
						return false;
				}
				addr += FLASH_PAGE_SIZE;
		}

		return true;
}

//=======================================================================================
//函数名称：u8 FlashWriteSection(u32 addr, u8* pData, u8 len);
//输入参数：u32 addr	需要写入的地址		
//					u8* pData	需要写入的内容(缓冲) 		
//					u8 len	需要写入的内容大小
//输出参数：void
//返回值：true:成功 false:失败
//功能描述：flash写操作
//注意事项:	写入的len必须为2的倍数
//=======================================================================================
u8 FlashWriteSection(u32 addr, u8* pData, u16 len)
{
    u32 flashWord = 0;															//写入的1字节
    u32 operationAddr = 0;															//操作写入的地址
		u8	 writeFlashReult = 0;														//写FLASH的返回值
		u8  result = false;																//返回值
    u16 i = 0;																					

		/*---------------------错误检测------------------------*/
		/*写入数据错误检测*/
    if(	 (0 != (addr % FLASH_PAGE_SIZE))			//地址不为页的倍数
			|| (pData == (void *)0)									//写入数据无效
			|| (len == 0 || len > FLASH_PAGE_SIZE || (len % 4) != 0) 				//长度为0，或长度不为2的倍数，或长度不为页长
			|| (addr + len) >= FLASH_ADDR_END || (addr < FLASH_APP_ADDR_START))	        //写入APP的起始区域与结束区域非法
    {
        return false;
    }
		
		/*擦除*/
    if(false == FlashErasePage(addr))
    {
        return false;
    }

		/*---------------------处理参数-----------------------*/
    operationAddr = addr;
		
		/*---------------------循环写入FLASH----------------------*/
    FLASH_Unlock();			//解锁FALSH
		
    for(i = 0; i < len; i += 4)
    {
				/*装填写FLASH内容*/
        flashWord = pData[i+3];
        flashWord = (flashWord << 8) + pData[i + 2];
				flashWord = (flashWord << 8) + pData[i + 1];
				flashWord = (flashWord << 8) + pData[i];
			
				/*写FLASH*/
				writeFlashReult = FLASH_ProgramWord(operationAddr, flashWord);
									
				/*返回值处理*/
        if (FLASH_COMPL == writeFlashReult)			//写入成功
				{
						operationAddr = operationAddr + sizeof(flashWord);
						result = true;
				}
				else
				{
						result = false;
						break;
				}
    }
		
		FLASH_Lock();				//锁定FALSH

		return result;
}

//=======================================================================================
//函数名称：u8 FlashReadbyte(u32 addr)
//输入参数：addr:读取地址  
//输出参数：对应地址的1byte数据
//函数功能：Flash连续读出1byte数据
//注意事项：void
//=======================================================================================
u8 FlashReadbyte(u32 addr)
{
		uint8_t data = *((__IO u8*)(addr));
		return data;
}

//=======================================================================================
//函数名称：u8 FlashReadSection(u32 addr, u8* pData, u16 len)
//输入参数：addr:读取地址  
//					*pData:读出的数据指针 
//					len:读取数据的个数
//输出参数：对应地址的字数据
//函数功能：Flash连续读出数据
//注意事项：void
//=======================================================================================
u8 FlashReadSection(u32 addr, u8* pData, u16 len)
{
    u16 i = 0;
		
    for(i = 0; i < len; i++)
    {
				/* 直接读取地址内的值 */
        pData[i] = *((__IO u8*)(addr + i));
    }

    return true;
}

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
uint8_t FlashAddrCopy(uint32_t srcAddr, uint32_t destAddr, uint16_t len)
{
		uint32_t flashWord = 0;
		uint8_t	 writeFlashReult = 0;														//写FLASH的返回值
		uint32_t i = 0;
		uint32_t operationAddr = 0;
		uint8_t result = 0;	
	
		//---------------错误检测----------------------------
    if((len == 0 || len > FLASH_PAGE_SIZE || (len % 4) != 0) 				//长度为0，或长度不为2的倍数，或长度不为页长
			|| (destAddr + len) >= FLASH_ADDR_END || (destAddr < FLASH_APP_ADDR_START))	        //写入APP的起始区域与结束区域非法
    {
        return false;
    }
		
		if(srcAddr == destAddr)				//源地址 == 目的地址，被认为无意义
		{
				return true;
		}
		
		if(false == FlashErase(destAddr, ceil(len/FLASH_PAGE_SIZE)))
		{
				return false;
		}
		
		//---------------初始化数据----------------------------
    operationAddr = destAddr;

		//-------------写入目的地址--------------------
    FLASH_Unlock();			//解锁FALSH
		
    for(i = 0; i < len; i += 4)
    {
        /*装填写FLASH内容*/
        flashWord = FlashReadbyte(srcAddr + i + 3);
        flashWord = (flashWord << 8) + FlashReadbyte(srcAddr + i+2);
        flashWord = (flashWord << 8) + FlashReadbyte(srcAddr + i+1);
        flashWord = (flashWord << 8) + FlashReadbyte(srcAddr + i);
    
        /*写FLASH*/
        writeFlashReult = FLASH_ProgramWord(operationAddr, flashWord);
                            
        /*返回值处理*/
        if (FLASH_COMPL == writeFlashReult)			//写入成功
        {
                operationAddr = operationAddr + sizeof(flashWord);
                result = true;
        }
        else
        {
                result = false;
                break;
        }
    }
		
		FLASH_Lock();				//锁定FALSH
				
		return result;
}
