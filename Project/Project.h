/*
 *  User Program Headers
 *
 *  Created on: Apr 25, 2020
 *
 *  Author: Coskun ERGAN
 */

#ifndef _PROJECT_H
#define _PROJECT_H

#include ".\BF7615BMXX_XXXX_Library\Config.h"

#include ".\Project\misratypedef.h"

#include ".\Project\typedef.h"

#include  ".\Project\define.h"


////#include  "display.h"

////#include  "vtc_procces.h"


void SysTick(void);
void Timer_Value_ISR(void);
void Project_Init(void);
void Project(void);


#endif