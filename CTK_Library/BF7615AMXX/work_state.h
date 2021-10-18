#ifndef __WORK_STATE_H__
#define __WORK_STATE_H__

extern void Work_Stste(void);
extern void close_work_timer(void);
extern void long_work_timer(void);
extern void delay_work_timer(void);

extern uchar code down_a_timer[10];
extern uchar code up_a_timer[10];



extern bit  b_J1_ONOFF;
extern bit  b_J2_ONOFF;
extern bit  b_J3_ONOFF;
extern bit  b_J4_ONOFF;
extern bit  b_J5_ONOFF;
extern bit  b_all_ONOFF;
extern bit  b_auto_colse;

extern uchar xdata r_fick1s;
extern uchar xdata r_error3_10s;
extern uchar xdata loog_key10s;
extern uchar xdata beep_30s;
extern uint xdata s_beep_beep;
extern uint xdata s_beep_off;
extern uchar xdata delay_auto_off;
extern uchar xdata  b_PreHeat[4];
extern uchar xdata b_high[4];
extern uint xdata r_high[4];
extern uint code PreHeat[11];
extern uchar xdata count_5s[4];
extern uint xdata h_muber[4];
extern uint xdata delay_h[4];
extern uint xdata delay_work1[4];
extern uchar xdata work_1m[4];

extern uchar xdata work_timer_abcd[4];

#endif