//=============================================================================
//				           欣旺达电子股份有限公�?
//                               研发中心软件�?
//-----------------------------------------------------------------------------
//文件名称: SOP_Middleware.c
//文件标识:
//摘要    :
//-----------------------------------------------------------------------------
//当前版本:
//作�?   :
//完成日期:
//-----------------------------------------------------------------------------
//取代版本:
//原作�? :
//完成日期:
//=============================================================================
#include "rtwtypes.h"
#include "General.h"
#include "Data.h"
//#include "LandeCanTrigfun.h"
#include "SOP_Middleware.h"
//#include "APP_SSM.h"
#include "PortCheck.h"

//static BatSlaveHeartBeatType sAllPackInfo[3];
//static int16_t parallMaxCurr = 0;	/*并联放电包的最大电�?/
//static int16_t parallMinCurr = 0;/*并联放电包的最小电�?/
//static uint8_t parallScnt = 0;/*并联放电包数*/
//static uint16_t parallMinSop = 0;/*并联放电最小SOP*/
//static uint16_t parallMaxSop = 0;/*并联放电最大SOP*/
/*每包实际放电能力*/
//static uint16_t currentRatio[30] = {0};

/*每包实际充电能力*/
//static uint16_t currentChrgRatio[30] = {0};

//static int16_t parallChrgMaxCurr = 0;	/*并联充电包的最大电�?/
//static int8_t parallChrgMaxCurrId = 0; /*并联充电最大电流包的ID*/
//static int16_t parallChrgMinCurr = 0;/*并联充电包的最小电�?/
//static uint8_t parallChrgScnt = 0;/*并联充电包数*/
//static uint16_t parallChrgMinSop = 0;/*并联充电最小SOP*/
//static uint16_t parallChrgMaxSop = 0;/*并联充电最大SOP*/
/********************************************************************************************************************
 * @name       AnalyseChrgCurrmux
 * @param      SlaveInfo: [各包信息]
 * @return
 * @retval
 * @brief     解析并联包的最大、平均电流、并联包�?
 * @attention
 * @author     赵宇�?
 *******************************************************************************************************************/
//static void AnalyseChrgCurrmux(BatSlaveHeartBeatType *SlaveInfo);
/********************************************************************************************************************
 * @name       Quick_Sort
 * @param      arr: [输入--数组]
**			 begin: [开始索引]
**			 end: [结束索引]
 * @return
 * @retval
 * @brief
 * @attention 后两个形参不能是无符号，会引发段错误，有时候会是负�?
 * @author     赵宇�?
 *******************************************************************************************************************/
static void Quick_Sort(uint16_t *arr, int32_t begin, int32_t end);
/********************************************************************************************************************
 * @name       SopEffectiveCheck
* @param      cmd: [1：放电模式；0：充电模式]
 * @return
 * @retval
 * @brief
 * @attention
 * @author     赵宇�?
 *******************************************************************************************************************/
//static void SopEffectiveCheck(uint8_t cmd);

/********************************************************************************************************************
 * @name       ChrgSopCalculate
 * @param      sopExpect: [总包累计允许放电SOP]
**			 SlaveInfo: [多包信息]
			sopLast:[上次计算出来的sop]
 * @return
 * @retval
 * @brief     根据各包实际充电能力输出SOP
 * @attention
 * @author     赵宇�?
 *******************************************************************************************************************/
//static u16 ChrgSopCalculate(u16 sopExpect, BatSlaveHeartBeatType *SlaveInfo, u16 sopLast);

//static u16 DiscSopCalculate(u16 sopExpect, BatSlaveHeartBeatType *SlaveInfo, u16 sopLast);
//static void AnalyseDiscCurrmux(BatSlaveHeartBeatType *SlaveInfo);

/********************************************************************************************************************
 * @name       ChrgSopTask100ms
 * @param      None
 * @return
 * @retval
 * @brief     计算多包并联充电SOP
 * @attention
 * @author     赵宇�?
 *******************************************************************************************************************/
void ChrgSopTask100ms(void)
{
//    static u16 sSopReal;
//    static u16 sSopExpect;
//    static u8 sCalcStep = 0;
//    u8 i;

//    /*限制单包允许充电电流最大为额定电流*/
//    for(i = 0; i < 3; i++)
//    {
//        if(gAllPositionInfo[i].ChrgLimt > 120)   //0.1A
//        {
//            gAllPositionInfo[i].ChrgLimt = 120;
//        }
//    }
//    memcpy(sAllPackInfo,gAllPositionInfo,3*sizeof(BatSlaveHeartBeatType));
//    //ACC且充电信号重�?
//    if((Get_Vsx_CHG_CMD() == (uint8_t)DEF_SSM_NO_ACTIVE) && (Get_Vsx_ACC_State() == (uint8_t)DEF_SSM_NO_ACTIVE))
//    {
//        sCalcStep = 0;
//    }
//    switch(sCalcStep)
//    {
//    case 0:
//        sCalcStep = 1;
//        sSopReal = 0;
//        gRealCurrentChrgRatio = DEFAULT_VALUE;
//        break;

//    case 1:
//        SopEffectiveCheck(0);
//        AnalyseChrgCurrmux(sAllPackInfo);
//        sSopExpect = sAllPackInfo[0].ChrgLimt + sAllPackInfo[1].ChrgLimt + sAllPackInfo[2].ChrgLimt;
//        sSopReal = ChrgSopCalculate(sSopExpect, sAllPackInfo, sSopReal);
//        sSopReal > sSopExpect?(sSopReal = sSopExpect):0;
//        break;

//    default:
//        sCalcStep = 0;
//        sSopReal = 0;
//        break;
//    }

//    AllPackChrgLimitCurr = sSopReal;
}


/********************************************************************************************************************
 * @name       DiscSopTask100ms
 * @param      None
 * @return
 * @retval
 * @brief     多包并联放电SOP计算
 * @attention
 * @author     赵宇�?
 *******************************************************************************************************************/
void DiscSopTask100ms(void)
{

}

s32 ADValueToTempValue(u32 ADValue, u16 Unit)
{
//    s32 TempBuf;
//    s32 Temp1;
//    s32 Temp2;
//    u32 AD1;
//    u32 AD2;
////    u16 buff = 0;
//    u32 low = 0;
//    u32 high = LEN_TEMP_TABLE - 1;
//    
//    if(ADValue > TempVoltTable[0])
//    {
//        return(MIN_TEMP_TABLE - 1);  //低于最低温度，设为MIN_TEMP_TAB - 1
//    }

//    if(ADValue < TempVoltTable[LEN_TEMP_TABLE - 1])
//    {
//        return(MAX_TEMP_TABLE + 1);  //高于最高温度，设为MAX_TEMP_TABLE + 1
//    }
//    while(low < high)
//    {
//        TempBuf = (low + high) >> 1;  //(low+high)/2
//        if(ADValue != TempVoltTable[TempBuf])
//        {
//            if(ADValue < TempVoltTable[TempBuf])
//            {
//                low = TempBuf + 1;
//            }
//            else if(TempBuf > 1)
//            {
//                high = TempBuf - 1;
//            }
//            else
//            {
//                high = 0;
//            }
//        }
//        else
//        {
//            return((s8)TempBuf - TEMP_ZERO_OFFSET);//AD采样值刚好在表格�?
//        }
//    }

//    TempBuf = (low + high) >> 1;   //(low+high)/2

//    if(ADValue > TempVoltTable[TempBuf])
//    {
//        if(ADValue > (TempVoltTable[TempBuf] + TempVoltTable[TempBuf - 1]) / 2)
//        {
//            
//            
//            return ((s8)(TempBuf - 1) - TEMP_ZERO_OFFSET);
//        }
//        else
//        {
//            return ((s8)TempBuf - TEMP_ZERO_OFFSET);
//        }
//    }
//    else
//    {
//        if(ADValue > (TempVoltTable[TempBuf + 1] + TempVoltTable[TempBuf]) / 2)
//        {
//            return((s8)TempBuf - TEMP_ZERO_OFFSET);
//        }
//        else
//        {
//            return((s8)(TempBuf + 1) - TEMP_ZERO_OFFSET);
//        }
//    }
}

/********************************************************************************************************************
 * @name       ChargerMessageDeal
 * @param      None
 * @return
 * @retval
 * @brief     处理发送给充电器的信息
 * @attention 1s周期
 * @author     赵宇�?
 *******************************************************************************************************************/
void ChargerMessageDeal(void)
{
//    uint8_t i = 0;

//    gMinSoc = 100;

//    for(i=0; i<3; i++)
//    {
//        if((gAllPositionInfo[i].PackSta.BIT.PositionSta != ePOSITION_FREE) && (gAllPositionInfo[i].PackSta.BIT.WorkSta != DEF_eWork_IDLE))
//        {
//            /*计算并联单包最小soc*/
//            if(gMinSoc > gAllPositionInfo[i].Soc)
//            {
//                gMinSoc = gAllPositionInfo[i].Soc;
//            }
//        }
//    }
}

/********************************************************************************************************************
 * @name       SopEffectiveCheck
* @param      cmd: [1：放电模式；0：充电模式]
 * @return
 * @retval
* @brief     根据单包上传的报文判断是否满足继续并�?
 * @attention
 * @author     赵宇�?
 *******************************************************************************************************************/
//static void SopEffectiveCheck(uint8_t cmd)
//{
//    u8 i;

//    for(i = 0; i < 3; i++)
//    {
//        /*放电保护*/
//        if(cmd == 1)
//        {
//            if(0 == sAllPackInfo[i].PackSta.BIT.DiscAllowFlag)
//            {
//                sAllPackInfo[i].DiscLimt = 0;
//            }
//        }
//        /*充电保护*/
//        else
//        {
//            if(0 == sAllPackInfo[i].PackSta.BIT.ChrgAllowFlag)
//            {
//                sAllPackInfo[i].ChrgLimt = 0;
//            }
//        }
//    }

//    for(i = 0; i < 3; i++)
//    {
//        /*退出并联放�?/
//        if(cmd == 1)
//        {
//            if(DEF_eWork_Dischg != sAllPackInfo[i].PackSta.BIT.WorkSta)
//            {
//                sAllPackInfo[i].DiscLimt = 0;
//            }
//        }
//        /*空闲状态清零充电SOP*/
//        else
//        {
//            if(DEF_eWork_IDLE == sAllPackInfo[i].PackSta.BIT.WorkSta)
//            {
//                sAllPackInfo[i].ChrgLimt = 0;
//            }
//        }
//    }
//}



/********************************************************************************************************************
 * @name       AnalyseDiscCurrmux
 * @param      SlaveInfo: [各包信息]
 * @return
 * @retval
 * @brief     解析并联包的最大、平均电流、并联包�?
 * @attention
 * @author     赵宇�?
 *******************************************************************************************************************/




/********************************************************************************************************************
 * @name       Quick_Sort
 * @param      arr: [输入--数组]
**			 begin: [开始索引]
**			 end: [结束索引]
 * @return
 * @retval
 * @brief
 * @attention 后两个形参不能是无符号，会引发段错误，有时候会是负�?
 * @author     赵宇�?
 *******************************************************************************************************************/
static void Quick_Sort(uint16_t *arr, int32_t begin, int32_t end)
{
    int32_t i = begin;
    int32_t j = end;
    uint16_t tmp = arr[begin];

    if (begin < end)
    {
        while (i < j)
        {
            while((i < j) && (arr[j] >= tmp))
            {
                j--;
            }
            if(i < j)
            {
                arr[i++] = arr[j];
            }

            while(i < j && arr[i] < tmp)
            {
                i++;
            }
            if(i < j)
            {
                arr[j--] = arr[i];
            }
        }
        arr[i] = tmp;
        Quick_Sort(arr, begin, i - 1); // 递归调用
        Quick_Sort(arr, i + 1, end);
    }
}

#if 0
/********************************************************************************************************************
 * @name       DeleMaxMin
 * @param      arr: [输入--数组]
**			 len: [输入--数组长度]
 * @return
 * @retval
 * @brief     去掉最大值和最小值，最多去�?0�?
 * @attention
 * @author     赵宇�?
 *******************************************************************************************************************/
static uint8_t DeleMaxMin(uint16_t *arr, uint8_t len)
{
    uint16_t min = arr[0];
    uint16_t max = arr[len - 1];
    uint8_t i = 0;
    uint8_t deleNum = 0;

    while(i < len)
    {
        if((arr[i] == min) || (arr[i] == max))
        {
            arr[i] = 0;
            deleNum++;
            if(deleNum >= 10)
            {
                break;
            }
        }
        i++;
    }

    return (len - deleNum);
}
#endif

