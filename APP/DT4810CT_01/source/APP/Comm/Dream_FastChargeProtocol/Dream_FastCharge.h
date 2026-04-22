#ifndef  __DREAMFASTCHARGE_H__
#define  __DREAMFASTCHARGE_H__


#include <stdint.h>
#include "BSPUart.h"

//#pragma pack(1)
//typedef union
//{
//    uint16_t bytes;
//    struct
//    {
//        uint16_t MessageType : 8;   //数据类型
//        uint16_t MessageID : 4;     //数据ID，从0~7循环
//        uint16_t DataWordLen : 4;   //数据字长度,字长度,以4字节为单位
//    } bits;
//} u_Header;                     //充电器通讯报文头格式

//typedef struct
//{
//    uint8_t Sop;
//    u_Header Header;
//    uint8_t Message[28];
//    uint16_t CRC16;
////    uint8_t MsgWordLen;
//} t_FastChargeMessage;          //充电器通讯报文格式

//typedef union
//{
//    uint32_t bytes;
//    struct
//    {
//        uint32_t PID : 16;      //充电器产品ID
//        uint32_t VID : 16;      //充电器厂家ID
//    } bits;
//} t_ID;//充电器ID

//typedef union
//{
//    uint32_t bytes;
//    struct
//    {
//        uint32_t SVID1 : 16;    //
//        uint32_t SVID0 : 16;    //
//    } bits;
//} t_SVID;//充电器SVID，用于鉴权

//typedef struct
//{
//    uint8_t bytes[16];
//} t_AUTH;//鉴权数据

//typedef struct
//{
//    union
//    {
//        uint32_t bytes;
//        struct
//        {
//            uint32_t Capacity : 12;         //充电器支持的最大功率
//            uint32_t Reserved : 20;
//        } bits;
//    } Capacity;                             //功率参数
//    union
//    {
//        uint32_t bytes;
//        struct
//        {
//            uint32_t MaxStepNum     : 12;   //电流步进最大步数
//            uint32_t StepRange      : 6;    //电流步进幅度，单位10mA
//            uint32_t MinCurrValue   : 10;   //充电器可设置的最小电流值，单位10mA
//            uint32_t Reserved       : 4;
//        } bits;
//    } Current;                              //电流参数
//    union
//    {
//        uint32_t bytes;
//        struct
//        {
//            uint32_t MaxStepNum     : 10;   //电压步进最大步数
//            uint32_t StepRange      : 10;   //电压步进幅度，单位5mA
//            uint32_t MinVoltValue   : 12;   //充电器可设置的最小电压值，单位10mA
//        } bits;
//    } Voltage1;                             //电压参数1
//    union
//    {
//        uint32_t bytes;
//        struct
//        {
//            uint32_t MaxStepNum     : 10;   //电压步进最大步数
//            uint32_t StepRange      : 10;   //电压步进幅度，单位5mA
//            uint32_t MinVoltValue   : 12;   //充电器可设置的最小电压值，单位10mA
//        } bits;
//    } Voltage2;                             //电压参数2，预留
//    union
//    {
//        uint32_t bytes;
//        struct
//        {
//            uint32_t MaxStepNum     : 10;   //电压步进最大步数
//            uint32_t StepRange      : 10;   //电压步进幅度，单位5mA
//            uint32_t MinVoltValue   : 12;   //充电器可设置的最小电压值，单位10mA
//        } bits;
//    } Voltage3;                             //电压参数3，预留
//    union
//    {
//        uint32_t bytes;
//        struct
//        {
//            uint32_t MaxStepNum     : 10;   //电压步进最大步数
//            uint32_t StepRange      : 10;   //电压步进幅度，单位5mA
//            uint32_t MinVoltValue   : 12;   //充电器可设置的最小电压值，单位10mA
//        } bits;
//    } Voltage4;                             //电压参数4，预留
//    union
//    {
//        uint32_t bytes;
//        struct
//        {
//            uint32_t MaxStepNum     : 10;   //电压步进最大步数
//            uint32_t StepRange      : 10;   //电压步进幅度，单位5mA
//            uint32_t MinVoltValue   : 12;   //充电器可设置的最小电压值，单位10mA
//        } bits;
//    } Voltage5;                             //电压参数5，预留
//} t_SourceCap;                              //充电器SourceCapablility格式，电池向充电器请求电压值、电流值，需满足该格式

//typedef union
//{
//    uint32_t bytes;
//    struct
//    {
//        uint32_t Volt : 16;
//        uint32_t Current : 12;
//        uint32_t Reserved : 4;
//    } bits;
//} t_Request;//电池请求充电电压、电流
//typedef union
//{
//    uint32_t bytes;
//    struct
//    {
//        uint32_t RejectReason : 8;
//        uint32_t Reserved : 24;
//    } bits;
//} t_Response_Reject;//充电器拒绝充电请求原因

//typedef union
//{
//    uint32_t bytes;
//    struct
//    {
//        uint32_t Volt : 16;
//        uint32_t Current : 12;
//        uint32_t Reserved : 4;
//    } bits;
//} t_GetChargeVoltCurr;//获取当前充电器输出的电压电流，预留

//typedef union
//{
//    uint32_t bytes;
//    struct
//    {
//        uint32_t CurrentUnit : 8;
//        uint32_t Reserved : 24;
//    } bits;
//} t_Setting;//请求设置充电器，预留

//typedef union
//{
//    uint32_t bytes;
//    struct
//    {
//        uint32_t SettingResult : 1;
//        uint32_t FailureReason : 3;
//        uint32_t NewestCurrentUnit : 8;
//        uint32_t Reserved : 20;
//    } bits;
//} t_SettingResponse;//充电器回复设置结果，预留

//#pragma pack()

//typedef enum
//{
////    eChargeType_NoDevice = 0,   //无充电器
//    eChargeType_Common = 0,     //盲充充电器
//    eChargeType_Fast = 1,       //快充充电器
//} e_ChargeType;

//typedef enum
//{
//    eChargeSta_NoDevice = 0,
//    eChargeSta_ChargeCheck = 1,      //普通充电器状态（盲充）
//    eChargeSta_Common = 2, //智能充电器握手状态
//    eChargeSta_Fast = 3         //智能充状态
//} e_ChargeSta;


//typedef enum
//{
//    eHandshake_Default  = 0,    //初始值
//    eHandshake_Fail     = 1,    //握手失败，进入盲充模式
//    eHandshake_Err      = 2,    //握手错误，重新握手流程
//    eHandshake_Succeed  = 3     //握手超过，进入快充模式
//} e_HandshakeEvent;

//typedef enum
//{
//    eStep_ChargeTypeCheck = 0,    //快充器类型判断
//    eStep_GetID = 1,          //获取ID阶段
//    eStep_GetSVID = 2,        //获取SVID阶段
//    eStep_Auth = 3,           //鉴权阶段
//    eStep_GetSourceCap = 4,   //获取充电器信息阶段
//    eStep_Request = 5,        //充电请求电压、电流阶段
//} e_FastChargeStep;

//typedef enum
//{
//    eAuth_Default = 0,      //默认值
//    eAuth_Succeed = 1,      //鉴权成功
//    eAuth_Fail = 2,         //鉴权失败
//} e_AuthResult;


//typedef enum
//{
//    eFastCharge_GetID = 0x02,//请求ID
//    eFastCharge_ID_Response = 0x03,//回复ID
//    
//    eFastCharge_GetSVID = 0x04,//请求SVID
//    eFastCharge_SVID_Response = 0x05,//回复
//    
//    eFastCharge_GetSourceCapability = 0x06,     //请求请求格式信息
//    eFastCharge_SourceCapabilityResponse = 0x07,//回复请求格式信息
//    
//    eFastCharge_Request = 0x08,//请求充电电压、电流
//    eFastCharge_Accept = 0x09,//回复同意
//    eFastCharge_Reject = 0x0A,//回复拒绝
//    eFastCharge_PowerSupplyReady = 0x0B,//回复电源就绪
//    
//    eFastCharge_GetVoltCurr = 0x16,//请求充电器实时电压、电流
//    eFastCharge_VoltCurr_Response = 0x17,//回复充电器实时电压、电流
//    
//    eFastCharge_GetRevision = 0x18,//请求充电器版本
//    eFastCharge_RevisionResponse = 0x19,//回复充电器版本
//    
//    eFastCharge_StopHeartBeat = 0x1A,//预留
//    eFastCharge_StopHeartBeatAck = 0x1B,//预留
//    
//    eFastCharge_AuthenticationRequest = 0x1C,//鉴权请求
//    eFastCharge_AuthenticationResponse = 0x1D,//鉴权回复
//    
//    eFastCharge_IndicatorLightRequest= 0x1E,//请求设置充电器
//    eFastCharge_IndicatorLightResponse = 0x1F,//回复设置充电器是否成功
//} e_FastChargeMessageType;


//#define DATA_WORDLEN_ID     1
//#define DATA_WORDLEN_SVID   1
//#define DATA_WORDLEN_AUTH   2
//#define DATA_WORDLEN_CHARGE_INFO    6
//#define DATA_WORDLEN_REQUEST    1
//#define DATA_WORDLEN_REVISION   1
//#define DATA_WORDLEN_GET_VOLT_CURR    1
//#define DATA_WORDLEN_SET    1

//#define FRAME_SOP   0xAA
////#define 

//extern u8 gFastChargStep;
//extern u8 gHandshakeEventFlag;
//extern u8 gChargeSta;

//void ResponseMsgManage(t_UartBufferTypeDef *RcvBuf);
//void ChargeCheckTask(void);





#endif
