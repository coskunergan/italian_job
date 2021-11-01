#ifndef __BF7615AMXX_API_H__
#define __BF7615AMXX_API_H__

#include ".\CTK_Library\BF7615AMXX\BF7615AMXX_API_ADC.h"
#include ".\CTK_Library\BF7615AMXX\BF7615AMXX_API_Idle.h"
#include ".\CTK_Library\BF7615AMXX\BF7615AMXX_API_Sleep.h"


/*各模块功能预编译配置*/
#define	SYSCLK_SEL			0//系统时钟选择0-12MHz,1-8MHZ,2-4MHz,3-1MHz

#define DELAY_MS_EN 		0//ms延时函数，			 			1:使能编译，0:不使能编译
#define DELAY_US_EN 		0//us延时函数，			 			1:使能编译，0:不使能编译

#define POW_DOWN_RST_EN 1	//掉电复位设置，		 		1:使能编译，0:不使能编译
#define POW_UP_DELAY 		0//上电延时开关，		 			1:使能编译，0:不使能编译




#if   (SYSCLK_SEL == 0)//SYS-12Mhz
#define SYS_CLK 4
#define SYS_CLK_FRE 12
#elif (SYSCLK_SEL == 1)//SYS-08Mhz
#define SYS_CLK 5
#define SYS_CLK_FRE 8
#elif (SYSCLK_SEL == 2)//SYS-04Mhz
#define SYS_CLK 6
#define SYS_CLK_FRE 4
#elif (SYSCLK_SEL == 3)//SYS-01Mhz
#define SYS_CLK 7
#define SYS_CLK_FRE 1
#else
#define SYS_CLK  		0//SYS-其它Mhz
#define SYS_CLK_FRE 16
#endif

#define SYS_CLK_SET(x)	{SYS_CLK_CFG &= ~(0x0E);SYS_CLK_CFG |= (0x0E&(x<<1));}//(0--12Mhz,1--08Mhz,2--04Mhz,3--01Mhz)
#define SYS_CLK_ON_OFF(x) {SYS_CLK_CFG &= ~(0x01);SYS_CLK_CFG |= (0x01&(x<<0));}//0为开系统时钟，1为关系统时钟 
#define RC_32K_VOL_SET(x) {REG_ADDR = 0x2D;REG_DATA &= ~(0x80);REG_DATA |= (0x80&(x<<7));}//1为RC32K 5V供电时选择，0为RC32K 3.3V供电时选择
#define BOR_SET(x) {REG_ADDR = 0x2D;REG_DATA &= ~(0x20);REG_DATA |= (0x20&(x<<5));}//0为开掉电复位，1关掉电复位
#define SYS_WAIT_MODE_SET(x) {SYS_CLK_CFG &= ~(0x10);SYS_CLK_CFG |= (0x10&(x<<4));}//0为退出AIT模式，1为进入WAIT模式
#define PLL_WAKE_TIME_SET(x) {REG_ADDR = 0x30;REG_DATA &= ~(0x07);REG_DATA |= (0x07&(x<<0));}//唤醒PPL时间设置0-7-(0.3ms~1ms)

#define WDT_TIMER(x) WDT_CTRL = x	 //设置WDT溢出时间(0~15--18ms~2.304S)7--2.304S
#define WDT_ON_OFF(x) WDT_EN = x	//仅等于0x55时关闭看门狗
#define WDT_IE_SET   IEN1 |= 0x80 	//开WDT中断使能
#define WDT_IE_CLR   IEN1 &= ~0x80 	//关WDT中断使能
#define WDT_IP_SET   IPL1 |= 0x80 	//设置WDT中断优级为高
#define WDT_IP_CLR   IPL1 &= ~0x80 	//设置WDT中断优级为低
#define WDT_INT_FLAG_CLR IRCON1 &= ~0x80;INT_PE_STAT = ~0x10 // 清除WDT中断标志位

extern void Set_Sys_Clk(void);
extern void WDT_Init(void);

extern void CFG_Check(void);



#if((DELAY_MS_EN == 1)||(ADC_IS_OPEN != 0)||(IDLE_MODE != 0)||(SLEEP_MODE != 0))
extern void Delay_Ms(uint ms);//1-1ms
#endif



#if(DELAY_US_EN == 1)
extern void Delay_Us(uint us);
#endif

#if(POW_UP_DELAY == 1)
extern void Pow_Up_Delay(uint ms);
#endif



#endif