//=============================================================================
//				           浙江欣动能源科技有限公司
//                          产品研发部-软件部
//-----------------------------------------------------------------------------
/**
  ******************************************************************************
  * @file    Soft_PFD.c
  * @author  Chris Tian
  * @brief
  ******************************************************************************
  * @attention   软件告警、保护、故障诊断模块
	*
  *
  ******************************************************************************
**/

#include "Soft_PFD.h"
#include "EigenValue_Get.h"
#include "AFEManage.h"
#include "Protect.h"
#include "SSM.h"
#include "Data.h"
#include "PortCheck.h"
#include "Protect.h"
#include "LoopFlashHandleModule.h"

 u8 sCntDOCRls = 0;   		//放电过流保护自释放计数

/****************************软件告警************************************/

//===================================================================
//函数名称: void Warn_PACK_UV(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述:
//注意事项:  电池整包欠压告警
//===================================================================
void Warn_PACK_UV(void)
{
    static u16 sCntPackUVAlarm = 0;    		//电池单体欠压告警延时计数
    static u16 sCntPackUVAlarmRls = 0; 		//电池整体欠压告警释放延时计数
    //放电或空闲状态（电流状态）
    if((eDISCHRG == gWorkState) || (eIdle == gWorkState))
    {
        /*整体欠压告警*/
        if(0 == AlarmPackUnderV)
        {
            if(gVoltAvg <= gVoltPackUVAlarm)
            {
                sCntPackUVAlarm++;
                if(sCntPackUVAlarm >= gDelayPackUVAlarm)
                {
                    AlarmPackUnderV = 1;
                    sCntPackUVAlarm = 0;
                }
            }
            else
            {
                sCntPackUVAlarm = 0;
            }
        }
    }
    /*整体欠压告警释放*/
    if(1 == AlarmPackUnderV)
    {
        //充电恢复
        if((eCHRG == gWorkState) && (gACurValue >= CUR_SWITCH))
        {
            AlarmPackUnderV = 0;
            sCntPackUVAlarmRls = 0;
        }

        //电压恢复
        else if(gVoltAvg >= gVoltPackUVAlarmRls)
        {
            sCntPackUVAlarmRls++;
            if(sCntPackUVAlarmRls >= gDelayPackUVAlarmRls)
            {
                AlarmPackUnderV = 0;
                sCntPackUVAlarmRls = 0;
            }
        }
        else
        {
            sCntPackUVAlarmRls = 0;
        }
    }
}


//===================================================================
//函数名称: void Warn_CellUV(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述:
//注意事项:  单体欠压告警检测
//===================================================================
void Warn_CellUV(void)
{
    static u16 sCntCellUVAlarm = 0;    		//电池单体欠压告警延时计数
    static u16 sCntCellUVAlarmRls = 0; 		//电池单体欠压告警释放延时计数
    //放电或空闲状态（电流状态）
    if((eDISCHRG == gWorkState) || (eIdle == gWorkState))
    {
        /*单体欠压压告警*/
        if(0 == AlarmCellUnderV)
        {
            if(gVoltMin <= gVoltCellUVAlarm)
            {
                sCntCellUVAlarm++;
                if(sCntCellUVAlarm >= gDelayCellUVAlarm)
                {
                    AlarmCellUnderV = 1;
                    sCntCellUVAlarm = 0;
                }
            }
            else
            {
                sCntCellUVAlarm = 0;
            }
        }
    }
    /*单体欠压告警释放*/
    if(1 == AlarmCellUnderV)
    {
        //充电恢复
        if((eCHRG == gWorkState) && (gACurValue >= CUR_SWITCH))
        {
            AlarmCellUnderV = 0;
            sCntCellUVAlarmRls = 0;
        }

        //电压恢复
        else if(gVoltMin >= gVoltCellUVAlarmRls)
        {
            sCntCellUVAlarmRls++;
            if(sCntCellUVAlarmRls >= gDelayCellUVAlarmRls)
            {
                AlarmCellUnderV = 0;
                sCntCellUVAlarmRls = 0;
            }
        }
        else
        {
            sCntCellUVAlarmRls = 0;
        }
    }
}




//===================================================================
//函数名称: void Warn_DISCOC(void))
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述:
//注意事项:  软件放电告警
//===================================================================
void Warn_DISCOC(void)
{
    static u16 sCntDOCAlarm = 0;				//软件放电过流告警延时计数
    static u16 sCntDOCAlarmRls = 0;			//软件放电过流告警释放延时计数

    if( eDISCHRG == gWorkState )
    {
        /*放电过流告警*/
        if(0 == AlarmDiscOverC)
        {
            if(gACurValue >= gCurDiscOCAlarm)
            {
                sCntDOCAlarm++;
                if(sCntDOCAlarm >= gDlyDiscOCAlarm)
                {
                    AlarmDiscOverC = 1;
                    sCntDOCAlarm = 0;
                }
            }
            else
            {
                sCntDOCAlarm = 0;
            }
        }
    }
    else
    {
        sCntDOCAlarm =0;
    }
    /*放电过流告警释放*/
    if (1 == AlarmDiscOverC)
    {
        sCntDOCAlarmRls++;
        //到达恢复点恢复
        if((gACurValue <= gCurDiscOCAlarmRls) && (sCntDOCAlarmRls >= gDlyDiscOCAlarmRlsS1))
        {
            sCntDOCAlarmRls = 0;
            AlarmDiscOverC = 0;
        }
    }
}

//===================================================================
//函数名称: void Warn_chargeOTAlarm(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 充电高温告警
//注意事项:
//===================================================================
void Warn_chargeOTAlarm(void)
{
    static u8 sCntChrgOTAlarm = 0;
  
    if(0 == AlarmChrgHighT)
    {
        if(gChrgSignal == eConnect && gTempMax >= (*tChargeT).HighTempAlarm)
        {
            sCntChrgOTAlarm++;
            if(sCntChrgOTAlarm > (*tChargeT).DlyHighTAlarm)
            {
                sCntChrgOTAlarm = 0;
                AlarmChrgHighT = 1;
            }
        }
        else
        {
            sCntChrgOTAlarm = 0;
        }
    }
    else
    {
        if(gTempMax <= (*tChargeT).HighTempAlarmRls || gChrgSignal == eCut)
        {
            sCntChrgOTAlarm++;
            if(sCntChrgOTAlarm >= (*tChargeT).DlyHighTAlarmRls || gChrgSignal == eCut)
            {
                AlarmChrgHighT = 0;
                sCntChrgOTAlarm = 0;
            }
        }
        else
        {
            sCntChrgOTAlarm = 0;
        }
    }
}

//===================================================================
//函数名称: void Warn_chargeUTAlarm(void)
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述: 充电低温告警
//注意事项:
//===================================================================
void Warn_chargeUTAlarm(void)
{
    static u8 sCntChrgUTAlarm = 0; 
  
    if(0 == AlarmChrgLowT)
    {
        if(gChrgSignal == eConnect && gTempMin <= (*tChargeT).LowTempAlarm)
        {
            sCntChrgUTAlarm++;
            if(sCntChrgUTAlarm > (*tChargeT).DlyLowTAlarm)
            {
                AlarmChrgLowT = 1;
                sCntChrgUTAlarm = 0;
            }
        }
        else
        {
            sCntChrgUTAlarm = 0;
        }
    }
    else
    {
        if(gTempMin >= (*tChargeT).LowTempAlarmRls || gChrgSignal == eCut)
        {
            sCntChrgUTAlarm++;
            if(sCntChrgUTAlarm >= (*tChargeT).DlyLowTAlarmRls || gChrgSignal == eCut)
            {
                AlarmChrgLowT = 0;
                sCntChrgUTAlarm = 0;
            }
        }
        else
        {
            sCntChrgUTAlarm = 0;
        }
    }
}





//===================================================================
//函数名称: void Warn_DISCHT(void))
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述:
//注意事项: 放电高温告警
//===================================================================
void Warn_DISCHT(void)
{
    static u16 sCntDiscHTAlarm = 0; 		//放电高温告警延时计数
    static u16 sCntDiscHTAlarmRls = 0; 	//放电高温告警释放延时计数

    if(gChrgSignal == eCut)
    {
        /*放电高温告警*/
        if(0 == AlarmDiscHighT)
        {
            if(gTempMax >= (*tDischargeT).HighTempAlarm)
            {
                sCntDiscHTAlarm++;
                if(sCntDiscHTAlarm >= (*tDischargeT).DlyHighTAlarm)
                {
                    AlarmDiscHighT = 1;
                    sCntDiscHTAlarm = 0;
                }
            }
            else
            {
                sCntDiscHTAlarm = 0;
            }
        }
    }

    /*放电高温告警释放*/
    if(1 == AlarmDiscHighT)
    {
        //温度恢复
        if(gTempMax <= (*tDischargeT).HighTempAlarmRls || gChrgSignal == eConnect)
        {
            sCntDiscHTAlarmRls++;
            if(sCntDiscHTAlarmRls >= (*tDischargeT).DlyHighTAlarmRls || gChrgSignal == eConnect)
            {
             
                AlarmDiscHighT = 0;
                sCntDiscHTAlarmRls = 0;
            }
        }
        else
        {
            sCntDiscHTAlarmRls = 0;
        }
    }
}


//===================================================================
//函数名称: void Warn_DISCLT(void))
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述:
//注意事项: 放电低温告警
//===================================================================
void Warn_DISCLT(void)
{
    static u16 sCntDiscLTAlarm = 0;     //放电低温告警延时计数
    static u16 sCntDiscLTAlarmRls = 0; 	//放电低温告警释放延时计数

    if(gChrgSignal == eCut)
    {
        /*放电低温告警*/
        if(0 == AlarmDiscLowT)
        {
            if(gTempMin <= (*tDischargeT).LowTempAlarm)
            {
                sCntDiscLTAlarm++;
                if(sCntDiscLTAlarm >= (*tDischargeT).DlyLowTAlarm)
                {
                    AlarmDiscLowT = 1;
                    sCntDiscLTAlarm = 0;
                }
            }
            else
            {
                sCntDiscLTAlarm = 0;
            }
        }
    }
    /*放电低温告警释放*/
    if(1 == AlarmDiscLowT)
    {
        //温度恢复
        if(gTempMin >= (*tDischargeT).LowTempAlarmRls || gChrgSignal == eConnect)
        {
            sCntDiscLTAlarmRls++;
            if(sCntDiscLTAlarmRls >= (*tDischargeT).DlyLowTAlarmRls || gChrgSignal == eConnect)
            {
              
                AlarmDiscLowT = 0;
                sCntDiscLTAlarmRls = 0;
            }
        }
        else
        {
            sCntDiscLTAlarmRls = 0;
        }
    }
}

//===================================================================
//函数名称: void Warn_MOSOT(void))
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述:
//注意事项: MOS高温告警
//===================================================================
void Warn_MOSOT(void)
{
    static u16 sCntMosHTAlarm = 0;				//MOS高温告警延时计数
    static u16 sCntMosHTAlarmRls = 0;			//MOS高温告警释放延时计数
    /*MOS温度告警*/
    if(0 == AlarmMosHighTemp)
    {
        if(gMosTemp >= gTempMosHTempAlarm)
        {
            sCntMosHTAlarm++;
            if(sCntMosHTAlarm >= gDlyMosHTempAlarm)
            {
                AlarmMosHighTemp = 1;
                sCntMosHTAlarm = 0;
            }
        }
        else
        {
            sCntMosHTAlarm = 0;
        }
    }
    /*MOS温度保护恢复*/
    else
    {
        if(gMosTemp <= gTempMosHTAlarmRls)
        {
            sCntMosHTAlarmRls++;
            if(sCntMosHTAlarmRls >= gDlyMosHTAlarmRls)
            {
                AlarmMosHighTemp = 0;
                sCntMosHTAlarmRls = 0;
            }
        }
        else
        {
            sCntMosHTAlarmRls = 0;
        }
    }
}

//===================================================================
//函数名称: void Warn_CELLOT(void))
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述:
//注意事项: 电芯温差过大告警
//===================================================================
void Warn_CELLOT(void)
{
			static u16 sCntCellOTAlarm = 0;				//MOS高温告警延时计数
			static u16 sCntCellOTAlarmRls = 0;			//MOS高温告警释放延时计数
			/*电芯温差过大告警*/
			if(0 == AlarmCellTempOverTemp)
			{
					if((gTempMax-gTempMin) >= gTempCellOTAlarm)
					{
							sCntCellOTAlarm++;
							if(sCntCellOTAlarm >= gDlyCellOTAlarm)
							{
									AlarmCellTempOverTemp = 1;
									sCntCellOTAlarm = 0;
							}
					}
					else
					{
							sCntCellOTAlarm = 0;
					}
			}
			/*电芯温差过大告警恢复*/
			else
			{
					if((gTempMax-gTempMin) <= gTempCellOTAlarmRls)
					{
							sCntCellOTAlarmRls++;
							if(sCntCellOTAlarmRls >= gDlyCellOTAlarmRls)
							{
									AlarmCellTempOverTemp = 0;
									sCntCellOTAlarmRls = 0;
							}
					}
					else
					{
							sCntCellOTAlarmRls = 0;
					}
			}
}

/****************************软件保护************************************/
/************************************************************************/
/************************************************************************/
//===================================================================
//函数名称: void SPFD_Protct_CellOV(void))
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述:
//注意事项:  软件单体过压保护
//===================================================================
void SPFD_Protct_CellOV(void)
{
    static u16 sCntOVPrt = 0;            //过压保护延时计数
    static u16 sCntOVPrtRls = 0;         //过压保护释放延时计数
    //充电或空闲状态（电流状态）
    if( ( eCHRG == gWorkState ) || ( eIdle == gWorkState ))
    {
        /*过压保护*/
        if(0 == PrtOverV)
        {
            if(gVoltMax >= gVoltOVPrt)
            {
                sCntOVPrt++;

                if(sCntOVPrt >= gDelayOVPrt)
                {
                    PrtOverV = 1;
                    sCntOVPrt = 0;
                }
            }
            else
            {
                sCntOVPrt = 0;
            }
        }
    }
    /*单体过压保护释放*/
    if(1 == PrtOverV)
    {
        //放电恢复
        if((eDISCHRG == gWorkState) && (gACurValue >= CUR_SWITCH))
        {
            PrtOverV = 0;
            sCntOVPrtRls = 0;
        }

        //电压恢复
        else if(gVoltMax <= gVoltOVPrtRls)
        {
            sCntOVPrtRls++;
            if(sCntOVPrtRls >= gDelayOVPrtRls)
            {
                PrtOverV = 0;
                sCntOVPrtRls = 0;
            }
        }
        else
        {
            sCntOVPrtRls = 0;
        }
    }
}


//===================================================================
//函数名称: void SPFD_Protct_MOSOT(void))
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述:
//注意事项: 软件MOS过温保护
//===================================================================
void SPFD_Protct_MOSOT(void)
{
    static u16 sCntMosHighTemp = 0;			//MOS高温保护计数
    static u16 sCntMosHTempRls = 0;			//MOS高温保护释放计数
    /*MOS温度保护*/
    if(0 == PrtMosHighTemp)
    {
        if(gMosTemp >= gTempMosHTPrt)
        {
            sCntMosHighTemp++;
            if(sCntMosHighTemp >= gDlyMosHTPrt)
            {
                PrtMosHighTemp = 1;
                sCntMosHighTemp = 0;
            }
        }
        else
        {
            sCntMosHighTemp = 0;
        }
    }
    /*MOS温度保护恢复*/
    else
    {
        if(gMosTemp <= gTempMosHTPrtRls)
        {
            sCntMosHTempRls++;
            if(sCntMosHTempRls >= gDlyMosHTPrtRls)
            {
                PrtMosHighTemp = 0;
                sCntMosHTempRls = 0;
            }
        }
        else
        {
            sCntMosHTempRls = 0;
        }
    }
}





//===================================================================
//函数名称: void SPFD_Protct_DISOT(void))
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述:
//注意事项: 软件放电过温保护
//===================================================================
void SPFD_Protct_DISOT(void)
{
    static u16 sCntDiscHTPrt = 0; 			//放电高温保护延时计数
    static u16 sCntDiscHTPrtRls = 0; 		//放电高温保护释放延时计数
    /*放电高温保护*/
    if(0 == PrtDiscHighT)
    {
        if(gTempMax >= (*tDischargeT).HighTempPrt)
        {
            sCntDiscHTPrt++;
            if(sCntDiscHTPrt >= (*tDischargeT).DlyHighTPrt)
            {
                PrtDiscHighT = 1;
                sCntDiscHTPrt = 0;
            }
        }
        else
        {
            sCntDiscHTPrt = 0;
        }
    }
    else
    {
        sCntDiscHTPrt = 0;
    }
    /*放电高温保护释放*/
    if(1 == PrtDiscHighT)
    {
//						//充电恢复
//						if((eCHRG == gWorkState) && (gACurValue >= CUR_SWITCH))
//						{
//								PrtDiscHighT = 0;
//								sCntDiscHTPrtRls = 0;
//						}
//						else
        //温度恢复
        if(gTempMax <= (*tDischargeT).HighTempPrtRls)
        {
            sCntDiscHTPrtRls++;
            if(sCntDiscHTPrtRls >= (*tDischargeT).DlyHighTPrtRls)
            {
                PrtDiscHighT = 0;
                sCntDiscHTPrtRls = 0;
            }
        }
        else
        {
            sCntDiscHTPrtRls = 0;
        }
    }
}

//===================================================================
//函数名称: void SPFD_Protct_DISUT(void))
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述:
//注意事项: 软件放电低温保护
//===================================================================
void SPFD_Protct_DISUT(void)
{
    static u16 sCntDiscLTPrtRls = 0; 		//放电低温保护释放延时计数
    static u16 sCntDiscLTPrt = 0; 			//放电低温保护延时计数
    /*放电or静置-----------------------------------------------*/
    if((eDISCHRG == gWorkState) || (eIdle == gWorkState))
    {
        /*放电低温保护*/
        if(0 == PrtDiscLowT)
        {
            if(gTempMin <= (*tDischargeT).LowTempPrt)
            {
                sCntDiscLTPrt++;
                if(sCntDiscLTPrt >= (*tDischargeT).DlyLowTPrt)
                {
                    PrtDiscLowT = 1;
                    sCntDiscLTPrt = 0;
                }
            }
            else
            {
                sCntDiscLTPrt = 0;
            }
        }
    }
    /*放电低温保护释放*/
    if(1 == PrtDiscLowT)
    {

        //温度恢复
        if(gTempMin >= (*tDischargeT).LowTempPrtRls)
        {
            sCntDiscLTPrtRls++;
            if(sCntDiscLTPrtRls >= (*tDischargeT).DlyLowTPrtRls)
            {
                PrtDiscLowT = 0;
                sCntDiscLTPrtRls = 0;
            }
        }
        else
        {
            sCntDiscLTPrtRls = 0;
        }
    }

}




//===================================================================
//函数名称: void SPFD_Protct_ChgUT(void))
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述:
//注意事项: 软件充电低温保护
//===================================================================
void SPFD_Protct_ChgUT(void)
{
    static u16 sCntChrgLTPrt = 0; 			//充电低温保护延时计数
    static u16 sCntChrgLTPrtRls = 0; 		//充电低温保护释放延时计数
    /*充电相关温度保护---------------------------------------*/
    if(eCHRG == gWorkState)
    {
        /*充电低温保护*/
        if(0 == PrtChrgLowT)
        {
            if(gTempMin <= (*tChargeT).LowTempPrt)
            {
                sCntChrgLTPrt++;
                if(sCntChrgLTPrt >= (*tChargeT).DlyLowTPrt)
                {
                    BSP_GPIOSetPin(GPIOB,GPIO_PIN_15);		//充电二次保护开启
                    PrtChrgLowT = 1;
                    sCntChrgLTPrt = 0;
                }
            }
            else
            {
                sCntChrgLTPrt = 0;
            }
        }
    }
    /*充电低温保护释放*/
    if(1 == PrtChrgLowT)
    {
        //温度恢复
        if(gTempMin >= (*tChargeT).LowTempPrtRls)
        {
            sCntChrgLTPrtRls++;
            if(sCntChrgLTPrtRls >= (*tChargeT).DlyLowTPrtRls)
            {
                BSP_GPIOResetPin(GPIOB,GPIO_PIN_15);		//充电二次保护关闭//充电二次保护关闭
                PrtChrgLowT = 0;
                sCntChrgLTPrtRls = 0;
            }
        }
        else
        {
            sCntChrgLTPrtRls = 0;
        }
    }

}

//===================================================================
//函数名称: void SPFD_Protct_ChgOT(void))
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述:
//注意事项: 软件充电高温保护
//===================================================================
void SPFD_Protct_ChgOT(void)
{
    static u16 sCntChrgHTPrt = 0; 			//充电高温保护延时计数
    static u16 sCntChrgHTPrtRls = 0; 		//充电高温保护释放延时计数
    /*充电相关温度保护---------------------------------------*/
    if(eCHRG == gWorkState)
    {
        /*充电高温保护*/
        if(0 == PrtChrgHighT)
        {
            if(gTempMax >= (*tChargeT).HighTempPrt)
            {
                sCntChrgHTPrt++;
                if(sCntChrgHTPrt >= (*tChargeT).DlyHighTPrt)
                {
                    BSP_GPIOSetPin(GPIOB,GPIO_PIN_15);		//充电二次保护开启
                    PrtChrgHighT = 1;
                    sCntChrgHTPrt = 0;
                }
            }
            else
            {
                sCntChrgHTPrt = 0;
            }
        }
    }
    /*充电高温保护释放*/
    if(1 == PrtChrgHighT)
    {
        //温度恢复
        if(gTempMax <= (*tChargeT).HighTempPrtRls)
        {
            sCntChrgHTPrtRls++;
            if(sCntChrgHTPrtRls >= (*tChargeT).DlyHighTPrtRls)
            {
                BSP_GPIOResetPin(GPIOB,GPIO_PIN_15);		//充电二次保护关闭
                PrtChrgHighT = 0;
                sCntChrgHTPrtRls = 0;
            }
        }
        else
        {
            sCntChrgHTPrtRls = 0;
        }
    }

}
//===================================================================
//函数名称: void SPFD_Protct_PackUV(void))
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述:
//注意事项:  软件单体欠压保护
//===================================================================
void SPFD_Protct_PackUV(void)
{
    static u16 sCntPackUVPrt = 0;    		//电池整体欠压延时计数
    static u16 sCntPackUVPrtRls = 0; 		//电池整体欠压释放延时计数
    /*放电or静置-----------------------------------------------*/
    if((eDISCHRG == gWorkState) || (eIdle == gWorkState))
    {
        /*整体欠压保护*/
        if(0 == PrtPackUnderV)
        {

            if(gVoltAvg <= gVoltPackUVPrt)
            {
                sCntPackUVPrt++;
                if(sCntPackUVPrt >= gDelayPackUVPrt)
                {
                    PrtPackUnderV = 1;
                    sCntPackUVPrt = 0;

                    sCntPackUVPrtRls = 0;
                }
            }
            else
            {
                sCntPackUVPrt = 0;
            }
        }
      }
        /*整体欠压保护释放*/
        if(1 == PrtPackUnderV)
        {
            //充电恢复
            if((eCHRG == gWorkState) && (gACurValue >= CUR_SWITCH))
            {
                PrtPackUnderV = 0;
                sCntPackUVPrtRls = 0;
            }
            //电压恢复
            else if(gVoltAvg >= gVoltPackUVPrtRls)
            {
                sCntPackUVPrtRls++;
                if(sCntPackUVPrtRls >= gDelayPackUVPrtRls)
                {
                    PrtPackUnderV = 0;
                    sCntPackUVPrtRls = 0;
                }
            }
            else
            {
                sCntPackUVPrtRls = 0;
            }
        }
}
//===================================================================
//函数名称: void SPFD_Protct_CellUV(void))
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述:
//注意事项:  软件单体欠压保护
//===================================================================
void SPFD_Protct_CellUV(void)
{
    static u16 sCntCellUVPrt = 0;        //单体欠压保护延时计数
    static u16 sCntCellUVPrtRls = 0;     //单体欠压保护释放延时计数

    // 欠压类故障-----放电or静置
    if( ( eDISCHRG == gWorkState ) || ( eIdle == gWorkState ) )
    {
        /*单体欠压保护*/
        if(0 == PrtCellUnderV)
        {
            if(gVoltMin <= gVoltCellUVPrt)
            {
                sCntCellUVPrt++;
                if(sCntCellUVPrt >= gDelayCellUVPrt)
                {
//                    if((0 == GETBIT32(gCommCmd, eUSR_UV_COUNT))&&(0 == PrtCellUnderV))
//                    {
//                        SETBIT32(gCommCmd, eUSR_UV_COUNT);
//                        gHistoryUVCount++;
//                    }

                    PrtCellUnderV = 1;
                    sCntCellUVPrt = 0;

                    sCntCellUVPrtRls = 0;
                }
            }
            else
            {
                sCntCellUVPrt = 0;
            }
        }
    }

    /*单体欠压保护释放*/
    if(1 == PrtCellUnderV)
    {
        //充电恢复
        if((eCHRG == gWorkState) && (gACurValue >= CUR_SWITCH))
        {
            PrtCellUnderV = 0;
            sCntCellUVPrtRls = 0;
        }

        //电压恢复
        else if(gVoltMin >= gVoltCellUVPrtRls)
        {
            sCntCellUVPrtRls++;
            if(sCntCellUVPrtRls >= gDelayCellUVPrtRls)
            {
                PrtCellUnderV = 0;
                sCntCellUVPrtRls = 0;
            }
        }
        else
        {
            sCntCellUVPrtRls = 0;
        }
    }
}

//===================================================================
//函数名称: void SPFD_Protct_CHGOC(void))
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述:
//注意事项:  软件充电过流保护
//===================================================================

void SPFD_Protct_CHGOC(void)
{
    static u16 sCntCOCPrt = 0; 				//充电过流保护延时计数
    static u16 sCntCOCPrt2 = 0;				//充电过流保护2延时计数
    static u16 sCntCOCPrtHoldL2 = 0;		//充电过流保护2释放延时计数
    static u16 sCntCOCPrtHoldL1 = 0; 		//软件充电过流保护1保持计数
    static u16 sIntervalCOC = 0; 			//充电过流保护两次之间的间隔
    static u16 sCntChargerCut = 0; 			//充电器移除延时计数
    static u8  sCntCOCRls = 0;   			//充电过流保护自释放计数
    /*充电相关过流保护--------------------------------------------*/
    if(eCHRG == gWorkState)
    {
        /*充电过流保护*/
        if(0 == PrtChrgOverC)
        {
            if(gACurValue >= gCurChrgOCPrt)
            {
                sCntCOCPrt++;
                if(sCntCOCPrt >= gDlyChrgOCPrt)
                {
                    PrtChrgOverC = 1;
                    sCntCOCPrt = 0;
                }
            }
            else
            {
                sCntCOCPrt = 0;
            }
        }
        /*充电过流保护2*/
        if(0 == PrtChrgOverC2)
        {
            if(gACurValue >= gCurChgOCPrt2)
            {
                sCntCOCPrt2++;
                if(sCntCOCPrt2 >= gDlyChgOCPrt2)
                {
                    PrtChrgOverC2 = 1;
                    sCntCOCPrt2 = 0;
                }
            }
            else
            {
                sCntCOCPrt2 = 0;
            }
        }
    }
    else
    {
        sCntCOCPrt = 0;
        sCntCOCPrt2 = 0;
    }
    /*充电过流相关释放-------------------------------------*/	//说明：连续3次保护后第四次不再释放，两两之间间隔不超过70s。
    if(1 == PrtChrgOverC || 1 == PrtChrgOverC2)
    {
        /*充电过流保护释放*/
        if(1 == PrtChrgOverC)
        {
            sCntCOCPrtHoldL1++;
            /* 掉电流恢复 */
            if((eCHRG != gWorkState) && (sCntCOCPrtHoldL1 >= gDlyChrgOCPrtRls) && ((sCntCOCRls < 3)
                    || (PrtCellUnderV || PrtCellHardUnderV || PrtPackUnderV)))
            {
                PrtChrgOverC = 0;
                sCntCOCRls++;
                sCntCOCPrtHoldL1 = 0;
            }
        }
        /*充电过流保护2释放*/
        if(1 == PrtChrgOverC2)
        {
            sCntCOCPrtHoldL2++;
            /* 掉电流恢复 */
            if((eCHRG != gWorkState) && (sCntCOCPrtHoldL2 >= gDlyChgOCPrt2RlsS1) && ((sCntCOCRls < 3)
                    || (PrtCellUnderV || PrtCellHardUnderV || PrtPackUnderV)))
            {
                PrtChrgOverC2 = 0;
                sCntCOCRls++;
                sCntCOCPrtHoldL2 = 0;
            }
        }
        /*放电释放充电过流锁死*/
        if( (eDISCHRG == gWorkState)
                && (gACurValue >= CUR_SWITCH)
                && (sCntCOCRls >= 3))
        {
            sCntChargerCut++;
            if(sCntChargerCut >= 30)
            {
                PrtChrgOverC = 0;
                PrtChrgOverC2 = 0;
                sCntCOCRls = 0;
                sCntChargerCut = 0;
            }
        }
        else
        {
            sCntChargerCut = 0;
        }

        /* 充电器移除信号释放过流锁死 */
        if( gChrgSignal == eCut
                && sCntCOCRls >= 3)
        {
            sCntCOCPrtHoldL1 = 0;
            sCntCOCPrtHoldL2 = 0;
            PrtChrgOverC = 0;
            PrtChrgOverC2 = 0;
            sCntCOCRls = 0;
        }
        sIntervalCOC = 0;
    }
    else
    {
//        gChrgerCheckFlag = NO_ACTIVE;
        sIntervalCOC++;
        if(sIntervalCOC >= 700)
        {
            sCntCOCRls = 0;
            sIntervalCOC = 0;
        }
    }
}



//===================================================================
//函数名称: void SPFD_Protct_DISCOC(void))
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述:
//注意事项:  软件放电过流保护
//===================================================================
void SPFD_Protct_DISCOC(void)
{

    static u16 sCntDOCPrtS1 = 0; 			//软件放电过流保护1延时计数
    static u16 sCntDOCPrtS2 = 0; 			//软件放电过流保护2延时计数
    static u16 sCntDOCPrtHoldL1 = 0; 		//软件放电过流保护1保持计数
    static u16 sCntDOCPrtHoldL2 = 0; 		//软件放电过流保护2保持计数
    static u16 sCntHDOCPrtHold = 0;  		//硬件放电过流保护保持计数
    static u16 sCntSCPrtHold = 0;  	    	//短路保护保持计数
    static u16 sIntervalDOC = 0; 			//放电过流保护两次之间的间隔
    static u16 sCntLoadCut = 0;  			//负载移除延时计数
    static u16 sCntLoadRls = 0; 		    //负载移除释放短路保护延时计数
    static u16 sCntChgCut = 0;				//充电器接入计数


    if(eDISCHRG == gWorkState)
    {
        /*放电过流保护1*/
        if(0 == PrtDiscOverCLv1)
        {
            if(gACurValue >= gCurDiscOCPrtS1)
            {
                sCntDOCPrtS1++;
                if(sCntDOCPrtS1 >= gDlyDiscOCPrtS1)
                {
                    PrtDiscOverCLv1 = 1;
                    sCntDOCPrtS1 = 0;
                }
            }
            else
            {
                sCntDOCPrtS1 = 0;
            }
        }
        /*放电过流保护2*/
        if(0 == PrtDiscOverCLv2)
        {
            if(gACurValue >= gCurDiscOCPrtS2)
            {
                sCntDOCPrtS2++;
                if(sCntDOCPrtS2 >= gDlyDiscOCPrtS2)
                {
                    PrtDiscOverCLv2 = 1;
                    sCntDOCPrtS2 = 0;
                }
            }
            else
            {
                sCntDOCPrtS2 = 0;
            }
        }
    }
    else
    {
        sCntDOCPrtS1 = 0;
        sCntDOCPrtS2 = 0;
    }
    /*放电过流相关释放-------------------------------------*/	//说明：连续3次保护后第四次不再释放，
    if((1 == PrtDiscOverCLv1) || (1 == PrtDiscOverCLv2) || (1 == PrtHardDiscOverCur) || (1 == PrtShortCircuit))
    {
        /*放电过流保护1释放*/
        if(1 == PrtDiscOverCLv1)
        {
            sCntDOCPrtHoldL1++;
            //掉电流恢复
            if((eDISCHRG != gWorkState) && (sCntDOCPrtHoldL1 >= gDlyDiscOCPrtRlsS1)
                    && ((sCntDOCRls < 3) || (PrtOverV || PrtHardOverV || PrtOverV2)))
            {
                PrtDiscOverCLv1 = 0;
                sCntDOCRls++;
                sCntDOCPrtHoldL1 = 0;
            }
        }
        /*放电过流保护2释放*/
        if(1 == PrtDiscOverCLv2)
        {
            sCntDOCPrtHoldL2++;
            //掉电流恢复
            if((eDISCHRG != gWorkState) && (sCntDOCPrtHoldL2 >= gDlyDiscOCPrtRlsS2)
                    && ((sCntDOCRls < 3)|| (PrtOverV || PrtHardOverV || PrtOverV2)))
            {
                PrtDiscOverCLv2 = 0;
                sCntDOCRls++;
                sCntDOCPrtHoldL2 = 0;
            }
        }
        /*硬件过流保护释放*/
        if(1 == PrtHardDiscOverCur)
        {
            sCntHDOCPrtHold++;
            //掉电流恢复
            if((eDISCHRG != gWorkState) && (sCntHDOCPrtHold >= gDlyDiscOCHardPrtRls) && ((sCntDOCRls < 3)
                    || (PrtOverV || PrtHardOverV || PrtOverV2)))
            {

                PrtHardDiscOverCur = 0;
                sCntDOCRls++;
                sCntHDOCPrtHold = 0;
            }
        }
        /*短路保护释放*/
        if(1 == PrtShortCircuit)
        {
            sCntSCPrtHold++;
            //负载移除恢复
            if((eCut == gLoadSignal)&&(sCntDOCRls < 3)) 			//??负载移除是否会有影响
            {
                sCntLoadRls++;
                if(sCntLoadRls >= 100)         //10s
                {
                    sCntLoadRls = 0;
                    sCntDOCRls++;
                    PrtShortCircuit = 0;
                }
            }
            else
            {
                sCntLoadRls = 0;
            }
            //掉电流恢复
            if((eDISCHRG != gWorkState) && (sCntSCPrtHold >= gDlyShortCircuitRls) && ((sCntDOCRls < 3)|| (PrtOverV || PrtHardOverV || PrtOverV2)))
            {
                PrtShortCircuit = 0;
                sCntDOCRls++;
                sCntSCPrtHold = 0;
            }
        }
        /*负载移除释放*/
        if((sCntDOCRls >= 3) && (eCut == gLoadSignal))
        {
            sCntLoadCut++;
            if(sCntLoadCut > 100)                //6S
            {
                AlarmDiscOverC = 0;
                PrtDiscOverCLv1 = 0;
                PrtDiscOverCLv2 = 0;
                sCntDOCRls = 0;
                sCntLoadCut = 0;
                sCntChgCut = 0;
                if(1 == PrtHardDiscOverCur)
                {

                    PrtHardDiscOverCur = 0;
                }

                if(1 == PrtShortCircuit)
                {

                    PrtShortCircuit = 0;
                }
            }
        }
        else
        {
            sCntLoadCut = 0;
        }
        /*充电器接入释放*/
        if((eCHRG == gWorkState) && (sCntDOCRls >= 3))
        {
            sCntChgCut++;
            if(sCntChgCut > 100)
            {
                AlarmDiscOverC = 0;
                PrtDiscOverCLv1 = 0;
                PrtDiscOverCLv2 = 0;
                sCntDOCRls = 0;
                sCntLoadCut = 0;
                sCntChgCut = 0;
                if(1 == PrtHardDiscOverCur)
                {
                    PrtHardDiscOverCur = 0;
                }

                if(1 == PrtShortCircuit)
                {
                    PrtShortCircuit = 0;
                }
            }
        }
        else
        {
            sCntChgCut = 0;
        }
        sIntervalDOC = 0;
    }
    else
    {
        sIntervalDOC++;
        if(sIntervalDOC >= 700)
        {
            sCntDOCRls = 0;
            sIntervalDOC = 0;
        }
        sCntDOCPrtHoldL1 = 0;
        sCntDOCPrtHoldL2 = 0;
        sCntHDOCPrtHold = 0;
        sCntSCPrtHold = 0;
    }
    if(TRUE == gClearErrorFlag)
    {
        //放电电流相关
        sCntDOCRls = 0;
        PrtDiscOverCLv1 = 0;
        PrtDiscOverCLv2 = 0;
        PrtHardDiscOverCur = 0; //2S
        PrtShortCircuit = 0;
        AlarmDiscOverC = 0;
        gClearErrorFlag = 0;
    }
}





/****************************故障诊断************************************/
/************************************************************************/
/************************************************************************/
//===================================================================
//函数名称: void SPFD_Fault_CellInvalid(void))
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述:
//注意事项:  电芯失效故障
//===================================================================

void SPFD_Fault_CellInvalid(void)
{
    static u16 sCntInvalPrt = 0;    		//电芯失效保护延时计数
    static u16 sCntInvalPrtRls = 0; 		//电芯失效保护释放延时计数

    /*电芯失效保护----------------------------------------*/
    if(0 == PrtCellInvalid)
    {
        if(gVoltMin <= gVoltInvalPrt)
        {
            sCntInvalPrt++;
            if(sCntInvalPrt >= gDlyInvalPrt)
            {
                PrtCellInvalid = 1;
                sCntInvalPrt = 0;
				WriteErrorInfoToFlash();				/* 写入Flash */
            }
        }
        else
        {
            sCntInvalPrt = 0;
        }
    }
    else
    {
        if(gVoltMin >= gVoltInvalPrtRls)
        {
            sCntInvalPrtRls++;
            if(sCntInvalPrtRls >= gDlyInvalPrtRls)
            {
                PrtCellInvalid = 0;
                sCntInvalPrtRls = 0;
				WriteErrorInfoToFlash();				/* 写入Flash */
            }
        }
        else
        {
            sCntInvalPrtRls = 0;
        }
    }
}



//===================================================================
//函数名称: void SPFD_Fault_NoBalance(void))
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述:
//注意事项:  电芯失衡保护
//===================================================================
void SPFD_Fault_NoBalance(void)
{
    static u16 sCntNoBalPrt = 0;    		//电芯失衡保护延时计数
    static u16 sCntNoBalPrtRls = 0; 		//电芯失衡保护释放延时计数
    static u16 sCntNoBalAlarm = 0;    	    //电芯失衡告警时计数
    static u16 sCntNoBalAlarmRls = 0; 	    //电芯失衡告警放延时计数

    /*电芯失衡告警------------------------------------------------*/
    if(0 == AlarmNoBalance)
    {
        if((ABS(gVoltMax, gVoltMin) >= gVoltNoBalAlarm)&&(gVoltMin > VOLT_STOP_NOBALANCE))
        {
            sCntNoBalAlarm++;
            if(sCntNoBalAlarm >= gDlyNoBalAlarm)
            {
                AlarmNoBalance = 1;
                sCntNoBalAlarm = 0;
            }
        }
        else
        {
            sCntNoBalAlarm = 0;
        }
    }
    else
    {
        if(ABS(gVoltMax, gVoltMin) <= gVoltNoBalAlarmRls)
        {
            sCntNoBalAlarmRls++;
            if(sCntNoBalAlarmRls >= gDlyNoBalAlarmRls)
            {
                AlarmNoBalance = 0;
                sCntNoBalAlarmRls = 0;
            }
        }
        else
        {
            sCntNoBalAlarmRls = 0;
        }
    }

    /*电芯失衡保护------------------------------------------------*/
    if(0 == PrtNoBalance)
    {
        if((ABS(gVoltMax, gVoltMin) >= gVoltNoBalPrt)&&(gVoltMin > VOLT_STOP_NOBALANCE))
        {
            sCntNoBalPrt++;
            if(sCntNoBalPrt >= gDlyNoBalPrt)
            {
                PrtNoBalance = 1;
                sCntNoBalPrt = 0;
            }
        }
        else
        {
            sCntNoBalPrt = 0;
        }
    }
    /*失衡保护释放*/
    else
    {
        if(ABS(gVoltMax, gVoltMin) <= gVoltNoBalPrtRls)
        {
            sCntNoBalPrtRls++;
            if(sCntNoBalPrtRls >= gDlyNoBalPrtRls)
            {
                PrtNoBalance = 0;
                sCntNoBalPrtRls = 0;
            }
        }
        else
        {
            sCntNoBalPrtRls = 0;
        }
    }
}



//===================================================================
//函数名称: void SPFD_Fault_ChgMOSInvalid(void))
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述:
//注意事项:  充电MOS失效故障
//===================================================================

void SPFD_Fault_ChgMOSInvalid(void)
{
    static u16 sCntCMosInval = 0;  			//充电MOS失效延时计数

    /*充电MOS失效保护----------------------------------------*/
    if(0 == PrtChrgMosInvalid)
    {
        if((CUT == CmosState) && (eCHRG == gWorkState) && (gACurValue >= CUR_MOS_INVALID) && (eConnect == gChrgSignal))
        {
            sCntCMosInval++;
            if(sCntCMosInval >= DELAY_CHG_MOS_INVAL)
            {
                PrtChrgMosInvalid = 1;
                sCntCMosInval = 0;
            }
        }
        else
        {
            sCntCMosInval = 0;
        }
    }
}


//===================================================================
//函数名称: void SPFD_Fault_DischgMOSInvalid(void))
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述:
//注意事项:  放电MOS失效故障
//===================================================================

void SPFD_Fault_DischgMOSInvalid(void)
{
    static u16 sCntDMosInval = 0;  			//放电MOS失效延时计数
    /*放电MOS失效保护----------------------------------------*/
    if(0 == PrtDiscMosInvalid)
    {
        if((CUT == DmosState) && (eDISCHRG == gWorkState) && (gACurValue >= CUR_MOS_INVALID))
        {
            sCntDMosInval++;
            if(sCntDMosInval >= DELAY_DISC_MOS_INVAL)
            {
                PrtDiscMosInvalid = 1;
                sCntDMosInval = 0;
            }
        }
        else
        {
            sCntDMosInval = 0;
        }
    }
}
//===================================================================
//函数名称: void SPFD_Fault_MOSTempDisconnect(void))
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述:
//注意事项:  MOS样断线故障
//===================================================================

void Fault_MOSTempDisconnect(void)
{
    static u16 sCntMosHighTemp = 0;			//MOS高温保护计数
    static u16 sCntMosHTempRls = 0;			//MOS高温保护释放计数
    /*MOS温度保护*/
    if(0 == PrtMosHighTemp)
    {
        if(gMosTemp >= gTempMosHTPrt)
        {
            sCntMosHighTemp++;
            if(sCntMosHighTemp >= gDlyMosHTPrt)
            {
                PrtMosHighTemp = 1;
                sCntMosHighTemp = 0;
            }
        }
        else
        {
            sCntMosHighTemp = 0;
        }
    }

    /*MOS温度保护恢复*/
    else
    {
        if(gMosTemp <= gTempMosHTPrtRls)
        {
            sCntMosHTempRls++;
            if(sCntMosHTempRls >= gDlyMosHTPrtRls)
            {
                PrtMosHighTemp = 0;
                sCntMosHTempRls = 0;
            }
        }
        else
        {
            sCntMosHTempRls = 0;
        }
    }
}

//===================================================================
//函数名称: void SPFD_Fault_TempDisconnect(void))
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述:
//注意事项:  温度采样断线故障
//===================================================================
void SPFD_Fault_MOSTempDisconnect(void)
{
    static u16 sCntMosTDisconn  = 0; 		//MOS温度采集断线计数
    static u16 sCntMosTDisRls   = 0; 		//MSO温度采集断线释放计数
    /*MOS温度断线*/
    if(0 == MosTempDisconn)
    {
        if((gMosTemp < MIN_TEMP_TABLE) || (gMosTemp > MAX_TEMP_TABLE))
        {
            sCntMosTDisconn++;
            if(sCntMosTDisconn >= 50)
            {
                MosTempDisconn = 1;
                sCntMosTDisconn = 0;
            }
        }
        else
        {
            sCntMosTDisconn = 0;
        }
    }
    /*MOS温度断线恢复*/
    else
    {
        if((gMosTemp >= MIN_TEMP_TABLE) && (gMosTemp <= MAX_TEMP_TABLE))
        {
            sCntMosTDisRls++;
            if(sCntMosTDisRls >= 50)
            {
                MosTempDisconn = 0;
                sCntMosTDisRls = 0;
            }
        }
        else
        {
            sCntMosTDisRls = 0;
        }
    }

}



//===================================================================
//函数名称: void SPFD_Fault_TempDisconnect(void))
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述:
//注意事项:  温度采样断线故障
//===================================================================
void SPFD_Fault_TempDisconnect(void)
{
    static u16 sCntCellTDisconn = 0; 		//电芯温度采集断线计数
    static u16 sCntCellTDisRls  = 0; 		//电芯温度采集断线释放计数
    /*电芯温度采集断线---------------------------------------*/
    if(0 == CellTempDisconn)
    {
        if((gTemp[0] < MIN_TEMP_TABLE) || (gTemp[0] > MAX_TEMP_TABLE)
                || (gTemp[1] < MIN_TEMP_TABLE) || (gTemp[1] > MAX_TEMP_TABLE))
        {
            sCntCellTDisconn++;
            if(sCntCellTDisconn >= 50)
            {
                CellTempDisconn = 1;
                sCntCellTDisconn = 0;
            }
        }
        else
        {
            sCntCellTDisconn = 0;
        }
    }
    else
    {
        if((gTemp[0] >= MIN_TEMP_TABLE) && (gTemp[0] <= MAX_TEMP_TABLE)
                && (gTemp[1] >= MIN_TEMP_TABLE) && (gTemp[1] <= MAX_TEMP_TABLE))
        {
            sCntCellTDisRls++;
            if(sCntCellTDisRls >= 50)
            {
                CellTempDisconn = 0;
                sCntCellTDisRls = 0;
            }
        }
        else
        {
            sCntCellTDisRls = 0;
        }
    }
}



//===================================================================
//函数名称: void SPFD_Fault_VoltDisconnect(void))
//输入参数: void
//输出参数: void
//返回值  : void
//功能描述:
//          电芯断线一个电压变小，相邻的电压变大
//          电芯断线：当前节电压向平均电压以下CELL_DISCONNECT_OFFSET_LOW偏移
//          下一节电压向平均电压以上CELL_DISCONNECT_OFFSET_HIGH偏移
//          断线恢复阈值范围：平均电压±CELL_DISCONNECT_DEVIA_RECOV 之间
//          最后一节断线时，采集电压在1V以下：CELL_DISCONNECT_LAST_LOW
//注意事项:  电压采样断线故障
//===================================================================

void SPFD_Fault_VoltDisconnect(void)
{
    u8 i = 0;
    static u8 sCntDiscon[CELL_NUM];
    static u8 sCntDisconMinus[CELL_NUM];
    static u8 sCntRlsDiscon[CELL_NUM];

    for(i = 0; i < CELL_NUM - 1; i++)
    {
        //两节断线情况
        if((i < CELL_NUM - 2) && (gVolt[i] < gVoltAvg - CELL_DISCONNECT_OFFSET_LOW) && (gVolt[i + 2] > gVoltAvg + CELL_DISCONNECT_OFFSET_HIGH))
        {
            sCntDiscon[i]++;
            sCntRlsDiscon[i] = 0;
            if(sCntDiscon[i] >= DELAY_CELL_DISCONNECT_PRT)
            {
                SETBIT32(gStaDisconnect, i);
                SETBIT32(gStaDisconnect, i + 1);
                sCntDiscon[i] = 0;
            }
        }
        //单节断线情况
        else if((gVolt[i] < gVoltAvg - CELL_DISCONNECT_OFFSET_LOW) && (gVolt[i + 1] > gVoltAvg + CELL_DISCONNECT_OFFSET_HIGH))
        {
            sCntDiscon[i]++;
            sCntRlsDiscon[i] = 0;
            if(sCntDiscon[i] >= DELAY_CELL_DISCONNECT_PRT)
            {
                SETBIT32(gStaDisconnect, i);
                sCntDiscon[i] = 0;
            }
        }
        //最后两节断线情况
        else if((gVolt[i] < gVoltAvg - CELL_DISCONNECT_OFFSET_LOW) && (gVolt[i + 1] < gVoltAvg - CELL_DISCONNECT_OFFSET_LOW))
        {
            sCntDiscon[i]++;
            sCntRlsDiscon[i] = 0;
            if(sCntDiscon[i] >= DELAY_CELL_DISCONNECT_PRT)
            {
                SETBIT32(gStaDisconnect, i);
                sCntDiscon[i] = 0;
            }
        }
        else
        {
            //连续10s,电压在平均电压ABS(300mV)，则清除断线标识
            if(((gVolt[i] > gVoltAvg - CELL_DISCONNECT_DEVIA_RECOV) && (gVolt[i] < gVoltAvg + CELL_DISCONNECT_DEVIA_RECOV))
                    && ((gVolt[i + 1] > gVoltAvg - CELL_DISCONNECT_DEVIA_RECOV) && (gVolt[i + 1] < gVoltAvg + CELL_DISCONNECT_DEVIA_RECOV)))
            {
                sCntRlsDiscon[i]++;
                sCntDiscon[i] = 0;
                if(sCntRlsDiscon[i] >= DELAY_CELL_DISCONNECT_RLS)
                {
                    CLRBIT32(gStaDisconnect, i);
                    sCntRlsDiscon[i] = 0;
                }
            }
            else
            {
                sCntRlsDiscon[i] = 0;
            }
        }
        if(i == (CELL_NUM - CELL_NUM))
        {
            if(gVolt[i] < CELL_DISCONNECT_LAST_LOW)
            {
                sCntDiscon[i]++;
                sCntRlsDiscon[i] = 0;
                if(sCntDiscon[i] >= DELAY_CELL_DISCONNECT_PRT)
                {
                    SETBIT32(gStaDisconnect, i);
                    sCntDiscon[i] = 0;
                }
            }
            else
            {
                sCntRlsDiscon[i]++;
                sCntDiscon[i] = 0;
                if(sCntRlsDiscon[i] >= DELAY_CELL_DISCONNECT_RLS)
                {
                    CLRBIT32(gStaDisconnect, i);
                    sCntRlsDiscon[i] = 0;
                }
            }
        }

        //每30S，sCntDiscon减少1次，防止断线误判的情况
        if(sCntDiscon[i] >= 1)
        {
            sCntDisconMinus[i]++;
            if(sCntDisconMinus[i] >= 30)
            {
                sCntDisconMinus[i] = 0;
                sCntDiscon[i]--;
            }
        }
        else
        {
            sCntDisconMinus[i] = 0;
        } 
        } 
        //The last cell is open wire
        if(i == (CELL_NUM - 1))
        {
            if(gVolt[i] < CELL_DISCONNECT_LAST_LOW)
            {
                sCntDiscon[i]++;
                sCntRlsDiscon[i] = 0;
                if(sCntDiscon[i] >= DELAY_CELL_DISCONNECT_PRT)
                {
                    SETBIT32(gStaDisconnect, i);
                    sCntDiscon[i] = 0;
                }
            }
            else
            {
                sCntRlsDiscon[i]++;
                sCntDiscon[i] = 0;
                if(sCntRlsDiscon[i] >= DELAY_CELL_DISCONNECT_RLS)
                {
                    CLRBIT32(gStaDisconnect, i);
                    sCntRlsDiscon[i] = 0;
                }
            }
        }
    //设置断线保护标志
    if(gStaDisconnect > 0)
    {
        PrtDisConnect = 1;
    }
    else
    {
        PrtDisConnect = 0;
    }
}

