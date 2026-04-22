//=======================================Copyright(c)===========================================
//                               欣动能源科技股份有限公司
//                                      产品研发部
//                                      软件部 
//--------------------------------------文件信息-----------------------------------------------
//文件名:  YiDongAppUpgrade.c
//创建人:  谢皓文
//时  间:  
//功  能:  Uart驱动，循环读取
//说  明:  
//=============================================================================================

//=============================================================================================
//头文件
//=============================================================================================
#include "string.h"
#include "BSPFLASH.h"
#include "main.h"
#include "YiDongAppUpgrade.h"
#include "Uart_Implement.h"
#include "CRC_Arithmetic.h"
#include "BSPExternFlash.h"
#include "BSPIWDG.h"
#include "SkipHandleModule.h"
//=============================================================================================
//全局变量定义
//=============================================================================================
u16 gLoadeReadBuf[e_LOAD_BUF_NUM] = {0};
u8 buffer[FLASH_PAGE_SIZE] = {0};
uint16_t  ReBack_CalCrc[40] = {0};
u16 gUpdateLoadSecNum = 0;                      //升级的总段数
u8 Pagebuffer[FLASH_PAGE_SIZE] = {0};
volatile t_OTA_CheckTypeDef uOTACheck = {0};        /*OTA校验结构体*/
volatile uint16_t  Calic_App2_Crc = 0;              /*计算App2校验*/	
volatile uint8_t  App2SizePage_Num = 0;             /*计算App2大小 多少page*/
volatile uint16_t  App2SizePage_ResidueNum = 0;     /*计算App2大小 最后一页剩余Byte*/
volatile uint16_t  temp_num =0;													
u32 app1Size = 0;														
//复位标志
static u8 sRestFlag = false;				/*true：复位。flase：不复位*/

//=============================================================================================
//静态函数声明
//=============================================================================================
static u8 IsCommandIntoLoadReady(void);
static u8 IsCommandStartLoadReady(void);
static u8 IsCommandCompleteLoadReady(void);
static  void Command_Hook(u16 Cmd,u16 pdata);
static void ResponseToPC(void);
static u8 WriteAppManage(u16 cursec, u16 sumsec, u32 addr, u8* pData, u16 len);
static u8 sCntPageCaps = 0;		
static u8 startload = false;
//=============================================================================================
//定义接口函数
//=============================================================================================

//=======================================================================================
//函数名称	: void InitYiDongParameter(void)
//输入参数	: void  
//输出参数	: void
//静态变量	: void
//功	能	:     初始化YiDong升级协议的烧录参数
//注	意	:  
//=======================================================================================
void InitYiDongParameter(void)
{   
		 /*---------------------------读取FLASH中的应用程序标识---------------------------*/  
    gLoadeReadBuf[e_DEVICE_TYPE] = 0xfe;
    gLoadeReadBuf[e_DEVICE_NUM] = 0xfe;   
 
    gLoadeReadBuf[e_BOOT_VERSION] = BOOT_VERSION;
    gLoadeReadBuf[e_SOFT_VERSION] = 0;   
  
    gLoadeReadBuf[e_PRO_TYPE] = PROTUES_TYPE;                    //协议类型,MODBUS协议
    gLoadeReadBuf[e_CHIP_TYPE] = e_STM32_BMS;               	 //芯片类型
    gLoadeReadBuf[e_LOADING_NUM] = 0;                            //正在烧写的段号
    gLoadeReadBuf[e_RUN_STATE] = e_TRANSMIT_MODEL;
    gLoadeReadBuf[e_CANLOAD_STATE] = e_LOADTRANSMIT_STATE; 	
		      
}

////==============================================================================
////函数名称: u16 CRC16_XMODEM(unsigned char *puchMsg, unsigned int usDataLen)
////输入参数: unsigned char *puchMsg：需要进行校验的数据
////				  unsigned int usDataLen：需要进行校验的数据长度
////输出参数: 校验和
////功能描述: 计算一组数据的校验和(16位)
////注意事项:	溢出部分丢弃
////==============================================================================
//static u16 CRC16_XMODEM(unsigned char *puchMsg, unsigned int usDataLen)
//{
//		unsigned short wCRCin = 0x0000; 
//		unsigned short wCPoly = 0x1021; 
//		unsigned char wChar = 0;
//		int i = 0;
//	
//		while (usDataLen--)
//		{
//				wChar = *(puchMsg++);
//				wCRCin ^= (wChar << 8);
//				for (i = 0; i < 8; i++)
//				{
//				if (wCRCin & 0x8000)
//				wCRCin = (wCRCin << 1) ^ wCPoly;
//				else
//				wCRCin = wCRCin << 1;
//				}
//		}
//		return (wCRCin);
//}

//=============================================================================================
//函数名称: u8 GetYiDongsRestFlag(void)
//输入参数: 
//输出参数: 
//返回值  : 
//功能描述: 获取复位标志
//注意事项: void
//=============================================================================================
u8 GetYiDongsRestFlag(void)
{
		return sRestFlag;
}
//=============================================================================================
//函数名称: u8 Is_APP_Ready(void)
//输入参数: 
//输出参数: 
//返回值  : 
//功能描述: 查询APP是否已经存在
//注意事项: void
//=============================================================================================
u8 Is_APP_Ready(void)
{
    volatile u8  Buffer[4] = {0};
    volatile u16 CheckCodeSave = 0;
    volatile u16 CheckInverseCode = 0;
    volatile u16 CheckCodeCal = 0;
    volatile uint8_t   Result = 0;
    
    /*读取check信息*/
    FlashReadSection(FLASH_APP_CHECK, (uint8_t*)&uOTACheck, sizeof(uOTACheck));
    if(uOTACheck.crc != CalCRC16WithInit2((uint8_t*)&uOTACheck, sizeof(uOTACheck)-2,0))
    {
        return false;
    }
    /*OTA搬运流程---------------------------------------------------*/
    if(0x0001 == uOTACheck.appCarryFlag)
    {        
        /*检测APP2的crc是否正确*/
        App2SizePage_Num = uOTACheck.app2_size/2048;
        if(uOTACheck.app2_size %2048 > 0)
        {
            /*获取剩余数*/
            App2SizePage_ResidueNum = uOTACheck.app2_size %2048;
        }
        /*算页的crc-读一页算一页*/
        for(temp_num =0; temp_num < (App2SizePage_Num) ; temp_num++)
        {
            Result = GD25Q_SPIFLASH_ReadBuffer((u8*)(&Pagebuffer),temp_num*2048, 2048);  
            Calic_App2_Crc = CalCRC16WithInit2((uint8_t*)Pagebuffer, 2048, Calic_App2_Crc);                   
        }
        /*算剩余的crc*/
        if(App2SizePage_ResidueNum != 0)
        {
            Result = GD25Q_SPIFLASH_ReadBuffer((u8*)(&Pagebuffer),App2SizePage_Num*2048, App2SizePage_ResidueNum);
            Calic_App2_Crc = CalCRC16WithInit2((u8*)(&Pagebuffer), App2SizePage_ResidueNum, Calic_App2_Crc);  
        }
        IWTDFeed();
        /*比对crc*/
        if(uOTACheck.app2_crc != Calic_App2_Crc)
        {
            /*写入Check位置*/
            uOTACheck.appCarryFlag = false;
            uOTACheck.crc = CalCRC16WithInit2((uint8_t*)&uOTACheck, sizeof(uOTACheck)-2,0);
            if(false == FlashWriteSection(FLASH_APP_CHECK, (uint8_t*)&uOTACheck, sizeof(uOTACheck )))
            {
                if(false == FlashWriteSection(FLASH_APP_CHECK, (uint8_t*)&uOTACheck, sizeof(uOTACheck )))
                {
                    return false;
                }
            }
            /*复位设备*/
            ResetPro();                         //备份数据错误被篡改                       
        } 		
        IWTDFeed();
        /*把APP2搬运到APP1*/
        /*把完整页搬完*/
        for(temp_num =0; temp_num < App2SizePage_Num ; temp_num++)
        {
            Result = GD25Q_SPIFLASH_ReadBuffer((u8*)(&Pagebuffer),temp_num*2048, 2048);
            if(Result)
            {
                IWTDFeed();
                if(false == FlashWriteSection(FLASH_APP1_START+(temp_num*2048), (uint8_t*)Pagebuffer, 2048))
                {
                    if(false == FlashWriteSection(FLASH_APP1_START+(temp_num*2048), (uint8_t*)Pagebuffer, 2048))
                    {
                        return false;
                    }
                }
            }
        }
        /*搬完剩余部分*/
        if(App2SizePage_ResidueNum != 0)
        {
            IWTDFeed();
            Result = GD25Q_SPIFLASH_ReadBuffer((u8*)(&Pagebuffer),App2SizePage_Num*2048, App2SizePage_ResidueNum);
            if(Result)
            {
                IWTDFeed();
                if(false == FlashWriteSection(FLASH_APP1_START + App2SizePage_Num*2048, (uint8_t*)Pagebuffer,App2SizePage_ResidueNum))
                {
                    if(false == FlashWriteSection(FLASH_APP1_START + App2SizePage_Num*2048, (uint8_t*)Pagebuffer,App2SizePage_ResidueNum))
                    {
                        return false;
                    }
                }
            }
        }
        IWTDFeed();
        /*写入Check位置*/
        uOTACheck.app1_crc = uOTACheck.app2_crc;
        uOTACheck.app1_size = uOTACheck.app2_size;
        uOTACheck.appCarryFlag = false;
        uOTACheck.crc = CalCRC16WithInit2((uint8_t*)&uOTACheck, sizeof(uOTACheck)-2,0);
        if(false == FlashWriteSection(FLASH_APP_CHECK, (uint8_t*)&uOTACheck, sizeof(uOTACheck )))
        {
            if(false == FlashWriteSection(FLASH_APP_CHECK, (uint8_t*)&uOTACheck, sizeof(uOTACheck )))
            {
                return false;
            }
        }
    }	
    /*OTA常规流程---------------------------------------------------*/
    else
    {	
		CheckCodeCal = CalCRC16WithInit2((uint8_t *)FLASH_APP_ADDR_START, uOTACheck.app1_size,0);

        if(uOTACheck.app1_crc != CheckCodeCal )
		{
            return false;
		}
    }
    
    return true;    /*不论是搬运还是常规流程都是从此处返回ture---跳转到APP*/
}

//=============================================================================================
//函数名称: static u8 IsCommandIntoLoadReady(void)
//输入参数: 
//输出参数: 
//返回值  : 
//功能描述: 判断是否能够接收程序烧录指令
//注意事项: void
//=============================================================================================
static u8 IsCommandIntoLoadReady(void)
{
    //处于转发模式
    if(gLoadeReadBuf[e_RUN_STATE] == e_TRANSMIT_MODEL)
    {
        return (true);
    }
    
    if(gLoadeReadBuf[e_RUN_STATE] == e_CANLOAD_MODEL && gLoadeReadBuf[e_CANLOAD_STATE] == e_CANLOADREADY_OK)
    {
        return (true);
    }
    
    if(gLoadeReadBuf[e_RUN_STATE] == e_CANLOAD_MODEL && gLoadeReadBuf[e_CANLOAD_STATE] == e_CANLOADREADY_FAIL)
    {
        return (true);
    }
    
    return (false); 
}
//=============================================================================================
//函数名称: static u8 IsCommandStartLoadReady(void)
//输入参数: 
//输出参数: 
//返回值  : 
//功能描述: 是否能够接收数据处理指令
//注意事项: void
//=============================================================================================
static u8 IsCommandStartLoadReady(void)
{
    //如果不处于程序烧录模式，则不进入处理
    if(gLoadeReadBuf[e_RUN_STATE] != e_CANLOAD_MODEL)
    {
        return (false);    
    }
    
    if((gLoadeReadBuf[e_CANLOAD_STATE] == e_CANLOADREADY_OK)
    || (gLoadeReadBuf[e_CANLOAD_STATE] == e_CANLOADTRANSMITING)
    || (gLoadeReadBuf[e_CANLOAD_STATE] == e_CANLOADTRANSMIT_FAIL)
    )
    {
        return (true);
    } 
    
    return (false);
}
 
//=============================================================================================
//函数名称: static u8 IsCommandCompleteLoadReady(void)
//输入参数: 
//输出参数: 
//返回值  : 
//功能描述: 查询烧录是否已完成
//注意事项: void
//=============================================================================================
static u8 IsCommandCompleteLoadReady(void)
{
//    u8 CheckCode[4] = {0};
//    u16 CrcFirstPage = 0;
	
    //如果不处于程序烧录模式，则不进入处理
    if(gLoadeReadBuf[e_RUN_STATE] != e_CANLOAD_MODEL)
    {
        return (false);    
    }
    
    if((gLoadeReadBuf[e_CANLOAD_STATE] != e_CANLOADTRANSMITING))
    {
        return (false);
    }
    
    if(gUpdateLoadSecNum != gLoadeReadBuf[e_LOADING_NUM])
    {
        return (false);
    }  

//	FlashReadSection(FLASH_APP_ADDR_START, gRxBuf, FLASH_PAGE_SIZE);

//	CrcFirstPage = CalCRC16WithInit((uint8_t *)FLASH_APP_ADDR_START, app1Size,0);
    
     /*写入Check位置*/
    uOTACheck.app1_crc = CalCRC16WithInit2((uint8_t *)FLASH_APP_ADDR_START, app1Size,0);
    uOTACheck.app1_size = app1Size;
    uOTACheck.app2_crc = 0;
    uOTACheck.app2_size = 0;
    uOTACheck.appCarryFlag = false;
    uOTACheck.crc = CalCRC16WithInit2((uint8_t *)&uOTACheck, sizeof(uOTACheck)-2,0);
    
    if(false == FlashWriteSection(FLASH_APP_CHECK, (uint8_t*)&uOTACheck, sizeof(uOTACheck)))
    {
            return false;
    }

    return (true);      
}


//=============================================================================================
//函数名称: static void Command_Hook(void)
//输入参数: 
//输出参数: 
//返回值  : 
//功能描述: 串口接收信息处理
//注意事项: void
//=============================================================================================
static void Command_Hook(u16 Cmd,u16 pdata)
{
    switch(Cmd)
    {
        case e_Cmd_IntoTransmit:        //请求进入转发状态
        
            /*如果处于烧录模式或者本身已处于转发模式，不执行命令，烧录模式时需要接收到退出烧录
            命令再进入到转发模式*/         
            if((gLoadeReadBuf[e_RUN_STATE] == e_TRANSMIT_MODEL)   
                || (gLoadeReadBuf[e_RUN_STATE] == e_CANLOAD_MODEL))
            {
                return;
            }
            gLoadeReadBuf[e_LOADING_NUM] = 0;            
            gLoadeReadBuf[e_RUN_STATE] = e_TRANSMIT_MODEL;        //进入转发模式
            gLoadeReadBuf[e_CANLOAD_STATE] = e_LOADTRANSMIT_STATE;    //无应用程序转发状态
            
            break;
        case e_Cmd_ExitTransmit:        //请求退出转发状态
            if(gLoadeReadBuf[e_RUN_STATE] != e_TRANSMIT_MODEL)
            {
                return;
            }
            gLoadeReadBuf[e_LOADING_NUM] = 0;
						sRestFlag = true;
            break;
        case e_Cmd_Reset:               //请求复位
						sRestFlag = true;
            break;
        case e_Cmd_IntoLoad:            //请求进入烧录状态
            //如果系统处于转发状态，发送的指令中包括了烧录的总段长，则响应此条指令
						if(gLoadeReadBuf[e_RUN_STATE] != e_TRANSMIT_MODEL)     //如果不处于转发模式，则不处理
            {
                return;
            }
						
            if(IsCommandIntoLoadReady() == true && pdata > 0)
            {
                if(FlashErase(FLASH_APP_ADDR_START,FLASH_APP_PAGE_NUM) == true) //清除FLASH成功								 
                {
                    gLoadeReadBuf[e_RUN_STATE] = e_CANLOAD_MODEL;            //进入程序烧录模式  
                    gLoadeReadBuf[e_CANLOAD_STATE] = e_CANLOADREADY_OK;        //烧录准备OK
                    gLoadeReadBuf[e_LOADING_NUM] = 0;
                    gUpdateLoadSecNum = pdata;
                }
                else
                {
                    gLoadeReadBuf[e_RUN_STATE] = e_CANLOAD_MODEL;                //进入程序烧录模式  
                    gLoadeReadBuf[e_CANLOAD_STATE] = e_CANLOADREADY_FAIL;        //烧录准备失败  
                }    
            }
            break;
        case e_Cmd_ExitLoad:            //请求退出烧录状态
            if(gLoadeReadBuf[e_RUN_STATE] == e_CANLOAD_MODEL)
            {
                gLoadeReadBuf[e_LOADING_NUM] = 0;
                gLoadeReadBuf[e_RUN_STATE] = e_TRANSMIT_MODEL;
                gLoadeReadBuf[e_CANLOAD_STATE] = e_LOADTRANSMIT_STATE;    //无应用程序转发状态   
            }
            
            break;
        case e_Cmd_FinishLoad:          //完成烧录
            
            if(IsCommandCompleteLoadReady() == true)
            {
                gLoadeReadBuf[e_LOADING_NUM] = 0;
                gLoadeReadBuf[e_CANLOAD_STATE] = e_CANLOADFLASH_OK;    
            }
            
            break;
        default:
            break;
    }
}
//=============================================================================================
//函数名称: static void ResponseToPC(void)
//输入参数: 
//输出参数: 
//返回值  : 
//功能描述: 串口接收信息处理
//注意事项: void
//=============================================================================================
static void ResponseToPC(void)
{
    u16 txlength = 0;
    u16 i = 0;
    u16 crc = 0;
    
    gTxBuf[txlength++] = ADDR_SELF;          //从站地址
    gTxBuf[txlength++] = READ_CODE;          //功能码 
    gTxBuf[txlength++] = 18;                 //后续Byte

    for(i = 0;i < 9;i++)
    {
        gTxBuf[txlength++] =  (u8)((gLoadeReadBuf[i] >> 8) & 0xff);  
        gTxBuf[txlength++] =  (u8)(gLoadeReadBuf[i] & 0xff); 
    }

    crc = MbRtuCheckCode(gTxBuf,txlength);					
    gTxBuf[txlength++] = (u8)((crc >> 8) & 0xff);
    gTxBuf[txlength++] = (u8)(crc & 0xff);

	UartSendData(eUart1, gTxBuf, txlength, 5000); 
}

//=============================================================================================
//函数名称: u8 UartRxMsgDeal(void)
//输入参数: 
//输出参数: 
//返回值  : 
//功能描述: 串口接收信息处理
//注意事项: void
//=============================================================================================
u8 UartRxMsgDeal(void)
{
    u8 slave = 0;           //从站地址
    u8 funcode = 0;         //功能码
    u16 addr = 0;           //起始地址
    u16 length = 0;         //长度
    u8 i = 0;
    u16 CommandBuf[2] = {0,0};  //控制指令
    u16 ReadytoUploadNum = 0;   //准备烧录的段号
    u32 ReadytoUploadAddr = 0;  //准备烧录的起始地址
    u16 ReadytoUploadlenth = 0; //准备烧录的长度
    u8 flashResult = 0;
    
		slave   = gRxBuf[0];        //从站地址
		funcode = gRxBuf[1];        //功能码  

		if(slave != ADDR_SELF && slave != 0xff)   //目标地址是0xff或者为广播地址，则进行处理
		{
				return false;
		}  
	
	switch(funcode)
	{
	    case READ_CODE:             //读功能码
	        addr = (u16)gRxBuf[3] |((u16)gRxBuf[2] << 8);
	        length = (u16)gRxBuf[5] |((u16)gRxBuf[4] << 8);

	        //读取地址合法
	        if(addr == MODBUS_BOOTStart_ADDR && length == MODBUS_BOOTSTATE_LEN)
	        {
                ResponseToPC();    
                return (true);
	        }

	        break;
	    case WRITE_CODE:                        //写功能码
	        
	        addr = (u16)gRxBuf[3] |((u16)gRxBuf[2] << 8);
	        length = (u16)gRxBuf[5] |((u16)gRxBuf[4] << 8);
	        
	        if(addr == MODBUS_CMD_ADDR && length == MODBUS_CMD_LEN)   //控制指令，最大长度为2
	        {
	            for(i = 0;i < length;i++)
	            {
	                CommandBuf[i] = ((u16)gRxBuf[7+i*2] << 8) | ((u16)gRxBuf[8 + i*2]);
	            }
	            
	           Command_Hook(CommandBuf[0],CommandBuf[1]);
	           ResponseToPC();
	           return (true);
	            
	        }
	        else if(addr == MODBUS_LOAD_ADDR) //数据指令
	        {
	            if(IsCommandStartLoadReady() == true)
	            {
	                ReadytoUploadNum = ((u16)gRxBuf[7] << 8) | ((u16)gRxBuf[8]);  //准备烧录的段号
	                ReadytoUploadAddr = ((u32)gRxBuf[9] << 24) | ((u32)gRxBuf[10] << 16)|((u32)gRxBuf[11] << 8) | ((u32)gRxBuf[12]);
	                ReadytoUploadlenth = ((u16)gRxBuf[13] << 8) | ((u16)gRxBuf[14]);
                    
                    if(0x0001 == ReadytoUploadNum)    /*收到第一包数据清除对应信息*/
                    {
                        sCntPageCaps = 0;		
                        startload = false;  
                    }

                    if(ReadytoUploadAddr == FLASH_APP_ADDR_START)
                    {
                            app1Size = 0;
                    }
                    
                    
	                if((ReadytoUploadNum != gLoadeReadBuf[e_LOADING_NUM] + 1) ||(ReadytoUploadNum > gUpdateLoadSecNum))
	                {
	                    gLoadeReadBuf[e_CANLOAD_STATE] = e_CANLOADTRANSMIT_FAIL;    
	                }
	                else
	                {

                        if((ReadytoUploadAddr + ReadytoUploadlenth >= FLASH_ADDR_END) || (ReadytoUploadAddr < FLASH_APP_ADDR_START))
                        {
                            flashResult = 0;
                        }
                        else																			
                        { 	
														flashResult = WriteAppManage(ReadytoUploadNum, gUpdateLoadSecNum, ReadytoUploadAddr,&gRxBuf[15],ReadytoUploadlenth);													
                        }
											
                        if(flashResult == 1)
                        {
                            gLoadeReadBuf[e_LOADING_NUM]++;
                            gLoadeReadBuf[e_CANLOAD_STATE] = e_CANLOADTRANSMITING;	 
                            app1Size += ReadytoUploadlenth;                             
                        }
                        else
                        {
                             gLoadeReadBuf[e_CANLOAD_STATE] = e_CANLOADFLASH_FAIL;    
                        } 
	                } 
	                
	                ResponseToPC();
	                return (true);
	            }
	        }
	        
	        break;
	    default:
	        break;
	}
	
	return (false);
}

//===========================================================================
//函数名称	: static u8 WriteAppManage(u16 cursec, u16 sumsec, u32 addr, u8* pData, u16 len)
//输入参数	: cursec: 当前烧录段号
//			: sumsec   : 总段号
//			: loadlen :单次通信下载数据长度
//			: addr    :烧录地址
//			: pData   :烧录数据
//			: len     :烧录长度
//输出参数	: TRUE 成功 FALSE 失败
//静态变量	: 
//功	能	: 写烧录程序管理
//注	意	:  
//===========================================================================
static u8 WriteAppManage(u16 cursec, u16 sumsec, u32 addr, u8* pData, u16 len)
{
		 
		static u8 pageCaps = 0;				//页容量，一页能装载的下载数据的总条数
		static u16 loadlen = 0;				//通常的下载数据长度
//		static u8 sCntPageCaps = 0;		//记录当前已装载下载数据的条数
//		static u8 startload = false;
		u8 result = false;

		if(len > FLASH_PAGE_SIZE			//当单次下载数据长度超过页长度，返回失败
			|| 0 == len)			
		{
				return false;
		}
		else													//获取页容量
		{
				if((false == startload)
					&& (0 == FLASH_PAGE_SIZE % len ))
				{
						startload = true;
						sCntPageCaps = 0;
						pageCaps = FLASH_PAGE_SIZE / len;
						loadlen = len;
				}
		}
	
		if(true == startload)
		{
				if(cursec == sumsec			//总段数不能填满最后一页，且当前烧录到总段数时，立即写入；否则，按照满页的方式写入
					&& 0 != cursec % pageCaps)
				{
						memset(buffer + (sCntPageCaps * loadlen), 0xff, FLASH_PAGE_SIZE - (sCntPageCaps * loadlen));	//将未写入数据的buff填oxff
						memcpy(buffer + (sCntPageCaps * loadlen), pData, len);		//往buffer里写入最后一段的数据
						result = FlashWriteSection((addr - sCntPageCaps * loadlen), buffer, sCntPageCaps * loadlen + len);	//将已写入到buffer里的数据填入FLASH
						if(true == result)
						{
								sCntPageCaps = 0;
								memset(buffer, 0, sizeof(buffer));
						}
				}
				else
				{
						if(0 != cursec % pageCaps)		//不满页，记录下载数据到buffer
						{
								memcpy((buffer + (sCntPageCaps * loadlen)), pData, loadlen);
								sCntPageCaps++;
								result = true;
						}
						else								//满页，写入数据到Flash
						{
								memset(buffer + (sCntPageCaps * loadlen), 0xff, FLASH_PAGE_SIZE - (sCntPageCaps * loadlen));	//将未写入数据的buff填oxff
								memcpy((buffer + (sCntPageCaps * loadlen)), pData, len);
								result = FlashWriteSection((addr - (pageCaps - 1) * loadlen), buffer, FLASH_PAGE_SIZE);	//从页首写入
								if(true == result)
								{
										sCntPageCaps = 0;
										memset(buffer, 0, sizeof(buffer));
								}
						}
				}
		}
		
		return result;
}

//-----------------------------------------File END--------------------------------------------





