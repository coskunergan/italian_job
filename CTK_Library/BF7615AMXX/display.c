#include ".\CTK_Library\Config.h"



bit fick_flag = 0;
bit b_timer = 0;
bit b_ting_ok = 0;
bit b_lock = 0;
bit dual_zone_a = 0;
bit dual_zone_b = 0;

bit b_key_down = 0;
bit b_key_up = 0;
bit b_key_long_down = 0;
bit b_key_long_up = 0;

uint xdata   r_ban_hao = 0;
uchar xdata  key_long_down = 0;
uchar xdata key_long_up = 0;
//uchar xdata  b_e_on=0;
uchar xdata  bul_state = 0;
uint xdata  key_long_onoff = 0;
uchar xdata  work_state = 0;
uint xdata   timer_count = 0;
uchar xdata  error_state = 0;
uint xdata  r_lock_5s = 0;
uchar xdata  r_lock = 0;
//uchar xdata  display_h[3]=0;
uchar xdata  abcd_lu[4] = 0;
uchar xdata  delay_10s = 0;
uchar xdata  choose_abcde = 0;
uchar xdata  timing[5] = 0;
uchar xdata  b_timing[5] = 0;
uchar xdata  s_beep = 0;
uchar xdata  pwm_duty[4] = 0;
uint xdata work_timer[4] = 0;
uint xdata ad_buer = 0;
uchar xdata count_banhao = 0;

void display_led(void)
{
    uchar i;
    switch(work_state)
    {
        case 0:
            if(timer_count <= 80)
            {
                led_bur[3] = 19;
                led_bur[4] = 19;
                led_bur[5] = 19;
                led_bur[0] = 19;
                led_bur[1] = 19;
                led_bur[2] = 19;
                timer_count++;
                PWM3_Set(1, 4000, 1500);
            }
            else
            {
                timer_count = 0;
                work_state = 1;
                /*
                led_bur[3]=error_state;
                led_bur[4]=ad_buer/1000;
                led_bur[0]=ad_buer%1000/100;
                led_bur[1]=ad_buer%100/10;
                led_bur[2]=ad_buer%10	;
                */
                PWM3_Set(0, 4000, 1500);
            }
            break;
        case 1:
            if(error_state > 0)
            {
                if(fick_flag)
                {
                    led_bur[4] = 14;
                    PWM3_Set(1, 4000, 1500);
                    if(error_state == 1) //NTC短路
                    {
                        led_bur[5] = 1;
                    }
                    else if(error_state == 2) //NTC开路
                    {
                        led_bur[5] = 2;
                    }
                    else if(error_state == 3) //PCB板面温度过高
                    {
                        led_bur[5] = 3;
                    }
                    else if(error_state == 4) //N长按
                    {
                        led_bur[5] = 4;
                    }
                    else if(error_state == 7) //过零
                    {
                        led_bur[5] = 5;
                    }
                }
                else
                {
                    led_bur[4] = 18;
                    led_bur[5] = 18;
                    PWM3_Set(0, 4000, 1500);
                }
            }
            else
            {
                timer_count = 0;
                //版号//  lo
                if(r_ban_hao > 0)
                {
                    r_ban_hao--;
                    /*
                    if(fick_flag)
                    {
                    	led_bur[4]=6;
                    	led_bur[5]=6;
                    }
                    else
                    {
                    	led_bur[4]=0;
                    	led_bur[5]=6;
                    }
                    */
                    led_bur[0] = 6;
                    led_bur[1] = 0;
                    led_bur[2] = 0;
                    led_bur[3] = 6;

                }
                else
                {
                    //童锁//  lo
                    if(r_lock_5s > 0)
                    {
                        //   r_lock_5s--;
                        led_bur[4] = 11;
                        led_bur[5] = 12;
                    }
                    else
                    {
                        led_bur[4] = 18;
                        led_bur[5] = 18;
                    }
                    //高温//H
                    for(i = 0; i < 4; i++)
                    {
                        if(delay_h[i] > 0)
                        {
                            led_bur[i] = 10;
                        }
                        else
                        {
                            led_bur[i] = 18;
                        }
                    }
                }
            }

            break;
        case 2:
            b_all_ONOFF = 1;
            for(i = 0; i < 4; i++)
            {
                if(abcd_lu[i] > 0)
                {
                    /*
                    if(i==0)
                    {
                    timer_count++;
                    if(timer_count<200)
                    {
                      if(bul_state==0)led_bur[0]=22;
                      else	if(bul_state==1)led_bur[0]=21;
                      else	if(bul_state==2)led_bur[0]=20;
                    }
                    else if(timer_count<400)
                    {
                    led_bur[0]=abcd_lu[0];
                    }
                    else 	timer_count=0;

                    }
                    else
                    {
                      led_bur[i]=abcd_lu[i];
                    }
                    */
                    led_bur[i] = abcd_lu[i];
                }
                else
                {
                    if(delay_h[i] > 0)
                    {
                        if(fick_flag)
                        {
                            led_bur[i] = 10;
                        }
                        else
                        {
                            led_bur[i] = 0;
                        }
                    }
                    else
                    {
                        led_bur[i] = 0;
                    }
                    dot[i] = 0xff;
                    b_timing[i] = 0;
                    timing[i] = 0;
                    r_ting1s[i] = 0;
                    if((abcd_lu[0] == 0) && (abcd_lu[1] == 0) && (abcd_lu[2] == 0) && (abcd_lu[3] == 0))
                    {
                        r_ting1s[4] = 0;
                        b_timing[4] = 0;
                        timing[4] = 0;
                    }
                }

                if(r_lock_5s > 0)
                {
//				        r_lock_5s--;
                    led_bur[4] = 11;
                    led_bur[5] = 12;
                }
                else
                {
                    if(delay_10s > 0)
                    {
                        if(b_timer)
                        {
                            if(choose_abcde == 4)
                            {
                                if(fick_flag)
                                {
                                    led_bur[4] = timing[choose_abcde] / 10;
                                    led_bur[5] = timing[choose_abcde] % 10;
                                }
                                else
                                {
                                    led_bur[4] = 18;
                                    led_bur[5] = 18;
                                }
                                if(i < 4)
                                {
                                    if(timing[i] > 0)
                                    {
                                        dot[i] = 0x7f;
                                    }
                                    else
                                    {
                                        dot[i] = 0xff;
                                    }
                                }
                            }
                            else
                            {
                                if(i == choose_abcde)
                                {
                                    if(fick_flag)
                                    {
                                        led_bur[4] = timing[choose_abcde] / 10;
                                        led_bur[5] = timing[choose_abcde] % 10;
                                        if(i < 4)
                                        {
                                            dot[choose_abcde] = 0x7f;
                                        }

                                    }
                                    else
                                    {
                                        led_bur[4] = 18;
                                        led_bur[5] = 18;
                                        if(i < 4)
                                        {
                                            dot[choose_abcde] = 0xff;
                                        }
                                    }
                                }
                                else
                                {
                                    if(i < 4)
                                    {
                                        if(timing[i] > 0)
                                        {
                                            dot[i] = 0x7f;
                                        }
                                        else
                                        {
                                            dot[i] = 0xff;
                                        }
                                    }
                                }
                            }
                        }
                        else
                        {
                            if(timing[0] > 0)
                            {
                                dot[0] = 0x7f;
                            }
                            else
                            {
                                dot[0] = 0xff;
                            }

                            if(timing[1] > 0)
                            {
                                dot[1] = 0x7f;
                            }
                            else
                            {
                                dot[1] = 0xff;
                            }

                            if(timing[2] > 0)
                            {
                                dot[2] = 0x7f;
                            }
                            else
                            {
                                dot[2] = 0xff;
                            }

                            if(timing[3] > 0)
                            {
                                dot[3] = 0x7f;
                            }
                            else
                            {
                                dot[3] = 0xff;
                            }

                            if(timing[choose_abcde] > 0)
                            {
                                led_bur[4] = timing[choose_abcde] / 10;
                                led_bur[5] = timing[choose_abcde] % 10;
                                if(choose_abcde < 4)
                                {
                                    if(fick_flag)
                                    {
                                        dot[choose_abcde] = 0x7f;
                                    }
                                    else
                                    {
                                        dot[choose_abcde] = 0xff;
                                    }
                                }
                            }
                            else
                            {
                                led_bur[4] = 18;
                                led_bur[5] = 18;
                                if(choose_abcde < 4)
                                {
                                    dot[choose_abcde] = 0xff;
                                }
                            }
                            //	dot[choose_abcde]=0xff;
                        }
                    }
                }
            }


            if(b_ting_ok)
            {
                b_ting_ok = 0;
                for(i = 0; i < 5; i++)
                {
                    if(timing[i] > 0)
                    {
                        b_timing[i] = 1;
                    }
                    else
                    {
                        b_timing[i] = 0;
                    }
                }
            }

            if(delay_10s == 0)
            {
                if(!r_lock_5s)
                {

                    if(beep_30s > 0)
                    {
                        if(fick_flag)
                        {
                            led_bur[4] = 0;
                            led_bur[5] = 0;
                        }
                        else
                        {
                            led_bur[4] = 18;
                            led_bur[5] = 18;
                        }
                    }

                    if((timing[4] > 0) || (b_timing[4] == 1))
                    {
                        if(beep_30s == 0)
                        {
                            led_bur[4] = timing[4] / 10;
                            led_bur[5] = timing[4] % 10;
                        }

                        if(timing[0] > 0)
                        {
                            dot[0] = 0x7f;
                        }
                        else
                        {
                            dot[0] = 0xff;
                        }

                        if(timing[1] > 0)
                        {
                            dot[1] = 0x7f;
                        }
                        else
                        {
                            dot[1] = 0xff;
                        }

                        if(timing[2] > 0)
                        {
                            dot[2] = 0x7f;
                        }
                        else
                        {
                            dot[2] = 0xff;
                        }

                        if(timing[3] > 0)
                        {
                            dot[3] = 0x7f;
                        }
                        else
                        {
                            dot[3] = 0xff;
                        }

                    }
                    else
                    {

                        if((timing[0] > 0) || (b_timing[0] == 1))
                        {
                            if(beep_30s == 0)
                            {
                                led_bur[4] = timing[0] / 10;
                                led_bur[5] = timing[0] % 10;
                            }

                            if(fick_flag)
                            {
                                dot[0] = 0x7f;
                            }
                            else
                            {
                                dot[0] = 0xff;
                            }


                            if(timing[1] > 0)
                            {
                                dot[1] = 0x7f;
                            }
                            else
                            {
                                dot[1] = 0xff;
                            }

                            if(timing[2] > 0)
                            {
                                dot[2] = 0x7f;
                            }
                            else
                            {
                                dot[2] = 0xff;
                            }

                            if(timing[3] > 0)
                            {
                                dot[3] = 0x7f;
                            }
                            else
                            {
                                dot[3] = 0xff;
                            }
                        }
                        else
                        {
                            dot[0] = 0xff;
                            if((timing[1] > 0) || (b_timing[1] == 1))
                            {
                                if(beep_30s == 0)
                                {
                                    led_bur[4] = timing[1] / 10;
                                    led_bur[5] = timing[1] % 10;
                                }
                                if(fick_flag)
                                {
                                    dot[1] = 0x7f;
                                }
                                else
                                {
                                    dot[1] = 0xff;
                                }


                                if(timing[2] > 0)
                                {
                                    dot[2] = 0x7f;
                                }
                                else
                                {
                                    dot[2] = 0xff;
                                }

                                if(timing[3] > 0)
                                {
                                    dot[3] = 0x7f;
                                }
                                else
                                {
                                    dot[3] = 0xff;
                                }

                            }
                            else
                            {
                                dot[0] = 0xff;
                                dot[1] = 0xff;
                                if((timing[2] > 0) || (b_timing[2] == 1))
                                {
                                    if(beep_30s == 0)
                                    {
                                        led_bur[4] = timing[2] / 10;
                                        led_bur[5] = timing[2] % 10;
                                    }
                                    if(fick_flag)
                                    {
                                        dot[2] = 0x7f;
                                    }
                                    else
                                    {
                                        dot[2] = 0xff;
                                    }

                                    if(timing[3] > 0)
                                    {
                                        dot[3] = 0x7f;
                                    }
                                    else
                                    {
                                        dot[3] = 0xff;
                                    }
                                }
                                else
                                {
                                    dot[0] = 0xff;
                                    dot[1] = 0xff;
                                    dot[2] = 0xff;
                                    if((timing[3] > 0) || (b_timing[3] == 1))
                                    {
                                        if(beep_30s == 0)
                                        {
                                            led_bur[4] = timing[3] / 10;
                                            led_bur[5] = timing[3] % 10;
                                        }
                                        if(fick_flag)
                                        {
                                            dot[3] = 0x7f;
                                        }
                                        else
                                        {
                                            dot[3] = 0xff;
                                        }
                                    }
                                    else
                                    {
                                        dot[0] = 0xff;
                                        dot[1] = 0xff;
                                        dot[2] = 0xff;
                                        dot[3] = 0xff;
                                        if(beep_30s == 0)
                                        {
                                            led_bur[4] = 18;
                                            led_bur[5] = 18;
                                        }
                                    }
                                }
                            }

                        }
                    }
                }
            }
            break;
        default:
            break;
    }

}
void Keypress_Response(void)
{
    if(key_value != 0)
    {
        if(key_value == OFF_ON)
        {
            if(work_state == 1)
            {
                if(!b_lock)
                {
                    key_long_onoff = 250;
                }
                //	s_beep=B_buer;
            }
            else
            {
                work_state = 1;
                s_beep = B_buer;
            }
        }
        else if(key_value == DOWN)
        {
            if(work_state == 2)
            {
                if((delay_10s > 0) || (b_timer))
                {
                    key_long_down = 50;
                    b_key_down = 1;
                }
            }
        }
        else if(key_value == UP)
        {
            if(work_state == 2)
            {
                if((delay_10s > 0) || (b_timer))
                {
                    key_long_up = 50;
                    b_key_up = 1;
                }
            }
        }
        else if(key_value == A_BU)
        {
            if(work_state == 2)
            {
//                if((abcd_lu[1] == 0) && (abcd_lu[2] == 0) && (abcd_lu[3] == 0) ||
//                        (abcd_lu[1] == 0) && (abcd_lu[2] == 0) && (abcd_lu[3] > 0) ||
//                        (abcd_lu[1] == 0) && (abcd_lu[2] > 0) && (abcd_lu[3] == 0) ||
//                        (abcd_lu[1] > 0) && (abcd_lu[2] == 0) && (abcd_lu[3] == 0))
                {
                    s_beep = B_buer;
                    if((choose_abcde == 0) && (delay_10s > 0))
                    {
                        delay_10s = 0;
                    }
                    else
                    {
                        pwm_duty[0] = 0;
                        pwm_duty[1] = 15;
                        pwm_duty[2] = 15;
                        pwm_duty[3] = 15;
                        delay_10s = 10;
                        choose_abcde = 0;
                    }
                    if(b_timer)
                    {
                        b_timer = 0;
                        b_ting_ok = 1;
                    }
                }
            }
        }
        else if(key_value == B_BU)
        {
            if(work_state == 2)
            {
//                if((abcd_lu[0] == 0) && (abcd_lu[2] == 0) && (abcd_lu[3] == 0) ||
//                        (abcd_lu[0] == 0) && (abcd_lu[2] == 0) && (abcd_lu[3] > 0) ||
//                        (abcd_lu[0] == 0) && (abcd_lu[2] > 0) && (abcd_lu[3] == 0) ||
//                        (abcd_lu[0] > 0) && (abcd_lu[2] == 0) && (abcd_lu[3] == 0))
                {
                    s_beep = B_buer;
                    if((choose_abcde == 1) && (delay_10s > 0))
                    {
                        delay_10s = 0;
                    }
                    else
                    {
                        pwm_duty[0] = 15;
                        pwm_duty[1] = 0;
                        pwm_duty[2] = 15;
                        pwm_duty[3] = 15;
                        delay_10s = 10;
                        choose_abcde = 1;
                    }

                    if(b_timer)
                    {
                        b_timer = 0;
                        b_ting_ok = 1;
                    }
                }
            }
        }

        else if(key_value == C_BU)
        {
            if(work_state == 2)
            {
//                if((abcd_lu[1] == 0) && (abcd_lu[0] == 0) && (abcd_lu[3] == 0) ||
//                        (abcd_lu[1] == 0) && (abcd_lu[0] == 0) && (abcd_lu[3] > 0) ||
//                        (abcd_lu[1] == 0) && (abcd_lu[0] > 0) && (abcd_lu[3] == 0) ||
//                        (abcd_lu[1] > 0) && (abcd_lu[0] == 0) && (abcd_lu[3] == 0))
                {
                    s_beep = B_buer;
                    if((choose_abcde == 2) && (delay_10s > 0))
                    {
                        delay_10s = 0;
                    }
                    else
                    {
                        pwm_duty[0] = 15;
                        pwm_duty[1] = 15;
                        pwm_duty[2] = 0;
                        pwm_duty[3] = 15;
                        delay_10s = 10;
                        choose_abcde = 2;
                    }

                    if(b_timer)
                    {
                        b_timer = 0;
                        b_ting_ok = 1;
                    }
                }
            }
        }

        else if(key_value == D_BU)
        {
            if(work_state == 2)
            {
//                if((abcd_lu[1] == 0) && (abcd_lu[2] == 0) && (abcd_lu[0] == 0) ||
//                        (abcd_lu[1] == 0) && (abcd_lu[2] == 0) && (abcd_lu[0] > 0) ||
//                        (abcd_lu[1] == 0) && (abcd_lu[2] > 0) && (abcd_lu[0] == 0) ||
//                        (abcd_lu[1] > 0) && (abcd_lu[2] == 0) && (abcd_lu[0] == 0))
                {
                    s_beep = B_buer;
                    if((choose_abcde == 3) && (delay_10s > 0))
                    {
                        delay_10s = 0;
                    }
                    else
                    {
                        pwm_duty[0] = 15;
                        pwm_duty[1] = 15;
                        pwm_duty[2] = 15;
                        pwm_duty[3] = 0;
                        delay_10s = 10;
                        choose_abcde = 3;
                    }

                    if(b_timer)
                    {
                        b_timer = 0;
                        b_ting_ok = 1;
                    }
                }
            }
        }
//        else if(key_value == E_BU)
//        {
//        	 if(work_state==1)
//        	 {
//        	 	if(abcd_lu[4]>0)
//        	 	{
//        	 		if(b_e_on==0)all_power=all_power-270;
//        	 		else if(b_e_on==1)all_power=all_power-175;
//        	 		else if(b_e_on==2)all_power=all_power-95;
//        	 	}

//        	 	if((all_power<=265)||(all_power<=185)||(all_power<=90)||(!b_onoff))
//        	 	{
//        	 		if(b_onoff)
//        	 		{
//        			if((all_power+270)<=360)
//        			{
//        				if(abcd_lu[4]==0)b_e_on=0;
//        				b_e_on_choose=0;
//        			}
//        			else if((all_power+175)<=360)
//        			{
//        				if(abcd_lu[4]==0)b_e_on=1;
//        				b_e_on_choose=1;
//        			}
//        			else if((all_power+95)<=360)
//        			{
//        				if(abcd_lu[4]==0)b_e_on=2;
//        				b_e_on_choose=2;
//        			}
//        	 		}
//         	  	 	s_beep=B_buer;
//           	  	if((choose_abcde==4)&&(delay_10s>0))delay_10s=0;
//           	  	else
//           	  	{
//        			pwm_duty[0]=30;
//        			pwm_duty[1]=30;
//        			pwm_duty[2]=30;
//        			pwm_duty[3]=30;
//        			pwm_duty[4]=0;
//        			delay_10s=10;
//        			choose_abcde=4;
//           	  	}

//           	  	if(b_timer)
//           	  	{
//        	   	  	b_timer=0;
//        	   	  	b_ting_ok=1;
//           	  	}
//        	 	}
//        	 }
//        }

        else if(key_value == TIMER)
        {
            if(work_state == 2)
            {
                if(delay_10s == 0)
                {
                    if((abcd_lu[0] > 0) || (abcd_lu[1] > 0) || (abcd_lu[2] > 0) || (abcd_lu[3] > 0))
                    {
                        delay_10s = 10;
                        choose_abcde = 4;
                        s_beep = B_buer;
                        if(timing[choose_abcde] == 0)
                        {
                            timing[choose_abcde] = 10;
                        }
                        b_timer = 1;
                    }
                }
                else
                {
                    if(choose_abcde == 4)
                    {
                        delay_10s = 0;
                        b_timer = 0;
                        b_ting_ok = 1;
                        s_beep = B_buer;
                    }
                    else
                    {
                        if(abcd_lu[choose_abcde] > 0)
                        {
                            if(b_timer == 0)
                            {
                                b_timer = 1;
                                if(timing[choose_abcde] == 0)
                                {
                                    timing[choose_abcde] = 10;
                                }
                            }
                            else
                            {
                                b_timer = 0;
                                b_ting_ok = 1;
                                delay_10s = 0;
                            }
                            s_beep = B_buer;
                        }
                    }
                }
            }
        }
        /*
        else if(key_value==STOP)
        {
        	if(work_state==1){work_state=2;s_beep=B_buer;}
        	else if(work_state==2){work_state=1;s_beep=B_buer;}

        }
        */
        else if(key_value == LOCK)
        {
            r_lock = 3;
            //	s_beep=B_buer;
        }
        else if(key_value == VER)
        {
            if(work_state == 1)
            {
                //  r_ban_hao=500;
                count_banhao = 3;
                //	 s_beep=B_buer;
            }
        }

        else if(key_value == DOU_ONE)
        {
            if(work_state == 2 && delay_10s > 0)
            {
                if(choose_abcde == 0)
                {
                    if(abcd_lu[0] > 0)
                    {
                        s_beep = B_buer;
                        //		if(b_e_on)b_e_on=0;
                        //		else  b_e_on=1;
                        timer_count = 0;
                        if(!dual_zone_a)
                        {
                            s_beep = B_buer;
                            dual_zone_a = 1;
                        }
                        else
                        {
                            s_beep_off = 30;
                            dual_zone_a = 0;
                        }
                    }
                }
                else if(choose_abcde == 2)
                {
                    if(abcd_lu[2] > 0)
                    {
                        s_beep = B_buer;
                        //		if(b_e_on)b_e_on=0;
                        //		else  b_e_on=1;
                        timer_count = 0;
                        if(!dual_zone_b)
                        {
                            s_beep = B_buer;
                            dual_zone_b = 1;
                        }
                        else
                        {
                            s_beep_off = 30;
                            dual_zone_b = 0;
                        }
                    }
                }
            }
        }
        /*
        else if(key_value==DOWN_UP)
        {
        	if(work_state==1)
        	{
        	if(b_poweronoff)
        	{
        		if(b_poweropen)
        		{
        			b_poweropen=0;
        			b_poweronoff=0;

                      if(b_onoff)
                      {
                      	write_str(0x50,0x01);
                      }
                      else
                      {
                      	write_str(0x50,0x02);
                      }
        			power_state=0;
        		}
        		else
        		{
        			b_poweropen=1;
        			b_onoff=1;
        			power_state=3;
        		}
        		s_beep=B_buer;
        	}
        	}
        	else
        	{
        		count_banhao=3;
        	}
        }
        else if(key_value==p_BU)
        {
        	if(work_state==1)
        	{
                if((delay_10s==0)&&((abcd_lu[0]==0)&&(abcd_lu[1]==0)&&(abcd_lu[2]==0)&&(abcd_lu[3]==0)&&(abcd_lu[4]==0)))
                {
                	 delay_3s=5;
                }
        	}
        }
        */
        key_value = 0;
    }
}
//=====================================================//
//*函数名称： void key_updown(void)
//*功能描述： 扫描按键功能
//*参	   数：无
//*返 回 值：无
//=====================================================//
void key_updown(void)
{
    if((b_key_up) || (b_key_down) || (b_key_long_down) || (b_key_long_up))
    {
        if(b_timer)
        {
            if((b_key_up) || (b_key_long_up))
            {
                if(b_key_up)
                {
                    if(timing[choose_abcde] < 99)
                    {
                        timing[choose_abcde]++;
                        s_beep = B_buer;
                    }
                }
                else if(b_key_long_up)
                {
                    if(timing[choose_abcde] < 90)
                    {
                        timing[choose_abcde] = timing[choose_abcde] + 10;
                    }
                    else
                    {
                        timing[choose_abcde] = 99;
                    }
                }
                if(timing[choose_abcde] > 0)
                {
                    r_ting1s[choose_abcde] = 0;
                }
            }
            else if((b_key_down) || (b_key_long_down))
            {
                if(b_key_down)
                {
                    if(timing[choose_abcde] > 0)
                    {
                        timing[choose_abcde]--;
                    }
                    else
                    {
                        timing[choose_abcde] = 99;
                    }
                    s_beep = B_buer;
                }
                else if(b_key_long_down)
                {
                    if(timing[choose_abcde] > 10)
                    {
                        timing[choose_abcde] = timing[choose_abcde] - 10;
                    }
                    else
                    {
                        timing[choose_abcde] = 0;
                    }
                }
                if(timing[choose_abcde] > 0)
                {
                    r_ting1s[choose_abcde] = 0;
                }
            }

        }
        else
        {
            //	b_auto_colse=1;
            timer_count = 205;
            if((b_key_up) || (b_key_long_up))
            {
                if(abcd_lu[choose_abcde] < 9)
                {
                    abcd_lu[choose_abcde]++;
                    if(b_key_up)
                    {
                        s_beep = B_buer;
                    }
                }

                //    if(work_timer_abcd[choose_abcde]>0)
                //	 {
                //	   work_timer_abcd[choose_abcde]=2;
                //	 }
                //	 else work_timer_abcd[choose_abcde]=0;

                work_timer_abcd[choose_abcde] = 0;
                work_timer[choose_abcde] = 0;
                count_5s[choose_abcde] = 0;
            }
            else if((b_key_down) || (b_key_long_down))
            {
                if(b_key_down)
                {
                    if(abcd_lu[choose_abcde] > 0)
                    {
                        abcd_lu[choose_abcde]--;
                    }
                    else
                    {
                        abcd_lu[choose_abcde] = 9;
                    }
                    s_beep = B_buer;
                }
                else if(b_key_long_down)
                {
                    if(abcd_lu[choose_abcde] > 0)
                    {
                        abcd_lu[choose_abcde]--;
                    }
                    else
                    {
                        abcd_lu[choose_abcde] = 0;
                    }
                }

                if(work_1m[choose_abcde] >= 60)
                {
                    count_5s[choose_abcde] = 5;
                    work_timer_abcd[choose_abcde] = 2;
                }
            }

            if(abcd_lu[choose_abcde] <= 2)
            {
                delay_work1[choose_abcde] = 21600;    //360*60
            }
            else if(abcd_lu[choose_abcde] <= 4)
            {
                delay_work1[choose_abcde] = 18000;    //300*60
            }
            else if(abcd_lu[choose_abcde] == 5)
            {
                delay_work1[choose_abcde] = 14400;    //240*60;
            }
            else if(abcd_lu[choose_abcde] <= 9)
            {
                delay_work1[choose_abcde] = 3600;    //60*60
            }
        }
        b_key_up = 0;
        b_key_down = 0;
        b_key_long_up = 0;
        b_key_long_down = 0;
        delay_10s = 10;
        fick_flag = 1;
        r_fick1s = 0;
    }
}
//=====================================================//
//*函数名称： void key_updown(void)
//*功能描述： 扫描按键功能
//*参	   数：无
//*返 回 值：无
//=====================================================//
void work_off(void)
{
    uchar i;
    if(work_state == 1)
    {
        for(i = 0; i < 4; i++)
        {
            work_timer[i] = 0;
            abcd_lu[i] = 0;
            count_5s[i] = 0;
            b_PreHeat[i] = 0;
            delay_work1[i] = 0;
            timing[i] = 0;
            b_timing[i] = 0;
            b_high[i] = 0;
            r_high[i] = 0;
            r_ting1s[i] = 0;
            dot[i] = 0xff;
        }
        r_ting1s[4] = 0;
        bul_state = 0;
        b_timing[4] = 0;
        timing[4] = 0;
        b_all_ONOFF = 0;
        b_J1_ONOFF = 0;
        b_J2_ONOFF = 0;
        b_J3_ONOFF = 0;
        b_J4_ONOFF = 0;
        b_J5_ONOFF = 0;
        J1_OFF;
        J2_OFF;
        J4_OFF;
        J3_OFF;
        Jall_OFF ;
        key_Count = 10;
        key_long_down = 0;
        key_long_up = 0;
        b_timer = 0;
        delay_10s = 0;

    }
}
//=====================================================//
//*函数名称： void key_updown(void)
//*功能描述： 扫描按键功能
//*参	   数：无
//*返 回 值：无
//=====================================================//
void check_function(void)
{
    //NTC ckeck
    ad_buer = ADC_Obtain(6);
    if(ad_buer >= NTC_OPEN)
    {
        error_state = 2;
        work_state = 1;
    }
    else if(ad_buer <= NTC_SHORT)
    {
        error_state = 1;
        work_state = 1;
    }
    else if((ad_buer <= NTC_HIGH) && (ad_buer > NTC_SHORT)) //105度
    {
        if(work_state == 2)
        {
            if(r_error3_10s == 0)
            {
                r_error3_10s = 10;
                error_state = 3;
                work_state = 1;
            }
        }
    }
    else
    {
        if((error_state == 1) || (error_state == 2))
        {
            error_state = 0;
            PWM3_Set(0, 4000, 1500);
        }
    }
}
