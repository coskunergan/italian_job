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
//函数名：void Project(void)
//功  能：项目项目功能函数
//参  数：无
//返回值：无
/****************************************************************/
void Project(void)//范例
{
    Procces_Scheduled_Timer();
}


/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
void Event_Scheduled_Timer(Timers_t timer_id)
{
    uint8_t temp;

    switch(timer_id)
    {
        case RELAY_TIMER:
            Start_Timer(RELAY_TIMER, RELAY_TIMEOUT);
            //---------------------
//      temp = (Instant_DutyCycle / Counter_PWM);
//
//      Instant_DutyCycle = 0;
//      Counter_PWM = 0;


            temp = (timer_avr / timer_cnt);
//        UART2_Send_Byte(temp);

            timer_avr = 0;
            timer_cnt = 0;
//        Control.Value = 0; //Bu satir 鏰lismadi bakilacak. Bitleri sifirlamiyor.

            Control.Bits.RL0 = 0;
            Control.Bits.RL1 = 0;
            Control.Bits.RL2 = 0;
            Control.Bits.RL3 = 0;
            Control.Bits.RL4 = 0;
            Control.Bits.RL5 = 0;

            //250 ile 275 aras? seviye 1
            //280 ile 290 aras? seviye 2
            //340 ile 350 aras? seviye 3
            //420 ile 430 aras? seviye 4
            //490 ile 510 aras? seviye 5
            if(temp >= 14 && temp < 24)
            {
                Control.Bits.RL0 = 1;
            }
            else if(temp >= 24 && temp <= 34)
            {
                Control.Bits.RL0 = 1;
                Control.Bits.RL1 = 1;
            }
            else if(temp > 34 && temp <= 44)
            {
                Control.Bits.RL2 = 1;
            }
            else if(temp > 44 && temp <= 54)
            {
                Control.Bits.RL3 = 1;
            }
            else if(temp > 54 && temp <= 64)
            {
                Control.Bits.RL4 = 1;
            }
            else if(temp > 75 && (temp != 100))
            {
                Control.Bits.RL5 = 1;
            }
            //--------------------
            if(Control.Bits.RL0)
            {
                RELAY_0_H;
            }
            else
            {
                RELAY_0_L;
            }
            if(Control.Bits.RL1)
            {
                RELAY_1_H;
            }
            else
            {
                RELAY_1_L;
            }
            if(Control.Bits.RL2)
            {
                RELAY_2_H;
            }
            else
            {
                RELAY_2_L;
            }
            if(Control.Bits.RL3)
            {
                RELAY_3_H;
            }
            else
            {
                RELAY_3_L;
            }
            if(Control.Bits.RL4)
            {
                RELAY_4_H;
            }
            else
            {
                RELAY_4_L;
            }
            if(Control.Bits.RL5)
            {
                RELAY_5_H;
            }
            else
            {
                RELAY_5_L;
            }
            break;
        default:
            break;
    }
}
/****************************************************************************/
