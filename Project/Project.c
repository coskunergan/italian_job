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
typedef enum
{
    STATE_OFF = 0,
    STATE_SUCCES,
    STATE_ERROR,
    STATE_BUSY
} Status_t;

void Event_Scheduled_Timer(Timers_t timer_id)
{
    static uint8_t flip = 0;
    static uint8_t buzzer_count = 0;
    static uint8_t buzzer_flag = 0;
    static uint8_t temp;
    static Status_t state = STATE_OFF;

    switch(timer_id)
    {
        case RELAY_TIMER:
            Start_Timer(RELAY_TIMER, RELAY_TIMEOUT);
            temp = (timer_avr / timer_cnt);
            if(temp > 10 && temp <= 40 && timer_cnt > 3)
            {
                state = STATE_ERROR;
            }
            else if(temp == 100)
            {
                state = STATE_SUCCES;
            }
            else if(temp > 40 && temp < 60)
            {
                state = STATE_BUSY;
            }
            timer_avr = 0;
            timer_cnt = 0;            
            break;
        case FLIP_TIMER:
            Start_Timer(FLIP_TIMER, FLIP_TIMEOUT);
            switch(state)
            {
                case STATE_OFF:
                    RELAY_3_H;
                    RELAY_4_H;
                    RELAY_5_L;
                    break;
                case STATE_SUCCES:
                    RELAY_5_L;
                    RELAY_4_L;
                    RELAY_3_H;
                    buzzer_flag = 0;
                    break;
                case STATE_ERROR:
                    RELAY_3_L;
                    RELAY_4_H;
                    if(!buzzer_flag)
                    {
                        buzzer_flag = 1;
                        buzzer_count = 3;
                    }
                    if(buzzer_count)
                    {
                        buzzer_count--;
                        RELAY_5_H;
                    }
                    else
                    {
                        RELAY_5_L;
                    }
                    break;
                case STATE_BUSY:
                    RELAY_5_L;
                    buzzer_flag = 0;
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
            }
            break;
        default:
            break;
    }
}
/****************************************************************************/
