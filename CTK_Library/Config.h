#ifndef __CONFIG_H__
#define __CONFIG_H__

typedef unsigned char uchar;
typedef unsigned int  uint;
typedef unsigned long ulong;
typedef unsigned char BYTE;


#define TRUE  1
#define FALSE 0


#define OPEN  1
#define CLOSE 0

#define TRACEMODE_UART  0
#define TRACEMODE_IIC       1


#define CHIPTYPE   TRUE

#define CHIP_BF7615AMXX (CHIPTYPE == BF7615AMXX)



/*
芯片系列：CHIP_BF7615AMXX。
芯片选型：只能选择一种芯片型号定义为"TURE",其于的芯片型号定义为"FALSE"。
调试模式：将"TRACEMODE"定义为"TRUE"时为调试模式，定义为"FALSE"时为工作模式。
通道开启：将"OPENSNS"对应的位设置为1表示开启该触摸通道。
*/
/*******************************配置部分*******************************************/
/********芯片选择：TRUE表示该系列芯片，FALSE表示未选择系列该芯片***/
#define BF7615AMXX TRUE
/******************TRUE: 调试模式*********
*******************FALSE: 工作模式********/
#define TRACEMODE  0

#define SNS_NUM         0//1~32：配置最大按键扫描数
#define CS_RAW_COUNT    20//滤波处理按键扫描次数


/***通道开启： SCAN_XX:0~31,SCAN_00~SCAN_SNS_NUM有效，SCAN_00不能为255***/
#define SCAN_00 29
#define SCAN_01 28
#define SCAN_02 27
#define SCAN_03 26

#define SCAN_04 25
#define SCAN_05 24
#define SCAN_06 23
#define SCAN_07 22

#define SCAN_08 21
#define SCAN_09 20
#define SCAN_10 17
#define SCAN_11 16

#define SCAN_12 11
#define SCAN_13 10

#define SCAN_14 10
#define SCAN_15 10
#define SCAN_16 18
#define SCAN_17 19
#define SCAN_18 20
#define SCAN_19 21

#define SCAN_20 22
#define SCAN_21 23
#define SCAN_22 24
#define SCAN_23 25

#define SCAN_24 26
#define SCAN_25 27
#define SCAN_26 28
#define SCAN_27 29

#define SCAN_28 30
#define SCAN_29 31
#define SCAN_30 8
#define SCAN_31 9


//左起   A B C
#define J1_ON    PB6=1  // A 内圈
#define J1_OFF   PB6=0  // A 内圈

#define J2_ON    PB7=1    //C 
#define J2_OFF   PB7=0   //C

//#define J3_ON    PE0=1
//#define J3_OFF   PE0=0

#define J3_ON    PE1=1// A 中圈
#define J3_OFF   PE1=0 // A 中圈

#define J4_ON    PE2=1  //  B
#define J4_OFF   PE2=0  //  B

#define J6_ON    PE3=1
#define J6_OFF   PE3=0

#define J7_ON    PE4=1
#define J7_OFF   PE4=0

#define J8_ON    PE5=1 // A 外圈
#define J8_OFF   PE5=0  // A 外圈

//#define J9_ON    _pa6=1
//#define J9_OFF     _pa6=0

#define Jall_ON    {PE3=1;PE0=1;}
#define Jall_OFF   {PE3=0;PE0=0;}

/***通道开启： SCAN_XX:0~31,SCAN_00~SCAN_SNS_NUM有效***/

/*******************手指阈值设置********/
#define FTH00 150
#define FTH01 150
#define FTH02 150
#define FTH03 150
#define FTH04 150
#define FTH05 150
#define FTH06 150
#define FTH07 150
#define FTH08 150
#define FTH09 150
#define FTH10 150
#define FTH11 150
#define FTH12 150
#define FTH13 150
#define FTH14 150
#define FTH15 150
#define FTH16 150
#define FTH17 150
#define FTH18 150
#define FTH19 150
#define FTH20 150
#define FTH21 150
#define FTH22 150
#define FTH23 150
#define FTH24 150
#define FTH25 150
#define FTH26 150
#define FTH27 150
#define FTH28 150
#define FTH29 150
#define FTH30 150
#define FTH31 150

#define FTH_PARA 150//并联模式手指阈值


/*******************电流源手动设置********/
#define PUIV00 300
#define PUIV01 300
#define PUIV02 300
#define PUIV03 300
#define PUIV04 300
#define PUIV05 300
#define PUIV06 300
#define PUIV07 300
#define PUIV08 300
#define PUIV09 300
#define PUIV10 300
#define PUIV11 300
#define PUIV12 300
#define PUIV13 300
#define PUIV14 300
#define PUIV15 300
#define PUIV16 300
#define PUIV17 300
#define PUIV18 300
#define PUIV19 300
#define PUIV20 300
#define PUIV21 300
#define PUIV22 300
#define PUIV23 300
#define PUIV24 300
#define PUIV25 300
#define PUIV26 300
#define PUIV27 300
#define PUIV28 300
#define PUIV29 300
#define PUIV30 300
#define PUIV31 300

#define B_buer  15
#define b_30mt 1800

#define  NTC_HIGH  85
#define  NTC_SHORT 0
#define  NTC_OPEN  250
/*******************************配置部分*******************************************/
#if CHIP_BF7615AMXX
#include "absacc.h"
#include "intrins.h"
#include ".\CTK_Library\Touch_MCU_Init.h"
#include ".\CTK_Library\BF7615AMXX\BF7615AMXX.H"
#include ".\CTK_Library\BF7615AMXX\BF7615AMXX_CTK.H"
#include ".\CTK_Library\BF7615AMXX\BF7615AMXX_API.h"
#include ".\CTK_Library\BF7615AMXX\BF7615AMXX_API_TK.H"
#include ".\CTK_Library\BF7615AMXX\BF7615AMXX_API_Timer.h"
#include ".\CTK_Library\BF7615AMXX\BF7615AMXX_API_UART.h"
#include ".\CTK_Library\BF7615AMXX\BF7615AMXX_API_INT.h"
#include ".\CTK_Library\BF7615AMXX\BF7615AMXX_API_IIC.h"
#include ".\CTK_Library\BF7615AMXX\BF7615AMXX_API_PWM.h"
#include ".\CTK_Library\BF7615AMXX\BF7615AMXX_API_LVDT.h"
#include ".\CTK_Library\BF7615AMXX\BF7615AMXX_API_ADC.h"
#include ".\CTK_Library\BF7615AMXX\BF7615AMXX_API_LED.h"
#include ".\CTK_Library\BF7615AMXX\BF7615AMXX_API_Idle.h"
#include ".\CTK_Library\BF7615AMXX\BF7615AMXX_API_Sleep.h"
#include ".\CTK_Library\BF7615AMXX\BF7615AMXX_API_LCD.h"
#include ".\CTK_Library\BF7615AMXX\BF7615AMXX_API_EEPROM.h"

#include ".\Project\Project.h"

#if (TRACEMODE == TRUE)
#include ".\CTK_Library\BF7615AMXX\BF7615AMXX_TraceMode.h"
#endif

#endif



#if SNS_NUM

extern void CTK_Set_Para(void);
extern unsigned int   code  FTH[];
extern unsigned int     code    PUIV[];
extern unsigned char  xdata sensor_open[];
extern unsigned int   xdata pull_i_value[];
extern unsigned char  xdata touch_left_count[];
extern unsigned char  xdata over_p_noise_count[];
extern unsigned char  xdata under_p_noise_count[];
extern unsigned char  xdata over_n_noise_count[];
extern unsigned char  xdata under_n_noise_count[];
extern unsigned char  xdata n_base_line_reno_count[];
extern unsigned int     xdata rawData_Tem[];
extern unsigned int     xdata differ_tem[];
extern unsigned int   xdata n_base_line[];
extern unsigned char  xdata touch_confirm_count[];
#endif

#endif
