#include ".\CTK_Library\Config.h"

uint8_t kenan = 0;
#if SLEEP_MODE
bit Sleep_Flag = 1;
uint xdata Sleep_Count = 0;
void Sleep(void);
#endif


#if SLEEP_MODE
#pragma message "编译,SLEEP功能"
//-----------------------------------------------------------------//
//函数名称： Sleep_IO_Recovrey()
//函数功能： Sleep_IO_Recovrey模式还原IO口状态
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void Sleep_IO_Recovrey()
{
    //根据应用还原IO口状态
}

//-----------------------------------------------------------------//
//函数名称： Sleep_IO_Set()
//函数功能： Sleep模式IO设置,建议将未用到的IO口设置为输出为低
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void Sleep_IO_Set()
{
    //根据应用初始化IO
    //设置为输出；
    //设置为上拉不使能;
    //设置为PC4/PC5/PE4/PE5口漏不使能；
    //设置为输出低
    SET_PA0_PU_OFF;
    SET_PA1_PU_OFF;
    SET_PA2_PU_OFF;
    SET_PA3_PU_OFF;

    SET_PA0_IO_OUT;
    SET_PA1_IO_OUT;
    SET_PA2_IO_OUT;
    SET_PA3_IO_OUT;
    DATAA = 0x00;

    SET_PB0_PU_OFF;
    SET_PB1_PU_OFF;
    SET_PB2_PU_OFF;
    SET_PB3_PU_OFF;
    SET_PB4_PU_OFF;
    SET_PB5_PU_OFF;
    SET_PB6_PU_OFF;
    SET_PB7_PU_OFF;

    SET_PB0_IO_OUT;
    SET_PB1_IO_OUT;
    SET_PB2_IO_OUT;
    SET_PB3_IO_OUT;
    SET_PB4_IO_OUT;
    SET_PB5_IO_OUT;
    SET_PB6_IO_OUT;
    SET_PB7_IO_OUT;
    DATAB = 0x00;

    SET_PC0_PU_OFF;
    SET_PC1_PU_OFF;
    SET_PC2_PU_OFF;
    SET_PC3_PU_OFF;
    SET_PC4_PU_OFF;
    SET_PC5_PU_OFF;
    SET_PC6_PU_OFF;
    SET_PC7_PU_OFF;

    SET_PC4_OD_OFF;
    SET_PC5_OD_OFF;

    SET_PC0_IO_OUT;
    SET_PC1_IO_OUT;
    SET_PC2_IO_OUT;
    SET_PC3_IO_OUT;
    SET_PC4_IO_OUT;
    SET_PC5_IO_OUT;
    SET_PC6_IO_OUT;
    SET_PC7_IO_OUT;
    DATAC = 0x00;

    SET_PD0_PU_OFF;
    SET_PD1_PU_OFF;
    SET_PD2_PU_OFF;
    SET_PD3_PU_OFF;
    SET_PD4_PU_OFF;
    SET_PD5_PU_OFF;
    SET_PD6_PU_OFF;
    SET_PD7_PU_OFF;

    SET_PD0_IO_OUT;
    SET_PD1_IO_OUT;
    SET_PD2_IO_OUT;
    SET_PD3_IO_OUT;
    SET_PD4_IO_OUT;
    SET_PD5_IO_OUT;
    SET_PD6_IO_OUT;
    SET_PD7_IO_OUT;
    DATAD = 0x00;

    SET_PE0_PU_OFF;
    SET_PE1_PU_OFF;
    SET_PE2_PU_OFF;
    SET_PE3_PU_OFF;
    SET_PE4_PU_OFF;
    SET_PE5_PU_OFF;
    SET_PE6_PU_OFF;
    SET_PE7_PU_OFF;

    SET_PE4_OD_OFF;
    SET_PE5_OD_OFF;

    SET_PE0_IO_OUT;
    SET_PE1_IO_OUT;
    SET_PE2_IO_OUT;
    SET_PE3_IO_OUT;
    SET_PE4_IO_OUT;
    SET_PE5_IO_OUT;
    SET_PE6_IO_OUT;
    SET_PE7_IO_OUT;
    DATAE = 0x00;

    SET_PF0_PU_OFF;
    SET_PF1_PU_OFF;
    SET_PF2_PU_OFF;
    SET_PF3_PU_OFF;
    SET_PF4_PU_OFF;
    SET_PF5_PU_OFF;
    SET_PF6_PU_OFF;
    SET_PF7_PU_OFF;

    SET_PF0_IO_OUT;
    SET_PF1_IO_OUT;
    SET_PF2_IO_OUT;
    SET_PF3_IO_OUT;
    SET_PF4_IO_OUT;
    SET_PF5_IO_OUT;
    SET_PF6_IO_OUT;
    SET_PF7_IO_OUT;
    DATAF = 0x00;

    SET_PG0_PU_OFF;
    SET_PG1_PU_OFF;
    SET_PG2_PU_OFF;
    SET_PG3_PU_OFF;
    SET_PG4_PU_OFF;

    SET_PG0_IO_OUT;
    SET_PG1_IO_OUT;
    SET_PG2_IO_OUT;
    SET_PG3_IO_OUT;
    SET_PG4_IO_OUT;
    DATAG = 0x00;

    SET_PH0_PU_OFF;
    SET_PH1_PU_OFF;
    SET_PH2_PU_OFF;
    SET_PH3_PU_OFF;
    SET_PH4_PU_OFF;
    SET_PH5_PU_OFF;
    SET_PH6_PU_OFF;
    SET_PH7_PU_OFF;

    SET_PH0_IO_OUT;
    SET_PH1_IO_OUT;
    SET_PH2_IO_OUT;
    SET_PH3_IO_OUT;
    SET_PH4_IO_OUT;
    SET_PH5_IO_OUT;
    SET_PH6_IO_OUT;
    SET_PH7_IO_OUT;
    DATAH = 0x00;
}

//-----------------------------------------------------------------//
//函数名称： void Sleep()
//函数功能： 深度休眠模式
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void Sleep(void)
{

    if(Sleep_Flag == 1)
    {

        WDT_IE_CLR;//关看门狗中断
        LVDT_IE_CLR;//关低压中断
        CTK_IE_CLR;//关CTK中断
        IIC_IE_CLR;//关IIC中断
        UART0_IE_CLR;//关串口中断
        UART1_IE_CLR;//关串口中断
        T2_IE_CLR;//关定时器2中断
        T1_IE_CLR;//关定时器1中断
        T0_IE_CLR;//关定时器0中断
        INT2_IE_CLR;//关外部中断2
        INT1_IE_CLR;//关外部中断1
        INT0_IE_SET;//开外部中断0
        LED_IE_CLR;//关LED中断
        ADC_IE_CLR;//关ADC中断

        PLL_WAKE_TIME_SET(7);//唤醒PPL时间设置0-7-(0.3ms~1ms)
        WDT_ON_OFF(0x55);//关看门狗，仅等于0x55时关闭看门狗
        Sleep_IO_Set();//进入Sleep前IO设置，根据应用需求设置
        Delay_Ms(1);
        BOR_SET(1);//0为开掉电复位，1关掉电复位
        PCON = 0x01;//进入省电模式等待唤醒
        BOR_SET(0);//0为开掉电复位，1关掉电复位
        WDT_ON_OFF(0);//开看门狗，仅等于0x55时关闭看门狗
        Sleep_IO_Recovrey();//退出省电模式后IO状态设置，根据应用需求设置


        //唤醒后中断恢复，根据应用需求设置
//					WDT_IE_SET;//开看门狗中断
//					LVDT_IE_SET;//开低压中断
//					CTK_IE_SET;//开CTK中断
//					IIC_IE_SET;//开IIC中断
//					UART0_IE_SET;//开串口中断
//					UART1_IE_SET;//开串口中断
//					T2_IE_SET;//开定时器2中断
//					T1_IE_SET;//开定时器1中断
        T0_IE_SET;//开定时器0中断
//					INT2_IE_SET;//开外部中断2
//						INT1_IE_SET;//开外部中断1
        INT0_IE_SET;//开外部中断0
//					LED_IE_SET;//开LED中断
//					ADC_IE_SET;//开ADC中断
//					LVDT_IE_SET;//开LVDT中断

        Sleep_IO_Recovrey();//恢复中断使能设置，根据应用需求设置
    }
    else
    {

    }

}
#endif
