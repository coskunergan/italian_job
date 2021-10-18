
#ifndef __DEFINE_H__
#define __DEFINE_H__


#define _MSEC(x)  ((uint16_t)x/100)
#define _SEC(x)  ((uint16_t)x*10)
#define _MIN(x)  (_SEC(x)*60)

#define RELAY_TIMEOUT  _MSEC(500)


#define disableinterrupt()   EA=0
#define enableinterrupt()    EA=1


				
				
#define RELAY_5_H  SET_PB0_H
#define RELAY_4_H  SET_PB0_H
#define RELAY_3_H  SET_PB0_H
#define RELAY_2_H  SET_PB0_H
#define RELAY_1_H  SET_PB0_H
#define RELAY_0_H  SET_PB0_H


#define RELAY_5_L  SET_PB0_L
#define RELAY_4_L  SET_PB0_L
#define RELAY_3_L  SET_PB0_L
#define RELAY_2_L  SET_PB0_L
#define RELAY_1_L  SET_PB0_L
#define RELAY_0_L  SET_PB0_L


#endif