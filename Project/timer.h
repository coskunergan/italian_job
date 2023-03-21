
#ifndef __TIMER_H__
#define __TIMER_H__

#include "Project.h"

typedef enum
{
    RELAY_TIMER = 0,
    FLIP_TIMER,
    NUMBER_OF_TIMER
} Timers_t;


void Timers_Ms_Tick(void);
void Procces_Scheduled_Timer(void);
void Start_Timer(Timers_t timer_id, uint16_t delay);
void Stop_Timer(Timers_t timer_id);
void Stop_All_Timers(void);
void Event_Scheduled_Timer(Timers_t timer_id);
FlagStatus_t Is_Timer_Active(Timers_t timer_id);
uint16_t Get_Timer_Elapsed(Timers_t timer_id);

#endif