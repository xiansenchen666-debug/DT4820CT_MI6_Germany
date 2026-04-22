/*
 * File: SOP_charger.h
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

#ifndef RTW_HEADER_SOP_charger_h_
#define RTW_HEADER_SOP_charger_h_
#ifndef SOP_charger_COMMON_INCLUDES_
#define SOP_charger_COMMON_INCLUDES_
#include "rtwtypes.h"
#endif                                 /* SOP_charger_COMMON_INCLUDES_ */

#include <stddef.h>
#include <string.h>

/* Includes for objects with custom storage classes */
#include "SOPInterface.h"
#include "SOC_Interface.h"

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

/* Forward declaration for rtModel */
typedef struct tag_RTM_SOP_charger_T RT_MODEL_SOP_charger_T;

/* Block signals (default storage) */
typedef struct {
  int32_T Divide;                      /* '<S6>/Divide' */
  uint16_T Sum4;                       /* '<S6>/Sum4' */
  uint16_T DataTypeConversion;         /* '<S5>/Data Type Conversion' */
  int16_T AB;                          /* '<S6>/Sum' */
  int16_T BF;                          /* '<S6>/Sum1' */
  int16_T Sum3;                        /* '<S6>/Sum3' */
} B_SOP_charger_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  int32_T Delay_DSTATE;                /* '<S5>/Delay' */
  struct {
    uint_T is_c1_SOP_charger:3;        /* '<S5>/Chart' */
    uint_T icLoad:1;                   /* '<S8>/Delay' */
    uint_T icLoad_e:1;                 /* '<S9>/Delay' */
    uint_T icLoad_em:1;                /* '<S9>/Delay1' */
    uint_T icLoad_o:1;                 /* '<S9>/Delay2' */
    uint_T icLoad_p:1;                 /* '<S10>/Delay' */
    uint_T icLoad_g:1;                 /* '<S10>/Delay1' */
    uint_T icLoad_f:1;                 /* '<S10>/Delay2' */
    uint_T is_active_c1_SOP_charger:1; /* '<S5>/Chart' */
  } bitsForTID1;

  int16_T Delay_DSTATE_a;              /* '<S9>/Delay' */
  int16_T Delay1_DSTATE;               /* '<S9>/Delay1' */
  int16_T Delay2_DSTATE;               /* '<S9>/Delay2' */
  int16_T Delay_DSTATE_b;              /* '<S10>/Delay' */
  int16_T Delay1_DSTATE_o;             /* '<S10>/Delay1' */
  int16_T Delay2_DSTATE_f;             /* '<S10>/Delay2' */
  uint16_T Delay_DSTATE_k;             /* '<S8>/Delay' */
  int8_T cnt;                          /* '<S5>/Chart' */
} DW_SOP_charger_T;

/* Constant parameters (default storage) */
typedef struct {
  /* Pooled Parameter (Expression: )
   * Referenced by:
   *   '<S7>/2-D Lookup Table4'
   *   '<S7>/2-D Lookup Table5'
   */
  uint32_T pooled3[2];

  /* Pooled Parameter (Expression: tab_CHARGER.Table)
   * Referenced by:
   *   '<S7>/2-D Lookup Table4'
   *   '<S7>/2-D Lookup Table5'
   */
  int16_T pooled4[88];

  /* Pooled Parameter (Expression: tab_CHARGER.Breakpoints(1))
   * Referenced by:
   *   '<S7>/2-D Lookup Table4'
   *   '<S7>/2-D Lookup Table5'
   */
  int16_T pooled5[8];

  /* Pooled Parameter (Expression: tab_CHARGER.Breakpoints(0))
   * Referenced by:
   *   '<S7>/2-D Lookup Table4'
   *   '<S7>/2-D Lookup Table5'
   */
  uint16_T pooled9[11];
} ConstP_SOP_charger_T;

/* Real-time Model Data Structure */
struct tag_RTM_SOP_charger_T {
  const char_T * volatile errorStatus;
};

/* Block signals (default storage) */
extern B_SOP_charger_T SOP_charger_B;

/* Block states (default storage) */
extern DW_SOP_charger_T SOP_charger_DW;

/* Constant parameters (default storage) */
extern const ConstP_SOP_charger_T SOP_charger_ConstP;

/* Model entry point functions */
extern void SOP_charger_initialize(void);
extern void SOP_charger_terminate(void);

/* Exported entry point function */
extern void Fcn_SOPcurrentLimit_100ms(void);

/* Real-time Model object */
extern RT_MODEL_SOP_charger_T *const SOP_charger_M;

/*-
 * These blocks were eliminated from the model due to optimizations:
 *
 * Block '<S5>/Data Type Conversion1' : Eliminate redundant data type conversion
 */

/*-
 * The generated code includes comments that allow you to trace directly
 * back to the appropriate location in the model.  The basic format
 * is <system>/block_name, where system is the system number (uniquely
 * assigned by Simulink) and block_name is the name of the block.
 *
 * Use the MATLAB hilite_system command to trace the generated code back
 * to the model.  For example,
 *
 * hilite_system('<S3>')    - opens system 3
 * hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'SOP_charger'
 * '<S1>'   : 'SOP_charger/SOPcurrentLimit_100ms'
 * '<S2>'   : 'SOP_charger/SOPcurrentLimit_100ms/SOPcurrentLimit_100ms'
 * '<S3>'   : 'SOP_charger/SOPcurrentLimit_100ms/SOPcurrentLimit_100ms/Subsystem Reference'
 * '<S4>'   : 'SOP_charger/SOPcurrentLimit_100ms/SOPcurrentLimit_100ms/Subsystem Reference1'
 * '<S5>'   : 'SOP_charger/SOPcurrentLimit_100ms/SOPcurrentLimit_100ms/Subsystem Reference2'
 * '<S6>'   : 'SOP_charger/SOPcurrentLimit_100ms/SOPcurrentLimit_100ms/Subsystem Reference/VoltFusion 2023.09.14 rate_sat'
 * '<S7>'   : 'SOP_charger/SOPcurrentLimit_100ms/SOPcurrentLimit_100ms/Subsystem Reference1/I_chger'
 * '<S8>'   : 'SOP_charger/SOPcurrentLimit_100ms/SOPcurrentLimit_100ms/Subsystem Reference1/Subsystem'
 * '<S9>'   : 'SOP_charger/SOPcurrentLimit_100ms/SOPcurrentLimit_100ms/Subsystem Reference1/temFilter'
 * '<S10>'  : 'SOP_charger/SOPcurrentLimit_100ms/SOPcurrentLimit_100ms/Subsystem Reference1/temFilter1'
 * '<S11>'  : 'SOP_charger/SOPcurrentLimit_100ms/SOPcurrentLimit_100ms/Subsystem Reference1/temFilter/温度呈上升趋势'
 * '<S12>'  : 'SOP_charger/SOPcurrentLimit_100ms/SOPcurrentLimit_100ms/Subsystem Reference1/temFilter/温度呈下降趋势'
 * '<S13>'  : 'SOP_charger/SOPcurrentLimit_100ms/SOPcurrentLimit_100ms/Subsystem Reference1/temFilter1/温度呈上升趋势'
 * '<S14>'  : 'SOP_charger/SOPcurrentLimit_100ms/SOPcurrentLimit_100ms/Subsystem Reference1/temFilter1/温度呈下降趋势'
 * '<S15>'  : 'SOP_charger/SOPcurrentLimit_100ms/SOPcurrentLimit_100ms/Subsystem Reference2/Chart'
 */
#endif                                 /* RTW_HEADER_SOP_charger_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
