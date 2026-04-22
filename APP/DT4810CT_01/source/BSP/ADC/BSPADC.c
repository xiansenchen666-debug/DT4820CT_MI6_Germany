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

//=============================================================================================
//包含头文件
//=============================================================================================
#include "BSPADC.h"

//=============================================================================================
//定义全局变量
//=============================================================================================
static const t_ADCInitType tADCInitInfo[NUM_ADC] = 
{   
    #if BSP_ADC_IN1_EN
    {GPIOA, GPIO_PIN_0, ADC_CH_1_PA0},
    #endif
    #if BSP_ADC_IN2_EN
    {GPIOA, GPIO_PIN_1, ADC_CH_2_PA1},
    #endif
    #if BSP_ADC_IN3_EN
    {GPIOA, GPIO_PIN_2, ADC_CH_3_PA2},
    #endif
    #if BSP_ADC_IN4_EN
    {GPIOA, GPIO_PIN_3, ADC_CH_4_PA3},
    #endif
    #if BSP_ADC_IN5_EN
    {GPIOA, GPIO_PIN_4, ADC_CH_5_PA4},
    #endif
    #if BSP_ADC_IN6_EN
    {GPIOA, GPIO_PIN_5, ADC_CH_6_PA5},
    #endif
    #if BSP_ADC_IN7_EN
    {GPIOA, GPIO_PIN_6, ADC_CH_7_PA6},
    #endif
    #if BSP_ADC_IN8_EN
    {GPIOA, GPIO_PIN_7, ADC_CH_8_PA7},
    #endif
    #if BSP_ADC_IN9_EN
    {GPIOB, GPIO_PIN_0, ADC_CH_9_PB0},
    #endif
    #if BSP_ADC_IN10_EN
    {GPIOB, GPIO_PIN_1, ADC_CH_10_PB1},
    #endif
    #if BSP_ADC_IN11_EN
    {GPIOC, GPIO_PIN_0, ADC_CH_11_PC0},
    #endif
    #if BSP_ADC_IN12_EN
    {GPIOC, GPIO_PIN_1, ADC_CH_12_PC1},
    #endif
    #if BSP_ADC_IN13_EN
    {GPIOC, GPIO_PIN_2, ADC_CH_13_PC2},
    #endif
    #if BSP_ADC_IN14_EN
    {GPIOC, GPIO_PIN_3, ADC_CH_14_PC3},
    #endif
    #if BSP_ADC_IN15_EN
    {GPIOC, GPIO_PIN_4, ADC_CH_15_PC4},
    #endif
    #if BSP_ADC_IN16_EN
    {GPIOC, GPIO_PIN_5, ADC_CH_16_PC5},
    #endif
};
static volatile u16 sADCConvertedValues[NUM_ADC] = {0};//ADC采样缓存
u8 sADCWorkState = NO_ACTIVE;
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
void ADC_RCC_Config(void);

//=============================================================================================
//函数名称	: 
//输入参数	: 
//输出参数	: 
//函数功能	: 
//注意事项	: 
//=============================================================================================
void ADC_GPIO_Config(u8 index);

//=============================================================================================
//函数名称	: 
//输入参数	: 
//输出参数	: 
//函数功能	: 
//注意事项	: 
//=============================================================================================
void ADC_DMA_ConfigInit(void);

//=============================================================================================
//函数名称	: 
//输入参数	: 
//输出参数	: 
//函数功能	: 
//注意事项	: 
//=============================================================================================
void ADC_ModeConfig(u8 index);

//=============================================================================================
//函数名称	: static void DataSort(u16 * data, u8 len)
//输入参数	: void
//输出参数	: void
//函数功能	: 排序数组值
//注意事项	:
//=============================================================================================
static void DataSort(u16 * data, u8 len);
    
//=============================================================================================
//函数名称	: static u16 DataFilt(u16 * data, u8 startItem, u8 len)
//输入参数	: *data 	采样数组
//		  			startItem	采样数组中有效数据起始地址
//		  			len		采样数组中有效数据个数
//输出参数	: u16                     返回平均有效值
//函数功能	: 求数组中某位开始的平均值
//注意事项	:
//=============================================================================================
static u16 DataFilt(u16 * data, u8 startItem, u8 len);

//=================================================================================================
// 函数定义
//=================================================================================================
//=============================================================================================
//函数名称	: 
//输入参数	: 
//输出参数	: 
//函数功能	: 
//注意事项	: 
//=============================================================================================
void ADC_DMA_Init()
{
    u8 index;
    
    ADC_RCC_Config();
    
    for(index = 0; index < NUM_ADC; index++)
    {
        ADC_GPIO_Config(index);
        ADC_DMA_ConfigInit();
        ADC_ModeConfig(index);
    }

	sADCWorkState = ACTIVE;
}

//=============================================================================================
//函数名称	: 
//输入参数	: 
//输出参数	: 
//函数功能	: 
//注意事项	: 
//=============================================================================================
u8 ADC_DMA_DeInit(void)
{
    u8 i = 0;
    
    ADC_RCC_Config();
    
    ADC_DeInit(ADC);

    for(i = 0; i < NUM_ADC; i++)
    {
        DMA_DeInit(ADC_DMA_CH);	
    }
	
    sADCWorkState = NO_ACTIVE;
    
    return true;
}

//=============================================================================================
//函数名称	: 
//输入参数	: 
//输出参数	: 
//函数功能	: 
//注意事项	: 
//=============================================================================================
uint8_t GetADCWorkState(void)
{
		return sADCWorkState;
}
//=============================================================================================
//函数名称	: 
//输入参数	: 
//输出参数	: 
//函数功能	: 
//注意事项	: 
//=============================================================================================
u8 ADC_DMA_Start(void)
{
    u16 timeOut = 0;
	
    ADC_EnableDMA(ADC, ENABLE);//使能DMA
    ADC_Enable(ADC, ENABLE);//使能ADC

    while(ADC_GetFlagStatusNew(ADC,ADC_FLAG_RDY) == RESET)//等待ADC准备完毕
    {
        timeOut++;
        if(timeOut > 5000)//1000)
        {
            timeOut = 0;
            return false;
        }
    }
    
    ADC_StartCalibration(ADC);//校准ADC
    
    while(ADC_GetCalibrationStatus(ADC))//等待ADC校准完毕
    {
        timeOut++;
        if(timeOut > 1000)
        {
            timeOut = 0;
            return false;
        }
    }
    ADC_EnableSoftwareStartConv(ADC, ENABLE);//开始转换
    return true;
}

//=============================================================================================
//函数名称	: 
//输入参数	: 
//输出参数	: 
//函数功能	: 
//注意事项	: 
//=============================================================================================
u16 ADC_DMA_GetSampleData(u8 index)
{
    u8 j = 0;
    static u16 tempArrow[7] = {0};
    static u16 tempData = 0;
	
	if(index >= NUM_ADC)
	{
		return tempData;
	}

    for(j = 0; j < 7; j++)
    {
        tempArrow[j] = sADCConvertedValues[index];
    }

    DataSort(tempArrow, 5);
    tempData = DataFilt(tempArrow, 2, 3);		

    return tempData;
}
//=================================================================================================
// 静态函数
//=================================================================================================
//=============================================================================================
//函数名称	: 
//输入参数	: 
//输出参数	: 
//函数功能	: 
//注意事项	: 
//=============================================================================================
void ADC_RCC_Config(void)
{
    RCC_EnableAHBPeriphClk(RCC_AHB_PERIPH_DMA, ENABLE);
		
    #if ADC_GPIOA_EN
    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOA, ENABLE);
    #endif
    #if ADC_GPIOB_EN
    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOB, ENABLE);
    #endif
    #if ADC_GPIOC_EN
    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOC, ENABLE);
    #endif
    
    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_AFIO,ENABLE);
    RCC_EnableAHBPeriphClk(RCC_AHB_PERIPH_ADC, ENABLE);
    ADC_ConfigClk(ADC_CTRL3_CKMOD_AHB, BSP_ADC_DMA_HCLK);
}

//=============================================================================================
//函数名称	: 
//输入参数	: 
//输出参数	: 
//函数功能	: 
//注意事项	: 
//=============================================================================================
void ADC_GPIO_Config(u8 index)
{
    GPIO_InitType GPIO_InitStructure;
    GPIO_InitStruct(&GPIO_InitStructure);

    GPIO_InitStructure.Pin       = tADCInitInfo[index].pin;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Analog;
    GPIO_InitPeripheral(tADCInitInfo[index].gpio, &GPIO_InitStructure);
}

//=============================================================================================
//函数名称	: 
//输入参数	: 
//输出参数	: 
//函数功能	: 
//注意事项	: 
//=============================================================================================
void ADC_DMA_ConfigInit(void)
{
    DMA_InitType DMA_InitStructure;

    DMA_DeInit(ADC_DMA_CH);
    DMA_InitStructure.PeriphAddr     = (uint32_t)&ADC->DAT;
    DMA_InitStructure.MemAddr        = (uint32_t)&sADCConvertedValues;			//配置DMA数据
    DMA_InitStructure.Direction      = DMA_DIR_PERIPH_SRC;
    DMA_InitStructure.BufSize        = NUM_ADC;
    DMA_InitStructure.PeriphInc      = DMA_PERIPH_INC_DISABLE;
    DMA_InitStructure.DMA_MemoryInc  = DMA_MEM_INC_ENABLE;									//使能循环
    DMA_InitStructure.PeriphDataSize = DMA_PERIPH_DATA_SIZE_HALFWORD;
    DMA_InitStructure.MemDataSize    = DMA_MemoryDataSize_HalfWord;
    DMA_InitStructure.CircularMode   = DMA_MODE_CIRCULAR;
    DMA_InitStructure.Priority       = DMA_PRIORITY_LOW;
    DMA_InitStructure.Mem2Mem        = DMA_M2M_DISABLE;
    DMA_Init(ADC_DMA_CH, &DMA_InitStructure);
    DMA_RequestRemap(DMA_REMAP_ADC1, DMA, ADC_DMA_CH, ENABLE);

    DMA_EnableChannel(ADC_DMA_CH, ENABLE);
}

//=============================================================================================
//函数名称	: 
//输入参数	: 
//输出参数	: 
//函数功能	: 
//注意事项	: 
//=============================================================================================
void ADC_ModeConfig(u8 index)
{
    ADC_InitType ADC_InitStructure;

    ADC_InitStructure.MultiChEn      = ENABLE;
    ADC_InitStructure.ContinueConvEn = ENABLE;
    ADC_InitStructure.ExtTrigSelect  = ADC_EXT_TRIGCONV_NONE;
    ADC_InitStructure.DatAlign       = ADC_DAT_ALIGN_R;
    ADC_InitStructure.ChsNumber      = NUM_ADC;
    ADC_Init(ADC, &ADC_InitStructure);

    ADC_ConfigRegularChannel(ADC, tADCInitInfo[index].channel, (index + 1), ADC_SAMP_TIME_239CYCLES5);
}

//=============================================================================================
//函数名称	: static void DataSort(u16 * data, u8 len)
//输入参数	: void
//输出参数	: void
//函数功能	: 排序数组值
//注意事项	:
//=============================================================================================
static void DataSort(u16 * data, u8 len)
{
		s8 i = 0, j = 0;
		u16 temp;

		for(i = 0; i < len ; i++)
		{
				for(j = len - i - 1; j >= 0; j--)	//把最小值排到队首
				{
						if(data[j] > data[j + 1])
						{
								temp = data[j + 1];
								data[j + 1] = data[j];
								data[j] = temp;
						}
				}
		}
}

//=============================================================================================
//函数名称	: static u16 DataFilt(u16 * data, u8 startItem, u8 len)
//输入参数	: *data 	采样数组
//		  			startItem	采样数组中有效数据起始地址
//		  			len		采样数组中有效数据个数
//输出参数	: u16                     返回平均有效值
//函数功能	: 求数组中某位开始的平均值
//注意事项	:
//=============================================================================================
static u16 DataFilt(u16 * data, u8 startItem, u8 len)
{
		u8 i = 0;
		u32 Sum = 0;
		u16 Avg = 0;

		for(i = startItem; i < (startItem + len); i++)
		{
				Sum += data[i];
		}

		Avg = Sum / len;
		return Avg;
}
