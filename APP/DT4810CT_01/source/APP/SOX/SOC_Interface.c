
#include "rtwtypes.h"
#include "SOC_Interface.h"
#include "data.h"

#include "SOC_Middleware.h"

t_SocPackGlobalInfoTypeDef tSocPackGlobalInfo = {0};  //SOC包全局信息
t_SocPackInputInfoTypeDef tSocPackInputInfo = {0};    //SOC包输入信�?
t_SocPackOutPutInfoTypeDef tSocPackOutputInfo = {0};  //SOC包输出信�?

/*
* 全局信号（标定量）定�?
*/
// 用于标定的全局变量：PackBSOC_1e5
//S32_gPackBSOC
//Get_S32_gPackBSOC
//Set_S32_gPackBSOC
int32_T Get_S32_gPackBSOC(void)
{
    return tSocPackGlobalInfo.S32_gPackBSOC;
}

void Set_S32_gPackBSOC(int32_T arg_S32_gPackBSOC)
{
    tSocPackGlobalInfo.S32_gPackBSOC = arg_S32_gPackBSOC;
}

// 用于标定的全局变量：历史充放电循环次数
//U32_gHisSumCycNum
//Set_U32_gHisSumCycNum
uint32_T Get_U32_gHisSumCycNum()
{
    return tSocPackGlobalInfo.U32_gHisSumCycNum;
}

void Set_U32_gHisSumCycNum(uint32_T arg_U32_gHisSumCycNum)
{
    tSocPackGlobalInfo.U32_gHisSumCycNum = arg_U32_gHisSumCycNum;
}

// 用于标定的全局变量：历史充电总容�?
//U32_gPackHisChgCap
//Get_U32_gPackHisChgCap
//Set_U32_gPackHisChgCap

uint32_T Get_U32_gPackHisChgCap()
{
    return tSocPackGlobalInfo.U32_gPackHisChgCap;
}
void Set_U32_gPackHisChgCap(uint32_T arg_U32_gPackHisChgCap)
{
    tSocPackGlobalInfo.U32_gPackHisChgCap = arg_U32_gPackHisChgCap;
}

// 用于标定的全局变量：历史放电总容�?
//U32_gPackHisDisChgCap
//Get_U32_gPackHisDisChgCap
//Set_U32_gPackHisDisChgCap

uint32_T Get_U32_gPackHisDisChgCap()
{
    return tSocPackGlobalInfo.U32_gPackHisDisChgCap;
}
void Set_U32_gPackHisDisChgCap(uint32_T arg_U32_gPackHisDisChgCap)
{
    tSocPackGlobalInfo.U32_gPackHisDisChgCap = arg_U32_gPackHisDisChgCap;
}

// 用于标定的全局变量：PackSOH
//U16_gSOH_FCC
//Get_U16_gSOH_FCC
//Set_U16_gSOH_FCC

uint16_T Get_U16_gSOH_FCC()
{
    return tSocPackGlobalInfo.U16_gSOH_FCC;
}

void Set_U16_gSOH_FCC(uint16_T arg_U16_gSOH_FCC)
{
    tSocPackGlobalInfo.U16_gSOH_FCC = arg_U16_gSOH_FCC;
}

// 用于标定的全局变量：PackSOH
//U8_gSOH_FCC_Coefficient
//Get_U8_gSOH_FCC_Coefficient
//Set_U8_gSOH_FCC_Coefficient

uint8_T Get_U8_gSOH_FCC_Coefficient()
{
    return tSocPackGlobalInfo.U8_gSOH_FCC_Coefficient;
}

void Set_U8_gSOH_FCC_Coefficient(uint8_T arg_gSOH_FCC_Coefficient)
{
    tSocPackGlobalInfo.U8_gSOH_FCC_Coefficient = arg_gSOH_FCC_Coefficient;
}

// 用于标定的全局变量：PackTSOC_disp
//U16_gPackTSOCDisp
//Get_U16_gPackTSOCDisp
//Set_U16_gPackTSOCDisp

uint16_T Get_U16_gPackTSOCDisp()
{
    return tSocPackGlobalInfo.U16_gPackTSOCDisp;
}
void Set_U16_gPackTSOCDisp(uint16_T arg_U16_gPackTSOCDisp)
{
    tSocPackGlobalInfo.U16_gPackTSOCDisp = arg_U16_gPackTSOCDisp;
}

// 用于标定的全局变量：历史充电总能�?
//U32_gPackHisChgEng
//Get_U32_gPackHisChgEng
//Set_U32_gPackHisChgEng

//uint32_T Get_U32_gPackHisChgEng()
//{
//	return tSocPackGlobalInfo.U32_gPackHisChgEng;
//}
//void Set_U32_gPackHisChgEng(uint32_T arg_U32_gPackHisChgEng)
//{
//    tSocPackGlobalInfo.U32_gPackHisChgEng= arg_U32_gPackHisChgEng;
//}

// 用于标定的全局变量：历史放电总能�?
//U32_gPackHisDisChgEng
//Get_U32_gPackHisDisChgEng
//Set_U32_gPackHisDisChgEng

//uint32_T Get_U32_gPackHisDisChgEng()
//{
//	return tSocPackGlobalInfo.U32_gPackHisDisChgEng;
//}
//void Set_U32_gPackHisDisChgEng(uint32_T arg_U32_gPackHisDisChgEng)
//{
//    tSocPackGlobalInfo.U32_gPackHisDisChgEng= arg_U32_gPackHisDisChgEng;
//}

/*
* 输入信号声明
*/
// 从控数据接收完成标志 0：正�?1：失�?
uint8_T Get_Vsx_rcvSCU_fail()
{
    return tSocPackInputInfo.Vsx_rcvSCU_fail;
}

// 单体电压最大�?
uint16_T Get_Vxx_cell_v_max()
{
    tSocPackInputInfo.Vxx_cell_v_max = gVoltMax;
    return tSocPackInputInfo.Vxx_cell_v_max;
}

// 单体电压最小�?
uint16_T Get_Vxx_cell_v_min()
{
    tSocPackInputInfo.Vxx_cell_v_min = gVoltMin;
    return tSocPackInputInfo.Vxx_cell_v_min;
}

// 单体温度最小�?
int16_T Get_Vxx_temp_min()
{
    u16 art = 0;
    art = gTempMin;
    tSocPackInputInfo.Vxx_temp_min = art;
    return tSocPackInputInfo.Vxx_temp_min;
}

// NVM中历史充/放电总容量总线数据校验标志 0：正�?1：失�?
uint8_T Get_Vsx_NVMHisSumCapBusChk_fail()
{
    return tSocPackInputInfo.Vsx_NVMHisSumCapBusChk_fail;
}

// NVM中历史充电总容�?
uint32_T Get_Mxx_HisChgSumCap()
{
    return tSocPackInputInfo.Mxx_HisChgSumCap;
}

// NVM中历史放电总容�?
uint32_T Get_Mxx_HisDisChgSumCap()
{
    return tSocPackInputInfo.Mxx_HisDisChgSumCap;
}

// NVM中历史充/放电总能量总线数据校验标志 0：正�?1：失�?
//uint8_T Get_Vsx_NVMHisSumEngBusChk_fail()
//{
//	return tSocPackInputInfo.Vsx_NVMHisSumEngBusChk_fail;
//}

// NVM中历史充电总能�?
//uint32_T Get_Mxx_HisChgSumEng()
//{
//	return tSocPackInputInfo.Mxx_HisChgSumEng;
//}

//// NVM中历史放电总能�?
//uint32_T Get_Mxx_HisDisChgSumEng()
//{
//	return tSocPackInputInfo.Mxx_HisDisChgSumEng;
//}

// NVM中历史充/放电循环次数总线数据校验标志 0：正�?1：失�?
uint8_T Get_Vsx_NVMCycNumBusChk_fail()
{
    return tSocPackInputInfo.Vsx_NVMCycNumBusChk_fail;
}

// NVM中累计循环次�?
uint32_T Get_Mxx_HisSumCycNum()
{
    return tSocPackInputInfo.Mxx_HisSumCycNum;
}

//--------
// NVM中当次循环TSOC_disp变化�?
uint16_T Get_Mxx_delta_tsoc_Cyc()
{
    return tSocPackInputInfo.Mxx_delta_tsoc_Cyc;
}

// NVM中SOH相关总线数据校验标志 0：正�?1：失�?
uint8_T Get_Vsx_NVMSohBusChk_fail()
{
    return tSocPackInputInfo.Vsx_NVMSohBusChk_fail;
}

// NVM中通过满充容量计算的SOH
uint16_T Get_Mxx_soh_FCC()
{
    return tSocPackInputInfo.Mxx_soh_FCC;
}

// NVM中通过满充容量计算的SOH在PackSOH计算中的权重
uint8_T Get_Mxx_soh_FCC_Coefficient()
{
    return tSocPackInputInfo.Mxx_soh_FCC_Coefficient;
}

// 电池包电流，单位为mA
int32_T Get_Vxx_pack_current()
{
    tSocPackInputInfo.Vxx_pack_current = gCurrent;
    return tSocPackInputInfo.Vxx_pack_current;
}

// 电池包满充标志位 0：未满充 1：充�?
uint8_T Get_Vsx_FullChargeFlag()
{
//	tSocPackInputInfo.Vsx_FullChargeFlag = gSocMidFullChargeFlag;
    return tSocPackInputInfo.Vsx_FullChargeFlag;
}

// 电池包小电流静置时间 单位：s
uint32_T Get_Vxx_SmallCurrentRelaxTime()
{
    tSocPackInputInfo.Vxx_SmallCurrentRelaxTime = gRelaxTime;
    return tSocPackInputInfo.Vxx_SmallCurrentRelaxTime;
}

// 电池包满放标志位 0：未放空 1：放�?
uint8_T Get_Vsx_FullDischargeFlag()
{
//	tSocPackInputInfo.Vsx_FullDischargeFlag = gSocMidFullDischargeFlag;
    return tSocPackInputInfo.Vsx_FullDischargeFlag;
}

// BOL阶段Pack的相对于电芯总容量的SOH
uint16_T Get_Vxx_BOL_soh_FCC()
{
    tSocPackInputInfo.Vxx_BOL_soh_FCC = 920;		// 固定
    return tSocPackInputInfo.Vxx_BOL_soh_FCC;
}

// NVM中上一次FCC更新时的循环次数
uint32_T Get_Mxx_CycNum_FCC()
{
    return tSocPackInputInfo.Mxx_CycNum_FCC;
}
// 上端BSOC校正点数据有效标�?
//uint8_T Get_Vsx_UpCrct_ValidFlag()
//{
//	return tSocPackInputInfo.Vsx_UpCrct_ValidFlag;
//}

////------------
//// 上端BSOC校正点的PackBSOC
//int16_T Get_Vxx_UpCrct_PackBSOC()
//{
//	return tSocPackInputInfo.Vxx_UpCrct_PackBSOC;
//}

//// 上端BSOC校正点的历史充电总容�?
//uint32_T Get_Vxx_UpCrct_HisChgCap()
//{
//	return tSocPackInputInfo.Vxx_UpCrct_HisChgCap;
//}

// 上端BSOC校正点的历史放电总容�?
//uint32_T Get_Vxx_UpCrct_HisDisChgCap()
//{
//	return tSocPackInputInfo.Vxx_UpCrct_HisDisChgCap;
//}

//// 上端BSOC校正点的RTC时间
//uint32_T Get_Vxx_UpCrct_RTCAbsTime()
//{
//	return tSocPackInputInfo.Vxx_UpCrct_RTCAbsTime;
//}

//// 下端BSOC校正点数据有效标�?
//uint8_T Get_Vsx_LowCrct_ValidFlag()
//{
//	return tSocPackInputInfo.Vsx_LowCrct_ValidFlag;
//}

//// 下端BSOC校正点的PackBSOC
//int16_T Get_Vxx_LowCrct_PackBSOC()
//{
//	return tSocPackInputInfo.Vxx_LowCrct_PackBSOC;
//}

// 下端BSOC校正点的历史充电总容�?
//uint32_T Get_Vxx_LowCrct_HisChgCap()
//{
//	return tSocPackInputInfo.Vxx_LowCrct_HisChgCap;
//}

//// 下端BSOC校正点的历史放电总容�?
//uint32_T Get_Vxx_LowCrct_HisDisChgCap()
//{
//	return tSocPackInputInfo.Vxx_LowCrct_HisDisChgCap;
//}

//// 下端BSOC校正点的RTC时间
//uint32_T Get_Vxx_LowCrct_RTCAbsTime()
//{
//	return tSocPackInputInfo.Vxx_LowCrct_RTCAbsTime;
//}

//-------
// 所用BMU采集的单体电芯的总压，单位mV
//uint32_T Get_Vxx_SumVCell()
//{
//	tSocPackInputInfo.Vxx_SumVCell = gVoltSum;
//	return tSocPackInputInfo.Vxx_SumVCell;
//}

//// 充电额定功率，单位W
//uint32_T Get_Vxx_ChgPower_Rated()
//{
//	tSocPackInputInfo.Vxx_ChgPower_Rated = 384;
//	return tSocPackInputInfo.Vxx_ChgPower_Rated;		// 配置参数
//}

//// 放电额定功率，单位W
//uint32_T Get_Vxx_DisChgPower_Rated()
//{
//	tSocPackInputInfo.Vxx_DisChgPower_Rated = 864 ;
//	return tSocPackInputInfo.Vxx_DisChgPower_Rated;		// 配置参数
//}

/*
* 输出信号声明
*/
// SOC初始化任务开始运行标�?0：未运行 1：运�?	uint8
//Vsx_gSOCInitCalcStartFlag
//get_Vsx_gSOCInitCalcStartFlag
//Set_Vsx_gSOCInitCalcStartFlag
void Set_Vsx_gSOCInitCalcStartFlag(uint8_T arg_gSOCInitCalcStartFlag)
{
    tSocPackOutputInfo.Vsx_gSOCInitCalcStartFlag = arg_gSOCInitCalcStartFlag;
}

uint8_T get_Vsx_gSOCInitCalcStartFlag()
{
    return tSocPackOutputInfo.Vsx_gSOCInitCalcStartFlag;
}

// SOC初始化任务计算出来的Pack_bsoc  int16
// Vxx_pack_bsoc_wkup
void Set_Vxx_pack_bsoc_wkup(int16_T arg_gpack_bsoc_wkup)
{
    tSocPackOutputInfo.Vxx_pack_bsoc_wkup = arg_gpack_bsoc_wkup;
}
// get_Vxx_pack_bsoc_wkup
int16_T get_Vxx_pack_bsoc_wkup()
{
    return tSocPackOutputInfo.Vxx_pack_bsoc_wkup;
}

// SOC初始化任务计算出来的Pack_tsoc_disp  uint16
// Vxx_tsoc_disp_wkup
// get_Vxx_tsoc_disp_wkup
// Set_Vxx_tsoc_disp_wkup
void Set_Vxx_tsoc_disp_wkup(uint16_T arg_tsoc_disp_wkup)
{
    tSocPackOutputInfo.Vxx_tsoc_disp_wkup = arg_tsoc_disp_wkup;
}
uint16_T get_Vxx_tsoc_disp_wkup()
{
    return tSocPackOutputInfo.Vxx_tsoc_disp_wkup;
}

// 安时积分任务开始运行标�?0：未运行 1：运�? uint8
// Vsx_gBSOCIntgStartFlag
// get_Vsx_gBSOCIntgStartFlag
// Set_Vsx_gBSOCIntgStartFlag
void Set_Vsx_gBSOCIntgStartFlag(uint8_T arg_gBSOCIntgStartFlag)
{
    tSocPackOutputInfo.Vsx_gBSOCIntgStartFlag = arg_gBSOCIntgStartFlag;
}
uint8_T get_Vsx_gBSOCIntgStartFlag()
{
    return tSocPackOutputInfo.Vsx_gBSOCIntgStartFlag;
}

// 单体电芯电流，单位Ma		int32
// Vxx_cell_current
// get_Vxx_cell_current
// Set_Vxx_cell_current
void Set_Vxx_cell_current(int32_T arg_cell_current)
{
    tSocPackOutputInfo.Vxx_cell_current = arg_cell_current;
}
int32_T get_Vxx_cell_current()
{
    return tSocPackOutputInfo.Vxx_cell_current;
}

// 自每次BMS上电起Pack充电的总积分电�?	uint32
// Vxx_PackChgIntgCap
// get_Vxx_PackChgIntgCap
// Set_Vxx_PackChgIntgCap
void Set_Vxx_PackChgIntgCap(uint32_T arg_PackChgIntgCap)
{
    tSocPackOutputInfo.Vxx_PackChgIntgCap = arg_PackChgIntgCap;
}
uint32_T get_Vxx_PackChgIntgCap()
{
    return tSocPackOutputInfo.Vxx_PackChgIntgCap;
}

// 自每次BMS上电起Pack放电的总积分电�?	uint32
// Vxx_PackDisChgIntgCap
// get_Vxx_PackDisChgIntgCap
// Set_Vxx_PackDisChgIntgCap
void Set_Vxx_PackDisChgIntgCap(uint32_T arg_PackDisChgIntgCap)
{
    tSocPackOutputInfo.Vxx_PackDisChgIntgCap = arg_PackDisChgIntgCap;
}
uint32_T get_Vxx_PackDisChgIntgCap()
{
    return tSocPackOutputInfo.Vxx_PackDisChgIntgCap;
}

// 自每次BMS上电起Pack积分的BSOC			int16
// Vxx_IntgBSOC
// get_Vxx_IntgBSOC
// Set_Vxx_IntgBSOC
void Set_Vxx_IntgBSOC(int32_T arg_IntgBSOC)
{
    tSocPackOutputInfo.Vxx_IntgBSOC = arg_IntgBSOC;
}
int32_T get_Vxx_IntgBSOC()
{
    return tSocPackOutputInfo.Vxx_IntgBSOC;
}

// 计算历史充放电总容量任务开始运行标�?0：未运行 1：运�?uint8
// Vsx_gHisCapCalcStartFlag
// get_Vsx_gHisCapCalcStartFlag
// Set_Vsx_gHisCapCalcStartFlag
void Set_Vsx_gHisCapCalcStartFlag(uint8_T arg_gHisCapCalcStartFlag)
{
    tSocPackOutputInfo.Vsx_gHisCapCalcStartFlag = arg_gHisCapCalcStartFlag;
}
uint8_T get_Vsx_gHisCapCalcStartFlag()
{
    return tSocPackOutputInfo.Vsx_gHisCapCalcStartFlag;
}

// 历史充电总积分电�?	uint32
// Sxx_HisChgSumCap
// get_Sxx_HisChgSumCap
// Set_Sxx_HisChgSumCap
void Set_Sxx_HisChgSumCap(uint32_T arg_HisChgSumCap)
{
    tSocPackOutputInfo.Sxx_HisChgSumCap = arg_HisChgSumCap;
}
uint32_T get_Sxx_HisChgSumCap()
{
    return tSocPackOutputInfo.Sxx_HisChgSumCap;
}

// 历史放电总积分电�?	uint32
// Sxx_HisDisChgSumCap
// get_Sxx_HisDisChgSumCap
// Set_Sxx_HisDisChgSumCap
void Set_Sxx_HisDisChgSumCap(uint32_T arg_HisDisChgSumCap)
{
    tSocPackOutputInfo.Sxx_HisDisChgSumCap = arg_HisDisChgSumCap;
}
uint32_T get_Sxx_HisDisChgSumCap()
{
    return tSocPackOutputInfo.Sxx_HisDisChgSumCap;
}

// BSOC计算任务开始运行标�?0：未运行 1：运�?	uint8
// Vsx_gBSOCCalcStartFlag
// get_Vsx_gBSOCCalcStartFlag
// Set_Vsx_gBSOCCalcStartFlag
void Set_Vsx_gBSOCCalcStartFlag(uint8_T arg_gBSOCCalcStartFlag)
{
    tSocPackOutputInfo.Vsx_gBSOCCalcStartFlag = arg_gBSOCCalcStartFlag;
}
uint8_T get_Vsx_gBSOCCalcStartFlag()
{
    return tSocPackOutputInfo.Vsx_gBSOCCalcStartFlag;
}

// packBSOC			int16
// Sxx_pack_bsoc
// get_Sxx_pack_bsoc
// Set_Sxx_pack_bsoc
void Set_Sxx_pack_bsoc(int16_T arg_pack_bsoc)
{
    //gBSOC = arg_pack_bsoc;
    tSocPackOutputInfo.Sxx_pack_bsoc = arg_pack_bsoc;
}
int16_T get_Sxx_pack_bsoc()
{
    return tSocPackOutputInfo.Sxx_pack_bsoc;
}

// BSOC修正标志 0：修�?1：未修正	uint8
// Vsx_BSOCCorrectionFlag
// get_Vsx_BSOCCorrectionFlag
// Set_Vsx_BSOCCorrectionFlag
void Set_Vsx_BSOCCorrectionFlag(uint8_T arg_BSOCCorrectionFlag)
{
    tSocPackOutputInfo.Vsx_BSOCCorrectionFlag = arg_BSOCCorrectionFlag;
    if(arg_BSOCCorrectionFlag == 1)
    {
        gRelaxTime = 0;
    }
}
uint8_T get_Vsx_BSOCCorrectionFlag()
{
    return tSocPackOutputInfo.Vsx_BSOCCorrectionFlag;
}

// TSOC计算任务开始运行标�?0：未运行 1：运�?	uint8
// Vsx_gTSOCCalcStartFlag
// get_Vsx_gTSOCCalcStartFlag
// Set_Vsx_gTSOCCalcStartFlag
void Set_Vsx_gTSOCCalcStartFlag(uint8_T arg_gTSOCCalcStartFlag)
{
    tSocPackOutputInfo.Vsx_gTSOCCalcStartFlag = arg_gTSOCCalcStartFlag;
}
uint8_T get_Vsx_gTSOCCalcStartFlag()
{
    return tSocPackOutputInfo.Vsx_gTSOCCalcStartFlag;
}

// packTSOC		int16
// Vxx_pack_tsoc
// get_Vxx_pack_tsoc
// Set_Vxx_pack_tsoc
void Set_Vxx_pack_tsoc(int16_T arg_pack_tsoc)
{
    //gTSOC = arg_pack_tsoc;
    tSocPackOutputInfo.Vxx_pack_tsoc = arg_pack_tsoc;
}
int16_T get_Vxx_pack_tsoc()
{
    return tSocPackOutputInfo.Vxx_pack_tsoc;
}

// 计算TSOC_disp任务开始运行标�?0：未运行 1：运�?	uint8
// Vsx_gTSOCDispCalcStartFlag
// get_Vsx_gTSOCDispCalcStartFlag
// Set_Vsx_gTSOCDispCalcStartFlag
void Set_Vsx_gTSOCDispCalcStartFlag(uint8_T arg_gTSOCDispCalcStartFlag)
{
    tSocPackOutputInfo.Vsx_gTSOCDispCalcStartFlag = arg_gTSOCDispCalcStartFlag;
}
uint8_T get_Vsx_gTSOCDispCalcStartFlag()
{
    return tSocPackOutputInfo.Vsx_gTSOCDispCalcStartFlag;
}

// 输出显示的TSOC		uint16
// Sxx_tsoc_disp
// get_Sxx_tsoc_disp
// Set_Sxx_tsoc_disp
void Set_Sxx_tsoc_disp(uint16_T arg_tsoc_disp)
{
    u8 temp = ((arg_tsoc_disp % 100)> 50) ? 1 : 0;
    gSOC = (u8)(arg_tsoc_disp / 100) + temp;
    gRemainingCap = (gFullChrgCap / 100 * gSOC);
    tSocPackOutputInfo.Sxx_tsoc_disp = arg_tsoc_disp;
}
uint16_T get_Sxx_tsoc_disp()
{
    return tSocPackOutputInfo.Sxx_tsoc_disp;
}

// EDV修正任务开始运行标�?0：未运行 1：运�?	uint8
// Vsx_gEDVCorrectionStartFlag
// get_Vsx_gEDVCorrectionStartFlag
// Set_Vsx_gEDVCorrectionStartFlag
void Set_Vsx_gEDVCorrectionStartFlag(uint8_T arg_gEDVCorrectionStartFlag)
{
    tSocPackOutputInfo.Vsx_gEDVCorrectionStartFlag = arg_gEDVCorrectionStartFlag;
}
uint8_T get_Vsx_gEDVCorrectionStartFlag()
{
    return tSocPackOutputInfo.Vsx_gEDVCorrectionStartFlag;
}

// 根据EDV修正估计的目标TSOC，未进入修正TSOC_Est == TSOC  uint16
// Vxx_CV_Est
// get_Vxx_CV_Est
// Set_Vxx_CV_Est
void Set_Vxx_CV_Est(uint16_T arg_CV_Est)
{
    tSocPackOutputInfo.Vxx_CV_Est = arg_CV_Est;
}
uint16_T get_Vxx_CV_Est()
{
    return tSocPackOutputInfo.Vxx_CV_Est;
}

// 历史循环次数计算任务开始运行标�?0：未运行 1：运�?uint8
// Vsx_gCycNumCalcStartFlag
// get_Vsx_gCycNumCalcStartFlag
// Set_Vsx_gCycNumCalcStartFlag
void Set_Vsx_gCycNumCalcStartFlag(uint8_T arg_gCycNumCalcStartFlag)
{
    tSocPackOutputInfo.Vsx_gCycNumCalcStartFlag = arg_gCycNumCalcStartFlag;
}
uint8_T get_Vsx_gCycNumCalcStartFlag()
{
    return tSocPackOutputInfo.Vsx_gCycNumCalcStartFlag;
}

// TSOC_disp的变化量			uint16
// Sxx_delta_tsoc_disp
// get_Sxx_delta_tsoc_disp
// Set_Sxx_delta_tsoc_disp
void Set_Sxx_delta_tsoc_disp(uint16_T arg_delta_tsoc_disp)
{
    tSocPackOutputInfo.Sxx_delta_tsoc_Cyc = arg_delta_tsoc_disp;
}
uint16_T get_Sxx_delta_ChgCap_Cyc()
{
    return tSocPackOutputInfo.Sxx_delta_tsoc_Cyc;
}

// 历史循环次数					uint32
// Sxx_HisSumCycNum
// get_Sxx_HisSumCycNum
// Set_Sxx_HisSumCycNum
void Set_Sxx_HisSumCycNum(uint32_T arg_HisSumCycNum)
{
    gCycleCount = (u16)arg_HisSumCycNum;
    tSocPackOutputInfo.Sxx_HisSumCycNum = arg_HisSumCycNum;
}
uint32_T get_Sxx_HisSumCycNum()
{
    return tSocPackOutputInfo.Sxx_HisSumCycNum;
}

// 计算1s平均电流任务开始运行标�?0：未运行 1：运�?	uint8
// Vsx_gAvgCurrentCalcStartFlag
// get_Vsx_gAvgCurrentCalcStartFlag
// Set_Vsx_gAvgCurrentCalcStartFlag
//void Set_Vsx_gAvgCurrentCalcStartFlag(uint8_T arg_gAvgCurrentCalcStartFlag)
//{
//	tSocPackOutputInfo.Vsx_gAvgCurrentCalcStartFlag = arg_gAvgCurrentCalcStartFlag;
//}
//uint8_T get_Vsx_gAvgCurrentCalcStartFlag()
//{
//	return tSocPackOutputInfo.Vsx_gAvgCurrentCalcStartFlag;
//}

// 容量估算任务开始标�?		uint8
// Vsx_gCapacityEstStartFlag
// get_Vsx_gCapacityEstStartFlag
// Set_Vsx_gCapacityEstStartFlag
//void Set_Vsx_gCapacityEstStartFlag(uint8_T arg_gCapacityEstStartFlag)
//{
//	tSocPackOutputInfo.Vsx_gCapacityEstStartFlag = arg_gCapacityEstStartFlag;
//}
//uint8_T get_Vsx_gCapacityEstStartFlag()
//{
//	return tSocPackOutputInfo.Vsx_gCapacityEstStartFlag;
//}

// 写入BSOC上端修正点数据命令（将当前PackBSOC、历史充放电电量、RTC时间写入相应存储区间）uint8
// Vsx_SetUpCrct_CMD
// get_Vsx_SetUpCrct_CMD
// Set_Vsx_SetUpCrct_CMD
//void Set_Vsx_SetUpCrct_CMD(uint8_T arg_SetUpCrct_CMD)
//{
//	tSocPackOutputInfo.Vsx_SetUpCrct_CMD = arg_SetUpCrct_CMD;
//	SocMidTask_SetUpCrctCMD();
//}
//uint8_T get_Vsx_SetUpCrct_CMD()
//{
//	return tSocPackOutputInfo.Vsx_SetUpCrct_CMD;
//}

// 复位BSOC上端修正点数据命令（将存储区间中PackBSOC、历史充放电电量、RTC时间数据复位为初始值） uint8
// Vsx_ClearUpCrct_CMD
// get_Vsx_ClearUpCrct_CMD
// Set_Vsx_ClearUpCrct_CMD
//void Set_Vsx_ClearUpCrct_CMD(uint8_T arg_ClearUpCrct_CMD)
//{
//	tSocPackOutputInfo.Vsx_ClearUpCrct_CMD = arg_ClearUpCrct_CMD;
//	SocMidTask_ClearUpCrct_CMD();
//}
//uint8_T get_Vsx_ClearUpCrct_CMD()
//{
//	return tSocPackOutputInfo.Vsx_ClearUpCrct_CMD;
//}

// 写入BSOC下端修正点数据命令（将当前PackBSOC、历史充放电电量、RTC时间写入相应存储区间�?uint8
// Vsx_SetLowCrct_CMD
// get_Vsx_SetLowCrct_CMD
// Set_Vsx_SetLowCrct_CMD
//void Set_Vsx_SetLowCrct_CMD(uint8_T arg_SetLowCrct_CMD)
//{
//	tSocPackOutputInfo.Vsx_SetLowCrct_CMD = arg_SetLowCrct_CMD;
//	SocMidTask_SetLowCrct_CMD();
//}
//uint8_T get_Vsx_SetLowCrct_CMD()
//{
//	return tSocPackOutputInfo.Vsx_SetLowCrct_CMD;
//}

// 复位BSOC下端修正点数据命令（将存储区间中PackBSOC、历史充放电电量、RTC时间数据复位为初始值）uint8
// Vsx_ClearLowCrct_CMD
// get_Vsx_ClearLowCrct_CMD
// Set_Vsx_ClearLowCrct_CMD
//void Set_Vsx_ClearLowCrct_CMD(uint8_T arg_ClearLowCrct_CMD)
//{
//	tSocPackOutputInfo.Vsx_ClearLowCrct_CMD = arg_ClearLowCrct_CMD;
//	SocMidTask_ClearLowCrct_CMD();
//}
//uint8_T get_Vsx_ClearLowCrct_CMD()
//{
//	return tSocPackOutputInfo.Vsx_ClearLowCrct_CMD;
//}

// 估计的电池包满放容量  uint32
// Vxx_CapEst
// get_Vxx_CapEst
// Set_Vxx_CapEst
//void Set_Vxx_CapEst(uint32_T arg_CapEst)
//{
//	tSocPackOutputInfo.Vxx_CapEst = arg_CapEst;
//}
//uint32_T get_Vxx_CapEst()
//{
//	return tSocPackOutputInfo.Vxx_CapEst;
//}

// 估算容量滤波任务开始标�? uint8
// Vsx_gCapEstFilterStartFlag
// get_Vsx_gCapEstFilterStartFlag
// Set_Vsx_gCapEstFilterStartFlag
//void Set_Vsx_gCapEstFilterStartFlag(uint8_T arg_gCapEstFilterStartFlag)
//{
//	tSocPackOutputInfo.Vsx_gCapEstFilterStartFlag = arg_gCapEstFilterStartFlag;
//}
//uint8_T get_Vsx_gCapEstFilterStartFlag()
//{
//	return tSocPackOutputInfo.Vsx_gCapEstFilterStartFlag;
//}

// 估算的容量滤波后的值有效标志位  	uint8
// Vsx_CapEstFilter_vld
// get_Vsx_CapEstFilter_vld
// Set_Vsx_CapEstFilter_vld
//void Set_Vsx_CapEstFilter_vld(uint8_T arg_CapEstFilter_vld)
//{
//	tSocPackOutputInfo.Vsx_CapEstFilter_vld = arg_CapEstFilter_vld;
//}
//uint8_T get_Vsx_CapEstFilter_vld()
//{
//	return tSocPackOutputInfo.Vsx_CapEstFilter_vld;
//}

// 估算的容量滤波后的�?	uint32
// Vxx_CapEstFilter
// get_Vxx_CapEstFilter
// Set_Vxx_CapEstFilter
//void Set_Vxx_CapEstFilter(uint32_T arg_CapEstFilter)
//{
//	tSocPackOutputInfo.Vxx_CapEstFilter = arg_CapEstFilter;
//}
//uint32_T get_Vxx_CapEstFilter()
//{
//	return tSocPackOutputInfo.Vxx_CapEstFilter;
//}

// 容量估算有效值的个数		uint8
// Vxx_CapEstNum
// get_Vxx_CapEstNum
// Set_Vxx_CapEstNum
//void Set_Vxx_CapEstNum(uint8_T arg_CapEstNum)
//{
//	tSocPackOutputInfo.Vxx_CapEstNum = arg_CapEstNum;
//}
//uint8_T get_Vxx_CapEstNum()
//{
//	return tSocPackOutputInfo.Vxx_CapEstNum;
//}

// 容量估算值数�?1*5		uint32
// Vtx_CapEstArray
// get_Vtx_CapEstArray
// Set_Vtx_CapEstArray
//void Set_Vtx_CapEstArray(uint8_T index, uint32_T arg_CapEst)
//{
//    if(index < 5)
//    {
//        tSocPackOutputInfo.Vtx_CapEstArray[index] = arg_CapEst;
//    }
//}
//uint32_T get_Vtx_CapEstArray(uint8_T index)
//{
//    u32 ret = 0;
//    if(index < 5)
//    {
//        ret = tSocPackOutputInfo.Vtx_CapEstArray[index];
//    }
//
//    return ret;
//}

// 满充满放容量计算任务开始运行标�?0：未运行 1：运�?uint8
// Vsx_gFCCCalcStartFlag
// get_Vsx_gFCCCalcStartFlag
// Set_Vsx_gFCCCalcStartFlag
void Set_Vsx_gFCCCalcStartFlag(uint8_T arg_gFCCCalcStartFlag)
{
    tSocPackOutputInfo.Vsx_gFCCCalcStartFlag = arg_gFCCCalcStartFlag;
}
uint8_T get_Vsx_gFCCCalcStartFlag()
{
    return tSocPackOutputInfo.Vsx_gFCCCalcStartFlag;
}

// 满充满放更新的容量�?	uint32
// Vxx_Update_FCC
// get_Vsx_Fcc_update_flag
// Set_Vsx_Fcc_update_flag
void Set_Vsx_Fcc_update_flag(uint32_T arg_Update_FCC)
{
    tSocPackOutputInfo.Vxx_Update_FCC = arg_Update_FCC;
}
uint32_T get_Vsx_Fcc_update_flag()
{
    return tSocPackOutputInfo.Vxx_Update_FCC;
}

// SOH计算任务开始运行标�?0：未运行 1：运�?uint8
// Vsx_gSOHCalcStartFlag
// get_Vsx_gSOHCalcStartFlag
// Set_Vsx_gSOHCalcStartFlag
void Set_Vsx_gSOHCalcStartFlag(uint8_T arg_gSOHCalcStartFlag)
{
    tSocPackOutputInfo.Vsx_gSOHCalcStartFlag = arg_gSOHCalcStartFlag;
}
uint8_T get_Vsx_gSOHCalcStartFlag()
{
    return tSocPackOutputInfo.Vsx_gSOHCalcStartFlag;
}

// 两种满充容量估算方法更新的满充容�? uint32
// Vxx_FCC
// get_Vxx_FCC
// Set_Vxx_FCC
void Set_Vxx_FCC(uint32_T arg_FCC)
{
    gFullChrgCap = arg_FCC;
    gRemainingCap = (gFullChrgCap / 100 * gSOC);
    tSocPackOutputInfo.Vxx_FCC = arg_FCC;
}
uint32_T get_Vxx_FCC()
{
    return tSocPackOutputInfo.Vxx_FCC;
}

// Pack SOH	 uint16
// Vxx_pack_soh
// get_Vxx_pack_soh
// Set_Vxx_pack_soh
void Set_Vxx_pack_soh(uint16_T arg_pack_soh)
{
    tSocPackOutputInfo.Vxx_pack_soh = arg_pack_soh;
}
uint16_T get_Vxx_pack_soh()
{
    return tSocPackOutputInfo.Vxx_pack_soh;
}

// Pack SOH disp	 uint16
// Vxx_pack_soh_disp
// get_Vxx_pack_soh_disp
// Set_Vxx_pack_soh_disp
void Set_Vxx_pack_soh_disp(uint16_T arg_pack_soh_disp)
{
    gSOH = (u8)(arg_pack_soh_disp / 100);
    tSocPackOutputInfo.Vxx_pack_soh_disp = arg_pack_soh_disp;
}
uint16_T get_Vxx_pack_soh_disp()
{
    return tSocPackOutputInfo.Vxx_pack_soh_disp;
}


// ---------------


// 根据满充容量计算的SOH	uint16
// Sxx_soh_FCC
// get_Sxx_soh_FCC
// Set_Sxx_soh_FCC
void Set_Sxx_soh_FCC(uint16_T arg_soh_FCC)
{
    tSocPackOutputInfo.Sxx_soh_FCC = arg_soh_FCC;
}
uint16_T get_Sxx_soh_FCC()
{
    return tSocPackOutputInfo.Sxx_soh_FCC;
}

// 满充容量计算的SOH所占权�?uint8
// Sxx_soh_FCC_Coefficient
// get_Sxx_soh_FCC_Coefficient
// Set_Sxx_soh_FCC_Coefficient
void Set_Sxx_soh_FCC_Coefficient(uint8_T arg_soh_FCC_Coefficient)
{
    tSocPackOutputInfo.Sxx_soh_FCC_Coefficient = arg_soh_FCC_Coefficient;
}
uint8_T get_Sxx_soh_FCC_Coefficient()
{
    return tSocPackOutputInfo.Sxx_soh_FCC_Coefficient;
}

// 历史充放电能量计算任务开始运行标�?0：未运行 1：运�?	uint8
// Vsx_gHisEnergyCalcStartFlag
// get_Vsx_gHisEnergyCalcStartFlag
// Set_Vsx_gHisEnergyCalcStartFlag
//void Set_Vsx_gHisEnergyCalcStartFlag(uint8_T arg_gHisEnergyCalcStartFlag)
//{
//	tSocPackOutputInfo.Vsx_gHisEnergyCalcStartFlag = arg_gHisEnergyCalcStartFlag;
//}
//uint8_T get_Vsx_gHisEnergyCalcStartFlag()
//{
//	return tSocPackOutputInfo.Vsx_gHisEnergyCalcStartFlag;
//}

// 机柜历史充电总能量，单位0.1KWH	uint32
// Sxx_HisChgSumEng
// get_Sxx_HisChgSumEng
// Set_Sxx_HisChgSumEng
//void Set_Sxx_HisChgSumEng(uint32_T arg_HisChgSumEng)
//{
//	tSocPackOutputInfo.Sxx_HisChgSumEng = arg_HisChgSumEng;
//}
//uint32_T get_Sxx_HisChgSumEng()
//{
//	return tSocPackOutputInfo.Sxx_HisChgSumEng;
//}

// 机柜历史放电总能量，单位0.1KWH	uint32
// Sxx_HisDisChgSumEng
// get_Sxx_HisDisChgSumEng
// Set_Sxx_HisDisChgSumEng
//void Set_Sxx_HisDisChgSumEng(uint32_T arg_HisChgSumEng)
//{
//	tSocPackOutputInfo.Sxx_HisDisChgSumEng = arg_HisChgSumEng;
//}
//uint32_T get_Sxx_HisDisChgSumEng()
//{
//	return tSocPackOutputInfo.Sxx_HisDisChgSumEng;
//}

// 剩余时间计算任务开始运行标�?0：未运行 1：运�?	uint8
// Vsx_gResTimeCalcStartFlag
// get_Vsx_gResTimeCalcStartFlag
// Set_Vsx_gResTimeCalcStartFlag
//void Set_Vsx_gResTimeCalcStartFlag(uint8_T arg_gResTimeCalcStartFlag)
//{
//	tSocPackOutputInfo.Vsx_gResTimeCalcStartFlag = arg_gResTimeCalcStartFlag;
//}
//uint8_T get_Vsx_gResTimeCalcStartFlag()
//{
//	return tSocPackOutputInfo.Vsx_gResTimeCalcStartFlag;
//}

// 充电剩余时间		uint32
// Vxx_ResChgTime
// get_Vxx_ResChgTime
// Set_Vxx_ResChgTime
//void Set_Vxx_ResChgTime(uint32_T arg_ResChgTime)
//{
//	tSocPackOutputInfo.Vxx_ResChgTime = arg_ResChgTime;
//}
//uint32_T get_Vxx_ResChgTime()
//{
//	return tSocPackOutputInfo.Vxx_ResChgTime;
//}

// 放电剩余时间		uint32
// Vxx_ResDisChgTime
// get_Vxx_ResDisChgTime
// Set_Vxx_ResDisChgTime
//void Set_Vxx_ResDisChgTime(uint32_T arg_ResDisChgTime)
//{
//	tSocPackOutputInfo.Vxx_ResDisChgTime = arg_ResDisChgTime;
//}
//uint32_T get_Vxx_ResDisChgTime()
//{
//	return tSocPackOutputInfo.Vxx_ResDisChgTime;
//}

// 数据存储任务开始运行标�?0：未运行 1：运�?	uint8
// Vsx_gDataStoreTaskStartFlag
// get_Vsx_gDataStoreTaskStartFlag
// Set_Vsx_gDataStoreTaskStartFlag
void Set_Vsx_gDataStoreTaskStartFlag(uint8_T arg_gDataStoreTaskStartFlag)
{
    tSocPackOutputInfo.Vsx_gDataStoreTaskStartFlag = arg_gDataStoreTaskStartFlag;
}
uint8_T get_Vsx_gDataStoreTaskStartFlag()
{
    return tSocPackOutputInfo.Vsx_gDataStoreTaskStartFlag;
}

// 数据存储NVM标志  0：不存储 1：存�?	uint8
// Vsx_NVMStoreFlag
// get_Vsx_NVMStoreFlag
// Set_Vsx_NVMStoreFlag
void Set_Vsx_NVMStoreFlag(uint8_T arg_NVMStoreFlag)
{
    tSocPackOutputInfo.Vsx_NVMStoreFlag = arg_NVMStoreFlag;

    if(1 == tSocPackOutputInfo.Vsx_NVMStoreFlag)
    {
        gStoreFlag = ACTIVE;
    }
}

uint8_T get_Vsx_NVMStoreFlag()
{
    return tSocPackOutputInfo.Vsx_NVMStoreFlag;
}

void Set_Sxx_CycNum_FCC(uint32_T arg)
{
    tSocPackOutputInfo.Sxx_CycNum_FCC = arg;

}
uint32_T get_Sxx_CycNum_FCC()
{
    return tSocPackOutputInfo.Sxx_CycNum_FCC;
}
/*
 * [EOF]
 */
