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

//=============================================================================================
//头文件
//=============================================================================================
#include <string.h>
#include "LoopFlashHandleModule.h"

//=============================================================================================
//全局变量定义
//=============================================================================================

//=============================================================================================
//静态函数声明
//=============================================================================================
static uint8_t LoopFlashNum(e_LoopFlash_Region region);					//查找最后一次存入Flash的位置
static uint16_t LoopFlash_Crc16Calc(uint8_t *data_arr, uint32_t data_len);	//CRC校验
static uint8_t LoopFlashWriteData(uint32_t addr, uint8_t *data, uint16_t len);	//写入数据

//=============================================================================================
//定义接口函数
//=============================================================================================
//=============================================================================================
//函数名称: uint8_t LoopFlash_write(s_LoopFlashData data)
//输入参数: s_LoopFlashHandleData data：需要循环写入的结构体
//输出参数: void
//返回值  : true：写入成功；false：写入失败
//功能描述: 写入Flash，循环写入Flash方式，用于提高Flash寿命
//注意事项: void
//=============================================================================================
uint8_t LoopFlash_write(s_LoopFlashData data)
{
		uint8_t curPackNum = 0;					//存入源地址结构体的个数
		uint32_t	writeAddr = 0;				//写入地址，指源地址
		uint32_t  writeAddr_cp = 0;			//写入地址，指拷贝地址
		uint8_t result = false;					//结果
		u_LoopFlashHandle uLoopFlashHandle;			//存储数据时的联合体
	
		static uint8_t ticFailTime = 0;		//记录失败次数
	
		//--------------------初始化数据-----------------------
		curPackNum = LoopFlashNum(e_LoopFlash_Region_Source);
		writeAddr = LOOPFLASH_START_ADDR + curPackNum * sizeof(uLoopFlashHandle.data);
		writeAddr_cp = LOOPFLASH_START_ADDR_COPY + curPackNum * sizeof(uLoopFlashHandle.data);
	
		//装填数据
		uLoopFlashHandle.loopFlashHandle.head = LOOPFLASH_CHECKFLAG;
		uLoopFlashHandle.loopFlashHandle.loopFlashData = data;
		uLoopFlashHandle.loopFlashHandle.crc = LoopFlash_Crc16Calc(uLoopFlashHandle.data, 
																									sizeof(uLoopFlashHandle.data) - sizeof(uLoopFlashHandle.loopFlashHandle.crc));
		
		//第一次写入时擦除
		if(0 == curPackNum)
		{
				FlashErasePage(LOOPFLASH_START_ADDR);
		}
	
		if(writeAddr + sizeof(uLoopFlashHandle.data) >= LOOPFLASH_END_ADDR)
		{
				//-------------写满--------------------
				//写字节
				result = FlashWriteSection(LOOPFLASH_START_ADDR, uLoopFlashHandle.data, sizeof(uLoopFlashHandle.data));

				//写拷贝区域
				FlashWriteSection(LOOPFLASH_START_ADDR_COPY, uLoopFlashHandle.data, sizeof(uLoopFlashHandle.data));
		}
		else
		{
				//-------------未写满-------------------
				//写字节区域
				result = LoopFlashWriteData(writeAddr, uLoopFlashHandle.data, sizeof(uLoopFlashHandle.data));

				//写拷贝区域
				LoopFlashWriteData(writeAddr_cp, uLoopFlashHandle.data, sizeof(uLoopFlashHandle.data));
		}
		
		//写失败3次，清除区域内容
		if(false == result)
		{
				ticFailTime++;
				if(ticFailTime > 3)
				{
						FlashErasePage(LOOPFLASH_START_ADDR);
						FlashErasePage(LOOPFLASH_START_ADDR_COPY);	
				}

		}
		else
		{
				ticFailTime = 0;
		}
		
		return result;
		
}

//=======================================================================================
//函数名称	: uint8_t LoopFlash_read(s_LoopFlashData* sLoopFlashData)
//输入参数	: void
//输出参数	: s_LoopFlashHandleData 读取循环写入的内存
//静态变量	: void
//返回值		：[uint8_t] true:成功，false：读取失败
//功	能	: 读取最新存入的结构体
//注	意	:  
//=======================================================================================
uint8_t LoopFlash_read(s_LoopFlashData * sLoopFlashData)
{  	 
		uint8_t curPackNum = 0;					//存入源地址结构体的个数
		uint8_t cp_curPackNum = 0;			//存入拷贝地址结构体的个数
		uint8_t result = false;			//返回值
		u_LoopFlashHandle uLoopFlashHandle;			//存储数据时的联合体

		//--------------------初始化数据-----------------------
		memset(&uLoopFlashHandle, 0, sizeof(uLoopFlashHandle));
		curPackNum = LoopFlashNum(e_LoopFlash_Region_Source);
		cp_curPackNum = LoopFlashNum(e_LoopFlash_Region_copy);

		if (curPackNum == 0)			//源区域为0
		{
				//----------------处理拷贝区域----------------------
				//拷贝区域为0
				if(0 == cp_curPackNum)	
				{
						return false;		
				}
				else		//拷贝区域不为0
				{
						//拷贝到源地址
						FlashAddrCopy(LOOPFLASH_START_ADDR_COPY, LOOPFLASH_START_ADDR, LOOPFLASH_SIZE);
					
						//读取数据返回
						FlashReadSection(
													LOOPFLASH_START_ADDR_COPY + cp_curPackNum * sizeof(uLoopFlashHandle.data), 
													uLoopFlashHandle.data, 
													sizeof(uLoopFlashHandle.data));

						//校验CRC
						result |= uLoopFlashHandle.loopFlashHandle.crc 
													== LoopFlash_Crc16Calc(uLoopFlashHandle.data, 
																											sizeof(uLoopFlashHandle.data) - sizeof(uLoopFlashHandle.loopFlashHandle.crc));	
													
						if(true == result)
						{
								memcpy(sLoopFlashData, &(uLoopFlashHandle.loopFlashHandle.loopFlashData), sizeof(*sLoopFlashData));
						}
						else
						{
								FlashErasePage(LOOPFLASH_START_ADDR);
								FlashErasePage(LOOPFLASH_START_ADDR_COPY);
						}
				}
		}
		else
		{
				//----------------处理源地址区域----------------------
				if(0 == cp_curPackNum)
				{
						//拷贝到拷贝地址LOOPFLASH_START_ADDR
						FlashAddrCopy(LOOPFLASH_START_ADDR, LOOPFLASH_START_ADDR_COPY, LOOPFLASH_SIZE);
				}
				//读取数据返回
				FlashReadSection(
											LOOPFLASH_START_ADDR + (curPackNum - 1) * sizeof(uLoopFlashHandle.data), 
											uLoopFlashHandle.data, 
											sizeof(uLoopFlashHandle.data));
											
				//校验CRC
				result = uLoopFlashHandle.loopFlashHandle.crc 
											== LoopFlash_Crc16Calc(uLoopFlashHandle.data, 
																									sizeof(uLoopFlashHandle.data) - sizeof(uLoopFlashHandle.loopFlashHandle.crc));
				
				if(true == result)
				{
						memcpy(sLoopFlashData, &(uLoopFlashHandle.loopFlashHandle.loopFlashData), sizeof(*sLoopFlashData));
				}
				else
				{
						FlashErasePage(LOOPFLASH_START_ADDR);
						FlashErasePage(LOOPFLASH_START_ADDR_COPY);
				}
		}
		
		return result;
}

//===========================================================================
//函数名称	: static uint16_t LoopFlash_Crc16Calc(uint8_t *data_arr, uint32_t data_len)
//输入参数	: data_arr: 指向需要验证的ModBus消息帧的指针
//					: data_len: 要效验的消息帧字节数，不包含效验码CRC
//输出参数	: UINT16: 效验码CRC	
//静态变量	: 
//功	能	: 计算LoopFlash中的crc计算
//注	意	:  
//===========================================================================
uint16_t LoopFlash_Crc16Calc(uint8_t *data_arr, uint32_t data_len)
{
		uint16_t crc16 = 0;
		uint32_t i = 0;
	
		for(i = 0; i < data_len; i++)
		{
				crc16 = (uint16_t)(( crc16 >> 8) | (crc16 << 8));
				crc16 ^= data_arr[i];
				crc16 ^= (uint16_t)(( crc16 & 0xFF) >> 4);
				crc16 ^= (uint16_t)(( crc16 << 8) << 4);
				crc16 ^= (uint16_t)((( crc16 & 0xFF) << 4) << 1);
		}
		return crc16;
}
//=============================================================================================
//静态函数定义
//=============================================================================================
//=======================================================================================
//函数名称	: static uint8_t LoopFlashNum(e_LoopFlash_Region region)
//输入参数	: e_LoopFlash_Region region : 
//							e_LoopFlash_Region_Source(源区域)
//							e_LoopFlash_Region_copy(拷贝区域)
//输出参数	: void
//返回值		：u8：存入数据的个数
//静态变量	: void
//功	能	:  检测存入数据的个数
//注	意	:  FLASH地址 = 返回值 * 存入结构体的大小
//=======================================================================================
static uint8_t LoopFlashNum(e_LoopFlash_Region region)
{
		uint8_t currtPos = 0;			//记录位置
		uint8_t i = 0;
		uint32_t addr = 0;
			
		//--------------------初始化数据-----------------------
		if (e_LoopFlash_Region_Source == region)		//源区域地址
		{
				addr = LOOPFLASH_START_ADDR;
		}
		else if(e_LoopFlash_Region_copy == region)	//拷贝区域地址
		{
				addr = LOOPFLASH_START_ADDR_COPY;
		}
		else
		{
				addr = LOOPFLASH_START_ADDR;
		}
		
	
		//--------------------循环查找Flash内存储的所有结构体--------------------------
		for (i = 0; i < LOOPFLASH_SIZE / sizeof(s_LoopFlashHandle); ++i)		//查找区域内存储的结构体
		{
				//读取结构体第1个字节是否满足存储的头校验位
				if(LOOPFLASH_CHECKFLAG != 
					FlashReadbyte((uint32_t)(addr + i * sizeof(s_LoopFlashHandle))))
				{
						return currtPos;
				}
				else
				{
						currtPos++;
				}
		}
		
		return currtPos;
}

//=======================================================================================
//函数名称	: static uint8_t LoopFlashWriteData(uint32_t addr, uint8_t *data, uint16_t len)
//输入参数	: uint32_t addr：地址
//						uint8_t *data：需要写入的数据
//						uint16_t len：需要写入数据的长度
//输出参数	: void
//返回值		：[u8]:true：写入成功，false：写入失败
//静态变量	: void
//功	能	: 	写入数据
//注	意	: 
//=======================================================================================
static uint8_t LoopFlashWriteData(uint32_t addr, uint8_t *data, uint16_t len)
{
		uint32_t flashWord = 0;															//写入的1字节
    u32 operationAddr = 0;															//操作写入的地址
		uint8_t	 writeFlashReult = 0;														//写FLASH的返回值
		uint8_t result = false;		
		uint8_t i = 0;
	
		//------------------------初始化数据---------------------------------
		operationAddr = addr;	
	
		//------------------------错误检测-----------------------------------
    if((data == (void *)0)									//写入数据无效
			|| (len == 0 || len > FLASH_PAGE_SIZE || (len % 4) != 0) 				//长度为0，或长度不为2的倍数，或长度不为页长
			|| (((addr + len) >= LOOPFLASH_END_ADDR || (addr < LOOPFLASH_START_ADDR))			//写入地址在源地址范围内 && 写入地址在拷贝地址范围内
				&& ((addr + len) >= LOOPFLASH_END_ADDR_COPY || (addr < LOOPFLASH_START_ADDR_COPY))))	   
    {
        return false;
    }
	
		//------------------------循环写入数据-----------------------------------
    FLASH_Unlock();			//解锁FALSH

    for(i = 0; i < len; i += 4)
    {
				/*装填写FLASH内容*/
        flashWord = data[i+3];
        flashWord = (flashWord << 8) + data[i + 2];
				flashWord = (flashWord << 8) + data[i + 1];
				flashWord = (flashWord << 8) + data[i];
			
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

//-----------------------------------------File END--------------------------------------------



