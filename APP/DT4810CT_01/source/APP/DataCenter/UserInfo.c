//=============================================================================
//				           欣旺达电子股份有限公司
//                               研发中心三部
//-----------------------------------------------------------------------------
//文件名称: UserInfo.c
//文件标识:
//摘要    : 客户协议数据
//-----------------------------------------------------------------------------
//当前版本: V1.00
//作者    : xzy
//完成日期:
//-----------------------------------------------------------------------------
//取代版本:
//原作者  :
//完成日期:
//=============================================================================
//=============================================================================
//包含的头文件
//=============================================================================
#include "CommonHead.h"
#include "BSPFLASH.h"
#include "BSPRTC.h"
#include "UartLoadApp.h"
#include "SystemInfo.h"
#include "Data.h"
#include "UserInfo.h"
#include "SystemMode.h"
#include "PortCheck.h"
#include "EigenValue_Get.h"
#include "ChgIntervalHandle.h"
#include "AFEManage.h"
//=============================================================================
//全局变量定义
//=============================================================================
t_LqProtocolCMD_0X02 	tUserCMD_02_UpVersion_Msg;
t_LqProtocolCMD_0X06    tUserCMD_06_ProtocolVersion_Msg;
t_LqProtocolCMD_0X20 	tUserCMD_20_Look_UTC_Time_Msg;
t_LqProtocolCMD_0X21 	tUserCMD_21_Cali_UTC_Time_Msg;
t_LqProtocolCMD_0X22    tUserCMD_22_BmsVersionData_Msg;
t_LqProtocolCMD_0X23    tUserCMD_23_BmsParameter_Msg;
t_LqProtocolCMD_0X24    tUserCMD_24_BMS_SN_Msg;
t_LqProtocolCMD_0X25    tUserCMD_25_BMS_ValueRest;
t_LqProtocolCMD_0X26     tUserCMD_26_BMS_CellVol;
char gClientModel_number[3] = "BU1";                    /* 型号编码 */
//=============================================================================
//静态函数声明
//=============================================================================
//=============================================================================
//静态函数声明
//=============================================================================
//=============================================================================
//函数名称: static uint16_t getBitFieldValue(uint16_t value, int startBit, int bitLength)
//输入参数: u16数值 起始位置0-15 bitLength位域长度
//输出参数: 
//返回值  : 
//功能描述: 提取u16指定位域的值
//注意事项:	例 提取Value的 bit0-4 , 输入Value,0,5
//=============================================================================
static uint16_t getBitFieldValue(uint16_t value, int startBit, int bitLength) {
    // 确保起始位和位长度在有效范围内
    if (startBit < 0 || startBit >= 16 || bitLength <= 0 || startBit + bitLength > 16) {
        return 0; // 或者可以抛出错误
    }

    // 通过位移和位掩码操作提取位域
    uint16_t mask = (1 << bitLength) - 1; // 创建一个只有低bitLength位为1的掩码
    value >>= startBit; // 将值右移，使得位域对齐到最低位
    value &= mask; // 应用掩码，只保留位域的值

    return value; // 返回位域的10进制值
}
//=============================================================================
//接口函数定义
//=============================================================================
//=============================================================================
//函数名称: void SystemInfoInit(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 用户数据初始化
//注意事项:
//=============================================================================
void UserInfoInit(void)
{   
	/*----------------初始化客户协议数据----------------*/
	memset(&tUserCMD_02_UpVersion_Msg, 0, sizeof(tUserCMD_02_UpVersion_Msg));
    memset(&tUserCMD_06_ProtocolVersion_Msg, 0, sizeof(tUserCMD_06_ProtocolVersion_Msg));
	memset(&tUserCMD_20_Look_UTC_Time_Msg, 0, sizeof(tUserCMD_20_Look_UTC_Time_Msg));
	memset(&tUserCMD_21_Cali_UTC_Time_Msg, 0, sizeof(tUserCMD_21_Cali_UTC_Time_Msg));	
	memset(&tUserCMD_22_BmsVersionData_Msg, 0, sizeof(tUserCMD_22_BmsVersionData_Msg));
	memset(&tUserCMD_23_BmsParameter_Msg, 0, sizeof(tUserCMD_23_BmsParameter_Msg));	
	memset(&tUserCMD_24_BMS_SN_Msg, 0, sizeof(tUserCMD_24_BMS_SN_Msg));
    tUserCMD_25_BMS_ValueRest.ReturnValue = 0;  /*默认值*/
    memset(&tUserCMD_26_BMS_CellVol, 0, sizeof(tUserCMD_26_BMS_CellVol));
}

//=============================================================================
//函数名称: void UserDataUpdate(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 用户数据更新
//注意事项:	周期100mS
//=============================================================================
void UserDataUpdate(void)
{
    u8 SelfDiscRateFilter1 = 0;
    u16 CapacityFilter1 = 0;
    u32 EnergyFilter1 = 0;
    static u32 UTC_TimeFilter1 = 0;
    RTC_Time UTC_TimeFilter2 = {0};
    u8 i = 0;
    u8 	transTemp = 0;	//客户协议中约束上传温度值为正数，0-255  表示-50到205摄氏度

    /***********************************CMD_02_查询设备固件版本********************************************/
    tUserCMD_02_UpVersion_Msg.SoftVersion._1 = 0;
    tUserCMD_02_UpVersion_Msg.SoftVersion._2 = 0;
    tUserCMD_02_UpVersion_Msg.SoftVersion._3 = gExternalVersion[0];
    tUserCMD_02_UpVersion_Msg.SoftVersion._4 = gExternalVersion[1];
    
    tUserCMD_02_UpVersion_Msg.HardVersion._1 = 0;
    tUserCMD_02_UpVersion_Msg.HardVersion._2 = 0;
    tUserCMD_02_UpVersion_Msg.HardVersion._3 = gExternalVersion[2];
    tUserCMD_02_UpVersion_Msg.HardVersion._4 = gExternalVersion[3];
    
    tUserCMD_02_UpVersion_Msg.Model_number._1 = gClientModel_number[0];
    tUserCMD_02_UpVersion_Msg.Model_number._2 = gClientModel_number[1];
    tUserCMD_02_UpVersion_Msg.Model_number._3 = gClientModel_number[2];
    /***********************************CMD_02_查询设备通讯协议版本********************************************/
    tUserCMD_06_ProtocolVersion_Msg.ProtocolVersion._1 = gProtocolVersion[0];
    tUserCMD_06_ProtocolVersion_Msg.ProtocolVersion._2 = gProtocolVersion[1];
    /********************************************CMD_20_查询UTC时间戳**************************************/
    UTC_TimeFilter2.year = tTimeCurrent.year + 2000;
    UTC_TimeFilter2.month = tTimeCurrent.month;
    UTC_TimeFilter2.day = tTimeCurrent.day;
    UTC_TimeFilter2.hour = tTimeCurrent.hour;
    UTC_TimeFilter2.minute = tTimeCurrent.minute;
    UTC_TimeFilter2.second = tTimeCurrent.second;
    UTC_TimeFilter1 = rtc_to_utc(UTC_TimeFilter2);
    tUserCMD_20_Look_UTC_Time_Msg.Query_UTC_Time._1 = UTC_TimeFilter1 >> 24;
    tUserCMD_20_Look_UTC_Time_Msg.Query_UTC_Time._2 = UTC_TimeFilter1 >> 16;
    tUserCMD_20_Look_UTC_Time_Msg.Query_UTC_Time._3 = UTC_TimeFilter1 >> 8;
    tUserCMD_20_Look_UTC_Time_Msg.Query_UTC_Time._4 = UTC_TimeFilter1 & 0xFF;
    /*************************************CMD_22_查询BMS版本号及生产日期命令*******************************/
    tUserCMD_22_BmsVersionData_Msg.SoftVersion._1 = 0;
    tUserCMD_22_BmsVersionData_Msg.SoftVersion._2 = 0;
    tUserCMD_22_BmsVersionData_Msg.SoftVersion._3 = gExternalVersion[0];
    tUserCMD_22_BmsVersionData_Msg.SoftVersion._4 = gExternalVersion[1];
    tUserCMD_22_BmsVersionData_Msg.HardVersion._1 = 0;
    tUserCMD_22_BmsVersionData_Msg.HardVersion._2 = 0;
    tUserCMD_22_BmsVersionData_Msg.HardVersion._3 = gExternalVersion[2];
    tUserCMD_22_BmsVersionData_Msg.HardVersion._4 = gExternalVersion[3];
    tUserCMD_22_BmsVersionData_Msg.Model_number._1 = gClientModel_number[0];
    tUserCMD_22_BmsVersionData_Msg.Model_number._2 = gClientModel_number[1];
    tUserCMD_22_BmsVersionData_Msg.Model_number._3 = gClientModel_number[2];
    tUserCMD_22_BmsVersionData_Msg.DateOfManufacture.year = getBitFieldValue(gFactureDate,9,7);
    tUserCMD_22_BmsVersionData_Msg.DateOfManufacture.month = getBitFieldValue(gFactureDate,5,4);
    tUserCMD_22_BmsVersionData_Msg.DateOfManufacture.day = getBitFieldValue(gFactureDate,0,5);
    /******************************************************CMD_23_BMS参数***********************************************/
    tUserCMD_23_BmsParameter_Msg.BatteryStatus.Reserve = 0;
    /*充电器在位状态*/
    tUserCMD_23_BmsParameter_Msg.BatteryStatus.ChargerState = gChrgSignal;
    /*客户特殊满电状态--------------充电器在位 且 满电(SOC100)*/
    if(eConnect == gChrgSignal &&  gSOC == 100)  
	{
        tUserCMD_23_BmsParameter_Msg.BatteryStatus.FullChgerState = 1;
	}
	else
	{
		tUserCMD_23_BmsParameter_Msg.BatteryStatus.FullChgerState = 0;
	}  
    /*健康状态 待处理 */
    tUserCMD_23_BmsParameter_Msg.BatteryStatus.BmsHealthState = 0;
    /*充电状态*/
    if(gWorkState == eCHRG && gChrgSignal == eConnect)  
	{
        tUserCMD_23_BmsParameter_Msg.BatteryStatus.BmsChgState = 1;
	}
	else
	{
		tUserCMD_23_BmsParameter_Msg.BatteryStatus.BmsChgState = 0;
	}
    /*SOC*/
    tUserCMD_23_BmsParameter_Msg.SOC = gSOC;
    /*电池故障*/ 
    tUserCMD_23_BmsParameter_Msg.BatteryFault.BmsCommFault = ErrCommBq;         /*通讯故障*/
    tUserCMD_23_BmsParameter_Msg.BatteryFault.BmsOVFault = PrtOverV2;        /*电池过压故障    硬件过压保护*/ 
    tUserCMD_23_BmsParameter_Msg.BatteryFault.BmsNtcFault = CellTempDisconn;    /*电池NCT损坏（温感损坏）*/
    tUserCMD_23_BmsParameter_Msg.BatteryFault.BmsCUTFault = AlarmChrgLowT;                  /*充电低温*/
    if(1 == PrtChrgLowT && gChrgSignal == eConnect)
    {
        tUserCMD_23_BmsParameter_Msg.BatteryFault.BmsCUTFault = 1;                          /*告警恢复的死区时，也需要上报故障*/
    }
    else
    {
        tUserCMD_23_BmsParameter_Msg.BatteryFault.BmsCUTFault = 0;
    }
    tUserCMD_23_BmsParameter_Msg.BatteryFault.BmsCOTFault = AlarmChrgHighT;                  /*充电高温*/
    if(1 == PrtChrgHighT && gChrgSignal == eConnect)
    {
        tUserCMD_23_BmsParameter_Msg.BatteryFault.BmsCOTFault = 1;                          /*告警恢复的死区时，也需要上报故障*/
    }
    else
    {
        tUserCMD_23_BmsParameter_Msg.BatteryFault.BmsCOTFault = 0;
    }
    tUserCMD_23_BmsParameter_Msg.BatteryFault.BmsDUTFault = AlarmDiscLowT;                  /*放电低温*/
    tUserCMD_23_BmsParameter_Msg.BatteryFault.BmsDOTFault = AlarmDiscHighT;                  /*放电高温*/
    
    /*电池温度 未保护及故障时传输平均值 保护后传输对应最大最小值*/
    /* 转换温度数据 */  
    if( PrtChrgLowT 					                //充电低温保护
        | AlarmChrgLowT                                 //充电低温告警
        | PrtDiscLowT                                   //放电低温保护
        | AlarmDiscLowT                                 //放电低温告警
        | (gTempMin <= 5))                              //客户产品低温范围5℃				
    {
        transTemp = gTempMin;
    }
    else if( PrtChrgHighT					                //充电高温保护
            | AlarmChrgHighT                                //充电高温告警
            | PrtDiscHighT                                  //放电高温保护
            | AlarmDiscHighT		                        //放电高温告警
            | (gTempMax >= 40))                             //客户高温范围40℃
    {
        transTemp = gTempMax;
    }
    else
    {
        transTemp = gTempAvg;
    } 
    tUserCMD_23_BmsParameter_Msg.CellTemp = transTemp + 50;
    
    /*剩余容量*/
    tUserCMD_23_BmsParameter_Msg.RemainingCap.HigtByte = (gRemainingCap/10) >> 8;   /*单位10mAh*/
    tUserCMD_23_BmsParameter_Msg.RemainingCap.LowByte = (gRemainingCap/10) & 0xFF;
    /*自放电率*/
    if(gSelfDiscRate >= 10000)
    {
        gSelfDiscRate = 10000;
    }
    if(gSelfDiscRate < 120)
    {
        gSelfDiscRate = 120;
    }
    SelfDiscRateFilter1 = gSelfDiscRate/40; //步进0.4%
    tUserCMD_23_BmsParameter_Msg.RateofSelfDischarge = SelfDiscRateFilter1;
    /*容量吞吐*/
    if((gHisDisCapacity%1000) >= 500)
    {
        CapacityFilter1 = gHisDisCapacity/1000+1;
    }
    else
    {
        CapacityFilter1 = gHisDisCapacity/1000;
    }
    tUserCMD_23_BmsParameter_Msg.Capacity.HigtByte = CapacityFilter1 >> 8;
    tUserCMD_23_BmsParameter_Msg.Capacity.LowByte = CapacityFilter1 & 0xFF;
    /*能量吞吐*/
    if(0 == (gHisDisEnergy%2))
    {
        EnergyFilter1 = gHisDisEnergy/2;
    }
    else
    {
        EnergyFilter1 = (gHisDisEnergy/2+1);
    }
    tUserCMD_23_BmsParameter_Msg.Energy.HigtByte = EnergyFilter1 >> 24;
    tUserCMD_23_BmsParameter_Msg.Energy.MidHigtByte = EnergyFilter1 >> 16;
    tUserCMD_23_BmsParameter_Msg.Energy.MidLowByte = EnergyFilter1 >> 8;
    tUserCMD_23_BmsParameter_Msg.Energy.LowByte = EnergyFilter1 & 0xFF;
    /*循环次数*/
    tUserCMD_23_BmsParameter_Msg.CycleCount.HigtByte = gCycleCount >> 8;
    tUserCMD_23_BmsParameter_Msg.CycleCount.LowByte = gCycleCount & 0xFF;
    /*极端温度充电时间*/
    if(gExtremeChrgTime >= 65000*10)
    {
        gExtremeChrgTime = 65000*10;
    }
    tUserCMD_23_BmsParameter_Msg.ChargingDurationTempExtremes.HigtByte = (gExtremeChrgTime/10) >> 24;
    tUserCMD_23_BmsParameter_Msg.ChargingDurationTempExtremes.MidHigtByte = (gExtremeChrgTime/10) >> 16;
    tUserCMD_23_BmsParameter_Msg.ChargingDurationTempExtremes.MidLowByte = (gExtremeChrgTime/10) >> 8;
    tUserCMD_23_BmsParameter_Msg.ChargingDurationTempExtremes.LowByte = (gExtremeChrgTime/10) & 0xFF;
    /*极端温度存储时间*/ 
    tUserCMD_23_BmsParameter_Msg.DurationTempExtremes.HigtByte = gExtremeStore_SecSum >> 24;
    tUserCMD_23_BmsParameter_Msg.DurationTempExtremes.MidHigtByte = gExtremeStore_SecSum >> 16;
    tUserCMD_23_BmsParameter_Msg.DurationTempExtremes.MidLowByte = gExtremeStore_SecSum >> 8;
    tUserCMD_23_BmsParameter_Msg.DurationTempExtremes.LowByte = gExtremeStore_SecSum & 0xFF;
    /*过放电次数 -硬件欠压次数*/
    tUserCMD_23_BmsParameter_Msg.UV_ProtectCount.HigtByte = gHistoryUVCount >> 8;
    tUserCMD_23_BmsParameter_Msg.UV_ProtectCount.LowByte = gHistoryUVCount & 0xFF;
    /*UTC时间戳*/
    tUserCMD_23_BmsParameter_Msg.Query_UTC_Time._1 = UTC_TimeFilter1 >> 24;
    tUserCMD_23_BmsParameter_Msg.Query_UTC_Time._2 = UTC_TimeFilter1 >> 16;
    tUserCMD_23_BmsParameter_Msg.Query_UTC_Time._3 = UTC_TimeFilter1 >> 8;
    tUserCMD_23_BmsParameter_Msg.Query_UTC_Time._4 = UTC_TimeFilter1 & 0xFF;
    /*SOH 0~100,单位1%*/
    tUserCMD_23_BmsParameter_Msg.SOH = gSOH;    
    /******************************CMD_24_产品序列号******************************/
    memcpy(tUserCMD_24_BMS_SN_Msg.SerialNumber, gSerialNumber, sizeof(tUserCMD_24_BMS_SN_Msg.SerialNumber));
    /******************************CMD_26_单节电压******************************/
    for(i = 0; i < CELL_NUM; i++)
    {
        tUserCMD_26_BMS_CellVol.LqCellVol[i].HigtByte   = gVolt[i] >> 8;
        tUserCMD_26_BMS_CellVol.LqCellVol[i].LowByte    = gVolt[i] & 0xFF;   
    }	
}


//=============================================================================
//静态函数定义
//=============================================================================

