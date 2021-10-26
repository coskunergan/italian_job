#include ".\CTK_Library\Config.h"

#if SNS_NUM

//-----------------------------------------------------------------//
//函数名称： void CTK_Adjust(bit scan_mode)
//函数功能： CTK 自适应Adjust初始化
//输入参数： bit scan_mode:1为并联扫描模式；0为常规扫描模式；
//返 回 值： 无
//-----------------------------------------------------------------//
void CTK_Adjust(bit scan_mode)
{
    uchar i = 0;
    uchar j = 2;
    while(j--)  //自适应次数
    {
        WDT_CTRL = 7;
        for(i = 0; i < sensor_num; i++)
        {
            if(sensor_open[i] != 255)
            {
                parallel_mode = scan_mode;
                CTK_BF7615AMXX_Set_Para(pull_i_value[i]);
                CTK_BF7615AMXX_Adjust(i);
            }
        }//常规模式扫描初始化
    }
}

//-----------------------------------------------------------------//
//函数名称： void CTK_Init(void)
//函数功能： CTK初始化
//输入参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//

void CTK_Init(void)
{
#if CHIP_BF7615AMXX


    //设置CTK扫描参数及基线更新参数
    CTK_Set_Para();
    TRISB |= ((open_sns << 2)  & 0xFC);
    TRISC |= ((open_sns >> 2)  & 0x30);
    TRISE |= ((open_sns >> 4)  & 0xF0);
    TRISF |= ((open_sns >> 12) & 0xFF);
    TRISG |= ((open_sns >> 20) & 0x0F);
    TRISH |= ((open_sns >> 24) & 0xFF);//设置为输入

    REG_ADDR = 0x26;
    REG_DATA |= ((open_sns) & 0xFF);
    REG_ADDR = 0x27;
    REG_DATA |= ((open_sns >> 8) & 0xFF);
    REG_ADDR = 0x28;
    REG_DATA |= ((open_sns >> 16) & 0xFF);
    REG_ADDR = 0x29;
    REG_DATA |= ((open_sns >> 24) & 0xFF); //配置IO与SNS功能

//        TRISE |=0xc0;
//      TRISF |=0x30;
//      TRISG |=0x0f;
//      TRISH |=0x3f;//设置为输入


//      REG_ADDR = 0x26;REG_DATA |= ((open_sns)&0xFF);
//      REG_ADDR = 0x27;REG_DATA |= ((open_sns>>8)&0xFF);
//      REG_ADDR = 0x28;REG_DATA |= ((open_sns>>16)&0xFF);
//      REG_ADDR = 0x29;REG_DATA |= ((open_sns>>24)&0xFF);//配置IO与SNS功能

    //  REG_ADDR = 0x26;REG_DATA |= 0X00;
    //  REG_ADDR = 0x27;REG_DATA |= 0x0c;
    //  REG_ADDR = 0x28;REG_DATA |= 0xf3;
    //  REG_ADDR = 0x29;REG_DATA |= 0x3f;//配置IO与SNS功能

    if(Mode == 1)
    {
#if (IDLE_MODE == 1)
        CTK_Adjust(1);//CTK并联模式电流源自适应初始化
#endif

        CTK_Adjust(0);//常规模式电流源自适应初始化
    }
    else
    {

        if(Cs_Sw == 0)
        {
            CTK_Adjust(0);//常规模式电流源自适应初始化
        }
        else
        {
            Cs_Sw = 0; //Raw滤波处理
            CTK_Adjust(0);//常规模式电流源自适应初始化
            Cs_Sw = 1; //Raw滤波处理
        }

    }


    if(ctk_mod == 1)
    {
        EA = 0;                                         //关总中断
        CTK_IP_CLR;                                 //设置CTK中断优级为低
        CTK_IE_SET;                                 //开CTK中断使能
        CTK_ADDR_SET(sensor_open[0]);//开启第一个通道
        CTK_START;
        EA = 1;                                         //开总中断
    }
    TRISE &= 0xcf;

#endif
}
#endif


//-----------------------------------------------------------------//
//函数名称： void Init_IO(void)
//函数功能： IO口初始化,将没有用到的或悬空的IO口，设置为IO输出为低
//输入参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void Init_IO(void)
{
#if (TRACEMODE == FALSE)

#if CHIP_BF7615AMXX
    //IO口初化
    //例:SET_PB0_IO_OUT;
    //例:SET_PB0_H;
#endif

#endif

#if (TRACEMODE == TRUE)
//      SET_PB3_IO_OUT;
//      SET_PB3_H;
#endif
}

//-----------------------------------------------------------------//
//函数名称： void Default_Set_IO(void)
//函数功能： 默认IO口设置
//输入参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void Default_Set_IO(void)
{
#if CHIP_BF7615AMXX
    //设置为输出；
    //设置为上拉不使能;
    //设置为PC4/PC5/PE4/PE5口漏不使能；
    //设置为输出低
    LED_ARR_COM_SET(1);

    SET_PA0_PU_OFF;
    SET_PA1_PU_OFF;
    SET_PA2_PU_OFF;
    SET_PA3_PU_OFF;

    DATAA = 0x00;
    SET_PA0_IO_OUT;
    SET_PA1_IO_OUT;
    SET_PA2_IO_OUT;
    SET_PA3_IO_OUT;


    SET_PB0_PU_ON;
    SET_PB1_PU_ON;
    SET_PB2_PU_ON;
    SET_PB3_PU_ON;
    SET_PB4_PU_ON;
    SET_PB5_PU_ON;
    SET_PB6_PU_ON;
    SET_PB7_PU_ON;

    DATAB = 0x00;
    SET_PB0_IO_OUT;
    SET_PB1_IO_OUT;
    SET_PB2_IO_OUT;
    SET_PB3_IO_OUT;
    SET_PB4_IO_OUT;
    SET_PB5_IO_OUT;
    SET_PB6_IO_OUT;
    SET_PB7_IO_OUT;


    SET_PC0_PU_ON;
    SET_PC1_PU_ON;
    SET_PC2_PU_ON;
    SET_PC3_PU_ON;
    SET_PC4_PU_ON;
    SET_PC5_PU_ON;
    SET_PC6_PU_ON;
    SET_PC7_PU_ON;

    SET_PC4_OD_OFF;
    SET_PC5_OD_OFF;

    DATAC = 0x00;
    SET_PC0_IO_OUT;
    SET_PC1_IO_OUT;
    SET_PC2_IO_OUT;
    SET_PC3_IO_OUT;
    SET_PC4_IO_OUT;
    SET_PC5_IO_OUT;
    SET_PC6_IO_OUT;
    SET_PC7_IO_OUT;


    SET_PD0_PU_OFF;
    SET_PD1_PU_OFF;
    SET_PD2_PU_OFF;
    SET_PD3_PU_OFF;
    SET_PD4_PU_OFF;
    SET_PD5_PU_OFF;
    SET_PD6_PU_OFF;
    SET_PD7_PU_OFF;

    DATAD = 0x00;
    SET_PD0_IO_OUT;
    SET_PD1_IO_OUT;
    SET_PD2_IO_OUT;
    SET_PD3_IO_OUT;
    SET_PD4_IO_OUT;
    SET_PD5_IO_OUT;
    SET_PD6_IO_OUT;
    SET_PD7_IO_OUT;


    SET_PE0_PU_ON;
    SET_PE1_PU_ON;
    SET_PE2_PU_ON;
    SET_PE3_PU_ON;
    SET_PE4_PU_ON;
    SET_PE5_PU_ON;
    SET_PE6_PU_ON;
    SET_PE7_PU_ON;

    SET_PE4_OD_OFF;
    SET_PE5_OD_OFF;

    DATAE = 0x00;
    SET_PE0_IO_OUT;
    SET_PE1_IO_OUT;
    SET_PE2_IO_OUT;
    SET_PE3_IO_OUT;
    SET_PE4_IO_OUT;
    SET_PE5_IO_OUT;
    SET_PE6_IO_IN;
    SET_PE7_IO_IN;


    SET_PF0_PU_OFF;
    SET_PF1_PU_OFF;
    SET_PF2_PU_OFF;
    SET_PF3_PU_OFF;
    SET_PF4_PU_ON;
    SET_PF5_PU_ON;
    SET_PF6_PU_OFF;
    SET_PF7_PU_OFF;

    DATAF = 0x00;
    SET_PF0_IO_OUT;
    SET_PF1_IO_OUT;
    SET_PF2_IO_OUT;
    SET_PF3_IO_OUT;
    SET_PF4_IO_IN;
    SET_PF5_IO_IN;
    SET_PF6_IO_OUT;
    SET_PF7_IO_OUT;


    SET_PG0_PU_ON;
    SET_PG1_PU_ON;
    SET_PG2_PU_ON;
    SET_PG3_PU_ON;
    SET_PG4_PU_OFF;

    DATAG = 0x00;
    SET_PG0_IO_IN;
    SET_PG1_IO_IN;
    SET_PG2_IO_IN;
    SET_PG3_IO_IN;
    SET_PG4_IO_OUT;


    SET_PH0_PU_ON;
    SET_PH1_PU_ON;
    SET_PH2_PU_ON;
    SET_PH3_PU_ON;
    SET_PH4_PU_ON;
    SET_PH5_PU_ON;
    SET_PH6_PU_ON;
    SET_PH7_PU_OFF;

    DATAH = 0x00;
    SET_PH0_IO_IN;
    SET_PH1_IO_IN;
    SET_PH2_IO_IN;
    SET_PH3_IO_IN;
    SET_PH4_IO_IN;
    SET_PH5_IO_IN;
    SET_PH6_IO_IN;
    SET_PH7_IO_OUT;


#endif
}



//-----------------------------------------------------------------//
//函数名称： void Trace_Mode_Init(void)
//函数功能： 调试模式初始化
//输入参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//

void Trace_Mode_Init(void)
{
#if (TRACEMODE == TRUE)

#if CHIP_BF7615AMXX
#if SNS_NUM
    BF7615AMXX_Trace_Mode_Init(0x54, 1);
#endif
#endif

#endif

}



//-----------------------------------------------------------------//
//函数名称： void Function_Init(void)
//函数功能： 功能模块初始化
//输入参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void Function_Init(void)
{


#if (TRACEMODE == TRUE)
#if ADC_IS_OPEN

    ADC_Init();

#endif

#if Timer0_EN

    Timer0_Init(999);//定时器0初始化

#endif

#if(UART0_EN == 1)
    UART0_Init();//UART0_初始化
#endif

#if(UART1_EN == 1)

    UART1_Init();//UART1_初始化

#endif

#if IDLE_MODE

    Idle_Wake_Up_Init(1000, 7); //需要设置Idle_IOSet()及Idle_IORecovrey()函数

#endif

#if ((Timer1_EN == 1))
    Timer1_Init(50);//定时器1初始化
#endif

#if Timer2_EN

    Timer2_Init(1000, 0); //定时器2初始化

#endif

#if Timer3_EN

    Timer3_Init(1000, 0); //定时器3初始化

#endif


#if ExtInt0_EN
    ExtInt0_Init(2, 0x80); //外部中断0初始化
#endif

#if ExtInt1_EN
    ExtInt1_Init(0);//外部中断1初始化
#endif

#if ExtInt2_EN
    ExtInt2_Init(0);//外部中断2初始化
#endif

#if ExtInt3_EN
    ExtInt3_Init(0);//外部中断3初始化
#endif

#if ExtInt4_EN
    ExtInt4_Init(0, 0x000000); //0xFFFFFF//外部中断4初始化
#endif

#if VolDet_EN
    LVDT_Init();//升压/降压检测初始化
#endif


#if LED_SWITCH_EN

#if (LED_SER_ARR_EN == 1)
    LED_SER_Init();//LED串行点阵扫描初始化
#else
    LED_ARR_Init();//LED串行点阵扫描初始化
#endif

#endif

#if PWM0_EN

    PWM0_Set(0, 4000, 0, PWM0_PORT); //PWM0初始化

#endif

#if PWM1_EN

    PWM1_Set(0, 4000, 0, PWM1_PORT); //PWM1初始化

#endif

#if PWM2_EN

    PWM2_Set(0, 4000, 0); //PWM2初始化

#endif

#if PWM3_EN

    PWM3_Set(0, 4000, 0); //PWM3初始化

#endif

#if LCD_EN

    LCD_Init();

#endif

#if (EEPROM_EN == 1)
    Eeprom_Init();
#endif


#endif


#if (TRACEMODE == FALSE)

#if(UART0_EN == 1)
    UART0_Init();//UART0_初始化
#endif

#if(UART1_EN == 1)
    UART1_Init();//UART1_初始化
#endif
#if ADC_IS_OPEN
    ADC_Init();
#endif

#if IDLE_MODE

    Idle_Wake_Up_Init(5000, 7); //需要设置Idle_IOSet()及Idle_IORecovrey()函数

#endif

#if PWM0_EN

    PWM0_Set(0, 4000, 0, PWM0_PORT); //PWM0初始化

#endif

#if PWM1_EN

    PWM1_Set(0, 4000, 0, PWM1_PORT); //PWM1初始化

#endif

#if PWM2_EN

    PWM2_Set(0, 4000, 0); //PWM2初始化

#endif

#if PWM3_EN

    PWM3_Set(0, 4000, 0); //PWM3初始化

#endif

#if Timer0_EN

    Timer0_Init(999);//定时器0初始化

#endif

#if ((Timer1_EN == 1))
    Timer1_Init(65535);//定时器1初始化
#endif

#if Timer2_EN

    Timer2_Init(1000, 0); //定时器2初始化

#endif

#if Timer3_EN

    Timer3_Init(1000, 0); //定时器3初始化

#endif


#if ExtInt0_EN
    ExtInt0_Init(2, 0x80); //外部中断0初始化
#endif

#if ExtInt1_EN
    ExtInt1_Init(0);//外部中断1初始化
#endif

#if ExtInt2_EN
    ExtInt2_Init(2);//外部中断2初始化
#endif

#if ExtInt3_EN
    ExtInt3_Init(0);//外部中断3初始化
#endif

#if ExtInt4_EN
    ExtInt4_Init(0, 0x000001); //0x000003//0xFFFFFF外部中断3初始化
#endif


#if ((IICS_EN == 1) && (TRACEMODE == FALSE))
    IIC_Slave_Init(0X25, 0); //IIC从机初始化,0-为选择PC4/5为串口，1选择PE4/5为串口
#endif



#if VolDet_EN
    LVDT_Init();//升压/降压检测初始化
#endif


#if LED_SWITCH_EN

#if (LED_SER_ARR_EN == 1)
    LED_SER_Init();//LED串行点阵扫描初始化
#else
    LED_ARR_Init();//LED串行点阵扫描初始化
#endif

#endif

#if LCD_EN

    LCD_Init();

#endif

#if (EEPROM_EN == 1)
    Eeprom_Init();
#endif


#endif
}

//-----------------------------------------------------------------//
//函数名称： void MCU_Init(void)
//函数功能:     MUC初始化
//输入参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void MCU_Init(void)
{


#if POW_DOWN_RST_EN
#pragma message "编译,BOR功能"
    BOR_SET(0);//0为开掉电复位，1关掉电复位
#endif

    //看门狗初始化
    WDT_Init();

    //配置核工作时钟
    Set_Sys_Clk();

    //配置字对比判断
    _nop_();
//    CFG_Check();

    //IO口默认设置
    _nop_();
    Default_Set_IO();

    //IO口初始化
    _nop_();
    Init_IO();

    //调试模式初始化
    _nop_();
    Trace_Mode_Init();

    _nop_();
    //功能函数初始化
    Function_Init();
    _nop_();
#if SNS_NUM
    //CTK初始化
    CTK_Init();

#endif

#if LED
    led_bur[0] = 0;
    led_bur[1] = 0;
    led_bur[2] = 0;
    led_bur[3] = 0;
    led_bur[4] = 0;
    dot[0] = 0xff;
    dot[1] = 0xff;
    dot[2] = 0xff;
#endif


}