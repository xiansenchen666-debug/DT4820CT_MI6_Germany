//=============================================================================
//				           浙江欣动能源科技有限公司
//                          产品研发部-软件部		     
//-----------------------------------------------------------------------------
/********************************************************************************
* @file    BSPI2C.c
* @author  Benjamin Chen
* @brief   
******************************************************************************
* @attention
*
*
*******************************************************************************/
#include "main.h"
#include "BSPI2C.h"
#include "BSPDriver.h"
#include "BSPCriticalZoom.h"
#include "msp_hwi2c.h"
uint8_t flag_i2c1_slave_error = 0;
uint8_t I2CDataReadFlag = 0;
uint16_t I2CComErrCnt = 0;

#pragma pack(1)
struct BSP_I2CStateType
{
    u8 I2C1_State:4;
    u8 I2C2_State:4;
};
#pragma pack()
static struct BSP_I2CStateType BSP_I2CState;
#define I2C1_State 	BSP_I2CState.I2C1_State
#define I2C2_State 	BSP_I2CState.I2C2_State
#define GET_I2C_STATE(I2Cx)  (I2Cx==I2C1)?I2C1_State:I2C2_State

static u8 I2CErr = 0;
RingBufType   QueUnit;
BSP_I2CRecvTypeDef RecvUnit;
BSP_I2CRecvTypeDef RecvBuf[RECVBUFLEN];
u8 I21_ERR_StatusFlg = 0;		//I2C1通讯错误标志

#if 0
 u32 IICERREvent = 0 ;
 u32 IICEVEN = 0;
 u8  IICerrTimes = 0 ;
 u8  IICTimes = 0;
 #endif
//#define DEMODEBUG
#define I2CT_FLAG_TIMEOUT ((uint32_t)0x1000)
#define I2CT_LONG_TIMEOUT ((uint32_t)(I2CT_FLAG_TIMEOUT))

//const GPIO_InitType I2c1_Slave_SDAInit =
//{
//	GPIO_PIN_7, GPIO_DC_2mA, GPIO_Slew_Rate_High, GPIO_Pull_Up, GPIO_Mode_AF_OD, GPIO_AF1_I2C1
//};

//const GPIO_InitType I2c1_Slave_SCLInit =
//{
//	GPIO_PIN_6, GPIO_DC_2mA, GPIO_Slew_Rate_High, GPIO_Pull_Up, GPIO_Mode_AF_OD, GPIO_AF1_I2C1
//};
#ifdef DEMODEBUG
const tGPIOInitType  I2C1_SDAInit =
{
    GPIOB, GPIO_PIN_9, GPIO_Pull_Up, GPIO_Mode_AF_OD,Bit_RESET, GPIO_AF4_I2C1, GPIO_Slew_Rate_Low,  0, 0, 0
};
const tGPIOInitType  I2C1_SCLInit =
{
    GPIOB, GPIO_PIN_8, GPIO_Pull_Up, GPIO_Mode_AF_OD,Bit_RESET, GPIO_AF4_I2C1, GPIO_Slew_Rate_Low,  0, 0, 0
};
#else
const tGPIOInitType  I2C1_SDAInit =
{
    GPIOB, GPIO_PIN_9, GPIO_Pull_Up, GPIO_Mode_AF_OD,Bit_RESET, GPIO_AF4_I2C1, GPIO_Slew_Rate_High,  0, 0, 0
};
const tGPIOInitType  I2C1_SCLInit =
{
    GPIOB, GPIO_PIN_8, GPIO_Pull_Up, GPIO_Mode_AF_OD,Bit_RESET, GPIO_AF4_I2C1, GPIO_Slew_Rate_High,  0, 0, 0
};
#endif

const tGPIOInitType  I2C2_SDAInit =
{
    GPIOA, GPIO_PIN_10,GPIO_Pull_Up, GPIO_Mode_AF_OD,Bit_SET, GPIO_AF6_I2C2, GPIO_Slew_Rate_High,  0, 0, 0
};
const tGPIOInitType  I2C2_SCLInit =
{
    GPIOA, GPIO_PIN_9, GPIO_Pull_Up, GPIO_Mode_AF_OD,Bit_SET, GPIO_AF6_I2C2, GPIO_Slew_Rate_High,  0, 0, 0
};
//******************************************************************************
//name:     void SetSysClockToMSI(void)
//function:
//input:
//output:
//author:
//caution:
//******************************************************************************
BSP_StatusTypeDef BSP_I2CInit(I2C_Module* I2Cx,I2C_InitType* I2C_InitStruct)
{
    I2C_InitType i2c1_master;

    if(I2Cx== NULL || I2C_InitStruct == NULL)
    {
        return(BSP_ERROR);
    }
    if(I2Cx == I2C1)
    {
        RCC_EnableAPB1PeriphClk(RCC_APB1_PERIPH_I2C1, ENABLE);
    }
    else if(I2Cx == I2C2)
    {
        RCC_EnableAPB1PeriphClk(RCC_APB1_PERIPH_I2C2, ENABLE);
    }
    else
    {
        return(BSP_ERROR);
    }
    I2C_DeInit(I2Cx);
    i2c1_master.BusMode     = I2C_InitStruct->BusMode;
    i2c1_master.FmDutyCycle = I2C_InitStruct->FmDutyCycle;
    i2c1_master.OwnAddr1    = I2C_InitStruct->OwnAddr1;
    i2c1_master.AckEnable   = I2C_InitStruct->AckEnable;
    i2c1_master.AddrMode    = I2C_InitStruct->AddrMode;
    i2c1_master.ClkSpeed    = I2C_InitStruct->ClkSpeed; // 100000 100K

    I2C_Init(I2Cx, &i2c1_master);
    I2C_Enable(I2Cx, ENABLE);
//		if(I2Cx == I2C1)
//		{
//			I2C1_State = BSP_I2C_STATE_READY;
//		}
//		else
//		{
//			I2C2_State = BSP_I2C_STATE_READY;
//		}
    return(BSP_OK);
}

/**
 * @brief  i2c slave Interrupt configuration
 * @param ch I2C channel
 */
void NVIC_ConfigurationSlave(uint8_t ch)
{
    NVIC_InitType NVIC_InitStructure;
    if (ch == 1)
    {
        NVIC_InitStructure.NVIC_IRQChannel = I2C1_EV_IRQn;
    }
    if (ch == 2)
    {
        NVIC_InitStructure.NVIC_IRQChannel = I2C2_EV_IRQn;
    }
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 4;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
    if (ch == 1)
    {
        NVIC_InitStructure.NVIC_IRQChannel = I2C1_ER_IRQn; // test err
    }
    if (ch == 2)
    {
        NVIC_InitStructure.NVIC_IRQChannel = I2C2_ER_IRQn; // test err
    }
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 3;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}

//******************************************************************************
//name: BSP_StatusTypeDef BSP_I2CMenWrite(I2C_Module* I2Cx,u8 DevAddress,u8 MenAddress,u8 *pData,u8 size)
//function:
//input:
//output:
//author:
//caution:
//******************************************************************************
BSP_StatusTypeDef BSP_I2CMenWrite(I2C_Module* I2Cx,u8 DevAddress,u8 MenAddress,u8 *pData,u8 size)
{
    uint8_t* sendBufferPtr = pData;
    __IO uint32_t I2CTimeout;
    static u8 test;
    if(I2C_GetFlag(I2Cx, I2C_FLAG_BUSY))
    {
        test++;
    }

    I2CTimeout = I2CT_LONG_TIMEOUT;
    if(I2Cx== NULL)
    {
        return(BSP_ERROR);
    }
    I2C_ConfigAck(I2Cx, ENABLE);
    //I2C_Enable(I2Cx, ENABLE);
    while (I2C_GetFlag(I2Cx, I2C_FLAG_BUSY))
    {
        if ((I2CTimeout--) == 0)
        {
            return(BSP_BUSY);
        }
    };
    /*使能I2C，产生开始信号*/
    I2C_GenerateStart(I2Cx, ENABLE);
    I2CTimeout = I2CT_LONG_TIMEOUT;
    while (!I2C_CheckEvent(I2Cx, I2C_EVT_MASTER_MODE_FLAG)) // EV5
    {
        if ((I2CTimeout--) == 0)
        {
            I2C_GenerateStop(I2Cx, ENABLE);
            return(BSP_TIMEOUT);
        }
    };
    /*transfer slave address*/
    I2C_SendAddr7bit(I2Cx, DevAddress, I2C_DIRECTION_SEND);
    I2CTimeout = I2CT_LONG_TIMEOUT;
    while (!I2C_CheckEvent(I2Cx, I2C_EVT_MASTER_TXMODE_FLAG)) // EV6
    {
        if(SET==I2C_GetFlag(I2Cx,I2C_FLAG_ACKFAIL|I2C_FLAG_TIMOUT))
        {
            I2C_GenerateStop(I2Cx, ENABLE);
            I2C_ClrFlag(I2Cx,I2C_FLAG_ACKFAIL|I2C_FLAG_TIMOUT);
            return(BSP_ERROR);
        }
        if ((I2CTimeout--) == 0)
        {
            I2C_GenerateStop(I2Cx, ENABLE);
            return(BSP_TIMEOUT);
        }
    };
    /*transfer MEN address*/
    I2C_SendData(I2Cx, MenAddress);
    I2CTimeout = I2CT_LONG_TIMEOUT;
    while (!I2C_CheckEvent(I2Cx, I2C_EVT_MASTER_DATA_SENDING)) // EV8
    {
        if(SET==I2C_GetFlag(I2Cx,I2C_FLAG_ACKFAIL|I2C_FLAG_TIMOUT))
        {
            I2C_GenerateStop(I2Cx, ENABLE);
            I2C_ClrFlag(I2Cx,I2C_FLAG_ACKFAIL|I2C_FLAG_TIMOUT);
            return(BSP_ERROR);
        }
        if ((I2CTimeout--) == 0)
        {
            I2C_GenerateStop(I2Cx, ENABLE);
            return(BSP_TIMEOUT);
        }
    };

    /*transfer data*/
    while (size-- > 0)
    {
        I2C_SendData(I2Cx, *sendBufferPtr);
        sendBufferPtr++;
        I2CTimeout = I2CT_LONG_TIMEOUT;
        while (!I2C_CheckEvent(I2Cx, I2C_EVT_MASTER_DATA_SENDED)) // EV8
        {
            if(SET==I2C_GetFlag(I2Cx,I2C_FLAG_ACKFAIL|I2C_FLAG_TIMOUT))
            {
                I2C_GenerateStop(I2Cx, ENABLE);
                I2C_ClrFlag(I2Cx,I2C_FLAG_ACKFAIL|I2C_FLAG_TIMOUT);
                return(BSP_ERROR);
            }
            if ((I2CTimeout--) == 0)
            {
                I2C_GenerateStop(I2Cx, ENABLE);
                return(BSP_TIMEOUT);
            }
        };
    };
    I2C_GenerateStop(I2Cx, ENABLE);
    return(BSP_OK);
}

//******************************************************************************
//name: BSP_StatusTypeDef BSP_I2CMenWrite(I2C_Module* I2Cx,u8 DevAddress,u8 MenAddress,u8 *pData,u8 size)
//function:
//input:
//output:
//author:
//caution:
//******************************************************************************
BSP_StatusTypeDef  BSP_I2CMenRead(I2C_Module* I2Cx,u8 DevAddress,u8 MenAddress,u8 *pData,u8 size)
{
    uint8_t* recvBufferPtr = pData;
    __IO uint32_t I2CTimeout;

    if(I2Cx== NULL)
    {
        return(BSP_ERROR);
    }
    //I2C_Enable(I2Cx, ENABLE);
    //DevAddress = DevAddress<<1;
    I2CTimeout = I2CT_LONG_TIMEOUT;
    while (I2C_GetFlag(I2Cx, I2C_FLAG_BUSY))
    {
        if ((I2CTimeout--) == 0)
        {
            return(BSP_TIMEOUT);
        }
    }
    /** Send START condition */
    I2C_GenerateStart(I2Cx, ENABLE);
    /** Test on EV5 and clear it */
    I2CTimeout = I2CT_LONG_TIMEOUT;
    while (!I2C_CheckEvent(I2Cx, I2C_EVT_MASTER_MODE_FLAG))
    {
        if ((I2CTimeout--) == 0)
        {
            I2C_GenerateStop(I2Cx, ENABLE);
            return(BSP_TIMEOUT);

        }
    }
    /** Send  address for write */
    I2C_SendAddr7bit(I2Cx, DevAddress, I2C_DIRECTION_SEND);
    I2C_ClrIntPendingBit(I2Cx,I2C_INT_ACKFAIL);
    /** Test on EV6 and clear it */
    I2CTimeout = I2CT_LONG_TIMEOUT;
    while (!I2C_CheckEvent(I2Cx, I2C_EVT_MASTER_TXMODE_FLAG))
    {
        if(SET==I2C_GetFlag(I2Cx,I2C_FLAG_ACKFAIL|I2C_FLAG_TIMOUT))
        {
            I2C_GenerateStop(I2Cx, ENABLE);
            I2C_ClrFlag(I2Cx,I2C_FLAG_ACKFAIL|I2C_FLAG_TIMOUT);
            return(BSP_ERROR);
        }
        if ((I2CTimeout--) == 0)
        {
            I2C_GenerateStop(I2Cx, ENABLE);
            return(BSP_TIMEOUT);

        }
    }
    /** Clear EV6 by setting again the PE bit */
    I2C_Enable(I2Cx, ENABLE);
    /** Send the MEM address to write to */
    I2C_SendData(I2Cx, MenAddress);
    /** Test on EV8 and clear it */
    I2CTimeout = I2CT_LONG_TIMEOUT;
    while (!I2C_CheckEvent(I2Cx, I2C_EVT_MASTER_DATA_SENDED))
    {
        if(SET==I2C_GetFlag(I2Cx,I2C_FLAG_ACKFAIL|I2C_FLAG_TIMOUT))
        {
            I2C_GenerateStop(I2Cx, ENABLE);
            I2C_ClrFlag(I2Cx,I2C_FLAG_ACKFAIL|I2C_FLAG_TIMOUT);
            return(BSP_ERROR);
        }
        if ((I2CTimeout--) == 0)
        {
            I2C_GenerateStop(I2Cx, ENABLE);
            return(BSP_TIMEOUT);

        }
    }
    /** Send STRAT condition a second time */
    I2C_GenerateStart(I2Cx, ENABLE);
    /** Test on EV5 and clear it */
    I2CTimeout = I2CT_LONG_TIMEOUT;
    while (!I2C_CheckEvent(I2Cx, I2C_EVT_MASTER_MODE_FLAG))
    {
        if ((I2CTimeout--) == 0)
        {
            I2C_GenerateStop(I2Cx, ENABLE);
            return(BSP_TIMEOUT);

        }
    }
    /** Send EEPROM address for read */
    I2C_SendAddr7bit(I2Cx, DevAddress, I2C_DIRECTION_RECV);
    /* Test on EV6 and clear it */
    I2CTimeout = I2CT_LONG_TIMEOUT;
    while (!I2C_GetFlag(I2Cx, I2C_FLAG_ADDRF))    //EV6
    {
        if(SET==I2C_GetFlag(I2Cx,I2C_FLAG_ACKFAIL|I2C_FLAG_TIMOUT))
        {
            I2C_GenerateStop(I2Cx, ENABLE);
            I2C_ClrFlag(I2Cx,I2C_FLAG_ACKFAIL|I2C_FLAG_TIMOUT);
            return(BSP_ERROR);
        }
        if ((I2CTimeout--) == 0)
        {
            I2C_GenerateStop(I2Cx, ENABLE);
            return(BSP_TIMEOUT);

        }
    }

    /* While there is data to be read */
    while (size)
    {
        /** One byte */
        if (size == 1)
        {
            /** Disable Acknowledgement */
            I2C_ConfigAck(I2Cx, DISABLE);
            /** Send STOP Condition */
            I2C_GenerateStop(I2Cx, ENABLE);
        }
        /** Test on EV7 and clear it */
        I2CTimeout = I2CT_LONG_TIMEOUT;
        while (!I2C_CheckEvent(I2Cx, I2C_EVT_MASTER_DATA_RECVD_FLAG))
        {
            if(SET==I2C_GetFlag(I2Cx,I2C_FLAG_ACKFAIL|I2C_FLAG_TIMOUT))
            {
                I2C_GenerateStop(I2Cx, ENABLE);
                I2C_ClrFlag(I2Cx,I2C_FLAG_ACKFAIL|I2C_FLAG_TIMOUT);
                return(BSP_ERROR);
            }
            if ((I2CTimeout--) == 0)
            {
                I2C_GenerateStop(I2Cx, ENABLE);
                return(BSP_TIMEOUT);

            }
        }
        /** Read data from DAT */
        *recvBufferPtr = I2C_RecvData(I2Cx);
        /** Point to the next location where the byte read will be saved */
        recvBufferPtr++;
        /** Decrement the read bytes counter */
        size--;
    }
    /* Enable Acknowledgement to be ready for another reception */
    I2C_ConfigAck(I2Cx, ENABLE);
    return(BSP_OK);
}

//******************************************************************************
//name:     void BSP_I2C1DeInit(void)
//function:
//input:
//output:
//author:
//caution:
//******************************************************************************
void BSP_I2C1DeInit(void)
{

    I2C_DeInit(I2C1);
    I2C1_State = BSP_I2C_STATE_RESET;
}

//******************************************************************************
//name:     void BSP_I2C2DeInit(void)
//function:
//input:
//output:
//author:
//caution:
//******************************************************************************
void BSP_I2C2DeInit(void)
{

    I2C_DeInit(I2C2);
    I2C2_State = BSP_I2C_STATE_RESET;
}

/**
 * @brief  i2c slave init
 * @return 0:init finish
 */
int BSP_I2C1_Slave_Init(void)
{
    I2C_InitType i2c1_master;
    GPIO_InitType i2c1_gpio;
    RCC_EnableAPB1PeriphClk(RCC_APB1_PERIPH_I2C1, ENABLE);
    /* Enable the GPIO Clock */
    if (I2C1_SDAInit.GPIOx == GPIOA)
    {
        RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOA, ENABLE);
    }
    else if (I2C1_SDAInit.GPIOx == GPIOB)
    {
        RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOB, ENABLE);
    }
    else if (I2C1_SDAInit.GPIOx == GPIOC)
    {
        RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOC, ENABLE);
    }
    else
    {
        if (I2C1_SDAInit.GPIOx == GPIOD)
        {
            RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOD, ENABLE);
        }
    }
    RCC_EnableAPB2PeriphClk( RCC_APB2_PERIPH_AFIO, ENABLE);

    
    

    /*PB6 -- SCL; PB7 -- SDA*/
    i2c1_gpio.Pin               = I2C1_SCLInit.pin | I2C1_SDAInit.pin;
    i2c1_gpio.GPIO_Slew_Rate    = I2C1_SDAInit.GPIO_Slew_Rate;
    i2c1_gpio.GPIO_Mode         = I2C1_SDAInit.GPIO_Mode;
    i2c1_gpio.GPIO_Alternate    = I2C1_SDAInit.GPIO_Alternate;
    i2c1_gpio.GPIO_Pull         = I2C1_SDAInit.GPIO_Pull;
    GPIO_InitPeripheral(I2C1_SDAInit.GPIOx, &i2c1_gpio);

    I2C_DeInit(I2C1);
    i2c1_master.BusMode     = I2C_BUSMODE_I2C;
    i2c1_master.FmDutyCycle = I2C_FMDUTYCYCLE_2;
    i2c1_master.OwnAddr1    = I2C_SLAVE_ADDR;
    i2c1_master.AckEnable   = I2C_ACKEN;
    i2c1_master.AddrMode    = I2C_ADDR_MODE_7BIT;
    i2c1_master.ClkSpeed    = 100000; //100K

    I2C_Init(I2C1, &i2c1_master);
    // int enable
    I2C_ConfigInt(I2C1, I2C_INT_EVENT | I2C_INT_BUF | I2C_INT_ERR, ENABLE);
    NVIC_ConfigurationSlave((uint8_t)1);
//    I2C_ConfigAck(I2C1, ENABLE);
    I2C_Enable(I2C1, ENABLE);

//    I2C_InitType i2c1_master;
//
//    i2c1_master.BusMode     = I2C_BUSMODE_I2C;
//    i2c1_master.FmDutyCycle = I2C_FMDUTYCYCLE_2;
//    i2c1_master.OwnAddr1    = I2C_SLAVE_ADDR;
//    i2c1_master.AckEnable   = I2C_ACKEN;
//    i2c1_master.AddrMode    = I2C_ADDR_MODE_7BIT;
//    i2c1_master.ClkSpeed    = 100000; //100K
//
//    I2C_DeInit(I2C1);
//		BSP_gpioInOutInit(&I2C1_SDAInit,1);
//    BSP_gpioInOutInit(&I2C1_SCLInit,1);
//
//	  I2C_ConfigInt(I2C1, I2C_INT_EVENT | I2C_INT_BUF | I2C_INT_ERR, ENABLE);
//    NVIC_ConfigurationSlave((uint8_t)1);
//		BSP_I2CInit(I2C1,&i2c1_master);
//
//    I2C1_State = BSP_I2C_STATE_READY;
    return 0;
}

//******************************************************************************
//name:     void BSP_GPIOSetPin(GPIO_Module* GPIOx, uint16_t Pin)
//function:
//input:
//output:
//author:
//caution:
//******************************************************************************
void BSP_I2C2Init(void)
{
    static u8 test;
    I2C_InitType i2c2_master;


    i2c2_master.BusMode     = I2C_BUSMODE_I2C;
    i2c2_master.FmDutyCycle = I2C_FMDUTYCYCLE_2;
    i2c2_master.OwnAddr1    = I2C_MASTER_ADDR;
    i2c2_master.AckEnable   = I2C_ACKEN;
    i2c2_master.AddrMode    = I2C_ADDR_MODE_7BIT;
    i2c2_master.ClkSpeed    = 100000; // 100000 100K

    //BSP_gpioInOutInit(I2CPinInit,2);
    I2C_DeInit(I2C2);

    BSP_gpioInOutInit(&I2C2_SDAInit,1);
    BSP_gpioInOutInit(&I2C2_SCLInit,1);

//    BSP_GPIOSetPin(GPIOA,GPIO_PIN_9);
//    BSP_GPIOSetPin(GPIOA,GPIO_PIN_10);
    Delay(1000);
    BSP_I2CInit(I2C2,&i2c2_master);
    I2C2_State = BSP_I2C_STATE_READY;
    if(I2C_GetFlag(I2C2, I2C_FLAG_BUSY))
    {
        test++;
    }
}

//******************************************************************************
//******************************************************************************
void Set_I2C_Slave_Error(void)
{
    flag_i2c1_slave_error = 1;
}

void Clr_I2C_Slave_Error(void)
{
    flag_i2c1_slave_error = 0;
}

u8 Get_I2C_Slave_Error(void)
{
    return (flag_i2c1_slave_error);
}

void I2C_Diagnose(void)
{
    if(I2CDataReadFlag)
    {
        I2CComErrCnt++;
        //transmit_buf was not prepared within 1 sec, the SCL line of I2C Slave got stuck, Do this release.
        if(I2CComErrCnt >= 1000)
        {
            I2CComErrCnt = 0;
            I2CDataReadFlag = 0;
            I2C_ConfigInt(I2C1, I2C_INT_BUF, ENABLE);
        }
    }
    else
    {
        I2CComErrCnt = 0;
    }
}
//******************************************************************************
//name:     static void I2CErrStateChk(I2C_Module* I2Cx,u8 flg)
//function:
//input:
//output:
//author:
//caution:
//******************************************************************************
static void I2CErrStateChk(I2C_Module* I2Cx,u8 flg)
{
    if(I2Cx== I2C1)
    {
        I2CErr &= 0xFE;
        I2CErr |= flg;
    }
    else if(I2Cx== I2C2)
    {
        I2CErr &= 0xFD;
        I2CErr |= (flg<<1);
    }
    else
    {

    }
}
//******************************************************************************
//name:     static void I2CState(I2C_Module* I2Cx,u8 sta)
//function:
//input:
//output:
//author:
//caution:
//******************************************************************************
inline static void SetI2CState(I2C_Module* I2Cx,u8 sta)
{
    if(I2Cx== I2C1)
    {
        I2C1_State = sta;
    }
    else if(I2Cx== I2C2)
    {
        I2C2_State = sta;
    }
    else
    {

    }
}

//******************************************************************************
//name:     void I2C1Diagnose(void)
//function:
//input:
//output:
//author:
//caution:
//******************************************************************************
//void I2C1Diagnose(void)
//{
//    static u8 sCnt = 0;
//
//    if(I2CErr&0x01)
//    {
//        sCnt++;
//    }
//    else
//    {
//        sCnt = 0;
//    }
//}
//******************************************************************************
//name:     void I2C2Diagnose(void)
//function:
//input:
//output:
//author:
//caution:
//******************************************************************************
static void reInitI2C2(void)
{
    GPIO_InitType GPIO_InitStruct = {0};
    u8 i = 0;
    u16 j = 0;
    GPIO_InitStruct.GPIO_Slew_Rate = GPIO_Slew_Rate_Low;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Input;
    GPIO_InitStruct.GPIO_Pull = GPIO_No_Pull;
    GPIO_InitStruct.Pin = I2C2_SDAInit.pin|I2C2_SCLInit.pin;
   
    GPIO_InitPeripheral(I2C2_SDAInit.GPIOx,&GPIO_InitStruct);

    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_OD;
    GPIO_InitStruct.Pin = I2C2_SCLInit.pin;
    GPIO_InitPeripheral(I2C2_SCLInit.GPIOx,&GPIO_InitStruct);
    GPIO_WriteBit(I2C2_SCLInit.GPIOx,I2C2_SCLInit.pin,Bit_RESET);

    if(Bit_RESET == GPIO_ReadInputDataBit(I2C2_SDAInit.GPIOx,I2C2_SDAInit.pin))
    {
        for(i=0; i<9; i++)
        {
            GPIO_WriteBit(I2C2_SCLInit.GPIOx,I2C2_SCLInit.pin,Bit_RESET);
            for(j=0; j<400; j++);
            if(Bit_RESET == GPIO_ReadInputDataBit(I2C2_SDAInit.GPIOx,I2C2_SDAInit.pin))
            {
                GPIO_WriteBit(I2C2_SCLInit.GPIOx,I2C2_SCLInit.pin,Bit_SET);
                for(j=0; j<400; j++);
            }
            else
            {
                break;
            }
        }
    }
    if(Bit_SET == GPIO_ReadInputDataBit(I2C2_SDAInit.GPIOx,I2C2_SDAInit.pin))
    {
        GPIO_InitStruct.Pin = I2C2_SDAInit.pin;
        GPIO_InitPeripheral(I2C2_SDAInit.GPIOx,&GPIO_InitStruct);

        GPIO_WriteBit(I2C2_SDAInit.GPIOx,I2C2_SDAInit.pin,Bit_RESET);
        for(j=0; j<200; j++);
        GPIO_WriteBit(I2C2_SCLInit.GPIOx,I2C2_SCLInit.pin,Bit_SET);
        for(j=0; j<200; j++);
        GPIO_WriteBit(I2C2_SDAInit.GPIOx,I2C2_SDAInit.pin,Bit_SET);
        for(j=0; j<200; j++);
    }
    BSP_I2C2Init();
}
//******************************************************************************
//name:     void I2C2Diagnose(void)
//function:
//input:
//output:
//author:
//caution:
//******************************************************************************
void I2C2Diagnose(void)
{
    static u8 sCnt = 0;

    if(I2CErr&0x02)
    {
        sCnt++;
        if(sCnt >= 3)
        {
            sCnt = 0;
            I2CErr &= 0xFD;
            //I2C_DeInit(I2C2);
            I2C2_State = BSP_I2C_STATE_ERROR;
        }
    }
    else
    {
        sCnt = 0;
    }
    if(I2C2_State == BSP_I2C_STATE_ERROR)
    {
        reInitI2C2();
    }
}
//==============================================================================
//函数名称: static u8 CalcByteCRC(u8 Data, u8 InitVal)
//输入参数: data 要计算的CRC数据 initVal 初始值
//输出参数: void
//返回值  : crc计算值
//功能描述:	计算字符CRC
//注意事项:
//==============================================================================
static u8 CalcByteCRC(u8 data, u8 initVal)
{
    u8 i = 0;
    u8 crc = initVal;

    crc = initVal;
    crc ^= data;

    for(i = 0; i < 8; i++)
    {
        if(crc & 0x80)
        {
            crc <<= 1;
            crc ^= 0x07;
        }
        else
        {
            crc <<= 1;
        }
    }
    return(crc);
}
//==============================================================================
//函数名称: WriteDataAddCrc
//输入参数: u16 SlaveAddress, u16 Command, u8 *InputData, u8 *OutputData, u16 length
//输出参数: void
//功能描述: 写入数据添加CRC
//注意事项:
//==============================================================================
static void WriteDataAddCrc(u16 SlaveAddress, u16 Command, u8 *InputData, u8 *OutputData, u16 length)
{
    u8 crcCal = 0;
    u8 i = 0;

    crcCal = CalcByteCRC(SlaveAddress, 0);
    crcCal = CalcByteCRC(Command, crcCal);

    for(i = 0; i < length; i++)
    {

        if(0 == i)
        {
            OutputData[2*i] = InputData[i];
            crcCal = CalcByteCRC(InputData[i], crcCal);
            OutputData[2*i+1] = crcCal;
        }
        else
        {
            OutputData[2*i] = InputData[i];
            crcCal = CalcByteCRC(InputData[i], 0);
            OutputData[2*i+1] = crcCal;
        }
    }
}

//=============================================================================
//函数名称: MasterIIC_Read
//输入参数:
//输出参数: void
//功能描述: IIC 发送数据
//注意事项: 100ms任务
//=============================================================================
u8 HWIIC_Write_NoCRC(I2C_Module* I2Cx, u8 SlaveAddress, u8 Command, u8 *TransmitData, u8 length)
{
   /*
    u8 tmpBuf[40] = {0};
    SlaveAddress = (SlaveAddress<<1);
    memcpy(tmpBuf, TransmitData, length);
//    WriteDataAddCrc(SlaveAddress, Command, TransmitData, tmpBuf, length);  //ADD AFE CRC

    if(0 != gI2C2.MasterI2C_Write(SlaveAddress, Command, 1, tmpBuf, length, &gI2C2))
    {
        I2C_GenerateStop(gI2C2.initStruct.I2Cx, ENABLE);
        return 0;
    }
    return 1;
    */
    
    BSP_StatusTypeDef   I2C_Status = BSP_OK;

    if(BSP_I2C_STATE_READY != GET_I2C_STATE(I2Cx))
    {
        return(FALSE);
    }
    SlaveAddress = (SlaveAddress<<1);

    SetI2CState(I2Cx,BSP_I2C_STATE_BUSY_TX);
    BSP_ENTER_CRITICAL();
    I2C_Status = BSP_I2CMenWrite(I2Cx,SlaveAddress,Command,TransmitData,length);
    BSP_EXIT_CRITICAL();
    SetI2CState(I2Cx,BSP_I2C_STATE_READY);

    if(BSP_OK==I2C_Status)
    {
        I2CErrStateChk(I2Cx,0);
        return(TRUE);
    }
    else
    {
        I2CErrStateChk(I2Cx,1);
        return(FALSE);
    }
    
}

//=============================================================================
//函数名称: MasterIIC_Read
//输入参数:
//输出参数: void
//功能描述: IIC 发送数据
//注意事项: 100ms任务
//=============================================================================
u8 HWIIC_Write(I2C_Module* I2Cx, u16 SlaveAddress, u8 Command, u8 *TransmitData, u8 length)
{
    u8 tmpBuf[40] = {0};
    SlaveAddress = (SlaveAddress<<1);
    WriteDataAddCrc(SlaveAddress, Command, TransmitData, tmpBuf, length);  //ADD AFE CRC

    if(0 != gI2C2.MasterI2C_Write(SlaveAddress, Command, 1, tmpBuf, length*2, &gI2C2))
    {
        return 0;
    }
    return 1;
}
//=============================================================================
//函数名称: MasterIIC_Read
//输入参数:
//输出参数: void
//功能描述: IIC 发送数据
//注意事项: 100ms任务
//=============================================================================
u8 HWIIC_Read(I2C_Module* I2Cx, u16 SlaveAddress, u8 Command, u8 *ReceiveData, u8 length)
{
        u8 dataLen = 0, i = 0, crcCal = 0;//,crcRev = 0;
    //polyspace
    u8 rcvBuf[70] = {0};

    dataLen = length * 2;

    if(dataLen > 70)
    {
        return(FALSE);
    }

    SlaveAddress = (SlaveAddress << 1);
    crcCal = CalcByteCRC(SlaveAddress | 0,0);
    crcCal = CalcByteCRC(Command,crcCal);
    crcCal = CalcByteCRC(SlaveAddress | 1, crcCal);
        if(0 == gI2C2.MasterI2C_Read(SlaveAddress, Command, sizeof(Command), rcvBuf, dataLen, &gI2C2))
    {
        for(i = 0; i < dataLen;)
        {
            if(0 == (i % 2))
            {
                *(ReceiveData + i / 2) = rcvBuf[i];
            }
            else
            {
                crcCal = CalcByteCRC(rcvBuf[i - 1], crcCal);
                if(crcCal != rcvBuf[i])
                {
                    return(FALSE);
                }
                crcCal = 0;
            }
            i++;
        }
    }
    else
    {
        return(FALSE);
    }
        return(TRUE);
}


void IIC_RCCReset(void)
{
//    GPIO_InitType i2c1_gpio;
//    BSP_ENTER_CRITICAL();
//    gpackPlusVolt++;
    I2C_Enable(I2C1, DISABLE);

    RCC_EnableAPB1PeriphReset(RCC_APB1_PERIPH_I2C1, ENABLE);
    RCC_EnableAPB1PeriphReset(RCC_APB1_PERIPH_I2C1, DISABLE);

    RCC_EnableAPB1PeriphClk(RCC_APB1_PERIPH_I2C1, DISABLE );
    GPIOB->PMODE |= 0x0000000F;
    RCC_EnableAPB2PeriphClk( RCC_APB2_PERIPH_AFIO, DISABLE);
    RCC_EnableAPB2PeriphClk (RCC_APB2_PERIPH_GPIOB, DISABLE );

    RCC_EnableAPB1PeriphReset(RCC_APB1_PERIPH_I2C1, ENABLE);
    RCC_EnableAPB1PeriphReset(RCC_APB1_PERIPH_I2C1, DISABLE);    
    
//    i2c1_gpio.Pin               = I2C1_SCLInit.pin | I2C1_SDAInit.pin;
//    i2c1_gpio.GPIO_Mode         = GPIO_Mode_Input;
//    GPIO_InitPeripheral(I2C1_SDAInit.GPIOx, &i2c1_gpio);
  
    
    BSP_I2C1_Slave_Init();
//    BSP_EXIT_CRITICAL();
}

//void BSP_I2C1Diagnose(void)
//{
//    static uint8_t I2cErrCnt = 0;
//  //    if((1 == isSysNoCOMState()) && ((0 == GPIO_ReadInputDataBit(I2C1_SDAInit.GPIOx, I2C1_SDAInit.pin))))
//   if((1 == isSysNoCOMState()) && ((0 == GPIO_ReadInputDataBit(I2C1_SCLInit.GPIOx, I2C1_SCLInit.pin)) || (0 == GPIO_ReadInputDataBit(I2C1_SDAInit.GPIOx, I2C1_SDAInit.pin))))
//    {
//        I2cErrCnt++;
//    }
//    else
//    {
//        I2cErrCnt = 0;
//    }
//    if(I2cErrCnt > 2)
//    { 
////        IIC_RCCReset();
//        I21_ERR_StatusFlg = 1;
//        I2cErrCnt = 0;
//    }
//}
