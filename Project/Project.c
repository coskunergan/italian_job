#include  "Project.h"
#include  "timer.h"

Control_t xdata Control;
volatile uint32_t timer_avr;
volatile uint16_t timer_cnt;

//uint16_t Timer_Value=0;



/****************************************************************************/
void SysTick(void)
{
    //---------------
    Timers_Ms_Tick();
    //---------------
}
/****************************************************************************/
//void Timer_Value_ISR(void)
//{
//  Timer_Value++;

//  if(Timer_Value == 60000)
//  {
//      Timer_Value = 0;
//  }
//}

/****************************************************************************/

/****************************************************************/
//��������void Project(void)
//��  �ܣ���Ŀ��Ŀ���ܺ���
//��  ������
//����ֵ����
/****************************************************************/
void Project(void)//����
{
    Procces_Scheduled_Timer();
}


/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
void Event_Scheduled_Timer(Timers_t timer_id)
{
    static uint8_t flip = 0;
    static uint8_t buzzer_count = 0;
    static uint8_t temp;
    switch(timer_id)
    {
        case RELAY_TIMER:
            Start_Timer(RELAY_TIMER, RELAY_TIMEOUT);
            temp = (timer_avr / timer_cnt);
            timer_avr = 0;
            timer_cnt = 0;
            if(temp > 10 && temp <= 40)
            {
                RELAY_3_L;
                RELAY_4_H;// ERROR
                if(++buzzer_count < 5)
                {
                    RELAY_5_H;
                }
                else
                {
                    RELAY_5_L;
                }
            }
            else if(temp == 100)
            {
                RELAY_4_L;
                RELAY_5_L;
                RELAY_3_H; // SUCCES
                buzzer_count = 0;
            }
            break;
        case FLIP_TIMER:
            Start_Timer(FLIP_TIMER, FLIP_TIMEOUT);
            if(temp > 40 && temp < 60)
            {
                buzzer_count = 0;
                if(flip) // BUSY
                {
                    flip = 0;
                    RELAY_4_L;
                    RELAY_3_H;
                }
                else
                {
                    flip = 1;
                    RELAY_3_L;
                    RELAY_4_H;
                }
                RELAY_5_L;
            }
            break;
        default:
            break;
    }
}
/****************************************************************************/
