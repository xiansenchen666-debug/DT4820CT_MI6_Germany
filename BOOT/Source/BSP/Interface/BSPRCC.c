//======================================Copyright(c)===========================================
//                               欣动能源科技股份有限公司
//                                      产品研发部
//                                      软件部 
//--------------------------------------文件信息-----------------------------------------------
//文件名:  BSPRCC.c
//创建人:  谢皓文
//时  间:  
//功  能:  RCC时钟驱动模块
//说  明:  对RCC时钟控制的一些操作
//=============================================================================================

//=============================================================================================
//包含头文件
//=============================================================================================

#include "BSPRCC.h"

//=============================================================================================
//定义全局变量
//=============================================================================================

//============================================================================s=================
//声明静态函数
//=============================================================================================
static void SysClockToPLLInit(void);
static void SetSysClockToMSI(void);

//=============================================================================================
//定义接口函数
//=============================================================================================		
//=============================================================================================
//函数名称	: void SysClockToPLLInit(void)
//输入参数	: void
//输出参数	: void
//返回值		：void
//函数功能	: PLL时钟初始化为系统时钟
//注意事项	:  
//=============================================================================================
void RCCPllInit(void)
{
          SysClockToPLLInit();
          RCC_EnableAPB1PeriphClk(RCC_APB1_PERIPH_PWR, ENABLE);
          NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);
}

//=============================================================================================
//静态函数定义
//=============================================================================================		
//=============================================================================================
//函数名称	: static void SysClockToPLLInit(void)
//输入参数	: void
//输出参数	: void
//返回值		：void
//函数功能	: PLL时钟初始化为系统时钟
//注意事项	:  
//=============================================================================================
static void SysClockToPLLInit(void)
{
   ErrorStatus HSEStartUpStatus = ERROR; 
    uint32_t msi_ready_flag = RESET;
    /* Enable HSE */
    RCC_ConfigHse(RCC_HSE_ENABLE);

    /* Wait till HSE is ready */
    HSEStartUpStatus = RCC_WaitHseStable();
    if (HSEStartUpStatus == SUCCESS)
    {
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

        FLASH_SetLatency(FLASH_LATENCY_1);

        /* HCLK = SYSCLK */
        RCC_ConfigHclk(RCC_SYSCLK_DIV1);

        /* PCLK2 = HCLK */
        RCC_ConfigPclk2(RCC_HCLK_DIV1);

        /* PCLK1 = HCLK */
        RCC_ConfigPclk1(RCC_HCLK_DIV2);

        /* Disable PLL */
        RCC_EnablePll(DISABLE);

        RCC_ConfigPll(RCC_PLL_SRC_HSE_DIV1, RCC_PLL_MUL_2, RCC_PLLDIVCLK_DISABLE);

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
    else
    {
        /* Go to infinite loop */
        SetSysClockToMSI();
    }
}

//=============================================================================================
//函数名称	: static void SetSysClockToMSI(void)
//输入参数	: void
//输出参数	: void
//返回值		：void
//函数功能	: 设置系统时钟为MSI
//注意事项	:  
//=============================================================================================
static void SetSysClockToMSI(void)
{
    uint32_t msi_ready_flag = RESET;
		ErrorStatus HSIStartUpStatus;

    RCC_EnableHsi(ENABLE);

    /* Wait till HSI is ready */
    HSIStartUpStatus = RCC_WaitHsiStable();

    if (HSIStartUpStatus == SUCCESS)
    {
        /* Enable Prefetch Buffer */
        FLASH_PrefetchBufSet(FLASH_PrefetchBuf_EN);

        if(((*(__IO uint8_t*)((UCID_BASE + 0x2))) == 0x01)
        || ((*(__IO uint8_t*)((UCID_BASE + 0x2))) == 0x11)
        || ((*(__IO uint8_t*)((UCID_BASE + 0x2))) == 0xFF))
        {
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

            /* Disable PLL */
            RCC_EnablePll(DISABLE);

            RCC_ConfigPll(RCC_PLL_HSI_PRE_DIV2, RCC_PLL_MUL_2, RCC_PLLDIVCLK_DISABLE);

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
        else
        {
            /* Select HSI as system clock source */
            RCC_ConfigSysclk(RCC_SYSCLK_SRC_HSI);

            /* Wait till HSI is used as system clock source */
            while (RCC_GetSysclkSrc() != 0x04)
            {
            }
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
    else
    {
        /* If HSI fails to start-up, the application will have wrong clock
           configuration. User can add here some code to deal with this error */
				SetSysClockToMSI();
    }
}
