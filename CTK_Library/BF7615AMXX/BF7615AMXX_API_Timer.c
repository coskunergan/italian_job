#include ".\CTK_Library\Config.h"

#if LED
code  uchar led_site[23] =
{
    0x81,//0
    0x9f,//1
    0xc2,//2
    0x86,//3
    0x9c,//4
    0xa4,//5
    0xa0,//6
    0x8f,//7
    0x80,//8
    0x84,//9
    0x98,//H
    0xf1,//L
    0xb2,//o
    0xf2,//c
    0xe0,//E
    0xfa,//r
    0xc0,//p
    0xe8,//f
    0xff,//0ff
    0x00, //on
    0xf7, //一
    0xf6, //二
    0xe6, //三
}; //0——9 L ,H ,E ,r,A,C
//////////////////////// 0——9
//const  u8 led_site[10]={0xfe,0xfd,0xfb,0xf7,0xef,0xdf,0xbf,0x7f,0x00,0xff};
///
//                                  __4_
///                                |     |
//                               1 |     |5
//                                 |__0__|
///                                |     |
//                               2 |     |6
//                                 |__3__|__7
#define shist DATAC
#define COM1 PB3
#define COM2 PB2
#define COM3 PB1
#define COM4 PB0
#define COM5 PB5
#define COM6 PB4

uchar xdata r_ting1s[5] = 0;
uchar xdata dot[4];
uchar xdata led_bur[6];
uchar xdata led_state = 0;
uchar pwm_conut = 0;

uchar r_10ms = 0;
uchar r_1s = 0;
uchar r_2ms = 0;

bit b_1ms = 0;
bit b_10ms = 0;
bit b_1s = 0;
bit b_error = 0;


#endif

#if Timer0_EN
uchar TH0_Reload = 0;
uchar TL0_Reload = 0;

#if SNS_NUM
uint xdata ctk_soft_reset_max_count = 30000;
#endif

uint xdata sclen_soft_reset_count = 0;
uint xdata sclen_soft_reset_max_count = 0;

//-----------------------------------------------------------------//
//函数名称： void led(void)
//函数功能： 显示
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
#if LED
void led(void)
{

//====================================================================//
//＝＝＝＝＝＝＝＝＝＝ 数码管显示 =====================================
//===================================================================//
    switch(led_state)
    {
        case 0:
            shist = 0xff;
            COM5 = 0;
//             COM1=1;
            shist = led_site[led_bur[0]] & dot[0];
            pwm_conut = 0;
            led_state = 1;
            break;
        case 1:
            shist = 0xff;
            COM1 = 0;
            //         COM2=1;
            shist = led_site[led_bur[1]] & dot[1];
            pwm_conut = 0;
            led_state = 2;
            break;
        case 2:
            shist = 0xff;
            COM2 = 0;
//             COM3=1;
            shist = led_site[led_bur[2]] & dot[2];
            pwm_conut = 0;
            led_state = 3;
            break;

        case 3:
            shist = 0xff;
            COM3 = 0;
            //     COM4=1;
            shist = led_site[led_bur[3]] & dot[3];
            pwm_conut = 0;
            led_state = 4;
            break;

        case 4:
            shist = 0xff;
            COM4 = 0;
            COM6 = 1;
            shist = led_site[led_bur[4]];
            pwm_conut = 0;
            led_state = 5;
            break;
        case 5:

            shist = 0xff;
            COM6 = 0;
            COM5 = 1;
            shist = led_site[led_bur[5]];
            pwm_conut = 0;
            led_state = 0;
            break;

        default:
            break;
    }
}

#endif

#endif

#if Timer1_EN
uchar TH1_Reload = 0;
uchar TL1_Reload = 0;
#endif

#if Timer2_EN
uchar TH2_Reload = 0;
uchar TL2_Reload = 0;
#endif

#if Timer3_EN
uchar TH3_Reload = 0;
uchar TL3_Reload = 0;
#endif


//-----------------------------------------------------------------//
//函数名称： void Reset_Cnt_Add()
//函数功能： CTK/IIC/外部中断出错计数器累加函数
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
#if Timer0_EN
#if SNS_NUM
void Reset_Cnt_Add()
{
    ctk_soft_reset_count++;

    if(ctk_soft_reset_count >= ctk_soft_reset_max_count)
    {
        ctk_soft_reset_count = 0;
        SOFT_RST = 0x55;
    }
}
#endif
#endif

//-----------------------------------------------------------------//
//函数名称： void Set_SCLEN(void)
//函数功能： 计数判断恢复SCLEN，定时器0开启有效，建议定时时间设置为1Ms
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
#if Timer0_EN
#if IICS_EN
void Set_SCLEN(void)
{

    if(SCLEN == 0)
    {
        sclen_soft_reset_count++;//SCLEN未释放计数
        if(sclen_soft_reset_count >= sclen_soft_reset_max_count)
        {
            SCLEN_SET;
            sclen_soft_reset_count = 0;
        }
    }
    else
    {
        sclen_soft_reset_count = 0;
    }


}
#endif
#endif


//-----------------------------------------------------------------//
//函数名称： void Timer0_Init(uint Timer0Us)
//函数功能： 定时器0初始化
//输入参数： uint Timer0Us:定时Timer0Us us时间，Timer0Us取值范围1~10000
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
#if Timer0_EN

#pragma message "编译，void Timer0_Init(uint Timer0Us)函数"
void Timer0_Init(uint Timer0Us)
{
    EA = 0;//关总中断；
    TH0 = 0;
    TL0 = 0;
    T0_IP_CLR;//设置Timer0中断优级为高，根据实际应运设置优先级
    T0_INT_FLAG_CLR;//清除Timer0中断标志
    T0_CT_MODE(0); //Timer0定时/计数模式选择0为定时模式，1为计数模式
    T0_MODE_SET(1); //Timer0定时模式选择：0：13bit定时或计数模式，1：16bit定时，2：8bit重载定时或计数模式，3：8bit定时或计数和8bit定时模式 tiemr0_clk=(1/12)*sys_clk

    TH0_Reload = (65536 - ((uint)((Timer0Us * 1.0) * ((SYS_CLK_FRE * 1.0) / 12.0)))) >> 8;
    TL0_Reload = (65536 - ((uint)((Timer0Us * 1.0) * ((SYS_CLK_FRE * 1.0) / 12.0))));

    TH0 = TH0_Reload;
    TL0 = TL0_Reload;

#if SNS_NUM
    ctk_soft_reset_max_count = (500000 / Timer0Us);//计算定时500ms的次数
#endif


#if IICS_EN
    sclen_soft_reset_max_count = (500000 / Timer0Us);//计算定时500ms的次数
#endif

#if IDLE_MODE
    Idle_Time_Count = (1000 / Timer0Us); //计算定时1ms的次数
#endif

#if ADC_IS_OPEN
    ADC_Rest_Max_Count = (100000 / Timer0Us);//计算定时100ms的次数
#endif


    T0_IE_SET;//使能Timer0中断
    T0_RUN;//开启Timer0
    EA = 1;//开总中断

}
//-----------------------------------------------------------------//
//函数名称： void Timer0_ISR() interrupt 1
//函数功能： 定时器0中断子函数
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void Timer0_ISR() interrupt 1
{
    TH0 = TH0_Reload;
    TL0 = TL0_Reload;
    T0_INT_FLAG_CLR;//清除Timer0中断标志
//    Timer0_Ms++;
//    Timer0_Ms1++;
//    Timer0_Ms2++;


#if SNS_NUM
    Reset_Cnt_Add();
    if(keys_flag != 0)
    {
        long_key_clear_count++;
    }
    else
    {
        long_key_clear_count = 0;
    }

#endif

#if IICS_EN
    Set_SCLEN();
#endif

#if ADC_IS_OPEN
    ADC_Reset_Count();
#endif

#if IDLE_MODE
    if(keys_flag == 0)
    {

        if(Idle_Flag == 0)
        {
            Idle_Time_Count1++;
            if(Idle_Time_Count1 >= Idle_Time_Count)
            {
                Idle_Time_Count1 = 0;
                Idle_Wait_Count++;
                if(Idle_Wait_Count > (Step_In_Idle_Time - 50))
                {
                    if(Mode == 1)
                    {
                        parallel_mode = 1;
                    }
                }
                if(Idle_Wait_Count > Step_In_Idle_Time)
                {

                    Idle_Wait_Count = 0;

                    if(Mode == 1)
                    {
                        Idle_Flag = 1;
                    }

                }
            }


        }
        else
        {

        }
    }
    else
    {
        Idle_Flag = 0;
    }

#endif

#if(VolDet_EN == 1)

    if(Low_Volotage_Flag == 1)
    {
        if(Low_Volotage_Flag_Count < 10000)
        {
            Low_Volotage_Flag_Count++;
            if(Low_Volotage_Flag_Count > 1)
            {
                Low_Volotage_Flag = 0;
                Low_Volotage_Flag_First = 1;
                Low_Volotage_Flag_Count = 0;
            }
        }
    }

#endif

#if(LED)
    b_1ms = 1;
    // PE4=~PE4;



    if(r_10ms++ >= 9)
    {

        r_10ms = 0;
        b_10ms = 1;

        //  r_ze1++;
        if(r_ze1 > 250)
        {
            r_ze1 = 251;
            error_state = 7;
            //  b_error=1;
        }
        else
        {
            if(error_state == 7)
            {
                error_state = 0;
                b_error = 1;
            }
        }

        if(r_1s++ >= 99)
        {
            r_1s = 0;
            b_1s = 1;
            //Work_Stste();
            Vtc_Procces();
            //   if(r_ze1<100)r_ze1++;
            if(b_timing[0] == 1)
            {
                if(timing[0] > 0)
                {
                    r_ting1s[0]++;

                    if(r_ting1s[0] >= 60)
                    {
                        r_ting1s[0] = 0;
                        if(--timing[0] == 0)
                        {
                            abcd_lu[0] = 0;
                            beep_30s = 30;
                            s_beep_beep = 320;
                        }
                    }
                }
            }
            else
            {
                if(delay_work1[0] > 0)
                {
                    if(--delay_work1[0] == 0)
                    {
                        abcd_lu[0] = 0;
                        s_beep = B_buer;
                        if((abcd_lu[0] == 0) && (abcd_lu[1] == 0) && (abcd_lu[2] == 0) && (abcd_lu[3] == 0))
                        {
                            delay_auto_off = 20;
                        }
                    }
                }
            }


            if(b_timing[1] == 1)
            {
                if(timing[1] > 0)
                {
                    r_ting1s[1]++;
                    if(r_ting1s[1] >= 60)
                    {
                        r_ting1s[1] = 0;
                        if(--timing[1] == 0)
                        {
                            abcd_lu[1] = 0;
                            beep_30s = 30;
                            s_beep_beep = 320;
                        }
                    }
                }
            }
            else
            {
                if(delay_work1[1] > 0)
                {
                    if(--delay_work1[1] == 0)
                    {
                        abcd_lu[1] = 0;
                        s_beep = B_buer;
                        if((abcd_lu[0] == 0) && (abcd_lu[1] == 0) && (abcd_lu[2] == 0) && (abcd_lu[3] == 0))
                        {
                            delay_auto_off = 20;
                        }
                    }
                }
            }

            if(b_timing[2] == 1)
            {
                if(timing[2] > 0)
                {
                    r_ting1s[2]++;
                    if(r_ting1s[2] >= 60)
                    {
                        r_ting1s[2] = 0;
                        if(--timing[2] == 0)
                        {
                            abcd_lu[2] = 0;
                            beep_30s = 30;
                            s_beep_beep = 320;
                        }
                    }
                }
            }
            else
            {
                if(delay_work1[2] > 0)
                {
                    if(--delay_work1[2] == 0)
                    {
                        abcd_lu[2] = 0;
                        s_beep = B_buer;
                        if((abcd_lu[0] == 0) && (abcd_lu[1] == 0) && (abcd_lu[2] == 0) && (abcd_lu[3] == 0))
                        {
                            delay_auto_off = 20;
                        }
                    }
                }
            }

            if(b_timing[3] == 1)
            {
                if(timing[3] > 0)
                {
                    r_ting1s[3]++;
                    if(r_ting1s[3] >= 60)
                    {
                        r_ting1s[3] = 0;
                        if(--timing[3] == 0)
                        {
                            abcd_lu[3] = 0;
                            beep_30s = 30;
                            s_beep_beep = 320;
                        }
                    }
                }
            }
            else
            {
                if(delay_work1[3] > 0)
                {
                    if(--delay_work1[3] == 0)
                    {
                        abcd_lu[3] = 0;
                        s_beep = B_buer;
                        if((abcd_lu[0] == 0) && (abcd_lu[1] == 0) && (abcd_lu[2] == 0) && (abcd_lu[3] == 0))
                        {
                            delay_auto_off = 20;
                        }
                    }
                }
            }

            if(b_timing[4] == 1)
            {
                if(timing[4] > 0)
                {
                    r_ting1s[4]++;
                    if(r_ting1s[4] >= 60)
                    {
                        r_ting1s[4] = 0;
                        if(--timing[4] == 0)
                        {
                            //  abcd_lu[3]=0;
                            beep_30s = 30;
                            s_beep_beep = 320;
                        }
                    }
                }
            }
        }
    }
//     if(r_2ms++>=2)
//     {
//        r_2ms=0;
    led();
//     }
#endif

///////// GTOS V1 Systick ///////
    SysTick();
/////////////////////////////////

}
#endif

//-----------------------------------------------------------------//
//函数名称： void Timer1_Init(uint Timer1Us)
//函数功能： 定时器0初始化
//输入参数： uint Timer1Us:定时Timer1Us us时间，Timer1Us取值范围1~10000
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
#if ((Timer1_EN == 1))
#pragma message "编译，void Timer1_Init(uint Timer1Us)函数"
void Timer1_Init(uint Timer1Us)
{
    EA = 0;//关总中断；
    T1_IP_CLR;//设置Timer1中断优级为高，根据实际应运设置优先级
    T1_INT_FLAG_CLR;//清除Timer1中断标志
    T1_CT_MODE(0); //Timer1定时/计数模式选择0为定时模式，1为计数模式
    T1_MODE_SET(1); //设置为16位计算器，tiemr1_clk=(1/12)*sys_clk

    TH1_Reload = (65536 - ((uint)((Timer1Us * 1.0) * ((SYS_CLK_FRE * 1.0) / 12.0)))) >> 8;
    TL1_Reload = (65536 - ((uint)((Timer1Us * 1.0) * ((SYS_CLK_FRE * 1.0) / 12.0))));

    TH1 = TH1_Reload;
    TL1 = TL1_Reload;

    T1_IE_SET;//开Timer1中断使能
    T1_RUN;//开启Timer1
    EA = 1;//开总中断
}
//-----------------------------------------------------------------//
//函数名称： void Timer1_ISR() interrupt 3
//函数功能： 定时器1中断子函数
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void Timer1_ISR() interrupt 3
{
    TH1 = TH1_Reload;
    TL1 = TL1_Reload;
    T1_INT_FLAG_CLR;//清除Timer1中断标志

//   Timer_Value_ISR();

    if(GET_PB3)
    {
        timer_avr = 100;
    }
    else
    {
        timer_avr = 0;
    }
    timer_cnt = 1;
}
#endif



//-----------------------------------------------------------------//
//函数名称： void Timer2_Init(unsigned int Timer2Ms)
//函数功能： 定时器2初始化
//输入参数： unsigned int Timer2Ms:定时ims时间，i取值范围1~1999;,bit timer2_clk_sel:时钟源选择：0：内部RC32.7KHz，1：外部晶振32768Hz
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
#if Timer2_EN

#pragma message "编译，void Timer2_Init(uint Timer2Ms,bit timer2_clk_sel)函数"
void Timer2_Init(unsigned int Timer2Ms, bit timer2_clk_sel)
{
    unsigned int data dat;

    EA = 0;//关总中断；

    T2_IP_SET;//设置Timer1中断优级为高，根据实际应运设置优先级
    T2_INT_FLAG_CLR;//清除Timer2中断标志
    T2_STOP;//bit0为0时停止计时，bit0为1时开启计时
    dat = (Timer2Ms * 32.768) - 1; //内部RC32.7KHz
    TIMER2_SET_H = (dat / 256);//设置Timer2定时初值高8位
    TIMER2_SET_L = (dat % 256);//设置Timer2定时初值低8位
    T2_CNT_MODE_SET(0);//Timer2定时步进模式选择：0：一个时钟步进，1：65536个时钟步进
    T2_MODE_SET(1);//bit1为0时手动重载模式，bit[1] 1为时自动重载模式

    if(timer2_clk_sel == 0)  //0为内部RC32K
    {
        T2_XTAL_SET(1);//Timer2 外部晶振开关,1为关，0为开
        T2_CLK_SET(0);//Timer2定时时钟选择：0：内部RC32.7KHz，1：外部晶振32768Hz
    }
    else//1为外部晶振32768Hz
    {
        TRISA |= 0x0C;
        T2_XTAL_SET(0);//Timer2 外部晶振开关,1为关，0为开
        T2_CLK_SET(1);//Timer2定时时钟选择：0：内部RC32.7KHz，1：外部晶振32768Hz
    }


    T2_IE_SET;//开启Timer2中断使能
    T2_RUN;//开启Timer2
    EA = 1;//开总中断

}
#endif
//-----------------------------------------------------------------//
//函数名称： void Timer2_WDT_ISR() interrupt 14
//函数功能： 定时器0中断子函数
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void Timer2_WDT_ISR() interrupt 14
{

    T2_INT_FLAG_CLR;//清除Timer2中断标志

}


//-----------------------------------------------------------------//
//函数名称： void Timer3_Init(uint Timer3Us,bit timer3_clk_div)
//函数功能： 定时器0初始化
//输入参数： uint Timer3Us:定时Timer3Us us时间，Timer3Us取值范围1~10000;bit timer3_clk_div: 0：24MHz/12，1：24MHz/4
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
#if ((Timer3_EN == 1))
#pragma message "编译，void Timer3_Init(uint Timer3Us,bit timer3_clk_div)函数"
void Timer3_Init(uint Timer3Us, bit timer3_clk_div)
{
    EA = 0;//关总中断；
    T3_IP_SET;//设置Timer1中断优级为高，根据实际应运设置优先级
    T3_INT_FLAG_CLR;//清除Timer1中断标志
    T3_CLK_DIV_SET((uchar)timer3_clk_div);//Timer3定时时钟分频选择：0：24MHz/12，1：24MHz/4
    T3_MODE_SET(1); //Timer3定时模式选择：0：手动重载模式，1：1自动重载模式
    if(timer3_clk_div == 0)
    {

        TH3_Reload = ((uint)((Timer3Us * 1.0) * ((2.0)))) >> 8;
        TL3_Reload = ((uint)((Timer3Us * 1.0) * ((2.0)))) - 1;

        TIMER3_SET_H = TH3_Reload;
        TIMER3_SET_L = TL3_Reload;

    }
    else
    {
        TH3_Reload = ((uint)((Timer3Us * 1.0) * ((6.0)))) >> 8;
        TL3_Reload = ((uint)((Timer3Us * 1.0) * ((6.0)))) - 1;

        TIMER3_SET_H = TH3_Reload;
        TIMER3_SET_L = TL3_Reload;
    }

    T3_IE_SET;//开Timer1中断使能
    T3_RUN;//开启Timer1
    EA = 1;//开总中断
}
//-----------------------------------------------------------------//
//函数名称： void Timer3_ISR() interrupt 19
//函数功能： 定时器1中断子函数
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void Timer3_ISR() interrupt 19
{
    T3_INT_FLAG_CLR;//清除Timer1中断标志
}
#endif
