#include ".\BF7615BMXX_XXXX_Library\Config.h"
#include ".\Project\timer.h"

// void stack_test(void)
// {
//    uint8_t idata buffer[167];// ClassB Error 0x13u
//    //uint8_t idata buffer[165];// success
// }

void main(void)
{
    //stack_test();

    //MCU_Init()初始化函数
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

    enableinterrupt();

    while(1)
    {
        //清看门狗。
        WDT_CTRL = 7;

//        if(Low_Volotage_Flag_Confirm == 0)//进入低电压中断时，定时VolDet_COUNT*(timer0定时)后确认为低电压Low_Volotage_Flag_Confirm = 1
//        {
//            //获取按键标志位
//            BF7615BMXX_XXXX_Set_Touch_Flag();
//        }

        //建议将项目功能函数定义在Project.c中或新建c文件。
        Project();
    }
}