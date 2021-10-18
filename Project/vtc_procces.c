/*
 *  VTC Heater Control Library
 *
 *  Created on: Dec 28, 2020
 *
 *  Author: Coskun ERGAN
 */

#include "vtc_procces.h"

typedef union Zone_Flag_s
{
    unsigned char Value;
    struct ZoneFlagBits
    {
        unsigned char A: 1;
        unsigned char B: 1;
        unsigned char C: 1;
        unsigned char D: 1;
        unsigned char E: 1;
        unsigned char F: 1;
    } Bits;
} Zone_Flag_t;

typedef enum
{
    WORK_OFF = 0,
    WORK_PRE_HEAT,
    WORK_HEAT_UP,
    WORK_HEAT_DOWN
} Work_State_t;

static const unsigned int PreHeat_Time[] = {0, 15, 15, 15, 20, 20, 20, 30, 30, 900, 1800};
static const unsigned char HeatUp_Time[] =   {0, 2,  4,  6,  8,  10, 15, 10, 10, 15, 20};
static const unsigned char HeatDown_Time[] = {0, 62, 60, 47, 44, 42, 40, 30, 18, 10, 10};

Zone_Flag_t ZonePower;

void Vtc_Procces(void)  // per 1 seconds
{
    static unsigned int work_timer[NUMBER_OF_ZONE] = {0, 0, 0, 0};
    static Work_State_t work_state[NUMBER_OF_ZONE] = {0, 0, 0, 0};
    static unsigned char Zone_Step_Mem[NUMBER_OF_ZONE];
    unsigned char zone;

    for(zone = 0; zone < NUMBER_OF_ZONE; zone++)
    {
        if(Zone_Step[zone] == 0)
        {
            ZonePower.Value &= ~(1 << zone); // power off
            work_timer[zone] = 0;
            work_state[zone] = WORK_OFF;
        }
        else if(work_timer[zone] == 0)
        {
            Zone_Step_Mem[zone] = Zone_Step[zone];
            switch(work_state[zone])
            {
                case WORK_OFF:
                    work_state[zone] = WORK_PRE_HEAT;
                    work_timer[zone] = PreHeat_Time[Zone_Step[zone]];
                    ZonePower.Value |= (1 << zone); // power on
                    break;
                case WORK_PRE_HEAT:
                    work_state[zone] = WORK_HEAT_DOWN;
                    work_timer[zone] = HeatDown_Time[Zone_Step[zone]];
                    ZonePower.Value &= ~(1 << zone); // power off
                    break;
                case WORK_HEAT_DOWN:
                    work_state[zone] = WORK_HEAT_UP;
                    work_timer[zone] = HeatUp_Time[Zone_Step[zone]];
                    ZonePower.Value |= (1 << zone); // power on
                    break;
                case WORK_HEAT_UP:
                    work_state[zone] = WORK_HEAT_DOWN;
                    work_timer[zone] = HeatDown_Time[Zone_Step[zone]];
                    ZonePower.Value &= ~(1 << zone); // power off
                    break;
            }
        }
        else
        {
            work_timer[zone]--;
            if(Zone_Step_Mem[zone] != Zone_Step[zone])
            {
                if(Zone_Step_Mem[zone] > Zone_Step[zone])
                {
                    if(work_state[zone] == WORK_PRE_HEAT)
                    {
                        if((PreHeat_Time[Zone_Step_Mem[zone]] - work_timer[zone]) >= PreHeat_Time[Zone_Step[zone]])
                        {
                            work_state[zone] = WORK_HEAT_UP; // turn off
                            work_timer[zone] = 0;
                        }
                        else
                        {
                            work_timer[zone] -= PreHeat_Time[Zone_Step_Mem[zone]] - PreHeat_Time[Zone_Step[zone]];
                        }
                    }
                    else
                    {
                        work_state[zone] = WORK_HEAT_UP; // turn off
                        work_timer[zone] = 0;
                    }
                }
                else
                {
                    if(work_state[zone] == WORK_PRE_HEAT)
                    {
                        work_timer[zone] += PreHeat_Time[Zone_Step_Mem[zone]] - PreHeat_Time[Zone_Step[zone]];
                    }
                    else
                    {
                        work_state[zone] = WORK_HEAT_DOWN; // turn on
                        work_timer[zone] = 0;
                    }
                }
                Zone_Step_Mem[zone] = Zone_Step[zone];
            }
        }
    }
    //-----------------------------
    b_J1_ONOFF = ZonePower.Bits.A;
    b_J2_ONOFF = ZonePower.Bits.B;
    b_J3_ONOFF = ZonePower.Bits.C;
    b_J4_ONOFF = ZonePower.Bits.D;
    /*
        if(ZonePower.Bits.A)
        {
            J1_ON;
            if(dual_zone_a)
            {
                J7_ON;
            }
            else
            {
                J7_OFF;
            }
        }
        else
        {
            J1_OFF;
            J7_OFF;
        }
        if(ZonePower.Bits.B)
        {
            J2_ON;
        }
        else
        {
            J2_OFF;
        }
        if(ZonePower.Bits.C)
        {
            J3_ON;
        }
        else
        {
            J3_OFF;
        }
        if(ZonePower.Bits.D)
        {
            J4_ON;
        }
        else
        {
            J4_OFF;
        }*/
    //----------------------------
}
