#include ".\CTK_Library\Config.h"

#if IDLE_MODE
uint Idle_Cnt = 0;
bit Idle_Flag = 0;
uint xdata Idle_Wait_Count = 0;
uint xdata Idle_Time_Count = 0;
uint xdata Idle_Time_Count1 = 0;
uint xdata Step_In_Idle_Time = 0;
uint xdata Idle_Wake_Up_Time = 0;
#endif

#if IDLE_MODE

#pragma message "编译,IDLE功能"

//-----------------------------------------------------------------//
//函数名称： void Idle_IOSet()
//函数功能： 进入Idl前，设置应用中IO口状态，根据应用电路确定IO输出高或者低
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void Idle_IOSet()
{
    //根据应用设置使用的IO口状态

}
//-----------------------------------------------------------------//
//函数名称： Idle_IORecovrey()
//函数功能： 唤醒后，将使用的应用的IO口设置成需要的状态
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void Idle_IORecovrey()
{
    //根据应用还原IO口状态
}

//-----------------------------------------------------------------//
//函数名称： Idle_IO_Init()
//函数功能： Idle模式初始化IO,建议将未用到的IO口设置为输出为低
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void Idle_IO_Init()
{
    //根据应用初始化IO

}

//-----------------------------------------------------------------//
//函数名称： void Idle_Wake_Up_Init(uint _Step_In_Idle_Time,uint _Idle_Wake_Up_Time)
//函数功能： Idle模式初始化设置
//输入参数： uint _Step_In_Idle_Time为连续无按键触摸_Step_In_Idle_Time毫秒后进入睡眠模式(建议>=5000),该值必须大于一轮keysFlagSN置位的时间
//			 uint _Idle_Wake_Up_Time为最长等待唤醒时间，范围为0~7，0:11ms,1:23ms,2:46ms,3:92ms,4:184ms,5:368,6:737ms,7:1474ms
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void Idle_Wake_Up_Init(uint _Step_In_Idle_Time, uint _Idle_Wake_Up_Time)
{
    Idle_IO_Init();
    Step_In_Idle_Time = _Step_In_Idle_Time;//开启Time0，Timer0中断函数中使用。
    Idle_Wake_Up_Time = _Idle_Wake_Up_Time;

}
//-----------------------------------------------------------------//
//函数名称： void Idle()
//函数功能： 进入Idle模式函数，配置了手指触摸后进入睡眠的时间以及为触摸时扫描按键的时间
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void Idle()
{
    long differ_para = ((long)base_line_parallel[0] - (long)raw_data_parallel[0]);
    if(differ_para >= 0)
    {
        if(differ_para >= FTH_PARA)
        {
            Idle_Flag = 0;
            parallel_mode = 0;
        }
    }
    else
    {
        base_line_parallel[0] = raw_data_parallel[0];
    }

    if(Idle_Flag == 1)
    {

        Delay_Ms(1);//建议至少延时一个按键扫描时间

        LVDT_IE_CLR;//关低压中断
//					CTK_IE_CLR;//关CTK中断
        IIC_IE_CLR;//关IIC中断
        IIC_IE_CLR;//关外部中断2
        UART0_IE_CLR;//关串口中断
        UART1_IE_CLR;//关串口中断
        T2_IE_CLR;//关定时器2中断
        T1_IE_CLR;//关定时器1中断
        T0_IE_CLR;//关定时器0中断
        INT2_IE_CLR;//关外部中断2
        INT1_IE_CLR;//关外部中断1
        INT0_IE_CLR;//关外部中断0
        LED_IE_CLR;//关LED中断
        ADC_IE_CLR;//关ADC中断
        LVDT_IE_CLR;//关LVDT中断
        BOR_SET(1);//关闭掉电复位功能


//					CTK_BF7615AMXX_Set_Para(Reso,Prs,parallel_mode,Rb,Ref,pull_i_value_parallel,0,0);
//					CTK_PD_SET(0);
//					CTK_IE_SET;
//					IICCON &= ~IIC_EN;//关IIC工作使能
//					CTK_START;
//					PLL_WAKE_TIME_SET(7);//唤醒PPL时间设置0-7-(0.3ms~1ms)
//					WDT_ON_OFF(0x55);//关看门狗，仅等于0x55时关闭看门狗
//					SYS_WAIT_MODE_SET(1);//进入Wait模式
//					IICCON &= ~IIC_EN;//关IIC工作使能

        PLL_WAKE_TIME_SET(7);//唤醒PPL时间设置0-7-(0.3ms~1ms)
        WDT_ON_OFF(0x00);//关看门狗，仅等于0x55时关闭看门狗
        WDT_CTRL = Idle_Wake_Up_Time;//设置看门狗溢出时间
        Idle_IOSet();
        PCON = 0x01;//进入省电模式等待唤醒
        Idle_IORecovrey();
        BOR_SET(0);//开掉电复位功能
        WDT_ON_OFF(0);//开看门狗，仅等于0x55时关闭看门狗
        T0_IE_SET;//开定时器0中断
    }
    else
    {
        base_line_parallel[0] = raw_data_parallel[0];
//				base_line[24] = base_line_parallel[0];//Test
//				raw_data[24] = raw_data_parallel[0];//Test
    }

}
#endif
