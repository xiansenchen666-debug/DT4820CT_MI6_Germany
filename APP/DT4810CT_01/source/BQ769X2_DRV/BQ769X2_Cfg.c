//======================================Copyright(c)===========================================
//                                      欣旺达电子股份有限公司
//                                      欣动一部
//                                      软件部 
//--------------------------------------文件信息-----------------------------------------------
//文件名:  BQ769X2_Data.c
//创建人:  孔凡国
//时  间:  
//功  能:  合法配置写入---再读出来---检查写入数据
//说  明:  检查写入数据正确 返回1 反之返回 0；
//=============================================================================================
#include "AFEManage.h"
#include "BQ769X2_Cfg.h"

bPrtRegData         rPrtRegData;
bPrtRegData         wPrtRegData;

//****************************************************************************
//操作寄存器函数声明
//****************************************************************************
//=============================================================================================
//函数名称:  u8 Read_BQ769XX_CUV(bPrtRegData *PrtCfg)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  写入保护使能寄存器
//注    意:  
//描    述： 
//=============================================================================================
u8 Write_BQ769XX_EnPrt(bPrtRegData *PrtCfg)
{
    u16 ConfigData1/*,ConfigData2,ConfigData3*/;  
    ConfigData1=PrtCfg->ENA_PRT;
//    ConfigData2=PrtCfg->ENB_PRT;
//    ConfigData3=PrtCfg->ENC_PRT;
    if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, SET_PRT_EN_A,ConfigData1,1))   
//    if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, SET_PRT_EN_B,ConfigData2,1))
//    if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, SET_PRT_EN_C,ConfigData3,1))
    {     
        return 1;
    }   
    return 0; 
}
//=============================================================================================
//函数名称:  u8 Read_BQ769XX_CUV(bPrtRegData *PrtCfg)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  写入保护使能寄存器
//注    意:  
//描    述： 
//=============================================================================================
u8 Read_BQ769XX_EnPrt(bPrtRegData *PrtCfg)
{
    u16 ConfigData1 = 0;
	u16 ConfigData2 = 0;
	u16 ConfigData3 = 0;  
	if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, SET_PRT_EN_A,&ConfigData1,1))   
    if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, SET_PRT_EN_B,&ConfigData2,2))
    if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, SET_PRT_EN_C,&ConfigData3,1))
    {
        PrtCfg->ENA_PRT=ConfigData1&0xff;          
        PrtCfg->ENB_PRT=ConfigData2&0xff;
        PrtCfg->ENC_PRT=ConfigData3&0xff;
        return 1;
    }   
    return 0;
}
//=============================================================================================
//函数名称:  u8 Read_BQ769XX_CUV(bPrtRegData *PrtCfg)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  写入电芯低压保护参数寄存器
//注    意:  
//描    述： 
//=============================================================================================
u8 Write_BQ769XX_CUV(bPrtRegData *PrtCfg)
{      
    u16 ConfigData1,ConfigData2,ConfigData3;  
    ConfigData1=PrtCfg->CUV_Prt;
    ConfigData2=PrtCfg->CUV_Dly;
    ConfigData3=PrtCfg->CUV_Rls;
	if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, CUV_VOL_PRT,ConfigData1,1))   
    if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, CUV_PRT_DLY,ConfigData2,2))
    if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, CUV_VOL_RTS,ConfigData3,1))
    {
        return 1;
    }   
    return 0;
}
//=============================================================================================
//函数名称:  u8 Read_BQ769XX_CUV(bPrtRegData *PrtCfg)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  读取电芯低压保护参数寄存器
//注    意:  
//描    述： 
//=============================================================================================
u8 Read_BQ769XX_CUV(bPrtRegData *PrtCfg)
{      
    u16 ConfigData1 = 0;
	u16 ConfigData2 = 0;
	u16 ConfigData3 = 0;  
	if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, CUV_VOL_PRT,&ConfigData1,1))   
    if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, CUV_PRT_DLY,&ConfigData2,2))
    if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, CUV_VOL_RTS,&ConfigData3,1))
    {
        PrtCfg->CUV_Prt=ConfigData1&0xff;          
        PrtCfg->CUV_Dly=ConfigData2;
        PrtCfg->CUV_Rls=ConfigData3&0xff;
        return 1;
    }   
    return 0;
}
//=============================================================================================
//函数名称:  u8 Write_BQ769XX_COV(bPrtRegData *PrtCfg)
//输    入:  void
//输    出:  void
//功    能:  写入电芯高压保护参数寄存器
//注    意:  
//描    述： 
//=============================================================================================
u8 Write_BQ769XX_COV(bPrtRegData *PrtCfg)
{
    u16 ConfigData1,ConfigData2,ConfigData3; 
    ConfigData1=PrtCfg->COV_Prt;
    ConfigData2=PrtCfg->COV_Dly;
    ConfigData3=PrtCfg->COV_Rls;
	if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, COV_VOL_PRT,ConfigData1,1))    
    if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, COV_PRT_DLY,ConfigData2,2))
    if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, COV_VOL_RTS,ConfigData3,1))
    {       
        return 1;
    }   
    return 0;
}
//=============================================================================================
//函数名称:  u8 Read_BQ769XX_COV(bPrtRegData *PrtCfg)
//输    入:  void
//输    出:  void
//功    能:  读取电芯高压保护参数寄存器
//注    意:  
//描    述： 
//=============================================================================================
u8 Read_BQ769XX_COV(bPrtRegData *PrtCfg)
{
    u16 ConfigData1 = 0;
	u16 ConfigData2 = 0;
	u16 ConfigData3 = 0;  
	if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, COV_VOL_PRT,&ConfigData1,1))    
    if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, COV_PRT_DLY,&ConfigData2,2))
    if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, COV_VOL_RTS,&ConfigData3,1))
    {
        PrtCfg->COV_Prt=ConfigData1&0xff;  
        PrtCfg->COV_Dly=ConfigData2;
        PrtCfg->COV_Rls=ConfigData3&0xff;
        return 1;
    }   
    return 0;
}

//=============================================================================================
//函数名称:  u8 Write_BQ769XX_OCC(bPrtRegData *PrtCfg)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  写入充电过流保护相关参数寄存器
//注    意:  
//描    述： 
//=============================================================================================
u8 Write_BQ769XX_OCC(bPrtRegData *PrtCfg)
{
    u16 ConfigData1,ConfigData2,ConfigData3,ConfigData4; 
    ConfigData1=PrtCfg->OCC_Prt;
    ConfigData2=PrtCfg->OCC_Dly;
    ConfigData3=PrtCfg->OCC_Rls;
	  ConfigData4=PrtCfg->OCC_Delt;
	
	if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, OCC_CUR_PRT,ConfigData1,1))    
    if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, OCC_PRT_DLY,ConfigData2,1))
    if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, OCC_CUR_RTS,ConfigData3,2))
		if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, OCC_CUR_DELTA,ConfigData4,2))
    {       
        return 1;
    }   
    return 0;
}
//=============================================================================================
//函数名称:  u8 Read_BQ769XX_OCC(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  读取充电过流保护相关参数寄存器
//注    意:  
//描    述： 
//=============================================================================================
u8 Read_BQ769XX_OCC(bPrtRegData *PrtCfg)
{
    u16 ConfigData1 = 0;
	u16 ConfigData2 = 0;
	u16 ConfigData3 = 0;  
	if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, OCC_CUR_PRT,&ConfigData1,1))    
    if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, OCC_PRT_DLY,&ConfigData2,1))
    if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, OCC_CUR_RTS,&ConfigData3,2))
    {
        PrtCfg->OCC_Prt=ConfigData1&0xff;  
        PrtCfg->OCC_Dly=ConfigData2&0xff;
        PrtCfg->OCC_Rls=ConfigData3;
        return 1;
    }   
    return 0;
}

//=============================================================================================
//函数名称:  u8 Write_BQ769XX_OCD1(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  写入放电过流1保护相关参数寄存器
//注    意:  
//=============================================================================================
u8 Write_BQ769XX_OCD1(bPrtRegData *PrtCfg)
{
    u16 ConfigData1 = 0;
	u16 ConfigData2 = 0;
    ConfigData1=PrtCfg->OCD1_Prt;  
    ConfigData2=PrtCfg->OCD1_Dly;
	if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, OCD1_CUR_PRT,ConfigData1, 1))
    if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, OCD1_PRT_DLY,ConfigData2, 1))
    {
         
         return 1; 
    }
    return 0;  
}
//=============================================================================================
//函数名称:  u8 Read_BQ769XX_OCD1(bPrtRegData *PrtCfg)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  读取放电过流1保护相关参数寄存器
//注    意:  
//=============================================================================================
u8 Read_BQ769XX_OCD1(bPrtRegData *PrtCfg)
{
    u16 ConfigData1 = 0;
	u16 ConfigData2 = 0;
	if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, OCD1_CUR_PRT,&ConfigData1, 1))
    if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, OCD1_PRT_DLY,&ConfigData2, 1))
    {
         PrtCfg->OCD1_Prt=ConfigData1&0xff;  
         PrtCfg->OCD1_Dly=ConfigData2&0xff;
         return 1; 
    }
    return 0;  
}
//=============================================================================================
//函数名称:  u8 Write_BQ769XX_OCD2(bPrtRegData *PrtCfg))
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  读取放电过流2保护相关参数寄存器
//注    意:  
//=============================================================================================
u8 Write_BQ769XX_OCD2(bPrtRegData *PrtCfg)
{
    u16 ConfigData1 = 0;
	u16 ConfigData2 = 0;
    ConfigData1=PrtCfg->OCD2_Prt;  
    ConfigData2=PrtCfg->OCD2_Dly;
	if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, OCD2_CUR_PRT,ConfigData1, 1))
    if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, OCD2_PRT_DLY,ConfigData2, 1))
    {         
         return 1; 
    }
    return 0; 
}
//=============================================================================================
//函数名称:  u8 Read_BQ769XX_OCD2(bPrtRegData *PrtCfg))
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  读取放电过流2保护相关参数寄存器
//注    意:  
//=============================================================================================
u8 Read_BQ769XX_OCD2(bPrtRegData *PrtCfg)
{
    u16 ConfigData1 = 0;
	u16 ConfigData2 = 0;
	if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, OCD2_CUR_PRT,&ConfigData1, 1))
    if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, OCD2_PRT_DLY,&ConfigData2, 1))
    {
         PrtCfg->OCD2_Prt=ConfigData1&0xff;  
         PrtCfg->OCD2_Dly=ConfigData2&0xff;
         return 1; 
    }
    return 0; 
}
//=============================================================================================
//函数名称:  u8 Write_BQ769XX_OCD3(bPrtRegData *PrtCfg))
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  读取放电过流2保护相关参数寄存器
//注    意:  
//=============================================================================================
u8 Write_BQ769XX_OCD3(bPrtRegData *PrtCfg)
{
    u16 ConfigData1 = 0;
	u16 ConfigData2 = 0;
    ConfigData1=PrtCfg->OCD3_Prt;  
    ConfigData2=PrtCfg->OCD3_Dly;
	if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, OCD3_CUR_PRT,ConfigData1, 2))
    if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, OCD3_PRT_DLY,ConfigData2, 1))
    {         
         return 1; 
    }
    return 0; 
}
//=============================================================================================
//函数名称:  u8 Read_BQ769XX_OCD3(bPrtRegData *PrtCfg)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  读取放电过流3保护相关参数寄存器
//注    意:  
//=============================================================================================
u8 Read_BQ769XX_OCD3(bPrtRegData *PrtCfg)
{
    u16 ConfigData1 = 0;
	u16 ConfigData2 = 0;
	if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, OCD3_CUR_PRT,&ConfigData1, 2))
    if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, OCD3_PRT_DLY,&ConfigData2, 1))
    {
         PrtCfg->OCD3_Prt=ConfigData1;  
         PrtCfg->OCD3_Dly=ConfigData2&0xff;
         return 1; 
    }
    return 0; 
}


//=============================================================================================
//函数名称:  u8 Write_BQ769XX_OCDRls(bPrtRegData *PrtCfg))
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  读取放电过流2保护相关参数寄存器
//注    意:  
//=============================================================================================
u8 Write_BQ769XX_OCDRls(bPrtRegData *PrtCfg)
{
    u16 ConfigData1 = 0;
    ConfigData1=PrtCfg->OCD_Rls;     
	if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, OCD_CUR_RTS,ConfigData1, 2))   
    {         
         return 1; 
    }
    return 0; 
}
//=============================================================================================
//函数名称:  u8 Read_BQ769XX_OCDRls(bPrtRegData *PrtCfg)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  读取放电过流3保护相关参数寄存器
//注    意:  
//=============================================================================================
u8 Read_BQ769XX_OCDRls(bPrtRegData *PrtCfg)
{
    u16 ConfigData1 = 0;
	if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, OCD_CUR_RTS,&ConfigData1, 2))
    {
         PrtCfg->OCD_Rls=ConfigData1;  
         return 1; 
    }
    return 0; 
}


//=============================================================================================
//函数名称:  u8 Write_BQ769XX_SCD(bPrtRegData *PrtCfg)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:   写入放电短路保护相关参数寄存器
//注    意:  
//=============================================================================================
u8 Write_BQ769XX_SCD(bPrtRegData *PrtCfg)
{
    u16 ConfigData1 = 0;
    ConfigData1=PrtCfg->SCD_Prt;  
//    ConfigData2=PrtCfg->SCD_Dly;
//    ConfigData3=PrtCfg->SCD_Rls;
	if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, SCD_CUR_PRT,ConfigData1,1))    
//    if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, SCD_PRT_DLY,ConfigData2,1))
//    if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, SCD_RTS_DEL,ConfigData3,1))
    {        
        return 1;
    }   
    return 0;
}
//=============================================================================================
//函数名称:  u8 Read_BQ769XX_SCD(bPrtRegData *PrtCfg)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  读取放电短路保护相关参数寄存器
//注    意:  
//=============================================================================================
u8 Read_BQ769XX_SCD(bPrtRegData *PrtCfg)
{
    u16 ConfigData1 = 0;
	if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, SCD_CUR_PRT,&ConfigData1,1))    
//    if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, SCD_PRT_DLY,&ConfigData2,1))
//    if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, SCD_RTS_DEL,&ConfigData3,1))
    {
        PrtCfg->SCD_Prt=ConfigData1&0xff;  
//        PrtCfg->SCD_Dly=ConfigData2&0xff;
//        PrtCfg->SCD_Rls=ConfigData3&0xff;
        return 1;
    }   
    return 0;
}

//=============================================================================================
//函数名称:  u8 Write_BQ769XX_OTC(bPrtRegData *PrtCfg)
//输    入:  void
//输    出:  void
//功    能:  读充电高温度保护参数
//注    意:  
//描    述： 
//=============================================================================================
u8 Write_BQ769XX_OTC(bPrtRegData *PrtCfg)
{
    u16 ConfigData1 = 0;
	u16 ConfigData2 = 0;
	u16 ConfigData3 = 0;  
    ConfigData1=PrtCfg->OTC_Prt;
    ConfigData2=PrtCfg->OTC_Dly;
    ConfigData3=PrtCfg->OTC_Rls;
	if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, OTC_TEM_PRT, ConfigData1, 1))    
    if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, OTC_PRT_DLY, ConfigData2, 1))
    if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, OTC_TEM_RTS, ConfigData3, 1))
    {
      
        return 1;
    }  
    return 0; 
}
//=============================================================================================
//函数名称:  u8 Read_BQ769XX_OTC(bPrtRegData *PrtCfg)
//输    入:  void
//输    出:  void
//功    能:  读充电高温度保护参数
//注    意:  
//描    述： 
//=============================================================================================
u8 Read_BQ769XX_OTC(bPrtRegData *PrtCfg)
{
    u16 ConfigData1 = 0;
	u16 ConfigData2 = 0;
	u16 ConfigData3 = 0;  
	if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, OTC_TEM_PRT, &ConfigData1, 1))    
    if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, OTC_PRT_DLY, &ConfigData2, 1))
    if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, OTC_TEM_RTS, &ConfigData3, 1))
    {
        PrtCfg->OTC_Prt=ConfigData1&0xff;
        PrtCfg->OTC_Dly=ConfigData2&0xff;
        PrtCfg->OTC_Rls=ConfigData3&0xff;
        return 1;
    }  
    return 0; 
}
//=============================================================================================
//函数名称:  u8 Write_BQ769XX_UTC(bPrtRegData *PrtCfg)
//输    入:  void
//输    出:  void
//功    能:  读充电高温度保护参数
//注    意:  
//描    述： 
//=============================================================================================
u8 Write_BQ769XX_UTC(bPrtRegData *PrtCfg)
{
    u16 ConfigData1 = 0;
	u16 ConfigData2 = 0;
	u16 ConfigData3 = 0;  
    ConfigData1=PrtCfg->UTC_Prt;
    ConfigData2=PrtCfg->UTC_Dly;
    ConfigData3=PrtCfg->UTC_Rls;
	if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, UTC_TEM_PRT, ConfigData1, 1))    
    if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, UTC_PRT_DLY, ConfigData2, 1))
    if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, UTC_TEM_RTS, ConfigData3, 1))
    {
      
        return 1;
    }  
    return 0; 
}
//=============================================================================================
//函数名称:  u8 Read_BQ769XX_UTC(bPrtRegData *PrtCfg)
//输    入:  void
//输    出:  void
//功    能:  读充电低温度保护参数
//注    意:  
//描    述： 
//=============================================================================================
u8 Read_BQ769XX_UTC(bPrtRegData *PrtCfg)
{
    u16 ConfigData1 = 0;
	u16 ConfigData2 = 0;
	u16 ConfigData3 = 0;  
	if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, UTC_TEM_PRT, &ConfigData1, 1))    
    if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, UTC_PRT_DLY, &ConfigData2, 1))
    if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, UTC_TEM_RTS, &ConfigData3, 1))
    {
        PrtCfg->UTC_Prt=ConfigData1&0xff;
        PrtCfg->UTC_Dly=ConfigData2&0xff;
        PrtCfg->UTC_Rls=ConfigData3&0xff;
        return 1;
    }  
    return 0;
}
//=============================================================================================
//函数名称:  u8 Write_BQ769XX_OTD(bPrtRegData *PrtCfg)
//输    入:  void
//输    出:  void
//功    能:  读充电高温度保护参数
//注    意:  
//描    述： 
//=============================================================================================
u8 Write_BQ769XX_OTD(bPrtRegData *PrtCfg)
{
    u16 ConfigData1 = 0;
	u16 ConfigData2 = 0;
	u16 ConfigData3 = 0;  
    ConfigData1=PrtCfg->OTD_Prt;
    ConfigData2=PrtCfg->OTD_Dly;
    ConfigData3=PrtCfg->OTD_Rls;
	if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, OTD_TEM_PRT, ConfigData1, 1))    
    if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, OTD_PRT_DLY, ConfigData2, 1))
    if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, OTD_TEM_RTS, ConfigData3, 1))
    {
      
        return 1;
    }  
    return 0; 
}
//=============================================================================================
//函数名称:  u8 Read_BQ769XX_OTD(bPrtRegData *PrtCfg)
//输    入:  void
//输    出:  void
//功    能:  读取放电高温度保护参数
//注    意:  
//描    述： 
//=============================================================================================
u8 Read_BQ769XX_OTD(bPrtRegData *PrtCfg)
{
    u16 ConfigData1 = 0;
	u16 ConfigData2 = 0;
	u16 ConfigData3 = 0;  
	if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, OTD_TEM_PRT, &ConfigData1, 1))    
    if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, OTD_PRT_DLY, &ConfigData2, 1))
    if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, OTD_TEM_RTS, &ConfigData3, 1))
    {
        PrtCfg->OTD_Prt=ConfigData1&0xff;
        PrtCfg->OTD_Dly=ConfigData2&0xff;
        PrtCfg->OTD_Rls=ConfigData3&0xff;
        return 1;
    }  
    return 0;
}
//=============================================================================================
//函数名称:  u8 Write_BQ769XX_UTD(bPrtRegData *PrtCfg)
//输    入:  void
//输    出:  void
//功    能:  读充电高温度保护参数
//注    意:  
//描    述： 
//=============================================================================================
u8 Write_BQ769XX_UTD(bPrtRegData *PrtCfg)
{
    u16 ConfigData1 = 0;
	u16 ConfigData2 = 0;
	u16 ConfigData3 = 0;  
    ConfigData1=PrtCfg->UTD_Prt;
    ConfigData2=PrtCfg->UTD_Dly;
    ConfigData3=PrtCfg->UTD_Rls;
	if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, UTD_TEM_PRT, ConfigData1, 1))    
    if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, UTD_PRT_DLY, ConfigData2, 1))
    if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, UTD_TEM_RTS, ConfigData3, 1))
    {
      
        return 1;
    }  
    return 0; 
}
//=============================================================================================
//函数名称:  u8 Read_BQ769XX_UTD(bPrtRegData *PrtCfg)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  读取放电低温度保护参数
//注    意:  
//描    述： 
//=============================================================================================
u8 Read_BQ769XX_UTD(bPrtRegData *PrtCfg)
{
    u16 ConfigData1 = 0;
	u16 ConfigData2 = 0;
	u16 ConfigData3 = 0;  
	if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, UTD_TEM_PRT, &ConfigData1, 1))    
    if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, UTD_PRT_DLY, &ConfigData2, 1))
    if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, UTD_TEM_RTS, &ConfigData3, 1))
    {
        PrtCfg->UTD_Prt=ConfigData1&0xff;
        PrtCfg->UTD_Dly=ConfigData2&0xff;
        PrtCfg->UTD_Rls=ConfigData3&0xff;
        return 1;
    }  
    return 0;
}

//=============================================================================================
//函数名称:  u8 Write_BQ769XX_OTINT(void)
//输    入:  void
//输    出:  void
//功    能:  读充电高温度保护参数
//注    意:  
//描    述： 
//=============================================================================================
u8 Write_BQ769XX_OTINT(bPrtRegData *PrtCfg)
{
    u16 ConfigData1 = 0;
	u16 ConfigData2 = 0;
	u16 ConfigData3 = 0;  
    ConfigData1=PrtCfg->OTINT_Prt;
    ConfigData2=PrtCfg->OTINT_Dly;
    ConfigData3=PrtCfg->OTINT_Rls;
	if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, OTINT_TEM_PRT, ConfigData1, 1))    
    if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, OTINT_PRT_DLY, ConfigData2, 1))
    if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, OTINT_TEM_RTS, ConfigData3, 1))
    {
      
        return 1;
    }  
    return 0; 
}
//=============================================================================================
//函数名称:  u8 Read_BQ769XX_OTINT(bPrtRegData *PrtCfg)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  读取芯片高温保护参数
//注    意:  
//描    述： 
//=============================================================================================
u8 Read_BQ769XX_OTINT(bPrtRegData *PrtCfg)
{
    u16 ConfigData1 = 0;
	u16 ConfigData2 = 0;
	u16 ConfigData3 = 0;  
	if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, OTINT_TEM_PRT, &ConfigData1, 1))    
    if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, OTINT_PRT_DLY, &ConfigData2, 1))
    if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, OTINT_TEM_RTS, &ConfigData3, 1))
    {
        PrtCfg->OTINT_Prt=ConfigData1&0xff;
        PrtCfg->OTINT_Dly=ConfigData2&0xff;
        PrtCfg->OTINT_Rls=ConfigData3&0xff;
        return 1;
    }  
    return 0;
}
//=============================================================================================
//函数名称:  u8 Write_BQ769XX_UTINT(bPrtRegData *PrtCfg)
//输    入:  void
//输    出:  void
//功    能:  读充电高温度保护参数
//注    意:  
//描    述： 
//=============================================================================================
u8 Write_BQ769XX_UTINT(bPrtRegData *PrtCfg)
{
    u16 ConfigData1 = 0;
	u16 ConfigData2 = 0;
	u16 ConfigData3 = 0;  
    ConfigData1=PrtCfg->UTINT_Prt;
    ConfigData2=PrtCfg->UTINT_Dly;
    ConfigData3=PrtCfg->UTINT_Rls;
	if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, UTINT_TEM_PRT, ConfigData1, 1))    
    if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, UTINT_PRT_DLY, ConfigData2, 1))
    if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, UTINT_TEM_RTS, ConfigData3, 1))
    {
      
        return 1;
    }  
    return 0; 
}
//=============================================================================================
//函数名称:  u8 Read_BQ769XX_UTINT(bPrtRegData *PrtCfg)
//输    入:  void
//输    出:  void
//功    能:  读取芯片低温保护参数
//注    意:  
//描    述： 
//=============================================================================================
u8 Read_BQ769XX_UTINT(bPrtRegData *PrtCfg)
{
    u16 ConfigData1 = 0;
	u16 ConfigData2 = 0;
	u16 ConfigData3 = 0;  
	if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, UTINT_TEM_PRT, &ConfigData1, 1))   
    if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, UTINT_PRT_DLY, &ConfigData2, 1))
    if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, UTINT_TEM_RTS, &ConfigData3, 1))
    {
        PrtCfg->UTINT_Prt=ConfigData1&0xff;
        PrtCfg->UTINT_Dly=ConfigData2&0xff;
        PrtCfg->UTINT_Rls=ConfigData3&0xff;
        return 1;
    }  
    return 0;
}

//=============================================================================================
//函数名称:  u8 Write_BQ769XX_OTF(bPrtRegData *PrtCfg)
//输    入:  void
//输    出:  void
//功    能:  读充电高温度保护参数
//注    意:  
//描    述： 
//=============================================================================================
u8 Write_BQ769XX_OTF(bPrtRegData *PrtCfg)
{
    u16 ConfigData1 = 0;
	u16 ConfigData2 = 0;
	u16 ConfigData3 = 0;  
    ConfigData1=PrtCfg->OTF_Prt;
    ConfigData2=PrtCfg->OTF_Dly;
    ConfigData3=PrtCfg->OTF_Rls;
	if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, OTF_TEM_PRT, ConfigData1, 1))    
    if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, OTF_PRT_DLY, ConfigData2, 1))
    if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, OTF_TEM_RTS, ConfigData3, 1))
    {
      
        return 1;
    }  
    return 0; 
}
//=============================================================================================
//函数名称:  u8 Read_BQ769XX_OTF(bPrtRegData *PrtCfg)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//描    述： 
//=============================================================================================
u8 Read_BQ769XX_OTF(bPrtRegData *PrtCfg)
{
    u16 ConfigData1 = 0;
	u16 ConfigData2 = 0;
	u16 ConfigData3 = 0;  
	if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, OTF_TEM_PRT, &ConfigData1, 1))    
    if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, OTF_PRT_DLY, &ConfigData2, 1))
    if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, OTF_TEM_RTS, &ConfigData3, 1))
    {
        PrtCfg->OTF_Prt=ConfigData1&0xff;
        PrtCfg->OTF_Dly=ConfigData2&0xff;
        PrtCfg->OTF_Rls=ConfigData3&0xff;
        return 1;
    }  
    return 0;
}
//=============================================================================================
//函数名称:  u8 Write_BQ769XX_Recovery(bPrtRegData *PrtCfg)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//描    述： 
//=============================================================================================
u8 Write_BQ769XX_Recovery(bPrtRegData *PrtCfg)
{
    u16 ConfigData1 = 0;
	u16 ConfigData2 = 0;
    ConfigData1=PrtCfg->Rls_Dly;
    ConfigData2=PrtCfg->HWD_Dly;
	if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, PRT_RTS_DEL, ConfigData1, 1))    
    if(WriteAfeDataMemory(BQ769X2_DEV_ADDR, HWD_RTS_DEL, ConfigData2, 2))    
    {       
        return 1;
    }  
    return 0;
}
//=============================================================================================
//函数名称:  u8 CFG_BQ769XX_OTF(bPrtRegData *PrtCfg)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//描    述： 
//=============================================================================================
u8 Read_BQ769XX_Recovery(bPrtRegData *PrtCfg)
{
    u16 ConfigData1 = 0;
	u16 ConfigData2 = 0;
	if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, PRT_RTS_DEL, &ConfigData1, 1))    
    if(ReadAfeDataMemory(BQ769X2_DEV_ADDR, HWD_RTS_DEL, &ConfigData2, 2))    
    {
        PrtCfg->Rls_Dly=ConfigData1&0xff;
        PrtCfg->HWD_Dly=ConfigData2;
        return 1;
    }  
    return 0;
}

//=============================================================================================
//函数名称:  u8 Write_Set_PrtSetData(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//描    述： 
//=============================================================================================
u8 Write_Set_PrtSetData(void)
{
   bPrtRegData *PrtCfg=&wPrtRegData;
   if(Write_BQ769XX_EnPrt(PrtCfg))
   {
        return 1;
   }
    return 0;
}
//=============================================================================================
//函数名称:  u8 Write_Set_PrtSetData(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//描    述： 
//=============================================================================================
u8 Read_Set_PrtSetData(void)
{
   bPrtRegData *PrtCfg=&rPrtRegData;
   if(Read_BQ769XX_EnPrt(PrtCfg))
   {
        return 1;
   }
   return 0;
}
//=============================================================================================
//函数名称:  u8 Cmp_Set_PrtSetData(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//描    述： 
//=============================================================================================
u8 Cmp_Set_PrtSetData(void)
{
    if(wPrtRegData.ENA_PRT==rPrtRegData.ENA_PRT)
    if(wPrtRegData.ENB_PRT==rPrtRegData.ENB_PRT)
    if(wPrtRegData.ENC_PRT==rPrtRegData.ENC_PRT)
    {
        return 1;
    }
    return 0;
}
//=============================================================================================
//函数名称:  u8 Write_Vol_PrtRegData(bPrtRegData *PrtCfg))
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//描    述： 
//=============================================================================================
u8 Write_Vol_PrtRegData(void)
{    
    bPrtRegData *PrtCfg=&wPrtRegData;   
    if(Write_BQ769XX_CUV(PrtCfg))
//    if(Write_BQ769XX_COV(PrtCfg))
    {
       return 1; 
    }    
    return 0; 
}
//=============================================================================================
//函数名称:  u8 Read_Vol_PrtRegData(void))
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//描    述： 
//=============================================================================================
u8 Read_Vol_PrtRegData(void)
{
    bPrtRegData *PrtCfg=&rPrtRegData;
    if(Read_BQ769XX_CUV(PrtCfg))
//    if(Read_BQ769XX_COV(PrtCfg))
    {
        return 1;
    }
    return 0;
}
//=============================================================================================
//函数名称:  u8 Read_Vol_PrtRegData(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//描    述： 
//=============================================================================================
u8 Cmp_Vol_PrtRegData(void)
{
//    if(wPrtRegData.COV_Prt==rPrtRegData.COV_Prt)
//    if(wPrtRegData.COV_Dly==rPrtRegData.COV_Dly)
//    if(wPrtRegData.COV_Rls==rPrtRegData.COV_Rls)
    if(wPrtRegData.CUV_Prt==rPrtRegData.CUV_Prt)
    if(wPrtRegData.CUV_Dly==rPrtRegData.CUV_Dly)
    if(wPrtRegData.CUV_Rls==rPrtRegData.CUV_Rls)
    {
        return 1;
    }
    return 0;
}
//=============================================================================================
//函数名称:  u8 Write_Vol_PrtRegData(bPrtRegData *PrtCfg))
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//描    述： 
//=============================================================================================
u8 Write_Cur_PrtRegData(void)
{   
    bPrtRegData *PrtCfg=&wPrtRegData;
//    if(Write_BQ769XX_OCC(PrtCfg))
//    if(Write_BQ769XX_OCD1(PrtCfg))
//    if(Write_BQ769XX_OCD2(PrtCfg))
    if(Write_BQ769XX_OCD3(PrtCfg))
//    if(Write_BQ769XX_OCDRls(PrtCfg))
//    if(Write_BQ769XX_SCD(PrtCfg))
    {
       return 1; 
    }       
    return 0; 
}
//=============================================================================================
//函数名称:  u8 Read_Cur_PrtRegData(void))
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//描    述： 
//=============================================================================================
u8 Read_Cur_PrtRegData(void)
{
    bPrtRegData *PrtCfg=&rPrtRegData;
    //if(Read_BQ769XX_OCC(PrtCfg))
    //if(Read_BQ769XX_OCD1(PrtCfg))
    if(Read_BQ769XX_OCD2(PrtCfg))
    if(Read_BQ769XX_OCD3(PrtCfg))
    if(Read_BQ769XX_OCDRls(PrtCfg))
    if(Read_BQ769XX_SCD(PrtCfg))
    {
        return 1;
    }
    return 0;
}
//=============================================================================================
//函数名称:  u8 Cmp_Cur_PrtRegData(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//描    述： 
//=============================================================================================
u8 Cmp_Cur_PrtRegData(void)
{
//    if(wPrtRegData.OCC_Prt==rPrtRegData.OCC_Prt)
//    if(wPrtRegData.OCC_Dly==rPrtRegData.OCC_Dly)
//    if(wPrtRegData.OCC_Rls==rPrtRegData.OCC_Rls)

//    if(wPrtRegData.OCD1_Prt==rPrtRegData.OCD1_Prt)
//    if(wPrtRegData.OCD1_Dly==rPrtRegData.OCD1_Dly)
    
    if(wPrtRegData.OCD2_Prt==rPrtRegData.OCD2_Prt)
    if(wPrtRegData.OCD2_Dly==rPrtRegData.OCD2_Dly)
    
    if(wPrtRegData.OCD3_Prt==rPrtRegData.OCD3_Prt)
    if(wPrtRegData.OCD3_Dly==rPrtRegData.OCD3_Dly)
    
    if(wPrtRegData.OCD_Rls==rPrtRegData.OCD_Rls)

    if(wPrtRegData.SCD_Prt==rPrtRegData.SCD_Prt)
//    if(wPrtRegData.SCD_Dly==rPrtRegData.SCD_Dly)
//    if(wPrtRegData.SCD_Rls==rPrtRegData.SCD_Rls)
    {
        return 1;
    }
    return 0;
}
//=============================================================================================
//函数名称:  u8 Write_Tmp_PrtRegData(bPrtRegData *PrtCfg))
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//描    述： 
//=============================================================================================
//u8 Write_Tmp_PrtRegData(void)
//{    
//    //bPrtRegData *PrtCfg=&wPrtRegData;   
//    //if(Write_BQ769XX_OTC(PrtCfg))
//    //if(Write_BQ769XX_UTC(PrtCfg))
//    //if(Write_BQ769XX_OTD(PrtCfg))
//    //if(Write_BQ769XX_UTD(PrtCfg))
//    //if(Write_BQ769XX_OTF(PrtCfg))  
//    //if(Write_BQ769XX_UTINT(PrtCfg))
//    //if(Write_BQ769XX_OTINT(PrtCfg))   
////    {
////       return 1; 
////    }    
//    //return 0; 
//}
//=============================================================================================
//函数名称:  u8 Read_Tmp_PrtRegData(void))
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//描    述： 
//=============================================================================================
//u8 Read_Tmp_PrtRegData(void)
//{
//    //bPrtRegData *PrtCfg=&rPrtRegData;
////    if(Read_BQ769XX_OTC(PrtCfg))
////    if(Read_BQ769XX_UTC(PrtCfg))
////    if(Read_BQ769XX_OTD(PrtCfg))
////    if(Read_BQ769XX_UTD(PrtCfg))
//    //if(Read_BQ769XX_OTF(PrtCfg))    
////    if(Read_BQ769XX_UTINT(PrtCfg))
////    if(Read_BQ769XX_OTINT(PrtCfg))
////    {
////        return 1;
////    }
////    return 0;
//}
//=============================================================================================
//函数名称:  u8 Cmp_Tmp_PrtRegData(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//描    述： 
//=============================================================================================
u8 Cmp_Tmp_PrtRegData(void)
{
//    if(wPrtRegData.OTC_Prt==rPrtRegData.OTC_Prt)
//    if(wPrtRegData.OTC_Dly==rPrtRegData.OTC_Dly)
//    if(wPrtRegData.OTC_Rls==rPrtRegData.OTC_Rls)
//    
//    if(wPrtRegData.UTC_Prt==rPrtRegData.UTC_Prt)
//    if(wPrtRegData.UTC_Dly==rPrtRegData.UTC_Dly)
//    if(wPrtRegData.UTC_Rls==rPrtRegData.UTC_Rls)
//    
//    if(wPrtRegData.OTD_Prt==rPrtRegData.OTD_Prt)
//    if(wPrtRegData.OTD_Dly==rPrtRegData.OTD_Dly)
//    if(wPrtRegData.OTD_Rls==rPrtRegData.OTD_Rls)
//    
//    if(wPrtRegData.UTD_Prt==rPrtRegData.UTD_Prt)
//    if(wPrtRegData.UTD_Dly==rPrtRegData.UTD_Dly)
//    if(wPrtRegData.UTD_Rls==rPrtRegData.UTD_Rls)
    
//    if(wPrtRegData.OTF_Prt==rPrtRegData.OTF_Prt)
//    if(wPrtRegData.OTF_Dly==rPrtRegData.OTF_Dly)
//    if(wPrtRegData.OTF_Rls==rPrtRegData.OTF_Rls)
    {
        return 1;
    }
//    return 0;
}

//=============================================================================================
//函数名称:  u8 Set_Prt_PrtSetData(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//描    述： 
//=============================================================================================
u8 Set_Prt_PrtSetData(void)
{
    if(Write_Set_PrtSetData())
    if(Read_Set_PrtSetData())
    if(Cmp_Set_PrtSetData())
    {
        return 1;
    }
    return 0;
}
//=============================================================================================
//函数名称:  u8 Set_Vol_PrtRegData(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//描    述： 
//=============================================================================================
u8 Set_Vol_PrtRegData(void)
{      
    if(EnterConfigUpdate())  
    if(Write_Vol_PrtRegData())    
    if(Read_Vol_PrtRegData())
    if(Cmp_Vol_PrtRegData())
    if(ExitConfigUpdate())
    {
        return 1;
    }   
    return 0;
}
//=============================================================================================
//函数名称:  u8 Set_Tmp_PrtRegData(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//描    述： 
//=============================================================================================
u8 Set_Tmp_PrtRegData(void)
{   
    if(EnterConfigUpdate())
//    if(Write_Tmp_PrtRegData())   
//    if(Read_Tmp_PrtRegData())
//    if(Cmp_Tmp_PrtRegData())
    if(ExitConfigUpdate())
    {
        return 1;
    }   
    return 0;
}
//=============================================================================================
//函数名称:  u8 Set_Cur_PrtRegData(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//描    述： 
//=============================================================================================
u8 Set_Cur_PrtRegData(void)
{    
    if(EnterConfigUpdate())
    if(Write_Cur_PrtRegData())    
    if(Read_Cur_PrtRegData())
    if(Cmp_Cur_PrtRegData())
    if(ExitConfigUpdate())
    {
        return 1;
    }   
    return 0;
}
//=============================================================================================
//函数名称:  u8 Check_BQ769X2_PrtVolData(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//描    述： 
//=============================================================================================
//u8 Check_BQ769X2_PrtVolData(void)
//{    
////    return Chk_Copy_PrtVolData();
//}
//=============================================================================================
//函数名称:  u8 Write_BQ769X2_PrtVolData(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//描    述： 
//=============================================================================================
u8 Write_BQ769X2_PrtVolData(void)
{   
    return Set_Vol_PrtRegData();
}
//=============================================================================================
//函数名称:  u8 Check_BQ769X2_PrtTmpData(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//描    述： 
//=============================================================================================
//u8 Check_BQ769X2_PrtTmpData(void)
//{    
////    return Chk_Copy_PrtTmpData();
//}
//=============================================================================================
//函数名称:  u8 Write_BQ769X2_PrtTmpData(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//描    述： 
//=============================================================================================
u8 Write_BQ769X2_PrtTmpData(void)
{        
    return Set_Tmp_PrtRegData();
}
//=============================================================================================
//函数名称:  u8 Check_BQ769X2_PrtCurData(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//描    述： 
//=============================================================================================
//u8 Check_BQ769X2_PrtCurData(void)
//{    
////    return Chk_Copy_PrtCurData();
//}
//=============================================================================================
//函数名称:  u8 Write_BQ769X2_PrtTmpData(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//描    述： 
//=============================================================================================
u8 Write_BQ769X2_PrtCurData(void)
{       
    return Set_Cur_PrtRegData();
}
//=============================================================================================
//函数名称:  u8 Check_BQ769X2_PrtAllData(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//描    述： 
//=============================================================================================
u8 Check_BQ769X2_PrtAllData(void)
{
//    if(Chk_Copy_PrtSetData())
//    if(Chk_Copy_PrtVolData())
   //if(Chk_Copy_PrtTmpData())
//    if(Chk_Copy_PrtCurData())
//    {
//        return 1;
//    }
    return 0;
}
//=============================================================================================
//函数名称:  u8 Write_BQ769X2_PrtTmpData(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//描    述： 
//=============================================================================================
u8 Write_BQ769X2_PrtAllData(void)
{
    if(EnterConfigUpdate())
//    if(Write_Set_PrtSetData())
//    if(Write_Vol_PrtRegData())
    if(Write_Cur_PrtRegData())
//    if(Write_Tmp_PrtRegData())    
//    if(Read_Set_PrtSetData())
//    if(Read_Vol_PrtRegData())
//    if(Read_Cur_PrtRegData())
//    if(Read_Tmp_PrtRegData())
//    if(Cmp_Set_PrtSetData())
//    if(Cmp_Vol_PrtRegData())
//    if(Cmp_Cur_PrtRegData())
//    if(Cmp_Tmp_PrtRegData())
    if(ExitConfigUpdate())
    {
        return 1;
    }    
    return 0;
}
//===========================文件结束==============================================================
