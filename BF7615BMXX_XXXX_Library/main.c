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

    //MCU_Init()��ʼ������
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
    Start_Timer(FLIP_TIMER, FLIP_TIMEOUT);

    enableinterrupt();

    while(1)
    {
        //�忴�Ź���
        WDT_CTRL = 7;

//        if(Low_Volotage_Flag_Confirm == 0)//����͵�ѹ�ж�ʱ����ʱVolDet_COUNT*(timer0��ʱ)��ȷ��Ϊ�͵�ѹLow_Volotage_Flag_Confirm = 1
//        {
//            //��ȡ������־λ
//            BF7615BMXX_XXXX_Set_Touch_Flag();
//        }

        //���齫��Ŀ���ܺ���������Project.c�л��½�c�ļ���
        Project();
    }
}