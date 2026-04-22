#ifndef _DATA_H_
#define _DATA_H_
#include "CommonHead.h"
#include "BSPDriver.h"




//==============================================================================
//���ݽṹ����
//==============================================================================
typedef enum
{
    eCHRG    = 0,
    eDISCHRG = 1,
    eIdle    = 2,
} EM_WORKSTATE;

typedef enum
{
    eConfigPack = 0,
    eConfigVolt = 1,
    eConfigCur  = 2,
    eConfigTemp = 3,
    eConfigManu = 4,
    eConfigSOC  = 5,
} EM_UPDATA;


typedef enum
{
    eSOC_CALIB_PackBSOC = 0,
    eSOC_CALIB_HisSumCycNum = 1,
    eSOC_CALIB_PackHisChgCap = 2,
    eSOC_CALIB_PackHisDisChgCap = 3,
    eSOC_CALIB_SOH_FCC = 4,
    eSOC_CALIB_SOH_FCC_Coefficient = 5,
    eSOC_CALIB_PackTSOCDisp = 6,
    eSOC_CALIB_PackHisChgEng = 7,
    eSOC_CALIB_PackHisDisChgEng = 8,
} e_SOCCaliCmd;


typedef union
{
    u8 BYTE;
    struct
    {
        u8 B0       :1;
        u8 B1       :1;
        u8 B2       :1;
        u8 B3       :1;
        u8 B4       :1;
        u8 B5       :1;
        u8 B6       :1;
        u8 B7       :1;
    } Bits;
} UNION_Sta;

#pragma pack(1)

typedef struct            //�ȹ�������
{
    s8 HighTempPrt;    							//���±�����ֵ
    u16 DlyHighTPrt;    						//���±�����ʱ
    s8 HighTempPrtRls; 							//���±����ͷ���ֵ
    u16 DlyHighTPrtRls; 						//���±����ͷ���ʱ

    s8 LowTempPrt;     							//���±�����ֵ
    u16 DlyLowTPrt;     						//���±�����ʱ
    s8 LowTempPrtRls;  							//���±����ͷ���ֵ
    u16 DlyLowTPrtRls;  						//���±����ͷ���ʱ

//    s8 LowTempPrtLv2;     					//���±���2��ֵ
//    u16 DlyLowTPrtLv2;     					//���±���2��ʱ
//    s8 LowTempPrtRlsLv2;  					//���±���2�ͷ���ֵ
//    u16 DlyLowTPrtRlsLv2;  					//���±���2�ͷ���ʱ

    s8 HighTempAlarm;    						//���¸澯��ֵ
    u16 DlyHighTAlarm;    					//���¸澯��ʱ
    s8 HighTempAlarmRls; 						//���¸澯�ͷ���ֵ
    u16 DlyHighTAlarmRls; 					//���¸澯�ͷ���ʱ

//    s8 HighTempPrtLv2;    					//���±���2��ֵ
//    u16 DlyHighTPrtLv2;    					//���±���2��ʱ
//    s8 HighTempPrtRlsLv2; 					//���±���2�ͷ���ֵ
//    u16 DlyHighTPrtRlsLv2; 					//���±���2�ͷ���ʱ

    s8 LowTempAlarm;     						//���¸澯��ֵ
    u16 DlyLowTAlarm;     					//���¸澯��ʱ
    s8 LowTempAlarmRls;  						//���¸澯�ͷ���ֵ
    u16 DlyLowTAlarmRls;  					//���¸澯�ͷ���ʱ

} STR_TempPara;
#pragma pack()

#pragma pack(1)
typedef struct
{
    u8 	signalOfTurnOn;					//���ػ��ź�
    u8 	signalOfLock;						//�����ź�
    u16	timeOfNoChg;						//��ǰδ���ʱ��
    u16 timeOfHisMaxNoChg;			//��ʷ���δ���ʱ��
    u8	softRestFlag;						//��绽�ѱ�־
		u8  signalOfShutdown;				//����shutdown�ź�
} UserTestDataTypeDef;
#pragma pack()

typedef enum
{
    eRTC_CALIB = 0,
    eSUMVOLT_CALIB = 1,
    eZEROCUR_CALIB = 2,
    eSMALLCUR_CALIB = 3,
    eLARGECUR_CALIB = 4,
    eCLR_CALIB = 5,
    eCLR_SOE   = 6,
    eUSR_DISCMODE = 7,
    eUSR_CHRGMODE = 8,
    eUSR_CHRG_COUNT = 9,
    eUSR_UV_COUNT = 10,
    eUSR_SC_COUNT = 11,
    eUSR_HISTORY_TEMPMAX = 12,
    eUSR_HISTORY_ENERGY = 13,
    eUSR_HISTORY_CAPACITY = 14,
    eUSR_HISTORY_SELFRATE = 15,
    eUSR_HISTORY_EXTREME_CHRG = 16,
    eUSR_HISTORY_EXTREME_STORE = 17,
    eUSR_RESET_PARA_COUNT = 18
} e_CommCmd;


//typedef enum
//{
//	eUSR_CHRG_COUNT_CONFIG = 0,
//	eUSR_UV_COUNT_CONFIG = 1,
//	eUSR_SC_COUNT_CONFIG = 2,
//	eUSR_HISTORY_TEMPMAX_CONFIG = 3
//}e_UserHisInfoConfig;


//==============================================================================
//�ṹ�嶨��
//==============================================================================
//PACKȫ�����ò����ṹ�嶨��
#pragma pack(1)
typedef struct
{
    uint8_t 		cellNum;														/*��о����										�� */
    uint8_t			rsense;															/*�������������С						m�� */
    uint16_t 		voltNoBalPrt;												/*ʧ�Ᵽ��ѹ����ֵ						mV */
    uint16_t		voltNoBalPrtRls;										/*ʧ�Ᵽ���ͷ�ѹ����ֵ   		  mV */
    uint16_t		dlyNoBalPrt;												/*ʧ�Ᵽ����ʱ				 			0.1s */
    uint16_t		dlyNoBalPrtRls;											/*ʧ�Ᵽ���ͷ���ʱ		 			0.1s */
    uint16_t		voltInvalPrt;												/*ʧЧ����ѹ����ֵ						mV */
    uint16_t		voltInvalPrtRls;										/*ʧЧ�����ͷ�ѹ����ֵ    		mV */
    uint16_t		dlyInvalPrt;												/*ʧЧ������ʱ							0.1s */
    uint16_t		dlyInvalPrtRls;											/*ʧЧ�����ͷ���ʱ       	  0.1s */
    uint16_t 		voltNoBalAlarm;											/*ʧ��澯ѹ����ֵ						mV */
    uint16_t		voltNoBalAlarmRls;									/*ʧ��澯�ͷ�ѹ����ֵ   		  mV */
    uint16_t		dlyNoBalAlarm;											/*ʧ��澯��ʱ				 			0.1s */
    uint16_t		dlyNoBalAlarmRls;										/*ʧ��澯�ͷ���ʱ		 			0.1s */
    uint16_t		dlyPreDisc;													/*Ԥ�ŵ���ʱ             0.1s */
} t_PackParaCfgTypeDef;
#pragma pack()

//��ѹ���ò����ṹ�嶨��
#pragma pack(1)
typedef struct
{
    uint16_t		voltOVPrt;													/*��ѹ������ֵ     						mV */
    uint16_t		voltOVPrtRls;												/*��ѹ�����ָ���ֵ 					  mV */
    uint16_t		delayOVPrt;													/*��ѹ������ʱ     				  0.1s */
    uint16_t		delayOVPrtRls;											/*��ѹ�����ָ���ʱ 				  0.1s */
    uint16_t		voltHardOVPrt;											/*���ع�ѹ������ֵ				 		mV */
    uint16_t		voltHardOVPrtRls;										/*���ع�ѹ�����ָ���ֵ 		 		mV */
    uint8_t			delayHardOVPrt;											/*���ع�ѹ������ʱ				  	 s */
    uint8_t			delayHardOVPrtRls;									/*���ع�ѹ�����ָ���ʱ		  	 s */
    uint16_t		voltCellUVPrt;											/*����Ƿѹ������ֵ    		 		mV */
    uint16_t		voltCellUVPrtRls;										/*����Ƿѹ�����ָ���ֵ  		 	mV */
    uint16_t		delayCellUVPrt;											/*����Ƿѹ������ʱ      	  0.1s */
    uint16_t		delayCellUVPrtRls;									/*����Ƿѹ�����ָ���ʱ  	  0.1s */
    uint16_t		voltCellHardUVPrt;									/*��������Ƿѹ������ֵ  	 		mV */
    uint16_t		voltCellHardUVPrtRls;								/*��������Ƿѹ�����ָ���ֵ 		mV */
    uint8_t			delayCellHardUVPrt;									/*��������Ƿѹ������ʱ     		 s */
    uint8_t			delayCellHardUVPrtRls;							/*��������Ƿѹ�����ָ���ʱ 		 s */
    uint16_t		voltPackUVAlarm;										/*���Ƿѹ�澯��ֵ     		 		mV */
    uint16_t		voltPackUVAlarmRls;									/*���Ƿѹ�澯�ָ���ֵ 		 		mV */
    uint16_t		delayPackUVAlarm;										/*���Ƿѹ�澯��ʱ				 	0.1s */
    uint16_t		delayPackUVAlarmRls;								/*���Ƿѹ�澯�ָ���ʱ 		 	0.1s */
    uint16_t		cellVoltBalStart;										/*������������С��ѹ			 		mV */
    uint16_t		voltDifBalStr;											/*��������ѹ��      			 		mV */
    uint16_t		voltDifBalEnd;											/*�������ѹ��      			 		mV */
    uint16_t		voltCellUVAlarm;										/*���Ƿѹ�澯��ֵ     		 		mV */
    uint16_t		voltCellUVAlarmRls;									/*���Ƿѹ�澯�ָ���ֵ		 		mV */
    uint16_t		delayCellUVAlarm;										/*���Ƿѹ�澯��ʱ				 	0.1s */
    uint16_t		delayCellUVAlarmRls;								/*���Ƿѹ�澯�ָ���ʱ		 	0.1s */
    uint16_t		voltPackUVPrt;											/*�������Ƿѹ������ֵ		 		mV */
    uint16_t		voltPackUVPrtRls;										/*�������Ƿѹ�����ָ���ֵ 		mV */
    uint16_t		delayPackUVPrt;											/*�������Ƿѹ������ʱ 		 	0.1s */
    uint16_t		delayPackUVPrtRls;									/*�������Ƿѹ�����ָ���ʱ 	0.1s */
} t_VoltParaCfgTypeDef;
#pragma pack()

//�������ò����ṹ�嶨��
#pragma pack(1)
typedef struct
{
    uint32_t		curChrgOCPrt;												/*������������ֵ     			 	mA */
    uint16_t		dlyChrgOCPrt;												/*������������ʱ				 	0.1s */
    uint16_t		dlyChrgOCPrtRls;										/*�����������ָ���ʱ		 	0.1s */
    uint32_t		curDiscOCPrtS1;											/*�ŵ��������1��ֵ				 		mA */
    uint16_t		dlyDiscOCPrtS1;											/*�ŵ��������1��ʱ				 	0.1s */
    uint16_t		dlyDiscOCPrtRlsS1;									/*�ŵ��������1�ָ���ʱ		 	0.1s */
    uint32_t		curDiscOCPrtS2;											/*�ŵ��������2��ֵ				 		mA */
    uint16_t		dlyDiscOCPrtS2;											/*�ŵ��������2��ʱ				 	0.1s */
    uint16_t		dlyDiscOCPrtRlsS2;									/*�ŵ��������2�ָ���ʱ		 	0.1s */
    uint32_t		curDiscOCHardPrt;										/*�ŵ�Ӳ������������ֵ		 		A  */
    uint16_t		dlyDiscOCHardPrt;										/*�ŵ�Ӳ������������ʱ 		 		ms */
    uint16_t		dlyDiscOCHardPrtRls;								/*�ŵ�Ӳ�����������ָ���ʱ 	0.1s */
    uint16_t		curShortCircuit;										/*��·����								 		A  */
    uint16_t		dlyShortCircuit;										/*��·������ʱ						 		us */
    uint16_t		dlyShortCircuitRls;									/*��·�����ָ���ʱ				 	0.1s */
    uint32_t		curDiscOCAlarm;											/*�ŵ�����澯��ֵ				 		mA */
    uint16_t		dlyDiscOCAlarm;											/*�ŵ�����澯��ʱ				 	0.1s */
	uint16_t    curDiscOCAlarmRls;									/*�ŵ�����澯�ָ���ֵ			  mA */
    uint16_t		dlyDiscOCAlarmRlsS1;								/*�ŵ�����澯�ָ���ʱ     	0.1s */
    uint32_t		curChgOCPrt2;												/*����������2��ֵ			   		mA */
    uint16_t		dlyChgOCPrt2;												/*����������2��ʱ 				 	0.1s */
    uint16_t		dlyChgOCPrt2RlsS1;									/*����������2�ָ���ʱ	   	0.1s */
} t_CurParaCfgTypeDef;
#pragma pack()

//�¶����ò����ṹ�����
#pragma pack(1)
typedef struct
{
    STR_TempPara chargeT;      											/*����ȹ�������*/
    STR_TempPara dischargeT;   											/*�ŵ��ȹ�������*/
    int8_t 			 tempMosHTPrt;			     						/*MOS���±�����ֵ					 	 �� */
    uint16_t 		 dlyMosHTPrt;	           						    /*MOS���±�����ʱ					 0.1s	*/
    int8_t 			 tempMosHTPrtRls;     	 						    /*MOS���±����ָ���ֵ			 	 �� */
    uint16_t 		 dlyMosHTPrtRls;			   						/*MOS���±����ָ���ʱ			 0.1s	*/
    int8_t			 tempMosHTempAlarm;									/*MOS���¸澯��ֵ					 �� */
    uint16_t		 dlyMosHTempAlarm;									/*MOS���¸澯��ʱ				 0.1s */
    int8_t			 tempMosHTAlarmRls;									/*MOS���¸澯�ָ���ֵ		 	 �� */
    uint16_t		 dlyMosHTAlarmRls;									/*MOS���¸澯�ָ���ʱ		 0.1s	*/
	int8_t			 tempCellOTAlarm;									/*��о�²����澯��ֵ			��*/
	uint16_t     dlyCellOTempAlarm;									    /*��о�²����澯��ʱ	 	0.1s*/
	int8_t  		 tempCellOTAlarmRls;								/*��о�²����澯�ָ���ֵ	��*/
	uint16_t 		 dlyCellOTempAlarmRls;							    /*��о�²����澯�ָ���ʱ	0.1s*/
} t_TempParaCfgTypeDef;
#pragma pack()

//SOC��������ṹ�����
#pragma pack(1)
typedef struct
{
    uint32_t 		designVoltage;   								/*��Ƶ�ѹ        			 mV */
    uint32_t		designCapacity; 								/*��ذ�����      			 mAh */
    uint16_t		chrgEndCellVolt;      							/*����ֹ�����ѹ     		 mV */
    int16_t			chrgEndCurrent;       							/*����ֹ����     			 mA */
    uint16_t		chrgEndTime;        							/*����ֹ��ʱʱ��      	 s*/
    uint16_t		discEndCellVolt;      							/*�ŵ��ֹ�����ѹ      	 mV*/
    uint16_t		discEndAvgVolt;         						/*�ŵ��ֹƽ����ѹ      	 mV*/
    uint16_t		discEndTime;        							/*�ŵ��ֹ��ʱʱ��      	 s */
} t_SOCParaCfgTypeDef;

#pragma pack()

//==============================================================================
//�������� ������ʼ��
//==============================================================================

//PACKȫ�ֲ�������
static t_PackParaCfgTypeDef const sPackParaCfg =
{
    .cellNum = 13,         				      		        /*��о����							    �� */
    .rsense = 10,											/*�������������С						m�� */
    .voltNoBalPrt = 500,									/*ʧ�Ᵽ��ѹ����ֵ						mV */
    .voltNoBalPrtRls = 200,									/*ʧ�Ᵽ���ͷ�ѹ����ֵ    		        mV */
    .dlyNoBalPrt = 100,									    /*ʧ�Ᵽ����ʱ							0.1s */
    .dlyNoBalPrtRls = 100,									/*ʧ�Ᵽ���ͷ���ʱ				    	0.1s */
    .voltInvalPrt = 1700,									/*ʧЧ����ѹ����ֵ						mV */
    .voltInvalPrtRls = 2600,								/*ʧЧ�����ͷ�ѹ����ֵ    	        	mV */
    .dlyInvalPrt = 200,										/*ʧЧ������ʱ						    0.1s */
    .dlyInvalPrtRls = 100,									/*ʧЧ�����ͷ���ʱ         	            0.1s */
    .voltNoBalAlarm = 450,									/*ʧ��澯ѹ����ֵ						mV */
    .voltNoBalAlarmRls = 200,								/*ʧ��澯�ͷ�ѹ����ֵ    	        	mV */
    .dlyNoBalAlarm = 1200,	  						    	/*ʧ��澯��ʱ							0.1s */
    .dlyNoBalAlarmRls = 100,								/*ʧ��澯�ͷ���ʱ				    	0.1s */
    .dlyPreDisc = 3,										/*Ԥ�ŵ���ʱ                         	0.1s */
};

//��ѹ��������
static t_VoltParaCfgTypeDef const	sVoltParaCfg =
{
    .voltOVPrt = 4200,										/*��ѹ������ֵ     				 		mV */
    .voltOVPrtRls = 4100,									/*��ѹ�����ָ���ֵ 				 		mV */
    .delayOVPrt = 20,										/*��ѹ������ʱ     				  0.1s */
    .delayOVPrtRls = 30,									/*��ѹ�����ָ���ʱ 				  0.1s */
    .voltHardOVPrt = 4225,									/*���ع�ѹ������ֵ				 		mV */
    .voltHardOVPrtRls = 4100,								/*���ع�ѹ�����ָ���ֵ 		 		mV */
    .delayHardOVPrt = 6,									/*���ع�ѹ������ʱ				  	 s */
    .delayHardOVPrtRls = 2,									/*���ع�ѹ�����ָ���ʱ		  	 s */
    .voltCellUVPrt = 2800,									/*����Ƿѹ������ֵ    		 		mV */
    .voltCellUVPrtRls = 3200,								/*����Ƿѹ�����ָ���ֵ  	 		mV */
    .delayCellUVPrt = 20,									/*����Ƿѹ������ʱ      	  0.1s */
    .delayCellUVPrtRls = 30,								/*����Ƿѹ�����ָ���ʱ  	  0.1s */
    .voltCellHardUVPrt = 2750,							    /*��������Ƿѹ������ֵ  	 		mV */
    .voltCellHardUVPrtRls = 3300,					    	/*��������Ƿѹ�����ָ���ֵ 		mV */
    .delayCellHardUVPrt = 1,						   		/*��������Ƿѹ������ʱ      	 s */
    .delayCellHardUVPrtRls = 3,							    /*��������Ƿѹ�����ָ���ʱ  	 s */
    .voltPackUVAlarm = 3300,								/*�������Ƿѹ�澯��ֵ     		mV */
    .voltPackUVAlarmRls = 3450,							    /*�������Ƿѹ�澯�ָ���ֵ 		mV */
    .delayPackUVAlarm = 30,									/*�������Ƿѹ�澯��ʱ		  0.1s */
    .delayPackUVAlarmRls = 30,							    /*�������Ƿѹ�澯�ָ���ʱ  0.1s */
    .cellVoltBalStart = 3800,				 				/*������������С��ѹ			 		mV */
    .voltDifBalStr = 50,									/*��������ѹ��      			 		mV */
    .voltDifBalEnd = 20,									/*�������ѹ��      			 		mV */
    .voltCellUVAlarm = 2900,								/*��ص���Ƿѹ�澯��ֵ 		 		mV */
    .voltCellUVAlarmRls = 3300,							    /*��ص���Ƿѹ�澯�ָ���ֵ 		mV */
    .delayCellUVAlarm = 30,									/*��ص���Ƿѹ�澯��ʱ		  0.1s */
    .delayCellUVAlarmRls = 30,							    /*���Ƿѹ�澯�ָ���ʱ		  0.1s */
    .voltPackUVPrt = 29000,									/*�������Ƿѹ������ֵ		 		mV */
    .voltPackUVPrtRls = 32000,								/*�������Ƿѹ�����ָ���ֵ 		mV */
    .delayPackUVPrt = 20,									/*�������Ƿѹ������ʱ 		  0.1s */
    .delayPackUVPrtRls = 30,								/*�������Ƿѹ�����ָ���ʱ  0.1s */
};

//������������
static t_CurParaCfgTypeDef const sCurParaCfg =
{
    .curChrgOCPrt = 6000,									/*������������ֵ     		 	mA */
    .dlyChrgOCPrt = 150,									/*������������ʱ				0.1s */
    .dlyChrgOCPrtRls = 300,									/*�����������ָ���ʱ		 	0.1s */
    .curDiscOCPrtS1 = 26000,								/*�ŵ��������1��ֵ				mA */
    .dlyDiscOCPrtS1 = 30,									/*�ŵ��������1��ʱ				0.1s */
    .dlyDiscOCPrtRlsS1 = 100,								/*�ŵ��������1�ָ���ʱ		 	0.1s */
    .curDiscOCPrtS2 = 27000,								/*�ŵ��������2��ֵ				mA */
    .dlyDiscOCPrtS2 = 10,									/*�ŵ��������2��ʱ				0.1s */
    .dlyDiscOCPrtRlsS2 = 100,								/*�ŵ��������2�ָ���ʱ		 	0.1s */
    .curDiscOCHardPrt = 36,									/*�ŵ�Ӳ������������ֵ		 	A  */
    .dlyDiscOCHardPrt = 50,									/*�ŵ�Ӳ������������ʱ 		 	ms */
    .dlyDiscOCHardPrtRls = 100,							    /*�ŵ�Ӳ�����������ָ���ʱ 	    0.1s */	//�趨8s��ʵ��10s����3s��ʱ�ж�
    .curShortCircuit = 200,									/*��·����						A  */
    .dlyShortCircuit = 400,									/*��·������ʱ					us */
    .dlyShortCircuitRls = 100,							    /*��·�����ָ���ʱ				0.1s */
    .curDiscOCAlarm = 25000,								/*�ŵ�����澯��ֵ				mA */
    .dlyDiscOCAlarm = 100,									/*�ŵ�����澯��ʱ				0.1s */
	.curDiscOCAlarmRls = 20000,							    /*�ŵ�����澯�ָ���ֵ			mA */
    .dlyDiscOCAlarmRlsS1 = 50,							    /*�ŵ�����澯�ָ���ʱ         	0.1s */
    .curChgOCPrt2 = 7500,									/*����������2��ֵ			   	mA */
    .dlyChgOCPrt2 = 10,										/*����������2��ʱ 			0.1s */
    .dlyChgOCPrt2RlsS1 = 300,								/*����������2�ָ���ʱ		    0.1s */
};

//�¶Ȳ�����ֵ
static t_TempParaCfgTypeDef const sTempParaCfg =
{
    //����ȹ���
    {
        .HighTempPrt = 45, 									/*���-���±�����ֵ			 	 �� */
        .DlyHighTPrt = 30,   								/*���-���±�����ʱ				 0.1s */
        .HighTempPrtRls = 40, 							    /*���-���±����ͷ���ֵ			 �� */
        .DlyHighTPrtRls = 50, 							    /*���-���±����ͷ���ʱ		     0.1s */
        .LowTempPrt = 2, 									/*���-���±�����ֵ				 �� */
        .DlyLowTPrt = 30, 									/*���-���±�����ʱ				 0.1s */
        .LowTempPrtRls = 7, 								/*���-���±����ͷ���ֵ			 �� */
        .DlyLowTPrtRls = 50, 								/*���-���±����ͷ���ʱ		     0.1s */
        
        .HighTempAlarm = 45,   							    /*���-���¸澯��ֵ			   	 �� */
        .DlyHighTAlarm = 30,   							    /*���-���¸澯��ʱ				 0.1s */
        .HighTempAlarmRls = 40, 						    /*���-���¸澯�ͷ���ֵ		 	 �� */
        .DlyHighTAlarmRls = 50, 						    /*���-���¸澯�ͷ���ʱ	         0.1s */

        .LowTempAlarm = 2,   							    /*���-���¸澯��ֵ			     �� */
        .DlyLowTAlarm = 30,   							    /*���-���¸澯��ʱ			 	 0.1s */
        .LowTempAlarmRls = 5, 						        /*���-���¸澯�ͷ���ֵ		   �� */
        .DlyLowTAlarmRls = 50,							    /*���-���¸澯�ͷ���ʱ		     0.1s */
    },
    //�ŵ��ȹ���
    {
        .HighTempPrt = 65,   								/*�ŵ�-���±�����ֵ			   	 �� */
        .DlyHighTPrt = 30,   								/*�ŵ�-���±�����ʱ				 0.1s */
        .HighTempPrtRls = 56, 							    /*�ŵ�-���±����ͷ���ֵ		 	 �� */
        .DlyHighTPrtRls = 50, 							    /*�ŵ�-���±����ͷ���ʱ		     0.1s */
        .LowTempPrt = -17,   								/*�ŵ�-���±�����ֵ			   	 �� */
        .DlyLowTPrt = 30,   								/*�ŵ�-���±�����ʱ				 0.1s */
        .LowTempPrtRls = -12, 							    /*�ŵ�-���±����ͷ���ֵ		 	 �� */
        .DlyLowTPrtRls = 50,								/*�ŵ�-���±����ͷ���ʱ		     0.1s */

        .HighTempAlarm = 55,   							    /*�ŵ�-���¸澯��ֵ			   	 �� */
        .DlyHighTAlarm = 50,   							    /*�ŵ�-���¸澯��ʱ				 0.1s */
        .HighTempAlarmRls = 50, 						    /*�ŵ�-���¸澯�ͷ���ֵ		 	 �� */
        .DlyHighTAlarmRls = 50, 						    /*�ŵ�-���¸澯�ͷ���ʱ	         0.1s */

        .LowTempAlarm = -10,   							    /*�ŵ�-���¸澯��ֵ			     �� */
        .DlyLowTAlarm = 50,   							    /*�ŵ�-���¸澯��ʱ			 	 0.1s */
        .LowTempAlarmRls = -8, 						        /*�ŵ�-���¸澯�ͷ���ֵ		   �� */
        .DlyLowTAlarmRls = 50,							    /*�ŵ�-���¸澯�ͷ���ʱ		     0.1s */
    },
    .tempMosHTPrt = 90,											/*MOS���±�����ֵ						 �� */
    .dlyMosHTPrt = 30,											/*MOS���±�����ʱ					 0.1s */
    .tempMosHTPrtRls = 60,									    /*MOS���±����ָ���ֵ				 �� */
    .dlyMosHTPrtRls = 50,										/*MOS���±����ָ���ʱ			 0.1s */

    .tempMosHTempAlarm = 80,									/*MOS���¸澯��ֵ					 �� */
    .dlyMosHTempAlarm = 30,										/*MOS���¸澯��ʱ				 0.1s */
    .tempMosHTAlarmRls = 60,									/*MOS���¸澯�ָ���ֵ		 	 �� */
    .dlyMosHTAlarmRls = 10,										/*MOS���¸澯�ָ���ʱ		 0.1s	*/
		
	.tempCellOTAlarm = 8,										/*��о�²����澯��ֵ			��*/
	.dlyCellOTempAlarm = 50,									/*��о�²����澯��ʱ	 	0.1s*/
	.tempCellOTAlarmRls = 5,									/*��о�²����澯�ָ���ֵ	��*/
	.dlyCellOTempAlarmRls = 50,								    /*��о�²����澯�ָ���ʱ	0.1s*/
};

//���������ֵ
static t_SOCParaCfgTypeDef const sSOCParaCfg =
{
    .designVoltage = 54600,  						/*��Ƶ�ѹ       				 mV*/
    .designCapacity = 10000,     					/*��ذ�����     				 mAh */
    .chrgEndCellVolt = 4150,    					/*����ֹ�����ѹ     		 	 mV */
    .chrgEndCurrent = 280,    	 					/*����ֹ����     				 mA */
    .chrgEndTime = 10,      						/*����ֹ��ʱʱ��      	 	  s*/
    .discEndCellVolt = 3000,    					/*�ŵ��ֹ�����ѹ      	 	 mV*/
    .discEndAvgVolt = 3140,       					/*�ŵ��ֹƽ����ѹ      	 	 mV*/
    .discEndTime = 10,      					    /*�ŵ��ֹ��ʱʱ��     		 	 s */
};


//==============================================================================
//�궨��
//==============================================================================
//=============================================================================================================
//�������
//=============================================================================================================
//ȫ���������ģ��
#define LEN_PACK_DATA            37
#define PACK_OUTPUT             (&gPackData[0])
#define gError                  (*((UNION_Sta *)(PACK_OUTPUT + 0))) //����
#define ErrWrtFlash             gError.Bits.B0
#define ErrReadFlash            gError.Bits.B1
#define NoConfigPara            gError.Bits.B2
#define ErrInitAFE              gError.Bits.B3
#define gMosSta                 (*((UNION_Sta*)(PACK_OUTPUT + 1)))//���״̬
#define DmosState               gMosSta.Bits.B0 //Dmos״̬
#define CmosState               gMosSta.Bits.B1 //Cmos״̬
#define PreventMosState			gMosSta.Bits.B2	//�����mos״̬
#define PreMosState             gMosSta.Bits.B3 //Ԥ��mos״̬
#define gInvalidSta             (*((UNION_Sta*)(PACK_OUTPUT + 2)))
#define PrtNoBalance            gInvalidSta.Bits.B0
#define PrtCellInvalid          gInvalidSta.Bits.B1
#define PrtChrgMosInvalid       gInvalidSta.Bits.B2
#define PrtDiscMosInvalid       gInvalidSta.Bits.B3
#define AlarmNoBalance          gInvalidSta.Bits.B4
#define gErrAFE                 (*((UNION_Sta*)(PACK_OUTPUT + 3)))
#define ErrDevice               gErrAFE.Bits.B0
#define ErrConfig               gErrAFE.Bits.B1 //����ʧ��
#define ErrCommBq               gErrAFE.Bits.B2
#define ErrMosState             gErrAFE.Bits.B3
#define ErrPara                 gErrAFE.Bits.B4
#define ErrBqNoWork				gErrAFE.Bits.B5
#define ErrOverride				gErrAFE.Bits.B6
#define gStatusAFE              (*((u8*)(PACK_OUTPUT + 4)))
#define gUserChrgModel          (*((u8*)(PACK_OUTPUT + 5))) //
#define gSystemModel            (*((u8*)(PACK_OUTPUT + 6))) //
#define gHistoryChgCount        (*((u16*)(PACK_OUTPUT + 7))) //

#define gHisDisEnergy           (*((u32*)(PACK_OUTPUT + 9))) //��ʷ�ŵ�������0.5wh
#define gHisDisCapacity         (*((u32*)(PACK_OUTPUT + 13))) //��ʷ�ŵ�������1mAh
#define gSelfDiscRate           (*((u32*)(PACK_OUTPUT + 17))) //�Էŵ���  ��λ��1%%
#define gExtremeChrgTime        (*((u32*)(PACK_OUTPUT + 21)))//���˳���ۼ�ʱ�� 0.1s
#define gExtremeStoreTime_Year  (*((u8*)(PACK_OUTPUT + 25))) //���˴���ۼ�ʱ��-��
#define gExtremeStoreTime_Mon   (*((u8*)(PACK_OUTPUT + 26))) //���˴���ۼ�ʱ��-��
#define gExtremeStoreTime_Day   (*((u8*)(PACK_OUTPUT + 27))) //���˴���ۼ�ʱ��-��
#define gExtremeStoreTime_Hour  (*((u8*)(PACK_OUTPUT + 28))) //���˴���ۼ�ʱ��-ʱ
#define gExtremeStoreTime_Min   (*((u8*)(PACK_OUTPUT + 29))) //���˴���ۼ�ʱ��-��
#define gExtremeStoreTime_Sec   (*((u8*)(PACK_OUTPUT + 30))) //���˴���ۼ�ʱ��-��
#define gExtremeStore_SecSum    (*((u32*)(PACK_OUTPUT + 31))) //���˴���ۼ�ʱ��-��
#define gResetParaCount         (*((u16*)(PACK_OUTPUT + 35))) //��ָ������ŷ����ز����Ĵ���

//////�������������ģ���ַ  
////#define LEN_CHARGE_DATA         29
////#define FAST_CHARGE_OUTPUT      (&gFastChargeData[0])
////#define gChargeTyp             (*((u8*)(FAST_CHARGE_OUTPUT + 0)))  //��������ͣ�0���޳������1��ä��������2�����������
////#define gChargeSta              (*((u8*)(FAST_CHARGE_OUTPUT + 1)))  //�����״̬��0�����������У�1��ä��״̬��2�����״̬��
////#define gChargeID               (*((u32*)(FAST_CHARGE_OUTPUT + 2)))  //�����ID
////#define gChargeSVID             (*((u32*)(FAST_CHARGE_OUTPUT + 6)))  //�����SVID
////#define gAuthState              (*((u8*)(FAST_CHARGE_OUTPUT + 10)))  //��Ȩ�����0��Ĭ��ֵ��1����Ȩͨ����2����Ȩʧ�ܣ�

////#define gSourceCap              (*((u16*)(FAST_CHARGE_OUTPUT + 11)))  //��������������ʣ�W

////#define gSourceCurrMinValue     (*((u16*)(FAST_CHARGE_OUTPUT + 13)))  //�����������Сֵ,10mA
////#define gSourceCurrStepRange    (*((u8*)(FAST_CHARGE_OUTPUT + 15)))  //�������������ֵ,10mA
////#define gSourceCurrStepNum      (*((u16*)(FAST_CHARGE_OUTPUT + 16)))  //�����������󲽽�����

////#define gSourceVolt1MinValue    (*((u16*)(FAST_CHARGE_OUTPUT + 18)))  //�������ѹ��Сֵ1, 10mV
////#define gSourceVolt1StepRange   (*((u16*)(FAST_CHARGE_OUTPUT + 20)))  //�������ѹ����ֵ1, 5mV
////#define gSourceVolt1StepNum     (*((u16*)(FAST_CHARGE_OUTPUT + 22)))  //�������ѹ��󲽽�����1

//#define gSourceVolt2MinValue    (*((u16*)(FAST_CHARGE_OUTPUT + 15)))  //�������ѹ��Сֵ2, 10mV
//#define gSourceVolt2StepRange   (*((u16*)(FAST_CHARGE_OUTPUT + 17)))  //�������ѹ����ֵ2, 5mV
//#define gSourceVolt2StepNum     (*((u16*)(FAST_CHARGE_OUTPUT + 19)))  //�������ѹ��󲽽�����2

//#define gSourceVolt3MinValue    (*((u16*)(FAST_CHARGE_OUTPUT + 21)))  //�������ѹ��Сֵ3, 10mV
//#define gSourceVolt3StepRange   (*((u16*)(FAST_CHARGE_OUTPUT + 23)))  //�������ѹ����ֵ3, 5mV
//#define gSourceVolt3StepNum     (*((u16*)(FAST_CHARGE_OUTPUT + 25)))  //�������ѹ��󲽽�����3

//#define gSourceVolt4MinValue    (*((u16*)(FAST_CHARGE_OUTPUT + 27)))  //�������ѹ��Сֵ4, 10mV
//#define gSourceVolt4StepRange   (*((u16*)(FAST_CHARGE_OUTPUT + 29)))  //�������ѹ����ֵ4, 5mV
//#define gSourceVolt4StepNum     (*((u16*)(FAST_CHARGE_OUTPUT + 31)))  //�������ѹ��󲽽�����4

//#define gSourceVolt5MinValue    (*((u16*)(FAST_CHARGE_OUTPUT + 33)))  //�������ѹ��Сֵ5, 10mV
//#define gSourceVolt5StepRange   (*((u16*)(FAST_CHARGE_OUTPUT + 35)))  //�������ѹ����ֵ5, 5mV
//#define gSourceVolt5StepNum     (*((u16*)(FAST_CHARGE_OUTPUT + 37)))  //�������ѹ��󲽽�����5

////#define gRequestVoltValue       (*((u16*)(FAST_CHARGE_OUTPUT + 24)))  //�������������ѹ��ֵ, 5mV
////#define gRequestCurrValue       (*((u16*)(FAST_CHARGE_OUTPUT + 26)))  //�����������������ֵ, 10mA
////#define gRequestResult          (*((u8*)(FAST_CHARGE_OUTPUT + 28)))  //��������0��Ĭ��ֵ��1����ѹ����2����������3�����ʳ�����4������




//��ѹ�������ģ���ַ  �ܳ���20�ֽ�
#define LEN_VOLT_DATA            38
#define VOLT_OUTPUT             (&gVoltData[0])
#define gVoltSum                (*((u32*)(VOLT_OUTPUT + 0)))      		//�ܵ�ѹ mV              2byte
#define gVoltAvg                (*((u16*)(VOLT_OUTPUT + 4)))      		//ƽ����ѹ mV            2byte       
#define gVoltMin                (*((u16*)(VOLT_OUTPUT + 6)))      		//�����С��ѹֵmV       2byte       
#define gVoltMax                (*((u16*)(VOLT_OUTPUT + 8)))      		//�������ѹֵmV       2byte       
#define gChVoltMin              (*((u8*)(VOLT_OUTPUT + 10)))       		//��С��ѹͨ��           1byte       
#define gChVoltMax              (*((u8*)(VOLT_OUTPUT + 11)))       		//����ѹͨ��           1byte
#define gVState                	(*((UNION_Sta*)(VOLT_OUTPUT + 12)))  	//�����ѹ״̬           1byte       
#define PrtOverV         	    gVState.Bits.B0                		    //��ѹ����
#define PrtHardOverV           	gVState.Bits.B1                				//���ع�ѹ����
#define AlarmCellUnderV		    gVState.Bits.B2							    //��ص���Ƿѹ�澯
#define PrtCellUnderV          	gVState.Bits.B3                				//����Ƿѹ����
#define PrtCellHardUnderV     	gVState.Bits.B4                				//��������Ƿѹ����
#define AlarmPackUnderV        	gVState.Bits.B5                				//�������Ƿѹ�澯
#define PrtPackUnderV			gVState.Bits.B6								 //�������Ƿѹ����
#define PrtDisConnect           gVState.Bits.B7                				//���߼��
#define gStaBalance             (*((u32*)(VOLT_OUTPUT + 13)))  				//�������״̬           4byte
#define gStaDisconnect     	    (*((u32*)(VOLT_OUTPUT + 17)))  				//�������״̬           4byte
#define gHistoryUVCount     	(*((u16*)(VOLT_OUTPUT + 21)))  			    //��ʷ���Ŵ���  
#define gVState2                (*((UNION_Sta*)(VOLT_OUTPUT + 23)))     	//�����ѹ״̬           1byte 
#define PrtOverV2         	    gVState2.Bits.B0                		    //��ѹ��������

#define gPackGain               (*((u16*)(VOLT_OUTPUT + 24)))  			    //ǰ��PCAK����
#define gTosGain                (*((u16*)(VOLT_OUTPUT + 26)))  			    //ǰ��TOS����
#define gLdGain                 (*((u16*)(VOLT_OUTPUT + 28)))  			    //ǰ��LD����  
#define gVdivOffset             (*((u16*)(VOLT_OUTPUT + 30)))  			    //ǰ�˲�����ѹ����  
#define gPackVolt               (*((u16*)(VOLT_OUTPUT + 32)))  			    //ǰ�˲���PCAK��ѹ
#define gTosVolt                (*((u16*)(VOLT_OUTPUT + 34)))  			    //ǰ�˲���TOS��ѹ
#define gLdVolt                 (*((u16*)(VOLT_OUTPUT + 36)))  			    //ǰ�˲���LD��ѹ  


//�����������ģ���ַ  �ܳ���13�ֽ�
#define LEN_CUR_DATA            12
#define CUR_OUTPUT              (&gCurData[0])
#define gCurrent                (*((s32*)(CUR_OUTPUT + 0)))      	//��ǰ����  ��λ mA     4byte
#define gACurValue              (*((u32*)(CUR_OUTPUT + 4)))       //����ֵ  ��λ mA       4byte
#define gIState                 (*((UNION_Sta*)(CUR_OUTPUT + 8))) //�����澯״̬1  1byte
#define PrtChrgOverC            gIState.Bits.B0                 	//����������
#define PrtChrgOverC2           gIState.Bits.B1										//����������2
#define AlarmDiscOverC          gIState.Bits.B2										//�ŵ�����澯
#define PrtDiscOverCLv1       	gIState.Bits.B3                 	//�ŵ��������1
#define PrtDiscOverCLv2         gIState.Bits.B4                 	//�ŵ��������2
#define PrtHardDiscOverCur    	gIState.Bits.B5                 	//�ŵ�Ӳ����������
#define PrtShortCircuit         gIState.Bits.B6                 	//��·����
#define gHistorySCCount         (*((u16*)(CUR_OUTPUT + 9)))		    //��ʷ��·����  1byte
#define gIState2                (*((UNION_Sta*)(CUR_OUTPUT + 11)))  //�����澯״̬2 1byte
#define PrtHardOCDL             gIState2.Bits.B0                    //Ӳ���ŵ����������
#define PrtHardSCDL             gIState2.Bits.B1                    //Ӳ����·������ 1byte


//�¶��������ģ���ַ  �ܳ���10�ֽ�
#define LEN_TEMP_DATA           12
#define TEMP_OUTPUT             (&gTempData[0])
#define gTempAvg                (*((s8*)(TEMP_OUTPUT + 0)))
#define gTempMin                (*((s8*)(TEMP_OUTPUT + 1)))      	            	//����¶�ֵ��           1byte
#define gTempMax                (*((s8*)(TEMP_OUTPUT + 2)))      		            //����¶�ֵ             1byte
#define gChTempMin              (*((u8*)(TEMP_OUTPUT + 3)))      		            //����¶�ֵͨ��         1byte
#define gChTempMax              (*((u8*)(TEMP_OUTPUT + 4)))      	            	//����¶�ֵͨ��  
#define gHistoryTempMax         (*((s8*)(TEMP_OUTPUT + 5)))      	            	//��о��ʷ����¶� 1byte
#define gTState1                (*((UNION_Sta*)(TEMP_OUTPUT + 6)))	                //�¶ȱ���״̬           1byte
#define PrtChrgHighT         	gTState1.Bits.B0    								//�����±���
#define PrtChrgLowT          	gTState1.Bits.B1   									//�����±���
#define AlarmDiscHighT       	gTState1.Bits.B2	  								//�ŵ���¸澯
#define PrtDiscHighT         	gTState1.Bits.B3    								//�ŵ���±���
#define AlarmDiscLowT         	gTState1.Bits.B4    								//�ŵ���¸澯
#define PrtDiscLowT         	gTState1.Bits.B5    								//�ŵ���±���
#define CellTempDisconn         gTState1.Bits.B6    								//��о�¶Ȳ�������
#define gBalTemp               (*((s8*)(TEMP_OUTPUT + 7))) 				            //�����о�¶�
#define gMosTemp              	(*((s8*)(TEMP_OUTPUT + 8))) 				        //��ŵ�MOS�¶�
#define gTState2               	(*((UNION_Sta*)(TEMP_OUTPUT + 9)))                  //�¶��������״̬           1byte
#define AlarmMosHighTemp        gTState2.Bits.B0    								//MOS���¸澯
#define PrtMosHighTemp          gTState2.Bits.B1    								//MOS���±���
#define AlarmCellTempOverTemp   gTState2.Bits.B2    								//��о�²����澯
#define MosTempDisconn          gTState2.Bits.B3    								//MOS�¶Ȳ�������
#define AlarmChrgHighT          gTState2.Bits.B4    								//�����¸澯
#define AlarmChrgLowT           gTState2.Bits.B5    								//�����¸澯


//SOC�������ģ���ַ   �ܳ���28�ֽ�
#define LEN_SOC_DATA            20
#define SOC_OUTPUT              (&gSOCData[0])
#define gSOC                    (*((u8*)(SOC_OUTPUT  + 0)))       	        //�ٷֱ�           %         1byte
#define gSOH                    (*((u8*)(SOC_OUTPUT  + 1)))       	        //����״̬         %         1byte
#define gCycleCount             (*((u16*)(SOC_OUTPUT + 2)))       	        //ѭ������         cycle     2byte
#define gPackCapacity           (*((u32*)(SOC_OUTPUT + 4)))       	        //�������         mAh       4byte 
#define gFullChrgCap            (*((u32*)(SOC_OUTPUT + 8)))       	        //���µ���������   mAh  	   4byte
#define gRemainingCap           (*((u32*)(SOC_OUTPUT + 12)))      	        //ʣ������         mAh   	   4byte
#define gBSOC         			(*((s16*)(SOC_OUTPUT + 16)))            	//BSOC     %%       2byte
#define gTSOC         			(*((s16*)(SOC_OUTPUT + 18)))            	//TSOC     %%       2byte
//#define gLimitDiscCurr        	(*((s16*)(SOC_OUTPUT + 20)))      	//�����ŵ����     mA       2byte
//#define gLimitChrgCurr         	(*((s16*)(SOC_OUTPUT + 22)))      	//����������     mA       2byte

//=============================================================================================================
//���ò������̶���
//=============================================================================================================
//PACKȫ�����ò���
#define gCellNum                (sPackParaCfg.cellNum)						//��о����						��
#define gRsense                 (sPackParaCfg.rsense)						//�������������С				m�� 
#define gVoltNoBalPrt           (sPackParaCfg.voltNoBalPrt)					//ʧ�Ᵽ��ѹ����ֵ				mV 
#define gVoltNoBalPrtRls        (sPackParaCfg.voltNoBalPrtRls)				//ʧ�Ᵽ���ͷ�ѹ����ֵ          mV 
#define gDlyNoBalPrt            (sPackParaCfg.dlyNoBalPrt)					//ʧ�Ᵽ����ʱ					0.1s	 
#define gDlyNoBalPrtRls			(sPackParaCfg.dlyNoBalPrtRls)				//ʧ�Ᵽ���ͷ���ʱ			    0.1s  
#define gVoltInvalPrt           (sPackParaCfg.voltInvalPrt)					//ʧЧ����ѹ����ֵ				mV 
#define gVoltInvalPrtRls        (sPackParaCfg.voltInvalPrtRls)				//ʧЧ�����ͷ�ѹ����ֵ          mV
#define gDlyInvalPrt            (sPackParaCfg.dlyInvalPrt)					//ʧЧ������ʱ					0.1s  
#define gDlyInvalPrtRls         (sPackParaCfg.dlyInvalPrtRls)				//ʧЧ�����ͷ���ʱ              0.1s  
#define gVoltNoBalAlarm         (sPackParaCfg.voltNoBalAlarm)				//ʧ��澯ѹ����ֵ				mV 
#define gVoltNoBalAlarmRls      (sPackParaCfg.voltNoBalAlarmRls)			//ʧ��澯�ͷ�ѹ����ֵ          mV 
#define gDlyNoBalAlarm          (sPackParaCfg.dlyNoBalAlarm)				//ʧ��澯��ʱ					0.1s	 
#define gDlyNoBalAlarmRls		(sPackParaCfg.dlyNoBalAlarmRls)				//ʧ��澯�ͷ���ʱ		    	0.1s  
#define gDlyPreDisc 	       	(sPackParaCfg.dlyPreDisc)					//Ԥ�ŵ���ʱ                    0.1s  

//��ѹ���ò���
#define gVoltOVPrt           	(sVoltParaCfg.voltOVPrt)      				//��ѹ������ֵ     mV   2byte
#define gVoltOVPrtRls       	(sVoltParaCfg.voltOVPrtRls)      			//��ѹ�����ָ���ֵ mV   2byte
#define gDelayOVPrt          	(sVoltParaCfg.delayOVPrt)					//��ѹ������ʱ     0.1s 1byte
#define gDelayOVPrtRls       	(sVoltParaCfg.delayOVPrtRls)				//��ѹ�����ָ���ʱ 0.1s 1byte
#define gVoltHardOVPrt        	(sVoltParaCfg.voltHardOVPrt)				//���ع�ѹ������ֵ     mV   2byte
#define gVoltHardOVPrtRls     	(sVoltParaCfg.voltHardOVPrtRls)				//���ع�ѹ�����ָ���ֵ mV   2byte
#define gDelayHardOVPrt       	(sVoltParaCfg.delayHardOVPrt)     		    //���ع�ѹ������ʱ		s	 1byte
#define gDelayHardOVPrtRls      (sVoltParaCfg.delayHardOVPrtRls)  		    //���ع�ѹ�����ָ���ʱ	s 1byte
#define gVoltCellUVPrt          (sVoltParaCfg.voltCellUVPrt)     			//����Ƿѹ������ֵ    	mV   2byte
#define gVoltCellUVPrtRls       (sVoltParaCfg.voltCellUVPrtRls )			//����Ƿѹ�����ָ���ֵ mV   2byte
#define gDelayCellUVPrt         (sVoltParaCfg.delayCellUVPrt)				//����Ƿѹ������ʱ     0.1s    1byte
#define gDelayCellUVPrtRls      (sVoltParaCfg.delayCellUVPrtRls)			//����Ƿѹ�����ָ���ʱ 0.1s    1byte
#define gVoltCellHardUVPrt		(sVoltParaCfg.voltCellHardUVPrt)		    //��������Ƿѹ������ֵ     mV   2byte
#define gVoltCellHardUVPrtRls	(sVoltParaCfg.voltCellHardUVPrtRls)	    	//��������Ƿѹ�����ָ���ֵ mV   2byte
#define gDelayCellHardUVPrt		(sVoltParaCfg.delayCellHardUVPrt)           //��������Ƿѹ������ʱ    ms   1byte
#define gDelayCellHardUVPrtRls	(sVoltParaCfg.delayCellHardUVPrtRls)        //��������Ƿѹ�����ָ���ʱ 0.1s   1byte
#define gVoltPackUVAlarm        (sVoltParaCfg.voltPackUVAlarm)				//���Ƿѹ�澯��ֵ     mV   2byte
#define gVoltPackUVAlarmRls     (sVoltParaCfg.voltPackUVAlarmRls)           //���Ƿѹ�澯�ָ���ֵ mV   2byte
#define gDelayPackUVAlarm       (sVoltParaCfg.delayPackUVAlarm)				//���Ƿѹ�澯��ʱ     0.1s   1byte
#define gDelayPackUVAlarmRls    (sVoltParaCfg.delayPackUVAlarmRls)		    //���Ƿѹ�澯�ָ���ʱ 0.1s    1byte
#define gCellVoltBalStart       (sVoltParaCfg.cellVoltBalStart) 			//������������С��ѹmV   2byte
#define gVoltDifBalStr          (sVoltParaCfg.voltDifBalStr)				//��������ѹ��      mV   2byte
#define gVoltDifBalEnd          (sVoltParaCfg.voltDifBalEnd)				//�������ѹ��      mV   2byte
#define gVoltCellUVAlarm        (sVoltParaCfg.voltCellUVAlarm)				//���Ƿѹ�澯��ֵ     mV   2byte
#define gVoltCellUVAlarmRls     (sVoltParaCfg.voltCellUVAlarmRls)           //���Ƿѹ�澯�ָ���ֵ mV   2byte
#define gDelayCellUVAlarm       (sVoltParaCfg.delayCellUVAlarm)				//���Ƿѹ�澯��ʱ    0.1s    1byte
#define gDelayCellUVAlarmRls    (sVoltParaCfg.delayCellUVAlarmRls)		    //���Ƿѹ�澯�ָ���ʱ 0.1s   1byte
#define gVoltPackUVPrt       	(sVoltParaCfg.voltPackUVPrt)	    		//�������Ƿѹ������ֵ     mV   2byte
#define gVoltPackUVPrtRls     	(sVoltParaCfg.voltPackUVPrtRls)     	    //�������Ƿѹ�����ָ���ֵ mV   2byte
#define gDelayPackUVPrt      	(sVoltParaCfg.delayPackUVPrt)				//�������Ƿѹ������ʱ    0.1s   1byte
#define gDelayPackUVPrtRls  	(sVoltParaCfg.delayPackUVPrtRls)			//�������Ƿѹ�����ָ��ָ���ʱ	0.1s    1byte

//�������ò���
#define gCurChrgOCPrt         	(sCurParaCfg.curChrgOCPrt)     				//������������ֵ     		 mA
#define gDlyChrgOCPrt     		(sCurParaCfg.dlyChrgOCPrt)       	    	//������������ʱ				0.1s 
#define gDlyChrgOCPrtRls      	(sCurParaCfg.dlyChrgOCPrtRls)       	    //�����������ָ���ʱ		 0.1s 
#define gCurDiscOCPrtS1         (sCurParaCfg.curDiscOCPrtS1)				//�ŵ��������1��ֵ				 mA 
#define gDlyDiscOCPrtS1      	(sCurParaCfg.dlyDiscOCPrtS1)				//�ŵ��������1��ʱ				 0.1s
#define gDlyDiscOCPrtRlsS1   	(sCurParaCfg.dlyDiscOCPrtRlsS1)				//�ŵ��������1�ָ���ʱ		 0.1s  
#define gCurDiscOCPrtS2         (sCurParaCfg.curDiscOCPrtS2)     		 	//�ŵ��������2��ֵ				 mA 
#define gDlyDiscOCPrtS2      	(sCurParaCfg.dlyDiscOCPrtS2)				//�ŵ��������2��ʱ				 0.1s
#define gDlyDiscOCPrtRlsS2   	(sCurParaCfg.dlyDiscOCPrtRlsS2)				//�ŵ��������2�ָ���ʱ		 0.1s
#define gCurDiscOCHardPrt    	(sCurParaCfg.curDiscOCHardPrt)				//�ŵ�Ӳ������������ֵ		 A  
#define gDlyDiscOCHardPrt      	(sCurParaCfg.dlyDiscOCHardPrt)				//�ŵ�Ӳ������������ʱ 		 ms 
#define gDlyDiscOCHardPrtRls  	(sCurParaCfg.dlyDiscOCHardPrtRls)			//�ŵ�Ӳ�����������ָ���ʱ 0.1s
#define gCurShortCircuit       	(sCurParaCfg.curShortCircuit)	    		//��·����								 A  
#define gDlyShortCircuit       	(sCurParaCfg.dlyShortCircuit)				//��·������ʱ						 us 
#define gDlyShortCircuitRls    	(sCurParaCfg.dlyShortCircuitRls)			//��·�����ָ���ʱ				 0.1s  
#define gCurDiscOCAlarm         (sCurParaCfg.curDiscOCAlarm)				//�ŵ�����澯��ֵ				 mA 
#define gDlyDiscOCAlarm      	(sCurParaCfg.dlyDiscOCAlarm)				//�ŵ�����澯��ʱ				 0.1s
#define gCurDiscOCAlarmRls 		(sCurParaCfg.curDiscOCAlarmRls)				//�ŵ�����澯�ָ���ֵ     mA 
#define gDlyDiscOCAlarmRlsS1 	(sCurParaCfg.dlyDiscOCAlarmRlsS1)			//�ŵ�����澯�ָ���ʱ     0.1s 
#define gCurChgOCPrt2			(sCurParaCfg.curChgOCPrt2)					//����������2��ֵ			   mA 
#define gDlyChgOCPrt2			(sCurParaCfg.dlyChgOCPrt2)					//����������2��ʱ 				 0.1s
#define gDlyChgOCPrt2RlsS1		(sCurParaCfg.dlyChgOCPrt2RlsS1)		    	//����������2�ָ���ʱ	   0.1s

//�¶����ò���
#define tChargeT                (&(sTempParaCfg.chargeT))   				//����ȹ�������        	
#define tDischargeT             (&(sTempParaCfg.dischargeT))  				//�ŵ��ȹ�������      	
#define gTempMosHTPrt        	(sTempParaCfg.tempMosHTPrt)					//MOS���±�����ֵ					 ��
#define gDlyMosHTPrt         	(sTempParaCfg.dlyMosHTPrt)	        	    //MOS���±�����ʱ					 0.1s
#define gTempMosHTPrtRls        (sTempParaCfg.tempMosHTPrtRls)     		    //MOS���±����ָ���ֵ			 ��
#define gDlyMosHTPrtRls         (sTempParaCfg.dlyMosHTPrtRls)				//MOS���±����ָ���ʱ			 0.1s
#define gTempMosHTempAlarm		(sTempParaCfg.tempMosHTempAlarm)		    //MOS���¸澯��ֵ				 ��
#define gDlyMosHTempAlarm		(sTempParaCfg.dlyMosHTempAlarm)		        //MOS���¸澯��ʱ		 		 0.1s
#define gTempMosHTAlarmRls		(sTempParaCfg.tempMosHTAlarmRls)			//MOS���¸澯�ָ���ֵ		 ��
#define gDlyMosHTAlarmRls		(sTempParaCfg.dlyMosHTAlarmRls)				//MOS���¸澯�ָ���ʱ 		 0.1s	
#define gTempCellOTAlarm		(sTempParaCfg.tempCellOTAlarm)				//��о�²����澯��ֵ		 ��
#define gDlyCellOTAlarm			(sTempParaCfg.dlyCellOTempAlarm)			//��о�²����澯��ʱ		 		 0.1s
#define gTempCellOTAlarmRls		(sTempParaCfg.tempCellOTAlarmRls)			//��о�²����澯�ָ���ֵ		 ��
#define gDlyCellOTAlarmRls		(sTempParaCfg.dlyCellOTempAlarmRls)	    	//��о�²����澯�ָ���ʱ		 		 0.1s

//SOC���ò���
#define gDesignVoltage          (sSOCParaCfg.designVoltage)         	//��Ƶ�ѹ       					 mV
#define gDesignCapacity         (sSOCParaCfg.designCapacity)         	//��ذ�����     					 mAh
#define gChrgEndCellVolt        (sSOCParaCfg.chrgEndCellVolt)         //����ֹ�����ѹ     		 mV 
#define gChrgEndCurrent         (sSOCParaCfg.chrgEndCurrent)        	//����ֹ����     				 mA
#define gChrgEndTime         	(sSOCParaCfg.chrgEndTime)        	//����ֹ��ʱʱ��      	 s
#define gDiscEndCellVolt        (sSOCParaCfg.discEndCellVolt)        	//�ŵ��ֹ�����ѹ      	 mV
#define gDiscEndAvgVolt         (sSOCParaCfg.discEndAvgVolt)        	//�ŵ��ֹƽ����ѹ      	 mV
#define gDiscEndTime         	(sSOCParaCfg.discEndTime)        	//�ŵ��ֹ��ʱʱ��     		 s

//������������
#define LEN_MANU_PARA           84
#define MANU_PARA               (&gManuParaCfg[0])
#define gManuName               ((u8*)(MANU_PARA + 0))     //��������
#define gDeviceName             ((u8*)(MANU_PARA + 10))    //��Ʒ����
#define gDeviceChemistry        ((u8*)(MANU_PARA + 20))    //��Ʒ��ѧ����
#define gFacturerData	          ((u8*)(MANU_PARA + 30))    //��Ʒ������������
#define gFactureDate            (*((u16*)(MANU_PARA + 46)))//��������,Bit0~4:Day��Χ1~31,Bit5~8:Month��Χ1~12,Bit9~15:Year��Χ0~127��1980ƫ�ƣ�
#define gCycleCntCfg            (*((u16*)(MANU_PARA + 48)))//ѭ������
#define LEN_SERIALNUM           32
#define gSerialNumber	          ((u8 *)(MANU_PARA + 52))   //������ 32 byte

//����������ɱ�־
#define CFG_FINISH_FLAG         ((u16)0x7F)

//��������FLASH��ַ(ͨ����λ����������)
#define CONFIG_STA_FLASH      0x00     //����״̬         ����  1byte
#define MANU_FLASH            0x04     //������������     ����  84byte
#define PACK_FLASH            0x70     //ȫ����������     ����  36byte
#define VOLT_FLASH            0xA0     //��ѹ��������     ����  64byte
#define CUR_FLASH             0x100    //������������     ����  124byte
#define TEMP_FLASH            0x1A0    //�¶���������     ����  84byte
#define SOC_FLASH			  0x210    //SOC��������      ����  32byte
#define CHGRECORD_FLASH		  0x240	   //���ʱ���¼���� ����	7byte

#define CYC_CNT_FLASH         0x36     //��ŵ�ѭ������ 	����  2byte ��MANU������EEPROM�д�Ŷ�Ӧ��ѭ��������ŵ�ַ
#define LEN_CONFIG_PARA       (SOC_FLASH + LEN_SOC_PARA + 1)
#define LAST_CHRG_TIME_EEP_OFFSET 36 //�ϴγ��ʱ��			����  6byte + 2byte CRC 
#define MAX_CHRG_INTERVAL1     44		 //�������ʱ��	����  2byte + 2byte CRC 
#define MAX_CHRG_INTERVAL2     48		 //�������ʱ��	����  2byte + 2byte CRC 
#define USER_DISCMODE_ADDR		 52		 //�û��ŵ�ģʽ     ����  2byte + 2byte CRC
#define USER_CHRGMODE_ADDR		 56		 //�û����ģʽ     ����  2byte + 2byte CRC
//������������
#define ORIGINAL_TYPE         1
#define COPY_TYPE             2
//���Ե�ַ (����оƬ����)
#define ORIGINAL_CFG          (FLASH_DATA_FISRTPAGE)
#define COPY_CFG              (FLASH_DATA_SECONDPAGE)
//#define SOX_NVM_ADD			(FLASH_DATA_THIRDPAGE)
//#define USER_CFG              (FLASH_DATA_FOURTHPAGE)
#define OTHER_EEPROM_CFG			(0xF640)
#define LEN_SECTION           2048

//=============================================================================================================
//������궨��
//=============================================================================================================
#define PACK_PARA_CMD       0x50
#define VOLT_PARA_CMD       0x51
#define CUR_PARA_CMD        0x52
#define TEMP_PARA_CMD       0x53
#define SOC_PARA_CMD        0x54
#define MANU_PARA_CMD       0x55

#define ZERO_CUR_CMD        0x60
#define SMALL_CUR_CMD       0x61
#define LARGE_CUR_CMD       0x62 //����У׼
#define RTC_CALIB_CMD       0x63 //RTCУ׼
#define VOLT_CALIB_CMD      0x64 //��ѹУ׼
#define SERIAL_NUM_CMD      0x70
#define R_EXTER_VER_CMD     0x71
#define CLR_SOE_CMD         0x72
#define R_SOE_NUM_CMD       0x73
#define R_FIRST_SOE_CMD     0x74
#define R_OTHER_SOE_CMD     0x75
#define R_INTER_VER_CMD     0x7F
#define R_CELL_VOLT_CMD     0x80
#define R_CELL_TEMP_CMD     0x81
#define R_TOTAL_INFO_CMD    0x90
#define R_VOLT_INFO_CMD     0x91
#define R_CUR_INFO_CMD      0x92
#define R_TEMP_INFO_CMD     0x93
#define R_SOC_INFO_CMD      0x94
#define R_OUT_INFO_CMD      0x9F
#define USER_INFO1          0xA0
#define USER_INFO2          0xA1
#define USER_INFO3          0xA2
#define USER_INFO4          0xA3
#define Z100_SEAL_CMD       0xB0
#define Z100_UNSEAL_CMD     0xB1
#define REQ_IAP_CMD         0xC0 //��������
#define ACK_CMD             0xE6 //ͨѶ����
#define PROTOCOL_CMD        0xE7 //Э�����Ͳ�ѯ


//==============================================================================
//ȫ�ֱ�������
//=============================================================================
extern u8 gPackData[LEN_PACK_DATA];
extern u8 gVoltData[LEN_VOLT_DATA];
extern u8 gCurData[LEN_CUR_DATA];
extern u8 gTempData[LEN_TEMP_DATA];
extern u8 gSOCData[LEN_SOC_DATA];

//����������ö���
extern u8 gManuParaCfg[LEN_MANU_PARA]; //��������
extern UserTestDataTypeDef gUserTestData;

extern u8 gWorkState;
extern u32 gCommCmd;
extern u16 gSocCaliCmd;
extern u16 gDreamSocCaliCmd;
extern u8 gConfigParaTask;              //����ID�ȵ�д��


//�������ݶ���
extern u8 gTestData[5];
extern s32 gRealCurr;
extern u32 gRealACurr;
extern u16 gCaliCurrFactor;	//У׼����ϵ��

extern const u8 gExternalVersion[4];
extern const u8 gInternalVersion[4];
extern const u8 gProtocolVersion[2];
extern const u8 gInternalRecognition[5];



extern u8 gRecordRelaxTime;
extern u8 gLEDState;
//SOC��������ṹ�����
//#pragma pack(1)
//typedef struct
//{
//		uint32_t 		designVoltage;   									/*��Ƶ�ѹ        				 mV */
//		uint32_t		designCapacity; 									/*��ذ�����      				 mAh */
//		uint16_t		chrgEndCellVolt;      							    /*����ֹ�����ѹ     		 mV */
//		int16_t			chrgEndCurrent;       							    /*����ֹ����     				 mA */
//		uint16_t		chrgEndTime;        								/*����ֹ��ʱʱ��      	 s*/
//		uint16_t		discEndCellVolt;      							    /*�ŵ��ֹ�����ѹ      	 mV*/
//		uint16_t		discEndAvgVolt;         					    	/*�ŵ��ֹƽ����ѹ      	 mV*/
//		uint16_t		discEndTime;        								/*�ŵ��ֹ��ʱʱ��      	 s */
//}t_SOCParaCfgTypeDef;

#pragma pack()


//==============================================================================
//�������� ������ʼ��
//==============================================================================

//���������ֵ
//static t_SOCParaCfgTypeDef const sSOCParaCfg =
//{
//		.designVoltage = 54600,  								/*��Ƶ�ѹ       						 mV*/
//		.designCapacity = 12500,     						    /*��ذ�����     					 mAh */
//		.chrgEndCellVolt = 4150,    						    /*����ֹ�����ѹ     		 	mV */
//		.chrgEndCurrent = 280,    	 						    /*����ֹ����     				 	mA */
//		.chrgEndTime = 10,      								/*����ֹ��ʱʱ��      	 	  s*/
//		.discEndCellVolt = 3000,    						    /*�ŵ��ֹ�����ѹ      	 	 mV*/
//		.discEndAvgVolt = 3140,       					        /*�ŵ��ֹƽ����ѹ      	 	 mV*/
//		.discEndTime = 10,      								/*�ŵ��ֹ��ʱʱ��     		 	 s */
//};






//===================================================================
//��������: void ParaConfigure(void)
//�������: void
//�������: void
//����ֵ  : void
//��������: ��������
//ע������: void
//===================================================================
void ParaConfigure(void);

//==============================================================================
//��������: u8 FlashWritePara(u16 Addr , u8* Data , u16 Length, u8 Type)
//�������: Addr Ҫд��Flash����ʼ���
//		    Data 	    Ҫд���������ʼ��ַ
//			Length   Ҫд������ݳ���
//�������: void
//��������: �޸�Flash����
//ע������:
//==============================================================================
u8 FlashWritePara(u16 Addr, u8* Data, u16 Length, u8 Type);


//==============================================================================
//��������: u8 FlashReadPara(u16 Addr, u8 *Data, u16 Length)
//�������: Addr Ҫд��Flash����ʼ���
//		   Data 	    Ҫд���������ʼ��ַ
//		   Length   Ҫд������ݳ���
//�������: void
//��������: ��FLASH����
//ע������:
//==============================================================================
u8 FlashReadPara(u16 Addr, u8 *Data, u16 Length, u8 Type);
//extern u8 gUpgradeCmd;
u8 Hex_Code(u8 eNum);

void Upgrade_JumpBoot(void);
//=======================================================================================
//��������: void SetRTCTime(t_Time tm)
//�������: t_Time Ҫ���õ�ʱ��ֵ
//�������: void
//����ֵ  : void
//��������: ����RTCʱ��
//ע������:
//=======================================================================================
void SetRTCTime(t_Time tm);

extern t_Time tTimeCurrent;

#endif


