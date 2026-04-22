/****************************************************************************************
 *                                  包含文件
 ***************************************************************************************/
#include "Queue.h"


/****************************************************************************************
 *                                  变量定义
 ***************************************************************************************/


/****************************************************************************************
 *                                  函数定义
 ***************************************************************************************/
/***************************************************************
 * 函数名称: RB_Init   
 * 函数功能: 初始化循环缓冲队列
 * 输入参数: pRB    队列指针
 *           pData  数据缓冲区指针
 *           unitsz 单元所占字节
 *           qt     单元个数
 * 输出参数: 无
 * 返回类型: uint8_t(0:失败 1:成功)
 * 备注说明: 无
 **************************************************************/
uint8_t RB_Init(RingBufType *pRB, uint8_t *pData, uint8_t unitsz, uint8_t qt)
{
    pRB->rp = 0;
    pRB->wp = 0;
    pRB->unitsz = unitsz;
    pRB->qt = qt;
    pRB->pData = pData;

    return 1;
}

/***************************************************************
 * 函数名称: RB_IsBufEmpty   
 * 函数功能: 检查循环缓冲队列是否为空
 * 输入参数: pRB    队列指针
 * 输出参数: 无
 * 返回类型: uint8_t(0:队列非空 1:队列空)
 * 备注说明: 无
 **************************************************************/
uint8_t RB_IsBufEmpty(RingBufType *pRB)
{
    if(pRB->rp == pRB->wp)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

/***************************************************************
 * 函数名称: RB_IsBufFull   
 * 函数功能: 检查循环缓冲队列是否为满
 * 输入参数: pRB    队列指针
 * 输出参数: 无
 * 返回类型: uint8_t(0:队列未满 1:队列满)
 * 备注说明: 无
 **************************************************************/
uint8_t RB_IsBufFull(RingBufType *pRB)
{
    if(((pRB->wp + 1) % pRB->qt) == pRB->rp)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

/***************************************************************
 * 函数名称: RB_Write   
 * 函数功能: 写循环缓冲队列
 * 输入参数: pRB    队列指针
 *           pUnit  单元指针
 * 输出参数: 无
 * 返回类型: uint8_t(0:失败 1:成功)
 * 备注说明: 无
 **************************************************************/
uint8_t RB_Write(RingBufType *pRB,void *pUnit)
{
    uint8_t flag = 0;
    uint8_t i = 0;
    uint8_t *pStart = (void*)0;
    uint8_t *pData = (uint8_t*)pUnit;

    flag = RB_IsBufFull(pRB);
    if(0 == flag)
    {
        if(((void *)0) != pUnit)
        {
            pStart = pRB->pData + pRB->wp * pRB->unitsz;
            for(i = 0; i < pRB->unitsz; i++) 
            {
                *(pStart+i) = *(pData+i);
            }

            pRB->wp = (uint8_t)((pRB->wp + 1)%(pRB->qt));
        }

        return 1;
    }
    else
    {
        return 0;
    }
}

/***************************************************************
 * 函数名称: RB_Read   
 * 函数功能: 读循环缓冲队列
 * 输入参数: pRB    队列指针
 * 输出参数: pUnit  单元指针
 * 返回类型: uint8_t(0:失败 1:成功)
 * 备注说明: 无
 **************************************************************/
uint8_t RB_Read(RingBufType *pRB, void *pUnit)
{
    uint8_t flag = 0;
    uint8_t i = 0;
    uint8_t *pStart = (void*)0;
    uint8_t *pData = (uint8_t*)pUnit; 

    flag = RB_IsBufEmpty(pRB);
    if(0 == flag)
    {
        if(((void *) 0) != pUnit)
        {
            pStart = pRB->pData + pRB->rp * pRB->unitsz;
            for(i = 0; i < pRB->unitsz; i++)
            {
                *(pData+i) = *(pStart+i);
            }
        }
        
        pRB->rp = (uint8_t)((pRB->rp + 1)%(pRB->qt));

        return 1;
    }
    else
    {
        return 0;
    }
}

/***************************************************************
 * 函数名称: RB_GetNumOfElements  
 * 函数功能: 获取有效元素的个数
 * 输入参数: pRB    队列指针
 * 输出参数: 无
 * 返回类型: uint8_t
 * 备注说明: 无
 **************************************************************/
uint8_t RB_GetNumOfElements(RingBufType *pRB)
{
    return (uint8_t)((pRB->wp + pRB->qt - pRB->rp) % pRB->qt);
}

/***************************************************************
 * 函数名称: RB_GetElement
 * 函数功能: 获取指定的元素
 * 输入参数: pRB    队列指针
 *           index  索引
 * 输出参数: pUint  单元指针
 * 返回类型: uint8_t(0:失败 1:成功)
 * 备注说明: 无
 **************************************************************/
uint8_t RB_GetElement(RingBufType *pRB, uint8_t index, void *pUnit)
{
    uint8_t flag = 0;
    uint8_t i = 0;
    uint8_t rp = 0;
    uint8_t *pStart = (void*)0;
    uint8_t *pData = (uint8_t*)pUnit; 

    flag = RB_IsBufEmpty(pRB);
    if(0 == flag)
    {
        rp = (uint8_t)((pRB->rp + index) % pRB->qt);
        pStart = pRB->pData + rp * pRB->unitsz;
        for(i = 0; i < pRB->unitsz; i++)
        {
            *(pData+i) = *(pStart+i);
        }

        return 1;
    }
    else
    {
        return 0;
    }
}

/***************************************************************
 * 函数名称: RB_GetElement
 * 函数功能: 删除指定的元素
 * 输入参数: pRB    队列指针
 *           index  索引
 * 输出参数: 无
 * 返回类型: uint8_t(0:失败 1:成功)
 * 备注说明: 无
 **************************************************************/
uint8_t RB_DelElement(RingBufType *pRB, uint8_t index)
{
    uint8_t flag = 0;
    uint8_t length = 0;
    uint8_t i = 0;
    uint8_t j = 0;
    uint8_t srcIndex = 0;
    uint8_t destIndex = 0;
    uint8_t *pSrc = (uint8_t*)0;
    uint8_t *pDest = (uint8_t*)0; 

    flag = RB_IsBufEmpty(pRB);
    if(0 == flag)
    {
        length = RB_GetNumOfElements(pRB);
        for(i = (uint8_t)(index + 1); i < length; i++)
        {
            srcIndex = (uint8_t)((pRB->rp + i) % pRB->qt);
            pSrc = pRB->pData + srcIndex * pRB->unitsz;
            destIndex = (uint8_t)((pRB->rp + i - 1) % pRB->qt);
            pDest = pRB->pData + destIndex * pRB->unitsz;
            for(j = 0; j < pRB->unitsz; j++)
            {
                *(pDest+j) = *(pSrc+j);
            }   
        }

        if(i <= length)
        {
            pRB->wp = (uint8_t)((pRB->qt + pRB->wp - 1)%(pRB->qt));
        }

        return 1;
    }
    else
    {
        return 0;
    }
}


