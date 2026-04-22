#ifndef __SOC_MIDDLEWARE_H
#define __SOC_MIDDLEWARE_H

#include"CommonHead.h"

void DiscSopTask100ms(void);
void ChrgSopTask100ms(void);
/********************************************************************************************************************
 * @name       ChargerMessageDeal
 * @param      None
 * @return
 * @retval
 * @brief     处理发送给充电器的信息
 * @attention
 * @author     赵宇涵
 *******************************************************************************************************************/
void ChargerMessageDeal(void);

#endif
