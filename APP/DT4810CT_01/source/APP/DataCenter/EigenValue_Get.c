//=============================================================================
//				           浙江欣动能源科技有限公司
//                          产品研发部-软件部
//-----------------------------------------------------------------------------
/**
  ******************************************************************************
  * @file    EigenValue_Get.c
  * @author  Chris Tian
  * @brief
  ******************************************************************************
  * @attention   特征值获取，包括两部分：
  * 1.从BQ,ADC获取的电池原始数据_电压—温度-电流。
  * 2.由原始数据计算得出的极值等。
	*
  * 所有的采样原始值 和计算的特征值 都定义在EigenValue_Get ，模块化，解耦
  ******************************************************************************
**/
#include "EigenValue_Get.h"
#include "SOC_Middleware.h"
#include "AFEManage.h"
#include "BSPADC.h"
#include "Data.h"
#include "Calibrate.h"
#include "SystemCtrl.h"
#include "SystemInfo.h"
#include "SSM.h"
//===================================================================
//全局变量定义
//===================================================================
/*实时电压*/
u16 gVolt[CELL_NUM] = {0};
/*电芯实时温度*/
s8 gTemp[TEMP_NUM] = {25};
STR_CELLVOLT tVoltCharacter;
STR_CELLTEMP tTempCharacter;

/*AFE内部温度*/
s8 gInternalTemp = 0;

/*上位机显示的充电器电压*/
u32 gChargerVolt = 0;
///*实时充电器电压*/
//u32 gRealChgVolt = 0;


/*插入正常充电器*/
u8 gNomarlCharger = 0;

u8 gSoxInitCheckFlag_HisEng = 0;
u8 gSoxInitCheckFlag_HisCap = 0;

extern u8 gChrgSignal;



//=============================================================================
//全局变量定义
//=============================================================================
static const u16 TempVoltTable[131] =
{
    3023, 3010, 2996, 2982, 2967, 2952, 2936, 2920, 2903, 2886, 2868, //-30℃~-20℃
    2849, 2830, 2811, 2791, 2770, 2749, 2727, 2705, 2682, 2659,       //-19℃~-10℃
    2635, 2611, 2587, 2561, 2536, 2510, 2483, 2457, 2429, 2402,       //-9℃~-0℃
    2374, 2346, 2317, 2288, 2259, 2229, 2199, 2169, 2139, 2108,       //1℃~10℃
    2078, 2047, 2016, 1984, 1953, 1922, 1891, 1859, 1828, 1797,       //11℃~20℃
    1765, 1734, 1703, 1672, 1641, 1610, 1579, 1548, 1517, 1487,       //21℃~30℃
    1457, 1427, 1398, 1368, 1340, 1311, 1283, 1255, 1228, 1201,       //31℃~40℃
    1175, 1148, 1123, 1097, 1073, 1048, 1024, 1001, 978,  955,        //41℃~50℃
    933,  911,  890,  869,  848,  828,  808,  789,  770,  752,        //51℃~60℃
    734,  716,  699,  682,  666,  650,  634,  618,  603,  589,        //61℃~70℃
    574,  561,  547,  534,  521,  508,  496,  484,  472,  460,        //71℃~80℃
    449,  438,  428,  417,  407,  397,  388,  379,  370,  360,        //81℃~90℃
    352,  343,  335,  327,  320,  312,  304,  297,  290,  283         //91℃~100℃
};

//==============================================================================
//函数名称: static STR_STORE_TIME StoreTimeConversion(u32 sec)
//输入参数: 
//输出参数:
//返回值  : 
//功能描述: 
//注意事项: 
//==============================================================================
static STR_STORE_TIME StoreTimeConversion(u32 sec);



s8 TempSearchTab(u16 code);
//===================================================================
//函数名称: void Get_RealData_Volt_Curr_Temp(void))
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述:  50ms任务
//注意事项:  获取实时电压，电流，温度
//===================================================================
void Get_RealData_Volt_Curr_Temp(void)
{
    s16 Templ;
    u8 loop;
    /*获取AFE实时电压*/
    if(ErrCommBq)
    {
        uSysInfo_SampleFlag.BitData.VoltFlag = ACTIVE;
        for(loop=0; loop<CELL_NUM; loop++)
        {
            gVolt[loop]=2500;
        }
    }
    else
    {  
        if(Get_BQ769X2_ReadyState())   /*如果前端采样无效或电池数据异常则认为数据未就绪*/
        {
            uSysInfo_SampleFlag.BitData.VoltFlag = NO_ACTIVE;
            gVolt[0]=DirectCmdReg.CellVolatage[0];
            gVolt[1]=DirectCmdReg.CellVolatage[1];
            gVolt[2]=DirectCmdReg.CellVolatage[2];
            gVolt[3]=DirectCmdReg.CellVolatage[3];
            gVolt[4]=DirectCmdReg.CellVolatage[4];
            gVolt[5]=DirectCmdReg.CellVolatage[5];
            gVolt[6]=DirectCmdReg.CellVolatage[6];
            gVolt[7]=DirectCmdReg.CellVolatage[7];
            gVolt[8]=DirectCmdReg.CellVolatage[8];
            gVolt[9]=DirectCmdReg.CellVolatage[9];
            gVolt[10]=DirectCmdReg.CellVolatage[10];
            gVolt[11]=DirectCmdReg.CellVolatage[11];
            gVolt[12]=DirectCmdReg.CellVolatage[12];
        }
    }
    /*获取AFE实时电流*/
    if(ErrCommBq)
    {
        uSysInfo_SampleFlag.BitData.CurrFlag = ACTIVE;
       
    }
    else
    {
      uSysInfo_SampleFlag.BitData.CurrFlag = NO_ACTIVE; 
      gCurrent = ((s16)(DirectCmdReg.CC2Current))*CURRENT_UNIT;   //（1mΩ电阻）
    }
    if(ABS(gCurrent, 0) <= 10)
    {
        gCurrent = 0;
    }

    if(gCurrent < 0)
    {
        gACurValue= (u32)(-gCurrent);
    }
    else
    {
        gACurValue = (u32)gCurrent;
    }

    /*获取AFE电芯实时温度*/
    if(ErrCommBq)
    {
        uSysInfo_SampleFlag.BitData.TempFlag = ACTIVE; 
        gTemp[0]=25;
    }
    else
    {
         if(Get_BQ769X2_ReadyState())
         {
             uSysInfo_SampleFlag.BitData.TempFlag = NO_ACTIVE; 
            /*TS1--->gTemp[0],电芯温度*/
            Templ=DirectCmdReg.TS1Temp;
            Templ=(Templ-2735)/10;
            gTemp[0]=Templ;
         }
    }
    /*获取前端内部温度*/
    s16 inttemp;
    inttemp = DirectCmdReg.IntTemp;
    inttemp = (inttemp-2735)/10;
    gInternalTemp = inttemp;
}

//===================================================================
//函数名称: void Get_Cell_Temp_VOLT(void))
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述:  500ms任务
//注意事项:  获取实时MOS的温度
//===================================================================
void Get_Cell_Temp_VOLT(void)
{
    static u16 cellAdvalue = 0;
    cellAdvalue = ADC_DMA_GetSampleData( PRES_VOLTAGE_ADC_CHANNEL );
    gTemp[1] = TempSearchTab(cellAdvalue*3300/4096)+ gTempoffset;
}

//===================================================================
//函数名称: void Get_MOS_Temp_VOLT(void))
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述:  500ms任务
//注意事项:  获取实时MOS的温度
//===================================================================
void Get_MOS_Temp_VOLT(void)
{
    static u16 mosAdvalue = 0;
    mosAdvalue = ADC_DMA_GetSampleData( PRES_VOLTAGE_ADC1_CHANNEL );
    gMosTemp = TempSearchTab(mosAdvalue*3300/4096)+ gTempoffset;
}
//=============================================================================
//函数名称: void WorkStateJudge(u8* SysWorkSta，s32 Current, u16 FilterVal)
//输入参数: Current主回路电流，
//SysWorkSta系统工作状态存放缓存，FilterVal工作状态区分的滤波值
//输出参数: void
//功能描述: 根据主回路电流判断电池当前系统工作状态
//注意事项: void
//=============================================================================
void WorkStateJudge(u8* SysWorkSta, s32 Current, u16 FilterVal)
{
    if(ABS(Current, 0) >= FilterVal)
    {
        if(Current > 0)
        {
            *SysWorkSta = eCHRG;     //充电状态
        }
        else
        {
            *SysWorkSta = eDISCHRG;  //放电状态
        }
    }
    else
    {
        *SysWorkSta = eIdle;         //空闲状态
    }
}


//=============================================================================
//函数名称: void DealCellVolt(u16* Voltage, u8 Length)
//输入参数: *Voltage单节电压存放缓存，Length电芯单节节数，* tCharact特征//信息存放缓存，
//包括平均电压、总电压、最小电压、最大电压、最小电压通道、最大电压通//道
//输出参数: void
//功能描述: 由采样的单节电压整理出电压特征信息
//注意事项: void
//=============================================================================
void DealCellVolt(u16* Voltage, u8 Length,STR_CELLVOLT* tCharact)
{
    u8  i, ChMax, ChMin;
    u16 Max, Min, Avg;
    u32 Sum = 0;
    s16 sVolt[CELL_NUM];

    //Cell sampling cables cut unexpected
    memcpy((u8*)sVolt,(u8*)Voltage,(Length*2));
    for(i = 0; i < Length; i++)
    {
        //When the readback value is negative, reset the value as 0.3V instead.
        if(sVolt[i] <= SCELL_DISCONNECT_NEGATIVE)
        {
            Voltage[i] = 300;       //0.3V
        }
    }

    Max = Voltage[0];
    Min = Voltage[0];
    ChMax = 1;
    ChMin = 1;

    for(i = 0; i < Length; i++)
    {
        if(Voltage[i] > Max)
        {
            Max = Voltage[i];
            ChMax = i + 1;
        }

        if(Voltage[i] < Min)
        {
            Min = Voltage[i];
            ChMin = i + 1;
        }

        Sum += Voltage[i];
    }

    Avg = (u16)(Sum / Length);

    tCharact->SumVolt = Sum;
    tCharact->AvgVolt = Avg;
    tCharact->MinVolt = Min;
    tCharact->MaxVolt = Max;
    tCharact->MinVoltCh = ChMin;
    tCharact->MaxVoltCh = ChMax;
}
//=============================================================================
//函数名称: void SaveVoltToExternData(void)
//输入参数: void
//输出参数: void
//功能描述: 将电压特征信息保存到对外输出数据中
//注意事项: void
//=============================================================================
void SaveVoltToExternData(void)
{
    gVoltSum = tVoltCharacter.SumVolt;
    gVoltAvg = tVoltCharacter.AvgVolt;
    gVoltMin = tVoltCharacter.MinVolt;
    gVoltMax = tVoltCharacter.MaxVolt;
    gChVoltMin = tVoltCharacter.MinVoltCh;
    gChVoltMax = tVoltCharacter.MaxVoltCh;
}


//=============================================================================
//函数名称: void SaveTempToExternData(void)
//输入参数: void
//输出参数: void
//功能描述: 将温度特征信息保存到对外输出数据中
//注意事项: void
//=============================================================================
void SaveTempToExternData(void)
{
    static u8 sHistoryTempMaxCnt = 0;
    gTempAvg = tTempCharacter.AvgTemp;
    gTempMin = tTempCharacter.MinTemp;
    gTempMax = tTempCharacter.MaxTemp;
    gChTempMin = tTempCharacter.MinTempCh;
    gChTempMax = tTempCharacter.MaxTempCh;

    //历史最高温度
    if(0 == CellTempDisconn)
    {
        if(gTempMax > gHistoryTempMax)
        {
            sHistoryTempMaxCnt++;
            if(sHistoryTempMaxCnt > 10)
            {
                gHistoryTempMax = gTempMax;
                SETBIT32(gCommCmd, eUSR_HISTORY_TEMPMAX);
                sHistoryTempMaxCnt = 0;
            }
        }
        else
        {
            sHistoryTempMaxCnt = 0;
        }
    }
    else
    {
        sHistoryTempMaxCnt = 0;
    }
}

//1s任务
void HisDiscEnergy_Get(void)
{
    static u32 sDiscEnergy_mWs = 0;
    static u32 sCntRecord = 0;
//    u32 sTempData = 0;
    
    //用于旧电池包导入历史放电能量时（历史能量吞吐量），给该参数赋初值
    if(gSoxInitCheckFlag_HisEng)
    {
        gSoxInitCheckFlag_HisEng = 0;
        if((tSocPackInputInfo.Mxx_HisSumCycNum > 0)&&(gHisDisEnergy < (TotalEnergy*2)))
        {
            gHisDisEnergy = tSocPackInputInfo.Mxx_HisSumCycNum*TotalEnergy*2;
            SETBIT32(gCommCmd, eUSR_HISTORY_ENERGY);
        }
    }
    
    if(eDISCHRG == gWorkState)
    {
        sDiscEnergy_mWs += (gVoltSum *gACurValue/1000);//积分
        if(sDiscEnergy_mWs > (3600*1000/2)) //超过0.5Wh进行记录
        {
            gHisDisEnergy += sDiscEnergy_mWs/(3600*1000/2);
            sCntRecord += sDiscEnergy_mWs/(3600*1000/2);
            sDiscEnergy_mWs = sDiscEnergy_mWs%(3600*1000/2);
            
            if(sCntRecord > (20*2))//满20Wh更新累计值，防止记录过于频繁。 20Wh大约能放5~10分钟（54.6V，4A）
            {
                sCntRecord = sCntRecord % (20*2);
                SETBIT32(gCommCmd, eUSR_HISTORY_ENERGY);
            }
        }
    }
}

//1s任务
void HisDiscCapacity_Get(void)
{
    static u32 sDiscCapacity_mAs = 0;
    static u32 sCntRecord = 0;
    
    //用于旧电池包导入历史放电容量时（历史容量吞吐量），给该参数赋初值
    if(gSoxInitCheckFlag_HisCap)
    {
        gSoxInitCheckFlag_HisCap = 0;
        if((tSocPackInputInfo.Mxx_HisSumCycNum > 0)&&(gHisDisCapacity < TypicalCapacity))
        {
            gHisDisCapacity = tSocPackInputInfo.Mxx_HisSumCycNum*TypicalCapacity;
            SETBIT32(gCommCmd, eUSR_HISTORY_CAPACITY);
        }
    }
    
    if(eDISCHRG == gWorkState)
    {
        sDiscCapacity_mAs += gACurValue;                    //积分
        if(sDiscCapacity_mAs > 3600)                        //满1mAh累加
        {
            gHisDisCapacity += sDiscCapacity_mAs/3600;
            sCntRecord += sDiscCapacity_mAs/3600;
            sDiscCapacity_mAs = sDiscCapacity_mAs%3600;
            if(sCntRecord > 1000)                           //满1Ah更新累计值
            {
                sCntRecord = sCntRecord % 1000;
                SETBIT32(gCommCmd, eUSR_HISTORY_CAPACITY);
            }
        }
    }
    
}
//1s任务
void SelfDiscRate_Get(void)
{
    SlefDiscRate();
}
//1s任务
void ExtremeStoreTime_Get(void)
{
    STR_STORE_TIME time;
    static u16 sCntWorkRecord = 0;
    static u16 sCntLongWork = 0;
    
//    if((eCHRG != gWorkState)
//        && ( ((gTempMax >= 70)  && (gTempMax < 100)) 
//        ||   ((gTempMin <= -20) && (gTempMin > -30)) ))
    
    
    if(((eDISCHRG == gWorkState) && ( ((gTempMax >= 65)  && (gTempMax < 100)) || ((gTempMin <= -20) && (gTempMin > -30)) ))
        ||((eIdle == gWorkState) && ( ((gTempMax >= 60)  && (gTempMax < 100)) || ((gTempMin <= -20) && (gTempMin > -30)) )))
    {
        if(eRunPerm_AllRun == gRunPermission)
        {
            gExtremeStore_SecSum++;
            sCntWorkRecord++;
            if(sCntWorkRecord > 10*60)
            {
                sCntWorkRecord = 0;
                SETBIT32(gCommCmd, eUSR_HISTORY_EXTREME_STORE);
            }
        }
        
        if(eRunPerm_LongWake == gRunPermission)
        {
            sCntLongWork++;
            if(sCntLongWork >=6)
            {
                gExtremeStore_SecSum += 12*60;  //极端温度下，RTC精度较差，且差异性较大，测试数据显示约11~13min
                sCntLongWork = 0;
                SETBIT32(gCommCmd, eUSR_HISTORY_EXTREME_STORE);
            }
        }
        else
        {
            sCntLongWork = 0;
        }
    }
    
    if(gExtremeStore_SecSum >= 0x0FFFFFFF)
    {
        gExtremeStore_SecSum = 0x0FFFFFFF;
    }

    time = StoreTimeConversion(gExtremeStore_SecSum);
    gExtremeStoreTime_Year = time.year;
    gExtremeStoreTime_Mon = time.mon;
    gExtremeStoreTime_Day = time.day;
    gExtremeStoreTime_Hour = time.hour;
    gExtremeStoreTime_Min = time.min;
    gExtremeStoreTime_Sec = time.sec;
}
//100ms任务
void ExtremeChrgTime_Get(void)
{
    static u16 sCntRecord = 0;
    if( (CONNECT == gChrgSignal)&&(eCHRG == gWorkState)
        && ( ((gTempMax >= 45) && (gTempMax < 100))
        ||   ((gTempMin < 2)   && (gTempMin > -30)) ))
    {
        sCntRecord++;
        gExtremeChrgTime++;

        if(sCntRecord > 60*10)//累计1min进行记录
        {
            sCntRecord = sCntRecord % (60*10);
            SETBIT32(gCommCmd, eUSR_HISTORY_EXTREME_CHRG);
        }
    }
    if(gExtremeChrgTime > 65000*10)//客户协议是u16的数据，防止溢出
    {
        gExtremeChrgTime = 65000*10;
    }
}

//=============================================================================
//函数名称: void DealCellTemp(s8* Temperature, u8 Length, tTempOut* tCharact);
//输入参数: *Temperature 单通道采集电芯温度存放缓存，Length电芯温度采集通道数，
//*tTempCharact 温度特征信息存放缓存，包括平均温度、最低温度、最高温度、最低温度通道、
//最高温度通道
//输出参数: void
//功能描述: 由采样的电芯温度整理出的温度特征信息
//注意事项: void
//=============================================================================
void DealCellTemp(s8* Temperature, u8 Length,STR_CELLTEMP* tCharact)
{
    u8  i, ChMax, ChMin;
    s8  Max, Min, Avg;
    s16 Sum = 0;

    Max = Temperature[0];
    Min = Temperature[0];
    ChMax = 1;
    ChMin = 1;

    for(i = 0; i < Length; i++)
    {
        if(Temperature[i] > Max)
        {
            Max = gTemp[i];
            ChMax = i + 1;
        }

        if(Temperature[i] < Min)
        {
            Min = gTemp[i];
            ChMin = i + 1;
        }

        Sum += gTemp[i];
    }

    Avg = (s8)(Sum / Length);

    tCharact->AvgTemp = Avg;
    tCharact->MinTemp = Min;
    tCharact->MaxTemp = Max;
    tCharact->MinTempCh = ChMin;
    tCharact->MaxTempCh = ChMax;
}


//===================================================================
//函数名称: void Get_RealData_Volt_Curr_Temp(void))
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述:  50ms任务
//注意事项:  获取电压，电流，温度参数，特征值
//===================================================================
void EigenValue_Get(void)
{
    /*特征值获取（电流状态，极值等）*/
//    gCurrent = 0;//test=================
    WorkStateJudge(&gWorkState, gCurrent, 100);
    DealCellVolt(gVolt,CELL_NUM,&tVoltCharacter);
    SaveVoltToExternData();
}
//===================================================================
//函数名称: void TempValue_Get(void))
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 1s任务
//注意事项:  获取电压，电流，温度参数，特征值
//===================================================================
void TempValue_Get(void)
{
    DealCellTemp(gTemp, TEMP_NUM, &tTempCharacter);
    SaveTempToExternData();
}



//===================================================================
//函数名称: void DefaultParaInit(void)
//输入参数: void
//输出参数: void
//功能描述: 默认参数初始化
//注意事项: void
//===================================================================
void DefaultParaInit(void)
{
    memset(gPackData, 0, sizeof(gPackData));
    memset(gVoltData, 0, sizeof(gVoltData));
    memset(gCurData, 0, sizeof(gCurData));
    memset(gTempData, 0, sizeof(gTempData));
    memset(gManuParaCfg, 0, sizeof(gManuParaCfg));
    for(u8 i=0; i<CELL_NUM; i++)
    {
        gVolt[i]= 3600;
    }
    for(u8 l=0; l<TEMP_NUM; l++)
    {
        gTemp[l]= 25;
    }
    InitSocPackInfo();
    /*电芯设计容量初始化*/
    gPackCapacity = 10000;
}


//=============================================================================
//静态函数定义
//=============================================================================
//==============================================================================
//函数名称: static STR_STORE_TIME StoreTimeConversion(u32 sec)
//输入参数: 
//输出参数:
//返回值  : 
//功能描述: 
//注意事项: 
//==============================================================================
static STR_STORE_TIME StoreTimeConversion(u32 sec)
{
    STR_STORE_TIME time;

    time.year = ( sec / SEC_IN_1YEAR );
    time.mon  = (( sec % SEC_IN_1YEAR ) / SEC_IN_1MON );
    time.day  = (( sec % SEC_IN_1MON ) / SEC_IN_1DAY );
    time.hour = (( sec % SEC_IN_1DAY ) / SEC_IN_1HOUR );
    time.min  = (( sec % SEC_IN_1HOUR ) / SEC_IN_1MIN );
    time.sec  = sec % SEC_IN_1MIN;

    return time;
}

//==============================================================================
//函数名称: static s8 TempSearchTab(u16 code)
//输入参数: code是采集获取的电压值
//输出参数:
//返回值  : 查表获取的温度值
//功能描述: 使用采集的电压值，查找电压温度对应表获取温度值
//注意事项: 用二分法找到接近位置，再与前一个、后一个的值比较得到最接近的值
//==============================================================================
 s8 TempSearchTab(u16 code)
{
    u16 buff = 0;
    u8 low = 0;
    u8 high = LEN_TEMP_TABLE - 1;

    if(code > TempVoltTable[0])
    {
        return(MIN_TEMP_TABLE - 1);  //低于最低温度，设为MIN_TEMP_TAB - 1
    }

    if(code < TempVoltTable[LEN_TEMP_TABLE - 1])
    {
        return(MAX_TEMP_TABLE + 1);  //高于最高温度，设为MAX_TEMP_TABLE + 1
    }

    while(low < high)
    {
        buff = (low + high) >> 1;  //(low+high)/2
        if(code != TempVoltTable[buff])
        {
            if(code < TempVoltTable[buff])
            {
                low = buff + 1;
            }
            else if(buff > 1)
            {
                high = buff - 1;
            }
            else
            {
                high = 0;
            }
        }
        else
        {
            return((s8)buff - TEMP_ZERO_OFFSET);
        }
    }

    buff = (low + high) >> 1;   //(low+high)/2

    if(code > TempVoltTable[buff])
    {
        if(code > (TempVoltTable[buff] + TempVoltTable[buff - 1]) / 2)
        {
            return ((s8)(buff - 1) - TEMP_ZERO_OFFSET);
        }
        else
        {
            return ((s8)buff - TEMP_ZERO_OFFSET);
        }
    }
    else
    {
        if(code > (TempVoltTable[buff + 1] + TempVoltTable[buff]) / 2)
        {
            return((s8)buff - TEMP_ZERO_OFFSET);
        }
        else
        {
            return((s8)(buff + 1) - TEMP_ZERO_OFFSET);
        }
    }
}


/*计算电流平均值函数*/
s32 Current_average(s32 current)
{
   static s32 Current_data[10] = {0};
   static u8 Cnt = 0;
   s32 averagedata = 0;
	 static u8 Cntmove = 0;
   if(Cnt < 10)
	 {
			   Current_data[Cnt++] = current;
			   for(u8 i = 0; i < Cnt; i++)
			   {
			     averagedata = averagedata + Current_data[i];
			   }
		     averagedata = averagedata / Cnt;
				 return averagedata;
	 }
	 else
	 {
			   Current_data[Cntmove++] = current;
			   for(u8 i = 0; i < Cnt; i++)
			   {
			     averagedata = averagedata + Current_data[i];
			   }
				 averagedata = averagedata / Cnt;
				 if(Cntmove == Cnt)
				 {
				   Cntmove = 0;
				 }
				 return averagedata;
		}
}

