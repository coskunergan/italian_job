#include ".\BF7615BMXX_XXXX_Library\Config.h"
#if IDLE_MODE
uint Idle_Cnt = 0;
bit Idle_Flag = 0;
uint xdata Idle_Wait_Count = 0;
uint xdata Idle_Time_Count = 0;
uint xdata Idle_Time_Count1 = 0;
uint xdata Step_In_Idle_Time = 0;
uint xdata Idle_Wake_Up_Time = 0;

unsigned int  xdata raw_data_parallel[1] =  {0};
unsigned int  xdata base_line_parallel[1] = {0};
unsigned char xdata Cnt_Par[4] = 0;
#endif

#if IDLE_MODE

#pragma message "编译,IDLE功能"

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
//			 uint _Idle_Wake_Up_Time为最长等待唤醒时间，范围为0~7，0:18ms,1:36ms,2:72ms,3:144ms,4:288ms,5:576ms,6:1156ms,7:2304ms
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
    long differ_para = 0;

    if(Idle_Flag == 1)
    {
        if(ctk_para_done == 1)//中断扫描完一轮
        {
            CTK_IE_CLR;//关CTK中断
            differ_para = ((long)base_line_parallel[0] - (long)raw_data_parallel[0]);

            if(differ_para >= 0)
            {
                if(differ_para >= FTH_PARA)
                {


                    Cnt_Par[0]++;
                    if(Cnt_Par[0] >= 0)
                    {

                        Cnt_Par[0] = 0;

                        Idle_Flag = 0;
                        parallel_mode = 0;


                        differ_para = 0;
                        Idle_Time_Count1 = 0;
                        Idle_Wait_Count = 0;

                    }
                    Cnt_Par[1] = 0;
                    Cnt_Par[2] = 0;
                    Cnt_Par[3] = 0;

                }
                else if(differ_para >= FTH_PARA / 5)
                {
                    Cnt_Par[1]++;
                    if(Cnt_Par[1] >= PAR_PnoiseRenMaxCnt)
                    {
                        Cnt_Par[1] = 0;
                        base_line_parallel[0] -= 5;
                    }
                    Cnt_Par[0] = 0;
                    Cnt_Par[2] = 0;
                    Cnt_Par[3] = 0;


                }

                else if(differ_para >= 0)
                {
                    Cnt_Par[2]++;
                    if(Cnt_Par[2] >= PAR_PnoiseRenMaxCnt)
                    {
                        Cnt_Par[2] = 0;
                        base_line_parallel[0]--;
                    }
                    Cnt_Par[0] = 0;
                    Cnt_Par[1] = 0;
                    Cnt_Par[3] = 0;

                }
            }
            else
            {

                Cnt_Par[3]++;
                if(Cnt_Par[3] >= PAR_NnoiseRenMaxCnt)
                {
                    Cnt_Par[3] = 0;
                    base_line_parallel[0] = raw_data_parallel[0];
                }
                Cnt_Par[0] = 0;
                Cnt_Par[1] = 0;
                Cnt_Par[2] = 0;
            }

#if (TRACEMODE == 0)
            if(Idle_Flag == 1)
            {

                LVDT_IE_CLR;//关低压中断
                IIC_IE_CLR;//关IIC中断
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
                BOR_SET(1);//0为开掉电复位，1关掉电复位

                WDT_IE_SET;	//开WDT中断使能
                WDT_CTRL = Idle_Wake_Up_Time;//设置看门狗溢出时间

                ADC_PD(1);//0为ADC开，1为ADC关

                Idle_IO_Init();

                CTK_STOP;
                CTK_IE_CLR;//关CTK中断
                CTK_PD_SET(1);//0为CTK开，1为CTK关

                PCON = 0x01;//进入省电模式等待唤醒

                BOR_SET(0);//0为开掉电复位，1关掉电复位
                CTK_PD_SET(0);//0为CTK开，1为CTK关
                CTK_IE_SET;//开CTK中断
                CTK_START;

                Idle_IORecovrey();
                T0_IE_SET;//开定时器0中断,唤醒后根据实际应用开启模块功能
            }
#endif

            ctk_para_done = 0;
            CTK_IE_SET;//开CTK中断
        }

#if TRACEMODE

        raw_data[25] = raw_data_parallel[0];
        base_line[25] = base_line_parallel[0];//查看并联模式数据时，raw_data[25]对应的SNS关闭

#endif

    }//IDLE
    else
    {
#if TRACEMODE

        raw_data[25] = raw_data_parallel[0];
        base_line[25] = base_line_parallel[0];//查看并联模式数据时，raw_data[25]对应的SNS关闭

#endif
    }

}
#endif

