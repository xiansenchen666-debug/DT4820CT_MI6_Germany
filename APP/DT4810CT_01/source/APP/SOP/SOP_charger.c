/*
 * File: SOP_charger.c
 *
 * Code generated for Simulink model 'SOP_charger'.
 *
 * Model version                  : 10.18
 * Simulink Coder version         : 23.2 (R2023b) 01-Aug-2023
 * C/C++ source code generated on : Wed Aug 21 13:16:15 2024
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "SOP_charger.h"
#include "rtwtypes.h"
#include "SOPInterface.h"
#include "SOC_Interface.h"

/*
 * Check that imported macros with storage class "ImportedDefine" are defined
 */
#ifndef DEF_CELL_VH_THR
#error The value of parameter "DEF_CELL_VH_THR" is not defined
#endif

#ifndef DEF_CELL_VL_THR
#error The value of parameter "DEF_CELL_VL_THR" is not defined
#endif

/* Named constants for Chart: '<S5>/Chart' */
#define SOP_charger_IN_CC              ((uint8_T)1U)
#define SOP_charger_IN_CV              ((uint8_T)2U)
#define SOP_charger_IN_NO_ACTIVE_CHILD ((uint8_T)0U)
#define SOP_charger_IN_check           ((uint8_T)3U)
#define SOP_charger_IN_init            ((uint8_T)4U)

/* Constant parameters (default storage) */
const ConstP_SOP_charger_T SOP_charger_ConstP = {
  /* Pooled Parameter (Expression: )
   * Referenced by:
   *   '<S7>/2-D Lookup Table4'
   *   '<S7>/2-D Lookup Table5'
   */
  { 10U, 7U },

  /* Pooled Parameter (Expression: tab_CHARGER.Table)
   * Referenced by:
   *   '<S7>/2-D Lookup Table4'
   *   '<S7>/2-D Lookup Table5'
   */
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 10, 15, 38, 30, 15, 15, 15, 8, 8, 0, 0,
    10, 15, 38, 30, 23, 23, 15, 8, 8, 0, 0, 10, 15, 38, 30, 23, 23, 23, 15, 8, 0,
    0, 10, 15, 38, 38, 38, 38, 38, 38, 38, 0, 0, 10, 15, 20, 20, 20, 20, 20, 20,
    20, 0, 0, 10, 10, 10, 10, 10, 10, 10, 10, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0 },

  /* Pooled Parameter (Expression: tab_CHARGER.Breakpoints(1))
   * Referenced by:
   *   '<S7>/2-D Lookup Table4'
   *   '<S7>/2-D Lookup Table5'
   */
  { 20, 21, 100, 150, 200, 410, 440, 450 },

  /* Pooled Parameter (Expression: tab_CHARGER.Breakpoints(0))
   * Referenced by:
   *   '<S7>/2-D Lookup Table4'
   *   '<S7>/2-D Lookup Table5'
   */
  { 1500U, 1501U, 2500U, 3300U, 3674U, 3705U, 3925U, 3973U, 4021U, 4072U, 4210U
  }
};

/* Block signals (default storage) */
B_SOP_charger_T SOP_charger_B;

/* Block states (default storage) */
DW_SOP_charger_T SOP_charger_DW;

/* Real-time model */
static RT_MODEL_SOP_charger_T SOP_charger_M_;
RT_MODEL_SOP_charger_T *const SOP_charger_M = &SOP_charger_M_;
static int16_T look2_iu16s16lu32ts16_binfcae(uint16_T u0, int16_T u1, const
  uint16_T bp0[], const int16_T bp1[], const int16_T table[], const uint32_T
  maxIndex[], uint32_T stride);
static void mul_wide_s32(int32_T in0, int32_T in1, uint32_T *ptrOutBitsHi,
  uint32_T *ptrOutBitsLo);
static int32_T mul_s32_sat(int32_T a, int32_T b);
static void SOP_charger_u(int16_T rtu_tem, int16_T rtu_A, int16_T *rty_temFilter);
static void SOP_charger_u_m(int16_T rtu_tem, int16_T rtu_A, int16_T
  *rty_temFilter);

/* Forward declaration for local functions */
static void SOP_charger_enter_internal_CV(const uint16_T *Saturation2, const
  uint16_T *DataTypeConversion3, int32_T *Vxx_Limt_I_chger);
static int16_T look2_iu16s16lu32ts16_binfcae(uint16_T u0, int16_T u1, const
  uint16_T bp0[], const int16_T bp1[], const int16_T table[], const uint32_T
  maxIndex[], uint32_T stride)
{
  uint32_T bpIndices[2];
  uint32_T bpIdx;
  uint32_T iLeft;
  uint32_T iRght;

  /* Column-major Lookup 2-D
     Search method: 'binary'
     Use previous index: 'off'
     Interpolation method: 'Flat'
     Extrapolation method: 'Clip'
     Use last breakpoint for index at or above upper limit: 'on'
     Remove protection against out-of-range input in generated code: 'off'
   */
  /* Prelookup - Index only
     Index Search method: 'binary'
     Extrapolation method: 'Clip'
     Use previous index: 'off'
     Use last breakpoint for index at or above upper limit: 'on'
     Remove protection against out-of-range input in generated code: 'off'
   */
  if (u0 <= bp0[0U]) {
    iLeft = 0U;
  } else if (u0 < bp0[maxIndex[0U]]) {
    /* Binary Search */
    bpIdx = maxIndex[0U] >> 1U;
    iLeft = 0U;
    iRght = maxIndex[0U];
    while (iRght - iLeft > 1U) {
      if (u0 < bp0[bpIdx]) {
        iRght = bpIdx;
      } else {
        iLeft = bpIdx;
      }

      bpIdx = (iRght + iLeft) >> 1U;
    }
  } else {
    iLeft = maxIndex[0U];
  }

  bpIndices[0U] = iLeft;

  /* Prelookup - Index only
     Index Search method: 'binary'
     Extrapolation method: 'Clip'
     Use previous index: 'off'
     Use last breakpoint for index at or above upper limit: 'on'
     Remove protection against out-of-range input in generated code: 'off'
   */
  if (u1 <= bp1[0U]) {
    iLeft = 0U;
  } else if (u1 < bp1[maxIndex[1U]]) {
    /* Binary Search */
    bpIdx = maxIndex[1U] >> 1U;
    iLeft = 0U;
    iRght = maxIndex[1U];
    while (iRght - iLeft > 1U) {
      if (u1 < bp1[bpIdx]) {
        iRght = bpIdx;
      } else {
        iLeft = bpIdx;
      }

      bpIdx = (iRght + iLeft) >> 1U;
    }
  } else {
    iLeft = maxIndex[1U];
  }

  return table[iLeft * stride + bpIndices[0]];
}

static void mul_wide_s32(int32_T in0, int32_T in1, uint32_T *ptrOutBitsHi,
  uint32_T *ptrOutBitsLo)
{
  uint32_T absIn0;
  uint32_T absIn1;
  uint32_T in0Hi;
  uint32_T in0Lo;
  uint32_T in1Hi;
  uint32_T productHiLo;
  uint32_T productLoHi;
  absIn0 = in0 < 0 ? ~(uint32_T)in0 + 1U : (uint32_T)in0;
  absIn1 = in1 < 0 ? ~(uint32_T)in1 + 1U : (uint32_T)in1;
  in0Hi = absIn0 >> 16U;
  in0Lo = absIn0 & 65535U;
  in1Hi = absIn1 >> 16U;
  absIn0 = absIn1 & 65535U;
  productHiLo = in0Hi * absIn0;
  productLoHi = in0Lo * in1Hi;
  absIn0 *= in0Lo;
  absIn1 = 0U;
  in0Lo = (productLoHi << /*MW:OvBitwiseOk*/ 16U) + /*MW:OvCarryOk*/ absIn0;
  if (in0Lo < absIn0) {
    absIn1 = 1U;
  }

  absIn0 = in0Lo;
  in0Lo += /*MW:OvCarryOk*/ productHiLo << /*MW:OvBitwiseOk*/ 16U;
  if (in0Lo < absIn0) {
    absIn1++;
  }

  absIn0 = (((productLoHi >> 16U) + (productHiLo >> 16U)) + in0Hi * in1Hi) +
    absIn1;
  if ((in0 != 0) && ((in1 != 0) && ((in0 > 0) != (in1 > 0)))) {
    absIn0 = ~absIn0;
    in0Lo = ~in0Lo;
    in0Lo++;
    if (in0Lo == 0U) {
      absIn0++;
    }
  }

  *ptrOutBitsHi = absIn0;
  *ptrOutBitsLo = in0Lo;
}

static int32_T mul_s32_sat(int32_T a, int32_T b)
{
  int32_T result;
  uint32_T u32_chi;
  uint32_T u32_clo;
  mul_wide_s32(a, b, &u32_chi, &u32_clo);
  if (((int32_T)u32_chi > 0) || ((u32_chi == 0U) && (u32_clo >= 2147483648U))) {
    result = MAX_int32_T;
  } else if (((int32_T)u32_chi < -1) || (((int32_T)u32_chi == -1) && (u32_clo <
               2147483648U))) {
    result = MIN_int32_T;
  } else {
    result = (int32_T)u32_clo;
  }

  return result;
}

/*
 * Output and update for action system:
 *    '<S9>/温度呈上升趋势'
 *    '<S10>/温度呈上升趋势'
 */
static void SOP_charger_u(int16_T rtu_tem, int16_T rtu_A, int16_T *rty_temFilter)
{
  /* Switch: '<S11>/Switch' incorporates:
   *  Constant: '<S11>/Constant'
   *  Logic: '<S11>/OR'
   *  RelationalOperator: '<S11>/Relational Operator'
   *  RelationalOperator: '<S11>/Relational Operator1'
   *  Sum: '<S11>/Add'
   */
  if ((rtu_tem >= rtu_A) || (rtu_A >= rtu_tem + 8)) {
    *rty_temFilter = rtu_tem;
  } else {
    *rty_temFilter = rtu_A;
  }

  /* End of Switch: '<S11>/Switch' */
}

/*
 * Output and update for action system:
 *    '<S9>/温度呈下降趋势'
 *    '<S10>/温度呈下降趋势'
 */
static void SOP_charger_u_m(int16_T rtu_tem, int16_T rtu_A, int16_T
  *rty_temFilter)
{
  /* Switch: '<S12>/Switch' incorporates:
   *  Constant: '<S12>/Constant'
   *  Logic: '<S12>/OR'
   *  RelationalOperator: '<S12>/Relational Operator'
   *  RelationalOperator: '<S12>/Relational Operator1'
   *  Sum: '<S12>/Add'
   */
  if ((rtu_tem <= rtu_A) || (rtu_tem >= rtu_A + 8)) {
    *rty_temFilter = rtu_tem;
  } else {
    *rty_temFilter = rtu_A;
  }

  /* End of Switch: '<S12>/Switch' */
}

/* Function for Chart: '<S5>/Chart' */
static void SOP_charger_enter_internal_CV(const uint16_T *Saturation2, const
  uint16_T *DataTypeConversion3, int32_T *Vxx_Limt_I_chger)
{
  int32_T S32_dSop;
  uint32_T qY;
  qY = *Saturation2 - 15U;
  if (*Saturation2 - 15U > *Saturation2) {
    qY = 0U;
  }

  if (*DataTypeConversion3 < (int32_T)qY) {
    S32_dSop = SOP_charger_DW.cnt + 1;
    if (SOP_charger_DW.cnt + 1 > 127) {
      S32_dSop = 127;
    }

    SOP_charger_DW.cnt = (int8_T)S32_dSop;
  } else {
    SOP_charger_DW.cnt = 0;
  }

  qY = *Saturation2 + 1U;
  if (*Saturation2 + 1U > 65535U) {
    qY = 65535U;
  }

  if (*DataTypeConversion3 >= (int32_T)qY) {
    uint32_T q;

    /* Delay: '<S5>/Delay' */
    if (SOP_charger_DW.Delay_DSTATE >= 0) {
      qY = (uint32_T)SOP_charger_DW.Delay_DSTATE;
    } else if (SOP_charger_DW.Delay_DSTATE == MIN_int32_T) {
      qY = 2147483648U;
    } else {
      qY = (uint32_T)-SOP_charger_DW.Delay_DSTATE;
    }

    q = qY / 1000U;
    qY -= q * 1000U;
    if (qY >= 500U) {
      q++;
    }

    S32_dSop = (int32_T)q;

    /* Delay: '<S5>/Delay' */
    if (SOP_charger_DW.Delay_DSTATE < 0) {
      S32_dSop = -(int32_T)q;
    }

    qY = (uint32_T)*DataTypeConversion3 - /*MW:OvSatOk*/ *Saturation2;
    if (qY > *DataTypeConversion3) {
      qY = 0U;
    }

    if (S32_dSop < 8) {
      S32_dSop = 8;
    }

    S32_dSop = mul_s32_sat(S32_dSop, (int32_T)qY);
  } else {
    S32_dSop = 0;
  }

  /* Delay: '<S5>/Delay' */
  if (SOP_charger_DW.Delay_DSTATE > S32_dSop) {
    if ((SOP_charger_DW.Delay_DSTATE >= 0) && (S32_dSop <
         SOP_charger_DW.Delay_DSTATE - MAX_int32_T)) {
      *Vxx_Limt_I_chger = MAX_int32_T;
    } else if ((SOP_charger_DW.Delay_DSTATE < 0) && (S32_dSop >
                SOP_charger_DW.Delay_DSTATE - MIN_int32_T)) {
      *Vxx_Limt_I_chger = MIN_int32_T;
    } else {
      *Vxx_Limt_I_chger = SOP_charger_DW.Delay_DSTATE - S32_dSop;
    }
  } else {
    *Vxx_Limt_I_chger = 0;
  }
}

/* Model step function */
void Fcn_SOPcurrentLimit_100ms(void)
{
  int32_T Divide_e;
  int32_T u0_0;
  int16_T rtb_A;
  int16_T rtb_A_p;
  int16_T rtb_uDLookupTable4;
  int16_T u0;
  uint16_T Saturation2;
  uint16_T y;
  uint16_T y_0;

  /* RootInportFunctionCallGenerator generated from: '<Root>/Fcn_SOPcurrentLimit_100ms' incorporates:
   *  SubSystem: '<Root>/SOPcurrentLimit_100ms'
   */
  /* Saturate: '<S2>/Saturation2' incorporates:
   *  Inport: '<Root>/Vxx_chgCV'
   */
  if (Get_Vxx_chgCV() > 5000) {
    /* Saturate: '<S2>/Saturation2' */
    Saturation2 = 5000U;
  } else if (Get_Vxx_chgCV() < 1000) {
    /* Saturate: '<S2>/Saturation2' */
    Saturation2 = 1000U;
  } else {
    /* Saturate: '<S2>/Saturation2' */
    Saturation2 = Get_Vxx_chgCV();
  }

  /* End of Saturate: '<S2>/Saturation2' */

  /* Saturate: '<S2>/Saturation' incorporates:
   *  Inport: '<Root>/Vxx_cell_v_max'
   */
  if (Get_Vxx_cell_v_max() > 5000) {
    y = 5000U;
  } else if (Get_Vxx_cell_v_max() < 1000) {
    y = 1000U;
  } else {
    y = Get_Vxx_cell_v_max();
  }

  /* End of Saturate: '<S2>/Saturation' */

  /* Saturate: '<S2>/Saturation1' incorporates:
   *  Inport: '<Root>/Vxx_cell_v_min'
   */
  if (Get_Vxx_cell_v_min() > 5000) {
    y_0 = 5000U;
  } else if (Get_Vxx_cell_v_min() < 1000) {
    y_0 = 1000U;
  } else {
    y_0 = Get_Vxx_cell_v_min();
  }

  /* End of Saturate: '<S2>/Saturation1' */

  /* MinMax: '<S6>/Min' incorporates:
   *  DataTypeConversion: '<S6>/Data Type Conversion1'
   *  DataTypeConversion: '<S6>/Data Type Conversion2'
   */
  if ((int16_T)y <= (int16_T)y_0) {
    rtb_uDLookupTable4 = (int16_T)y;
  } else {
    rtb_uDLookupTable4 = (int16_T)y_0;
  }

  /* End of MinMax: '<S6>/Min' */

  /* MinMax: '<S6>/Min1' incorporates:
   *  DataTypeConversion: '<S6>/Data Type Conversion1'
   *  DataTypeConversion: '<S6>/Data Type Conversion2'
   */
  if ((int16_T)y >= (int16_T)y_0) {
    rtb_A = (int16_T)y;
  } else {
    rtb_A = (int16_T)y_0;
  }

  /* End of MinMax: '<S6>/Min1' */

  /* Sum: '<S6>/Sum' */
  SOP_charger_B.AB = (int16_T)(rtb_A - rtb_uDLookupTable4);

  /* Sum: '<S6>/Sum4' incorporates:
   *  Constant: '<S6>/Constant'
   *  Constant: '<S6>/Constant1'
   *  Sum: '<S6>/Sum2'
   */
  SOP_charger_B.Sum4 = (uint16_T)((uint16_T)(((uint16_T)DEF_CELL_VH_THR) -
    ((uint16_T)DEF_CELL_VL_THR)) - SOP_charger_B.AB);

  /* Sum: '<S6>/Sum1' incorporates:
   *  Constant: '<S6>/Constant1'
   */
  SOP_charger_B.BF = (int16_T)(rtb_uDLookupTable4 - (int16_T)((uint16_T)
    DEF_CELL_VL_THR));

  /* Product: '<S6>/Divide' incorporates:
   *  Product: '<S6>/Product'
   */
  if (SOP_charger_B.Sum4 == 0) {
    if (SOP_charger_B.AB * SOP_charger_B.BF >= 0) {
      /* Product: '<S6>/Divide' */
      SOP_charger_B.Divide = MAX_int32_T;

      /* Divide by zero handler */
    } else {
      /* Product: '<S6>/Divide' */
      SOP_charger_B.Divide = MIN_int32_T;

      /* Divide by zero handler */
    }
  } else {
    /* Product: '<S6>/Divide' incorporates:
     *  Product: '<S6>/Product'
     */
    SOP_charger_B.Divide = SOP_charger_B.AB * SOP_charger_B.BF /
      SOP_charger_B.Sum4;
  }

  /* End of Product: '<S6>/Divide' */

  /* Saturate: '<S6>/Saturation3' */
  if (SOP_charger_B.Divide > 32767) {
    u0_0 = 32767;
  } else if (SOP_charger_B.Divide < -32768) {
    u0_0 = -32768;
  } else {
    u0_0 = SOP_charger_B.Divide;
  }

  /* Sum: '<S6>/Sum3' incorporates:
   *  Saturate: '<S6>/Saturation3'
   */
  SOP_charger_B.Sum3 = (int16_T)(u0_0 + rtb_uDLookupTable4);

  /* Switch: '<S6>/Switch1' incorporates:
   *  Constant: '<S6>/Constant1'
   *  RelationalOperator: '<S6>/Relational Operator1'
   */
  if (rtb_uDLookupTable4 > ((uint16_T)DEF_CELL_VL_THR)) {
    /* Switch: '<S6>/Switch' incorporates:
     *  Constant: '<S6>/Constant'
     *  RelationalOperator: '<S6>/Relational Operator'
     */
    if (rtb_A >= ((uint16_T)DEF_CELL_VH_THR)) {
      rtb_uDLookupTable4 = rtb_A;
    } else {
      rtb_uDLookupTable4 = SOP_charger_B.Sum3;
    }

    /* End of Switch: '<S6>/Switch' */
  }

  /* End of Switch: '<S6>/Switch1' */

  /* DataTypeConversion: '<S6>/Data Type Conversion3' */
  y = (uint16_T)rtb_uDLookupTable4;

  /* Delay: '<S8>/Delay' */
  if (SOP_charger_DW.bitsForTID1.icLoad) {
    /* Switch: '<S8>/Switch' incorporates:
     *  DataTypeConversion: '<S6>/Data Type Conversion3'
     */
    SOP_charger_DW.Delay_DSTATE_k = (uint16_T)rtb_uDLookupTable4;
  }

  /* Switch: '<S8>/Switch' incorporates:
   *  Inport: '<Root>/Vxx_pack_current'
   *  RelationalOperator: '<S8>/Relational Operator'
   */
  if (Get_Vxx_pack_current() >= 500) {
    /* MinMax: '<S8>/Max' incorporates:
     *  DataTypeConversion: '<S6>/Data Type Conversion3'
     *  Delay: '<S8>/Delay'
     */
    if (SOP_charger_DW.Delay_DSTATE_k < (uint16_T)rtb_uDLookupTable4) {
      /* Switch: '<S8>/Switch' */
      SOP_charger_DW.Delay_DSTATE_k = (uint16_T)rtb_uDLookupTable4;
    }

    /* End of MinMax: '<S8>/Max' */
  } else {
    /* Switch: '<S8>/Switch' incorporates:
     *  DataTypeConversion: '<S6>/Data Type Conversion3'
     */
    SOP_charger_DW.Delay_DSTATE_k = (uint16_T)rtb_uDLookupTable4;
  }

  /* End of Switch: '<S8>/Switch' */

  /* Delay: '<S9>/Delay' */
  if (SOP_charger_DW.bitsForTID1.icLoad_e) {
    /* Merge: '<S9>/Merge' incorporates:
     *  Inport: '<Root>/Vsx_Tmax'
     */
    SOP_charger_DW.Delay_DSTATE_a = Get_Vsx_Tmax();
  }

  /* Delay: '<S9>/Delay1' incorporates:
   *  Inport: '<Root>/Vsx_Tmax'
   */
  if (SOP_charger_DW.bitsForTID1.icLoad_em) {
    SOP_charger_DW.Delay1_DSTATE = Get_Vsx_Tmax();
  }

  /* Delay: '<S9>/Delay2' */
  if (SOP_charger_DW.bitsForTID1.icLoad_o) {
    /* Switch: '<S9>/Switch1' incorporates:
     *  Inport: '<Root>/Vsx_Tmax'
     */
    SOP_charger_DW.Delay2_DSTATE = Get_Vsx_Tmax();
  }

  /* End of Delay: '<S9>/Delay2' */

  /* Switch: '<S9>/Switch' incorporates:
   *  Delay: '<S9>/Delay'
   *  Delay: '<S9>/Delay1'
   *  RelationalOperator: '<S9>/Relational Operator'
   *  Switch: '<S9>/Switch1'
   */
  if (SOP_charger_DW.Delay_DSTATE_a != SOP_charger_DW.Delay1_DSTATE) {
    rtb_A = SOP_charger_DW.Delay_DSTATE_a;

    /* Switch: '<S9>/Switch1' */
    SOP_charger_DW.Delay2_DSTATE = SOP_charger_DW.Delay1_DSTATE;
  } else {
    rtb_A = SOP_charger_DW.Delay1_DSTATE;
  }

  /* End of Switch: '<S9>/Switch' */

  /* If: '<S9>/If' incorporates:
   *  Inport: '<Root>/Vsx_Tmax'
   *  Sum: '<S9>/Sum2'
   */
  if ((int16_T)(rtb_A - SOP_charger_DW.Delay2_DSTATE) >= 0) {
    /* Outputs for IfAction SubSystem: '<S9>/温度呈上升趋势' incorporates:
     *  ActionPort: '<S11>/Action Port'
     */
    SOP_charger_u(Get_Vsx_Tmax(), rtb_A, &SOP_charger_DW.Delay_DSTATE_a);

    /* End of Outputs for SubSystem: '<S9>/温度呈上升趋势' */
  } else {
    /* Outputs for IfAction SubSystem: '<S9>/温度呈下降趋势' incorporates:
     *  ActionPort: '<S12>/Action Port'
     */
    SOP_charger_u_m(Get_Vsx_Tmax(), rtb_A, &SOP_charger_DW.Delay_DSTATE_a);

    /* End of Outputs for SubSystem: '<S9>/温度呈下降趋势' */
  }

  /* End of If: '<S9>/If' */

  /* Delay: '<S10>/Delay' */
  if (SOP_charger_DW.bitsForTID1.icLoad_p) {
    /* Merge: '<S10>/Merge' incorporates:
     *  Inport: '<Root>/Vsx_Tmin'
     */
    SOP_charger_DW.Delay_DSTATE_b = Get_Vsx_Tmin();
  }

  /* Delay: '<S10>/Delay1' incorporates:
   *  Inport: '<Root>/Vsx_Tmin'
   */
  if (SOP_charger_DW.bitsForTID1.icLoad_g) {
    SOP_charger_DW.Delay1_DSTATE_o = Get_Vsx_Tmin();
  }

  /* Delay: '<S10>/Delay2' */
  if (SOP_charger_DW.bitsForTID1.icLoad_f) {
    /* Switch: '<S10>/Switch1' incorporates:
     *  Inport: '<Root>/Vsx_Tmin'
     */
    SOP_charger_DW.Delay2_DSTATE_f = Get_Vsx_Tmin();
  }

  /* End of Delay: '<S10>/Delay2' */

  /* Switch: '<S10>/Switch' incorporates:
   *  Delay: '<S10>/Delay'
   *  Delay: '<S10>/Delay1'
   *  RelationalOperator: '<S10>/Relational Operator'
   *  Switch: '<S10>/Switch1'
   */
  if (SOP_charger_DW.Delay_DSTATE_b != SOP_charger_DW.Delay1_DSTATE_o) {
    rtb_A_p = SOP_charger_DW.Delay_DSTATE_b;

    /* Switch: '<S10>/Switch1' */
    SOP_charger_DW.Delay2_DSTATE_f = SOP_charger_DW.Delay1_DSTATE_o;
  } else {
    rtb_A_p = SOP_charger_DW.Delay1_DSTATE_o;
  }

  /* End of Switch: '<S10>/Switch' */

  /* If: '<S10>/If' incorporates:
   *  Inport: '<Root>/Vsx_Tmin'
   *  Sum: '<S10>/Sum2'
   */
  if ((int16_T)(rtb_A_p - SOP_charger_DW.Delay2_DSTATE_f) >= 0) {
    /* Outputs for IfAction SubSystem: '<S10>/温度呈上升趋势' incorporates:
     *  ActionPort: '<S13>/Action Port'
     */
    SOP_charger_u(Get_Vsx_Tmin(), rtb_A_p, &SOP_charger_DW.Delay_DSTATE_b);

    /* End of Outputs for SubSystem: '<S10>/温度呈上升趋势' */
  } else {
    /* Outputs for IfAction SubSystem: '<S10>/温度呈下降趋势' incorporates:
     *  ActionPort: '<S14>/Action Port'
     */
    SOP_charger_u_m(Get_Vsx_Tmin(), rtb_A_p, &SOP_charger_DW.Delay_DSTATE_b);

    /* End of Outputs for SubSystem: '<S10>/温度呈下降趋势' */
  }

  /* End of If: '<S10>/If' */

  /* Lookup_n-D: '<S7>/2-D Lookup Table4' incorporates:
   *  Merge: '<S9>/Merge'
   *  Switch: '<S8>/Switch'
   */
  u0 = look2_iu16s16lu32ts16_binfcae(SOP_charger_DW.Delay_DSTATE_k,
    SOP_charger_DW.Delay_DSTATE_a, SOP_charger_ConstP.pooled9,
    SOP_charger_ConstP.pooled5, SOP_charger_ConstP.pooled4,
    SOP_charger_ConstP.pooled3, 11U);

  /* Lookup_n-D: '<S7>/2-D Lookup Table5' incorporates:
   *  Merge: '<S10>/Merge'
   *  Switch: '<S8>/Switch'
   */
  Set_Vxx_chgerMap(look2_iu16s16lu32ts16_binfcae(SOP_charger_DW.Delay_DSTATE_k,
    SOP_charger_DW.Delay_DSTATE_b, SOP_charger_ConstP.pooled9,
    SOP_charger_ConstP.pooled5, SOP_charger_ConstP.pooled4,
    SOP_charger_ConstP.pooled3, 11U));

  /* MinMax: '<S7>/MinMax2' */
  if (u0 <= Get_Vxx_chgerMap()) {
    /* MinMax: '<S7>/MinMax2' */
    Set_Vxx_chgerMap(u0);
  }

  /* End of MinMax: '<S7>/MinMax2' */

  /* Saturate: '<S5>/Saturation1' incorporates:
   *  Inport: '<Root>/Vxx_pack_soh_disp'
   */
  if (Get_Vxx_pack_soh_disp() > 10000) {
    y_0 = 10000U;
  } else if (Get_Vxx_pack_soh_disp() < 5000) {
    y_0 = 5000U;
  } else {
    y_0 = Get_Vxx_pack_soh_disp();
  }

  /* Product: '<S5>/Divide' incorporates:
   *  Constant: '<S5>/Constant1'
   *  Product: '<S5>/Product'
   *  Saturate: '<S5>/Saturation1'
   */
  Divide_e = Get_Vxx_chgerMap() * y_0 / 100;

  /* Chart: '<S5>/Chart' incorporates:
   *  DataTypeConversion: '<S6>/Data Type Conversion3'
   *  Inport: '<Root>/Vxx_pack_current'
   */
  if (SOP_charger_DW.bitsForTID1.is_active_c1_SOP_charger == 0U) {
    SOP_charger_DW.bitsForTID1.is_active_c1_SOP_charger = 1U;
    SOP_charger_DW.bitsForTID1.is_c1_SOP_charger = SOP_charger_IN_init;
    SOP_charger_DW.cnt = 0;
  } else {
    switch (SOP_charger_DW.bitsForTID1.is_c1_SOP_charger) {
     case SOP_charger_IN_CC:
      if (SOP_charger_DW.cnt >= 10) {
        SOP_charger_DW.cnt = 0;
        SOP_charger_DW.bitsForTID1.is_c1_SOP_charger = SOP_charger_IN_check;
        Divide_e = Get_Vxx_pack_current();
      } else if ((uint16_T)rtb_uDLookupTable4 >= Saturation2) {
        SOP_charger_DW.cnt++;
      } else {
        SOP_charger_DW.cnt = 0;
      }
      break;

     case SOP_charger_IN_CV:
      if (SOP_charger_DW.cnt >= 10) {
        SOP_charger_DW.cnt = 0;
        SOP_charger_DW.bitsForTID1.is_c1_SOP_charger = SOP_charger_IN_CC;
        if ((uint16_T)rtb_uDLookupTable4 >= Saturation2) {
          SOP_charger_DW.cnt = 1;
        }
      } else {
        SOP_charger_enter_internal_CV(&Saturation2, &y, &Divide_e);
      }
      break;

     case SOP_charger_IN_check:
      SOP_charger_DW.bitsForTID1.is_c1_SOP_charger = SOP_charger_IN_CV;
      SOP_charger_enter_internal_CV(&Saturation2, &y, &Divide_e);
      break;

     default:
      /* case IN_init: */
      SOP_charger_DW.bitsForTID1.is_c1_SOP_charger = SOP_charger_IN_CC;
      if ((uint16_T)rtb_uDLookupTable4 >= Saturation2) {
        u0_0 = SOP_charger_DW.cnt + 1;
        if (SOP_charger_DW.cnt + 1 > 127) {
          u0_0 = 127;
        }

        SOP_charger_DW.cnt = (int8_T)u0_0;
      } else {
        SOP_charger_DW.cnt = 0;
      }
      break;
    }
  }

  /* End of Chart: '<S5>/Chart' */

  /* Product: '<S5>/Divide1' incorporates:
   *  Constant: '<S5>/Constant2'
   */
  u0_0 = Divide_e / 100;

  /* Saturate: '<S5>/Saturation' */
  if (u0_0 > 10000) {
    /* DataTypeConversion: '<S5>/Data Type Conversion' */
    SOP_charger_B.DataTypeConversion = 10000U;
  } else if (u0_0 < 0) {
    /* DataTypeConversion: '<S5>/Data Type Conversion' */
    SOP_charger_B.DataTypeConversion = 0U;
  } else {
    /* DataTypeConversion: '<S5>/Data Type Conversion' */
    SOP_charger_B.DataTypeConversion = (uint16_T)u0_0;
  }

  /* End of Saturate: '<S5>/Saturation' */

  /* Switch: '<S2>/Switch' incorporates:
   *  Inport: '<Root>/Vbx_regenLimit0_req'
   *  Logic: '<S2>/Logical Operator'
   */
  if (!Get_Vbx_regenLimit0_req()) {
    /* Switch: '<S2>/Switch' */
    Set_Vxx_regenLimt_I(SOP_charger_B.DataTypeConversion);
  } else {
    /* Switch: '<S2>/Switch' incorporates:
     *  Constant: '<S2>/Constant'
     */
    Set_Vxx_regenLimt_I(0U);
  }

  /* End of Switch: '<S2>/Switch' */

  /* Update for Delay: '<S8>/Delay' */
  SOP_charger_DW.bitsForTID1.icLoad = false;

  /* Update for Delay: '<S9>/Delay' */
  SOP_charger_DW.bitsForTID1.icLoad_e = false;

  /* Update for Delay: '<S9>/Delay1' */
  SOP_charger_DW.bitsForTID1.icLoad_em = false;
  SOP_charger_DW.Delay1_DSTATE = rtb_A;

  /* Update for Delay: '<S9>/Delay2' */
  SOP_charger_DW.bitsForTID1.icLoad_o = false;

  /* Update for Delay: '<S10>/Delay' */
  SOP_charger_DW.bitsForTID1.icLoad_p = false;

  /* Update for Delay: '<S10>/Delay1' */
  SOP_charger_DW.bitsForTID1.icLoad_g = false;
  SOP_charger_DW.Delay1_DSTATE_o = rtb_A_p;

  /* Update for Delay: '<S10>/Delay2' */
  SOP_charger_DW.bitsForTID1.icLoad_f = false;

  /* Update for Delay: '<S5>/Delay' */
  SOP_charger_DW.Delay_DSTATE = Divide_e;

  /* End of Outputs for RootInportFunctionCallGenerator generated from: '<Root>/Fcn_SOPcurrentLimit_100ms' */
}

/* Model initialize function */
void SOP_charger_initialize(void)
{
  /* Registration code */

  /* initialize error status */
  rtmSetErrorStatus(SOP_charger_M, (NULL));

  /* block I/O */
  (void) memset(((void *) &SOP_charger_B), 0,
                sizeof(B_SOP_charger_T));

  /* states (dwork) */
  (void) memset((void *)&SOP_charger_DW, 0,
                sizeof(DW_SOP_charger_T));

  /* SystemInitialize for RootInportFunctionCallGenerator generated from: '<Root>/Fcn_SOPcurrentLimit_100ms' incorporates:
   *  SubSystem: '<Root>/SOPcurrentLimit_100ms'
   */
  /* InitializeConditions for Delay: '<S8>/Delay' */
  SOP_charger_DW.bitsForTID1.icLoad = true;

  /* InitializeConditions for Delay: '<S9>/Delay' */
  SOP_charger_DW.bitsForTID1.icLoad_e = true;

  /* InitializeConditions for Delay: '<S9>/Delay1' */
  SOP_charger_DW.bitsForTID1.icLoad_em = true;

  /* InitializeConditions for Delay: '<S9>/Delay2' */
  SOP_charger_DW.bitsForTID1.icLoad_o = true;

  /* InitializeConditions for Delay: '<S10>/Delay' */
  SOP_charger_DW.bitsForTID1.icLoad_p = true;

  /* InitializeConditions for Delay: '<S10>/Delay1' */
  SOP_charger_DW.bitsForTID1.icLoad_g = true;

  /* InitializeConditions for Delay: '<S10>/Delay2' */
  SOP_charger_DW.bitsForTID1.icLoad_f = true;

  /* SystemInitialize for Chart: '<S5>/Chart' */
  SOP_charger_DW.bitsForTID1.is_active_c1_SOP_charger = 0U;
  SOP_charger_DW.bitsForTID1.is_c1_SOP_charger = SOP_charger_IN_NO_ACTIVE_CHILD;
  SOP_charger_DW.cnt = 0;

  /* End of SystemInitialize for RootInportFunctionCallGenerator generated from: '<Root>/Fcn_SOPcurrentLimit_100ms' */
}

/* Model terminate function */
void SOP_charger_terminate(void)
{
  /* (no terminate code required) */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
