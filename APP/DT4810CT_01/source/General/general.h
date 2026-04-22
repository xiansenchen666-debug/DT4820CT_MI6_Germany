/********************************************************************************
* @file    general.h
* @author  Benjamin Chen
* @brief   
******************************************************************************
* @attention
*
*
*******************************************************************************/
#ifndef  GENERAL_H
#define  GENERAL_H

#include <string.h>
//#include "data_typedef.h"
#include "n32l40x.h"

#ifndef TRUE
#define TRUE       1
#endif
#ifndef FALSE
#define FALSE      0 
#endif

#ifndef NULL
#define NULL       ((void *) 0)
#endif

#ifndef ACTIVE
#define ACTIVE     1
#endif
#ifndef NO_ACTIVE
#define NO_ACTIVE  0
#endif

#ifndef CONNECT
#define CONNECT    1
#endif
#ifndef CUT
#define CUT        0
#endif

//#ifndef ENABLE
//#define ENABLE     1
//#endif
//#ifndef DISABLE
//#define DISABLE    0
//#endif

#ifndef START
#define START      1
#endif
#ifndef END
#define END        0
#endif

#ifndef OUTPUT
#define OUTPUT     1
#endif
#ifndef INPUT
#define INPUT      0
#endif

#ifndef LOW        
#define LOW        0
#endif
#ifndef HIGH
#define HIGH       1
#endif

#ifndef   ON
#define   ON       1
#endif

#ifndef	  OFF
#define   OFF      0
#endif

//============================================================================
//                            宏函数定义
//============================================================================
//位操作
#define SETBIT(x, y)            ((x) |= (1 << (y)))
#define CLRBIT(x, y)            ((x) &= ~(1 << (y)))
#define GETBIT(x, y)            (((x) >> (y)) & 0x01)
#define WRTBIT(x, y, z)						((x) = (y << (z)))

#define SETBIT16(x, y)          ((x) |= ((u16)1 << (y)))
#define CLRBIT16(x, y)          ((x) &= ~((u16)1 << (y)))
#define GETBIT16(x, y)          (((x) >> (y)) & 0x0001)

#define SETBIT32(x, y)          ((x) |= ((u32)1 << (y)))
#define CLRBIT32(x, y)          ((x) &= ~((u32)1 << (y)))
#define GETBIT32(x, y)          (((x) >> (y)) & 0x00000001)
#define IsEqual(x, y)           ((x) == (y))
#define IsNotEqual(a,b)         ((a)!=(b))  //a不等于b返回1 否则返回0

#define IsInside(x1, x, x2)     (((x1) <= (x)) && ((x) <= (x2)))
#define ABS(x, y)               ((x) > (y) ? ((x) - (y)) : ((y) - (x)))

#define Delay_ms(count)         {gTimeCnt = 0;while(count > gTimeCnt);}
#define Delay(time)             {volatile u32 CntDly = time; while(CntDly--);}


extern u16 crc_ccitt(unsigned char *q, u16 len);


#endif
