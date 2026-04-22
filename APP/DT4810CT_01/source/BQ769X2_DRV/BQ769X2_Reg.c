//=============================================================================
//                           欣旺达电子股份有限公司
//                               研发中心一部        
//-----------------------------------------------------------------------------
//文件名称: BQ769X2_Reg.c
//文件标识:
//摘要    : 配置数据--批量数据转换--写到结构体 
//          数据正确返回1；反之数据非法 返回 0；
//-----------------------------------------------------------------------------
//当前版本:	
//作者    :	 孔凡国
//完成日期:  2020-03-19
//-----------------------------------------------------------------------------
//取代版本:
//原作者  :
//完成日期:
//=============================================================================
//=============================================================================
//包含的头文件
//=============================================================================
#include "AFEManage.h"
#include "Data.h"
#include "BQ769X2_Reg.h"
//=============================================================================
//全局变量定义
//=============================================================================
//=============================================================================
//静态函数申明
//=============================================================================

//=============================================================================
//接口函数定义
//=============================================================================
u8 Copy_EnPrt_CfgRegData(bPrtRegData *CfgData);
//u8 Copy_Vol_RegData(tVolCfgType *CfgData);
//u8 Copy_Tmp_RegData(tTempCfgType *CfgData);
//u8 Copy_Cur_RegData(tCurCfgType *CfgData,u16 Res);
//=============================================================================
//函数名称: u8 Chk_Copy_PrtSetData(void)
//输入参数: 
//输出参数: 
//返回值  : 
//功能描述: 
//注意事项:
//=============================================================================
u8 Chk_Copy_PrtSetData(void)
{   
    if(Copy_EnPrt_CfgRegData(&wPrtRegData))
    {
        return 1;
    }
    return 0;
}
//=============================================================================
//函数名称: u8 Chk_Copy_PrtVolData(void)
//输入参数: 
//输出参数: 
//返回值  : 
//功能描述: 
//注意事项:
//=============================================================================
//u8 Chk_Copy_PrtVolData(void)
//{       
//   tVolCfgType *CfgData=&VolCfg;
//   if(Copy_Vol_RegData(CfgData))   
//   {
//        return 1;
//   }  
//   return 0;
//}
//=============================================================================
//函数名称: u8 Chk_Copy_PrtTmpData(void)
//输入参数: 
//输出参数: 
//返回值  : 
//功能描述: 
//注意事项:
//=============================================================================
//u8 Chk_Copy_PrtTmpData(void)
//{      
//   tTempCfgType *CfgData=&TempCfg;
//   if(Copy_Tmp_RegData(CfgData))  
//   {
//       return 1;
//   }
//   return 0;
//}
//=============================================================================
//函数名称: u8 Chk_Copy_PrtCurData(void)
//输入参数: 
//输出参数: 
//返回值  : 
//功能描述: 
//注意事项:
//=============================================================================
//u8 Chk_Copy_PrtCurData(void)
//{      
//    u16 Res=Get_Pack_Rsense();
//    tCurCfgType *CfgData=&CurCfg;    
//    if(Copy_Cur_RegData(CfgData,Res)) 
//    {
//        return 1;
//    }
//    return 0;
//}

//=============================================================================
//函数名称: u8 Copy_EnPrt_CfgRegData(bPrtRegData *CfgData)
//输入参数: 
//输出参数: 
//返回值  : void
//功能描述: 设置保护使能
//注意事项: 
//=============================================================================
u8 Copy_EnPrt_CfgRegData(bPrtRegData *CfgData)
{
    u8 Temp1=0/*,Temp2=0,Temp3=0*/;
    
    Temp1|=PTR_ENA_SCD | PTR_ENA_OCD2 | PTR_ENA_OCD1 | PTR_ENA_OCC;   
    Temp1|=PTR_ENA_COV;

//    Temp2|=PTR_ENB_OTF | PTR_ENB_OTINT | PTR_ENB_OTD | PTR_ENB_OTC;
//    Temp2|=PTR_ENB_UTINT | PTR_ENB_UTD | PTR_ENB_UTC ;

//    Temp3|=PTR_ENC_OCD3;
    //Temp3|=PTR_ENC_OCD3 | PTR_ENC_SCDL | PTR_ENC_OCDL | PTR_ENC_COVL;
    //Temp3|=PTR_ENC_PTO  | PTR_ENC_HWDF;

    CfgData->ENA_PRT=Temp1;
//    CfgData->ENB_PRT=Temp2;
//    CfgData->ENC_PRT=Temp3;
    return 1;
}
//=============================================================================
//函数名称: u8 Copy_CUV_PrtRegData(s8* MosTemp)
//输入参数: 
//输出参数: 
//返回值  : void
//功能描述: 电压单位mV，时间单位1s
//注意事项: 四舍五入
//=============================================================================
//u8 Copy_CUV_PrtRegData(tVolCfgType *CfgData)
//{
//   u32 Temp; 
//    //计算欠压保护阀值
//    Temp=CfgData->VolCellHardUVPrt;
//    Temp=(Temp*10+254)/506;      
//    if((Temp<20)||(Temp>90))
//    {
//        return 0;
//    }     
//    wPrtRegData.CUV_Prt=Temp;


//    //计算欠压保护延时    
//    Temp=CfgData->DlyCellHardUVPrtWrn; //时间单位1s
//    Temp=Temp*1000; //时间单位ms
//    if(Temp<10)
//    {
//        return 0;
//    }
//    Temp=((Temp-10)*10+17)/33;  
//    if((Temp<1)||(Temp>2047))
//    {
//        return 0;
//    }
//    wPrtRegData.CUV_Dly=Temp;  

//  
//    //计算欠压恢复值
//    Temp=CfgData->VolCellHardUVPrtRls;
//    if(CfgData->VolCellHardUVPrt>Temp)
//    {
//        return 0;
//    }
//    Temp=Temp-CfgData->VolCellHardUVPrt;    
//    Temp=(Temp*10+254)/506;
//    if((Temp<2)||(Temp>20))
//    {
//        return 0;
//    }
//    wPrtRegData.CUV_Rls=Temp;
//    return 1;
//}
//=============================================================================
//函数名称: u8 Copy_CUV_PrtRegData(s8* MosTemp)
//输入参数: 
//输出参数: 
//返回值  : void
//功能描述: 电压单位mV，时间单位1s
//注意事项: 四舍五入
//=============================================================================
//u8 Copy_COV_PrtRegData(tVolCfgType *CfgData)
//{
//    u32 Temp;  
//    //计算过压保护阀值
//    Temp=CfgData->VolCellHardOVPrt;
//    Temp=(Temp*10+254)/506;  
//    
//    if((Temp<20)||(Temp>110))
//    {
//        return 0;
//    }     
//    wPrtRegData.COV_Prt=Temp;


//    //计算过压保护延时    
//    Temp=CfgData->DlyCellOVPrt1; //时间单位1s
//    Temp=Temp*1000; //时间单位ms
//    if(Temp<10)
//    {
//        return 0;
//    }
//    Temp=((Temp-10)*10+17)/33;  
//    if((Temp<1)||(Temp>2047))
//    {
//        return 0;
//    }
//    wPrtRegData.COV_Dly=Temp;

//    
//    //计算过压恢复值
//    Temp=CfgData->VolCellOVPrtRls;
//    if(CfgData->VolCellHardOVPrt<Temp)
//    {
//        return 0;
//    }
//    Temp=CfgData->VolCellHardOVPrt-Temp;    
//    Temp=(Temp*10+254)/506;
//    if((Temp<2)||(Temp>20))
//    {
//        return 0;
//    }
//    wPrtRegData.COV_Rls=Temp;
//    return 1;
//}
//=============================================================================
//函数名称: u8 Copy_OTC_PrtRegData(tTempCfgType *CfgData)
//输入参数: 
//输出参数: 
//返回值  : 
//功能描述: 
//注意事项:  温度单位度℃-+时间单位1s
//=============================================================================
//u8 Copy_OTC_PrtRegData(tTempCfgType *CfgData)
//{
//    s16 Temp;
//    u16 Time;
//    //充电高温保护阀值 
//    Temp=CfgData->ChgHardHighTempPrt;
//    if((Temp<-40)||(Temp>120))
//    {
//        return 0;
//    }
//    wPrtRegData.OTC_Prt=Temp;    

//    //充电高温保护延时
//    Time=CfgData->DlyChgHighTPrtWrn; //时间单位1S    
//    if(Time>255)
//    {
//        return 0;
//    }
//    wPrtRegData.OTC_Dly=Time;
//    

//    //充电高温保恢复阀值
//    Temp=CfgData->ChgHighTempPrtRls;
//    if((Temp<-40)||(Temp>120))
//    {
//        return 0;
//    }
//    wPrtRegData.OTC_Rls=Temp;

//    return 1;
//}
//=============================================================================
//函数名称: void Copy_UTC_PrtRegData(tTempCfgType *CfgData)
//输入参数: 
//输出参数: 
//返回值  : 
//功能描述: 
//注意事项:温度单位度℃-+时间单位1s
//=============================================================================
//u8 Copy_UTC_PrtRegData(tTempCfgType *CfgData)
//{
//    s16 Temp;
//    u16 Time;
//    //充电低温保护阀值
//    Temp=CfgData->ChgHardLowTempPrt;
//    if((Temp<-40)||(Temp>120))
//    {
//        return 0;
//    }
//    wPrtRegData.UTC_Prt=Temp;
//    //充电低温保护延时
//    Time=CfgData->DlyChgLowTPrtWrn; //时间单位1S   
//    if(Time>255)
//    {
//        return 0;
//    }
//    wPrtRegData.UTC_Dly=Time;
//    //充电低温保恢复阀值
//    Temp=CfgData->ChgLowTempPrtRls;
//    if((Temp<-40)||(Temp>120))
//    {
//        return 0;
//    }
//    wPrtRegData.UTC_Rls=Temp;
//    return 1;
//}

//=============================================================================
//函数名称: u8 Copy_OTD_PrtRegData(tTempCfgType *CfgData)
//输入参数: 
//输出参数: 
//返回值  : 
//功能描述: 
//注意事项:温度单位度℃-+时间单位1s
//=============================================================================
//u8 Copy_OTD_PrtRegData(tTempCfgType *CfgData)
//{
//    s16 Temp;
//    u16 Time;
//    //放电过温保护阀值
//    Temp=CfgData->DisHardHighTempPrt;
//    if((Temp<-40)||(Temp>120))
//    {
//        return 0;
//    }
//    wPrtRegData.OTD_Prt=Temp;

//    //放电过温保护延时
//    Time=CfgData->DlyDisHighTPrtWrn; //时间单位1S    
//    if(Time>255)
//    {
//        return 0;
//    }
//    wPrtRegData.OTD_Dly=Time;

//    //放电过温保护恢复值
//    Temp=CfgData->DisHighTempPrtRls;
//    Time=Time/1000;
//    if((Temp<-40)||(Temp>120))
//    {
//        return 0;
//    }
//    wPrtRegData.OTD_Rls=Temp;
//    return 1;
//}

//=============================================================================
//函数名称: u8 Copy_UTD_PrtRegData(tTempCfgType *CfgData)
//输入参数: 
//输出参数: 
//返回值  : 
//功能描述: 
//注意事项:温度单位度℃-+时间单位1s
//=============================================================================
//u8 Copy_UTD_PrtRegData(tTempCfgType *CfgData)
//{
//    s16 Temp;
//    u16 Time;
//    //放电低温保护阀值
//    Temp=CfgData->DisHardLowTempPrt;
//    if((Temp<-40)||(Temp>120))
//    {
//        return 0;
//    }
//    wPrtRegData.UTD_Prt=Temp;
//    
//    //放电低温保护延时
//    Time=CfgData->DlyDisLowTPrtWrn; //时间单位1S   
//    if(Time>255)
//    {
//        return 0;
//    }
//    wPrtRegData.UTD_Dly=Time;
//    //放电低温保护恢复值
//    Temp=CfgData->DisLowTempPrtRls;
//    if((Temp<-40)||(Temp>120))
//    {
//        return 0;
//    }
//    wPrtRegData.UTD_Rls=Temp;
//    return 1;
//}
//=============================================================================
//函数名称: u8 Copy_OTF_PrtRegData(tTempCfgType *CfgData)
//输入参数: 
//输出参数: 
//返回值  : 
//功能描述: 
//注意事项:温度单位度℃-+时间单位1s
//=============================================================================
//u8 Copy_OTF_PrtRegData(tTempCfgType *CfgData)
//{
//    s16 Temp; 
//    u16 Time;
//    //MOS高温保护阀值
//    Temp=CfgData->TempHardMosHTPrt;
//    if(Temp>150)
//    {
//        return 0;
//    }
//    wPrtRegData.OTF_Prt=Temp;
//   
//     //MOS高温保护延时
//    Time=CfgData->DlyMosHTPrtWrn; //时间单位1S   
//    if(Time>255)
//    {
//        return 0;
//    }
//    wPrtRegData.OTF_Dly=Time;    

//    //MOS高温保护恢复值值
//    Temp=CfgData->TempBatMosHTPrtRls;
//    if(Temp>255)
//    {
//        return 0;
//    }
//    wPrtRegData.OTF_Rls=Temp;
//    return 1; 
//}


//=============================================================================
//函数名称: u8 Copy_OTINT_PrtRegData(tTempCfgType *CfgData)
//输入参数: 
//输出参数: 
//返回值  : 
//功能描述: 
//注意事项:温度单位度℃-+时间单位1s
//=============================================================================
//u8 Copy_OTINT_PrtRegData(tTempCfgType *CfgData)
//{
//    s16 Temp; 
//    u16 Time;
//    //前端芯片高温保护阀值
//    Temp=CfgData->AfeHardHighTempPrt;
//    if(Temp>150)
//    {
//        return 0;
//    }
//    wPrtRegData.OTINT_Prt=Temp;
//   
//     //前端芯片高温保护延时
//    Time=CfgData->DlyAfeHardHighTemp; //时间单位1S   
//    if(Time>255)
//    {
//        return 0;
//    }
//    wPrtRegData.OTINT_Dly=Time;    

//    //前端芯片高温保护恢复值值
//    Temp=CfgData->AfeHardHighTempRls;
//    if(Temp>255)
//    {
//        return 0;
//    }
//    wPrtRegData.OTINT_Rls=Temp;
//    return 1; 
//}


//=============================================================================
//函数名称: u8 Copy_Vol_RegData(tVolCfgType *CfgData)
//输入参数: 
//输出参数: 
//返回值  : void
//功能描述: 电压单位mV，时间单位ms
//注意事项:
//=============================================================================
//u8 Copy_Vol_RegData(tVolCfgType *CfgData)
//{         
//   //if(Copy_COV_PrtRegData(CfgData))
//   if(Copy_CUV_PrtRegData(CfgData))
//   {
//        return 1;
//   }  
//   return 0;
//}
//=============================================================================
//函数名称: u8 Copy_Tmp_RegData(tTempCfgType *CfgData)
//输入参数: 
//输出参数: 
//返回值  : void
//功能描述: 电压单位mV，时间单位ms
//注意事项:
//=============================================================================
//u8 Copy_Tmp_RegData(tTempCfgType *CfgData)
//{      
//   //if(Copy_OTC_PrtRegData(CfgData))
//   //if(Copy_UTC_PrtRegData(CfgData))
//   //if(Copy_OTD_PrtRegData(CfgData))
//   //if(Copy_UTD_PrtRegData(CfgData))
//   //if(Copy_OTINT_PrtRegData(CfgData))
//   //if(Copy_UTINT_PrtRegData(CfgData))
//   //if(Copy_OTF_PrtRegData(CfgData))
//   {
//        return 1;
//   }
////   return 0;
//}
//=============================================================================
//函数名称: u8 Copy_Cur_RegData(tCurCfgType *CfgData,u16 Res)
//输入参数: 
//输出参数: 
//返回值  : void
//功能描述: 电压单位mV，时间单位ms
//注意事项:
//=============================================================================
//u8 Copy_Cur_RegData(tCurCfgType *CfgData,u16 Res)
//{        
////    if(Copy_OCC_PrtRegData(CfgData,Res))
////    if(Copy_OCD1_PrtRegData(CfgData,Res))
////    if(Copy_OCD2_PrtRegData(CfgData,Res))
//    if(Copy_OCD3_PrtRegData(CfgData,Res))
////    if(Copy_OCD_RlsRegData(CfgData,Res))
////    if(Copy_SCD_PrtRegData(CfgData,Res))
//    {
//        return 1;
//    }
//    return 0;
//}

//=======文件结束==============================================================
