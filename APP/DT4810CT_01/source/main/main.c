/********************************************************************************
* @file    main.c
* @author   
* @brief   general function
******************************************************************************
* @attention
*
*
*******************************************************************************/
#include "n32l40x.h"
#include "CommonHead.h"
#include "CosDef.h"
#include "TimeTask.h"
#include "BSPDriver.h"
#include "BMSUserHook.h"
  
//=============================================================================
//全局变量定义
//=============================================================================
const u8 gInternalVersion[4] = {0, 1, 0, 1};    //平台版本V0.01， 测试版本V0.01
const u8 gExternalVersion[4] = {1, 2, 0, 1};    //软件版本V0.01， 硬件版本 【VA.BC】A：硬件型号(1:13S2P。2:13S5P)	
const u8 gProtocolVersion[2] = {0, 6};          //客户通讯协议版本号	
/* 内部识别号 */
const u8 gInternalRecognition[5] = {'A','0','6','1','2'};	//用于在产线上生产特殊版本时进行区分的识别号。

int main(void)
{
		/*OS init**********************/
		InitCosAll();				        
		/*Boot init**********************/
		BeforeMainInit_Hook();
		/*BSP init******************/
		BSP_Init();
		/*init**********************/
		AfterMainInit_Hook();
		for(;;)
		{     
			CosTask((void *)0);
		}
}
