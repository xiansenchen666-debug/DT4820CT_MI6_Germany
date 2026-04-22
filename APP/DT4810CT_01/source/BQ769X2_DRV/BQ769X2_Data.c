//======================================Copyright(c)===========================================
//                                      欣旺达电子股份有限公司
//                                      欣动一部
//                                      软件部 
//--------------------------------------文件信息-----------------------------------------------
//文件名:  BQ769X2_Cfg.c
//创建人:  孔凡国
//时  间:  
//功  能:  BQ769x2读写数据处理
//说  明:  
//=============================================================================================
#include "AFEManage.h"
#include "BQ769X2_Data.h"

static u32          ReadErrBqComm=0;
//static u32          WriteErrBqComm=0;

bDirectCmdReg       DirectCmdReg;    //模拟前端寄存器的结构体   
Hardware_TypeDef    HardwarePrt;
Hardware_TypeDef    HardwareWrn;
//=============================================================================================
//函数名称:  u8 BQ769X2_Read_ControlStatus(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意: 
//=============================================================================================
//u8 BQ769X2_Read_ControlStatus(void)
//{
//    return AfeReadDirectCommand(BQ769X2_DEV_ADDR, CONTROL_STATUES, (u8 *)(&DirectCmdReg.ControlStatus), 2); 
//}
//=============================================================================================
//函数名称:  u8 BQ769X2_Read_AlertAStatefyA(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意: 
//=============================================================================================
u8 BQ769X2_Read_AlertAStatefyA(void)
{
   return AfeReadDirectCommand(BQ769X2_DEV_ADDR, SAFETY_ALERT_A, (u8 *)(&DirectCmdReg.SafetyAlertA), 1);       
}
//=============================================================================================
//函数名称:  u8 BQ769X2_Read_AlertAStatefyA(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意: 
//=============================================================================================
u8 BQ769X2_Read_AlertBStatefyB(void)
{
   return AfeReadDirectCommand(BQ769X2_DEV_ADDR, SAFETY_ALERT_B, (u8 *)(&DirectCmdReg.SafetyAlertB), 1);       
}
//=============================================================================================
//函数名称:  u8 BQ769X2_Read_AlertAStatefyA(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意: 
//=============================================================================================
u8 BQ769X2_Read_SafetyStatefyA(void)
{
   return AfeReadDirectCommand(BQ769X2_DEV_ADDR, SAFETY_STATUES_A, (u8 *)(&DirectCmdReg.SafetyStatusA), 1);       
}
u8 BQ769X2_Read_SafetyStatefyB(void)
{
   return AfeReadDirectCommand(BQ769X2_DEV_ADDR, SAFETY_STATUES_B, (u8 *)(&DirectCmdReg.SafetyStatusB), 1);       
}
u8 BQ769X2_Read_SafetyStatefyC(void)
{
   return AfeReadDirectCommand(BQ769X2_DEV_ADDR, SAFETY_STATUES_C, (u8 *)(&DirectCmdReg.SafetyStatusC), 1);       
}

//=============================================================================================
//函数名称:  u8 BQ769X2_Read_PF_AlertStatus(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  轮流读取永久失效状态
//注    意: 
//=============================================================================================
u8 BQ769X2_Read_PF_AlertStatus(void)
{
   static u8 ReadIndex=0;
   ReadIndex=(ReadIndex+1)&0x03;
   if(ReadIndex==0)
   {
      return AfeReadDirectCommand(BQ769X2_DEV_ADDR, PF_ALERT_A, (u8 *)(&DirectCmdReg.PFAlertA), 2);       
   }
   if(ReadIndex==1)
   {
      return AfeReadDirectCommand(BQ769X2_DEV_ADDR, PF_ALERT_B, (u8 *)(&DirectCmdReg.PFAlertB), 2);       
   }
   if(ReadIndex==2)
   {
      return AfeReadDirectCommand(BQ769X2_DEV_ADDR, PF_ALERT_C, (u8 *)(&DirectCmdReg.PFAlertC), 2);       
   }
   if(ReadIndex==3)
   {
      return AfeReadDirectCommand(BQ769X2_DEV_ADDR, PF_ALERT_D, (u8 *)(&DirectCmdReg.PFAlertD), 2);       
   }
   return 1;
}
//=============================================================================================
//函数名称:  u8 BQ769X2_Read_BatteryStatus(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意: 
//=============================================================================================
u8 BQ769X2_Read_BatteryStatus(void)
{
    return AfeReadDirectCommand(BQ769X2_DEV_ADDR, BATTERY_STATUES, (u8 *)(&DirectCmdReg.BatteryStatus), 2); 
}
//=============================================================================================
//函数名称:  u8  BQ769X2_Read_CellVol01(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//=============================================================================================
u8 BQ769X2_Read_CellVol01(void)
{      
   return AfeReadDirectCommand(BQ769X2_DEV_ADDR, CELL_VOLT_1, (u8 *)(&DirectCmdReg.CellVolatage[0]), 2); 
    
}
//=============================================================================================
//函数名称:  u8 BQ769X2_Read_CellVol02(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//=============================================================================================
u8 BQ769X2_Read_CellVol02(void)
{      
   return AfeReadDirectCommand(BQ769X2_DEV_ADDR, CELL_VOLT_2, (u8 *)(&DirectCmdReg.CellVolatage[1]), 2);              
}
//=============================================================================================
//函数名称:  void  u8 BQ769X2_Read_CellVol03(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//=============================================================================================
u8 BQ769X2_Read_CellVol03(void)
{      
   return AfeReadDirectCommand(BQ769X2_DEV_ADDR, CELL_VOLT_3, (u8 *)(&DirectCmdReg.CellVolatage[2]), 2);              
}

//=============================================================================================
//函数名称:  void  u8 BQ769X2_Read_CellVol04(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//=============================================================================================
u8 BQ769X2_Read_CellVol04(void)
{      
   return AfeReadDirectCommand(BQ769X2_DEV_ADDR, CELL_VOLT_4, (u8 *)(&DirectCmdReg.CellVolatage[3]), 2);              
}
//=============================================================================================
//函数名称:  void  u8 BQ769X2_Read_CellVol05(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//=============================================================================================
u8 BQ769X2_Read_CellVol05(void)
{      
   return AfeReadDirectCommand(BQ769X2_DEV_ADDR, CELL_VOLT_5, (u8 *)(&DirectCmdReg.CellVolatage[4]), 2);              
}
//=============================================================================================
//函数名称:  void  u8 BQ769X2_Read_CellVol06(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//=============================================================================================
u8 BQ769X2_Read_CellVol06(void)
{      
   return AfeReadDirectCommand(BQ769X2_DEV_ADDR, CELL_VOLT_6, (u8 *)(&DirectCmdReg.CellVolatage[5]), 2);              
}

//=============================================================================================
//函数名称:  void  u8 BQ769X2_Read_CellVol06(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//=============================================================================================
u8 BQ769X2_Read_CellVol07(void)
{      
   return AfeReadDirectCommand(BQ769X2_DEV_ADDR, CELL_VOLT_7, (u8 *)(&DirectCmdReg.CellVolatage[6]), 2);              
}
//=============================================================================================
//函数名称:  void  u8 BQ769X2_Read_CellVol06(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//=============================================================================================
u8 BQ769X2_Read_CellVol08(void)
{      
   return AfeReadDirectCommand(BQ769X2_DEV_ADDR, CELL_VOLT_8, (u8 *)(&DirectCmdReg.CellVolatage[7]), 2);              
}
//=============================================================================================
//函数名称:  void  u8 BQ769X2_Read_CellVol06(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//=============================================================================================
u8 BQ769X2_Read_CellVol09(void)
{      
   return AfeReadDirectCommand(BQ769X2_DEV_ADDR, CELL_VOLT_9, (u8 *)(&DirectCmdReg.CellVolatage[8]), 2);              
}
//=============================================================================================
//函数名称:  void  u8 BQ769X2_Read_CellVol010(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//=============================================================================================
u8 BQ769X2_Read_CellVol10(void)
{      
   return AfeReadDirectCommand(BQ769X2_DEV_ADDR, CELL_VOLT_10, (u8 *)(&DirectCmdReg.CellVolatage[9]), 2);              
}
//=============================================================================================
//函数名称:  void  u8 BQ769X2_Read_CellVol06(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//=============================================================================================
u8 BQ769X2_Read_CellVol11(void)
{      
   return AfeReadDirectCommand(BQ769X2_DEV_ADDR, CELL_VOLT_11, (u8 *)(&DirectCmdReg.CellVolatage[10]), 2);              
}
//=============================================================================================
//函数名称:  void  u8 BQ769X2_Read_CellVol06(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//=============================================================================================
u8 BQ769X2_Read_CellVol12(void)
{      
   return AfeReadDirectCommand(BQ769X2_DEV_ADDR, CELL_VOLT_12, (u8 *)(&DirectCmdReg.CellVolatage[11]), 2);              
}
//=============================================================================================
//函数名称:  void  u8 BQ769X2_Read_CellVol06(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//=============================================================================================
u8 BQ769X2_Read_CellVol13(void)
{      
   return AfeReadDirectCommand(BQ769X2_DEV_ADDR, CELL_VOLT_16, (u8 *)(&DirectCmdReg.CellVolatage[12]), 2);              
}
//=============================================================================================
//函数名称:  u8 BQ769X2_Pack_Voltage(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//=============================================================================================
u8 BQ769X2_Pack_Voltage(void)
{
    return AfeReadDirectCommand(BQ769X2_DEV_ADDR, PACK_VOLT, (u8 *)(&DirectCmdReg.PackVolatge),2);    
}

//=============================================================================================
//函数名称:  u8 BQ769X2_LD_Voltage(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//=============================================================================================
u8 BQ769X2_LD_Voltage(void)
{
    return AfeReadDirectCommand(BQ769X2_DEV_ADDR, LD_VOLT, (u8 *)(&DirectCmdReg.LDPinVoltage),2);    
}   
//=============================================================================================
//函数名称:  void  u8 BQ769X2_Read_Current(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//=============================================================================================
u8 BQ769X2_Read_Current(void)
{
   return AfeReadDirectCommand(BQ769X2_DEV_ADDR, CC2_CURRENT, (u8 *)(&DirectCmdReg.CC2Current), 2);   
}

//=============================================================================================
//函数名称:  u16 BQ769X2_Read_Bal_ActiveCells(void)
//输    入:  void
//输    出:  u16
//静态变量:
//功    能:  Read Balancing Active Cells
//注    意:  
//=============================================================================================
u16 BQ769X2_Read_Bal_ActiveCells(void)
{
    u8 Result = 1;
    u8 Bal_Status[2];
    u16 Active_Cells = 0;
    static u16 Active_Cells_B = 0;
    
   Result &= AfeReadSubcommands_Table(BQ769X2_DEV_ADDR, CB_ACTIVE_CELL, Bal_Status, 2);
    
   if(Result)
   {
       //if balancing active cells read is 0xffff, then return the Active cells before 
       if((Bal_Status[0] == 0xff) || (Bal_Status[1] == 0xff))
       {
            return (Active_Cells_B); 
       }
       
       Active_Cells |= (u16)((Bal_Status[0] << 0) & 0x00ff);
       Active_Cells |= (u16)((Bal_Status[1] << 8) & 0xff00);
       
       Active_Cells_B = Active_Cells;
   }
   else
   {
       Active_Cells = 0;
   }
   
   return (Active_Cells);   
}

//=============================================================================================
//函数名称:  void Get_Bal_ActiveCells(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  Get Balancing Active Cells
//注    意:  
//=============================================================================================
void Get_Bal_ActiveCells(void)
{
    gStaBalance = (u32)BQ769X2_Read_Bal_ActiveCells();
}

//=============================================================================================
//函数名称:  void Bal_Manage_Task(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  Bal_Manage_Task
//注    意:  1000ms Cycling
//=============================================================================================
void Bal_Manage_Task(void)
{
    u8 Results = 1;
	  static u8 Bal_Switch = FALSE;
    //Get Balancing Active Cells in 1000ms Cycling
    Get_Bal_ActiveCells();
    
    if((PrtDisConnect) || (PrtNoBalance) || (PrtCellInvalid) || (CellTempDisconn) || (MosTempDisconn))
    {
        //Balancing is Active, then stop balancing 
        if(gStaBalance)
        {
//            Results &= WriteAfeDataMemory(BQ769X2_DEV_ADDR,CB_ACTIVE_CELL,BALSTOP_COMMAND,2);
          	Results &= WriteAfeDataMemory(BQ769X2_DEV_ADDR, BALANCING_CONFIG, BAL_DISABLED, 1);
					  Bal_Switch = TRUE;
        }
    }
		else
		{
			  //If all fault is cleared, then BAL_ENABLED sequence goes on. 
			  if(Bal_Switch == TRUE)
				{
						Results &= WriteAfeDataMemory(BQ769X2_DEV_ADDR, BALANCING_CONFIG, BAL_ENABLED, 1);
					  if(Results)
						{
								Bal_Switch = FALSE;
						}
				}
		}
    
    return;
}

//=============================================================================================
//函数名称:  u8 BQ769X2_Read_DDSGTemp(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//=============================================================================================
u8 BQ769X2_Read_DDSGTemp(void)
{
    return AfeReadDirectCommand(BQ769X2_DEV_ADDR, DDSG_TEMP, (u8 *)(&DirectCmdReg.DDSGTemp), 2);         
}
//=============================================================================================
//函数名称:  u8 BQ769X2_Read_TS1Temp(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//=============================================================================================
u8 BQ769X2_Read_TS1Temp(void)
{
    return AfeReadDirectCommand(BQ769X2_DEV_ADDR, TS1_TEMP, (u8 *)(&DirectCmdReg.TS1Temp), 2);         
}
//=============================================================================================
//函数名称:  u8 BQ769X2_Read_TS3Temp(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//=============================================================================================
u8 BQ769X2_Read_TS3Temp(void)
{
   return AfeReadDirectCommand(BQ769X2_DEV_ADDR, TS3_TEMP, (u8 *)(&DirectCmdReg.TS3Temp), 2);         
}

//=============================================================================================
//函数名称:  u8 BQ769X2_Read_HDQTemp(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//=============================================================================================
u8 BQ769X2_Read_HDQTemp(void)
{
    return AfeReadDirectCommand(BQ769X2_DEV_ADDR, HDQ_TEMP, (u8 *)(&DirectCmdReg.HDQTemp), 2);         
}
//=============================================================================================
//函数名称:  void  u8 BQ769X2_Read_FETStatus(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//=============================================================================================
u8 BQ769X2_Read_FETStatus(void)
{
   return AfeReadDirectCommand(BQ769X2_DEV_ADDR, FET_STATUES, (u8 *)(&DirectCmdReg.FETStatus), 1);    
}
//=============================================================================================
//函数名称:  void  u8 BQ769X2_Read_FETStatus(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//=============================================================================================
u8 BQ769X2_Write_FETControl(void)
{
   return AfeReadDirectCommand(BQ769X2_DEV_ADDR, FET_STATUES, (u8 *)(&DirectCmdReg.FETStatus), 2);  
}
//=============================================================================
//函数名称: void BQ769X2_StatusManage(void)
//输入参数: void
//输出参数: void
//功能描述: BQ769X2保护状态管理
//注意事项:
//=============================================================================
void BQ769X2_StatusManage(void)
{      
		Hardware_TypeDef uPrt;
        //保护状态
		uPrt.byte = 0;	
        if(DirectCmdReg.SafetyStatusA.SCD)
        {
			uPrt.bits.SCD = ACTIVE;			
        }
        if(DirectCmdReg.SafetyStatusA.OCD1)
        {
			uPrt.bits.OCD1 = ACTIVE;			
        }
        if(DirectCmdReg.SafetyStatusA.OCD2)
        {
			uPrt.bits.OCD2 = ACTIVE;			
        }
        if(DirectCmdReg.SafetyStatusC.OCD3)
        {
			uPrt.bits.OCD3 = ACTIVE;			
        }
        if(DirectCmdReg.SafetyStatusA.OCC)
        {
			uPrt.bits.OCC = ACTIVE;			
        }
        if(DirectCmdReg.SafetyStatusA.COV)
        {
			uPrt.bits.COV = ACTIVE;
        }
        if(DirectCmdReg.SafetyStatusA.CUV)
        {
			uPrt.bits.CUV = ACTIVE;
        }
        if(DirectCmdReg.SafetyStatusB.OTD)
        {
			uPrt.bits.OTD = ACTIVE;
        }
        if(DirectCmdReg.SafetyStatusB.UTD)
        {
			uPrt.bits.UTD = ACTIVE;
        }
        if(DirectCmdReg.SafetyStatusB.OTC)
        {
			uPrt.bits.OTC = ACTIVE;
        }
        if(DirectCmdReg.SafetyStatusB.UTC)
        {
			uPrt.bits.UTC = ACTIVE;
        }
        if(DirectCmdReg.SafetyStatusB.OTF)
        {
			uPrt.bits.OTF = ACTIVE;
        }
        if(DirectCmdReg.SafetyStatusB.OTINT)
        {
			uPrt.bits.OTINT = ACTIVE;
        }
        if(DirectCmdReg.SafetyStatusB.UTINT)
        {
			uPrt.bits.UTINT = ACTIVE;
        }
        //Sleep状态
        if(DirectCmdReg.BatteryStatus.SLEEP)
        {
			uPrt.bits.SLEEP = ACTIVE;
        }  
         //安全保护   
        if(DirectCmdReg.BatteryStatus.SS)
        {
			uPrt.bits.SS = ACTIVE;
        }  
        /*三端保险丝*/
        if(DirectCmdReg.BatteryStatus.FUSE)
        {
            uPrt.bits.FUSE = ACTIVE;
        }
        //失败保护
        if(DirectCmdReg.BatteryStatus.PF)
        {
			uPrt.bits.PF = ACTIVE;
        } 
        /*过压保护*/
        if(DirectCmdReg.PFStatusA.CUDEP)
        {
			uPrt.bits.CUDEP = ACTIVE;
        }  
        if(DirectCmdReg.PFStatusA.SOTF)
        {
			uPrt.bits.SOTF = ACTIVE;
        }   

        if(DirectCmdReg.PFStatusA.SOT)
        {
			uPrt.bits.SOT = ACTIVE;
        }  

        if(DirectCmdReg.PFStatusA.SOCD)
        {
			uPrt.bits.SOCD = ACTIVE;
        }   

        if(DirectCmdReg.PFStatusA.SOCC)
        {
			uPrt.bits.SOCC = ACTIVE;
        }   

        if(DirectCmdReg.PFStatusA.SOV)
        {
			uPrt.bits.SOV = ACTIVE;
        }   

        if(DirectCmdReg.PFStatusA.SUV)
        {
			uPrt.bits.SUV = ACTIVE;
        }   

        if(DirectCmdReg.PFStatusB.VIMR)
        {
			uPrt.bits.VIMR = ACTIVE;
        }  

        if(DirectCmdReg.PFStatusB.VIMA)
        {
			uPrt.bits.VIMA = ACTIVE;
        } 

        if(DirectCmdReg.PFStatusB.CFETF)
        {
			uPrt.bits.CFETF = ACTIVE;
        } 

        if(DirectCmdReg.PFStatusB.DFETF)
        {
			uPrt.bits.DFETF = ACTIVE;
        } 
        if(DirectCmdReg.PFStatusB.LVL2)
        {
			uPrt.bits.LVL2 = ACTIVE;
        }     
        if(DirectCmdReg.PFStatusC.VSSF)
        {
			uPrt.bits.VSSF = ACTIVE;
        }              
        if(DirectCmdReg.PFStatusC.LFOF)
        {
			uPrt.bits.LFOF = ACTIVE;
        }     
        if(DirectCmdReg.PFStatusC.HWMX)
        {
			uPrt.bits.HWMX = ACTIVE;
        } 
        HardwarePrt=uPrt;                
}
//=============================================================================
//函数名称: void BQ769X2_AlertManage(void)
//输入参数: void
//输出参数: void
//功能描述: BQ769X0警告管理
//注意事项:
//=============================================================================
void BQ769X2_AlertManage(void)
{      
		Hardware_TypeDef uWrn;                
        uWrn.byte=0;
        if(DirectCmdReg.SafetyAlertA.SCD)
        {
			uWrn.bits.SCD = ACTIVE;			
        }
        if(DirectCmdReg.SafetyAlertA.OCD1)
        {
			uWrn.bits.OCD1 = ACTIVE;			
        }
        if(DirectCmdReg.SafetyAlertA.OCD2)
        {
			uWrn.bits.OCD2 = ACTIVE;			
        }
        if(DirectCmdReg.SafetyStatusC.OCD3)
        {
			uWrn.bits.OCD3 = ACTIVE;			
        }
        if(DirectCmdReg.SafetyAlertA.OCC)
        {
			uWrn.bits.OCC = ACTIVE;			
        }
        if(DirectCmdReg.SafetyAlertA.COV)
        {
			uWrn.bits.COV = ACTIVE;
        }
        if(DirectCmdReg.SafetyAlertA.CUV)
        {
			uWrn.bits.CUV = ACTIVE;
        }
        if(DirectCmdReg.SafetyAlertB.OTD)
        {
			uWrn.bits.OTD = ACTIVE;
        }
        if(DirectCmdReg.SafetyAlertB.UTD)
        {
			uWrn.bits.UTD = ACTIVE;
        }
        if(DirectCmdReg.SafetyAlertB.OTC)
        {
			uWrn.bits.OTC = ACTIVE;
        }
        if(DirectCmdReg.SafetyAlertB.UTC)
        {
			uWrn.bits.UTC = ACTIVE;
        }
        if(DirectCmdReg.SafetyAlertB.OTF)
        {
			uWrn.bits.OTF = ACTIVE;
        }        
        HardwareWrn=uWrn;        
}
//=============================================================================================
//函数名称:  u8 BQ769XX_COMM_ERROR(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  读写AFE数据发送错误 返回1
//=============================================================================================
u8 BQ769XX_COMM_ERROR(void)
{   
    if(ReadErrBqComm)
    {
        return 1;
    }
//    if(WriteErrBqComm)
//    {
//       return 1;
//    }
    return 0;
}
//=============================================================================================
//函数名称:  void  sReadAfe  ReadAfe[]=
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//=============================================================================================
sAfeFun  ReadAfeFun[]=
{    
//    BQ769X2_Read_ControlStatus,
//    BQ769X2_Read_AlertAStatefyA, 
//    BQ769X2_Read_AlertBStatefyB,  
    BQ769X2_Read_SafetyStatefyA, 
    BQ769X2_Read_SafetyStatefyB, 
    BQ769X2_Read_SafetyStatefyC, 
//    BQ769X2_Read_PF_AlertStatus,
    BQ769X2_Read_BatteryStatus,    
    BQ769X2_Read_Current,
    BQ769X2_Read_CellVol01,
    BQ769X2_Read_CellVol02,
    BQ769X2_Read_CellVol03,   
    BQ769X2_Read_CellVol04,
    BQ769X2_Read_CellVol05,
    BQ769X2_Read_CellVol06,
    BQ769X2_Read_CellVol07,
    BQ769X2_Read_CellVol08,
    BQ769X2_Read_CellVol09,   
    BQ769X2_Read_CellVol10,
    BQ769X2_Read_CellVol11,
    BQ769X2_Read_CellVol12,
    BQ769X2_Read_CellVol13,
    BQ769X2_Read_Current,
	BQ769X2_Read_SafetyStatefyA, 
    BQ769X2_Pack_Voltage,
    BQ769X2_LD_Voltage,
    BQ769X2_Read_TS1Temp,
    BQ769X2_Read_FETStatus,
    0
};
//=============================================================================================
//函数名称:  void  BQ769XX_Read_DataTask(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  
//=============================================================================================
void  BQ769XX_Read_DataTask(void)
{   
    static u32 RdIndex=0;    
    if(ReadAfeFun[RdIndex].AfeFun==0)
    {
        RdIndex=0;
        BQ769X2_StatusManage();
        BQ769X2_AlertManage();          
    }
    if(ReadAfeFun[RdIndex].AfeFun)
    {    
        if(ReadAfeFun[RdIndex].AfeFun())
        {
            ReadErrBqComm&=~(1<<RdIndex);
        }
        else
        {
            ReadErrBqComm|=(1<<RdIndex);
        }
    }   
    RdIndex=RdIndex+1;
}
//=============================================================================================
//函数名称:  void  u8 BQ769XX_Write_DataTask(void)
//输    入:  void
//输    出:  void
//静态变量:
//功    能:  
//注    意:  有写数据事件，返回1；反之返回 0
//=============================================================================================
//u8 BQ769XX_Write_DataTask(void)
//{
//    WriteErrBqComm=0;
//    return 0;
//}

//===========================文件结束==============================================================
