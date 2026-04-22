//=======================================Copyright(c)===========================================
// 											欣旺达电子股份有限公司
//											研发三部软件小组
//												软件部 
//-------------------------------------------------文件信息------------------------------------
//文件名		: CosDef.c 
//创建人		: YHY
//创建日期		:  
//描	述		: 任务模块 
//-----------------------------------------------当前版本修订----------------------------------
//修改人		:
//版	本		: 
//修改日期		:
//描	述		:
//=============================================================================================

//=============================================================================================
//头文件
//=============================================================================================
#include"CommonHead.h"
#include"COS.h"
#include"CosDef.h"
#include"TimeTask.h"
#include "BSPDriver.h"

//=============================================================================================
//全局变量定义
//=============================================================================================

//=============================================================================================
//静态函数声明
//=============================================================================================
//===================================================================================
//函数名称:  void InitCosAll(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  初始化
//===================================================================================
void InitCosAll(void)
{
		CosInit();

		CosCfgFnct(COS_ID_TIMER1MS, Timer1ms1, (void *)0);
		CosCfgFnct(COS_ID_TIMER10MS, Timer10ms1, (void *)0);
		CosCfgFnct(COS_ID_TIMER100MS, Timer100ms1, (void *)0);
		CosCfgFnct(COS_ID_TIMER500MS, Timer500ms1, (void *)0);

		CosStart(COS_ID_TIMER1MS,4);
		CosStart(COS_ID_TIMER10MS,4);
		CosStart(COS_ID_TIMER100MS,4);
		CosStart(COS_ID_TIMER500MS,4);
}

//=============================================================================================
//函数名称	: void Timer1ms1(void *p)
//输入参数	: void
//输出参数	: void
//静态变量	: 
//功	能	: 1ms任务
//注	意	:  
//=============================================================================================
void Timer1ms1(void *p)
{  	
    CosStart(COS_ID_TIMER1MS, 1);
    Task1ms();  	
}

//=============================================================================================
//函数名称	: void Timer10ms1(void *p)
//输入参数	: void
//输出参数	: void
//静态变量	: 
//功	能	: 10ms任务
//注	意	:  6.8ms
//=============================================================================================
void Timer10ms1(void *p)
{
	static u8 sState = 0;
	CosStart(COS_ID_TIMER10MS, 10);									//启动任务
 
	Task10ms();
 	
  switch (sState)
	{
		default:
		    //记录错误
			sState = 0;
			break;			
		case 0:           //5ms  
			Task50msBy10ms_1();
			Task100msBy10ms_1();   
			break;
    
		case 1:           //780us   
			Task50msBy10ms_2();
			Task100msBy10ms_2();
			break;
			
		case 2:    
			Task50msBy10ms_3();
			Task100msBy10ms_3();
			break;
			
		case 3:
			Task50msBy10ms_4();
			Task100msBy10ms_4();
			break;
			
		case 4:
			Task50msBy10ms_5();
			Task100msBy10ms_5();
			break;
			
		case 5:
			Task50msBy10ms_1();
			Task100msBy10ms_6();
			break;
			
		case 6:
			Task50msBy10ms_2();
			Task100msBy10ms_7();
			break;
			
		case 7:
			Task50msBy10ms_3();
			Task100msBy10ms_8();
			break;
			
		case 8:
			Task50msBy10ms_4();
			Task100msBy10ms_9();
			break;
			
		case 9:
			Task50msBy10ms_5();
			Task100msBy10ms_10();
			break;
	}
	sState++;
	if(sState >= 10)
	{
		sState = 0;
	}
 
}

//=============================================================================================
//函数名称	: void Timer100ms1(void *p)
//输入参数	: void
//输出参数	: void
//静态变量	: 
//功	能	: 100ms任务
//注	意	:  
//=============================================================================================
void Timer100ms1(void *p)
{
	static u8 sState  = 0;
	static u8 sState5 = 0;											//记录500ms任务状态
	CosStart(COS_ID_TIMER100MS, 100);							//启动任务
	Task100ms();										
  switch(sState5)
	{
		default:
		    //记录错误
			//sState5 = 0;
			break;
			
		case 0:
     
			Task500msBy100ms_1();
    
			break;
			
		case 1:
			Task500msBy100ms_2();
			break;
			
		case 2:
			Task500msBy100ms_3();
			break;
			
		case 3:     
			Task500msBy100ms_4();
			break;
	}
	sState5++;
	
	if(sState5 >= 5)
	{
		sState5 = 0;
	}
		
	switch(sState)
	{
		default:
		    //记录错误
			sState = 0;
			break;
			
		case 0:
			Task1sBy100ms_1();
			break;
			
		case 1:
    Task1sBy100ms_2();
			break;
			
		case 2: 
		Task1sBy100ms_3();  
  	break;
		
		case 3:
		Task1sBy100ms_4(); 
    break;	
		case 4:
			Task1sBy100ms_5();
			break;

		case 5:
			Task1sBy100ms_6();
			break;

		case 6:
			Task1sBy100ms_7();
			break;
			
		case 7:
            
			Task1sBy100ms_8(); 
 			break;

		case 8:
     
			Task1sBy100ms_9();
			break;

		case 9:
			Task1sBy100ms_10();
			break;

	}
	sState++;
	
	if(sState >= 10)
	{
		sState = 0;
	}
  	  
}

//=============================================================================================
//函数名称	: void Timer500ms1(void *p)
//输入参数	: void
//输出参数	: void
//静态变量	: 
//功	能	: 500ms任务
//注	意	:  
//=============================================================================================
void Timer500ms1(void *p)
{
	static u8 sState = 0;
	
	CosStart(COS_ID_TIMER500MS, 500);								//启动任务
	Task500ms();
	switch(sState)
	{
		default:
			sState = 0;
			break;
			
		case 0:
			Task1sBy500ms_1();
			Task2sBy500ms_1();
			break;
			
		case 1:
			Task1sBy500ms_2();
			Task2sBy500ms_2();
			break;
			
		case 2:
			Task1sBy500ms_1();
			Task2sBy500ms_3();
			break;
			
		case 3:
			Task1sBy500ms_2();
			Task2sBy500ms_4();
			break;
	}
	sState++;
	
	if(sState >= 4)
	{
		sState = 0;
	}
}

//=============================================FILE END=========================================
