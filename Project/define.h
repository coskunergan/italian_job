
#ifndef __DEFINE_H__
#define __DEFINE_H__


#define _MSEC(x)  ((uint16_t)x/100)
#define _SEC(x)  ((uint16_t)x*10)
#define _MIN(x)  (_SEC(x)*60)

#define RELAY_TIMEOUT  _MSEC(1000)
#define FLIP_TIMEOUT  _MSEC(500)


#define disableinterrupt()   EA=0
#define enableinterrupt()    EA=1


/*
R2 direnci
PC0 RL8
PE5 RL7
PE4 RL6
PH7 INT
PE3 ENB
PE2 RL5
PE1 RL4
PE0 RL3
PB7 RL2
PB6 RL1
*/


#define RELAY_5_H  SET_PB6_H;SET_PB7_H
#define RELAY_4_H  SET_PE0_H;SET_PE1_H
#define RELAY_3_H  SET_PE2_H;SET_PE3_H
#define RELAY_2_H  SET_PH7_H;SET_PE4_H
#define RELAY_1_H  SET_PE5_H
#define RELAY_0_H  SET_PC0_H


#define RELAY_5_L  SET_PB6_L;SET_PB7_L
#define RELAY_4_L  SET_PE0_L;SET_PE1_L
#define RELAY_3_L  SET_PE2_L;SET_PE3_L
#define RELAY_2_L  SET_PH7_L;SET_PE4_L
#define RELAY_1_L  SET_PE5_L
#define RELAY_0_L  SET_PC0_L


//#define Counter_MaxValue  60000


#endif