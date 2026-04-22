//==============================================================================
//				            欣旺达电子股份有限公司
//                               研发中心软件部
//------------------------------------------------------------------------------
//文件名称:crc_Arithmetic.c
//文件标识:
//摘要:crc校验、计算
//说明：
//------------------------------------------------------------------------------
//当前版本:
//作者:	谢皓文
//完成日期:
//------------------------------------------------------------------------------
//取代版本:
//原作者:
//完成日期:
//==============================================================================

#ifndef __CRC_ARITHMETIC_H__
#define __CRC_ARITHMETIC_H__

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define CRC_ARITHMETIC_16			//启用CRC16
#define CRC_ARITHMETIC_32			//启用CRC32

#ifdef CRC_ARITHMETIC_16
//===========================================================================
//函数名称	: uint16_t Crc16Calc(uint8_t *data_arr, uint32_t data_len)
//输入参数	: data_arr: 指向需要验证的ModBus消息帧的指针
//					: data_len: 要效验的Modbus消息帧字节数，不包含效验码CRC
//输出参数	: UINT16: 效验码CRC	
//静态变量	: 
//功	能	: 计算并返回ModBus RTU模式下消息的CRC效验码
//注	意	:  
//===========================================================================
extern uint16_t Crc16Calc(uint8_t *data_arr, uint32_t data_len);

//===========================================================================
//函数名称	: uint16_t MbRtuCheckCode(uint8_t *chkbuf, uint8_t len)
//输入参数	: chkbuf: 指向需要验证的ModBus消息帧的指针
//			: len   : 要效验的Modbus消息帧字节数，不包含效验码CRC
//输出参数	: UINT16: 效验码CRC	
//静态变量	: 
//功	能	: 计算并返回ModBus RTU模式下消息的CRC效验码
//注	意	:  
//===========================================================================
extern uint16_t MbRtuCheckCode(uint8_t *chkbuf, uint32_t len);

uint16_t CalCRC16WithInit(unsigned char *buf, int len, uint16_t initialCrc);
#endif
extern uint16_t CalCRC16WithInit2(uint8_t* Data, int length,uint16_t initialCrc);


#ifdef __cplusplus
}
#endif

#endif // CRC32_H__

/** @} */
