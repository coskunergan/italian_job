#include ".\CTK_Library\Config.h"
#include ".\Project\timer.h"

void main(void)
{
    //MCU_Init()初始化函数，调用函数有WDT_Init()、Default_Set_IO()、
    //Trace_Mode_Init()、Init_IO()、Function_Init()。
    _nop_();
    _nop_();
    _nop_();

////    led_bur[3] = 19;
////    led_bur[4] = 19;
////    led_bur[5] = 19;
////    led_bur[0] = 19;
////    led_bur[1] = 19;
////    led_bur[2] = 19;

    MCU_Init();

    //--------------------------
    RELAY_0_L;
    RELAY_1_L;
    RELAY_2_L;
    RELAY_3_L;
    RELAY_4_L;
    RELAY_5_L;
    //----------------
    Stop_All_Timers();

    Start_Timer(RELAY_TIMER, RELAY_TIMEOUT);

    enableinterrupt(); // En son enableydi bakilacak. Gereksizse yapma.

//    SET_PB0_H;
//    SET_PB1_H;

    while(1)
    {

        //清看门狗。
        WDT_CTRL = 7;
        //获取按键标志位
//        BF7615AMXX_Set_Touch_Flag();
        //建议将项目功能函数定义在Project.c中或新建c文件。
        Project();
    }
}


//