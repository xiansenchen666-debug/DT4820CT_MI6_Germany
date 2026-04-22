#include "Data.h"
#include "EigenValue_Get.h"
#include "AFEManage.h"
#include "Protect.h"
#include "SOC_Middleware.h"
#include "BSPFlash.h"
#include "Crclib.h"
//==============================================================================
//全局变量定义
//==============================================================================
u8  gWorkState = eIdle;
//输出信息数据定义
u8 gPackData[LEN_PACK_DATA] = {0};
u8 gVoltData[LEN_VOLT_DATA] = {0};
u8 gCurData[LEN_CUR_DATA] = {0};
u8 gTempData[LEN_TEMP_DATA] = {0};
u8 gSOCData[LEN_SOC_DATA] = {0};

//输入参数配置定义
u8 gManuParaCfg[LEN_MANU_PARA] = {0};   //工厂参数
static u16 sStaConfig = 0;
u16 gSocCaliCmd = 0;
u16 gDreamSocCaliCmd = 0;
u8 gConfigParaTask = 0;                 //产线ID等参数配置

//输入参数配置定义
u32 gCommCmd = 0;
UserTestDataTypeDef gUserTestData = {0};
t_Time tTimeCurrent;
//==============================================================================
//静态函数申明
//==============================================================================
//===================================================================
//函数名称: static void GetConfigPara(void)
//输入参数: void
//输出参数: void
//功能描述: 获取配置参数
//注意事项: void
//===================================================================
static void GetConfigPara(void);

///*升级跳转指令*/
//u8 gUpgradeCmd = 0;

//===================================================================
//函数名称: u8 DBC_Code(u8 eByte)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述:
//注意事项: 十六进制转十进制
//===================================================================
u8 DBC_Code(u8 eByte)
{
    u8 eDBC = 0,eHigh=0,eLow=0;

    eHigh = (eByte & 0xf0)>>4;
    eLow  = (eByte & 0x0f);

    eDBC = eHigh*10+eLow;

    return eDBC;
}

//===================================================================
//函数名称: u8 Hex_Code(u8 eNum)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述:
//注意事项: 十进制转十六进制
//===================================================================
u8 Hex_Code(u8 eNum)
{
    u8 eHex = 0;

    eHex = (0 | ((eNum / 10) << 4)) | (eNum % 10);

    return eHex;
}

//===================================================================
//函数名称: u8 SetRTCTime(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述:
//注意事项: 时间设置
//===================================================================
void SetRTCTime(t_Time tm)
{
    RTC_TimeType sTime;
    RTC_DateType sDate;

    sDate.WeekDay = tm.week;
    sDate.Month =tm.month;
    sDate.Date =  tm.day;
    sDate.Year = tm.year;

    if (RTC_SetDate(RTC_FORMAT_BIN, &sDate) == ERROR)
    {
        return ;
    }

    sTime.Hours = tm.hour;
    sTime.Minutes = tm.minute;
    sTime.Seconds = tm.second;
    sTime.H12 = RTC_PM_H12;
    if (RTC_ConfigTime(RTC_FORMAT_BIN, &sTime) == ERROR)
    {
        return ;
    }
}



//==========================================================================
//函数名称: void Upgrade_JumpBoot(void)
//输入参数:
//输出参数:
//返回值  :
//功能描述: 升级跳转到Boot
//注意事项:
//==========================================================================
void Upgrade_JumpBoot(void)
{
//    u32 i = 1000;

//    if(gUpgradeCmd == 1)
//    {
//        gUpgradeCmd = 0;

//        /*保存Flash参数*/
//        SOC_WriteEEPareTask(); //存储loopFlash的意义
//        /*复位*/
//        NVIC_SystemReset();

//        while(i--);
//    }
}




//===================================================================
//函数名称: void ParaConfigure(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 参数配置
//注意事项: void
//===================================================================
void ParaConfigure(void)
{
    u8 Result = FALSE;

    if(0 == gConfigParaTask)
    {
        GetConfigPara();
    }

    if(sStaConfig > CFG_FINISH_FLAG)
    {
        sStaConfig = 0;
    }

    if(gConfigParaTask & CFG_FINISH_FLAG)
    {
        if(GETBIT(gConfigParaTask, eConfigManu))
        {
            Result = FlashWritePara(MANU_FLASH, (u8*)MANU_PARA, LEN_MANU_PARA, ORIGINAL_TYPE);

            if(TRUE == Result)
            {
                Result = FlashWritePara(MANU_FLASH, (u8*)MANU_PARA, LEN_MANU_PARA, COPY_TYPE);
            }

            if(TRUE == Result)
            {
                sStaConfig |= 0x01 << eConfigManu;
            }

            CLRBIT(gConfigParaTask, eConfigManu);
        }

        if(CFG_FINISH_FLAG == sStaConfig)
        {
            if(TRUE == FlashWritePara(CONFIG_STA_FLASH, (u8*)(&sStaConfig), 2, ORIGINAL_TYPE))
            {
                FlashWritePara(CONFIG_STA_FLASH, (u8*)(&sStaConfig), 2, COPY_TYPE);
                GetConfigPara();
            }
        }
        else if(sStaConfig > CFG_FINISH_FLAG)
        {
            sStaConfig = 0;
        }
    }
    IWTDFeed();
}

//===================================================================
//函数名称: static void GetConfigPara(void)
//输入参数: void
//输出参数: void
//功能描述: 获取配置参数
//注意事项: void
//===================================================================
static void GetConfigPara(void)
{
    u8 Buffer[LEN_SECTION] = {0};

    if(TRUE == FlashReadPara(CONFIG_STA_FLASH, Buffer, LEN_SECTION, ORIGINAL_TYPE))
    {
        memcpy(gManuParaCfg, Buffer + MANU_FLASH, LEN_MANU_PARA);
        sStaConfig = ((u16)(Buffer[1]) << 8) + Buffer[0];
        NoConfigPara = 0;
    }
    else
    {
        if(TRUE == FlashReadPara(CONFIG_STA_FLASH, Buffer, LEN_SECTION, COPY_TYPE))
        {
            memcpy(gManuParaCfg, Buffer + MANU_FLASH, LEN_MANU_PARA);
            sStaConfig = ((u16)(Buffer[1]) << 8) + Buffer[0];
            FlashWritePara(CONFIG_STA_FLASH, Buffer, LEN_SECTION - 2, ORIGINAL_TYPE);
            NoConfigPara = 0;
        }
        else
        {
            NoConfigPara = 1;
            sStaConfig = 0;
        }
    }
#ifdef SELF_SOC
    gCycleCount = gCycleCntCfg;
    gFullChrgCap = gFccConfig;
#endif
}

//==============================================================================
//函数名称: u8 FlashReadPara(u16 Addr, u8 *Data, u16 Length)
//输入参数: Addr 要写入Flash的起始编号
//		   Data 	    要写入的数据起始地址
//		   Length   要写入的数据长度
//输出参数: void
//功能描述: 读FLASH参数
//注意事项:
//==============================================================================
u8 FlashReadPara(u16 Addr, u8 *Data, u16 Length, u8 Type)
{
    u8 Buffer[LEN_SECTION] = {0};
    u32 StartAddr = 0;
    u16 IndexAddr = 0;
    u8 Result = FALSE;
    u16 CrcSave = 0;
    u16 CrcCalculate  = 0;

    if((Addr + Length  > LEN_SECTION) || (Data == NULL))
    {
        return FALSE;
    }

    switch(Type)
    {
    case ORIGINAL_TYPE:
        StartAddr = ORIGINAL_CFG;
        break;

    case COPY_TYPE:
        StartAddr = COPY_CFG;
        break;

    default:
        StartAddr = ORIGINAL_CFG;
        break;
    }

    IndexAddr = Addr;

    FlashReadSection(StartAddr, Buffer, LEN_SECTION);

    CrcSave = ((u16)(Buffer[LEN_SECTION - 1]) << 8) + Buffer[LEN_SECTION - 2];
    CrcCalculate = GetModbusCRC16(Buffer, LEN_SECTION - 2);

    if(CrcSave == CrcCalculate)
    {
        memcpy(Data, Buffer+IndexAddr, Length);
        Result = TRUE;
    }
    else
    {
        Result = FALSE;
    }

    if(TRUE == Result)
    {
        ErrReadFlash = 0;
    }
    else
    {
        ErrReadFlash = 1;
    }

    return Result;
}


//==============================================================================
//函数名称: u8 FlashWritePara(u16 Addr , u8* Data , u16 Length, u8 Type)
//输入参数: Addr 要写入Flash的起始编号
//		    Data 	    要写入的数据起始地址
//			Length   要写入的数据长度
//输出参数: void
//功能描述: 修改Flash参数
//注意事项:
//==============================================================================
u8 FlashWritePara(u16 Addr, u8* Data, u16 Length, u8 Type)
{
    u8 Buffer[LEN_SECTION] = {0};
    u32 StartAddr = 0;
    u16 IndexAddr = 0;
    u16 CrcCalculate  = 0;
    u8 Result = FALSE;

    if((Addr + Length  > LEN_SECTION) || (Data == NULL))
    {
        return FALSE;
    }

    switch(Type)
    {
    case ORIGINAL_TYPE:
        StartAddr = ORIGINAL_CFG;
        break;

    case COPY_TYPE:
        StartAddr = COPY_CFG;
        break;

    default:
        StartAddr = ORIGINAL_CFG;
        break;
    }

    IndexAddr = Addr;

    FlashReadSection(StartAddr, Buffer, LEN_SECTION);
    memcpy(Buffer + IndexAddr, Data, Length);

    CrcCalculate = GetModbusCRC16(Buffer, LEN_SECTION - 2);
    Buffer[LEN_SECTION - 1] = (u8)(CrcCalculate >> 8);
    Buffer[LEN_SECTION - 2] = (u8)(CrcCalculate & 0x00FF);

    Result = FlashWriteSection(StartAddr, Buffer, LEN_SECTION);

    if(TRUE == Result)
    {
        ErrWrtFlash = 0;
    }
    else
    {
        ErrWrtFlash = 1;
    }

    return Result;
}
