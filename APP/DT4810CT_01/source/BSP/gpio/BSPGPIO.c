//=============================================================================
//				           浙江欣动能源科技有限公司
//                          产品研发部-软件部		     
//-----------------------------------------------------------------------------
/********************************************************************************
* @file    BSPGPIO.c
* @author  Benjamin Chen
* @brief   
******************************************************************************
* @attention
*
*
*******************************************************************************/
#include "main.h"
#include "BSPDriver.h"


//const u16 pinTable[16] = 
//{
//    
//}
//******************************************************************************
//name:     void SetSysClockToMSI(void)
//function:  
//input:     
//output:
//author:
//caution:
//******************************************************************************
static void enableGPIOPortClk(GPIO_Module* GPIOx)
{
   
    /* Check the parameters */
    assert_param(IS_GPIO_ALL_PERIPH(GPIOx));

    /* Enable the GPIO Clock */
    if (GPIOx == GPIOA)
    {
        RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOA, ENABLE);
    }		
    else if (GPIOx == GPIOB)
    {
        RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOB, ENABLE);
    }
    else if (GPIOx == GPIOC)
    {
        RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOC, ENABLE);
    }
    else
    {
        if (GPIOx == GPIOD)
        {
            RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOD, ENABLE);
        }
    }
		RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_AFIO,ENABLE);
}
//******************************************************************************
//name:     static void BSP_setAllGPIOAnaInput(void)
//function:  
//input:     
//output:
//author:
//caution:
//******************************************************************************
void BSP_setAllGPIOAnaInput(void)
{
	GPIO_InitType BSP_GPIO_InitStruct;
	
    GPIO_InitStruct(&BSP_GPIO_InitStruct);
	BSP_GPIO_InitStruct.Pin = GPIO_PIN_ALL;
	BSP_GPIO_InitStruct.GPIO_Pull = GPIO_No_Pull;
	BSP_GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Analog;
	BSP_GPIO_InitStruct.GPIO_Slew_Rate = GPIO_Slew_Rate_Low;
  
    BSP_GPIO_InitStruct.GPIO_Alternate = GPIO_NO_AF;
	BSP_GPIO_InitStruct.GPIO_Current = GPIO_DC_2mA;
	
	GPIO_InitPeripheral(GPIOB,&BSP_GPIO_InitStruct); //GPIOB
	
	GPIO_InitPeripheral(GPIOC,&BSP_GPIO_InitStruct); //GPIOC
	
	GPIO_InitPeripheral(GPIOD,&BSP_GPIO_InitStruct); //GPIOD
	
	BSP_GPIO_InitStruct.Pin = (GPIO_PIN_ALL&0x9FFF);
//  GPIO_InitStruct.Pin = (GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_3|GPIO_PIN_4|GPIO_PIN_5|GPIO_PIN_6|GPIO_PIN_7
//                        |GPIO_PIN_8);
	GPIO_InitPeripheral(GPIOA,&BSP_GPIO_InitStruct); //GPIOA
  
//  GPIO_InitStrt.Pin = (GPIO_PIN_13|GPIO_PIN_14);
//  GPIO_InitStrt.GPIO_Mode = GPIO_Mode_AF_PP;
//	GPIO_InitStrt.GPIO_Slew_Rate = GPIO_Slew_Rate_Low;
//	GPIO_InitPeripheral(GPIOA,&GPIO_InitStrt); //GPIOA
	
}
//******************************************************************************
//name: void BSP_SetGPIODir(GPIO_Module* GPIOx,u8 pin, GPIO_PuPdType GPIO_Pull,GPIO_ModeType GPIO_Mode)
//function:  
//input:     
//output:
//author:
//caution:
//******************************************************************************
void BSP_SetGPIODir(GPIO_Module* GPIOx,u8 pin, GPIO_PuPdType GPIO_Pull,GPIO_ModeType GPIO_Mode)
{
      GPIO_InitType GPIO_InitStruct;
  
      enableGPIOPortClk(GPIOx);
			GPIO_InitStruct.GPIO_Slew_Rate = GPIO_Slew_Rate_Low;
			GPIO_InitStruct.Pin = pin;
			GPIO_InitStruct.GPIO_Pull = GPIO_Pull;
			GPIO_InitStruct.GPIO_Mode = GPIO_Mode;
			GPIO_InitPeripheral(GPIOx,&GPIO_InitStruct);
}
//******************************************************************************
//name: void BSP_SetGPIODir(GPIO_Module* GPIOx,u8 pin, GPIO_PuPdType GPIO_Pull,GPIO_ModeType GPIO_Mode)
//function:  
//input:     
//output:
//author:
//caution:
//******************************************************************************
void BSP_ConfigEXTI(GPIO_Module* GPIOx,u16 pin,u32 *extiLine)
{
      //GPIO_InitType GPIO_InitStruct;
      uint8_t PortSource;
      uint8_t PinSource;
      
      if (GPIOx == GPIOA)
      {
          PortSource = GPIOA_PORT_SOURCE;
      }		
      else if (GPIOx == GPIOB)
      {
          PortSource = GPIOB_PORT_SOURCE;
      }
      else if (GPIOx == GPIOC)
      {
          PortSource = GPIOC_PORT_SOURCE;
      }
      else
      {
          if (GPIOx == GPIOD)
          {
              PortSource = GPIOD_PORT_SOURCE;
          }
          else
          {
            return;
          }
      }
      switch(pin)
      {
        case GPIO_PIN_0:
          PinSource =  GPIO_PIN_SOURCE0;
          *extiLine = EXTI_LINE0;
        break;
        case GPIO_PIN_1:
          PinSource =  GPIO_PIN_SOURCE1;
          *extiLine = EXTI_LINE1;
        break;
        case GPIO_PIN_2:
          PinSource =  GPIO_PIN_SOURCE2;
          *extiLine = EXTI_LINE2;
        break;
        case GPIO_PIN_3:
          PinSource =  GPIO_PIN_SOURCE3;
          *extiLine = EXTI_LINE3;
        break;
        case GPIO_PIN_4:
          PinSource =  GPIO_PIN_SOURCE4;
          *extiLine = EXTI_LINE4;
        break;
        case GPIO_PIN_5:
          PinSource =  GPIO_PIN_SOURCE5;
          *extiLine = EXTI_LINE5;
        break;
        case GPIO_PIN_6:
          PinSource =  GPIO_PIN_SOURCE6;
          *extiLine = EXTI_LINE6;
        break;
        case GPIO_PIN_7:
          PinSource =  GPIO_PIN_SOURCE7;
          *extiLine = EXTI_LINE7;
        break;
        case GPIO_PIN_8:
          PinSource =  GPIO_PIN_SOURCE8;
          *extiLine = EXTI_LINE8;
        break;
        case GPIO_PIN_9:
          PinSource =  GPIO_PIN_SOURCE9;
          *extiLine = EXTI_LINE9;
        break;
        case GPIO_PIN_10:
          PinSource =  GPIO_PIN_SOURCE10;
          *extiLine = EXTI_LINE10;
        break;
        case GPIO_PIN_11:
          PinSource =  GPIO_PIN_SOURCE11;
          *extiLine = EXTI_LINE11;
        break;
        case GPIO_PIN_12:
          PinSource =  GPIO_PIN_SOURCE12;
          *extiLine = EXTI_LINE12;
        break;
        case GPIO_PIN_13:
          PinSource =  GPIO_PIN_SOURCE13;
          *extiLine = EXTI_LINE13;
        break;
        case GPIO_PIN_14:
          PinSource =  GPIO_PIN_SOURCE14;
          *extiLine = EXTI_LINE14;
        break;
        case GPIO_PIN_15:
          PinSource =  GPIO_PIN_SOURCE15;
          *extiLine = EXTI_LINE15;
        break;
        default: 
          PinSource =  GPIO_PIN_SOURCE0;
          *extiLine = EXTI_LINE0;
        break;
      }
      GPIO_ConfigEXTILine(PortSource, PinSource);
}
//******************************************************************************
//name:     void BSP_gpioInOutInit(const tGPIOInitType* BSPGPIOInit,u8 len)
//function:  
//input:     
//output:
//author:
//caution:
//******************************************************************************
void BSP_gpioInOutInit(const tGPIOInitType* BSPGPIOInit,u8 len)
{
        GPIO_InitType BSP_GPIO_InitStruct;
        EXTI_InitType EXTI_InitStructure;
        NVIC_InitType NVIC_InitStruct;
        u32 Exti_line = EXTI_LINE0;
        u8 i = 0;
		
		//GPIO_InitStruct.GPIO_Slew_Rate = GPIO_Slew_Rate_Low;
        //BSP_GPIO_InitStruct.GPIO_Current = GPIO_DC_2mA;
		for(i=0;i<len;i++)
		{
			enableGPIOPortClk(BSPGPIOInit[i].GPIOx);
      
            GPIO_InitStruct(&BSP_GPIO_InitStruct);
            BSP_GPIO_InitStruct.Pin = BSPGPIOInit[i].pin;
      
			if(BSPGPIOInit[i].GPIO_Mode==GPIO_Mode_IT_Rising||
				BSPGPIOInit[i].GPIO_Mode==GPIO_Mode_IT_Falling||
				BSPGPIOInit[i].GPIO_Mode==GPIO_Mode_IT_Rising_Falling||
				BSPGPIOInit[i].GPIO_Mode==GPIO_Mode_EVT_Rising||
				BSPGPIOInit[i].GPIO_Mode==GPIO_Mode_EVT_Falling||
				BSPGPIOInit[i].GPIO_Mode==GPIO_Mode_EVT_Rising_Falling)
			{
                    BSP_GPIO_InitStruct.GPIO_Pull = GPIO_No_Pull;
                    BSP_GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_Input;
                    GPIO_InitPeripheral(BSPGPIOInit[i].GPIOx, &BSP_GPIO_InitStruct);

                    BSP_ConfigEXTI(BSPGPIOInit[i].GPIOx,BSP_GPIO_InitStruct.Pin,&Exti_line);

                    /*Configure key EXTI line*/
                    if(BSPGPIOInit[i].GPIO_Mode==GPIO_Mode_IT_Rising||
                      BSPGPIOInit[i].GPIO_Mode==GPIO_Mode_EVT_Rising)
                    {
                        EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising; // EXTI_Trigger_Rising;
                    }
                    else if(BSPGPIOInit[i].GPIO_Mode==GPIO_Mode_IT_Falling||
                      BSPGPIOInit[i].GPIO_Mode==GPIO_Mode_EVT_Falling)
                    {
                        EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;

                    }
                    else
                    {
                        EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising_Falling; // EXTI_Trigger_Rising;
                    }
                    EXTI_InitStructure.EXTI_Line    = Exti_line;
                    EXTI_InitStructure.EXTI_Mode    = EXTI_Mode_Interrupt;

                    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
                    EXTI_InitPeripheral(&EXTI_InitStructure);
        
                    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
                    NVIC_InitStruct.NVIC_IRQChannel = BSPGPIOInit[i].NVIC_IRQChn;
                    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = BSPGPIOInit[i].NVIC_IRQPrio;
                    NVIC_InitStruct.NVIC_IRQChannelSubPriority = BSPGPIOInit[i].NVIC_IRQSubPrio;
                    NVIC_Init(&NVIC_InitStruct);
			}
            else
            {
              
                  BSP_GPIO_InitStruct.GPIO_Slew_Rate = BSPGPIOInit[i].GPIO_Slew_Rate;
                  BSP_GPIO_InitStruct.GPIO_Pull = BSPGPIOInit[i].GPIO_Pull;
                  BSP_GPIO_InitStruct.GPIO_Mode = BSPGPIOInit[i].GPIO_Mode;
                  BSP_GPIO_InitStruct.GPIO_Alternate = BSPGPIOInit[i].GPIO_Alternate;
                  GPIO_InitPeripheral(BSPGPIOInit[i].GPIOx,&BSP_GPIO_InitStruct);
            }
            
            if(BSPGPIOInit[i].GPIO_Mode==GPIO_Mode_Out_PP||
            BSPGPIOInit[i].GPIO_Mode==GPIO_Mode_Out_OD)
            {
              GPIO_WriteBit(BSPGPIOInit[i].GPIOx,BSP_GPIO_InitStruct.Pin,BSPGPIOInit[i].BitCmd);
            }
		}
		
}

//******************************************************************************
//name:     void BSP_GPIOSetPin(GPIO_Module* GPIOx, uint16_t Pin)
//function:  
//input:     
//output:
//author:
//caution:
//******************************************************************************
//void BSP_GPIOAlternatInit(void)
//{
//	
//}


//******************************************************************************
//name:     void BSP_GPIOSetPin(GPIO_Module* GPIOx, uint16_t Pin)
//function:  
//input:     
//output:
//author:
//caution:
//******************************************************************************
//void BSP_GPIOSetPin(GPIO_Module* GPIOx, uint16_t Pin)
//{
//	GPIOx->PBSC = Pin;
//}
//******************************************************************************
//name:     void BSP_GPIOSetPin(GPIO_Module* GPIOx, uint16_t Pin)
//function:  
//input:     
//output:
//author:
//caution:
//******************************************************************************
//void BSP_GPIOResetPin(GPIO_Module* GPIOx, uint16_t Pin)
//{
//	GPIOx->PBC = Pin;
//}



