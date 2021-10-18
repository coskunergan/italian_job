#include ".\CTK_Library\Config.h"

//-----------------------------------------------------------------//
//函数名称： void CFG_Check(void)
//函数功能： 配置字对比判断(对应MCU02芯片)
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//

////void CFG_Check(void)
////{
////    unsigned char i = 0;
////    unsigned char code add_cfg_Bit[14] = {0x0E, 0x7F, 0x7F, 0xFF, 0x1F, 0xFF, 0x3F, 0x1F, 0x7F, 0xFF, 0xFF, 0x1F, 0xFF, 0xFF};
////    unsigned int code cfg_addr[14] = {0x81FF, 0x41FF, 0x41FD, 0x41FB, 0x41F9, 0x41F7, 0x41F5, 0x41F3, 0x41F1, 0x41EF, 0x81FE, 0x81FD, 0x41ED, 0x41EB};

////    EA = 0;//关总中断
////    for(i = 0; i < 14; i++)
////    {
////        SPROG_CMD = 0x88;
////        SPROG_ADDR_H = cfg_addr[i] >> 8;
////        SPROG_ADDR_L =  cfg_addr[i];
////        REG_ADDR = i;
////        if((SPROG_RDATA & add_cfg_Bit[i]) != (REG_DATA & add_cfg_Bit[i]))
////        {
////            SOFT_RST = 0x55;
////        }
////    }

////    SPROG_CMD = 0x88;
////    SPROG_ADDR_H = 0x41DC >> 8;
////    SPROG_ADDR_L = 0x41DC;
////    CFG_Rb = SPROG_RDATA;

////    SPROG_CMD = 0;
////    SPROG_ADDR_H = 0;
////    SPROG_ADDR_L = 0;
////    EA = 1;//开总中断
////}


//-----------------------------------------------------------------//
//函数名称： void Delay_Us(uint us)
//函数功能： 延时为几us
//输入参数： us
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
#if(DELAY_US_EN == 1)
#pragma message "编译，void Delay_Us(uint us)"
void Delay_Us(uint us)//1--2.38us@12MHz;10-11.8us@12MHz;100-106us@12MHz;1000-1.045ms
{
    for(; us > 0; us--)
    {
        WDT_CTRL = 0x07;
    }
}

#endif
//-----------------------------------------------------------------//
//函数名称： void Set_Sys_Clk(void)
//函数功能： 系统时钟设置
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void Set_Sys_Clk(void)
{
    SYS_CLK_SET(SYS_CLK);//(0--12Mhz,1--08Mhz,2--04Mhz,3--01Mhz)
    SYS_CLK_ON_OFF(0);//0为开系统时钟，1为关系统时钟
}


//-----------------------------------------------------------------//
//函数名称： void Pow_Delay(uint t)
//函数功能： 上电延时函数
//输入参数： t
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//

#if(POW_UP_DELAY == 1)
#pragma message "编译，void Pow_Up_Delay(uint ms)函数"
void Pow_Up_Delay(uint ms)//1--1ms@12MHz;10-10.05ms@12MHz;100-100ms@12MHz;1000-1000ms
{
    uint a = 954, b = ms;
#if(SWITCH_TRACEMODE == 0)
#pragma message "工作模式，开启上电延时"
    for(b = ms; b > 0; b--)
    {
        for(a = 954; a > 0; a--)
        {
            WDT_CTRL = 0x07;
        }
    }
#endif
}
#endif

//-----------------------------------------------------------------//
//函数名称： void Delay_Ms(uint t)
//函数功能： ms延时函数
//输入参数： t
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//

#if ((DELAY_MS_EN == 1)||(ADC_IS_OPEN != 0)||(IDLE_MODE != 0)||(SLEEP_MODE != 0))
#pragma message "编译，void Delay_Ms(uint ms)函数"
void Delay_Ms(uint ms)//1--1ms@12MHz;10-10.05ms@12MHz;100-100ms@12MHz;1000-1000ms
{
    uint a = 954, b = ms;
    for(b = ms; b > 0; b--)
    {
        for(a = 954; a > 0; a--)
        {
            WDT_CTRL = 0x07;
        }
    }
}
#endif



//-----------------------------------------------------------------//
//函数名称： void WDT_Init(void)
//函数功能： 看门狗初始化
//输入参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void WDT_Init(void)
{
#if CHIP_BF7615AMXX

    EA = 0;//关总中断；
    WDT_IP_CLR;//设置WDT中断优级为低，根据实际应运设置优先级
    WDT_INT_FLAG_CLR;//清除看门狗中断标志
    RC_32K_VOL_SET(1);//1为RC32K 5V供电时选择，0为RC32K 3.3V供电时选择
    WDT_ON_OFF(0);//仅等于0x55时关闭看门狗
    WDT_CTRL = 7;//设置WDT溢出时间(0~15--18ms~2.304S)7--2.304S
    WDT_IE_SET;	//开WDT中断使能
    EA = 1;//开总中断

#endif
}
