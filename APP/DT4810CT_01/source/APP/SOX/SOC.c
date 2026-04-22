/*
 * File: SOC.c
 *
 * Code generated for Simulink model 'SOC'.
 *
 * Model version                  : 1.03-LS
 * Simulink Coder version         : 9.1 (R2019a) 23-Nov-2018
 * C/C++ source code generated on : Mon Nov  6 16:36:17 2023
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "SOC.h"
#include "SOC_Interface.h"

/*
 * Check that imported macros with storage class "ImportedDefine" are defined
 */
#ifndef DEF_U32_INVALIDVALUE
#error The variable for the parameter "DEF_U32_INVALIDVALUE" is not defined
#endif

#ifndef DEF_AH_INTEGRATION_STEPTIME
#error The variable for the parameter "DEF_AH_INTEGRATION_STEPTIME" is not defined
#endif

#ifndef DEF_CELLSMALLCURRENT_LIMIT
#error The variable for the parameter "DEF_CELLSMALLCURRENT_LIMIT" is not defined
#endif

#ifndef DEF_CELLSMALLCURRENT_LV2_LIMIT
#error The variable for the parameter "DEF_CELLSMALLCURRENT_LV2_LIMIT" is not defined
#endif

#ifndef DEF_CELL_VH_THR
#error The variable for the parameter "DEF_CELL_VH_THR" is not defined
#endif

#ifndef DEF_CELL_VL_THR
#error The variable for the parameter "DEF_CELL_VL_THR" is not defined
#endif

#ifndef DEF_U16_DOD
#error The variable for the parameter "DEF_U16_DOD" is not defined
#endif

#ifndef DEF_ACTIVE
#error The variable for the parameter "DEF_ACTIVE" is not defined
#endif

#ifndef DEF_CELL_NUM_PARALLEL
#error The variable for the parameter "DEF_CELL_NUM_PARALLEL" is not defined
#endif

#ifndef DEF_NO_ACTIVE
#error The variable for the parameter "DEF_NO_ACTIVE" is not defined
#endif

/* Named constants for Chart: '<S15>/BSOCIntegrationCalc' */
#define SOC_IN_Correct                 ((uint8_T)1U)
#define SOC_IN_Init                    ((uint8_T)2U)
#define SOC_IN_Integration             ((uint8_T)3U)
#define SOC_IN_NO_ACTIVE_CHILD_i       ((uint8_T)0U)
#define SOC_IN_SmallCurrentCorrection  ((uint8_T)4U)

/* Named constants for Chart: '<S31>/CycNumCalc' */
#define SOC_IN_CycNumCalc              ((uint8_T)1U)

/* Named constants for Chart: '<S35>/DataStoreNVM' */
#define SOC_IN_CycleSave               ((uint8_T)1U)

/* Named constants for Chart: '<S41>/EDVCorrection' */
#define SOC_IN_EDVCorrection           ((uint8_T)1U)
#define SOC_IN_EndOfCharge             ((uint8_T)2U)
#define SOC_IN_WaitCorrection          ((uint8_T)3U)

/* Named constants for Chart: '<S49>/FCCCalc' */
#define SOC_IN_FccCalc                 ((uint8_T)1U)
#define SOC_IN_Idle                    ((uint8_T)2U)
#define SOC_IN_WaitFccCalc             ((uint8_T)3U)

/* Named constants for Chart: '<S61>/Integration' */
#define SOC_IN_Init_j                  ((uint8_T)1U)
#define SOC_IN_Integration_i           ((uint8_T)2U)

/* Named constants for Chart: '<S111>/CycNum_FccLast' */
#define SOC_IN_CycNum_FccLast          ((uint8_T)1U)

/* Named constants for Chart: '<S107>/SOHFCC_CoefficientCalc' */
#define SOC_IN_CalcSOH_FCC_coef        ((uint8_T)1U)

/* Named constants for Chart: '<S107>/SOH_FCC_Calc' */
#define SOC_IN_CalcSOH_FCC             ((uint8_T)1U)
#define SOC_IN_UpdateFCC               ((uint8_T)3U)
#define SOC_IN_WaitFCCUpdate           ((uint8_T)4U)

/* Named constants for Chart: '<S127>/TSOCDispCalc' */
#define SOC_IN_DisplayFollow           ((uint8_T)1U)
#define SOC_IN_EndChargeCorrection     ((uint8_T)2U)
#define SOC_IN_EndDischargeCorrection  ((uint8_T)3U)
#define SOC_IN_Init_e                  ((uint8_T)4U)
#define SOC_IN_SmallCurrentCorrection_l ((uint8_T)5U)
#define SOC_IN_waitOut                 ((uint8_T)6U)
#ifndef UCHAR_MAX
#include <limits.h>
#endif

#if ( UCHAR_MAX != (0xFFU) ) || ( SCHAR_MAX != (0x7F) )
#error Code was generated for compiler with different sized uchar/char. \
Consider adjusting Test hardware word size settings on the \
Hardware Implementation pane to match your compiler word sizes as \
defined in limits.h of the compiler. Alternatively, you can \
select the Test hardware is the same as production hardware option and \
select the Enable portable word sizes option on the Code Generation > \
Verification pane for ERT based targets, which will disable the \
preprocessor word size checks.
#endif

#if ( USHRT_MAX != (0xFFFFU) ) || ( SHRT_MAX != (0x7FFF) )
#error Code was generated for compiler with different sized ushort/short. \
Consider adjusting Test hardware word size settings on the \
Hardware Implementation pane to match your compiler word sizes as \
defined in limits.h of the compiler. Alternatively, you can \
select the Test hardware is the same as production hardware option and \
select the Enable portable word sizes option on the Code Generation > \
Verification pane for ERT based targets, which will disable the \
preprocessor word size checks.
#endif

#if ( UINT_MAX != (0xFFFFFFFFU) ) || ( INT_MAX != (0x7FFFFFFF) )
#error Code was generated for compiler with different sized uint/int. \
Consider adjusting Test hardware word size settings on the \
Hardware Implementation pane to match your compiler word sizes as \
defined in limits.h of the compiler. Alternatively, you can \
select the Test hardware is the same as production hardware option and \
select the Enable portable word sizes option on the Code Generation > \
Verification pane for ERT based targets, which will disable the \
preprocessor word size checks.
#endif

#if ( ULONG_MAX != (0xFFFFFFFFU) ) || ( LONG_MAX != (0x7FFFFFFF) )
#error Code was generated for compiler with different sized ulong/long. \
Consider adjusting Test hardware word size settings on the \
Hardware Implementation pane to match your compiler word sizes as \
defined in limits.h of the compiler. Alternatively, you can \
select the Test hardware is the same as production hardware option and \
select the Enable portable word sizes option on the Code Generation > \
Verification pane for ERT based targets, which will disable the \
preprocessor word size checks.
#endif

/* Constant parameters (default storage) */
const ConstP_SOC_T SOC_ConstP = {
  /* Pooled Parameter (Expression: eval(Fcap_Cap))
   * Referenced by:
   *   '<S122>/DisChgCapacity02C_LUT'
   *   '<S103>/DisChgCapacity02C_LUT'
   *   '<S27>/DisChgCapacity02C_LUT'
   */
  { 1879, 1909, 2037, 2323, 2443, 2551, 2622 },

  /* Pooled Parameter (Expression: eval(Fedv_All_Cur))
   * Referenced by:
   *   '<S44>/EDV_30Perc'
   *   '<S48>/n-D Lookup Table'
   */
  { 750, 1500, 2250, 3000 },

  /* Computed Parameter: nDLookupTable_bp01Data
   * Referenced by: '<S45>/n-D Lookup Table'
   */
  { 3986, 4008, 4030, 4052, 4075, 4099, 4124, 4142, 4158, 4173, 4191 },

  /* Computed Parameter: uDLookupTable_bp01Data
   * Referenced by: '<S47>/2-D Lookup Table'
   */
  { -200, -100, -50, -30, -20, -10, 0, 10, 20, 50, 70, 100 },

  /* Computed Parameter: uDLookupTable_bp02Data
   * Referenced by: '<S47>/2-D Lookup Table'
   */
  { -10, 0, 10, 25 },

  /* Computed Parameter: EDV_30Perc1_bp01Data
   * Referenced by: '<S44>/EDV_30Perc1'
   */
  { 900, 1250, 2500, 3500, 5000 },

  /* Computed Parameter: nDLookupTable_dimSizes
   * Referenced by: '<S48>/n-D Lookup Table'
   */
  { 1U, 27U, 108U },

  /* Computed Parameter: uDLookupTable_maxIndex
   * Referenced by: '<S47>/2-D Lookup Table'
   */
  { 11U, 3U },

  /* Computed Parameter: EDV_30Perc1_maxIndex
   * Referenced by: '<S44>/EDV_30Perc1'
   */
  { 4U, 4U },

  /* Computed Parameter: EDV_30Perc_maxIndex
   * Referenced by: '<S44>/EDV_30Perc'
   */
  { 4U, 3U },

  /* Computed Parameter: DisChgCapacity02C_LUT_tableData
   * Referenced by: '<S54>/DisChgCapacity02C_LUT'
   */
  { 1879U, 1909U, 2037U, 2323U, 2443U, 2551U, 2622U },

  /* Computed Parameter: uDLookupTable_bp01Data_k
   * Referenced by: '<S111>/1-D Lookup Table'
   */
  { 0U, 50U, 200U, 700U, 1400U, 2000U, 2500U, 4000U, 5000U, 6000U },

  /* Pooled Parameter (Expression: eval(Focv_BSOC))
   * Referenced by:
   *   '<S98>/OCV_BSOC_LUT'
   *   '<S23>/OCV_BSOC_LUT'
   */
  { -240, 0, 500, 1000, 1500, 2000, 2500, 3000, 3500, 4000, 4500, 5000, 5500,
    6000, 6500, 7000, 7500, 8000, 8500, 9000, 9500, 10000 },

  /* Pooled Parameter (Expression: eval(Fcap_Tem))
   * Referenced by:
   *   '<S122>/DisChgCapacity02C_LUT'
   *   '<S54>/DisChgCapacity02C_LUT'
   *   '<S103>/DisChgCapacity02C_LUT'
   *   '<S27>/DisChgCapacity02C_LUT'
   */
  { -10, -5, 0, 10, 25, 40, 50 },

  /* Computed Parameter: nDLookupTable_bp01Data_o
   * Referenced by: '<S48>/n-D Lookup Table'
   */
  { 0, 100, 200, 300, 400, 500, 600, 700, 800, 900, 1000, 1100, 1200, 1300, 1400,
    1500, 1600, 1700, 1800, 1900, 2000, 2100, 2200, 2300, 2400, 2500, 3000 },

  /* Pooled Parameter (Expression: eval(Fedv_All_Tem))
   * Referenced by:
   *   '<S44>/EDV_30Perc'
   *   '<S48>/n-D Lookup Table'
   */
  { -10, 0, 10, 25, 40 },

  /* Computed Parameter: nDLookupTable_bp01Data_f
   * Referenced by: '<S46>/n-D Lookup Table'
   */
  { -100, 0, 100 },

  /* Computed Parameter: EDV_30Perc1_bp02Data
   * Referenced by: '<S44>/EDV_30Perc1'
   */
  { -10, 0, 10, 25, 26 },

  /* Pooled Parameter (Expression: eval(Focv_OCV))
   * Referenced by:
   *   '<S98>/OCV_BSOC_LUT'
   *   '<S23>/OCV_BSOC_LUT'
   */
  { 3412U, 3446U, 3474U, 3517U, 3550U, 3577U, 3594U, 3607U, 3620U, 3634U, 3650U,
    3673U, 3713U, 3746U, 3780U, 3819U, 3862U, 3908U, 3955U, 4004U, 4055U, 4111U
  },

  /* Computed Parameter: nDLookupTable_tableData
   * Referenced by: '<S48>/n-D Lookup Table'
   */
  { 3041U, 3116U, 3170U, 3213U, 3246U, 3273U, 3293U, 3311U, 3325U, 3337U, 3348U,
    3357U, 3365U, 3373U, 3380U, 3386U, 3392U, 3398U, 3403U, 3408U, 3413U, 3417U,
    3422U, 3426U, 3430U, 3434U, 3454U, 3040U, 3085U, 3122U, 3151U, 3176U, 3197U,
    3214U, 3228U, 3240U, 3250U, 3260U, 3269U, 3276U, 3283U, 3289U, 3295U, 3300U,
    3305U, 3309U, 3313U, 3317U, 3320U, 3323U, 3327U, 3329U, 3331U, 3341U, 3039U,
    3070U, 3093U, 3113U, 3132U, 3147U, 3160U, 3171U, 3181U, 3189U, 3197U, 3204U,
    3209U, 3215U, 3220U, 3223U, 3227U, 3230U, 3233U, 3236U, 3238U, 3239U, 3240U,
    3241U, 3242U, 3242U, 3239U, 3041U, 3060U, 3076U, 3090U, 3103U, 3113U, 3123U,
    3131U, 3138U, 3145U, 3150U, 3155U, 3159U, 3163U, 3166U, 3169U, 3171U, 3172U,
    3174U, 3175U, 3176U, 3177U, 3178U, 3179U, 3180U, 3181U, 3182U, 3040U, 3137U,
    3209U, 3263U, 3301U, 3328U, 3349U, 3365U, 3378U, 3390U, 3400U, 3408U, 3416U,
    3423U, 3429U, 3436U, 3441U, 3446U, 3451U, 3456U, 3461U, 3465U, 3469U, 3473U,
    3477U, 3481U, 3499U, 3030U, 3113U, 3170U, 3212U, 3242U, 3265U, 3282U, 3296U,
    3308U, 3317U, 3326U, 3335U, 3342U, 3348U, 3354U, 3360U, 3365U, 3370U, 3375U,
    3379U, 3384U, 3388U, 3393U, 3396U, 3400U, 3404U, 3421U, 3031U, 3094U, 3141U,
    3175U, 3200U, 3219U, 3235U, 3247U, 3259U, 3268U, 3277U, 3284U, 3292U, 3298U,
    3304U, 3309U, 3314U, 3319U, 3323U, 3328U, 3332U, 3335U, 3339U, 3342U, 3346U,
    3349U, 3362U, 3050U, 3060U, 3095U, 3121U, 3143U, 3160U, 3174U, 3186U, 3196U,
    3205U, 3214U, 3222U, 3229U, 3235U, 3241U, 3246U, 3251U, 3256U, 3261U, 3265U,
    3268U, 3272U, 3276U, 3278U, 3281U, 3283U, 3293U, 3037U, 3167U, 3251U, 3301U,
    3333U, 3357U, 3373U, 3387U, 3399U, 3410U, 3419U, 3428U, 3435U, 3442U, 3448U,
    3454U, 3460U, 3465U, 3469U, 3474U, 3479U, 3483U, 3487U, 3491U, 3495U, 3498U,
    3516U, 3033U, 3138U, 3208U, 3253U, 3282U, 3301U, 3317U, 3330U, 3341U, 3350U,
    3359U, 3366U, 3374U, 3381U, 3387U, 3393U, 3399U, 3405U, 3410U, 3416U, 3420U,
    3425U, 3430U, 3434U, 3438U, 3443U, 3463U, 3024U, 3111U, 3166U, 3205U, 3229U,
    3248U, 3262U, 3275U, 3285U, 3295U, 3303U, 3311U, 3318U, 3324U, 3330U, 3336U,
    3342U, 3347U, 3353U, 3357U, 3362U, 3367U, 3371U, 3376U, 3380U, 3385U, 3405U,
    3050U, 3074U, 3123U, 3154U, 3177U, 3195U, 3209U, 3222U, 3232U, 3241U, 3250U,
    3257U, 3265U, 3271U, 3278U, 3283U, 3289U, 3294U, 3300U, 3304U, 3309U, 3314U,
    3318U, 3323U, 3327U, 3331U, 3351U, 3150U, 3272U, 3334U, 3367U, 3388U, 3402U,
    3416U, 3427U, 3438U, 3450U, 3464U, 3474U, 3487U, 3492U, 3502U, 3510U, 3518U,
    3521U, 3528U, 3534U, 3540U, 3545U, 3550U, 3555U, 3559U, 3563U, 3583U, 3150U,
    3237U, 3289U, 3319U, 3339U, 3357U, 3371U, 3384U, 3395U, 3407U, 3419U, 3427U,
    3437U, 3441U, 3449U, 3457U, 3465U, 3468U, 3475U, 3481U, 3486U, 3492U, 3498U,
    3502U, 3507U, 3512U, 3536U, 3150U, 3200U, 3240U, 3267U, 3286U, 3305U, 3319U,
    3332U, 3345U, 3355U, 3365U, 3372U, 3382U, 3385U, 3393U, 3400U, 3407U, 3412U,
    3418U, 3424U, 3430U, 3435U, 3441U, 3447U, 3452U, 3457U, 3483U, 3150U, 3175U,
    3203U, 3226U, 3245U, 3262U, 3275U, 3288U, 3297U, 3307U, 3317U, 3324U, 3333U,
    3336U, 3343U, 3350U, 3356U, 3360U, 3366U, 3372U, 3378U, 3383U, 3388U, 3394U,
    3399U, 3405U, 3431U, 3150U, 3252U, 3330U, 3372U, 3394U, 3410U, 3423U, 3433U,
    3442U, 3450U, 3460U, 3469U, 3482U, 3489U, 3501U, 3511U, 3521U, 3527U, 3535U,
    3543U, 3550U, 3556U, 3563U, 3569U, 3574U, 3579U, 3602U, 3150U, 3228U, 3282U,
    3314U, 3337U, 3354U, 3368U, 3381U, 3393U, 3402U, 3414U, 3423U, 3436U, 3442U,
    3454U, 3463U, 3473U, 3478U, 3486U, 3493U, 3499U, 3505U, 3511U, 3517U, 3521U,
    3527U, 3551U, 3150U, 3199U, 3241U, 3268U, 3291U, 3307U, 3323U, 3337U, 3348U,
    3360U, 3372U, 3380U, 3391U, 3397U, 3407U, 3415U, 3424U, 3429U, 3437U, 3443U,
    3450U, 3456U, 3461U, 3467U, 3473U, 3477U, 3503U, 3150U, 3178U, 3210U, 3234U,
    3251U, 3269U, 3284U, 3298U, 3310U, 3320U, 3331U, 3340U, 3349U, 3355U, 3363U,
    3372U, 3379U, 3383U, 3390U, 3397U, 3403U, 3408U, 3415U, 3421U, 3426U, 3432U,
    3460U },

  /* Computed Parameter: nDLookupTable_tableData_m
   * Referenced by: '<S45>/n-D Lookup Table'
   */
  { 8000U, 8200U, 8400U, 8600U, 8800U, 9000U, 9200U, 9400U, 9600U, 9800U, 10000U
  },

  /* Computed Parameter: EDV_30Perc_tableData
   * Referenced by: '<S44>/EDV_30Perc'
   */
  { 3454U, 3499U, 3516U, 3583U, 3602U, 3341U, 3421U, 3463U, 3536U, 3551U, 3239U,
    3362U, 3405U, 3483U, 3503U, 3182U, 3293U, 3351U, 3431U, 3460U },

  /* Computed Parameter: uDLookupTable_tableData
   * Referenced by: '<S111>/1-D Lookup Table'
   */
  { 0U, 10U, 50U, 100U, 200U, 300U, 400U, 500U, 600U, 700U },

  /* Computed Parameter: nDLookupTable_tableData_c
   * Referenced by: '<S46>/n-D Lookup Table'
   */
  { 1U, 10U, 50U },

  /* Computed Parameter: uDLookupTable_tableData_m
   * Referenced by: '<S47>/2-D Lookup Table'
   */
  { 50U, 25U, 17U, 12U, 11U, 10U, 10U, 9U, 7U, 4U, 2U, 1U, 50U, 25U, 17U, 12U,
    11U, 10U, 10U, 9U, 7U, 4U, 2U, 1U, 50U, 25U, 17U, 14U, 12U, 10U, 10U, 9U, 7U,
    4U, 2U, 1U, 50U, 30U, 20U, 15U, 12U, 10U, 10U, 9U, 7U, 4U, 2U, 1U },

  /* Computed Parameter: EDV_30Perc1_tableData
   * Referenced by: '<S44>/EDV_30Perc1'
   */
  { 100U, 15U, 11U, 11U, 11U, 100U, 20U, 13U, 13U, 12U, 100U, 30U, 20U, 15U, 14U,
    100U, 100U, 50U, 50U, 50U, 100U, 100U, 100U, 100U, 100U }
};

/* Block signals (default storage) */
B_SOC_T SOC_B;

/* Block states (default storage) */
DW_SOC_T SOC_DW;

/* Real-time model */
RT_MODEL_SOC_T SOC_M_;
RT_MODEL_SOC_T *const SOC_M = &SOC_M_;
static int16_T look1_iu16lu32n16ts16D_2s4GBl96(uint16_T u0, const uint16_T bp0[],
  const int16_T table[], uint32_T maxIndex);
static int32_T look1_is16lu32n31ts32D_YGWwucq3(int16_T u0, const int16_T bp0[],
  const int32_T table[], uint32_T maxIndex);
static uint32_T binsearch_u32s16(int16_T u, const int16_T bp[], uint32_T
  startIndex, uint32_T maxIndex);
static uint32_T plook_u32s16u32n16_binc_s(int16_T u, const int16_T bp[],
  uint32_T maxIndex, uint32_T *fraction);
static uint32_T plook_u32s32u32n16_binc_s(int32_T u, const int32_T bp[],
  uint32_T maxIndex, uint32_T *fraction);
static uint16_T intrp3d_u16u32u32n16l_se(const uint32_T bpIndex[], const
  uint32_T frac[], const uint16_T table[], const uint32_T stride[]);
static uint32_T binsearch_u32s32(int32_T u, const int32_T bp[], uint32_T
  startIndex, uint32_T maxIndex);
static uint8_T look2_is32lu16n8tu8_binlcse(int32_T u0, int32_T u1, const int32_T
  bp0[], const int32_T bp1[], const uint8_T table[], const uint32_T maxIndex[],
  uint32_T stride);
static uint16_T look2_is16s32lu32n16tu_stXCSt1i(int16_T u0, int32_T u1, const
  int16_T bp0[], const int32_T bp1[], const uint16_T table[], const uint32_T
  maxIndex[], uint32_T stride);
static uint8_T look2_is32s16lu32tu8_binfcae(int32_T u0, int16_T u1, const
  int32_T bp0[], const int16_T bp1[], const uint8_T table[], const uint32_T
  maxIndex[], uint32_T stride);
static uint16_T look1_iu32lu32n16tu16_binlcse(uint32_T u0, const uint32_T bp0[],
  const uint16_T table[], uint32_T maxIndex);
static uint16_T look1_is32lu32n16tu16_binlcse(int32_T u0, const int32_T bp0[],
  const uint16_T table[], uint32_T maxIndex);
static uint8_T look1_is16lu16n8tu8_binlcse(int16_T u0, const int16_T bp0[],
  const uint8_T table[], uint32_T maxIndex);
static uint32_T look1_is16lu32n31tu32_binlcse(int16_T u0, const int16_T bp0[],
  const uint32_T table[], uint32_T maxIndex);
static int32_T div_s32_sat(int32_T numerator, int32_T denominator);
static int32_T div_nzp_s32_round(int32_T numerator, int32_T denominator);
static int32_T div_s32_round(int32_T numerator, int32_T denominator);
static void mul_wide_s32(int32_T in0, int32_T in1, uint32_T *ptrOutBitsHi,
  uint32_T *ptrOutBitsLo);
static int32_T mul_s32_sat(int32_T a, int32_T b);
static uint32_T div_u32_round(uint32_T numerator, uint32_T denominator);
static uint32_T div_nzp_u32_round(uint32_T numerator, uint32_T denominator);
static void mul_wide_u32(uint32_T in0, uint32_T in1, uint32_T *ptrOutBitsHi,
  uint32_T *ptrOutBitsLo);
static uint32_T mul_u32_sat(uint32_T a, uint32_T b);
static int32_T div_nde_s32_floor(int32_T numerator, int32_T denominator);
static int32_T div_s32(int32_T numerator, int32_T denominator);
static uint32_T mul_u32_loSR(uint32_T a, uint32_T b, uint32_T aShift);
static uint32_T div_nzp_repeat_u32(uint32_T numerator, uint32_T denominator,
  uint32_T nRepeatSub);
static void SOC_Fcn_HLBSOCCalcPackBSOC_Init(int16_T *rty_S16_pack_bsoc);
static void SOC_Fcn_HLBSOCCalcPackBSOC(int16_T rtu_S16_bsoc_max, int16_T
  rtu_S16_bsoc_min, int16_T *rty_S16_pack_bsoc);
static void SOC_Fcn_OCVGetBSOC(uint16_T rtu_U16_OCV_mV, int16_T
  *rty_S16_BSOC_1e4);
static void SOC_DisChgCapacity02C_LUT(int16_T rtu_S16_CellMinTemp_degc, int32_T *
  rty_S32_CapwithT);
static void SOC_Fcn_BSOCCalcTsoc(int16_T rtu_S16_pack_bsoc, int16_T
  rtu_S16_temp_min, int16_T *rty_S16_pack_tsoc);
static void SOC_Fcn_EDV_LUT(int16_T rtu_S16_pack_tsoc, int32_T
  rtu_S32_cell_current, int16_T rtu_S16_temp_min, uint16_T *rty_U16_CV_Est);
static void SOC_Fcn_Calc_IntgRate(uint16_T rtu_U16_cell_v_min, uint16_T
  rtu_U16_CV_Est, int16_T rtu_TEMP, uint8_T *rty_U8_IntgRate_1e1);
static void SOC_IfActionSubsystem3(int16_T *rty_Speed);
static void SOC_IfActionSubsystem(int16_T *rty_Speed);
static void SOC_IfActionSubsystem1(int16_T *rty_Speed);
static void SOC_Fcn_TSOC_dispfollow(uint16_T rtu_U16_PackTSOCDisp, int16_T
  rtu_S16_pack_tsoc, int16_T rtu_S16_BSOCInc, int32_T rtu_S32_cell_current,
  uint8_T rtu_Vxx_IntgRate_1e1, uint16_T *rty_U16_Pack_TSOCDisp,
  DW_Fcn_TSOC_dispfollow_SOC_T *localDW);

/* Forward declaration for local functions */
static void SOC_enter_internal_Integration(const int32_T *Product);
static void SOC_enter_internal_CycleSave(uint8_T *Vsx_NVMStoreFlag);
static void SOC_enter_internal_EndOfCharge(uint8_T *Vxx_IntgRate_1e1_m, const
  uint16_T *Vxx_Cell_VCalc);
static void SOC_Fcn_CalcFullDischgCap(uint32_T U32_FCC_PackHisChgCap, uint32_T
  U32_FCC_PackHisDisChgCap, uint32_T U32_PackHisChgCap, uint32_T
  U32_PackHisDisChgCap, uint32_T *U32_FCC, uint8_T *U8_FCC_Update_Flag);
static void SOC_clearCorrectCnt(void);
static int16_T look1_iu16lu32n16ts16D_2s4GBl96(uint16_T u0, const uint16_T bp0[],
  const int16_T table[], uint32_T maxIndex)
{
  uint32_T frac;
  uint32_T iRght;
  uint32_T iLeft;

  /* Column-major Lookup 1-D
     Canonical function name: look1_iu16lu32n16ts16Ds32_binlcs
     Search method: 'binary'
     Use previous index: 'off'
     Interpolation method: 'Linear point-slope'
     Extrapolation method: 'Clip'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'off'
     Rounding mode: 'simplest'
   */
  /* Prelookup - Index and Fraction
     Index Search method: 'binary'
     Extrapolation method: 'Clip'
     Use previous index: 'off'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'off'
     Rounding mode: 'simplest'
   */
  if (u0 <= bp0[0U]) {
    iLeft = 0U;
    frac = 0U;
  } else if (u0 < bp0[maxIndex]) {
    /* Binary Search */
    frac = maxIndex >> 1U;
    iLeft = 0U;
    iRght = maxIndex;
    while (iRght - iLeft > 1U) {
      if (u0 < bp0[frac]) {
        iRght = frac;
      } else {
        iLeft = frac;
      }

      frac = (iRght + iLeft) >> 1U;
    }

    frac = ((uint32_T)(uint16_T)((uint32_T)u0 - bp0[iLeft]) << 16) / (uint16_T)
      ((uint32_T)bp0[iLeft + 1U] - bp0[iLeft]);
  } else {
    iLeft = maxIndex - 1U;
    frac = 65536U;
  }

  /* Column-major Interpolation 1-D
     Interpolation method: 'Linear point-slope'
     Use last breakpoint for index at or above upper limit: 'off'
     Rounding mode: 'simplest'
     Overflow mode: 'wrapping'
   */
  return (int16_T)((int16_T)(((table[iLeft + 1U] - table[iLeft]) * (int32_T)frac)
    >> 16) + table[iLeft]);
}

static int32_T look1_is16lu32n31ts32D_YGWwucq3(int16_T u0, const int16_T bp0[],
  const int32_T table[], uint32_T maxIndex)
{
  int32_T y;
  uint32_T frac;
  int32_T yR_0d0;
  uint32_T iRght;
  uint32_T iLeft;

  /* Column-major Lookup 1-D
     Canonical function name: look1_is16lu32n31ts32Du32_binlcse
     Search method: 'binary'
     Use previous index: 'off'
     Interpolation method: 'Linear point-slope'
     Extrapolation method: 'Clip'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'off'
     Rounding mode: 'simplest'
   */
  /* Prelookup - Index and Fraction
     Index Search method: 'binary'
     Extrapolation method: 'Clip'
     Use previous index: 'off'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'off'
     Rounding mode: 'simplest'
   */
  if (u0 <= bp0[0U]) {
    iLeft = 0U;
    frac = 0U;
  } else if (u0 < bp0[maxIndex]) {
    /* Binary Search */
    frac = maxIndex >> 1U;
    iLeft = 0U;
    iRght = maxIndex;
    while (iRght - iLeft > 1U) {
      if (u0 < bp0[frac]) {
        iRght = frac;
      } else {
        iLeft = frac;
      }

      frac = (iRght + iLeft) >> 1U;
    }

    frac = div_nzp_repeat_u32((uint32_T)(uint16_T)(u0 - bp0[iLeft]) << 16,
      (uint16_T)(bp0[iLeft + 1U] - bp0[iLeft]), 15U);
  } else {
    iLeft = maxIndex - 1U;
    frac = 2147483648U;
  }

  /* Column-major Interpolation 1-D
     Interpolation method: 'Linear point-slope'
     Use last breakpoint for index at or above upper limit: 'off'
     Rounding mode: 'simplest'
     Overflow mode: 'wrapping'
   */
  yR_0d0 = table[iLeft + 1U];
  if (yR_0d0 >= table[iLeft]) {
    y = (int32_T)mul_u32_loSR(frac, (uint32_T)yR_0d0 - table[iLeft], 31U) +
      table[iLeft];
  } else {
    y = table[iLeft] - (int32_T)mul_u32_loSR(frac, (uint32_T)table[iLeft] -
      yR_0d0, 31U);
  }

  return y;
}

static uint32_T binsearch_u32s16(int16_T u, const int16_T bp[], uint32_T
  startIndex, uint32_T maxIndex)
{
  uint32_T bpIndex;
  uint32_T iRght;
  uint32_T bpIdx;

  /* Binary Search */
  bpIdx = startIndex;
  bpIndex = 0U;
  iRght = maxIndex;
  while (iRght - bpIndex > 1U) {
    if (u < bp[bpIdx]) {
      iRght = bpIdx;
    } else {
      bpIndex = bpIdx;
    }

    bpIdx = (iRght + bpIndex) >> 1U;
  }

  return bpIndex;
}

static uint32_T plook_u32s16u32n16_binc_s(int16_T u, const int16_T bp[],
  uint32_T maxIndex, uint32_T *fraction)
{
  uint32_T bpIndex;

  /* Prelookup - Index and Fraction
     Index Search method: 'binary'
     Extrapolation method: 'Clip'
     Use previous index: 'off'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'off'
     Rounding mode: 'simplest'
   */
  if (u <= bp[0U]) {
    bpIndex = 0U;
    *fraction = 0U;
  } else if (u < bp[maxIndex]) {
    bpIndex = binsearch_u32s16(u, bp, maxIndex >> 1U, maxIndex);
    *fraction = ((uint32_T)(uint16_T)(u - bp[bpIndex]) << 16) / (uint16_T)
      (bp[bpIndex + 1U] - bp[bpIndex]);
  } else {
    bpIndex = maxIndex - 1U;
    *fraction = 65536U;
  }

  return bpIndex;
}

static uint32_T plook_u32s32u32n16_binc_s(int32_T u, const int32_T bp[],
  uint32_T maxIndex, uint32_T *fraction)
{
  uint32_T bpIndex;

  /* Prelookup - Index and Fraction
     Index Search method: 'binary'
     Extrapolation method: 'Clip'
     Use previous index: 'off'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'off'
     Rounding mode: 'simplest'
   */
  if (u <= bp[0U]) {
    bpIndex = 0U;
    *fraction = 0U;
  } else if (u < bp[maxIndex]) {
    bpIndex = binsearch_u32s32(u, bp, maxIndex >> 1U, maxIndex);
    *fraction = div_nzp_repeat_u32((uint32_T)u - bp[bpIndex], (uint32_T)
      bp[bpIndex + 1U] - bp[bpIndex], 16U);
  } else {
    bpIndex = maxIndex - 1U;
    *fraction = 65536U;
  }

  return bpIndex;
}

static uint16_T intrp3d_u16u32u32n16l_se(const uint32_T bpIndex[], const
  uint32_T frac[], const uint16_T table[], const uint32_T stride[])
{
  uint16_T y;
  uint16_T yL_2d;
  uint32_T offset_2d;
  uint16_T yL_1d;
  uint16_T yR_0d0;
  uint32_T offset_0d;

  /* Column-major Interpolation 3-D
     Interpolation method: 'Linear point-slope'
     Use last breakpoint for index at or above upper limit: 'off'
     Rounding mode: 'simplest'
     Overflow mode: 'wrapping'
   */
  offset_2d = (bpIndex[2U] * stride[2U] + bpIndex[1U] * stride[1U]) + bpIndex[0U];
  yR_0d0 = table[offset_2d + 1U];
  if (yR_0d0 >= table[offset_2d]) {
    yL_1d = (uint16_T)((uint32_T)(uint16_T)(((uint16_T)((uint32_T)yR_0d0 -
      table[offset_2d]) * frac[0U]) >> 16) + table[offset_2d]);
  } else {
    yL_1d = (uint16_T)((uint32_T)table[offset_2d] - (uint16_T)(((uint16_T)
      ((uint32_T)table[offset_2d] - yR_0d0) * frac[0U]) >> 16));
  }

  offset_0d = offset_2d + stride[1U];
  yR_0d0 = table[offset_0d + 1U];
  if (yR_0d0 >= table[offset_0d]) {
    yR_0d0 = (uint16_T)((uint32_T)(uint16_T)(((uint16_T)((uint32_T)yR_0d0 -
      table[offset_0d]) * frac[0U]) >> 16) + table[offset_0d]);
  } else {
    yR_0d0 = (uint16_T)((uint32_T)table[offset_0d] - (uint16_T)(((uint16_T)
      ((uint32_T)table[offset_0d] - yR_0d0) * frac[0U]) >> 16));
  }

  if (yR_0d0 >= yL_1d) {
    yL_2d = (uint16_T)((uint32_T)(uint16_T)(((uint16_T)((uint32_T)yR_0d0 - yL_1d)
      * frac[1U]) >> 16) + yL_1d);
  } else {
    yL_2d = (uint16_T)((uint32_T)yL_1d - (uint16_T)(((uint16_T)((uint32_T)yL_1d
      - yR_0d0) * frac[1U]) >> 16));
  }

  offset_2d += stride[2U];
  yR_0d0 = table[offset_2d + 1U];
  if (yR_0d0 >= table[offset_2d]) {
    yL_1d = (uint16_T)((uint32_T)(uint16_T)(((uint16_T)((uint32_T)yR_0d0 -
      table[offset_2d]) * frac[0U]) >> 16) + table[offset_2d]);
  } else {
    yL_1d = (uint16_T)((uint32_T)table[offset_2d] - (uint16_T)(((uint16_T)
      ((uint32_T)table[offset_2d] - yR_0d0) * frac[0U]) >> 16));
  }

  offset_0d = offset_2d + stride[1U];
  yR_0d0 = table[offset_0d + 1U];
  if (yR_0d0 >= table[offset_0d]) {
    yR_0d0 = (uint16_T)((uint32_T)(uint16_T)(((uint16_T)((uint32_T)yR_0d0 -
      table[offset_0d]) * frac[0U]) >> 16) + table[offset_0d]);
  } else {
    yR_0d0 = (uint16_T)((uint32_T)table[offset_0d] - (uint16_T)(((uint16_T)
      ((uint32_T)table[offset_0d] - yR_0d0) * frac[0U]) >> 16));
  }

  if (yR_0d0 >= yL_1d) {
    yR_0d0 = (uint16_T)((uint32_T)(uint16_T)(((uint16_T)((uint32_T)yR_0d0 -
      yL_1d) * frac[1U]) >> 16) + yL_1d);
  } else {
    yR_0d0 = (uint16_T)((uint32_T)yL_1d - (uint16_T)(((uint16_T)((uint32_T)yL_1d
      - yR_0d0) * frac[1U]) >> 16));
  }

  if (yR_0d0 >= yL_2d) {
    y = (uint16_T)((uint32_T)(uint16_T)(((uint16_T)((uint32_T)yR_0d0 - yL_2d) *
      frac[2U]) >> 16) + yL_2d);
  } else {
    y = (uint16_T)((uint32_T)yL_2d - (uint16_T)(((uint16_T)((uint32_T)yL_2d -
      yR_0d0) * frac[2U]) >> 16));
  }

  return y;
}

static uint32_T binsearch_u32s32(int32_T u, const int32_T bp[], uint32_T
  startIndex, uint32_T maxIndex)
{
  uint32_T bpIndex;
  uint32_T iRght;
  uint32_T bpIdx;

  /* Binary Search */
  bpIdx = startIndex;
  bpIndex = 0U;
  iRght = maxIndex;
  while (iRght - bpIndex > 1U) {
    if (u < bp[bpIdx]) {
      iRght = bpIdx;
    } else {
      bpIndex = bpIdx;
    }

    bpIdx = (iRght + bpIndex) >> 1U;
  }

  return bpIndex;
}

static uint8_T look2_is32lu16n8tu8_binlcse(int32_T u0, int32_T u1, const int32_T
  bp0[], const int32_T bp1[], const uint8_T table[], const uint32_T maxIndex[],
  uint32_T stride)
{
  uint8_T y;
  uint16_T frac;
  uint32_T bpIndices[2];
  uint16_T fractions[2];
  uint8_T yL_1d;
  uint8_T yR_0d0;
  uint32_T iRght;
  uint32_T bpIdx;
  uint32_T iLeft;

  /* Column-major Lookup 2-D
     Search method: 'binary'
     Use previous index: 'off'
     Interpolation method: 'Linear point-slope'
     Extrapolation method: 'Clip'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'off'
     Rounding mode: 'simplest'
   */
  /* Prelookup - Index and Fraction
     Index Search method: 'binary'
     Extrapolation method: 'Clip'
     Use previous index: 'off'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'off'
     Rounding mode: 'simplest'
   */
  if (u0 <= bp0[0U]) {
    iLeft = 0U;
    frac = 0U;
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

    frac = (uint16_T)div_nzp_repeat_u32((uint32_T)u0 - bp0[iLeft], (uint32_T)
      bp0[iLeft + 1U] - bp0[iLeft], 8U);
  } else {
    iLeft = maxIndex[0U] - 1U;
    frac = 256U;
  }

  fractions[0U] = frac;
  bpIndices[0U] = iLeft;

  /* Prelookup - Index and Fraction
     Index Search method: 'binary'
     Extrapolation method: 'Clip'
     Use previous index: 'off'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'off'
     Rounding mode: 'simplest'
   */
  if (u1 <= bp1[0U]) {
    iLeft = 0U;
    frac = 0U;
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

    frac = (uint16_T)div_nzp_repeat_u32((uint32_T)u1 - bp1[iLeft], (uint32_T)
      bp1[iLeft + 1U] - bp1[iLeft], 8U);
  } else {
    iLeft = maxIndex[1U] - 1U;
    frac = 256U;
  }

  /* Column-major Interpolation 2-D
     Interpolation method: 'Linear point-slope'
     Use last breakpoint for index at or above upper limit: 'off'
     Rounding mode: 'simplest'
     Overflow mode: 'wrapping'
   */
  bpIdx = iLeft * stride + bpIndices[0U];
  yR_0d0 = table[bpIdx + 1U];
  if (yR_0d0 >= table[bpIdx]) {
    yL_1d = (uint8_T)((uint32_T)(uint8_T)(((uint32_T)(uint8_T)((uint32_T)yR_0d0
      - table[bpIdx]) * fractions[0U]) >> 8) + table[bpIdx]);
  } else {
    yL_1d = (uint8_T)((uint32_T)table[bpIdx] - (uint8_T)(((uint32_T)(uint8_T)
      ((uint32_T)table[bpIdx] - yR_0d0) * fractions[0U]) >> 8));
  }

  bpIdx += stride;
  yR_0d0 = table[bpIdx + 1U];
  if (yR_0d0 >= table[bpIdx]) {
    yR_0d0 = (uint8_T)((uint32_T)(uint8_T)(((uint32_T)(uint8_T)((uint32_T)yR_0d0
      - table[bpIdx]) * fractions[0U]) >> 8) + table[bpIdx]);
  } else {
    yR_0d0 = (uint8_T)((uint32_T)table[bpIdx] - (uint8_T)(((uint32_T)(uint8_T)
      ((uint32_T)table[bpIdx] - yR_0d0) * fractions[0U]) >> 8));
  }

  if (yR_0d0 >= yL_1d) {
    y = (uint8_T)((uint32_T)(uint8_T)(((uint32_T)(uint8_T)((uint32_T)yR_0d0 -
      yL_1d) * frac) >> 8) + yL_1d);
  } else {
    y = (uint8_T)((uint32_T)yL_1d - (uint8_T)(((uint32_T)(uint8_T)((uint32_T)
      yL_1d - yR_0d0) * frac) >> 8));
  }

  return y;
}

static uint16_T look2_is16s32lu32n16tu_stXCSt1i(int16_T u0, int32_T u1, const
  int16_T bp0[], const int32_T bp1[], const uint16_T table[], const uint32_T
  maxIndex[], uint32_T stride)
{
  uint16_T y;
  uint32_T frac;
  uint32_T bpIndices[2];
  uint32_T fractions[2];
  uint16_T yL_1d;
  uint16_T yR_0d0;
  uint32_T bpIdx;
  uint32_T iLeft;

  /* Column-major Lookup 2-D
     Canonical function name: look2_is16s32lu32n16tu16_binlcse
     Search method: 'binary'
     Use previous index: 'off'
     Interpolation method: 'Linear point-slope'
     Extrapolation method: 'Clip'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'off'
     Rounding mode: 'simplest'
   */
  /* Prelookup - Index and Fraction
     Index Search method: 'binary'
     Extrapolation method: 'Clip'
     Use previous index: 'off'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'off'
     Rounding mode: 'simplest'
   */
  if (u0 <= bp0[0U]) {
    iLeft = 0U;
    frac = 0U;
  } else if (u0 < bp0[maxIndex[0U]]) {
    /* Binary Search */
    bpIdx = maxIndex[0U] >> 1U;
    iLeft = 0U;
    frac = maxIndex[0U];
    while (frac - iLeft > 1U) {
      if (u0 < bp0[bpIdx]) {
        frac = bpIdx;
      } else {
        iLeft = bpIdx;
      }

      bpIdx = (frac + iLeft) >> 1U;
    }

    frac = ((uint32_T)(uint16_T)(u0 - bp0[iLeft]) << 16) / (uint16_T)(bp0[iLeft
      + 1U] - bp0[iLeft]);
  } else {
    iLeft = maxIndex[0U] - 1U;
    frac = 65536U;
  }

  fractions[0U] = frac;
  bpIndices[0U] = iLeft;

  /* Prelookup - Index and Fraction
     Index Search method: 'binary'
     Extrapolation method: 'Clip'
     Use previous index: 'off'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'off'
     Rounding mode: 'simplest'
   */
  if (u1 <= bp1[0U]) {
    iLeft = 0U;
    frac = 0U;
  } else if (u1 < bp1[maxIndex[1U]]) {
    /* Binary Search */
    bpIdx = maxIndex[1U] >> 1U;
    iLeft = 0U;
    frac = maxIndex[1U];
    while (frac - iLeft > 1U) {
      if (u1 < bp1[bpIdx]) {
        frac = bpIdx;
      } else {
        iLeft = bpIdx;
      }

      bpIdx = (frac + iLeft) >> 1U;
    }

    frac = div_nzp_repeat_u32((uint32_T)u1 - bp1[iLeft], (uint32_T)bp1[iLeft +
      1U] - bp1[iLeft], 16U);
  } else {
    iLeft = maxIndex[1U] - 1U;
    frac = 65536U;
  }

  /* Column-major Interpolation 2-D
     Interpolation method: 'Linear point-slope'
     Use last breakpoint for index at or above upper limit: 'off'
     Rounding mode: 'simplest'
     Overflow mode: 'wrapping'
   */
  bpIdx = iLeft * stride + bpIndices[0U];
  yR_0d0 = table[bpIdx + 1U];
  if (yR_0d0 >= table[bpIdx]) {
    yL_1d = (uint16_T)((uint32_T)(uint16_T)(((uint16_T)((uint32_T)yR_0d0 -
      table[bpIdx]) * fractions[0U]) >> 16) + table[bpIdx]);
  } else {
    yL_1d = (uint16_T)((uint32_T)table[bpIdx] - (uint16_T)(((uint16_T)((uint32_T)
      table[bpIdx] - yR_0d0) * fractions[0U]) >> 16));
  }

  bpIdx += stride;
  yR_0d0 = table[bpIdx + 1U];
  if (yR_0d0 >= table[bpIdx]) {
    yR_0d0 = (uint16_T)((uint32_T)(uint16_T)(((uint16_T)((uint32_T)yR_0d0 -
      table[bpIdx]) * fractions[0U]) >> 16) + table[bpIdx]);
  } else {
    yR_0d0 = (uint16_T)((uint32_T)table[bpIdx] - (uint16_T)(((uint16_T)
      ((uint32_T)table[bpIdx] - yR_0d0) * fractions[0U]) >> 16));
  }

  if (yR_0d0 >= yL_1d) {
    y = (uint16_T)((uint32_T)(uint16_T)(((uint16_T)((uint32_T)yR_0d0 - yL_1d) *
      frac) >> 16) + yL_1d);
  } else {
    y = (uint16_T)((uint32_T)yL_1d - (uint16_T)(((uint16_T)((uint32_T)yL_1d -
      yR_0d0) * frac) >> 16));
  }

  return y;
}

static uint8_T look2_is32s16lu32tu8_binfcae(int32_T u0, int16_T u1, const
  int32_T bp0[], const int16_T bp1[], const uint8_T table[], const uint32_T
  maxIndex[], uint32_T stride)
{
  uint32_T bpIndices[2];
  uint32_T iRght;
  uint32_T bpIdx;
  uint32_T iLeft;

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

static uint16_T look1_iu32lu32n16tu16_binlcse(uint32_T u0, const uint32_T bp0[],
  const uint16_T table[], uint32_T maxIndex)
{
  uint16_T y;
  uint32_T frac;
  uint16_T yR_0d0;
  uint32_T iRght;
  uint32_T iLeft;

  /* Column-major Lookup 1-D
     Search method: 'binary'
     Use previous index: 'off'
     Interpolation method: 'Linear point-slope'
     Extrapolation method: 'Clip'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'off'
     Rounding mode: 'simplest'
   */
  /* Prelookup - Index and Fraction
     Index Search method: 'binary'
     Extrapolation method: 'Clip'
     Use previous index: 'off'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'off'
     Rounding mode: 'simplest'
   */
  if (u0 <= bp0[0U]) {
    iLeft = 0U;
    frac = 0U;
  } else if (u0 < bp0[maxIndex]) {
    /* Binary Search */
    frac = maxIndex >> 1U;
    iLeft = 0U;
    iRght = maxIndex;
    while (iRght - iLeft > 1U) {
      if (u0 < bp0[frac]) {
        iRght = frac;
      } else {
        iLeft = frac;
      }

      frac = (iRght + iLeft) >> 1U;
    }

    frac = div_nzp_repeat_u32(u0 - bp0[iLeft], bp0[iLeft + 1U] - bp0[iLeft], 16U);
  } else {
    iLeft = maxIndex - 1U;
    frac = 65536U;
  }

  /* Column-major Interpolation 1-D
     Interpolation method: 'Linear point-slope'
     Use last breakpoint for index at or above upper limit: 'off'
     Rounding mode: 'simplest'
     Overflow mode: 'wrapping'
   */
  yR_0d0 = table[iLeft + 1U];
  if (yR_0d0 >= table[iLeft]) {
    y = (uint16_T)((uint32_T)(uint16_T)(((uint16_T)((uint32_T)yR_0d0 -
      table[iLeft]) * frac) >> 16) + table[iLeft]);
  } else {
    y = (uint16_T)((uint32_T)table[iLeft] - (uint16_T)(((uint16_T)((uint32_T)
      table[iLeft] - yR_0d0) * frac) >> 16));
  }

  return y;
}

static uint16_T look1_is32lu32n16tu16_binlcse(int32_T u0, const int32_T bp0[],
  const uint16_T table[], uint32_T maxIndex)
{
  uint16_T y;
  uint32_T frac;
  uint16_T yR_0d0;
  uint32_T iRght;
  uint32_T iLeft;

  /* Column-major Lookup 1-D
     Search method: 'binary'
     Use previous index: 'off'
     Interpolation method: 'Linear point-slope'
     Extrapolation method: 'Clip'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'off'
     Rounding mode: 'simplest'
   */
  /* Prelookup - Index and Fraction
     Index Search method: 'binary'
     Extrapolation method: 'Clip'
     Use previous index: 'off'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'off'
     Rounding mode: 'simplest'
   */
  if (u0 <= bp0[0U]) {
    iLeft = 0U;
    frac = 0U;
  } else if (u0 < bp0[maxIndex]) {
    /* Binary Search */
    frac = maxIndex >> 1U;
    iLeft = 0U;
    iRght = maxIndex;
    while (iRght - iLeft > 1U) {
      if (u0 < bp0[frac]) {
        iRght = frac;
      } else {
        iLeft = frac;
      }

      frac = (iRght + iLeft) >> 1U;
    }

    frac = div_nzp_repeat_u32((uint32_T)u0 - bp0[iLeft], (uint32_T)bp0[iLeft +
      1U] - bp0[iLeft], 16U);
  } else {
    iLeft = maxIndex - 1U;
    frac = 65536U;
  }

  /* Column-major Interpolation 1-D
     Interpolation method: 'Linear point-slope'
     Use last breakpoint for index at or above upper limit: 'off'
     Rounding mode: 'simplest'
     Overflow mode: 'wrapping'
   */
  yR_0d0 = table[iLeft + 1U];
  if (yR_0d0 >= table[iLeft]) {
    y = (uint16_T)((uint32_T)(uint16_T)(((uint16_T)((uint32_T)yR_0d0 -
      table[iLeft]) * frac) >> 16) + table[iLeft]);
  } else {
    y = (uint16_T)((uint32_T)table[iLeft] - (uint16_T)(((uint16_T)((uint32_T)
      table[iLeft] - yR_0d0) * frac) >> 16));
  }

  return y;
}

static uint8_T look1_is16lu16n8tu8_binlcse(int16_T u0, const int16_T bp0[],
  const uint8_T table[], uint32_T maxIndex)
{
  uint8_T y;
  uint16_T frac;
  uint8_T yR_0d0;
  uint32_T iRght;
  uint32_T iLeft;
  uint32_T bpIdx;

  /* Column-major Lookup 1-D
     Search method: 'binary'
     Use previous index: 'off'
     Interpolation method: 'Linear point-slope'
     Extrapolation method: 'Clip'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'off'
     Rounding mode: 'simplest'
   */
  /* Prelookup - Index and Fraction
     Index Search method: 'binary'
     Extrapolation method: 'Clip'
     Use previous index: 'off'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'off'
     Rounding mode: 'simplest'
   */
  if (u0 <= bp0[0U]) {
    iLeft = 0U;
    frac = 0U;
  } else if (u0 < bp0[maxIndex]) {
    /* Binary Search */
    bpIdx = maxIndex >> 1U;
    iLeft = 0U;
    iRght = maxIndex;
    while (iRght - iLeft > 1U) {
      if (u0 < bp0[bpIdx]) {
        iRght = bpIdx;
      } else {
        iLeft = bpIdx;
      }

      bpIdx = (iRght + iLeft) >> 1U;
    }

    frac = (uint16_T)(((uint32_T)(uint16_T)(u0 - bp0[iLeft]) << 8) / (uint16_T)
                      (bp0[iLeft + 1U] - bp0[iLeft]));
  } else {
    iLeft = maxIndex - 1U;
    frac = 256U;
  }

  /* Column-major Interpolation 1-D
     Interpolation method: 'Linear point-slope'
     Use last breakpoint for index at or above upper limit: 'off'
     Rounding mode: 'simplest'
     Overflow mode: 'wrapping'
   */
  yR_0d0 = table[iLeft + 1U];
  if (yR_0d0 >= table[iLeft]) {
    y = (uint8_T)((uint32_T)(uint8_T)(((uint32_T)(uint8_T)((uint32_T)yR_0d0 -
      table[iLeft]) * frac) >> 8) + table[iLeft]);
  } else {
    y = (uint8_T)((uint32_T)table[iLeft] - (uint8_T)(((uint32_T)(uint8_T)
      ((uint32_T)table[iLeft] - yR_0d0) * frac) >> 8));
  }

  return y;
}

static uint32_T look1_is16lu32n31tu32_binlcse(int16_T u0, const int16_T bp0[],
  const uint32_T table[], uint32_T maxIndex)
{
  uint32_T y;
  uint32_T frac;
  uint32_T iRght;
  uint32_T iLeft;

  /* Column-major Lookup 1-D
     Search method: 'binary'
     Use previous index: 'off'
     Interpolation method: 'Linear point-slope'
     Extrapolation method: 'Clip'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'off'
     Rounding mode: 'simplest'
   */
  /* Prelookup - Index and Fraction
     Index Search method: 'binary'
     Extrapolation method: 'Clip'
     Use previous index: 'off'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'off'
     Rounding mode: 'simplest'
   */
  if (u0 <= bp0[0U]) {
    iLeft = 0U;
    frac = 0U;
  } else if (u0 < bp0[maxIndex]) {
    /* Binary Search */
    frac = maxIndex >> 1U;
    iLeft = 0U;
    iRght = maxIndex;
    while (iRght - iLeft > 1U) {
      if (u0 < bp0[frac]) {
        iRght = frac;
      } else {
        iLeft = frac;
      }

      frac = (iRght + iLeft) >> 1U;
    }

    frac = div_nzp_repeat_u32((uint32_T)(uint16_T)(u0 - bp0[iLeft]) << 16,
      (uint16_T)(bp0[iLeft + 1U] - bp0[iLeft]), 15U);
  } else {
    iLeft = maxIndex - 1U;
    frac = 2147483648U;
  }

  /* Column-major Interpolation 1-D
     Interpolation method: 'Linear point-slope'
     Use last breakpoint for index at or above upper limit: 'off'
     Rounding mode: 'simplest'
     Overflow mode: 'wrapping'
   */
  iRght = table[iLeft + 1U];
  if (iRght >= table[iLeft]) {
    y = mul_u32_loSR(frac, iRght - table[iLeft], 31U) + table[iLeft];
  } else {
    y = table[iLeft] - mul_u32_loSR(frac, table[iLeft] - iRght, 31U);
  }

  return y;
}

static int32_T div_s32_sat(int32_T numerator, int32_T denominator)
{
  int32_T quotient;
  uint32_T tempAbsQuotient;
  boolean_T quotientNeedsNegation;
  if (denominator == 0) {
    quotient = numerator >= 0 ? MAX_int32_T : MIN_int32_T;

    /* Divide by zero handler */
  } else {
    quotientNeedsNegation = ((numerator < 0) != (denominator < 0));
    tempAbsQuotient = (numerator < 0 ? ~(uint32_T)numerator + 1U : (uint32_T)
                       numerator) / (denominator < 0 ? ~(uint32_T)denominator +
      1U : (uint32_T)denominator);
    if ((!quotientNeedsNegation) && (tempAbsQuotient >= 2147483647U)) {
      quotient = MAX_int32_T;
    } else if (quotientNeedsNegation && (tempAbsQuotient > 2147483647U)) {
      quotient = MIN_int32_T;
    } else {
      quotient = quotientNeedsNegation ? -(int32_T)tempAbsQuotient : (int32_T)
        tempAbsQuotient;
    }
  }

  return quotient;
}

static int32_T div_nzp_s32_round(int32_T numerator, int32_T denominator)
{
  uint32_T absNumerator;
  uint32_T absDenominator;
  uint32_T tempAbsQuotient;
  absNumerator = numerator < 0 ? ~(uint32_T)numerator + 1U : (uint32_T)numerator;
  absDenominator = denominator < 0 ? ~(uint32_T)denominator + 1U : (uint32_T)
    denominator;
  tempAbsQuotient = absNumerator / absDenominator;
  absNumerator %= absDenominator;
  absNumerator <<= 1U;
  if (absNumerator >= absDenominator) {
    tempAbsQuotient++;
  }

  return (numerator < 0) != (denominator < 0) ? -(int32_T)tempAbsQuotient :
    (int32_T)tempAbsQuotient;
}

static int32_T div_s32_round(int32_T numerator, int32_T denominator)
{
  int32_T quotient;
  uint32_T absNumerator;
  uint32_T absDenominator;
  uint32_T tempAbsQuotient;
  if (denominator == 0) {
    quotient = numerator >= 0 ? MAX_int32_T : MIN_int32_T;

    /* Divide by zero handler */
  } else {
    absNumerator = numerator < 0 ? ~(uint32_T)numerator + 1U : (uint32_T)
      numerator;
    absDenominator = denominator < 0 ? ~(uint32_T)denominator + 1U : (uint32_T)
      denominator;
    tempAbsQuotient = absNumerator / absDenominator;
    absNumerator %= absDenominator;
    absNumerator <<= 1U;
    if (absNumerator >= absDenominator) {
      tempAbsQuotient++;
    }

    quotient = (numerator < 0) != (denominator < 0) ? -(int32_T)tempAbsQuotient :
      (int32_T)tempAbsQuotient;
  }

  return quotient;
}

static void mul_wide_s32(int32_T in0, int32_T in1, uint32_T *ptrOutBitsHi,
  uint32_T *ptrOutBitsLo)
{
  uint32_T absIn0;
  uint32_T absIn1;
  uint32_T in0Lo;
  uint32_T in0Hi;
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

static uint32_T div_u32_round(uint32_T numerator, uint32_T denominator)
{
  uint32_T quotient;
  if (denominator == 0U) {
    quotient = MAX_uint32_T;

    /* Divide by zero handler */
  } else {
    quotient = numerator / denominator;
    numerator %= denominator;
    if (numerator > 2147483647U) {
      quotient++;
    } else {
      numerator <<= 1U;
      if (numerator >= denominator) {
        quotient++;
      }
    }
  }

  return quotient;
}

static uint32_T div_nzp_u32_round(uint32_T numerator, uint32_T denominator)
{
  uint32_T quotient;
  quotient = numerator / denominator;
  numerator %= denominator;
  if (numerator > 2147483647U) {
    quotient++;
  } else {
    numerator <<= 1U;
    if (numerator >= denominator) {
      quotient++;
    }
  }

  return quotient;
}

static void mul_wide_u32(uint32_T in0, uint32_T in1, uint32_T *ptrOutBitsHi,
  uint32_T *ptrOutBitsLo)
{
  uint32_T outBitsLo;
  uint32_T in0Lo;
  uint32_T in0Hi;
  uint32_T in1Lo;
  uint32_T in1Hi;
  uint32_T productHiLo;
  uint32_T productLoHi;
  in0Hi = in0 >> 16U;
  in0Lo = in0 & 65535U;
  in1Hi = in1 >> 16U;
  in1Lo = in1 & 65535U;
  productHiLo = in0Hi * in1Lo;
  productLoHi = in0Lo * in1Hi;
  in0Lo *= in1Lo;
  in1Lo = 0U;
  outBitsLo = (productLoHi << /*MW:OvBitwiseOk*/ 16U) + /*MW:OvCarryOk*/ in0Lo;
  if (outBitsLo < in0Lo) {
    in1Lo = 1U;
  }

  in0Lo = outBitsLo;
  outBitsLo += /*MW:OvCarryOk*/ productHiLo << /*MW:OvBitwiseOk*/ 16U;
  if (outBitsLo < in0Lo) {
    in1Lo++;
  }

  *ptrOutBitsHi = (((productLoHi >> 16U) + (productHiLo >> 16U)) + in0Hi * in1Hi)
    + in1Lo;
  *ptrOutBitsLo = outBitsLo;
}

static uint32_T mul_u32_sat(uint32_T a, uint32_T b)
{
  uint32_T result;
  uint32_T u32_chi;
  mul_wide_u32(a, b, &u32_chi, &result);
  if (u32_chi) {
    result = MAX_uint32_T;
  }

  return result;
}

static int32_T div_nde_s32_floor(int32_T numerator, int32_T denominator)
{
  return (((numerator < 0) != (denominator < 0)) && (numerator % denominator !=
           0) ? -1 : 0) + numerator / denominator;
}

static int32_T div_s32(int32_T numerator, int32_T denominator)
{
  int32_T quotient;
  uint32_T tempAbsQuotient;
  if (denominator == 0) {
    quotient = numerator >= 0 ? MAX_int32_T : MIN_int32_T;

    /* Divide by zero handler */
  } else {
    tempAbsQuotient = (numerator < 0 ? ~(uint32_T)numerator + 1U : (uint32_T)
                       numerator) / (denominator < 0 ? ~(uint32_T)denominator +
      1U : (uint32_T)denominator);
    quotient = (numerator < 0) != (denominator < 0) ? -(int32_T)tempAbsQuotient :
      (int32_T)tempAbsQuotient;
  }

  return quotient;
}

static uint32_T mul_u32_loSR(uint32_T a, uint32_T b, uint32_T aShift)
{
  uint32_T result;
  uint32_T u32_chi;
  mul_wide_u32(a, b, &u32_chi, &result);
  return u32_chi << /*MW:OvBitwiseOk*/ (32U - aShift) | result >> aShift;
}

static uint32_T div_nzp_repeat_u32(uint32_T numerator, uint32_T denominator,
  uint32_T nRepeatSub)
{
  uint32_T quotient;
  uint32_T iRepeatSub;
  boolean_T numeratorExtraBit;
  quotient = numerator / denominator;
  numerator %= denominator;
  for (iRepeatSub = 0U; iRepeatSub < nRepeatSub; iRepeatSub++) {
    numeratorExtraBit = (numerator >= 2147483648U);
    numerator <<= 1U;
    quotient <<= 1U;
    if (numeratorExtraBit || (numerator >= denominator)) {
      quotient++;
      numerator -= denominator;
    }
  }

  return quotient;
}

/*
 * System initialize for function-call system:
 *    '<S17>/Fcn_HLBSOCCalcPackBSOC'
 *    '<S95>/Fcn_HLBSOCCalcPackBSOC'
 */
static void SOC_Fcn_HLBSOCCalcPackBSOC_Init(int16_T *rty_S16_pack_bsoc)
{
  /* SystemInitialize for Chart: '<S22>/CellSOCFusion' */
  *rty_S16_pack_bsoc = 0;
}

/*
 * Output and update for function-call system:
 *    '<S17>/Fcn_HLBSOCCalcPackBSOC'
 *    '<S95>/Fcn_HLBSOCCalcPackBSOC'
 */
static void SOC_Fcn_HLBSOCCalcPackBSOC(int16_T rtu_S16_bsoc_max, int16_T
  rtu_S16_bsoc_min, int16_T *rty_S16_pack_bsoc)
{
  int32_T S32_maxsoc;
  int32_T S32_minsoc;

  /* Chart: '<S22>/CellSOCFusion' */
  if (rtu_S16_bsoc_max >= rtu_S16_bsoc_min) {
    S32_maxsoc = rtu_S16_bsoc_max;
    S32_minsoc = rtu_S16_bsoc_min;
  } else {
    S32_maxsoc = rtu_S16_bsoc_min;
    S32_minsoc = rtu_S16_bsoc_max;
  }

  if (S32_maxsoc - S32_minsoc >= ((uint16_T)DEF_U16_DOD)) {
    *rty_S16_pack_bsoc = 0;
  } else if (S32_maxsoc > ((uint16_T)DEF_U16_DOD)) {
    *rty_S16_pack_bsoc = (int16_T)S32_maxsoc;
  } else if (S32_minsoc < 0) {
    *rty_S16_pack_bsoc = (int16_T)S32_minsoc;
  } else {
    S32_maxsoc = div_s32_sat(((uint16_T)DEF_U16_DOD) * S32_minsoc, (((uint16_T)
      DEF_U16_DOD) - S32_maxsoc) + S32_minsoc);
    if (S32_maxsoc > 32767) {
      S32_maxsoc = 32767;
    } else {
      if (S32_maxsoc < -32768) {
        S32_maxsoc = -32768;
      }
    }

    *rty_S16_pack_bsoc = (int16_T)S32_maxsoc;
  }

  /* End of Chart: '<S22>/CellSOCFusion' */
}

/*
 * Output and update for function-call system:
 *    '<S17>/Fcn_OCVGetBSOC'
 *    '<S95>/Fcn_OCVGetBSOC'
 */
static void SOC_Fcn_OCVGetBSOC(uint16_T rtu_U16_OCV_mV, int16_T
  *rty_S16_BSOC_1e4)
{
  /* Lookup_n-D: '<S23>/OCV_BSOC_LUT' */
  *rty_S16_BSOC_1e4 = look1_iu16lu32n16ts16D_2s4GBl96(rtu_U16_OCV_mV,
    SOC_ConstP.pooled24, SOC_ConstP.pooled17, 21U);
}

/*
 * Output and update for atomic system:
 *    '<S24>/DisChgCapacity02C_LUT'
 *    '<S100>/DisChgCapacity02C_LUT'
 *    '<S120>/DisChgCapacity02C_LUT'
 */
static void SOC_DisChgCapacity02C_LUT(int16_T rtu_S16_CellMinTemp_degc, int32_T *
  rty_S32_CapwithT)
{
  /* Lookup_n-D: '<S27>/DisChgCapacity02C_LUT' */
  *rty_S32_CapwithT = look1_is16lu32n31ts32D_YGWwucq3(rtu_S16_CellMinTemp_degc,
    SOC_ConstP.pooled18, SOC_ConstP.pooled3, 6U);
}

/*
 * Output and update for function-call system:
 *    '<S17>/Fcn_BSOCCalcTsoc'
 *    '<S95>/Fcn_BSOCCalcTsoc'
 */
static void SOC_Fcn_BSOCCalcTsoc(int16_T rtu_S16_pack_bsoc, int16_T
  rtu_S16_temp_min, int16_T *rty_S16_pack_tsoc)
{
  int32_T rtb_S32_CapwithT_p;

  /* Outputs for Atomic SubSystem: '<S24>/DisChgCapacity02C_LUT' */
  SOC_DisChgCapacity02C_LUT(rtu_S16_temp_min, &rtb_S32_CapwithT_p);

  /* End of Outputs for SubSystem: '<S24>/DisChgCapacity02C_LUT' */

  /* Product: '<S25>/Divide' incorporates:
   *  Constant: '<S25>/Constant1'
   *  Constant: '<S25>/Constant2'
   *  Constant: '<S25>/Constant3'
   *  Constant: '<S25>/Constant4'
   *  Constant: '<S25>/Constant5'
   *  Constant: '<S26>/Constant'
   *  Gain: '<S25>/to1e4'
   *  Product: '<S25>/Divide1'
   *  Product: '<S25>/Divide2'
   *  Product: '<S25>/Product1'
   *  Product: '<S25>/Product2'
   *  Sum: '<S25>/Add'
   *  Sum: '<S25>/Add1'
   *  Sum: '<S25>/Sum1'
   *  Sum: '<S25>/Sum2'
   */
  rtb_S32_CapwithT_p = div_s32_round((rtb_S32_CapwithT_p - div_nzp_s32_round
    ((10000 - rtu_S16_pack_bsoc) * 2443, 10000)) * 10000, rtb_S32_CapwithT_p -
    div_nzp_s32_round((10000 - ((uint16_T)DEF_U16_DOD)) * 2443, 10000));

  /* Saturate: '<S25>/Sat_N01to1' */
  if (rtb_S32_CapwithT_p > 10000) {
    rtb_S32_CapwithT_p = 10000;
  } else {
    if (rtb_S32_CapwithT_p < -10000) {
      rtb_S32_CapwithT_p = -10000;
    }
  }

  /* End of Saturate: '<S25>/Sat_N01to1' */

  /* DataTypeConversion: '<S25>/Data Type Conversion' incorporates:
   *  Constant: '<S25>/Constant6'
   *  Constant: '<S25>/Constant7'
   *  Product: '<S25>/Divide3'
   *  Product: '<S25>/Product3'
   */
  *rty_S16_pack_tsoc = (int16_T)div_nzp_s32_round(rtb_S32_CapwithT_p *
    ((uint16_T)DEF_U16_DOD), 10000);
}

/* Output and update for function-call system: '<S43>/Fcn_EDV_LUT' */
static void SOC_Fcn_EDV_LUT(int16_T rtu_S16_pack_tsoc, int32_T
  rtu_S32_cell_current, int16_T rtu_S16_temp_min, uint16_T *rty_U16_CV_Est)
{
  uint32_T frac;
  uint32_T bpIndices[3];
  uint32_T fractions[3];
  int32_T rtu_S32_cell_current_0;

  /* Lookup_n-D: '<S48>/n-D Lookup Table' */
  bpIndices[0U] = plook_u32s16u32n16_binc_s(rtu_S16_pack_tsoc,
    SOC_ConstP.nDLookupTable_bp01Data_o, 26U, &frac);
  fractions[0U] = frac;

  /* Abs: '<S48>/Abs' */
  if (rtu_S32_cell_current < 0) {
    rtu_S32_cell_current_0 = -rtu_S32_cell_current;
  } else {
    rtu_S32_cell_current_0 = rtu_S32_cell_current;
  }

  /* End of Abs: '<S48>/Abs' */

  /* Lookup_n-D: '<S48>/n-D Lookup Table' */
  bpIndices[1U] = plook_u32s32u32n16_binc_s(rtu_S32_cell_current_0,
    SOC_ConstP.pooled9, 3U, &frac);
  fractions[1U] = frac;
  bpIndices[2U] = plook_u32s16u32n16_binc_s(rtu_S16_temp_min,
    SOC_ConstP.pooled21, 4U, &frac);
  fractions[2U] = frac;
  *rty_U16_CV_Est = intrp3d_u16u32u32n16l_se(bpIndices, fractions,
    SOC_ConstP.nDLookupTable_tableData, SOC_ConstP.nDLookupTable_dimSizes);
}

/* Output and update for function-call system: '<S43>/Fcn_Calc_IntgRate' */
static void SOC_Fcn_Calc_IntgRate(uint16_T rtu_U16_cell_v_min, uint16_T
  rtu_U16_CV_Est, int16_T rtu_TEMP, uint8_T *rty_U8_IntgRate_1e1)
{
  /* Lookup_n-D: '<S47>/2-D Lookup Table' incorporates:
   *  DataTypeConversion: '<S47>/Data Type Conversion'
   *  DataTypeConversion: '<S47>/Data Type Conversion1'
   *  DataTypeConversion: '<S47>/Data Type Conversion2'
   *  Sum: '<S47>/Add'
   */
  *rty_U8_IntgRate_1e1 = look2_is32lu16n8tu8_binlcse(rtu_U16_cell_v_min -
    rtu_U16_CV_Est, rtu_TEMP, SOC_ConstP.uDLookupTable_bp01Data,
    SOC_ConstP.uDLookupTable_bp02Data, SOC_ConstP.uDLookupTable_tableData_m,
    SOC_ConstP.uDLookupTable_maxIndex, 12U);
}

/*
 * Output and update for action system:
 *    '<S134>/IfActionSubsystem3'
 *    '<S133>/IfActionSubsystem'
 */
static void SOC_IfActionSubsystem3(int16_T *rty_Speed)
{
  /* SignalConversion: '<S149>/OutportBufferForSpeed' incorporates:
   *  Constant: '<S149>/Constant'
   */
  *rty_Speed = 1;
}

/*
 * Output and update for action system:
 *    '<S134>/IfActionSubsystem'
 *    '<S133>/IfActionSubsystem3'
 */
static void SOC_IfActionSubsystem(int16_T *rty_Speed)
{
  /* SignalConversion: '<S146>/OutportBufferForSpeed' incorporates:
   *  Constant: '<S146>/Constant1'
   */
  *rty_Speed = 1;
}

/*
 * Output and update for action system:
 *    '<S134>/IfActionSubsystem1'
 *    '<S133>/IfActionSubsystem1'
 */
static void SOC_IfActionSubsystem1(int16_T *rty_Speed)
{
  /* SignalConversion: '<S147>/OutportBufferForSpeed' incorporates:
   *  Constant: '<S147>/Constant1'
   */
  *rty_Speed = 2;
}

/* Output and update for function-call system: '<S129>/Fcn_TSOC_dispfollow' */
static void SOC_Fcn_TSOC_dispfollow(uint16_T rtu_U16_PackTSOCDisp, int16_T
  rtu_S16_pack_tsoc, int16_T rtu_S16_BSOCInc, int32_T rtu_S32_cell_current,
  uint8_T rtu_Vxx_IntgRate_1e1, uint16_T *rty_U16_Pack_TSOCDisp,
  DW_Fcn_TSOC_dispfollow_SOC_T *localDW)
{
  int32_T rtb_S32_USOC_disp;
  int16_T rtb_Switch_e;
  int16_T rtb_Divide_bv;
  uint16_T rtb_DataTypeConversion_g;
  int16_T rtb_DataTypeConversion_f;
  uint8_T rtb_Add_o;

  /* If: '<S132>/If' incorporates:
   *  DataTypeConversion: '<S135>/Data Type Conversion'
   *  DataTypeConversion: '<S136>/Data Type Conversion1'
   */
  if ((rtu_S32_cell_current > 0) && (rtu_U16_PackTSOCDisp < rtu_S16_pack_tsoc))
  {
    /* Outputs for IfAction SubSystem: '<S132>/PositiveCurUSOC_dispCatchUSOC1' incorporates:
     *  ActionPort: '<S134>/Action Port'
     */
    /* DataTypeConversion: '<S151>/Data Type Conversion' */
    rtb_DataTypeConversion_f = (int16_T)rtu_U16_PackTSOCDisp;

    /* DataTypeConversion: '<S151>/Data Type Conversion1' incorporates:
     *  Sum: '<S151>/Add'
     */
    rtb_S32_USOC_disp = (int16_T)(rtu_S16_pack_tsoc - rtb_DataTypeConversion_f);

    /* If: '<S134>/If' */
    if (rtu_S32_cell_current < 20) {
      /* Outputs for IfAction SubSystem: '<S134>/IfActionSubsystem3' incorporates:
       *  ActionPort: '<S149>/Action Port'
       */
      SOC_IfActionSubsystem3(&rtb_Switch_e);

      /* End of Outputs for SubSystem: '<S134>/IfActionSubsystem3' */
    } else if (rtb_S32_USOC_disp < 9) {
      /* Outputs for IfAction SubSystem: '<S134>/IfActionSubsystem' incorporates:
       *  ActionPort: '<S146>/Action Port'
       */
      SOC_IfActionSubsystem(&rtb_Switch_e);

      /* End of Outputs for SubSystem: '<S134>/IfActionSubsystem' */
    } else if (rtb_S32_USOC_disp < 50) {
      /* Outputs for IfAction SubSystem: '<S134>/IfActionSubsystem1' incorporates:
       *  ActionPort: '<S147>/Action Port'
       */
      SOC_IfActionSubsystem1(&rtb_Switch_e);

      /* End of Outputs for SubSystem: '<S134>/IfActionSubsystem1' */
    } else {
      /* Outputs for IfAction SubSystem: '<S134>/IfActionSubsystem2' incorporates:
       *  ActionPort: '<S148>/Action Port'
       */
      /* SignalConversion: '<S148>/OutportBufferForSpeed' incorporates:
       *  Constant: '<S148>/Constant1'
       */
      rtb_Switch_e = 5;

      /* End of Outputs for SubSystem: '<S134>/IfActionSubsystem2' */
    }

    /* End of If: '<S134>/If' */

    /* Chart: '<S134>/Sat_9940' */
    rtb_S32_USOC_disp = rtu_S16_BSOCInc * rtb_Switch_e;
    if (rtb_S32_USOC_disp > 32767) {
      rtb_S32_USOC_disp = 32767;
    } else {
      if (rtb_S32_USOC_disp < -32768) {
        rtb_S32_USOC_disp = -32768;
      }
    }

    rtb_S32_USOC_disp += rtb_DataTypeConversion_f;
    if (rtb_S32_USOC_disp > 32767) {
      rtb_S32_USOC_disp = 32767;
    } else {
      if (rtb_S32_USOC_disp < -32768) {
        rtb_S32_USOC_disp = -32768;
      }
    }

    rtb_Switch_e = (int16_T)rtb_S32_USOC_disp;
    if ((int16_T)rtb_S32_USOC_disp >= rtu_S16_pack_tsoc) {
      rtb_Switch_e = rtu_S16_pack_tsoc;
    }

    if ((rtb_DataTypeConversion_f <= 9940) && (rtb_Switch_e > 9940)) {
      rtb_Switch_e = 9940;
    } else {
      if (rtb_DataTypeConversion_f > 9940) {
        rtb_Switch_e = rtb_DataTypeConversion_f;
      }
    }

    /* End of Chart: '<S134>/Sat_9940' */
    /* End of Outputs for SubSystem: '<S132>/PositiveCurUSOC_dispCatchUSOC1' */
  } else if ((rtu_S32_cell_current < 0) && (rtu_U16_PackTSOCDisp >
              rtu_S16_pack_tsoc)) {
    /* Outputs for IfAction SubSystem: '<S132>/NegativeCurUSOC_dispCatchUSOC' incorporates:
     *  ActionPort: '<S133>/Action Port'
     */
    /* DataTypeConversion: '<S144>/Data Type Conversion' */
    rtb_DataTypeConversion_f = (int16_T)rtu_U16_PackTSOCDisp;

    /* Sum: '<S144>/Add' */
    rtb_Switch_e = (int16_T)(rtb_DataTypeConversion_f - rtu_S16_pack_tsoc);

    /* Abs: '<S144>/Abs' */
    if (rtb_Switch_e < 0) {
      rtb_S32_USOC_disp = -rtb_Switch_e;
      if (rtb_S32_USOC_disp > 32767) {
        rtb_S32_USOC_disp = 32767;
      }

      rtb_Switch_e = (int16_T)rtb_S32_USOC_disp;
    }

    /* End of Abs: '<S144>/Abs' */

    /* If: '<S133>/If' incorporates:
     *  DataTypeConversion: '<S144>/Data Type Conversion1'
     */
    if (rtu_S32_cell_current > -20) {
      /* Outputs for IfAction SubSystem: '<S133>/IfActionSubsystem3' incorporates:
       *  ActionPort: '<S142>/Action Port'
       */
      SOC_IfActionSubsystem(&rtb_Switch_e);

      /* End of Outputs for SubSystem: '<S133>/IfActionSubsystem3' */
    } else if (rtb_Switch_e < 9) {
      /* Outputs for IfAction SubSystem: '<S133>/IfActionSubsystem' incorporates:
       *  ActionPort: '<S139>/Action Port'
       */
      SOC_IfActionSubsystem3(&rtb_Switch_e);

      /* End of Outputs for SubSystem: '<S133>/IfActionSubsystem' */
    } else if (rtb_Switch_e < 200) {
      /* Outputs for IfAction SubSystem: '<S133>/IfActionSubsystem1' incorporates:
       *  ActionPort: '<S140>/Action Port'
       */
      SOC_IfActionSubsystem1(&rtb_Switch_e);

      /* End of Outputs for SubSystem: '<S133>/IfActionSubsystem1' */
    } else if (rtb_Switch_e < 400) {
      /* Outputs for IfAction SubSystem: '<S133>/IfActionSubsystem2' incorporates:
       *  ActionPort: '<S141>/Action Port'
       */
      /* SignalConversion: '<S141>/OutportBufferForSpeed' incorporates:
       *  Constant: '<S141>/Constant1'
       */
      rtb_Switch_e = 3;

      /* End of Outputs for SubSystem: '<S133>/IfActionSubsystem2' */
    } else {
      /* Outputs for IfAction SubSystem: '<S133>/IfActionSubsystem4' incorporates:
       *  ActionPort: '<S143>/Action Port'
       */
      /* SignalConversion: '<S143>/OutportBufferForSpeed' incorporates:
       *  Constant: '<S143>/Constant1'
       */
      rtb_Switch_e = 7;

      /* End of Outputs for SubSystem: '<S133>/IfActionSubsystem4' */
    }

    /* End of If: '<S133>/If' */

    /* Product: '<S138>/Divide' */
    rtb_Divide_bv = (int16_T)(rtu_Vxx_IntgRate_1e1 / 10U);

    /* Switch: '<S138>/Switch' incorporates:
     *  RelationalOperator: '<S138>/Relational Operator'
     */
    if (rtb_Switch_e < rtb_Divide_bv) {
      rtb_Switch_e = rtb_Divide_bv;
    }

    /* End of Switch: '<S138>/Switch' */

    /* Sum: '<S138>/Add1' incorporates:
     *  Product: '<S138>/Product'
     */
    rtb_DataTypeConversion_f += (int16_T)(rtu_S16_BSOCInc * rtb_Switch_e);

    /* Switch: '<S138>/Switch2' incorporates:
     *  RelationalOperator: '<S138>/Relational Operator1'
     */
    if (rtb_DataTypeConversion_f <= rtu_S16_pack_tsoc) {
      rtb_DataTypeConversion_f = rtu_S16_pack_tsoc;
    }

    /* End of Switch: '<S138>/Switch2' */

    /* DataTypeConversion: '<S138>/Data Type Conversion' */
    rtb_DataTypeConversion_g = (uint16_T)rtb_DataTypeConversion_f;

    /* Chart: '<S138>/Sat_100' */
    if ((rtu_U16_PackTSOCDisp >= 100) && (rtb_DataTypeConversion_g < 100)) {
      /* DataTypeConversion: '<S138>/Data Type Conversion1' */
      rtb_Switch_e = 100;
    } else {
      /* DataTypeConversion: '<S138>/Data Type Conversion1' */
      rtb_Switch_e = (int16_T)rtb_DataTypeConversion_g;
    }

    /* End of Chart: '<S138>/Sat_100' */
    /* End of Outputs for SubSystem: '<S132>/NegativeCurUSOC_dispCatchUSOC' */
  } else {
    /* Outputs for IfAction SubSystem: '<S132>/USOC_dispWaitUSOC' incorporates:
     *  ActionPort: '<S137>/Action Port'
     */
    /* DataTypeConversion: '<S137>/Data Type Conversion' */
    rtb_DataTypeConversion_f = (int16_T)rtu_U16_PackTSOCDisp;

    /* Abs: '<S153>/Abs' */
    if (rtu_S16_BSOCInc < 0) {
      rtb_Switch_e = (int16_T)-rtu_S16_BSOCInc;
    } else {
      rtb_Switch_e = rtu_S16_BSOCInc;
    }

    /* End of Abs: '<S153>/Abs' */

    /* Sum: '<S153>/Add' incorporates:
     *  Constant: '<S153>/Constant'
     *  RelationalOperator: '<S153>/Relational Operator'
     *  UnitDelay: '<S153>/Unit Delay'
     */
    rtb_Add_o = (uint8_T)((uint32_T)(rtb_Switch_e > 0) +
                          localDW->UnitDelay_DSTATE);

    /* Sum: '<S152>/Add1' incorporates:
     *  Constant: '<S155>/Constant'
     *  Math: '<S153>/Rem'
     *  Product: '<S152>/Product'
     *  RelationalOperator: '<S155>/Compare'
     */
    rtb_S32_USOC_disp = ((uint8_T)(rtb_Add_o % 3) == 0) * rtu_S16_BSOCInc +
      rtb_DataTypeConversion_f;
    if (rtb_S32_USOC_disp > 32767) {
      rtb_S32_USOC_disp = 32767;
    } else {
      if (rtb_S32_USOC_disp < -32768) {
        rtb_S32_USOC_disp = -32768;
      }
    }

    rtb_Switch_e = (int16_T)rtb_S32_USOC_disp;

    /* Chart: '<S152>/Sat_100' incorporates:
     *  Sum: '<S152>/Add1'
     */
    if ((rtb_DataTypeConversion_f >= 100) && ((int16_T)rtb_S32_USOC_disp < 100))
    {
      /* SignalConversion: '<S137>/OutportBufferForUSOC_disp' */
      rtb_Switch_e = 100;
    } else if ((rtb_DataTypeConversion_f <= 9940) && ((int16_T)rtb_S32_USOC_disp
                > 9940)) {
      /* SignalConversion: '<S137>/OutportBufferForUSOC_disp' */
      rtb_Switch_e = 9940;
    } else if (rtb_DataTypeConversion_f > 9940) {
      /* SignalConversion: '<S137>/OutportBufferForUSOC_disp' */
      rtb_Switch_e = rtb_DataTypeConversion_f;
    } else {
      if ((int16_T)rtb_S32_USOC_disp <= 0) {
        /* SignalConversion: '<S137>/OutportBufferForUSOC_disp' */
        rtb_Switch_e = 0;
      }
    }

    /* End of Chart: '<S152>/Sat_100' */

    /* Update for UnitDelay: '<S153>/Unit Delay' */
    localDW->UnitDelay_DSTATE = rtb_Add_o;

    /* End of Outputs for SubSystem: '<S132>/USOC_dispWaitUSOC' */
  }

  /* End of If: '<S132>/If' */

  /* Saturate: '<S132>/Saturation' */
  if (rtb_Switch_e > 10000) {
    *rty_U16_Pack_TSOCDisp = 10000U;
  } else if (rtb_Switch_e < 0) {
    *rty_U16_Pack_TSOCDisp = 0U;
  } else {
    *rty_U16_Pack_TSOCDisp = (uint16_T)rtb_Switch_e;
  }

  /* End of Saturate: '<S132>/Saturation' */
}

/* Function for Chart: '<S15>/BSOCIntegrationCalc' */
static void SOC_enter_internal_Integration(const int32_T *Product)
{
  uint32_T qY;
  int32_T tmp;
  if ((Get_S32_gPackBSOC() < 0) && (*Product < MIN_int32_T - Get_S32_gPackBSOC()))
  {
    tmp = MIN_int32_T;
  } else if ((Get_S32_gPackBSOC() > 0) && (*Product > MAX_int32_T
              - Get_S32_gPackBSOC())) {
    tmp = MAX_int32_T;
  } else {
    tmp = Get_S32_gPackBSOC() + *Product;
  }

  if ((Get_S32_gPackBSOC() <= 99400) && (tmp > 99400)) {
    Set_S32_gPackBSOC(99400);
    SOC_B.Vxx_pack_bsoc_1e5 = Get_S32_gPackBSOC();
  } else {
    if ((Get_S32_gPackBSOC() < 0) && (*Product < MIN_int32_T - Get_S32_gPackBSOC
         ())) {
      tmp = MIN_int32_T;
    } else if ((Get_S32_gPackBSOC() > 0) && (*Product > MAX_int32_T
                - Get_S32_gPackBSOC())) {
      tmp = MAX_int32_T;
    } else {
      tmp = Get_S32_gPackBSOC() + *Product;
    }

    if (tmp < -50000) {
      Set_S32_gPackBSOC(-50000);
      SOC_B.Vxx_pack_bsoc_1e5 = Get_S32_gPackBSOC();

      /*  积分计算的SOC上限为99% */
    } else {
      if ((Get_S32_gPackBSOC() < 0) && (*Product < MIN_int32_T
           - Get_S32_gPackBSOC())) {
        tmp = MIN_int32_T;
      } else if ((Get_S32_gPackBSOC() > 0) && (*Product > MAX_int32_T
                  - Get_S32_gPackBSOC())) {
        tmp = MAX_int32_T;
      } else {
        tmp = Get_S32_gPackBSOC() + *Product;
      }

      if (tmp >= 100000) {
        Set_S32_gPackBSOC(100000);
        SOC_B.Vxx_pack_bsoc_1e5 = Get_S32_gPackBSOC();
      } else {
        if ((Get_S32_gPackBSOC() < 0) && (*Product < MIN_int32_T
             - Get_S32_gPackBSOC())) {
          Set_S32_gPackBSOC(MIN_int32_T);
        } else if ((Get_S32_gPackBSOC() > 0) && (*Product > MAX_int32_T
                    - Get_S32_gPackBSOC())) {
          Set_S32_gPackBSOC(MAX_int32_T);
        } else {
          Set_S32_gPackBSOC(Get_S32_gPackBSOC() + *Product);
        }

        SOC_B.Vxx_pack_bsoc_1e5 = Get_S32_gPackBSOC();
      }
    }
  }

  if (get_Vxx_cell_current() < 0) {
    if (get_Vxx_cell_current() <= MIN_int32_T) {
      tmp = MAX_int32_T;
    } else {
      tmp = -get_Vxx_cell_current();
    }
  } else {
    tmp = get_Vxx_cell_current();
  }

  if (tmp < ((uint16_T)DEF_CELLSMALLCURRENT_LIMIT)) {
    qY = SOC_DW.SmallCurrentCounter_u32 + /*MW:OvSatOk*/ 1U;
    if (qY < SOC_DW.SmallCurrentCounter_u32) {
      qY = MAX_uint32_T;
    }

    SOC_DW.SmallCurrentCounter_u32 = qY;
  } else {
    if (get_Vxx_cell_current() < 0) {
      if (get_Vxx_cell_current() <= MIN_int32_T) {
        tmp = MAX_int32_T;
      } else {
        tmp = -get_Vxx_cell_current();
      }
    } else {
      tmp = get_Vxx_cell_current();
    }

    if (tmp < ((uint16_T)DEF_CELLSMALLCURRENT_LV2_LIMIT)) {
      qY = SOC_DW.SmallCurrentCounter_u32 - /*MW:OvSatOk*/ 100U;
      if (qY > SOC_DW.SmallCurrentCounter_u32) {
        qY = 0U;
      }

      SOC_DW.SmallCurrentCounter_u32 = qY;
    } else {
      SOC_DW.SmallCurrentCounter_u32 = 0U;
    }
  }
}

/* Function for Chart: '<S35>/DataStoreNVM' */
static void SOC_enter_internal_CycleSave(uint8_T *Vsx_NVMStoreFlag)
{
  uint16_T tmp;
  int16_T tmp_0;
  int32_T tmp_1;
  *Vsx_NVMStoreFlag = ((uint8_T)DEF_NO_ACTIVE);
  if (get_Sxx_tsoc_disp() >= SOC_DW.TSOC_disp_Mark_u16) {
    tmp_1 = get_Sxx_tsoc_disp() - SOC_DW.TSOC_disp_Mark_u16;
    if (tmp_1 < 0) {
      tmp_1 = 0;
    }

    tmp = (uint16_T)tmp_1;
  } else {
    tmp_1 = SOC_DW.TSOC_disp_Mark_u16 - get_Sxx_tsoc_disp();
    if (tmp_1 < 0) {
      tmp_1 = 0;
    }

    tmp = (uint16_T)tmp_1;
  }

  if (get_Sxx_pack_bsoc() >= SOC_DW.PackBSOC_Mark_s16) {
    tmp_1 = get_Sxx_pack_bsoc() - SOC_DW.PackBSOC_Mark_s16;
    if (tmp_1 > 32767) {
      tmp_1 = 32767;
    } else {
      if (tmp_1 < -32768) {
        tmp_1 = -32768;
      }
    }

    tmp_0 = (int16_T)tmp_1;
  } else {
    tmp_1 = SOC_DW.PackBSOC_Mark_s16 - get_Sxx_pack_bsoc();
    if (tmp_1 > 32767) {
      tmp_1 = 32767;
    } else {
      if (tmp_1 < -32768) {
        tmp_1 = -32768;
      }
    }

    tmp_0 = (int16_T)tmp_1;
  }

  if ((tmp >= 500) || (tmp_0 > 500)) {
    *Vsx_NVMStoreFlag = ((uint8_T)DEF_ACTIVE);
    SOC_DW.TSOC_disp_Mark_u16 = get_Sxx_tsoc_disp();
    SOC_DW.PackBSOC_Mark_s16 = get_Sxx_pack_bsoc();
  }
}

/* Function for Chart: '<S41>/EDVCorrection' */
static void SOC_enter_internal_EndOfCharge(uint8_T *Vxx_IntgRate_1e1_m, const
  uint16_T *Vxx_Cell_VCalc)
{
  uint16_T cv_before;
  uint8_T rtb_nDLookupTable;
  uint8_T rtb_Switch1_f;
  int32_T Vxx_Cell_OCV;
  int32_T q0;
  uint32_T qY;
  if (SOC_DW.cnt_50s == 500U) {
    SOC_DW.cnt_50s = 0U;
    cv_before = SOC_DW.cv_now;
    SOC_DW.cv_now = *Vxx_Cell_VCalc;
    if (((SOC_DW.cv_now <= cv_before) && (cv_before - SOC_DW.cv_now <= 1)) ||
        ((SOC_DW.cv_now > cv_before) && (SOC_DW.cv_now - cv_before <= 1))) {
      /*  防溢出 */
      if (SOC_DW.cvChgCnt < 12) {
        q0 = SOC_DW.cvChgCnt + 2;
        if (q0 > 255) {
          q0 = 255;
        }

        SOC_DW.cvChgCnt = (uint8_T)q0;
      }

      if ((SOC_DW.cvChgCnt >= 12) && (get_Vxx_cell_current() <= 200)) {
        SOC_DW.cvChgCnt = 0U;
        SOC_DW.OCVend = SOC_DW.cv_now - 14;

        /*  截止电流 0.28A */
      }
    } else {
      if (SOC_DW.cvChgCnt != 0) {
        q0 = SOC_DW.cvChgCnt - 1;
        if (q0 < 0) {
          q0 = 0;
        }

        SOC_DW.cvChgCnt = (uint8_T)q0;
      }
    }
  } else {
    qY = SOC_DW.cnt_50s + /*MW:OvSatOk*/ 1U;
    if (qY < SOC_DW.cnt_50s) {
      qY = MAX_uint32_T;
    }

    SOC_DW.cnt_50s = qY;
  }

  if (SOC_DW.cnt_state <= 3000) {
    q0 = SOC_DW.cnt_state + 1;
    if (q0 > 65535) {
      q0 = 65535;
    }

    SOC_DW.cnt_state = (uint16_T)q0;
  }

  /*  固定充电末期电芯内阻为50毫欧 */
  Vxx_Cell_OCV = *Vxx_Cell_VCalc - mul_s32_sat(get_Vxx_cell_current(), 50) /
    1000;
  if (SOC_DW.OCVend < Vxx_Cell_OCV) {
    SOC_DW.OCVend = Vxx_Cell_OCV;
  }

  if (Vxx_Cell_OCV > 3900) {
    if (SOC_DW.OCVend < -2147479748) {
      q0 = MIN_int32_T;
    } else {
      q0 = SOC_DW.OCVend - 3900;
    }

    q0 = div_s32_sat(mul_s32_sat(Vxx_Cell_OCV - 3900, 291), q0);
    if (q0 > 2147479747) {
      Vxx_Cell_OCV = MAX_int32_T;
    } else {
      Vxx_Cell_OCV = q0 + 3900;
    }
  }

  if ((get_Vxx_pack_tsoc() < 9850) && (((Vxx_Cell_OCV > 4185) &&
        (get_Vxx_cell_current() <= 100)) || ((Vxx_Cell_OCV > 4170) &&
        (get_Vxx_cell_current() <= 60)))) {
    *Vxx_IntgRate_1e1_m = 100U;
  } else if (Vxx_Cell_OCV > 3986) {
    /* Outputs for Function Call SubSystem: '<S43>/EndOfCharge.Fcn_OCV2SOC' */
    /* Lookup_n-D: '<S45>/n-D Lookup Table' */
    cv_before = look1_is32lu32n16tu16_binlcse(Vxx_Cell_OCV,
      SOC_ConstP.nDLookupTable_bp01Data, SOC_ConstP.nDLookupTable_tableData_m,
      10U);

    /* End of Outputs for SubSystem: '<S43>/EndOfCharge.Fcn_OCV2SOC' */
    if (cv_before > 32767) {
      cv_before = 32767U;
    }

    q0 = cv_before - get_Vxx_pack_tsoc();
    if (q0 > 32767) {
      q0 = 32767;
    }

    /* Outputs for Function Call SubSystem: '<S43>/EndOfCharge.Fcn_delta2rate' */
    /* Lookup_n-D: '<S46>/n-D Lookup Table' */
    rtb_nDLookupTable = look1_is16lu16n8tu8_binlcse((int16_T)q0,
      SOC_ConstP.nDLookupTable_bp01Data_f, SOC_ConstP.nDLookupTable_tableData_c,
      2U);

    /* Switch: '<S46>/Switch' incorporates:
     *  Constant: '<S46>/Constant3'
     *  Constant: '<S46>/Constant4'
     *  Product: '<S46>/Divide1'
     *  RelationalOperator: '<S46>/Relational Operator'
     *  RelationalOperator: '<S46>/Relational Operator1'
     *  Sum: '<S46>/Sum2'
     *  Sum: '<S46>/Sum3'
     *  Switch: '<S46>/Switch1'
     */
    if (rtb_nDLookupTable <= 10) {
      *Vxx_IntgRate_1e1_m = rtb_nDLookupTable;
    } else {
      if (SOC_DW.cnt_state >= 3000) {
        /* Saturate: '<S46>/Saturation1' incorporates:
         *  Switch: '<S46>/Switch1'
         */
        if (get_Vxx_cell_current() > 3000) {
          q0 = 3000;
        } else if (get_Vxx_cell_current() < 500) {
          q0 = 500;
        } else {
          q0 = get_Vxx_cell_current();
        }

        /* End of Saturate: '<S46>/Saturation1' */

        /* Switch: '<S46>/Switch1' incorporates:
         *  Constant: '<S46>/Constant'
         *  Constant: '<S46>/Constant2'
         *  DataTypeConversion: '<S46>/Data Type Conversion'
         *  Product: '<S46>/Divide'
         *  Sum: '<S46>/Sum'
         *  Sum: '<S46>/Sum1'
         */
        rtb_Switch1_f = (uint8_T)(div_nde_s32_floor(q0 - 500, 625) + 1);
      } else {
        /* Switch: '<S46>/Switch1' incorporates:
         *  Constant: '<S46>/Constant5'
         */
        rtb_Switch1_f = 5U;
      }

      *Vxx_IntgRate_1e1_m = (uint8_T)((uint8_T)(rtb_Switch1_f == 0U ?
        MAX_uint32_T : (uint32_T)(rtb_nDLookupTable - 10) / rtb_Switch1_f) + 10U);
    }

    /* End of Switch: '<S46>/Switch' */
    /* End of Outputs for SubSystem: '<S43>/EndOfCharge.Fcn_delta2rate' */
  } else {
    *Vxx_IntgRate_1e1_m = 10U;
  }
}

/* Function for Chart: '<S49>/FCCCalc' */
static void SOC_Fcn_CalcFullDischgCap(uint32_T U32_FCC_PackHisChgCap, uint32_T
  U32_FCC_PackHisDisChgCap, uint32_T U32_PackHisChgCap, uint32_T
  U32_PackHisDisChgCap, uint32_T *U32_FCC, uint8_T *U8_FCC_Update_Flag)
{
  uint32_T DeltaDisChgCap_u32;
  uint32_T rtb_Product2;
  uint32_T qY;
  if ((U32_PackHisChgCap >= U32_FCC_PackHisChgCap) && (U32_PackHisDisChgCap >
       U32_FCC_PackHisDisChgCap)) {
    DeltaDisChgCap_u32 = U32_PackHisDisChgCap - /*MW:OvSatOk*/
      U32_FCC_PackHisDisChgCap;
    if (DeltaDisChgCap_u32 > U32_PackHisDisChgCap) {
      DeltaDisChgCap_u32 = 0U;
    }

    qY = U32_PackHisChgCap - /*MW:OvSatOk*/ U32_FCC_PackHisChgCap;
    if (qY > U32_PackHisChgCap) {
      qY = 0U;
    }

    /* Inport: '<Root>/Vxx_temp_min' incorporates:
     *  Constant: '<S49>/Constant'
     */
    if ((DeltaDisChgCap_u32 > qY) && (Get_Vxx_temp_min() > 30)) {
      /* Outputs for Function Call SubSystem: '<S51>/Fcn_T25FCCCalc' */
      /* Product: '<S52>/Product2' incorporates:
       *  Constant: '<S52>/Constant2'
       *  Constant: '<S53>/Constant'
       */
      rtb_Product2 = 2443U * ((uint8_T)DEF_CELL_NUM_PARALLEL);

      /* End of Outputs for SubSystem: '<S51>/Fcn_T25FCCCalc' */
      qY = DeltaDisChgCap_u32 - /*MW:OvSatOk*/ qY;
      if (qY > DeltaDisChgCap_u32) {
        qY = 0U;
      }

      /* Outputs for Function Call SubSystem: '<S51>/Fcn_T25FCCCalc' */
      /* Outputs for Atomic SubSystem: '<S52>/DisChgCapacity02C_LUT' */
      /* Product: '<S52>/Divide' incorporates:
       *  Constant: '<S52>/Constant3'
       *  Lookup_n-D: '<S54>/DisChgCapacity02C_LUT'
       *  Product: '<S52>/Product'
       *  Product: '<S52>/Product3'
       */
      DeltaDisChgCap_u32 = div_u32_round(rtb_Product2 * qY, mul_u32_sat
        (look1_is16lu32n31tu32_binlcse(Get_Vxx_temp_min(), SOC_ConstP.pooled18,
        SOC_ConstP.DisChgCapacity02C_LUT_tableData, 6U), ((uint8_T)
        DEF_CELL_NUM_PARALLEL)));

      /* End of Outputs for SubSystem: '<S52>/DisChgCapacity02C_LUT' */

      /* Product: '<S52>/Product1' */
      *U32_FCC = rtb_Product2 << 1;

      /* Switch: '<S55>/Switch2' incorporates:
       *  RelationalOperator: '<S55>/LowerRelop1'
       */
      if (DeltaDisChgCap_u32 <= *U32_FCC) {
        /* Product: '<S52>/Divide1' incorporates:
         *  Constant: '<S52>/Constant1'
         */
        rtb_Product2 = div_nzp_u32_round(rtb_Product2, 5U);

        /* Switch: '<S55>/Switch' incorporates:
         *  RelationalOperator: '<S55>/UpperRelop'
         */
        if (DeltaDisChgCap_u32 < rtb_Product2) {
          *U32_FCC = rtb_Product2;
        } else {
          *U32_FCC = DeltaDisChgCap_u32;
        }

        /* End of Switch: '<S55>/Switch' */
      }

      /* End of Switch: '<S55>/Switch2' */
      /* End of Outputs for SubSystem: '<S51>/Fcn_T25FCCCalc' */
      *U8_FCC_Update_Flag = ((uint8_T)DEF_ACTIVE);
    } else {
      *U32_FCC = ((uint32_T)DEF_U32_INVALIDVALUE) - /*MW:OvSatOk*/ 10U;
      if (*U32_FCC > ((uint32_T)DEF_U32_INVALIDVALUE)) {
        *U32_FCC = 0U;
      }

      *U8_FCC_Update_Flag = ((uint8_T)DEF_NO_ACTIVE);
    }

    /* End of Inport: '<Root>/Vxx_temp_min' */
  } else {
    *U32_FCC = ((uint32_T)DEF_U32_INVALIDVALUE) - /*MW:OvSatOk*/ 20U;
    if (*U32_FCC > ((uint32_T)DEF_U32_INVALIDVALUE)) {
      *U32_FCC = 0U;
    }

    *U8_FCC_Update_Flag = ((uint8_T)DEF_NO_ACTIVE);
  }
}

/* Function for Chart: '<S127>/TSOCDispCalc' */
static void SOC_clearCorrectCnt(void)
{
  int32_T tmp;
  if (get_Vxx_cell_current() < 0) {
    if (get_Vxx_cell_current() <= MIN_int32_T) {
      tmp = MAX_int32_T;
    } else {
      tmp = -get_Vxx_cell_current();
    }
  } else {
    tmp = get_Vxx_cell_current();
  }

  if (tmp > 200) {
    SOC_DW.correctTimeCnt = 0U;
  }
}

/* Model step function */
void Fcn_BSOCCalcTask_100ms_2(void)
{
  int16_T HBSOC_1e4_s16;
  int32_T rtb_Switch_j;
  int16_T S16_BSOC_1e4_a;
  int16_T S16_PackSOC_p;
  int32_T rtb_Switch_p;

  /* RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_BSOCCalcTask_100ms_2_at_outport_1' incorporates:
   *  SubSystem: '<Root>/BSOCCalc_100ms'
   */
  Set_Vsx_gBSOCCalcStartFlag(1U);

  /* Chart: '<S1>/Schedule' incorporates:
   *  SubSystem: '<S1>/BSOCCalc'
   */
  /* Delay: '<S16>/Delay' */
  if (SOC_DW.icLoad_b != 0) {
    SOC_DW.Delay_DSTATE_j = get_Vxx_IntgBSOC();
  }

  /* Sum: '<S16>/Add' incorporates:
   *  Delay: '<S16>/Delay'
   */
  rtb_Switch_j = get_Vxx_IntgBSOC() - SOC_DW.Delay_DSTATE_j;

  /* Abs: '<S16>/Abs' */
  if (rtb_Switch_j < 0) {
    rtb_Switch_p = -rtb_Switch_j;
  } else {
    rtb_Switch_p = rtb_Switch_j;
  }

  /* End of Abs: '<S16>/Abs' */

  /* Switch: '<S16>/Switch' incorporates:
   *  Constant: '<S16>/Constant'
   *  Constant: '<S20>/Constant'
   *  RelationalOperator: '<S20>/Compare'
   */
  if (rtb_Switch_p >= 50) {
    rtb_Switch_j = 0;
  }

  /* End of Switch: '<S16>/Switch' */

  /* Product: '<S16>/Product' */
  rtb_Switch_j *= SOC_B.Switch_j;

  /* Chart: '<S15>/BSOCIntegrationCalc' incorporates:
   *  Gain: '<S18>/Gain'
   *  Inport: '<Root>/Vsx_FullChargeFlag'
   *  Inport: '<Root>/Vxx_SmallCurrentRelaxTime'
   *  Inport: '<Root>/Vxx_cell_v_max'
   *  Inport: '<Root>/Vxx_cell_v_min'
   *  Inport: '<Root>/Vxx_temp_min'
   */
  if (SOC_DW.temporalCounter_i1_jw < 31U) {
    SOC_DW.temporalCounter_i1_jw++;
  }

  if (SOC_DW.is_active_c42_SOC == 0U) {
    SOC_DW.is_active_c42_SOC = 1U;
    SOC_DW.is_c42_SOC = SOC_IN_Init;
    Set_S32_gPackBSOC(10 * get_Vxx_pack_bsoc_wkup());
    SOC_B.Vxx_pack_bsoc_1e5 = Get_S32_gPackBSOC();
    SOC_B.Vsx_BSOCCorrectionFlag = ((uint8_T)DEF_NO_ACTIVE);
    SOC_B.Vxx_Corrected_tsoc = 65534U;
  } else {
    switch (SOC_DW.is_c42_SOC) {
     case SOC_IN_Correct:
      if (Get_Vsx_FullChargeFlag() == ((uint8_T)DEF_NO_ACTIVE)) {
        SOC_DW.is_c42_SOC = SOC_IN_Integration;
        SOC_DW.SmallCurrentCounter_u32 = 0U;
        SOC_B.Vsx_BSOCCorrectionFlag = ((uint8_T)DEF_NO_ACTIVE);
        SOC_B.Vxx_Corrected_tsoc = 65534U;
        SOC_enter_internal_Integration(&rtb_Switch_j);
      }
      break;

     case SOC_IN_Init:
      SOC_DW.is_c42_SOC = SOC_IN_Integration;
      SOC_DW.SmallCurrentCounter_u32 = 0U;
      SOC_B.Vsx_BSOCCorrectionFlag = ((uint8_T)DEF_NO_ACTIVE);
      SOC_B.Vxx_Corrected_tsoc = 65534U;
      SOC_enter_internal_Integration(&rtb_Switch_j);
      break;

     case SOC_IN_Integration:
      SOC_B.Vsx_BSOCCorrectionFlag = ((uint8_T)DEF_NO_ACTIVE);
      if (Get_Vsx_FullChargeFlag() == ((uint8_T)DEF_ACTIVE)) {
        SOC_DW.is_c42_SOC = SOC_IN_Correct;
        SOC_DW.SmallCurrentCounter_u32 = 0U;
        Set_S32_gPackBSOC(100000);
        SOC_B.Vxx_pack_bsoc_1e5 = Get_S32_gPackBSOC();
      } else if ((SOC_DW.SmallCurrentCounter_u32 >= 36000U) ||
                 (Get_Vxx_SmallCurrentRelaxTime() >= 3600U)) {
        SOC_DW.is_c42_SOC = SOC_IN_SmallCurrentCorrection;
        SOC_DW.temporalCounter_i1_jw = 0U;
        SOC_DW.SmallCurrentCounter_u32 = 0U;

        /* Outputs for Function Call SubSystem: '<S17>/Fcn_OCVGetBSOC' */
        SOC_Fcn_OCVGetBSOC(Get_Vxx_cell_v_max(), &S16_BSOC_1e4_a);

        /* End of Outputs for SubSystem: '<S17>/Fcn_OCVGetBSOC' */
        HBSOC_1e4_s16 = S16_BSOC_1e4_a;

        /* Outputs for Function Call SubSystem: '<S17>/Fcn_OCVGetBSOC' */
        SOC_Fcn_OCVGetBSOC(Get_Vxx_cell_v_min(), &S16_BSOC_1e4_a);

        /* End of Outputs for SubSystem: '<S17>/Fcn_OCVGetBSOC' */

        /* Outputs for Function Call SubSystem: '<S17>/Fcn_HLBSOCCalcPackBSOC' */
        SOC_Fcn_HLBSOCCalcPackBSOC(HBSOC_1e4_s16, S16_BSOC_1e4_a, &S16_PackSOC_p);

        /* End of Outputs for SubSystem: '<S17>/Fcn_HLBSOCCalcPackBSOC' */
        Set_S32_gPackBSOC(S16_PackSOC_p * 10);
        SOC_B.Vxx_pack_bsoc_1e5 = Get_S32_gPackBSOC();
        SOC_B.Vsx_BSOCCorrectionFlag = ((uint8_T)DEF_ACTIVE);

        /* Outputs for Function Call SubSystem: '<S17>/Fcn_BSOCCalcTsoc' */
        SOC_Fcn_BSOCCalcTsoc(S16_PackSOC_p, Get_Vxx_temp_min(), &S16_BSOC_1e4_a);

        /* End of Outputs for SubSystem: '<S17>/Fcn_BSOCCalcTsoc' */
        if (S16_BSOC_1e4_a < 0) {
          S16_BSOC_1e4_a = 0;
        }

        SOC_B.Vxx_Corrected_tsoc = (uint16_T)S16_BSOC_1e4_a;
      } else {
        SOC_enter_internal_Integration(&rtb_Switch_j);
      }
      break;

     default:
      /* case IN_SmallCurrentCorrection: */
      SOC_B.Vsx_BSOCCorrectionFlag = ((uint8_T)DEF_ACTIVE);
      if (SOC_DW.temporalCounter_i1_jw >= 20) {
        SOC_DW.is_c42_SOC = SOC_IN_Integration;
        SOC_DW.SmallCurrentCounter_u32 = 0U;
        SOC_B.Vsx_BSOCCorrectionFlag = ((uint8_T)DEF_NO_ACTIVE);
        SOC_B.Vxx_Corrected_tsoc = 65534U;
        SOC_enter_internal_Integration(&rtb_Switch_j);
      }
      break;
    }
  }

  /* End of Chart: '<S15>/BSOCIntegrationCalc' */

  /* Update for Delay: '<S16>/Delay' */
  SOC_DW.icLoad_b = 0U;
  SOC_DW.Delay_DSTATE_j = get_Vxx_IntgBSOC();
  Set_Vsx_gBSOCCalcStartFlag(0U);

  /* Chart: '<S1>/Schedule' incorporates:
   *  SubSystem: '<S1>/BSOCCalc'
   */
  /* Product: '<S19>/Divide' */
  S16_BSOC_1e4_a = (int16_T)div_nzp_s32_round(SOC_B.Vxx_pack_bsoc_1e5, 10);

  /* Saturate: '<S19>/Saturation' */
  if (S16_BSOC_1e4_a > 10000) {
    /* SignalConversion: '<S1>/TmpBlkForSigObjICAtBSOCCalcOutport1' */
    Set_Sxx_pack_bsoc(10000);
  } else if (S16_BSOC_1e4_a < -5000) {
    /* SignalConversion: '<S1>/TmpBlkForSigObjICAtBSOCCalcOutport1' */
    Set_Sxx_pack_bsoc(-5000);
  } else {
    /* SignalConversion: '<S1>/TmpBlkForSigObjICAtBSOCCalcOutport1' */
    Set_Sxx_pack_bsoc(S16_BSOC_1e4_a);
  }

  /* End of Saturate: '<S19>/Saturation' */

  /* SignalConversion: '<S1>/TmpBlkForSigObjICAtBSOCCalcOutport3' incorporates:
   *  SignalConversion: '<S1>/TmpBlkForSigObjICAtBSOCCalcOutport4'
   */
  Set_Vsx_BSOCCorrectionFlag(SOC_B.Vsx_BSOCCorrectionFlag);

  /* End of Outputs for RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_BSOCCalcTask_100ms_2_at_outport_1' */
}

/* Model step function */
void Fcn_BSOC_IntgTask_10ms(void)
{
  int32_T rtb_S32_PackCurrent_mA;
  int32_T rtb_Gain;
  int32_T rtb_temp;
  boolean_T rtb_Compare_pj;
  uint32_T rtb_Add_k;
  int32_T rtb_temp_ff;
  boolean_T rtb_Compare_l;
  int32_T rtb_Compare_b;
  uint16_T tmp;

  /* RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_BSOC_IntgTask_10ms_at_outport_1' incorporates:
   *  SubSystem: '<Root>/Integration_10ms'
   */
  Set_Vsx_gBSOCIntgStartFlag(0U);

  /* Chart: '<S7>/Schedule' incorporates:
   *  SubSystem: '<S7>/Ah_Integration'
   */
  /* Abs: '<S72>/Abs' incorporates:
   *  Inport: '<Root>/Vxx_pack_current'
   */
  if (Get_Vxx_pack_current() < 0) {
    rtb_Gain = -Get_Vxx_pack_current();
  } else {
    rtb_Gain = Get_Vxx_pack_current();
  }

  /* End of Abs: '<S72>/Abs' */

  /* Switch: '<S72>/Switch' incorporates:
   *  Constant: '<S72>/Constant'
   *  Constant: '<S72>/Constant2'
   *  Inport: '<Root>/Vxx_pack_current'
   *  RelationalOperator: '<S72>/Relational Operator'
   */
  if (rtb_Gain >= 500000) {
    rtb_S32_PackCurrent_mA = 0;
  } else {
    rtb_S32_PackCurrent_mA = Get_Vxx_pack_current();
  }

  /* End of Switch: '<S72>/Switch' */

  /* Sum: '<S76>/Add' incorporates:
   *  Constant: '<S70>/Constant1'
   *  Delay: '<S76>/Delay'
   *  Product: '<S76>/Product'
   */
  rtb_temp = ((uint16_T)DEF_AH_INTEGRATION_STEPTIME) * rtb_S32_PackCurrent_mA +
    SOC_DW.Delay_DSTATE_b;

  /* Logic: '<S76>/Logical Operator' incorporates:
   *  Constant: '<S79>/Constant'
   *  Constant: '<S80>/Constant'
   *  RelationalOperator: '<S79>/Compare'
   *  RelationalOperator: '<S80>/Compare'
   */
  rtb_Compare_pj = ((rtb_temp <= -3600000) || (rtb_temp >= 3600000));

  /* Switch: '<S75>/Switch' incorporates:
   *  Constant: '<S75>/Constant'
   *  Delay: '<S75>/Delay'
   *  Delay: '<S75>/Delay1'
   */
  if (SOC_DW.Delay_DSTATE_a) {
    rtb_Gain = 0;
  } else {
    rtb_Gain = SOC_DW.Delay1_DSTATE;
  }

  /* End of Switch: '<S75>/Switch' */

  /* Switch: '<S76>/Switch' incorporates:
   *  Constant: '<S76>/Constant'
   *  Constant: '<S76>/Constant1'
   *  Product: '<S76>/Divide'
   */
  if (rtb_Compare_pj) {
    rtb_Compare_b = rtb_temp / 3600000;
  } else {
    rtb_Compare_b = 0;
  }

  /* End of Switch: '<S76>/Switch' */

  /* Sum: '<S75>/Add' */
  rtb_Gain += rtb_Compare_b;

  /* Saturate: '<S74>/Saturation' */
  if (get_Vxx_pack_soh() > 10000) {
    tmp = 10000U;
  } else if (get_Vxx_pack_soh() < 3000) {
    tmp = 3000U;
  } else {
    tmp = get_Vxx_pack_soh();
  }

  /* End of Saturate: '<S74>/Saturation' */

  /* DataTypeConversion: '<S74>/Data Type Conversion' incorporates:
   *  Constant: '<S74>/Constant'
   *  Constant: '<S74>/Constant2'
   *  Constant: '<S74>/DisChgCapacity_T25R02'
   *  Product: '<S74>/Divide'
   *  Product: '<S74>/Divide1'
   *  Product: '<S74>/Product1'
   *  Product: '<S74>/Product2'
   *  Product: '<S74>/Product3'
   */
  Set_Vxx_IntgBSOC(div_s32_round(rtb_Gain * 10000, div_nzp_s32_round(2443 * tmp *
    ((uint8_T)DEF_CELL_NUM_PARALLEL), 10000)));

  /* Switch: '<S76>/Switch1' */
  if (rtb_Compare_pj) {
    /* Update for Delay: '<S76>/Delay' incorporates:
     *  Math: '<S76>/Math Function'
     */
    SOC_DW.Delay_DSTATE_b = rtb_temp - 3600000 * div_s32(rtb_temp, 3600000);
  } else {
    /* Update for Delay: '<S76>/Delay' */
    SOC_DW.Delay_DSTATE_b = rtb_temp;
  }

  /* End of Switch: '<S76>/Switch1' */

  /* Switch: '<S71>/Switch' incorporates:
   *  Constant: '<S71>/Constant2'
   */
  if (rtb_S32_PackCurrent_mA >= 0) {
    rtb_Compare_b = rtb_S32_PackCurrent_mA;
  } else {
    rtb_Compare_b = 0;
  }

  /* End of Switch: '<S71>/Switch' */

  /* Sum: '<S83>/Add' incorporates:
   *  Constant: '<S71>/Constant1'
   *  Delay: '<S83>/Delay'
   *  Product: '<S83>/Product'
   */
  rtb_temp = ((uint16_T)DEF_AH_INTEGRATION_STEPTIME) * rtb_Compare_b +
    SOC_DW.Delay_DSTATE_p;

  /* RelationalOperator: '<S87>/Compare' incorporates:
   *  Constant: '<S87>/Constant'
   */
  rtb_Compare_pj = (rtb_temp >= 3600000);

  /* Switch: '<S71>/Switch1' incorporates:
   *  Constant: '<S71>/Constant9'
   */
  if (rtb_S32_PackCurrent_mA >= 0) {
    rtb_Compare_b = 0;
  } else {
    rtb_Compare_b = rtb_S32_PackCurrent_mA;
  }

  /* End of Switch: '<S71>/Switch1' */

  /* Sum: '<S84>/Add' incorporates:
   *  Constant: '<S71>/Constant5'
   *  Delay: '<S84>/Delay'
   *  Gain: '<S71>/Gain'
   *  Product: '<S84>/Product'
   */
  rtb_temp_ff = ((uint16_T)DEF_AH_INTEGRATION_STEPTIME) * -rtb_Compare_b +
    SOC_DW.Delay_DSTATE_o;

  /* RelationalOperator: '<S88>/Compare' incorporates:
   *  Constant: '<S88>/Constant'
   */
  rtb_Compare_l = (rtb_temp_ff >= 3600000);

  /* Switch: '<S83>/Switch' incorporates:
   *  Constant: '<S83>/Constant'
   *  Constant: '<S83>/Constant1'
   *  Product: '<S83>/Divide'
   */
  if (rtb_Compare_pj) {
    rtb_Compare_b = rtb_temp / 3600000;
  } else {
    rtb_Compare_b = 0;
  }

  /* End of Switch: '<S83>/Switch' */

  /* Sum: '<S81>/Add' incorporates:
   *  DataTypeConversion: '<S71>/Data Type Conversion'
   *  Delay: '<S81>/Delay1'
   */
  rtb_Add_k = rtb_Compare_b + SOC_DW.Delay1_DSTATE_d;

  /* Switch: '<S81>/Switch' incorporates:
   *  Constant: '<S81>/Constant'
   *  Constant: '<S85>/Constant'
   *  RelationalOperator: '<S85>/Compare'
   */
  if (rtb_Add_k >= 4294967293U) {
    Set_Vxx_PackChgIntgCap(0U);
  } else {
    Set_Vxx_PackChgIntgCap(rtb_Add_k);
  }

  /* End of Switch: '<S81>/Switch' */

  /* Switch: '<S84>/Switch' incorporates:
   *  Constant: '<S84>/Constant'
   *  Constant: '<S84>/Constant1'
   *  Product: '<S84>/Divide'
   */
  if (rtb_Compare_l) {
    rtb_Compare_b = rtb_temp_ff / 3600000;
  } else {
    rtb_Compare_b = 0;
  }

  /* End of Switch: '<S84>/Switch' */

  /* Sum: '<S82>/Add' incorporates:
   *  DataTypeConversion: '<S71>/Data Type Conversion1'
   *  Delay: '<S82>/Delay1'
   */
  rtb_Add_k = rtb_Compare_b + SOC_DW.Delay1_DSTATE_dy;

  /* Switch: '<S82>/Switch' incorporates:
   *  Constant: '<S82>/Constant'
   *  Constant: '<S86>/Constant'
   *  RelationalOperator: '<S86>/Compare'
   */
  if (rtb_Add_k >= 4294967293U) {
    Set_Vxx_PackDisChgIntgCap(0U);
  } else {
    Set_Vxx_PackDisChgIntgCap(rtb_Add_k);
  }

  /* End of Switch: '<S82>/Switch' */

  /* Switch: '<S83>/Switch1' */
  if (rtb_Compare_pj) {
    /* Update for Delay: '<S83>/Delay' incorporates:
     *  Math: '<S83>/Math Function'
     */
    SOC_DW.Delay_DSTATE_p = rtb_temp - 3600000 * div_s32(rtb_temp, 3600000);
  } else {
    /* Update for Delay: '<S83>/Delay' */
    SOC_DW.Delay_DSTATE_p = rtb_temp;
  }

  /* End of Switch: '<S83>/Switch1' */

  /* Switch: '<S84>/Switch1' */
  if (rtb_Compare_l) {
    /* Update for Delay: '<S84>/Delay' incorporates:
     *  Math: '<S84>/Math Function'
     */
    SOC_DW.Delay_DSTATE_o = rtb_temp_ff - 3600000 * div_s32(rtb_temp_ff, 3600000);
  } else {
    /* Update for Delay: '<S84>/Delay' */
    SOC_DW.Delay_DSTATE_o = rtb_temp_ff;
  }

  /* End of Switch: '<S84>/Switch1' */

  /* Product: '<S73>/Divide1' incorporates:
   *  Constant: '<S73>/Constant1'
   */
  Set_Vxx_cell_current(div_s32_round(rtb_S32_PackCurrent_mA, ((uint8_T)
    DEF_CELL_NUM_PARALLEL)));

  /* Update for Delay: '<S75>/Delay' incorporates:
   *  Constant: '<S77>/Constant'
   *  Constant: '<S78>/Constant'
   *  Logic: '<S75>/Logical Operator'
   *  RelationalOperator: '<S77>/Compare'
   *  RelationalOperator: '<S78>/Compare'
   */
  SOC_DW.Delay_DSTATE_a = ((rtb_Gain > 150000) || (rtb_Gain < -150000));

  /* Update for Delay: '<S75>/Delay1' */
  SOC_DW.Delay1_DSTATE = rtb_Gain;

  /* Update for Delay: '<S81>/Delay1' */
  SOC_DW.Delay1_DSTATE_d = get_Vxx_PackChgIntgCap();

  /* Update for Delay: '<S82>/Delay1' */
  SOC_DW.Delay1_DSTATE_dy = get_Vxx_PackDisChgIntgCap();
  Set_Vsx_gBSOCIntgStartFlag(1U);

  /* End of Outputs for RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_BSOC_IntgTask_10ms_at_outport_1' */
}

/* Model step function */
void Fcn_CycNumCalcTask_100ms_6(void)
{
  int32_T rtb_Abs_o;
  uint32_T qY;

  /* RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_CycNumCalcTask_100ms_1_at_outport_1' incorporates:
   *  SubSystem: '<Root>/CycNumCalc_100ms1'
   */
  Set_Vsx_gCycNumCalcStartFlag(1U);

  /* Chart: '<S2>/Schedule' incorporates:
   *  SubSystem: '<S2>/CycNumCalc'
   */
  /* Delay: '<S33>/Delay' */
  if (SOC_DW.icLoad_a != 0) {
    SOC_DW.Delay_DSTATE_m = get_Vxx_tsoc_disp_wkup();
  }

  /* Sum: '<S33>/Add' incorporates:
   *  DataTypeConversion: '<S33>/Data Type Conversion'
   *  Delay: '<S33>/Delay'
   */
  rtb_Abs_o = get_Sxx_tsoc_disp() - SOC_DW.Delay_DSTATE_m;

  /* Abs: '<S33>/Abs' */
  if (rtb_Abs_o < 0) {
    rtb_Abs_o = -rtb_Abs_o;
  }

  /* End of Abs: '<S33>/Abs' */

  /* Switch: '<S33>/Switch' incorporates:
   *  Constant: '<S33>/Constant'
   *  Constant: '<S34>/Constant'
   *  RelationalOperator: '<S34>/Compare'
   */
  if (rtb_Abs_o >= 500) {
    rtb_Abs_o = 0;
  }

  /* End of Switch: '<S33>/Switch' */

  /* Chart: '<S31>/CycNumCalc' */
  if (SOC_DW.is_active_c7_SOC == 0U) {
    SOC_DW.is_active_c7_SOC = 1U;
    SOC_DW.is_c7_SOC = SOC_IN_Init;
    Set_U32_gHisSumCycNum(SOC_B.Vxx_HisSumCycNum_wkup);

    /* SignalConversion: '<S2>/TmpBlkForSigObjICAtCycNumCalcOutport3' */
    Set_Sxx_HisSumCycNum(Get_U32_gHisSumCycNum());
    SOC_B.Sxx_delta_tsoc_disp = SOC_B.Vxx_delta_tsoc_disp_wkup;
  } else if (SOC_DW.is_c7_SOC == SOC_IN_CycNumCalc) {
    rtb_Abs_o += SOC_B.Sxx_delta_tsoc_disp;
    if (rtb_Abs_o < 0) {
      rtb_Abs_o = 0;
    } else {
      if (rtb_Abs_o > 65535) {
        rtb_Abs_o = 65535;
      }
    }

    SOC_B.Sxx_delta_tsoc_disp = (uint16_T)rtb_Abs_o;
    if (SOC_B.Sxx_delta_tsoc_disp >= 20000) {
      SOC_B.Sxx_delta_tsoc_disp = 0U;
      qY = Get_U32_gHisSumCycNum() + /*MW:OvSatOk*/ 1U;
      if (qY < Get_U32_gHisSumCycNum()) {
        qY = MAX_uint32_T;
      }

      Set_U32_gHisSumCycNum(qY);
    }

    /* SignalConversion: '<S2>/TmpBlkForSigObjICAtCycNumCalcOutport3' */
    Set_Sxx_HisSumCycNum(Get_U32_gHisSumCycNum());
  } else {
    /* case IN_Init: */
    SOC_DW.is_c7_SOC = SOC_IN_CycNumCalc;
    rtb_Abs_o += SOC_B.Sxx_delta_tsoc_disp;
    if (rtb_Abs_o < 0) {
      rtb_Abs_o = 0;
    } else {
      if (rtb_Abs_o > 65535) {
        rtb_Abs_o = 65535;
      }
    }

    SOC_B.Sxx_delta_tsoc_disp = (uint16_T)rtb_Abs_o;
    if (SOC_B.Sxx_delta_tsoc_disp >= 20000) {
      SOC_B.Sxx_delta_tsoc_disp = 0U;
      qY = Get_U32_gHisSumCycNum() + /*MW:OvSatOk*/ 1U;
      if (qY < Get_U32_gHisSumCycNum()) {
        qY = MAX_uint32_T;
      }

      Set_U32_gHisSumCycNum(qY);
    }

    /* SignalConversion: '<S2>/TmpBlkForSigObjICAtCycNumCalcOutport3' */
    Set_Sxx_HisSumCycNum(Get_U32_gHisSumCycNum());
  }

  /* End of Chart: '<S31>/CycNumCalc' */

  /* Update for Delay: '<S33>/Delay' incorporates:
   *  DataTypeConversion: '<S33>/Data Type Conversion'
   */
  SOC_DW.icLoad_a = 0U;
  SOC_DW.Delay_DSTATE_m = get_Sxx_tsoc_disp();
  Set_Vsx_gCycNumCalcStartFlag(0U);

  /* SignalConversion: '<S2>/TmpBlkForSigObjICAtCycNumCalcOutport1' incorporates:
   *  SignalConversion: '<S2>/TmpBlkForSigObjICAtCycNumCalcOutport2'
   */
  Set_Sxx_delta_tsoc_disp(SOC_B.Sxx_delta_tsoc_disp);

  /* End of Outputs for RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_CycNumCalcTask_100ms_1_at_outport_1' */
}

/* Model step function */
void Fcn_DataStoreNVMTask_1s_7(void)
{
  uint8_T Vsx_NVMStoreFlag;

  /* RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_DataStoreNVMTask_1s_7_at_outport_1' incorporates:
   *  SubSystem: '<Root>/DataStoreNVM_1s'
   */
  Set_Vsx_gDataStoreTaskStartFlag(1U);

  /* Chart: '<S3>/Schedule' incorporates:
   *  SubSystem: '<S3>/ResTimeCalc'
   */
  /* Chart: '<S35>/DataStoreNVM' */
  if (SOC_DW.is_active_c36_SOC == 0U) {
    SOC_DW.is_active_c36_SOC = 1U;
    SOC_DW.is_c36_SOC = SOC_IN_Init;
    SOC_DW.TSOC_disp_Mark_u16 = get_Sxx_tsoc_disp();
    SOC_DW.PackBSOC_Mark_s16 = get_Sxx_pack_bsoc();
    Vsx_NVMStoreFlag = ((uint8_T)DEF_NO_ACTIVE);
  } else if (SOC_DW.is_c36_SOC == SOC_IN_CycleSave) {
    SOC_enter_internal_CycleSave(&Vsx_NVMStoreFlag);
  } else {
    /* case IN_Init: */
    SOC_DW.is_c36_SOC = SOC_IN_CycleSave;
    SOC_enter_internal_CycleSave(&Vsx_NVMStoreFlag);
  }

  /* End of Chart: '<S35>/DataStoreNVM' */
  Set_Vsx_gDataStoreTaskStartFlag(0U);

  /* SignalConversion: '<S3>/TmpBlkForSigObjICAtResTimeCalcOutport1' incorporates:
   *  SignalConversion: '<S3>/TmpBlkForSigObjICAtResTimeCalcOutport2'
   */
  Set_Vsx_NVMStoreFlag(Vsx_NVMStoreFlag);

  /* End of Outputs for RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_DataStoreNVMTask_1s_7_at_outport_1' */
}

/* Model step function */
void Fcn_EDVCorrectionTask_100ms_5(void)
{
  int32_T S32_maxV;
  int32_T S32_minV;
  uint8_T rtb_Switch_k;
  uint8_T Vxx_IntgRate_1e1_m;
  uint16_T Vxx_Cell_VCalc;
  uint16_T Vxx_EDV_thr;
  int32_T tmp;

  /* RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_EDVCorrectionTask_100ms_5_at_outport_1' incorporates:
   *  SubSystem: '<Root>/EDVCorrection_100ms'
   */
  Set_Vsx_gEDVCorrectionStartFlag(1U);

  /* Chart: '<S4>/Schedule' incorporates:
   *  SubSystem: '<S4>/EDVCorrection'
   */
  /* Chart: '<S41>/CellCVFusion' incorporates:
   *  Inport: '<Root>/Vxx_cell_v_max'
   *  Inport: '<Root>/Vxx_cell_v_min'
   */
  if (Get_Vxx_cell_v_max() >= Get_Vxx_cell_v_min()) {
    S32_maxV = Get_Vxx_cell_v_max();
    S32_minV = Get_Vxx_cell_v_min();
  } else {
    S32_maxV = Get_Vxx_cell_v_min();
    S32_minV = Get_Vxx_cell_v_max();
  }

  tmp = ((uint16_T)DEF_CELL_VH_THR) - ((uint16_T)DEF_CELL_VL_THR);
  if (S32_maxV - S32_minV >= tmp) {
    Vxx_Cell_VCalc = ((uint16_T)DEF_CELL_VL_THR);
  } else if (S32_minV < ((uint16_T)DEF_CELL_VL_THR)) {
    Vxx_Cell_VCalc = (uint16_T)S32_minV;
  } else {
    S32_maxV = div_s32_sat(mul_s32_sat(tmp, S32_minV - ((uint16_T)
      DEF_CELL_VL_THR)), (tmp - S32_maxV) + S32_minV);
    if (S32_maxV > MAX_int32_T - ((uint16_T)DEF_CELL_VL_THR)) {
      S32_maxV = MAX_int32_T;
    } else {
      S32_maxV += ((uint16_T)DEF_CELL_VL_THR);
    }

    if (S32_maxV < 0) {
      S32_maxV = 0;
    } else {
      if (S32_maxV > 65535) {
        S32_maxV = 65535;
      }
    }

    Vxx_Cell_VCalc = (uint16_T)S32_maxV;
  }

  /* End of Chart: '<S41>/CellCVFusion' */

  /* Abs: '<S44>/Abs' */
  if (get_Vxx_cell_current() < 0) {
    S32_maxV = -get_Vxx_cell_current();
  } else {
    S32_maxV = get_Vxx_cell_current();
  }

  /* End of Abs: '<S44>/Abs' */

  /* Lookup_n-D: '<S44>/EDV_30Perc' incorporates:
   *  Inport: '<Root>/Vxx_temp_min'
   */
  Vxx_EDV_thr = look2_is16s32lu32n16tu_stXCSt1i(Get_Vxx_temp_min(), S32_maxV,
    SOC_ConstP.pooled21, SOC_ConstP.pooled9, SOC_ConstP.EDV_30Perc_tableData,
    SOC_ConstP.EDV_30Perc_maxIndex, 5U);

  /* Chart: '<S41>/EDVCorrection' incorporates:
   *  Constant: '<S41>/Constant'
   *  Constant: '<S41>/Constant1'
   *  Inport: '<Root>/Vxx_temp_min'
   */
  if (SOC_DW.is_active_c18_SOC == 0U) {
    SOC_DW.is_active_c18_SOC = 1U;
    SOC_DW.is_c18_SOC = SOC_IN_WaitCorrection;
    Vxx_IntgRate_1e1_m = 10U;
    SOC_B.Vxx_CV_Est = Vxx_Cell_VCalc;
  } else {
    switch (SOC_DW.is_c18_SOC) {
     case SOC_IN_EDVCorrection:
      if ((get_Vxx_cell_current() > 0) || (Vxx_Cell_VCalc > Vxx_EDV_thr) ||
          ((Get_Vxx_temp_min() < -5) && (get_Vxx_cell_current() < -1550))) {
        SOC_DW.is_c18_SOC = SOC_IN_WaitCorrection;
        Vxx_IntgRate_1e1_m = 10U;
        SOC_B.Vxx_CV_Est = Vxx_Cell_VCalc;
      } else {
        /* Outputs for Function Call SubSystem: '<S43>/Fcn_EDV_LUT' */
        SOC_Fcn_EDV_LUT(get_Vxx_pack_tsoc(), get_Vxx_cell_current(),
                        Get_Vxx_temp_min(), &SOC_B.Vxx_CV_Est);

        /* End of Outputs for SubSystem: '<S43>/Fcn_EDV_LUT' */

        /* Outputs for Function Call SubSystem: '<S43>/Fcn_Calc_IntgRate' */
        SOC_Fcn_Calc_IntgRate(Vxx_Cell_VCalc, SOC_B.Vxx_CV_Est, Get_Vxx_temp_min
                              (), &Vxx_IntgRate_1e1_m);

        /* End of Outputs for SubSystem: '<S43>/Fcn_Calc_IntgRate' */
      }
      break;

     case SOC_IN_EndOfCharge:
      if ((Vxx_Cell_VCalc < 3950) || (get_Vxx_cell_current() < 0)) {
        SOC_DW.is_c18_SOC = SOC_IN_WaitCorrection;
        Vxx_IntgRate_1e1_m = 10U;
        SOC_B.Vxx_CV_Est = Vxx_Cell_VCalc;
      } else {
        SOC_enter_internal_EndOfCharge(&Vxx_IntgRate_1e1_m, &Vxx_Cell_VCalc);
      }
      break;

     default:
      /* case IN_WaitCorrection: */
      if ((get_Vxx_cell_current() <= 0) && (Vxx_Cell_VCalc <= Vxx_EDV_thr)) {
        if ((Get_Vxx_temp_min() >= -5) || (get_Vxx_cell_current() >= -1500)) {
          SOC_DW.is_c18_SOC = SOC_IN_EDVCorrection;

          /* Outputs for Function Call SubSystem: '<S43>/Fcn_EDV_LUT' */
          SOC_Fcn_EDV_LUT(get_Vxx_pack_tsoc(), get_Vxx_cell_current(),
                          Get_Vxx_temp_min(), &SOC_B.Vxx_CV_Est);

          /* End of Outputs for SubSystem: '<S43>/Fcn_EDV_LUT' */

          /* Outputs for Function Call SubSystem: '<S43>/Fcn_Calc_IntgRate' */
          SOC_Fcn_Calc_IntgRate(Vxx_Cell_VCalc, SOC_B.Vxx_CV_Est,
                                Get_Vxx_temp_min(), &Vxx_IntgRate_1e1_m);

          /* End of Outputs for SubSystem: '<S43>/Fcn_Calc_IntgRate' */
        } else {
          SOC_DW.is_c18_SOC = SOC_IN_WaitCorrection;
          Vxx_IntgRate_1e1_m = 10U;
          SOC_B.Vxx_CV_Est = Vxx_Cell_VCalc;
        }
      } else if ((Vxx_Cell_VCalc > 4000) && (get_Vxx_cell_current() > 0)) {
        SOC_DW.is_c18_SOC = SOC_IN_EndOfCharge;
        SOC_DW.cnt_50s = 0U;
        SOC_DW.cnt_state = 0U;
        SOC_DW.cv_now = Vxx_Cell_VCalc;
        SOC_DW.cvChgCnt = 0U;
        SOC_DW.OCVend = 4191;
        SOC_enter_internal_EndOfCharge(&Vxx_IntgRate_1e1_m, &Vxx_Cell_VCalc);
      } else {
        Vxx_IntgRate_1e1_m = 10U;
        SOC_B.Vxx_CV_Est = Vxx_Cell_VCalc;
      }
      break;
    }
  }

  /* End of Chart: '<S41>/EDVCorrection' */

  /* Switch: '<S44>/Switch' incorporates:
   *  Constant: '<S44>/Constant'
   *  Inport: '<Root>/Vxx_temp_min'
   *  Lookup_n-D: '<S44>/EDV_30Perc1'
   */
  if (get_Vxx_cell_current() > 0) {
    rtb_Switch_k = 100U;
  } else {
    rtb_Switch_k = look2_is32s16lu32tu8_binfcae(S32_maxV, Get_Vxx_temp_min(),
      SOC_ConstP.EDV_30Perc1_bp01Data, SOC_ConstP.EDV_30Perc1_bp02Data,
      SOC_ConstP.EDV_30Perc1_tableData, SOC_ConstP.EDV_30Perc1_maxIndex, 5U);
  }

  /* End of Switch: '<S44>/Switch' */

  /* Switch: '<S41>/Switch' incorporates:
   *  RelationalOperator: '<S41>/Relational Operator'
   */
  if (rtb_Switch_k <= Vxx_IntgRate_1e1_m) {
    SOC_B.Switch_j = rtb_Switch_k;
  } else {
    SOC_B.Switch_j = Vxx_IntgRate_1e1_m;
  }

  /* End of Switch: '<S41>/Switch' */
  Set_Vsx_gEDVCorrectionStartFlag(0U);

  /* SignalConversion: '<S4>/TmpBlkForSigObjICAtEDVCorrectionOutport2' incorporates:
   *  SignalConversion: '<S4>/TmpBlkForSigObjICAtEDVCorrectionOutport1'
   */
  Set_Vxx_CV_Est(SOC_B.Vxx_CV_Est);

  /* End of Outputs for RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_EDVCorrectionTask_100ms_5_at_outport_1' */
}

/* Model step function */
void Fcn_FCCCalcTask_1s_3(void)
{
  uint32_T qY;

  /* RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_FCCCalcTask_1s_3_at_outport_1' incorporates:
   *  SubSystem: '<Root>/FCCCalc_1s'
   */
  Set_Vsx_gFCCCalcStartFlag(1U);

  /* Chart: '<S5>/Schedule' incorporates:
   *  SubSystem: '<S5>/FCCCalc'
   */
  /* Chart: '<S49>/FCCCalc' incorporates:
   *  Inport: '<Root>/Vsx_FullChargeFlag'
   *  Inport: '<Root>/Vsx_FullDischargeFlag'
   */
  if (SOC_DW.temporalCounter_i1_j < 31U) {
    SOC_DW.temporalCounter_i1_j++;
  }

  if (SOC_DW.is_active_c33_SOC == 0U) {
    SOC_DW.is_active_c33_SOC = 1U;
    SOC_DW.is_c33_SOC = SOC_IN_Idle;
    SOC_B.Vsx_Fcc_update_flag = ((uint8_T)DEF_NO_ACTIVE);
    SOC_B.Vxx_Update_FCC = ((uint32_T)DEF_U32_INVALIDVALUE);
    SOC_DW.WaitFcc_Cnt_u32 = 0U;
  } else {
    switch (SOC_DW.is_c33_SOC) {
     case SOC_IN_FccCalc:
      if (SOC_DW.temporalCounter_i1_j >= 20) {
        SOC_DW.is_c33_SOC = SOC_IN_Idle;
        SOC_B.Vsx_Fcc_update_flag = ((uint8_T)DEF_NO_ACTIVE);
        SOC_B.Vxx_Update_FCC = ((uint32_T)DEF_U32_INVALIDVALUE);
        SOC_DW.WaitFcc_Cnt_u32 = 0U;
      }
      break;

     case SOC_IN_Idle:
      if (Get_Vsx_FullChargeFlag() == ((uint8_T)DEF_ACTIVE)) {
        SOC_DW.is_c33_SOC = SOC_IN_WaitFccCalc;
        SOC_DW.WaitFcc_Cnt_u32 = 0U;
        qY = ((uint32_T)DEF_U32_INVALIDVALUE) - /*MW:OvSatOk*/ 30U;
        if (qY > ((uint32_T)DEF_U32_INVALIDVALUE)) {
          qY = 0U;
        }

        SOC_B.Vxx_Update_FCC = qY;
        SOC_DW.FCC_PackHisChgCap_u32 = get_Sxx_HisChgSumCap();
        SOC_DW.FCC_PackHisDisChgCap_u32 = get_Sxx_HisDisChgSumCap();
      }
      break;

     default:
      /* case IN_WaitFccCalc: */
      if (Get_Vsx_FullDischargeFlag() == ((uint8_T)DEF_ACTIVE)) {
        SOC_DW.is_c33_SOC = SOC_IN_FccCalc;
        SOC_DW.temporalCounter_i1_j = 0U;
        SOC_Fcn_CalcFullDischgCap(SOC_DW.FCC_PackHisChgCap_u32,
          SOC_DW.FCC_PackHisDisChgCap_u32, get_Sxx_HisChgSumCap(),
          get_Sxx_HisDisChgSumCap(), &SOC_B.Vxx_Update_FCC,
          &SOC_B.Vsx_Fcc_update_flag);
      } else {
        /*  等待时间大于12小时 */
        if (SOC_DW.WaitFcc_Cnt_u32 >= 43200U) {
          SOC_DW.is_c33_SOC = SOC_IN_Idle;
          SOC_B.Vsx_Fcc_update_flag = ((uint8_T)DEF_NO_ACTIVE);
          SOC_B.Vxx_Update_FCC = ((uint32_T)DEF_U32_INVALIDVALUE);
          SOC_DW.WaitFcc_Cnt_u32 = 0U;
        } else if (Get_Vsx_FullChargeFlag() == ((uint8_T)DEF_ACTIVE)) {
          SOC_DW.is_c33_SOC = SOC_IN_WaitFccCalc;
          SOC_DW.WaitFcc_Cnt_u32 = 0U;
          qY = ((uint32_T)DEF_U32_INVALIDVALUE) - /*MW:OvSatOk*/ 30U;
          if (qY > ((uint32_T)DEF_U32_INVALIDVALUE)) {
            qY = 0U;
          }

          SOC_B.Vxx_Update_FCC = qY;
          SOC_DW.FCC_PackHisChgCap_u32 = get_Sxx_HisChgSumCap();
          SOC_DW.FCC_PackHisDisChgCap_u32 = get_Sxx_HisDisChgSumCap();
        } else {
          qY = SOC_DW.WaitFcc_Cnt_u32 + /*MW:OvSatOk*/ 1U;
          if (qY < SOC_DW.WaitFcc_Cnt_u32) {
            qY = MAX_uint32_T;
          }

          SOC_DW.WaitFcc_Cnt_u32 = qY;
        }
      }
      break;
    }
  }

  /* End of Chart: '<S49>/FCCCalc' */
  Set_Vsx_gFCCCalcStartFlag(0U);

  /* SignalConversion: '<S5>/TmpBlkForSigObjICAtFCCCalcOutport2' incorporates:
   *  SignalConversion: '<S5>/TmpBlkForSigObjICAtFCCCalcOutport1'
   */
  Set_Vsx_Fcc_update_flag(SOC_B.Vxx_Update_FCC);

  /* End of Outputs for RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_FCCCalcTask_1s_3_at_outport_1' */
}

/* Model step function */
void Fcn_HisCapCalcTask_100ms_1(void)
{
  uint32_T rtb_Add;
  int32_T qY;

  /* RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_HisCapCalcTask_100ms_1_at_outport_1' incorporates:
   *  SubSystem: '<Root>/HistoryCapacityCalc_100ms'
   */
  Set_Vsx_gHisCapCalcStartFlag(1U);

  /* Chart: '<S6>/Schedule' incorporates:
   *  SubSystem: '<S6>/HisSumCapCalc'
   */
  /* Sum: '<S59>/Add' incorporates:
   *  Delay: '<S59>/Delay'
   */
  rtb_Add = get_Vxx_PackChgIntgCap() - /*MW:OvSatOk*/ SOC_DW.Delay_DSTATE_g;
  if (rtb_Add > get_Vxx_PackChgIntgCap()) {
    rtb_Add = 0U;
  }

  /* Chart: '<S61>/Integration' */
  if (SOC_DW.is_active_c1_SOC == 0U) {
    SOC_DW.is_active_c1_SOC = 1U;
    SOC_DW.is_c1_SOC = SOC_IN_Init_j;
    Set_U32_gPackHisChgCap(SOC_B.Vxx_HisChgSumCap_wkup);

    /* SignalConversion: '<S6>/TmpBlkForSigObjICAtHisSumCapCalcOutport1' */
    Set_Sxx_HisChgSumCap(Get_U32_gPackHisChgCap());
  } else if (SOC_DW.is_c1_SOC == SOC_IN_Init_j) {
    SOC_DW.is_c1_SOC = SOC_IN_Integration_i;

    /* Switch: '<S59>/Switch' incorporates:
     *  Constant: '<S59>/Constant'
     *  Constant: '<S63>/Constant'
     *  RelationalOperator: '<S63>/Compare'
     *  Sum: '<S59>/Add'
     */
    if (rtb_Add >= 20U) {
      qY = 0;
    } else {
      qY = (int32_T)rtb_Add;
    }

    rtb_Add = Get_U32_gPackHisChgCap() + /*MW:OvSatOk*/ qY;
    if (rtb_Add < Get_U32_gPackHisChgCap()) {
      rtb_Add = MAX_uint32_T;
    }

    Set_U32_gPackHisChgCap(rtb_Add);

    /* SignalConversion: '<S6>/TmpBlkForSigObjICAtHisSumCapCalcOutport1' */
    Set_Sxx_HisChgSumCap(Get_U32_gPackHisChgCap());
  } else {
    /* Switch: '<S59>/Switch' incorporates:
     *  Constant: '<S59>/Constant'
     *  Constant: '<S63>/Constant'
     *  RelationalOperator: '<S63>/Compare'
     *  Sum: '<S59>/Add'
     */
    /* case IN_Integration: */
    if (rtb_Add >= 20U) {
      qY = 0;
    } else {
      qY = (int32_T)rtb_Add;
    }

    rtb_Add = Get_U32_gPackHisChgCap() + /*MW:OvSatOk*/ qY;
    if (rtb_Add < Get_U32_gPackHisChgCap()) {
      rtb_Add = MAX_uint32_T;
    }

    Set_U32_gPackHisChgCap(rtb_Add);

    /* SignalConversion: '<S6>/TmpBlkForSigObjICAtHisSumCapCalcOutport1' */
    Set_Sxx_HisChgSumCap(Get_U32_gPackHisChgCap());
  }

  /* End of Chart: '<S61>/Integration' */

  /* Sum: '<S60>/Add' incorporates:
   *  Delay: '<S60>/Delay'
   */
  rtb_Add = get_Vxx_PackDisChgIntgCap() - SOC_DW.Delay_DSTATE_m0;

  /* Chart: '<S62>/Integration' */
  if (SOC_DW.is_active_c3_SOC == 0U) {
    SOC_DW.is_active_c3_SOC = 1U;
    SOC_DW.is_c3_SOC = SOC_IN_Init_j;
    Set_U32_gPackHisDisChgCap(SOC_B.Vxx_HisDisChgSumCap_wkup);

    /* SignalConversion: '<S6>/TmpBlkForSigObjICAtHisSumCapCalcOutport3' */
    Set_Sxx_HisDisChgSumCap(Get_U32_gPackHisDisChgCap());
  } else if (SOC_DW.is_c3_SOC == SOC_IN_Init_j) {
    SOC_DW.is_c3_SOC = SOC_IN_Integration_i;

    /* Switch: '<S60>/Switch' incorporates:
     *  Constant: '<S60>/Constant'
     *  Constant: '<S64>/Constant'
     *  RelationalOperator: '<S64>/Compare'
     */
    if (rtb_Add >= 20U) {
      qY = 0;
    } else {
      qY = (int32_T)rtb_Add;
    }

    rtb_Add = Get_U32_gPackHisDisChgCap() + /*MW:OvSatOk*/ qY;
    if (rtb_Add < Get_U32_gPackHisDisChgCap()) {
      rtb_Add = MAX_uint32_T;
    }

    Set_U32_gPackHisDisChgCap(rtb_Add);

    /* SignalConversion: '<S6>/TmpBlkForSigObjICAtHisSumCapCalcOutport3' */
    Set_Sxx_HisDisChgSumCap(Get_U32_gPackHisDisChgCap());
  } else {
    /* Switch: '<S60>/Switch' incorporates:
     *  Constant: '<S60>/Constant'
     *  Constant: '<S64>/Constant'
     *  RelationalOperator: '<S64>/Compare'
     */
    /* case IN_Integration: */
    if (rtb_Add >= 20U) {
      qY = 0;
    } else {
      qY = (int32_T)rtb_Add;
    }

    rtb_Add = Get_U32_gPackHisDisChgCap() + /*MW:OvSatOk*/ qY;
    if (rtb_Add < Get_U32_gPackHisDisChgCap()) {
      rtb_Add = MAX_uint32_T;
    }

    Set_U32_gPackHisDisChgCap(rtb_Add);

    /* SignalConversion: '<S6>/TmpBlkForSigObjICAtHisSumCapCalcOutport3' */
    Set_Sxx_HisDisChgSumCap(Get_U32_gPackHisDisChgCap());
  }

  /* End of Chart: '<S62>/Integration' */

  /* Update for Delay: '<S59>/Delay' */
  SOC_DW.Delay_DSTATE_g = get_Vxx_PackChgIntgCap();

  /* Update for Delay: '<S60>/Delay' */
  SOC_DW.Delay_DSTATE_m0 = get_Vxx_PackDisChgIntgCap();
  Set_Vsx_gHisCapCalcStartFlag(0U);

  /* End of Outputs for RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_HisCapCalcTask_100ms_1_at_outport_1' */
}

/* Model step function */
void Fcn_SOCInitTask_WkUp(void)
{
  int16_T bsoc_max_s16;
  int16_T S16_BSOC_1e4;
  int16_T S16_PackSOC;

  /* RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_SOCInitTask_WkUp_at_outport_1' incorporates:
   *  SubSystem: '<Root>/SOCInitCalc_WkUp1'
   */
  Set_Vsx_gSOCInitCalcStartFlag(1U);

  /* Chart: '<S9>/Schedule' incorporates:
   *  SubSystem: '<S9>/SOCInitCalc'
   */
  /* Chart: '<S90>/BSOCInit_wkup' incorporates:
   *  Inport: '<Root>/Vsx_rcvSCU_fail'
   *  Inport: '<Root>/Vxx_cell_v_max'
   *  Inport: '<Root>/Vxx_cell_v_min'
   *  Inport: '<Root>/Vxx_temp_min'
   */
  /*  从控或AFE单体电压、温度数据接收成功  */
  if (Get_Vsx_rcvSCU_fail() == ((uint8_T)DEF_NO_ACTIVE)) {
    /* Outputs for Function Call SubSystem: '<S95>/Fcn_OCVGetBSOC' */
    SOC_Fcn_OCVGetBSOC(Get_Vxx_cell_v_max(), &S16_BSOC_1e4);

    /* End of Outputs for SubSystem: '<S95>/Fcn_OCVGetBSOC' */
    bsoc_max_s16 = S16_BSOC_1e4;

    /* Outputs for Function Call SubSystem: '<S95>/Fcn_OCVGetBSOC' */
    SOC_Fcn_OCVGetBSOC(Get_Vxx_cell_v_min(), &S16_BSOC_1e4);

    /* End of Outputs for SubSystem: '<S95>/Fcn_OCVGetBSOC' */

    /* Outputs for Function Call SubSystem: '<S95>/Fcn_HLBSOCCalcPackBSOC' */
    SOC_Fcn_HLBSOCCalcPackBSOC(bsoc_max_s16, S16_BSOC_1e4, &S16_PackSOC);

    /* End of Outputs for SubSystem: '<S95>/Fcn_HLBSOCCalcPackBSOC' */

    /* SignalConversion: '<S95>/TmpBlkForSigObjICAt SFunction Outport2' incorporates:
     *  Inport: '<Root>/Vxx_cell_v_max'
     *  Inport: '<Root>/Vxx_cell_v_min'
     */
    Set_Vxx_pack_bsoc_wkup(S16_PackSOC);

    /* Outputs for Function Call SubSystem: '<S95>/Fcn_BSOCCalcTsoc' */
    SOC_Fcn_BSOCCalcTsoc(S16_PackSOC, Get_Vxx_temp_min(), &S16_BSOC_1e4);

    /* End of Outputs for SubSystem: '<S95>/Fcn_BSOCCalcTsoc' */

    /* Outputs for Function Call SubSystem: '<S95>/Fcn_TSOCSaturation' */
    /* Saturate: '<S99>/Saturation' incorporates:
     *  Inport: '<Root>/Vxx_temp_min'
     */
    if (S16_BSOC_1e4 > 10000) {
      /* SignalConversion: '<S95>/TmpBlkForSigObjICAt SFunction Outport3' */
      Set_Vxx_tsoc_disp_wkup(10000U);
    } else if (S16_BSOC_1e4 < 0) {
      /* SignalConversion: '<S95>/TmpBlkForSigObjICAt SFunction Outport3' */
      Set_Vxx_tsoc_disp_wkup(0U);
    } else {
      /* SignalConversion: '<S95>/TmpBlkForSigObjICAt SFunction Outport3' */
      Set_Vxx_tsoc_disp_wkup((uint16_T)S16_BSOC_1e4);
    }

    /* End of Saturate: '<S99>/Saturation' */
    /* End of Outputs for SubSystem: '<S95>/Fcn_TSOCSaturation' */
  } else {
    /* SignalConversion: '<S95>/TmpBlkForSigObjICAt SFunction Outport2' */
    Set_Vxx_pack_bsoc_wkup(5000);

    /* SignalConversion: '<S95>/TmpBlkForSigObjICAt SFunction Outport3' */
    Set_Vxx_tsoc_disp_wkup(5000U);

    /*  使用50% SOC作为初始值输出 */
  }

  /* End of Chart: '<S90>/BSOCInit_wkup' */

  /* Chart: '<S9>/Schedule' incorporates:
   *  SubSystem: '<S9>/GetNVMInitValue'
   */
  /* Chart: '<S89>/HisSumCapInit' incorporates:
   *  Inport: '<Root>/Mxx_HisChgSumCap'
   *  Inport: '<Root>/Mxx_HisDisChgSumCap'
   *  Inport: '<Root>/Vsx_NVMHisSumCapBusChk_fail'
   */
  if (Get_Vsx_NVMHisSumCapBusChk_fail() == ((uint8_T)DEF_ACTIVE)) {
    SOC_B.Vxx_HisChgSumCap_wkup = 0U;
    SOC_B.Vxx_HisDisChgSumCap_wkup = 0U;
  } else {
    SOC_B.Vxx_HisChgSumCap_wkup = Get_Mxx_HisChgSumCap();
    SOC_B.Vxx_HisDisChgSumCap_wkup = Get_Mxx_HisDisChgSumCap();
  }

  /* End of Chart: '<S89>/HisSumCapInit' */

  /* Chart: '<S89>/HisCycNumInit1' incorporates:
   *  Inport: '<Root>/Mxx_CycNum_FCC'
   *  Inport: '<Root>/Mxx_HisSumCycNum'
   *  Inport: '<Root>/Mxx_delta_tsoc_Cyc'
   *  Inport: '<Root>/Vsx_NVMCycNumBusChk_fail'
   */
  if (Get_Vsx_NVMCycNumBusChk_fail() == ((uint8_T)DEF_ACTIVE)) {
    SOC_B.Vxx_HisSumCycNum_wkup = 0U;
    SOC_B.Vxx_delta_tsoc_disp_wkup = 0U;
    SOC_B.Vxx_CycNum_FCC_wkup = 0U;
  } else {
    SOC_B.Vxx_HisSumCycNum_wkup = Get_Mxx_HisSumCycNum();
    SOC_B.Vxx_delta_tsoc_disp_wkup = Get_Mxx_delta_tsoc_Cyc();
    SOC_B.Vxx_CycNum_FCC_wkup = Get_Mxx_CycNum_FCC();
  }

  /* End of Chart: '<S89>/HisCycNumInit1' */

  /* Chart: '<S89>/SOHInit' incorporates:
   *  Inport: '<Root>/Mxx_soh_FCC'
   *  Inport: '<Root>/Mxx_soh_FCC_Coefficient'
   *  Inport: '<Root>/Vsx_NVMSohBusChk_fail'
   */
  if (Get_Vsx_NVMSohBusChk_fail() == ((uint8_T)DEF_ACTIVE)) {
    SOC_B.Vxx_soh_FCC_wkup = 1000U;
    SOC_B.Vxx_soh_FCC_Coefficient_wkup = 0U;
  } else {
    SOC_B.Vxx_soh_FCC_wkup = Get_Mxx_soh_FCC();
    SOC_B.Vxx_soh_FCC_Coefficient_wkup = Get_Mxx_soh_FCC_Coefficient();
  }

  /* End of Chart: '<S89>/SOHInit' */
  Set_Vsx_gSOCInitCalcStartFlag(0U);

  /* End of Outputs for RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_SOCInitTask_WkUp_at_outport_1' */
}

/* Model step function */
void Fcn_SOHCalcTask_1s_4(void)
{
  uint32_T rtb_Product;
  uint16_T rtb_Saturation1;
  uint16_T rtb_Product_l;
  uint16_T rtb_Add;
  uint32_T rtb_Product1;
  uint8_T rtb_Vsx_FCC_vld;
  int32_T tmp;

  /* RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_SOHCalcTask_1s_4_at_outport_1' incorporates:
   *  SubSystem: '<Root>/SOHCalc_1s'
   */
  Set_Vsx_gSOHCalcStartFlag(1U);

  /* Chart: '<S10>/Schedule' incorporates:
   *  SubSystem: '<S10>/SOHCalc'
   */
  /* Product: '<S110>/Product' incorporates:
   *  Constant: '<S110>/Constant'
   *  Constant: '<S110>/DisChgCapacity_02CT25'
   */
  rtb_Product = 2443U * ((uint8_T)DEF_CELL_NUM_PARALLEL);

  /* Chart: '<S107>/SOH_FCC_Calc' */
  if (SOC_DW.temporalCounter_i1 < 31U) {
    SOC_DW.temporalCounter_i1++;
  }

  if (SOC_DW.is_active_c24_SOC == 0U) {
    SOC_DW.is_active_c24_SOC = 1U;
    SOC_DW.is_c24_SOC = SOC_IN_Init;
    Set_U16_gSOH_FCC(SOC_B.Vxx_soh_FCC_wkup);
    SOC_B.Sxx_soh_FCC = Get_U16_gSOH_FCC();
    rtb_Vsx_FCC_vld = ((uint8_T)DEF_NO_ACTIVE);
  } else {
    switch (SOC_DW.is_c24_SOC) {
     case SOC_IN_CalcSOH_FCC:
      if ((SOC_DW.soh_FCC_u32 <= 1300U) && (SOC_DW.soh_FCC_u32 >= 300U)) {
        SOC_DW.is_c24_SOC = SOC_IN_UpdateFCC;
        SOC_DW.temporalCounter_i1 = 0U;
        rtb_Product1 = SOC_DW.soh_FCC_u32;
        if (SOC_DW.soh_FCC_u32 > 65535U) {
          rtb_Product1 = 65535U;
        }

        Set_U16_gSOH_FCC((uint16_T)rtb_Product1);
        SOC_B.Sxx_soh_FCC = Get_U16_gSOH_FCC();
        rtb_Vsx_FCC_vld = ((uint8_T)DEF_ACTIVE);
      } else {
        SOC_DW.is_c24_SOC = SOC_IN_WaitFCCUpdate;
        rtb_Vsx_FCC_vld = ((uint8_T)DEF_NO_ACTIVE);
      }
      break;

     case SOC_IN_Init:
      SOC_DW.is_c24_SOC = SOC_IN_WaitFCCUpdate;
      rtb_Vsx_FCC_vld = ((uint8_T)DEF_NO_ACTIVE);
      break;

     case SOC_IN_UpdateFCC:
      rtb_Vsx_FCC_vld = ((uint8_T)DEF_ACTIVE);
      if (SOC_DW.temporalCounter_i1 >= 20) {
        SOC_DW.is_c24_SOC = SOC_IN_WaitFCCUpdate;
        rtb_Vsx_FCC_vld = ((uint8_T)DEF_NO_ACTIVE);
      }
      break;

     default:
      /* case IN_WaitFCCUpdate: */
      rtb_Vsx_FCC_vld = ((uint8_T)DEF_NO_ACTIVE);
      if (SOC_B.Vsx_Fcc_update_flag == ((uint8_T)DEF_ACTIVE)) {
        SOC_DW.is_c24_SOC = SOC_IN_CalcSOH_FCC;
        SOC_DW.soh_FCC_u32 = rtb_Product == 0U ? MAX_uint32_T : mul_u32_sat
          (get_Vsx_Fcc_update_flag(), 1000U) / rtb_Product;
      } else {
        SOC_B.Sxx_soh_FCC = Get_U16_gSOH_FCC();
      }
      break;
    }
  }

  /* End of Chart: '<S107>/SOH_FCC_Calc' */

  /* Chart: '<S111>/CycNum_FccLast' */
  if (SOC_DW.is_active_c16_SOC == 0U) {
    SOC_DW.is_active_c16_SOC = 1U;
    SOC_DW.is_c16_SOC = SOC_IN_Init;
    SOC_B.Sxx_CycNum_FCC = SOC_B.Vxx_CycNum_FCC_wkup;
  } else if (SOC_DW.is_c16_SOC == SOC_IN_CycNum_FccLast) {
    if ((rtb_Vsx_FCC_vld == ((uint8_T)DEF_ACTIVE)) || (SOC_B.Sxx_CycNum_FCC >
         get_Sxx_HisSumCycNum())) {
      SOC_B.Sxx_CycNum_FCC = get_Sxx_HisSumCycNum();
    } else {
      /*  如果变量Sxx_HisSumCycNum被标定 */
    }
  } else {
    /* case IN_Init: */
    SOC_DW.is_c16_SOC = SOC_IN_CycNum_FccLast;
    if ((rtb_Vsx_FCC_vld == ((uint8_T)DEF_ACTIVE)) || (SOC_B.Sxx_CycNum_FCC >
         get_Sxx_HisSumCycNum())) {
      SOC_B.Sxx_CycNum_FCC = get_Sxx_HisSumCycNum();
    } else {
      /*  如果变量Sxx_HisSumCycNum被标定 */
    }
  }

  /* End of Chart: '<S111>/CycNum_FccLast' */

  /* Lookup_n-D: '<S111>/1-D Lookup Table' incorporates:
   *  Sum: '<S111>/Add3'
   */
  rtb_Saturation1 = look1_iu32lu32n16tu16_binlcse(get_Sxx_HisSumCycNum() -
    SOC_B.Sxx_CycNum_FCC, SOC_ConstP.uDLookupTable_bp01Data_k,
    SOC_ConstP.uDLookupTable_tableData, 9U);

  /* Saturate: '<S111>/Saturation' */
  if (rtb_Saturation1 >= 700) {
    rtb_Saturation1 = 700U;
  }

  /* End of Saturate: '<S111>/Saturation' */

  /* Sum: '<S111>/Add' */
  rtb_Add = (uint16_T)(SOC_B.Sxx_soh_FCC - rtb_Saturation1);

  /* Chart: '<S107>/SOHFCC_CoefficientCalc' */
  if (SOC_DW.is_active_c23_SOC == 0U) {
    SOC_DW.is_active_c23_SOC = 1U;
    SOC_DW.is_c23_SOC = SOC_IN_Init;
    Set_U8_gSOH_FCC_Coefficient(SOC_B.Vxx_soh_FCC_Coefficient_wkup);
    SOC_B.Sxx_soh_FCC_Coefficient = Get_U8_gSOH_FCC_Coefficient();
    SOC_DW.SOH_Cyc_last_u16 = rtb_Add;
  } else if (SOC_DW.is_c23_SOC == SOC_IN_CalcSOH_FCC_coef) {
    if ((SOC_DW.SOH_Cyc_last_u16 > rtb_Add) && (SOC_B.Sxx_soh_FCC_Coefficient >
         0)) {
      tmp = SOC_B.Sxx_soh_FCC_Coefficient - 1;
      if (tmp < 0) {
        tmp = 0;
      }

      Set_U8_gSOH_FCC_Coefficient((uint8_T)tmp);
    }

    SOC_DW.SOH_Cyc_last_u16 = rtb_Add;
    if (rtb_Vsx_FCC_vld == ((uint8_T)DEF_ACTIVE)) {
      Set_U8_gSOH_FCC_Coefficient(10U);
    }

    SOC_B.Sxx_soh_FCC_Coefficient = Get_U8_gSOH_FCC_Coefficient();
  } else {
    /* case IN_Init: */
    SOC_DW.is_c23_SOC = SOC_IN_CalcSOH_FCC_coef;
    if ((SOC_DW.SOH_Cyc_last_u16 > rtb_Add) && (SOC_B.Sxx_soh_FCC_Coefficient >
         0)) {
      tmp = SOC_B.Sxx_soh_FCC_Coefficient - 1;
      if (tmp < 0) {
        tmp = 0;
      }

      Set_U8_gSOH_FCC_Coefficient((uint8_T)tmp);
    }

    SOC_DW.SOH_Cyc_last_u16 = rtb_Add;
    if (rtb_Vsx_FCC_vld == ((uint8_T)DEF_ACTIVE)) {
      Set_U8_gSOH_FCC_Coefficient(10U);
    }

    SOC_B.Sxx_soh_FCC_Coefficient = Get_U8_gSOH_FCC_Coefficient();
  }

  /* End of Chart: '<S107>/SOHFCC_CoefficientCalc' */

  /* Saturate: '<S114>/Saturation1' */
  if (SOC_B.Sxx_soh_FCC_Coefficient < 10) {
    rtb_Vsx_FCC_vld = SOC_B.Sxx_soh_FCC_Coefficient;
  } else {
    rtb_Vsx_FCC_vld = 10U;
  }

  /* End of Saturate: '<S114>/Saturation1' */

  /* Product: '<S114>/Product' */
  rtb_Product_l = (uint16_T)((uint32_T)SOC_B.Sxx_soh_FCC * rtb_Vsx_FCC_vld);

  /* Product: '<S114>/Product1' incorporates:
   *  Constant: '<S114>/Constant'
   *  Sum: '<S114>/Add'
   */
  rtb_Product1 = (uint32_T)(10 - rtb_Vsx_FCC_vld) * rtb_Add;

  /* Saturate: '<S115>/Saturation1' */
  if (SOC_B.Sxx_soh_FCC_Coefficient < 10) {
    rtb_Vsx_FCC_vld = SOC_B.Sxx_soh_FCC_Coefficient;
  } else {
    rtb_Vsx_FCC_vld = 10U;
  }

  /* End of Saturate: '<S115>/Saturation1' */

  /* Saturate: '<S116>/Saturation2' incorporates:
   *  Inport: '<Root>/Vxx_BOL_soh_FCC'
   */
  if (Get_Vxx_BOL_soh_FCC() > 1000) {
    rtb_Saturation1 = 1000U;
  } else if (Get_Vxx_BOL_soh_FCC() < 800) {
    rtb_Saturation1 = 800U;
  } else {
    rtb_Saturation1 = Get_Vxx_BOL_soh_FCC();
  }

  /* End of Saturate: '<S116>/Saturation2' */
  Set_Vsx_gSOHCalcStartFlag(0U);

  /* Chart: '<S10>/Schedule' incorporates:
   *  SubSystem: '<S10>/SOHCalc'
   */
  /* SignalConversion: '<S10>/TmpBlkForSigObjICAtSOHCalcOutport1' incorporates:
   *  Constant: '<S109>/Constant'
   *  Product: '<S109>/Divide'
   *  Product: '<S109>/Product'
   */
  Set_Vxx_FCC(div_nzp_u32_round(SOC_B.Sxx_soh_FCC * rtb_Product, 1000U));

  /* SignalConversion: '<S10>/TmpBlkForSigObjICAtSOHCalcOutport11' incorporates:
   *  SignalConversion: '<S10>/TmpBlkForSigObjICAtSOHCalcOutport12'
   */
  Set_Sxx_CycNum_FCC(SOC_B.Sxx_CycNum_FCC);

  /* Chart: '<S10>/Schedule' incorporates:
   *  SubSystem: '<S10>/SOHCalc'
   */
  /* SignalConversion: '<S10>/TmpBlkForSigObjICAtSOHCalcOutport3' incorporates:
   *  DataTypeConversion: '<S114>/Data Type Conversion'
   *  Sum: '<S114>/Add1'
   */
  Set_Vxx_pack_soh((uint16_T)(rtb_Product_l + rtb_Product1));

  /* Sum: '<S116>/Add' incorporates:
   *  Constant: '<S116>/Constant2'
   *  Sum: '<S116>/Add2'
   */
  rtb_Product1 = (uint32_T)(1000 - rtb_Saturation1) + rtb_Add;
  if (rtb_Product1 > 65535U) {
    rtb_Product1 = 65535U;
  }

  /* Saturate: '<S116>/Saturation' */
  if (SOC_B.Sxx_soh_FCC > 1000) {
    rtb_Add = 1000U;
  } else if (SOC_B.Sxx_soh_FCC < 300) {
    rtb_Add = 300U;
  } else {
    rtb_Add = SOC_B.Sxx_soh_FCC;
  }

  /* End of Saturate: '<S116>/Saturation' */

  /* Product: '<S116>/Divide' incorporates:
   *  Product: '<S116>/Product2'
   */
  rtb_Product = div_u32_round(rtb_Add * 1000U, rtb_Saturation1);

  /* Saturate: '<S116>/Saturation3' */
  if (rtb_Product > 1000U) {
    rtb_Product = 1000U;
  } else {
    if (rtb_Product < 300U) {
      rtb_Product = 300U;
    }
  }

  /* End of Saturate: '<S116>/Saturation3' */

  /* Saturate: '<S116>/Saturation1' incorporates:
   *  Sum: '<S116>/Add'
   */
  if ((uint16_T)rtb_Product1 > 1000) {
    rtb_Add = 1000U;
  } else if ((uint16_T)rtb_Product1 < 300) {
    rtb_Add = 300U;
  } else {
    rtb_Add = (uint16_T)rtb_Product1;
  }

  /* End of Saturate: '<S116>/Saturation1' */

  /* SignalConversion: '<S10>/TmpBlkForSigObjICAtSOHCalcOutport5' incorporates:
   *  Constant: '<S115>/Constant'
   *  DataTypeConversion: '<S115>/Data Type Conversion'
   *  Product: '<S115>/Product'
   *  Product: '<S115>/Product1'
   *  Sum: '<S115>/Add'
   *  Sum: '<S115>/Add1'
   */
  Set_Vxx_pack_soh_disp((uint16_T)((uint32_T)(10 - rtb_Vsx_FCC_vld) * rtb_Add +
    rtb_Product * rtb_Vsx_FCC_vld));

  /* SignalConversion: '<S10>/TmpBlkForSigObjICAtSOHCalcOutport7' incorporates:
   *  SignalConversion: '<S10>/TmpBlkForSigObjICAtSOHCalcOutport8'
   */
  Set_Sxx_soh_FCC(SOC_B.Sxx_soh_FCC);

  /* SignalConversion: '<S10>/TmpBlkForSigObjICAtSOHCalcOutport9' incorporates:
   *  SignalConversion: '<S10>/TmpBlkForSigObjICAtSOHCalcOutport10'
   */
  Set_Sxx_soh_FCC_Coefficient(SOC_B.Sxx_soh_FCC_Coefficient);

  /* End of Outputs for RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_SOHCalcTask_1s_4_at_outport_1' */
}

/* Model step function */
void Fcn_TSOCCalcTask_100ms_3(void)
{
  int32_T rtb_S32_CapwithT;

  /* RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_TSOCCalcTask_100ms_3_at_outport_1' incorporates:
   *  SubSystem: '<Root>/TSOCCalc_100ms'
   */
  Set_Vsx_gTSOCCalcStartFlag(1U);

  /* Chart: '<S11>/Schedule' incorporates:
   *  SubSystem: '<S11>/BSOCCalcTSOC'
   */
  /* Outputs for Atomic SubSystem: '<S120>/DisChgCapacity02C_LUT' */
  /* Inport: '<Root>/Vxx_temp_min' */
  SOC_DisChgCapacity02C_LUT(Get_Vxx_temp_min(), &rtb_S32_CapwithT);

  /* End of Outputs for SubSystem: '<S120>/DisChgCapacity02C_LUT' */
  Set_Vsx_gTSOCCalcStartFlag(0U);

  /* Chart: '<S11>/Schedule' incorporates:
   *  SubSystem: '<S11>/BSOCCalcTSOC'
   */
  /* Product: '<S123>/Divide' incorporates:
   *  Constant: '<S121>/Constant'
   *  Constant: '<S123>/Constant1'
   *  Constant: '<S123>/Constant2'
   *  Constant: '<S123>/Constant3'
   *  Constant: '<S123>/Constant4'
   *  Constant: '<S123>/Constant5'
   *  Gain: '<S123>/to1e4'
   *  Product: '<S123>/Divide1'
   *  Product: '<S123>/Divide2'
   *  Product: '<S123>/Product1'
   *  Product: '<S123>/Product2'
   *  Sum: '<S123>/Add'
   *  Sum: '<S123>/Add1'
   *  Sum: '<S123>/Sum1'
   *  Sum: '<S123>/Sum2'
   */
  rtb_S32_CapwithT = div_s32_round((rtb_S32_CapwithT - div_nzp_s32_round((10000
    - get_Sxx_pack_bsoc()) * 2443, 10000)) * 10000, rtb_S32_CapwithT -
    div_nzp_s32_round((10000 - ((uint16_T)DEF_U16_DOD)) * 2443, 10000));

  /* Saturate: '<S123>/Sat_N01to1' */
  if (rtb_S32_CapwithT > 10000) {
    rtb_S32_CapwithT = 10000;
  } else {
    if (rtb_S32_CapwithT < -10000) {
      rtb_S32_CapwithT = -10000;
    }
  }

  /* End of Saturate: '<S123>/Sat_N01to1' */

  /* SignalConversion: '<S11>/TmpBlkForSigObjICAtBSOCCalcTSOCOutport1' incorporates:
   *  Constant: '<S123>/Constant6'
   *  Constant: '<S123>/Constant7'
   *  DataTypeConversion: '<S123>/Data Type Conversion'
   *  Product: '<S123>/Divide3'
   *  Product: '<S123>/Product3'
   */
  Set_Vxx_pack_tsoc((int16_T)div_nzp_s32_round(rtb_S32_CapwithT * ((uint16_T)
    DEF_U16_DOD), 10000));

  /* End of Outputs for RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_TSOCCalcTask_100ms_3_at_outport_1' */
}

/* Model step function */
void Fcn_TSOCDispCalcTask_100ms_4(void)
{
  int32_T rtb_Add;
  int16_T Switch;
  int32_T rtb_Add_kw;
  boolean_T guard1 = false;

  /* RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_TSOCDispCalcTask_100ms_4_at_outport_1' incorporates:
   *  SubSystem: '<Root>/TSOCDispCalc_100ms'
   */
  Set_Vsx_gTSOCDispCalcStartFlag(1U);

  /* Chart: '<S12>/Schedule' incorporates:
   *  SubSystem: '<S12>/TSOCDispCalc'
   */
  /* Delay: '<S128>/Delay' */
  if (SOC_DW.icLoad != 0) {
    SOC_DW.Delay_DSTATE = get_Vxx_IntgBSOC();
  }

  /* Sum: '<S128>/Add' incorporates:
   *  Delay: '<S128>/Delay'
   */
  rtb_Add = get_Vxx_IntgBSOC() - SOC_DW.Delay_DSTATE;

  /* Abs: '<S128>/Abs' */
  if (rtb_Add < 0) {
    rtb_Add_kw = -rtb_Add;
  } else {
    rtb_Add_kw = rtb_Add;
  }

  /* End of Abs: '<S128>/Abs' */

  /* Switch: '<S128>/Switch' incorporates:
   *  Constant: '<S128>/Constant'
   *  Constant: '<S130>/Constant'
   *  DataTypeConversion: '<S128>/Data Type Conversion'
   *  RelationalOperator: '<S130>/Compare'
   */
  if (rtb_Add_kw >= 50) {
    Switch = 0;
  } else {
    Switch = (int16_T)rtb_Add;
  }

  /* End of Switch: '<S128>/Switch' */

  /* Chart: '<S127>/TSOCDispCalc' incorporates:
   *  Inport: '<Root>/Vsx_FullChargeFlag'
   *  Inport: '<Root>/Vsx_FullDischargeFlag'
   */
  if (SOC_DW.is_active_c22_SOC == 0U) {
    SOC_DW.is_active_c22_SOC = 1U;
    SOC_DW.is_c22_SOC = SOC_IN_Init_e;
    Set_U16_gPackTSOCDisp(get_Vxx_tsoc_disp_wkup());
    SOC_B.Sxx_tsoc_disp = Get_U16_gPackTSOCDisp();
  } else {
    guard1 = false;
    switch (SOC_DW.is_c22_SOC) {
     case SOC_IN_DisplayFollow:
      if (Get_Vsx_FullDischargeFlag() == ((uint8_T)DEF_ACTIVE)) {
        SOC_DW.is_c22_SOC = SOC_IN_EndDischargeCorrection;
        Set_U16_gPackTSOCDisp(0U);
        SOC_B.Sxx_tsoc_disp = Get_U16_gPackTSOCDisp();
      } else if (get_Vsx_BSOCCorrectionFlag() == ((uint8_T)DEF_ACTIVE)) {
        if (((SOC_B.Vxx_Corrected_tsoc + 500 >= Get_U16_gPackTSOCDisp()) &&
             (SOC_B.Vxx_Corrected_tsoc < Get_U16_gPackTSOCDisp())) ||
            ((SOC_B.Vxx_Corrected_tsoc <= Get_U16_gPackTSOCDisp() + 1000) &&
             (Get_U16_gPackTSOCDisp() < SOC_B.Vxx_Corrected_tsoc))) {
          rtb_Add = SOC_DW.correctTimeCnt + 1;
          if (rtb_Add > 255) {
            rtb_Add = 255;
          }

          SOC_DW.correctTimeCnt = (uint8_T)rtb_Add;
          if (SOC_DW.correctTimeCnt >= 120) {
            guard1 = true;
          } else {
            SOC_DW.is_c22_SOC = SOC_IN_waitOut;
          }
        } else {
          guard1 = true;
        }
      } else if (Get_Vsx_FullChargeFlag() == ((uint8_T)DEF_ACTIVE)) {
        SOC_DW.is_c22_SOC = SOC_IN_EndChargeCorrection;
        Set_U16_gPackTSOCDisp(10000U);
        SOC_B.Sxx_tsoc_disp = Get_U16_gPackTSOCDisp();
      } else {
        /* Outputs for Function Call SubSystem: '<S129>/Fcn_TSOC_dispfollow' */
        SOC_Fcn_TSOC_dispfollow(Get_U16_gPackTSOCDisp(), get_Vxx_pack_tsoc(),
          Switch, get_Vxx_cell_current(), SOC_B.Switch_j, &SOC_B.Sxx_tsoc_disp,
          &SOC_DW.Fcn_TSOC_dispfollow);

        /* End of Outputs for SubSystem: '<S129>/Fcn_TSOC_dispfollow' */
        Set_U16_gPackTSOCDisp(SOC_B.Sxx_tsoc_disp);
        SOC_clearCorrectCnt();
      }
      break;

     case SOC_IN_EndChargeCorrection:
      if (Get_Vsx_FullChargeFlag() == ((uint8_T)DEF_NO_ACTIVE)) {
        SOC_DW.is_c22_SOC = SOC_IN_DisplayFollow;

        /* Outputs for Function Call SubSystem: '<S129>/Fcn_TSOC_dispfollow' */
        SOC_Fcn_TSOC_dispfollow(Get_U16_gPackTSOCDisp(), get_Vxx_pack_tsoc(),
          Switch, get_Vxx_cell_current(), SOC_B.Switch_j, &SOC_B.Sxx_tsoc_disp,
          &SOC_DW.Fcn_TSOC_dispfollow);

        /* End of Outputs for SubSystem: '<S129>/Fcn_TSOC_dispfollow' */
        Set_U16_gPackTSOCDisp(SOC_B.Sxx_tsoc_disp);
        SOC_clearCorrectCnt();
      }
      break;

     case SOC_IN_EndDischargeCorrection:
      if (Get_Vsx_FullDischargeFlag() == ((uint8_T)DEF_NO_ACTIVE)) {
        SOC_DW.is_c22_SOC = SOC_IN_DisplayFollow;

        /* Outputs for Function Call SubSystem: '<S129>/Fcn_TSOC_dispfollow' */
        SOC_Fcn_TSOC_dispfollow(Get_U16_gPackTSOCDisp(), get_Vxx_pack_tsoc(),
          Switch, get_Vxx_cell_current(), SOC_B.Switch_j, &SOC_B.Sxx_tsoc_disp,
          &SOC_DW.Fcn_TSOC_dispfollow);

        /* End of Outputs for SubSystem: '<S129>/Fcn_TSOC_dispfollow' */
        Set_U16_gPackTSOCDisp(SOC_B.Sxx_tsoc_disp);
        SOC_clearCorrectCnt();
      }
      break;

     case SOC_IN_Init_e:
      SOC_DW.is_c22_SOC = SOC_IN_DisplayFollow;

      /* Outputs for Function Call SubSystem: '<S129>/Fcn_TSOC_dispfollow' */
      SOC_Fcn_TSOC_dispfollow(Get_U16_gPackTSOCDisp(), get_Vxx_pack_tsoc(),
        Switch, get_Vxx_cell_current(), SOC_B.Switch_j, &SOC_B.Sxx_tsoc_disp,
        &SOC_DW.Fcn_TSOC_dispfollow);

      /* End of Outputs for SubSystem: '<S129>/Fcn_TSOC_dispfollow' */
      Set_U16_gPackTSOCDisp(SOC_B.Sxx_tsoc_disp);
      SOC_clearCorrectCnt();
      break;

     case SOC_IN_SmallCurrentCorrection_l:
      if (get_Vsx_BSOCCorrectionFlag() == ((uint8_T)DEF_NO_ACTIVE)) {
        SOC_DW.is_c22_SOC = SOC_IN_DisplayFollow;

        /* Outputs for Function Call SubSystem: '<S129>/Fcn_TSOC_dispfollow' */
        SOC_Fcn_TSOC_dispfollow(Get_U16_gPackTSOCDisp(), get_Vxx_pack_tsoc(),
          Switch, get_Vxx_cell_current(), SOC_B.Switch_j, &SOC_B.Sxx_tsoc_disp,
          &SOC_DW.Fcn_TSOC_dispfollow);

        /* End of Outputs for SubSystem: '<S129>/Fcn_TSOC_dispfollow' */
        Set_U16_gPackTSOCDisp(SOC_B.Sxx_tsoc_disp);
        SOC_clearCorrectCnt();
      }
      break;

     default:
      /* case IN_waitOut: */
      if (get_Vsx_BSOCCorrectionFlag() == ((uint8_T)DEF_NO_ACTIVE)) {
        SOC_DW.is_c22_SOC = SOC_IN_DisplayFollow;

        /* Outputs for Function Call SubSystem: '<S129>/Fcn_TSOC_dispfollow' */
        SOC_Fcn_TSOC_dispfollow(Get_U16_gPackTSOCDisp(), get_Vxx_pack_tsoc(),
          Switch, get_Vxx_cell_current(), SOC_B.Switch_j, &SOC_B.Sxx_tsoc_disp,
          &SOC_DW.Fcn_TSOC_dispfollow);

        /* End of Outputs for SubSystem: '<S129>/Fcn_TSOC_dispfollow' */
        Set_U16_gPackTSOCDisp(SOC_B.Sxx_tsoc_disp);
        SOC_clearCorrectCnt();
      }
      break;
    }

    if (guard1) {
      SOC_DW.is_c22_SOC = SOC_IN_SmallCurrentCorrection_l;
      SOC_DW.correctTimeCnt = 0U;
      Set_U16_gPackTSOCDisp(SOC_B.Vxx_Corrected_tsoc);
      SOC_B.Sxx_tsoc_disp = Get_U16_gPackTSOCDisp();
    }
  }

  /* End of Chart: '<S127>/TSOCDispCalc' */

  /* Update for Delay: '<S128>/Delay' */
  SOC_DW.icLoad = 0U;
  SOC_DW.Delay_DSTATE = get_Vxx_IntgBSOC();
  Set_Vsx_gTSOCDispCalcStartFlag(0U);

  /* SignalConversion: '<S12>/TmpBlkForSigObjICAtTSOCDispCalcOutport1' incorporates:
   *  SignalConversion: '<S12>/TmpBlkForSigObjICAtTSOCDispCalcOutport2'
   */
  Set_Sxx_tsoc_disp(SOC_B.Sxx_tsoc_disp);

  /* End of Outputs for RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_TSOCDispCalcTask_100ms_4_at_outport_1' */
}

/* Model initialize function */
void SOC_initialize(void)
{
  /* Registration code */

  /* initialize error status */
  rtmSetErrorStatus(SOC_M, (NULL));

  /* block I/O */
  (void) memset(((void *) &SOC_B), 0,
                sizeof(B_SOC_T));

  /* states (dwork) */
  (void) memset((void *)&SOC_DW, 0,
                sizeof(DW_SOC_T));

  {
    int16_T S16_PackSOC;

    /* SystemInitialize for RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_SOCInitTask_WkUp_at_outport_1' incorporates:
     *  SubSystem: '<Root>/SOCInitCalc_WkUp1'
     */
    Set_Vsx_gSOCInitCalcStartFlag(0U);

    /* SystemInitialize for Chart: '<S9>/Schedule' incorporates:
     *  SubSystem: '<S9>/SOCInitCalc'
     */
    /* SystemInitialize for Chart: '<S90>/BSOCInit_wkup' incorporates:
     *  SubSystem: '<S95>/Fcn_HLBSOCCalcPackBSOC'
     */
    SOC_Fcn_HLBSOCCalcPackBSOC_Init(&S16_PackSOC);

    /* SystemInitialize for Chart: '<S9>/Schedule' incorporates:
     *  SubSystem: '<S9>/GetNVMInitValue'
     */
    /* SystemInitialize for Chart: '<S89>/HisSumCapInit' */
    SOC_B.Vxx_HisChgSumCap_wkup = 0U;
    SOC_B.Vxx_HisDisChgSumCap_wkup = 0U;

    /* SystemInitialize for Chart: '<S89>/HisCycNumInit1' */
    SOC_B.Vxx_HisSumCycNum_wkup = 0U;
    SOC_B.Vxx_delta_tsoc_disp_wkup = 0U;
    SOC_B.Vxx_CycNum_FCC_wkup = 0U;

    /* SystemInitialize for Chart: '<S89>/SOHInit' */
    SOC_B.Vxx_soh_FCC_Coefficient_wkup = 0U;
    SOC_B.Vxx_soh_FCC_wkup = 0U;

    /* End of SystemInitialize for RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_SOCInitTask_WkUp_at_outport_1' */

    /* SystemInitialize for RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_BSOC_IntgTask_10ms_at_outport_1' incorporates:
     *  SubSystem: '<Root>/Integration_10ms'
     */
    /* SystemInitialize for Chart: '<S7>/Schedule' */
    Set_Vsx_gBSOCIntgStartFlag(0U);

    /* End of SystemInitialize for RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_BSOC_IntgTask_10ms_at_outport_1' */

    /* SystemInitialize for RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_HisCapCalcTask_100ms_1_at_outport_1' incorporates:
     *  SubSystem: '<Root>/HistoryCapacityCalc_100ms'
     */
    Set_Vsx_gHisCapCalcStartFlag(0U);

    /* SystemInitialize for Chart: '<S6>/Schedule' incorporates:
     *  SubSystem: '<S6>/HisSumCapCalc'
     */
    /* SystemInitialize for Chart: '<S61>/Integration' */
    SOC_DW.is_active_c1_SOC = 0U;
    SOC_DW.is_c1_SOC = SOC_IN_NO_ACTIVE_CHILD_i;

    /* SystemInitialize for Chart: '<S62>/Integration' */
    SOC_DW.is_active_c3_SOC = 0U;
    SOC_DW.is_c3_SOC = SOC_IN_NO_ACTIVE_CHILD_i;

    /* End of SystemInitialize for RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_HisCapCalcTask_100ms_1_at_outport_1' */

    /* SystemInitialize for RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_BSOCCalcTask_100ms_2_at_outport_1' incorporates:
     *  SubSystem: '<Root>/BSOCCalc_100ms'
     */
    Set_Vsx_gBSOCCalcStartFlag(0U);

    /* SystemInitialize for Chart: '<S1>/Schedule' incorporates:
     *  SubSystem: '<S1>/BSOCCalc'
     */
    /* InitializeConditions for Delay: '<S16>/Delay' */
    SOC_DW.icLoad_b = 1U;
    SOC_DW.temporalCounter_i1_jw = 0U;
    SOC_DW.is_active_c42_SOC = 0U;
    SOC_DW.is_c42_SOC = SOC_IN_NO_ACTIVE_CHILD_i;
    SOC_DW.SmallCurrentCounter_u32 = 0U;
    SOC_B.Vxx_pack_bsoc_1e5 = 0;
    SOC_B.Vsx_BSOCCorrectionFlag = 0U;
    SOC_B.Vxx_Corrected_tsoc = 0U;

    /* SystemInitialize for Chart: '<S15>/BSOCIntegrationCalc' incorporates:
     *  SubSystem: '<S17>/Fcn_HLBSOCCalcPackBSOC'
     */
    SOC_Fcn_HLBSOCCalcPackBSOC_Init(&S16_PackSOC);

    /* End of SystemInitialize for RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_BSOCCalcTask_100ms_2_at_outport_1' */

    /* SystemInitialize for RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_TSOCCalcTask_100ms_3_at_outport_1' incorporates:
     *  SubSystem: '<Root>/TSOCCalc_100ms'
     */
    /* SystemInitialize for Chart: '<S11>/Schedule' */
    Set_Vsx_gTSOCCalcStartFlag(0U);

    /* End of SystemInitialize for RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_TSOCCalcTask_100ms_3_at_outport_1' */

    /* SystemInitialize for RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_TSOCDispCalcTask_100ms_4_at_outport_1' incorporates:
     *  SubSystem: '<Root>/TSOCDispCalc_100ms'
     */
    Set_Vsx_gTSOCDispCalcStartFlag(0U);

    /* SystemInitialize for Chart: '<S12>/Schedule' incorporates:
     *  SubSystem: '<S12>/TSOCDispCalc'
     */
    /* InitializeConditions for Delay: '<S128>/Delay' */
    SOC_DW.icLoad = 1U;

    /* SystemInitialize for Chart: '<S127>/TSOCDispCalc' */
    SOC_DW.is_active_c22_SOC = 0U;
    SOC_DW.is_c22_SOC = SOC_IN_NO_ACTIVE_CHILD_i;
    SOC_DW.correctTimeCnt = 0U;
    SOC_B.Sxx_tsoc_disp = 0U;

    /* End of SystemInitialize for RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_TSOCDispCalcTask_100ms_4_at_outport_1' */

    /* SystemInitialize for RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_EDVCorrectionTask_100ms_5_at_outport_1' incorporates:
     *  SubSystem: '<Root>/EDVCorrection_100ms'
     */
    Set_Vsx_gEDVCorrectionStartFlag(0U);

    /* SystemInitialize for Chart: '<S4>/Schedule' incorporates:
     *  SubSystem: '<S4>/EDVCorrection'
     */
    /* SystemInitialize for Chart: '<S41>/EDVCorrection' */
    SOC_DW.is_active_c18_SOC = 0U;
    SOC_DW.is_c18_SOC = SOC_IN_NO_ACTIVE_CHILD_i;
    SOC_DW.cnt_50s = 0U;
    SOC_DW.cv_now = 0U;
    SOC_DW.cvChgCnt = 0U;
    SOC_DW.OCVend = 0;
    SOC_DW.cnt_state = 0U;
    SOC_B.Vxx_CV_Est = 0U;

    /* End of SystemInitialize for RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_EDVCorrectionTask_100ms_5_at_outport_1' */

    /* SystemInitialize for RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_CycNumCalcTask_100ms_1_at_outport_1' incorporates:
     *  SubSystem: '<Root>/CycNumCalc_100ms1'
     */
    Set_Vsx_gCycNumCalcStartFlag(0U);

    /* SystemInitialize for Chart: '<S2>/Schedule' incorporates:
     *  SubSystem: '<S2>/CycNumCalc'
     */
    /* InitializeConditions for Delay: '<S33>/Delay' */
    SOC_DW.icLoad_a = 1U;

    /* SystemInitialize for Chart: '<S31>/CycNumCalc' */
    SOC_DW.is_active_c7_SOC = 0U;
    SOC_DW.is_c7_SOC = SOC_IN_NO_ACTIVE_CHILD_i;
    SOC_B.Sxx_delta_tsoc_disp = 0U;

    /* End of SystemInitialize for RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_CycNumCalcTask_100ms_1_at_outport_1' */

    /* SystemInitialize for RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_FCCCalcTask_1s_3_at_outport_1' incorporates:
     *  SubSystem: '<Root>/FCCCalc_1s'
     */
    Set_Vsx_gFCCCalcStartFlag(0U);

    /* SystemInitialize for Chart: '<S5>/Schedule' incorporates:
     *  SubSystem: '<S5>/FCCCalc'
     */
    /* SystemInitialize for Chart: '<S49>/FCCCalc' */
    SOC_DW.temporalCounter_i1_j = 0U;
    SOC_DW.is_active_c33_SOC = 0U;
    SOC_DW.is_c33_SOC = SOC_IN_NO_ACTIVE_CHILD_i;
    SOC_DW.FCC_PackHisChgCap_u32 = 0U;
    SOC_DW.FCC_PackHisDisChgCap_u32 = 0U;
    SOC_DW.WaitFcc_Cnt_u32 = 0U;
    SOC_B.Vsx_Fcc_update_flag = 0U;
    SOC_B.Vxx_Update_FCC = 0U;

    /* End of SystemInitialize for RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_FCCCalcTask_1s_3_at_outport_1' */

    /* SystemInitialize for RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_SOHCalcTask_1s_4_at_outport_1' incorporates:
     *  SubSystem: '<Root>/SOHCalc_1s'
     */
    Set_Vsx_gSOHCalcStartFlag(0U);

    /* SystemInitialize for Chart: '<S10>/Schedule' incorporates:
     *  SubSystem: '<S10>/SOHCalc'
     */
    /* SystemInitialize for Chart: '<S107>/SOH_FCC_Calc' */
    SOC_DW.temporalCounter_i1 = 0U;
    SOC_DW.is_active_c24_SOC = 0U;
    SOC_DW.is_c24_SOC = SOC_IN_NO_ACTIVE_CHILD_i;
    SOC_DW.soh_FCC_u32 = 0U;
    SOC_B.Sxx_soh_FCC = 0U;

    /* SystemInitialize for Chart: '<S111>/CycNum_FccLast' */
    SOC_DW.is_active_c16_SOC = 0U;
    SOC_DW.is_c16_SOC = SOC_IN_NO_ACTIVE_CHILD_i;
    SOC_B.Sxx_CycNum_FCC = 0U;

    /* SystemInitialize for Chart: '<S107>/SOHFCC_CoefficientCalc' */
    SOC_DW.is_active_c23_SOC = 0U;
    SOC_DW.is_c23_SOC = SOC_IN_NO_ACTIVE_CHILD_i;
    SOC_DW.SOH_Cyc_last_u16 = 0U;
    SOC_B.Sxx_soh_FCC_Coefficient = 0U;

    /* End of SystemInitialize for RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_SOHCalcTask_1s_4_at_outport_1' */

    /* SystemInitialize for RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_DataStoreNVMTask_1s_7_at_outport_1' incorporates:
     *  SubSystem: '<Root>/DataStoreNVM_1s'
     */
    Set_Vsx_gDataStoreTaskStartFlag(0U);

    /* SystemInitialize for Chart: '<S3>/Schedule' incorporates:
     *  SubSystem: '<S3>/ResTimeCalc'
     */
    /* SystemInitialize for Chart: '<S35>/DataStoreNVM' */
    SOC_DW.is_active_c36_SOC = 0U;
    SOC_DW.is_c36_SOC = SOC_IN_NO_ACTIVE_CHILD_i;
    SOC_DW.TSOC_disp_Mark_u16 = 0U;
    SOC_DW.PackBSOC_Mark_s16 = 0;

    /* End of SystemInitialize for RootInportFunctionCallGenerator: '<Root>/RootFcnCall_InsertedFor_Fcn_DataStoreNVMTask_1s_7_at_outport_1' */
  }
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
