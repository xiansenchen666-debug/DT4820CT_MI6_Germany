#ifndef SOC_INTERFACE_H
#define SOC_INTERFACE_H

#include "rtwtypes.h"

#pragma pack(1)     //

// 数据结构
typedef struct
{
    int32_T		S32_gPackBSOC;								// 用于标定的全局变量：PackBSOC_1e5
    uint32_T	U32_gHisSumCycNum;						// 用于标定的全局变量：历史充放电循环次数
    uint32_T	U32_gPackHisChgCap;						// 用于标定的全局变量：历史充电总容�?
    uint32_T	U32_gPackHisDisChgCap;				// 用于标定的全局变量：历史放电总容�?
    uint16_T	U16_gSOH_FCC;									// 用于标定的全局变量：FCC对应的SOH
    uint8_T		U8_gSOH_FCC_Coefficient;				// 用于标定的全局变量：FCC对应的SOH所占的比例系数
    uint16_T	U16_gPackTSOCDisp;						// 用于标定的全局变量：PackTSOC_disp
} t_SocPackGlobalInfoTypeDef;

typedef struct
{
    uint8_T 	Vsx_rcvSCU_fail;//从控数据接收完成标志 0：正�?1：失�?
    uint16_T 	Vxx_cell_v_max;//单体电压最大�?
    uint16_T 	Vxx_cell_v_min;//单体电压最小�?
    int16_T 	Vxx_temp_min;//单体温度最小�?
    uint8_T		Vsx_NVMHisSumCapBusChk_fail;//NVM中历史充/放电总容量总线数据校验标志 0：正�?1：失�?

    uint32_T	Mxx_HisChgSumCap;//NVM中历史充电总容�?
    uint32_T	Mxx_HisDisChgSumCap;//NVM中历史放电总容�?

    uint8_T		Vsx_NVMCycNumBusChk_fail;//NVM中历史充/放电循环次数总线数据校验标志 0：正�?1：失�?
    uint32_T	Mxx_HisSumCycNum;//NVM中累计循环次�?

    /*--------------------分隔21byte-----------------------------------------*/

    uint16_T	Mxx_delta_tsoc_Cyc;//NVM中当次循环TSOC_disp变化�?
    uint8_T		Vsx_NVMSohBusChk_fail;//NVM中SOH相关总线数据校验标志 0：正�?1：失�?
    uint16_T	Mxx_soh_FCC;//NVM中通过满充容量计算的SOH

    uint8_T		Mxx_soh_FCC_Coefficient;//NVM中通过满充容量计算的SOH在PackSOH计算中的权重

    int32_T		Vxx_pack_current;//电池包电流，单位�?.1A  单位改为mA
    uint8_T		Vsx_FullChargeFlag;//电池包满充标志位 0：未满充 1：充�?
    uint32_T	Vxx_SmallCurrentRelaxTime;//电池包小电流静置时间 单位：min
    uint8_T		Vsx_FullDischargeFlag;//电池包满放标志位 0：未放空 1：放�?

    uint16_T	Vxx_BOL_soh_FCC;//BOL阶段Pack的相对于电芯总容量的SOH
    uint32_T	Mxx_CycNum_FCC;//NVM中上一次FCC更新时的循环次数
    /*--------------------剩余18byte-----------------------------------------*/

} t_SocPackInputInfoTypeDef;
#pragma pack(1)     //


typedef struct
{
    uint8_T		Vsx_gSOCInitCalcStartFlag;//SOC初始化任务开始运行标�?0：未运行 1：运�?
    int16_T		Vxx_pack_bsoc_wkup;//SOC初始化任务计算出来的Pack_bsoc
    uint16_T	Vxx_tsoc_disp_wkup;//SOC初始化任务计算出来的Pack_tsoc_disp
    uint8_T		Vsx_gBSOCIntgStartFlag;//安时积分任务开始运行标�?0：未运行 1：运�?
    int32_T		Vxx_cell_current;//单体电芯电流，单位Ma

    uint32_T	Vxx_PackChgIntgCap;//自每次BMS上电起Pack充电的总积分电�?
    uint32_T	Vxx_PackDisChgIntgCap;//自每次BMS上电起Pack放电的总积分电�?
    int32_T		Vxx_IntgBSOC;//自每次BMS上电起Pack积分的BSOC
    uint8_T		Vsx_gHisCapCalcStartFlag;//计算历史充放电总容量任务开始运行标�?0：未运行 1：运�?

    /*--------------------分隔21byte-----------------------------------------*/

    uint32_T	Sxx_HisChgSumCap;//历史充电总积分电�?

    uint32_T	Sxx_HisDisChgSumCap;//历史放电总积分电�?

    uint8_T		Vsx_gBSOCCalcStartFlag;//BSOC计算任务开始运行标�?0：未运行 1：运�?
    int16_T		Sxx_pack_bsoc;//packBSOC
    uint8_T		Vsx_BSOCCorrectionFlag;//BSOC修正标志 0：修�?1：未修正
    uint8_T		Vsx_gTSOCCalcStartFlag;//TSOC计算任务开始运行标�?0：未运行 1：运�?

    int16_T		Vxx_pack_tsoc;//packTSOC
    uint8_T		Vsx_gTSOCDispCalcStartFlag;//计算TSOC_disp任务开始运行标�?0：未运行 1：运�?
    uint16_T	Sxx_tsoc_disp;//输出显示的TSOC
    uint8_T		Vsx_gEDVCorrectionStartFlag;//EDV修正任务开始运行标�?0：未运行 1：运�?
    uint16_T	Vxx_CV_Est;//根据EDV修正估计的目标TSOC，未进入修正TSOC_Est == TSOC

    uint8_T		Vsx_gCycNumCalcStartFlag;//历史循环次数计算任务开始运行标�?0：未运行 1：运�?
    uint16_T	Sxx_delta_tsoc_Cyc;//TSOC_disp的变化量

    /*--------------------分隔24byte-----------------------------------------*/
    uint32_T	Sxx_HisSumCycNum;//历史循环次数
    uint8_T		Vsx_gFCCCalcStartFlag;//满充满放容量计算任务开始运行标�?0：未运行 1：运�?
    uint32_T	Vxx_Update_FCC;//满充满放更新的容量�?
    uint8_T		Vsx_gSOHCalcStartFlag;//SOH计算任务开始运行标�?0：未运行 1：运�?
    uint32_T	Vxx_FCC;//两种满充容量估算方法更新的满充容�?

    uint16_T	Vxx_pack_soh;//Pack SOH

    uint16_T	Vxx_pack_soh_disp;//Pack_SOH_disp
    uint16_T	Sxx_soh_FCC;//根据满充容量计算的SOH
    uint8_T		Sxx_soh_FCC_Coefficient;//满充容量计算的SOH所占权�?

    uint8_T		Vsx_gDataStoreTaskStartFlag;//数据存储任务开始运行标�?0：未运行 1：运�?

    uint8_T		Vsx_NVMStoreFlag;//数据存储NVM标志  0：不存储 1：存�?
    uint32_T	Sxx_CycNum_FCC;//上一次FCC更新时的循环次数
    /*--------------------剩余27byte-----------------------------------------*/

} t_SocPackOutPutInfoTypeDef;

#pragma pack(1)

extern t_SocPackGlobalInfoTypeDef tSocPackGlobalInfo;  //SOC包全局信息
extern t_SocPackInputInfoTypeDef tSocPackInputInfo;    //SOC包输入信�?
extern t_SocPackOutPutInfoTypeDef tSocPackOutputInfo;  //SOC包输出信�?

/*
* 模块参数宏定�?
*/

#define  DEF_S16_INVALIDVALUE					(int16_T)32766 		/* int16类型数据的无效�?*/
#define  DEF_U16_INVALIDVALUE					(uint16_T)65534		/* uint16类型数据的无效�?*/
#define  DEF_U16_DOD									(uint16_T)10000		/* 电池包最大允许放电深度（放电区间�?*/
#define  DEF_ACTIVE										(uint8_T)1			/* �?*/
#define  DEF_NO_ACTIVE								(uint8_T)0			/* �?*/
#define  DEF_AH_INTEGRATION_STEPTIME	(uint16_T)10		/* 安时积分模块的时间步�?*/
#define  DEF_CELL_NUM_PARALLEL				(uint8_T)4      /* 电芯并联数量 */
#define  DEF_U32_INVALIDVALUE					(4294967294u)/* uint32类型数据的无效�?*/
#define  DEF_WH_INTEGRATION_STEPTIME	(uint16_T)1000		/* 瓦时积分模块的时间步�?*/
#define  DEF_CELLSMALLCURRENT_LIMIT		(uint16_T)100		/* 小电流一级限�?单位：mA */
#define  DEF_CELLSMALLCURRENT_LV2_LIMIT	(uint16_T)200		/* 小电流二级限�?单位：mA */
#define  DEF_CAPEST_SWITCH						(uint8_T)0			/* 容量估算开�?0：关�?1：开�?*/
#define  DEF_CELL_VH_THR							(uint16_T)4200		// 
#define  DEF_CELL_VL_THR							(uint16_T)3200		// 
#define  DEF_PACK_CHGCAP_BOL					(uint32_T)10000

/*
* 全局信号（标定量）声�?
*/
extern int32_T Get_S32_gPackBSOC(void);
extern void Set_S32_gPackBSOC(int32_T);
extern uint32_T Get_U32_gHisSumCycNum(void);
extern void Set_U32_gHisSumCycNum(uint32_T);
extern uint32_T Get_U32_gPackHisChgCap(void);
extern void Set_U32_gPackHisChgCap(uint32_T);
extern uint32_T Get_U32_gPackHisDisChgCap(void);
extern void Set_U32_gPackHisDisChgCap(uint32_T);

extern uint16_T Get_U16_gSOH_FCC(void);
extern void Set_U16_gSOH_FCC(uint16_T);
extern uint8_T Get_U8_gSOH_FCC_Coefficient(void);
extern void Set_U8_gSOH_FCC_Coefficient(uint8_T);

extern uint16_T Get_U16_gPackTSOCDisp(void);
extern void Set_U16_gPackTSOCDisp(uint16_T);
extern uint32_T Get_U32_gPackHisChgEng(void);
extern void Set_U32_gPackHisChgEng(uint32_T);
extern uint32_T Get_U32_gPackHisDisChgEng(void);
extern void Set_U32_gPackHisDisChgEng(uint32_T);

/*
* 输入信号声明
*/
extern uint8_T Get_Vsx_rcvSCU_fail(void);
extern uint16_T Get_Vxx_cell_v_max(void);
extern uint16_T Get_Vxx_cell_v_min(void);
extern int16_T Get_Vxx_temp_min(void);
extern uint8_T Get_Vsx_NVMHisSumCapBusChk_fail(void);
extern uint32_T Get_Mxx_HisChgSumCap(void);
extern uint32_T Get_Mxx_HisDisChgSumCap(void);
//extern uint8_T Get_Vsx_NVMHisSumEngBusChk_fail(void);
extern uint32_T Get_Mxx_HisChgSumEng(void);
extern uint32_T Get_Mxx_HisDisChgSumEng(void);
extern uint8_T Get_Vsx_NVMCycNumBusChk_fail(void);
extern uint32_T Get_Mxx_HisSumCycNum(void);
extern uint16_T Get_Mxx_delta_tsoc_Cyc(void);
extern uint8_T Get_Vsx_NVMSohBusChk_fail(void);
extern uint16_T Get_Mxx_soh_FCC(void);
extern uint32_T Get_Mxx_CycNum_FCC(void);
extern uint8_T Get_Mxx_soh_FCC_Coefficient(void);
extern int32_T Get_Vxx_pack_current(void);
extern uint8_T Get_Vsx_FullChargeFlag(void);
extern uint32_T Get_Vxx_SmallCurrentRelaxTime(void);
extern uint8_T Get_Vsx_FullDischargeFlag(void);
extern uint16_T Get_Vxx_BOL_soh_FCC(void);
extern uint8_T Get_Vsx_UpCrct_ValidFlag(void);
extern int16_T Get_Vxx_UpCrct_PackBSOC(void);
extern uint32_T Get_Vxx_UpCrct_HisChgCap(void);
extern uint32_T Get_Vxx_UpCrct_HisDisChgCap(void);
extern uint32_T Get_Vxx_UpCrct_RTCAbsTime(void);
extern uint8_T Get_Vsx_LowCrct_ValidFlag(void);
extern int16_T Get_Vxx_LowCrct_PackBSOC(void);
extern uint32_T Get_Vxx_LowCrct_HisChgCap(void);
extern uint32_T Get_Vxx_LowCrct_HisDisChgCap(void);
extern uint32_T Get_Vxx_LowCrct_RTCAbsTime(void);
extern uint32_T Get_Vxx_SumVCell(void);
extern uint32_T Get_Vxx_ChgPower_Rated(void);
extern uint32_T Get_Vxx_DisChgPower_Rated(void);


/*
* 输出信号声明
*/
extern void Set_Vsx_gSOCInitCalcStartFlag(uint8_T);
extern uint8_T get_Vsx_gSOCInitCalcStartFlag(void);
extern void Set_Vxx_pack_bsoc_wkup(int16_T);
extern int16_T get_Vxx_pack_bsoc_wkup(void);
extern void Set_Vxx_tsoc_disp_wkup(uint16_T);
extern uint16_T get_Vxx_tsoc_disp_wkup(void);
extern void Set_Vsx_gBSOCIntgStartFlag(uint8_T);
extern uint8_T get_Vsx_gBSOCIntgStartFlag(void);
extern void Set_Vxx_cell_current(int32_T);
extern int32_T get_Vxx_cell_current(void);

extern void Set_Vxx_PackChgIntgCap(uint32_T);
extern uint32_T get_Vxx_PackChgIntgCap(void);
extern void Set_Vxx_PackDisChgIntgCap(uint32_T);
extern uint32_T get_Vxx_PackDisChgIntgCap(void);
extern void Set_Vxx_IntgBSOC(int32_T);
extern int32_T get_Vxx_IntgBSOC(void);
extern void Set_Vsx_gHisCapCalcStartFlag(uint8_T);
extern uint8_T get_Vsx_gHisCapCalcStartFlag(void);
extern void Set_Sxx_HisChgSumCap(uint32_T);
extern uint32_T get_Sxx_HisChgSumCap(void);

extern void Set_Sxx_HisDisChgSumCap(uint32_T);
extern uint32_T get_Sxx_HisDisChgSumCap(void);
extern void Set_Vsx_gBSOCCalcStartFlag(uint8_T);
extern uint8_T get_Vsx_gBSOCCalcStartFlag(void);
extern void Set_Sxx_pack_bsoc(int16_T);
extern int16_T get_Sxx_pack_bsoc(void);
extern void Set_Vsx_BSOCCorrectionFlag(uint8_T);
extern uint8_T get_Vsx_BSOCCorrectionFlag(void);
extern void Set_Vsx_gTSOCCalcStartFlag(uint8_T);
extern uint8_T get_Vsx_gTSOCCalcStartFlag(void);

extern void Set_Vxx_pack_tsoc(int16_T);
extern int16_T get_Vxx_pack_tsoc(void);
extern void Set_Vsx_gTSOCDispCalcStartFlag(uint8_T);
extern uint8_T get_Vsx_gTSOCDispCalcStartFlag(void);
extern void Set_Sxx_tsoc_disp(uint16_T);
extern uint16_T get_Sxx_tsoc_disp(void);
extern void Set_Vsx_gEDVCorrectionStartFlag(uint8_T);
extern uint8_T get_Vsx_gEDVCorrectionStartFlag(void);
extern void Set_Vxx_CV_Est(uint16_T);
extern uint16_T get_Vxx_CV_Est(void);

extern void Set_Vsx_gCycNumCalcStartFlag(uint8_T);
extern uint8_T get_Vsx_gCycNumCalcStartFlag(void);
extern void Set_Sxx_delta_ChgCap_Cyc(uint16_T);
extern uint16_T get_Sxx_delta_ChgCap_Cyc(void);
extern void Set_Sxx_delta_tsoc_disp(uint16_T);
extern uint16_T get_Sxx_delta_tsoc_disp(void);
extern void Set_Sxx_HisSumCycNum(uint32_T);
extern uint32_T get_Sxx_HisSumCycNum(void);
//extern void Set_Vsx_gAvgCurrentCalcStartFlag(uint8_T);
//extern uint8_T get_Vsx_gAvgCurrentCalcStartFlag(void);
extern void Set_Vsx_gCapacityEstStartFlag(uint8_T);
extern uint8_T get_Vsx_gCapacityEstStartFlag(void);

//extern void Set_Vsx_SetUpCrct_CMD(uint8_T);
//extern uint8_T get_Vsx_SetUpCrct_CMD(void);
//extern void Set_Vsx_ClearUpCrct_CMD(uint8_T);
//extern uint8_T get_Vsx_ClearUpCrct_CMD(void);
////extern void Set_Vsx_SetLowCrct_CMD(uint8_T);
//extern uint8_T get_Vsx_SetLowCrct_CMD(void);
//extern void Set_Vsx_ClearLowCrct_CMD(uint8_T);
//extern uint8_T get_Vsx_ClearLowCrct_CMD(void);
//extern void Set_Vxx_CapEst(uint32_T);
//extern uint32_T get_Vxx_CapEst(void);

//extern void Set_Vsx_gCapEstFilterStartFlag(uint8_T);
//extern uint8_T get_Vsx_gCapEstFilterStartFlag(void);
//extern void Set_Vsx_CapEstFilter_vld(uint8_T);
//extern uint8_T get_Vsx_CapEstFilter_vld(void);
//extern void Set_Vxx_CapEstFilter(uint32_T);
//extern uint32_T get_Vxx_CapEstFilter(void);
//extern void Set_Vxx_CapEstNum(uint8_T);
//extern uint8_T get_Vxx_CapEstNum(void);
//extern void Set_Vtx_CapEstArray(uint8_T, uint32_T);
//extern uint32_T get_Vtx_CapEstArray(uint8_T index);

extern void Set_Vsx_gFCCCalcStartFlag(uint8_T);
//extern uint8_T get_Vsx_gFCCCalcStartFlag(void);
extern void Set_Vsx_Fcc_update_flag(uint32_T);
extern uint32_T get_Vsx_Fcc_update_flag(void);
extern void Set_Vsx_gSOHCalcStartFlag(uint8_T);
extern uint8_T get_Vsx_gSOHCalcStartFlag(void);
extern void Set_Vxx_FCC(uint32_T);
extern uint32_T get_Vxx_FCC(void);
extern void Set_Vxx_pack_soh(uint16_T);
extern uint16_T get_Vxx_pack_soh(void);

extern void Set_Vxx_pack_soh_disp(uint16_T);
extern uint16_T get_Vxx_pack_soh_disp(void);
extern void Set_Sxx_soh_FCC(uint16_T);
extern uint16_T get_Sxx_soh_FCC(void);
extern void Set_Sxx_soh_FCC_Coefficient(uint8_T);
extern uint8_T get_Sxx_soh_FCC_Coefficient(void);
//extern void Set_Vsx_gHisEnergyCalcStartFlag(uint8_T);
//extern uint8_T get_Vsx_gHisEnergyCalcStartFlag(void);
//extern void Set_Sxx_HisChgSumEng(uint32_T);
//extern uint32_T get_Sxx_HisChgSumEng(void);

//extern void Set_Sxx_HisDisChgSumEng(uint32_T);
//extern uint32_T get_Sxx_HisDisChgSumEng(void);
//extern void Set_Vsx_gResTimeCalcStartFlag(uint8_T);
//extern uint8_T get_Vsx_gResTimeCalcStartFlag(void);
//extern void Set_Vxx_ResChgTime(uint32_T);
//extern uint32_T get_Vxx_ResChgTime(void);
//extern void Set_Vxx_ResDisChgTime(uint32_T);
//extern uint32_T get_Vxx_ResDisChgTime(void);
extern void Set_Vsx_gDataStoreTaskStartFlag(uint8_T);
extern uint8_T get_Vsx_gDataStoreTaskStartFlag(void);

extern void Set_Vsx_NVMStoreFlag(uint8_T);
extern uint8_T get_Vsx_NVMStoreFlag(void);
extern void Set_Sxx_CycNum_FCC(uint32_T arg);
extern uint32_T get_Sxx_CycNum_FCC(void);

#endif
