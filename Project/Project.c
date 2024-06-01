#include  "Project.h"
#include  "timer.h"

/****************************************************************************/
void SysTick(void)
{
    //---------------
    Timers_Ms_Tick();
    //---------------
}
/****************************************************************/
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
	  static uint8_t pressed = 0;
    switch(timer_id)
    {
        case RELAY_TIMER:
						if(pressed == 0 && keys_flag_h)
						{
							if(PB1)
							{
								PB1=0;
                    RELAY_5_H;
								Start_Timer(RELAY_TIMER, RELAY_TIMEOUT * 3);
							}
							else
							{
								PB1=1;
                    RELAY_5_L;
								Start_Timer(RELAY_TIMER, RELAY_TIMEOUT * 3);
							}  					
						}
						else
						{
							Start_Timer(RELAY_TIMER, RELAY_TIMEOUT);
						}
						if(keys_flag_h)
						{
							 pressed = 1;
						}	
						else
						{
							 pressed = 0;
						}
            break;
        case FLIP_TIMER:
					  PB1 = 1;
            break;
        default:
            break;
    }
}
/****************************************************************************/
