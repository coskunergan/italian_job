#ifndef __DISPLAY_H__
#define __DISPLAY_H__

extern void key_updown(void);
extern void Keypress_Response(void);
extern void display_led(void);
extern void work_off(void);
extern void check_function(void);

extern bit fick_flag;
extern bit b_timer;
extern bit b_ting_ok;
extern bit b_lock;
extern bit dual_zone_a;
extern bit dual_zone_b;

extern bit b_key_down;
extern bit b_key_up;
extern bit b_key_long_down;
extern bit b_key_long_up;

extern uchar xdata count_banhao;
extern uint xdata   r_ban_hao;
extern uchar xdata  key_long_down;
extern uchar xdata key_long_up;
//extern uchar xdata  b_e_on;
extern uchar xdata  bul_state;
extern uint xdata  key_long_onoff;
extern uchar xdata  work_state;
extern uint xdata   timer_count;
extern uchar xdata  error_state;
extern uint xdata  r_lock_5s;
extern uchar xdata  r_lock;
//uchar xdata  display_h[3]=0;
extern uchar xdata  abcd_lu[4];
extern uchar xdata  delay_10s;
extern uchar xdata  choose_abcde;
extern uchar xdata  timing[5];
extern uchar xdata  b_timing[5];
extern uchar xdata  s_beep;
extern uchar xdata  pwm_duty[4];
extern uint xdata work_timer[4];

extern uint xdata ad_buer;
#endif