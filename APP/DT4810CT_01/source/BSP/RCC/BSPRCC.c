//==============================================================================
//				            浙江欣动能源科技有限公司
//                               产品研发部-软件部
//------------------------------------------------------------------------------
//文件名称:
//文件标识:
//摘要:
//------------------------------------------------------------------------------
//当前版本:
//作者:
//完成日期:
//------------------------------------------------------------------------------
//取代版本:
//原作者:
//完成日期:
//==============================================================================
//=============================================================================
//包含的头文件
//=============================================================================
#include "BSPRCC.h"
//=============================================================================================
//声明静态函数
//=============================================================================================
//=============================================================================================
//函数名称	: 
//输入参数	: 
//输出参数	: 
//函数功能	: 
//注意事项	: 
//=============================================================================================
static void SetSysClockByHSI(void);
//=============================================================================================
//函数名称	: 
//输入参数	: 
//输出参数	: 
//函数功能	: 
//注意事项	: 
//=============================================================================================
static void SetSysClockByHSE(void);
//=============================================================================================
//函数名称	: 
//输入参数	: 
//输出参数	: 
//函数功能	: 
//注意事项	: 
//=============================================================================================
static void SetSysClockByMSI(void);
//=============================================================================================
// 函数定义
//=============================================================================================
//=============================================================================================
//函数名称	: 
//输入参数	: 
//输出参数	: 
//函数功能	: 
//注意事项	: 
//=============================================================================================
 void BSP_RCCConfig(void)
 {
    switch(BSP_RCC_OSC_TYPE)
    {
        case e_OSC_INT:
            SetSysClockByHSI();
            break;
        case e_OSC_EXT:
            SetSysClockByHSE();
            break;
    }
//        SetSysClockToPLL();
    RCC_EnableAPB1PeriphClk(RCC_APB1_PERIPH_PWR, ENABLE);   //需要优化
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_3);            
 }
 
//=============================================================================================
//函数名称	: 
//输入参数	: 
//输出参数	: 
//函数功能	: 
//注意事项	: 
//=============================================================================================
void BSP_sysTickConfig(void)
{
    RCC_ClocksType RCC_Clock;

    SysTick_CLKSourceConfig(SysTick_CLKSource_HCLK);
    RCC_GetClocksFreqValue(&RCC_Clock);
    SysTick_Config(RCC_Clock.HclkFreq/1000);
}

//=============================================================================================
//函数名称	:                   需要优化出接口
//输入参数	: 
//输出参数	: 
//函数功能	: 
//注意事项	: 
//=============================================================================================
RCC_ClocksType BSP_GetRccClockFreq(void)
{
    RCC_ClocksType RCC_Clock;
    
    RCC_GetClocksFreqValue(&RCC_Clock);
    
    return RCC_Clock;
}

//=============================================================================================
//函数名称	: 
//输入参数	: 
//输出参数	: 
//函数功能	: 
//注意事项	: 休眠前需要调用，否则一直触发中断
//=============================================================================================
void BSP_stopSysTick(void)
{
    SysTick->CTRL  &= ~SysTick_CTRL_TICKINT_Msk;
} 
//=============================================================================================
//定义静态函数
//=============================================================================================
//=============================================================================================
//函数名称	: 
//输入参数	: 
//输出参数	: 
//函数功能	: 
//注意事项	: 
//=============================================================================================
static void SetSysClockByHSI(void)
{
    u32 pllsrcclk;
    uint32_t pllsrc;
    uint32_t pllmul;
    uint32_t plldiv = RCC_PLLDIVCLK_DISABLE;
    uint32_t latency;
    uint32_t pclk1div, pclk2div;
    uint32_t msi_ready_flag = RESET;
    ErrorStatus HSIStartUpStatus;
    
    pllsrcclk = HSI_VALUE;
    
    /* Enable HSI */
    RCC_ConfigHsi(RCC_HSI_ENABLE);

    /* Wait till HSI is ready */
    HSIStartUpStatus = RCC_WaitHsiStable();

    if (HSIStartUpStatus != SUCCESS)
    {
        SetSysClockByMSI();             //============================================?
        return;
    }
    
    //=============================================================
    //计算倍/分频系数
    switch(BSP_RCC_BUS_FREQ)
    {
        case e_BUS_8M:
            pclk1div = RCC_HCLK_DIV1;       //不分频
            pclk2div = RCC_HCLK_DIV1;       //不分频
            break;
        case e_BUS_16M:
            pclk1div = RCC_HCLK_DIV1;       //不分频
            pclk2div = RCC_HCLK_DIV1;       //不分频
            break;
        case e_BUS_32M:
            pclk1div = RCC_HCLK_DIV2;       //2分频
            pclk2div = RCC_HCLK_DIV1;       //不分频
            break;
        case e_BUS_48M:
            pclk1div = RCC_HCLK_DIV2;       //2分频
            pclk2div = RCC_HCLK_DIV1;       //不分频
            break;
    }
 
    if(pllsrcclk > BUS_FREQ)
    {
        pllsrc = RCC_PLL_HSI_PRE_DIV2;  //2分频
        pllmul = RCC_PLL_MUL_2;         //2倍频
        plldiv = RCC_PLLDIVCLK_ENABLE;  //2分频 
    }
    else if(pllsrcclk == BUS_FREQ)
    {
        pllsrc = RCC_PLL_HSI_PRE_DIV2;  //2分频
        pllmul = RCC_PLL_MUL_2;         //2倍频
        plldiv = RCC_PLLDIVCLK_DISABLE; //不分频 
    }
    else
    {
        if(0 == BUS_FREQ%pllsrcclk)
        {
            pllsrc = RCC_PLL_HSI_PRE_DIV1;  //不分频
            pllmul = BUS_FREQ/pllsrcclk;    //(BUS_FREQ/pllsrcclk)倍频
            pllmul = ((pllmul - 2) << 18);
            plldiv = RCC_PLLDIVCLK_DISABLE; //不分频 
        }
        else
        {
            pllsrc = RCC_PLL_HSI_PRE_DIV2;  //2分频
            pllmul = 2*BUS_FREQ/pllsrcclk;  //2*BUS_FREQ/pllsrcclk倍频
            pllmul = ((pllmul - 2) << 18);
            plldiv = RCC_PLLDIVCLK_DISABLE; //不分频 
        }
    }
    
    /* Cheak if MSI is Ready */
    if(RESET == RCC_GetFlagStatus(RCC_CTRLSTS_FLAG_MSIRD))
    {
        /* Enable MSI and Config Clock */
        RCC_ConfigMsi(RCC_MSI_ENABLE, RCC_MSI_RANGE_4M);
        /* Waits for MSI start-up */
        while(SUCCESS != RCC_WaitMsiStable());

        msi_ready_flag = SET;
    }
    /* Select MSI as system clock source */
    RCC_ConfigSysclk(RCC_SYSCLK_SRC_MSI);
    
    
    //系统时钟与闪存访问时间的比例 0< BUS_FREQ ≤32M设0; 32M< BUS_FREQ ≤64M设1;
    latency = BUS_FREQ/(32000000+1);
    FLASH_SetLatency(latency);
    //AHB预分频：不分频  HCLK = SYSCLK 
    RCC_ConfigHclk(RCC_SYSCLK_DIV1);
    //APB2预分频：必须保证频率不得超过54M
    RCC_ConfigPclk2(pclk2div);
    //APB1预分频：必须保证频率不得超过27M
    RCC_ConfigPclk1(pclk1div);
   
    /* Disable PLL */
    RCC_EnablePll(DISABLE);
    RCC_ConfigPll(pllsrc, pllmul, plldiv);
    /* Enable PLL */
    RCC_EnablePll(ENABLE);
    
    /* Wait till PLL is ready */
    while (RCC_GetFlagStatus(RCC_CTRL_FLAG_PLLRDF) == RESET);
    
    /* Select PLL as system clock source */
    RCC_ConfigSysclk(RCC_SYSCLK_SRC_PLLCLK);
    
    /* Wait till PLL is used as system clock source */
    while (RCC_GetSysclkSrc() != 0x0C);
    
    if(msi_ready_flag == SET)
    {
        /* MSI oscillator OFF */
        RCC_ConfigMsi(RCC_MSI_DISABLE, RCC_MSI_RANGE_4M);
    }
}
    
 

//=============================================================================================
//函数名称	: 
//输入参数	: 
//输出参数	: 
//函数功能	: 
//注意事项	: 
//=============================================================================================
static void SetSysClockByHSE(void)
{
    uint32_t pllsrcclk;
    uint32_t pllsrc;
    uint32_t pllmul;
    uint32_t plldiv = RCC_PLLDIVCLK_DISABLE;
    uint32_t latency;
    uint32_t pclk1div, pclk2div;
    uint32_t msi_ready_flag = RESET;
    ErrorStatus HSEStartUpStatus;
    
    pllsrcclk = HSE_VALUE;
    
    /* Enable HSE */
    RCC_ConfigHse(RCC_HSE_ENABLE);

    /* Wait till HSE is ready */
    HSEStartUpStatus = RCC_WaitHseStable();

    if (HSEStartUpStatus != SUCCESS)
    {
        SetSysClockByMSI();             //============================================?
        return;
    }
    
    //=============================================================
    //计算倍/分频系数
    switch(BSP_RCC_BUS_FREQ)
    {
        case e_BUS_8M:
            pclk1div = RCC_HCLK_DIV1;       //不分频
            pclk2div = RCC_HCLK_DIV1;       //不分频
            break;
        case e_BUS_16M:
            pclk1div = RCC_HCLK_DIV1;       //不分频
            pclk2div = RCC_HCLK_DIV1;       //不分频
            break;
        case e_BUS_32M:
            pclk1div = RCC_HCLK_DIV2;       //2分频
            pclk2div = RCC_HCLK_DIV1;       //不分频
            break;
        case e_BUS_48M:
            pclk1div = RCC_HCLK_DIV2;       //2分频
            pclk2div = RCC_HCLK_DIV1;       //不分频
            break;
    }
 
    if(pllsrcclk > BUS_FREQ)
    {
        pllsrc = RCC_PLL_SRC_HSE_DIV2;  //2分频       ///////////////////////////////////////?
        pllmul = RCC_PLL_MUL_2;         //2倍频
        plldiv = RCC_PLLDIVCLK_ENABLE;  //2分频 
    }
    else if(pllsrcclk == BUS_FREQ)
    {
        pllsrc = RCC_PLL_SRC_HSE_DIV2;  //2分频
        pllmul = RCC_PLL_MUL_2;         //2倍频
        plldiv = RCC_PLLDIVCLK_DISABLE; //不分频 
    }
    else
    {
        if(0 == BUS_FREQ%pllsrcclk)
        {
            pllsrc = RCC_PLL_SRC_HSE_DIV1;  //不分频
            pllmul = BUS_FREQ/pllsrcclk;    //(BUS_FREQ/pllsrcclk)倍频
            pllmul = ((pllmul - 2) << 18);
            plldiv = RCC_PLLDIVCLK_DISABLE; //不分频 
        }
        else
        {
            pllsrc = RCC_PLL_SRC_HSE_DIV2;  //2分频
            pllmul = 2*BUS_FREQ/pllsrcclk;  //2*BUS_FREQ/pllsrcclk倍频
            pllmul = ((pllmul - 2) << 18);
            plldiv = RCC_PLLDIVCLK_DISABLE; //不分频 
        }
    }
    
    /* Cheak if MSI is Ready */
    if(RESET == RCC_GetFlagStatus(RCC_CTRLSTS_FLAG_MSIRD))
    {
        /* Enable MSI and Config Clock */
        RCC_ConfigMsi(RCC_MSI_ENABLE, RCC_MSI_RANGE_4M);
        /* Waits for MSI start-up */
        while(SUCCESS != RCC_WaitMsiStable());

        msi_ready_flag = SET;
    }
    /* Select MSI as system clock source */
    RCC_ConfigSysclk(RCC_SYSCLK_SRC_MSI);
    
    
    //系统时钟与闪存访问时间的比例 0< BUS_FREQ ≤32M设0; 32M< BUS_FREQ ≤64M设1;
    latency = BUS_FREQ/(32000000+1);
    FLASH_SetLatency(latency);
    //AHB预分频：不分频  HCLK = SYSCLK 
    RCC_ConfigHclk(RCC_SYSCLK_DIV1);
    //APB2预分频：必须保证频率不得超过54M
    RCC_ConfigPclk2(pclk2div);
    //APB1预分频：必须保证频率不得超过27M
    RCC_ConfigPclk1(pclk1div);
   
    /* Disable PLL */
    RCC_EnablePll(DISABLE);
    RCC_ConfigPll(pllsrc, pllmul, plldiv);
    /* Enable PLL */
    RCC_EnablePll(ENABLE);
    
    /* Wait till PLL is ready */
    while (RCC_GetFlagStatus(RCC_CTRL_FLAG_PLLRDF) == RESET);
    
    /* Select PLL as system clock source */
    RCC_ConfigSysclk(RCC_SYSCLK_SRC_PLLCLK);
    
    /* Wait till PLL is used as system clock source */
    while (RCC_GetSysclkSrc() != 0x0C);
    
    if(msi_ready_flag == SET)
    {
        /* MSI oscillator OFF */
        RCC_ConfigMsi(RCC_MSI_DISABLE, RCC_MSI_RANGE_4M);
    }
}
 
//=============================================================================================
//函数名称	: 
//输入参数	: 
//输出参数	: 
//函数功能	: 
//注意事项	: 
//=============================================================================================
static void SetSysClockByMSI(void)
{
    if(RESET == RCC_GetFlagStatus(RCC_CTRLSTS_FLAG_MSIRD))
    {
        /* Enable MSI and Config Clock */
        RCC_ConfigMsi(RCC_MSI_ENABLE, RCC_MSI_RANGE_4M);
        /* Waits for MSI start-up */
        while(SUCCESS != RCC_WaitMsiStable());
    }

    /* Enable Prefetch Buffer */
    FLASH_PrefetchBufSet(FLASH_PrefetchBuf_EN);

    /* Select MSI as system clock source */
    RCC_ConfigSysclk(RCC_SYSCLK_SRC_MSI);

    /* Wait till MSI is used as system clock source */
    while (RCC_GetSysclkSrc() != 0x00)
    {
    }

    /* Flash 0 wait state */
    FLASH_SetLatency(FLASH_LATENCY_0);

    /* HCLK = SYSCLK */
    RCC_ConfigHclk(RCC_SYSCLK_DIV1);

    /* PCLK2 = HCLK */
    RCC_ConfigPclk2(RCC_HCLK_DIV1);

    /* PCLK1 = HCLK */
    RCC_ConfigPclk1(RCC_HCLK_DIV1);
}
