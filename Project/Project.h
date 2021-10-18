/*
 *  User Program Headers
 *
 *  Created on: Apr 25, 2020
 *
 *  Author: Coskun ERGAN
 */

#ifndef _PROJECT_H
#define _PROJECT_H

#include ".\CTK_Library\Config.h"

#include "misratypedef.h"

#include "typedef.h"

#include  "define.h"


////#include  "display.h"

////#include  "vtc_procces.h"

typedef union
{
    uint8_t Value;
    struct
    {
        unsigned RL0		: 1;
        unsigned RL1		: 1;
        unsigned RL2 		: 1;
        unsigned RL3    : 1;
        unsigned RL4 		: 1;
        unsigned RL5  	: 1;
    }Bits;
} Control_t;


void SysTick(void);
void Timer_Value_ISR(void);
void Project_Init(void);
void Project(void);

extern uint16_t Timer_Value;

#endif