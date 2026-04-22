//==============================================================================
//				            欣旺达电子股份有限公司
//                               研发中心软件部
//------------------------------------------------------------------------------
//文件名称:
//文件标识:
//摘要:
//------------------------------------------------------------------------------
//当前版本:
//作者:
//完成日期:
//------------------------------------------------------------------------------
//取代版本:
//原作者:
//完成日期:
//==============================================================================
#ifndef __MAIN_H
#define __MAIN_H

#include "n32l40x.h"
//============================================================================
//								宏参数定义
//============================================================================

#define  FLASH_APP_CHECK 				           (0x801D800)
#define  FLASH_APP1_START                          (0x8003000)				//APP1地址

#define OTA_CHECK_DATA_NUM							sizeof(t_OTA_CheckTypeDef)
/*OTA校验结构体--------------------------------------------------*/
typedef union
{
    uint32_t	crcHandle;
    struct
    {
        uint32_t	reserve:16;
        uint32_t 	crc16:16;
    } bits;
} u_OTACheckCRC;
//typedef struct
//{
//    uint16_t			appCarryFlag;																								/*APP搬运标志*/
//    uint16_t 			app1_crc;																										/*app1的crc校验*/
//    uint16_t			app2_crc;																										/*app2的crc校验*/
//    uint32_t			app1_size;																									/*app1的大小*/
//    uint32_t			app2_size;																									/*app2的大小*/
//    u_OTACheckCRC	crc;																											/*OTA校验结构体的crc校验*/
//} t_OTA_CheckTypeDef;
//typedef union
//{
//    uint8_t data[OTA_CHECK_DATA_NUM];												                                                /*实际存储的数据byte*/
//    t_OTA_CheckTypeDef tOtaCheckTypeDef;										                                                     /*OTA结构体*/
//} u_OTA_CheckTypeDef;

/*OTA校验结构体--------------------------------------------------*/
#pragma pack(1)
typedef struct
{
    uint16_t			appCarryFlag;				    /*APP搬运标志*/
    uint16_t 			app1_crc;					    /*app1的crc校验*/
    uint16_t			app2_crc;					    /*app2的crc校验*/
    uint32_t			app1_size;					    /*app1的大小*/
    uint32_t			app2_size;					    /*app2的大小*/
    uint16_t	        crc;						    /*OTA校验结构体的crc校验*/
} t_OTA_CheckTypeDef;
#pragma pack()
//============================================================================
//                              类型定义
//============================================================================
/**
 * @brief  Reports the name of the source file and the source line number
 *         where the assert_param error has occurred.
 * @param file pointer to the source file name
 * @param line assert_param error line source number
 */
extern void assert_failed(const uint8_t* expr, const uint8_t* file, uint32_t line);
#endif


