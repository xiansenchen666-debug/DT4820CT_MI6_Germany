#ifndef _QUEUE_H
#define _QUEUE_H

#ifdef __cplusplus
extern "C" {
#endif

/****************************************************************************************
 *                                  包含文件
 ***************************************************************************************/
#include "n32l40x.h"

/****************************************************************************************
 *                                  参数定义
 ***************************************************************************************/



/****************************************************************************************
 *                                  类型定义
 ***************************************************************************************/
typedef struct
{
    uint8_t *pData;
    uint8_t rp;
    uint8_t wp;
    uint8_t unitsz;
    uint8_t qt;
} RingBufType;

/****************************************************************************************
 *                                  函数声明
 ***************************************************************************************/
uint8_t RB_Init(RingBufType * pRB, uint8_t *pData, uint8_t unitsz, uint8_t qt);
uint8_t RB_Write(RingBufType *pRB, void *pUnit);
uint8_t RB_Read(RingBufType *pRB,void *pUnit);
uint8_t RB_GetNumOfElements(RingBufType *pRB);
uint8_t RB_GetElement(RingBufType *pRB, uint8_t index, void *pUnit);
uint8_t RB_DelElement(RingBufType *pRB, uint8_t index);

#ifdef __cplusplus
}
#endif

#endif


