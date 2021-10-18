#include    "IO_SET.h"
#include    "eeprom.h"

void Keypress_Response(void)
{
    if(SCAN_CYCLEF)
    {
        GET_KEY_BITMAP();
        if((DATA_BUF[1]) || (DATA_BUF[2]) || (DATA_BUF[0])) // 有键按下
        {

            if(!b_key_dowm_up)
            {
                if(beep_30s > 0)
                {
                    beep_30s = 0;
                    beep_off;
                    s_beep_beep = 0;

                    if(timing[0] == 0)
                    {
                        b_timing[0] = 0;
                    }
                    if(timing[1] == 0)
                    {
                        b_timing[1] = 0;
                    }
                    if(timing[2] == 0)
                    {
                        b_timing[2] = 0;
                    }
                    if(timing[4] == 0)
                    {
                        b_timing[4] = 0;
                    }
                    if(timing[5] == 0)
                    {
                        b_timing[5] = 0;
                    }

                    if((abcd_lu[0] == 0) && (abcd_lu[1] == 0) && (abcd_lu[2] == 0) && (abcd_lu[3] == 0) && (abcd_lu[4] == 0))
                    {
                        delay_open10s = 20;
                    }
                }
                //	else if(r_ban_hao>0){r_ban_hao=0;}
                else
                {
                    b_key_dowm_up = 1;
                    if(r_ban_hao > 0)
                    {
                        r_ban_hao = 0;
                    }
                    else
                    {
                        if(loog_key10s == 0)
                        {
                            loog_key10s = 10;
                        }


                        if(!b_lock)
                        {
                            if(DATA_BUF[0] == 0x40)
                            {
                                key_value = OFF_ON;
                            }
                            else if(DATA_BUF[0] == 0x80)
                            {
                                key_value = LOCK;
                            }
                            else if(DATA_BUF[1] == 0x01)
                            {
                                key_value = TIMER;
                            }
                            else if(DATA_BUF[1] == 0x02)
                            {
                                key_value = UP;
                            }
                            else if(DATA_BUF[1] == 0x04)
                            {
                                key_value = DOWN;
                            }
                            else if(DATA_BUF[1] == 0x06)
                            {
                                key_value = DOWN_UP;
                            }
                            else if(DATA_BUF[1] == 0x08)
                            {
                                key_value = STOP;
                            }
                            else if(DATA_BUF[1] == 0x20)
                            {
                                key_value = DOU_ONE;
                            }
                            else if(DATA_BUF[1] == 0x40)
                            {
                                key_value = RF_ONOFF;
                            }

                            else if(DATA_BUF[1] == 0x80)
                            {
                                key_value = A_BU;
                            }
                            else if(DATA_BUF[2] == 0x01)
                            {
                                key_value = E_BU;
                            }
                            else if(DATA_BUF[2] == 0x02)
                            {
                                key_value = D_BU;
                            }
                            else if(DATA_BUF[2] == 0x04)
                            {
                                key_value = B_BU;
                            }
                            else if(DATA_BUF[2] == 0x08)
                            {
                                key_value = C_BU;
                            }
                            else if(DATA_BUF[2] == 0x0c)
                            {
                                key_value = p_BU;
                            }
                        }
                        else
                        {
                            if(DATA_BUF[0] == 0x40)
                            {
                                key_value = OFF_ON;
                            }
                            else if(DATA_BUF[0] == 0x80)
                            {
                                key_value = LOCK;
                            }
                            r_lock_5s = 5;

                        }
                    }
                }
            }
        }
        else                 //松开键
        {
            if(b_key_dowm_up)
            {
                if(loog_key10s > 0)
                {
                    loog_key10s = 0;
                }
                if(b_error2)
                {
                    b_error2 = 0;
                    beep_off;
                }
                b_key_dowm_up = 0;
                key_long_onoff = 0;
                if(s_beep > 0)
                {
                    s_beep = 0;
                    beep_off;
                }
                r_lock = 0;
                delay_3s = 0;
                key_long_down = 0;
                key_long_up = 0;
                count_banhao = 0;
                if(work_state)
                {
                    delay_open10s = 20;
                }
            }
        }
    }

    if(key_value != 0)
    {
        if(key_value == OFF_ON)
        {
            if(work_state == 1)
            {
                if(!b_lock)
                {
                    key_long_onoff = 300;
                }
                s_beep_off = B_buer1;
            }
            else
            {
                work_state = 1;
                s_beep_off = B_buer1;
            }
        }
        else if(key_value == DOWN)
        {
            if(work_state == 1)
            {
                if(b_poweronoff)
                {
                    if(power_state != 3)
                    {
                        power_state = 1;
                        s_beep = B_buer;
                    }
                }
                else
                {
                    if((delay_10s > 0) || (b_timer))
                    {
                        key_long_down = 50;
                        b_key_down = 1;
                    }
                }
            }
        }
        else if(key_value == UP)
        {
            if(work_state == 1)
            {
                if(b_poweronoff)
                {
                    if(power_state == 3)
                    {
                        if(b_onoff)
                        {
                            b_onoff = 0;
                        }
                        else
                        {
                            b_onoff = 1;
                        }
                        write_str(0x50, 0x02);
                        s_beep = B_buer;
                    }
                    else
                    {
                        power_state = 2;
                        s_beep = B_buer;
                    }
                }
                else
                {
                    if((delay_10s > 0) || (b_timer))
                    {
                        key_long_up = 50;
                        b_key_up = 1;
                    }
                }
            }
        }
        else if(key_value == A_BU)
        {
            if(work_state == 1)
            {
                if(abcd_lu[0] > 0)
                {
                    all_power = all_power - 120;
                }

                if((all_power <= 240) || (!b_onoff))
                {
                    s_beep = B_buer;
                    if((choose_abcde == 0) && (delay_10s > 0))
                    {
                        delay_10s = 0;
                    }
                    else
                    {
                        pwm_duty[0] = 0;
                        pwm_duty[1] = 30;
                        pwm_duty[2] = 30;
                        pwm_duty[3] = 30;
                        pwm_duty[4] = 30;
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
            if(work_state == 1)
            {
                if(abcd_lu[1] > 0)
                {
                    if(!b_b_on)
                    {
                        all_power = all_power - 200;
                    }
                    else
                    {
                        all_power = all_power - 100;
                    }
                }

                if((all_power <= 160) || (all_power <= 260) || (!b_onoff))
                {
                    if(b_onoff)
                    {
                        if((all_power + 200) <= 360)
                        {
                            if(abcd_lu[1] == 0)
                            {
                                b_b_on = 0;
                            }
                            b_ac_on = 1;
                        }
                        else if((all_power + 100) <= 360)
                        {
                            if(abcd_lu[1] == 0)
                            {
                                b_b_on = 1;
                            }
                            b_ac_on = 0;
                        }
                    }

                    s_beep = B_buer;
                    if((choose_abcde == 1) && (delay_10s > 0))
                    {
                        delay_10s = 0;
                    }
                    else
                    {
                        pwm_duty[0] = 30;
                        pwm_duty[1] = 0;
                        pwm_duty[2] = 30;
                        pwm_duty[3] = 30;
                        pwm_duty[4] = 30;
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
            if(work_state == 1)
            {
                if(abcd_lu[2] > 0)
                {
                    all_power = all_power - 120;
                }
                if((all_power <= 240) || (!b_onoff))
                {
                    s_beep = B_buer;
                    if((choose_abcde == 2) && (delay_10s > 0))
                    {
                        delay_10s = 0;
                    }
                    else
                    {
                        pwm_duty[0] = 30;
                        pwm_duty[1] = 30;
                        pwm_duty[2] = 00;
                        pwm_duty[3] = 30;
                        pwm_duty[4] = 30;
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
            if(work_state == 1)
            {
                if(abcd_lu[3] > 0)
                {
                    all_power = all_power - 180;
                }
                if((all_power <= 180) || (!b_onoff))
                {
                    s_beep = B_buer;
                    if((choose_abcde == 3) && (delay_10s > 0))
                    {
                        delay_10s = 0;
                    }
                    else
                    {
                        pwm_duty[0] = 30;
                        pwm_duty[1] = 30;
                        pwm_duty[2] = 30;
                        pwm_duty[3] = 0;
                        pwm_duty[4] = 30;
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
        else if(key_value == E_BU)
        {
            if(work_state == 1)
            {
                if(abcd_lu[4] > 0)
                {
                    if(b_e_on == 0)
                    {
                        all_power = all_power - 270;
                    }
                    else if(b_e_on == 1)
                    {
                        all_power = all_power - 175;
                    }
                    else if(b_e_on == 2)
                    {
                        all_power = all_power - 95;
                    }
                }

                if((all_power <= 265) || (all_power <= 185) || (all_power <= 90) || (!b_onoff))
                {
                    if(b_onoff)
                    {
                        if((all_power + 270) <= 360)
                        {
                            if(abcd_lu[4] == 0)
                            {
                                b_e_on = 0;
                            }
                            b_e_on_choose = 0;
                        }
                        else if((all_power + 175) <= 360)
                        {
                            if(abcd_lu[4] == 0)
                            {
                                b_e_on = 1;
                            }
                            b_e_on_choose = 1;
                        }
                        else if((all_power + 95) <= 360)
                        {
                            if(abcd_lu[4] == 0)
                            {
                                b_e_on = 2;
                            }
                            b_e_on_choose = 2;
                        }
                    }
                    s_beep = B_buer;
                    if((choose_abcde == 4) && (delay_10s > 0))
                    {
                        delay_10s = 0;
                    }
                    else
                    {
                        pwm_duty[0] = 30;
                        pwm_duty[1] = 30;
                        pwm_duty[2] = 30;
                        pwm_duty[3] = 30;
                        pwm_duty[4] = 0;
                        delay_10s = 10;
                        choose_abcde = 4;
                    }

                    if(b_timer)
                    {
                        b_timer = 0;
                        b_ting_ok = 1;
                    }
                }
            }
        }
        else if(key_value == TIMER)
        {
            if(work_state == 1)
            {
                if(abcd_lu[choose_abcde] > 0)
                {
                    if(delay_10s == 0)
                    {
                        delay_10s = 10;
                        choose_abcde = 5;
                        if(timing[choose_abcde] == 0)
                        {
                            timing[choose_abcde] = 10;
                        }
                        b_timer = 1;
                    }
                    else
                    {
                        if(choose_abcde == 5)
                        {
                            delay_10s = 0;
                            b_timer = 0;
                        }
                        else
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
                        }
                    }
                    s_beep = B_buer;
                }
            }
        }
        else if(key_value == STOP)
        {
            if(work_state == 1)
            {
                work_state = 2;
                s_beep = B_buer;
            }
            else if(work_state == 2)
            {
                work_state = 1;
                s_beep = B_buer;
            }

        }
        else if(key_value == LOCK)
        {
            r_lock = 3;
        }
        else if(key_value == DOU_ONE)
        {
            if(work_state == 1)
            {
                if(delay_10s > 0)
                {
                    delay_10s = 10;
                    if((abcd_lu[1] > 0) || (abcd_lu[4] > 0))
                    {
                        if(b_onoff)
                        {
                            if(choose_abcde == 1)
                            {
                                if(b_ac_on)
                                {
                                    if(b_b_on)
                                    {
                                        b_b_on = 0;
                                    }
                                    else
                                    {
                                        b_b_on = 1;
                                    }
                                    s_beep = B_buer;
                                }
                                else
                                {
                                    b_b_on = 1;
                                }
                                r_fick_2s_b = 110;
                            }
                            else if(choose_abcde == 4)
                            {
                                if(b_e_on_choose == 0)
                                {
                                    if(!b_flag)
                                    {
                                        if(b_e_on < 2)
                                        {
                                            b_e_on++;
                                            if(b_e_on == 2)
                                            {
                                                b_flag = 1;
                                            }
                                        }
                                        else
                                        {
                                            b_flag = 1;
                                        }
                                    }
                                    else
                                    {
                                        if(b_e_on > 0)
                                        {
                                            b_e_on--;
                                            if(b_e_on == 0)
                                            {
                                                b_flag = 0;
                                            }
                                        }
                                        else
                                        {
                                            b_flag = 0;
                                        }

                                    }
                                    s_beep = B_buer;
                                }
                                else if(b_e_on_choose == 1)
                                {
                                    if(b_e_on == 1)
                                    {
                                        b_e_on = 2;
                                    }
                                    else
                                    {
                                        b_e_on = 1;
                                    }
                                    s_beep = B_buer;
                                }
                                else if(b_e_on_choose == 2)
                                {
                                    b_e_on = 2;
                                }
                                r_fick_2s_e = 110;
                            }
                        }
                        else
                        {
                            s_beep = B_buer;
                            if(choose_abcde == 1)
                            {
                                if(b_b_on)
                                {
                                    b_b_on = 0;
                                }
                                else
                                {
                                    b_b_on = 1;
                                }
                                r_fick_2s_b = 110;
                            }
                            else if(choose_abcde == 4)
                            {
                                if(!b_flag)
                                {
                                    if(b_e_on < 2)
                                    {
                                        b_e_on++;
                                        if(b_e_on == 2)
                                        {
                                            b_flag = 1;
                                        }
                                    }
                                    else
                                    {
                                        b_flag = 1;
                                    }
                                }
                                else
                                {
                                    if(b_e_on > 0)
                                    {
                                        b_e_on--;
                                        if(b_e_on == 0)
                                        {
                                            b_flag = 0;
                                        }
                                    }
                                    else
                                    {
                                        b_flag = 0;
                                    }

                                }
                                r_fick_2s_e = 110;
                            }
                        }

                    }
                }
            }
        }
        else if(key_value == DOWN_UP)
        {
            if(work_state == 1)
            {
                if(b_poweronoff)
                {
                    if(b_poweropen)
                    {
                        b_poweropen = 0;
                        b_poweronoff = 0;

                        if(b_onoff)
                        {
                            write_str(0x50, 0x01);
                        }
                        else
                        {
                            write_str(0x50, 0x02);
                        }
                        power_state = 0;
                    }
                    else
                    {
                        b_poweropen = 1;
                        b_onoff = 1;
                        power_state = 3;
                    }
                    s_beep = B_buer;
                }
            }
            else
            {
                count_banhao = 3;
            }
        }
        else if(key_value == p_BU)
        {
            if(work_state == 1)
            {
                if((delay_10s == 0) && ((abcd_lu[0] == 0) && (abcd_lu[1] == 0) && (abcd_lu[2] == 0) && (abcd_lu[3] == 0) && (abcd_lu[4] == 0)))
                {
                    delay_3s = 5;
                }
            }
        }
        key_value = 0;
    }
}
void Function_scanning(void)
{
    u8 i;
    switch(work_state)
    {
        case 0:
            if(open_1s > 2)
            {
                open_1s--;
                beep_on;
                for(i = 0; i < 7; i++)
                {
                    led[i] = 19;
                }
            }
            else if(open_1s > 0)
            {
                open_1s--;
                beep_off;
            }
            else
            {
                //	    		LE3=1;
                if((b_error1) || (b_error2) || (r_error3_10s > 0) || (b_error4) || (b_error5))
                {
                    r_fick_error++;
                    if(r_fick_error < 50)
                    {
                        led[0] = 18;
                        led[1] = 18;
                        led[2] = 18;
                        led[3] = 18;
                        led[4] = 18;
                        beep_off;
                    }
                    else if(r_fick_error <= 100)
                    {
                        if(r_fick_error == 100)
                        {
                            r_fick_error = 0;
                        }
                        beep_on;
                        if(b_error1)
                        {
                            led[0] = 0;
                            led[1] = 14;
                            led[2] = 15;
                            led[3] = 1;
                            led[4] = 18;
                        }
                        else if(b_error2)
                        {
                            led[0] = 0;
                            led[1] = 14;
                            led[2] = 15;
                            led[3] = 3;
                            led[4] = 18;
                        }
                        else if(r_error3_10s > 0)
                        {
                            led[0] = 2;
                            led[1] = 14;
                            led[2] = 15;
                            led[3] = 1;
                            led[4] = 18;
                        }
                        else if(b_error4)
                        {
                            led[0] = 0;
                            led[1] = 14;
                            led[2] = 15;
                            led[3] = 2;
                            led[4] = 18;
                        }
                        else if(b_error5)
                        {
                            led[0] = 2;
                            led[1] = 14;
                            led[2] = 15;
                            led[3] = 2;
                            led[4] = 18;
                        }
                    }
                }
                else
                {
                    for(i = 0; i < 5; i++)
                    {
                        if(delay_h[i] > 0)
                        {
                            led[i] = 10;
                        }
                        else
                        {
                            led[i] = 18;
                        }
                        abcd_lu[i] = 0;
                        delay_work1[i] = 0;
                        timing[i] = 0;
                        dot[i] = 0xff;
                        b_timing[i] = 0;
                        abcde_power[i] = 0;
                    }
                }
                /*
                led[0]=ad_buer/1000;
                led[1]=ad_buer/1000%100;
                led[2]=ad_buer/100%10;
                led[3]=ad_buer%10;
                */
                if(r_lock_5s > 0)
                {
//						r_lock_5s--;
                    led[5] = 11;
                    led[6] = 12;
                }
                else
                {
                    if(r_ban_hao > 0)
                    {
                        r_ban_hao--;
                        if(b_fick1s)
                        {
                            led[5] = 8;
                            led[6] = 9;
                        }
                        else
                        {
                            led[5] = 0;
                            led[6] = 1;
                        }
                    }
                    else
                    {
                        led[5] = 18;
                        led[6] = 18;
                    }
                }


            }
            b_poweronoff = 0;
            all_power = 0;
            all_power1 = 0;
            timing[5] = 0;
            b_timing[5] = 0;
            delay_open10s = 0;
            b_timer = 0;
            delay_10s = 0;
            b_all_ONOFF = 0;
            b_J1_ONOFF = 0;
            b_J2_ONOFF = 0;
            b_J3_ONOFF = 0;
            b_J4_ONOFF = 0;
            b_J5_ONOFF = 0;
            b_e_on = 0;
            b_b_on = 0;

            J1_OFF;
            J2_OFF;
            J3_OFF;
            J5_OFF;
            J6_OFF;
            J7_OFF;
            J8_OFF;
            break;
        case 1:
            LE3 = 0;
            b_all_ONOFF = 1;
            open_1s = 0;

            if(b_poweronoff)
            {
                if(power_state == 0)
                {
                    led[0] = 16;
                    led[3] = 5;
                    led[5] = 18;
                    led[6] = 18;
                }
                else if(power_state == 1)
                {
                    led[0] = 16;
                    led[3] = 5;
                    led[5] = 14;
                    led[6] = 18;
                }
                else if(power_state == 2)
                {
                    led[0] = 16;
                    led[3] = 5;
                    led[5] = 14;
                    led[6] = 17;
                }
                else if(power_state == 3)
                {
                    if(b_onoff)
                    {
                        led[0] = 16;
                        led[3] = 5;
                        led[5] = 3;
                        led[6] = 6;
                    }
                    else
                    {
                        led[0] = 16;
                        led[3] = 5;
                        led[5] = 8;
                        led[6] = 9;
                    }
                }
            }
            else
            {

                for(i = 0; i < 6; i++)
                {
                    if(i < 5)
                    {

                        if(delay_h[i] > 0)
                        {
                            if(abcd_lu[i] > 0)
                            {
                                if(i == 1)
                                {
                                    r_fick_2s_b++;
                                    if(r_fick_2s_b <= 100)
                                    {
                                        led[i] = abcd_lu[i];
                                    }
                                    else if(r_fick_2s_b <= 200)
                                    {
                                        if(r_fick_2s_b == 200)
                                        {
                                            r_fick_2s_b = 0;
                                        }
                                        if(!b_b_on)
                                        {
                                            led[i] = 21;
                                        }
                                        else
                                        {
                                            led[i] = 20;
                                        }
                                    }
                                }
                                else if(i == 4)
                                {
                                    r_fick_2s_e++;
                                    if(r_fick_2s_e <= 100)
                                    {
                                        led[i] = abcd_lu[i];
                                    }
                                    else if(r_fick_2s_e <= 200)
                                    {
                                        if(r_fick_2s_e == 200)
                                        {
                                            r_fick_2s_e = 0;
                                        }
                                        if(b_e_on == 0)
                                        {
                                            led[i] = 22;
                                        }
                                        else if(b_e_on == 1)
                                        {
                                            led[i] = 21;
                                        }
                                        else if(b_e_on == 2)
                                        {
                                            led[i] = 20;
                                        }

                                    }
                                }
                                else
                                {
                                    led[i] = abcd_lu[i];
                                }
                            }
                            else
                            {
                                if(b_fick1s)
                                {
                                    led[i] = 0;
                                }
                                else
                                {
                                    led[i] = 10;
                                }
                            }

                        }
                        else
                        {
                            if(abcd_lu[i] > 0)
                            {
                                if(i == 1)
                                {
                                    r_fick_2s_b++;
                                    if(r_fick_2s_b <= 100)
                                    {
                                        led[i] = abcd_lu[i];
                                    }
                                    else if(r_fick_2s_b <= 200)
                                    {
                                        if(r_fick_2s_b == 200)
                                        {
                                            r_fick_2s_b = 0;
                                        }
                                        if(!b_b_on)
                                        {
                                            led[i] = 21;
                                        }
                                        else
                                        {
                                            led[i] = 20;
                                        }
                                    }
                                }
                                else if(i == 4)
                                {
                                    r_fick_2s_e++;
                                    if(r_fick_2s_e <= 100)
                                    {
                                        led[i] = abcd_lu[i];
                                    }
                                    else if(r_fick_2s_e <= 200)
                                    {
                                        if(r_fick_2s_e == 200)
                                        {
                                            r_fick_2s_e = 0;
                                        }
                                        if(b_e_on == 0)
                                        {
                                            led[i] = 22;
                                        }
                                        else if(b_e_on == 1)
                                        {
                                            led[i] = 21;
                                        }
                                        else if(b_e_on == 2)
                                        {
                                            led[i] = 20;
                                        }

                                    }
                                }
                                else
                                {
                                    led[i] = abcd_lu[i];
                                }
                            }
                            else
                            {
                                led[i] = 0;
                            }
                        }
                    }

                    if(delay_10s > 0)
                    {
                        if(r_lock_5s > 0)
                        {
//								r_lock_5s--;
                            led[5] = 11;
                            led[6] = 12;
                        }
                        else
                        {
                            if(b_timer)
                            {

                                if(i == choose_abcde)
                                {
                                    if(b_fick1s)
                                    {
                                        led[5] = timing[choose_abcde] / 10;
                                        led[6] = timing[choose_abcde] % 10;
                                        if(i < 5)
                                        {
                                            dot[choose_abcde] = 0xef;
                                        }

                                    }
                                    else
                                    {
                                        led[5] = 18;
                                        led[6] = 18;
                                        if(i < 5)
                                        {
                                            dot[choose_abcde] = 0xff;
                                        }
                                    }
                                }
                                else
                                {
                                    if(i < 5)
                                    {
                                        if(timing[i] > 0)
                                        {
                                            dot[i] = 0xef;
                                        }
                                        else
                                        {
                                            dot[i] = 0xff;
                                        }
                                    }
                                }
                            }
                            else
                            {
                                led[5] = 18;
                                led[6] = 18;
                            }
                        }
                    }

                }
                if(b_ting_ok)
                {
                    b_ting_ok = 0;
                    for(i = 0; i < 6; i++)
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
                    if(r_lock_5s > 0)
                    {
//								r_lock_5s--;
                        led[5] = 11;
                        led[6] = 12;
                    }
                    else
                    {
                        if((timing[5] > 0) || (b_timing[5] == 1))
                        {
                            if(timing[5] > 0)
                            {
                                led[5] = timing[5] / 10;
                                led[6] = timing[5] % 10;
                            }
                            else
                            {
                                if(b_fick1s)
                                {
                                    led[5] = 0;
                                    led[6] = 0;
                                }
                                else
                                {
                                    led[5] = 18;
                                    led[6] = 18;
                                }
                            }

                            if(timing[0] > 0)
                            {
                                dot[0] = 0xef;
                            }
                            else
                            {
                                dot[0] = 0xff;
                            }

                            if(timing[1] > 0)
                            {
                                dot[1] = 0xef;
                            }
                            else
                            {
                                dot[1] = 0xff;
                            }

                            if(timing[2] > 0)
                            {
                                dot[2] = 0xef;
                            }
                            else
                            {
                                dot[2] = 0xff;
                            }

                            if(timing[3] > 0)
                            {
                                dot[3] = 0xef;
                            }
                            else
                            {
                                dot[3] = 0xff;
                            }

                            if(timing[4] > 0)
                            {
                                dot[4] = 0xef;
                            }
                            else
                            {
                                dot[4] = 0xff;
                            }
                        }
                        else
                        {

                            if((timing[0] > 0) || (b_timing[0] == 1))
                            {
                                if(timing[0] > 0)
                                {
                                    led[5] = timing[0] / 10;
                                    led[6] = timing[0] % 10;
                                    if(b_fick1s)
                                    {
                                        dot[0] = 0xef;
                                    }
                                    else
                                    {
                                        dot[0] = 0xff;
                                    }
                                }
                                else
                                {
                                    if(b_fick1s)
                                    {
                                        led[5] = 0;
                                        led[6] = 0;
                                        dot[0] = 0xef;
                                    }
                                    else
                                    {
                                        led[5] = 18;
                                        led[6] = 18;
                                        dot[0] = 0xff;
                                    }
                                }


                                if(timing[1] > 0)
                                {
                                    dot[1] = 0xef;
                                }
                                else
                                {
                                    dot[1] = 0xff;
                                }

                                if(timing[2] > 0)
                                {
                                    dot[2] = 0xef;
                                }
                                else
                                {
                                    dot[2] = 0xff;
                                }

                                if(timing[3] > 0)
                                {
                                    dot[3] = 0xef;
                                }
                                else
                                {
                                    dot[3] = 0xff;
                                }

                                if(timing[4] > 0)
                                {
                                    dot[4] = 0xef;
                                }
                                else
                                {
                                    dot[4] = 0xff;
                                }
                            }
                            else
                            {
                                dot[0] = 0xff;

                                if((timing[1] > 0) || (b_timing[1] == 1))
                                {
                                    if(timing[1] > 0)
                                    {
                                        led[5] = timing[1] / 10;
                                        led[6] = timing[1] % 10;
                                        if(b_fick1s)
                                        {
                                            dot[1] = 0xef;
                                        }
                                        else
                                        {
                                            dot[1] = 0xff;
                                        }
                                    }
                                    else
                                    {
                                        if(b_fick1s)
                                        {
                                            led[5] = 0;
                                            led[6] = 0;
                                            dot[1] = 0xef;
                                        }
                                        else
                                        {
                                            led[5] = 18;
                                            led[6] = 18;
                                            dot[1] = 0xff;
                                        }
                                    }


                                    if(timing[2] > 0)
                                    {
                                        dot[2] = 0xef;
                                    }
                                    else
                                    {
                                        dot[2] = 0xff;
                                    }

                                    if(timing[3] > 0)
                                    {
                                        dot[3] = 0xef;
                                    }
                                    else
                                    {
                                        dot[3] = 0xff;
                                    }

                                    if(timing[4] > 0)
                                    {
                                        dot[4] = 0xef;
                                    }
                                    else
                                    {
                                        dot[4] = 0xff;
                                    }
                                }
                                else
                                {

                                    dot[0] = 0xff;
                                    dot[1] = 0xff;

                                    if((timing[2] > 0) || (b_timing[2] == 1))
                                    {
                                        if(timing[2] > 0)
                                        {
                                            led[5] = timing[2] / 10;
                                            led[6] = timing[2] % 10;
                                            if(b_fick1s)
                                            {
                                                dot[2] = 0xef;
                                            }
                                            else
                                            {
                                                dot[2] = 0xff;
                                            }
                                        }
                                        else
                                        {
                                            if(b_fick1s)
                                            {
                                                led[5] = 0;
                                                led[6] = 0;
                                                dot[2] = 0xef;
                                            }
                                            else
                                            {
                                                led[5] = 18;
                                                led[6] = 18;
                                                dot[2] = 0xff;
                                            }
                                        }

                                        if(timing[3] > 0)
                                        {
                                            dot[3] = 0xef;
                                        }
                                        else
                                        {
                                            dot[3] = 0xff;
                                        }

                                        if(timing[4] > 0)
                                        {
                                            dot[4] = 0xef;
                                        }
                                        else
                                        {
                                            dot[4] = 0xff;
                                        }
                                    }
                                    else
                                    {

                                        dot[0] = 0xff;
                                        dot[1] = 0xff;
                                        dot[2] = 0xff;
                                        if((timing[3] > 0) || (b_timing[3] == 1))
                                        {
                                            if(timing[3] > 0)
                                            {
                                                led[5] = timing[3] / 10;
                                                led[6] = timing[3] % 10;
                                                if(b_fick1s)
                                                {
                                                    dot[3] = 0xef;
                                                }
                                                else
                                                {
                                                    dot[3] = 0xff;
                                                }
                                            }
                                            else
                                            {
                                                if(b_fick1s)
                                                {
                                                    led[5] = 0;
                                                    led[6] = 0;
                                                    dot[3] = 0xef;
                                                }
                                                else
                                                {
                                                    led[5] = 18;
                                                    led[6] = 18;
                                                    dot[3] = 0xff;
                                                }
                                            }

                                            if(timing[4] > 0)
                                            {
                                                dot[4] = 0xef;
                                            }
                                            else
                                            {
                                                dot[4] = 0xff;
                                            }
                                        }
                                        else
                                        {
                                            dot[0] = 0xff;
                                            dot[1] = 0xff;
                                            dot[2] = 0xff;
                                            dot[3] = 0xff;
                                            if((timing[4] > 0) || (b_timing[4] == 1))
                                            {
                                                if(timing[4] > 0)
                                                {
                                                    led[5] = timing[4] / 10;
                                                    led[6] = timing[4] % 10;
                                                    if(b_fick1s)
                                                    {
                                                        dot[4] = 0xef;
                                                    }
                                                    else
                                                    {
                                                        dot[4] = 0xff;
                                                    }
                                                }
                                                else
                                                {
                                                    if(b_fick1s)
                                                    {
                                                        led[5] = 0;
                                                        led[6] = 0;
                                                        dot[4] = 0xef;
                                                    }
                                                    else
                                                    {
                                                        led[5] = 18;
                                                        led[6] = 18;
                                                        dot[4] = 0xff;
                                                    }
                                                }

                                            }
                                            else
                                            {
                                                led[5] = 18;
                                                led[6] = 18;
                                                dot[0] = 0xff;
                                                dot[1] = 0xff;
                                                dot[2] = 0xff;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            break;
        case 2:
            led[0] = 21;
            led[1] = 21;
            led[2] = 21;
            led[3] = 21;
            led[4] = 21;
            led[5] = 21;
            led[6] = 21;
            dot[0] = 0xff;
            dot[1] = 0xff;
            dot[2] = 0xff;
            dot[3] = 0xff;
            dot[4] = 0xff;
            b_ting_ok = 1;

            J1_OFF;
            J2_OFF;
            J3_OFF;
            J4_OFF;
            J5_OFF;
            J6_OFF;
            J7_OFF;
            J8_OFF;
            Jall_OFF;
            break;
        default:
            break;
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
                if(timing[choose_abcde > 0])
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
                if(timing[choose_abcde > 0])
                {
                    r_ting1s[choose_abcde] = 0;
                }
            }

        }
        else
        {
            b_auto_colse = 1;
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
                if(choose_abcde == 1)
                {
                    r_fick_2s_b = 0;
                }
                if(choose_abcde == 4)
                {
                    r_fick_2s_e = 0;
                }

                b_PreHeat[choose_abcde] = 0;
                work_timer[choose_abcde] = 0;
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
                    if(abcd_lu[choose_abcde]	> 0)
                    {
                        abcd_lu[choose_abcde]--;
                    }
                    else
                    {
                        abcd_lu[choose_abcde] = 0;
                    }
                }
                if(choose_abcde == 1)
                {
                    r_fick_2s_b = 0;
                }
                if(choose_abcde == 4)
                {
                    r_fick_2s_e = 0;
                }

                if(abcd_lu[choose_abcde] < 9)
                {
                    count_5s[choose_abcde] = 5;
                    if(b_PreHeat[choose_abcde])
                    {
                        work_timer[choose_abcde] = down_aa_timer[choose_abcde];
                    }
                    else
                    {
                        work_timer[choose_abcde] = 0;
                    }
                }
            }
        }

        b_fick1s = 1;
        r_fick1s = 0;
        b_key_up = 0;
        b_key_down = 0;
        b_key_long_up = 0;
        b_key_long_down = 0;
        delay_10s = 10;
    }
}

//=====================================================//
//*函数名称： void key_updown(void)
//*功能描述： 扫描按键功能
//*参	   数：无
//*返 回 值：无
//=====================================================//
/*
void work_power(void)
{
	if(abcd_lu[0]>0)abcde_power[0]=120;
	else abcde_power[0]=0;

	if(abcd_lu[1]>0)
	{
		if(!b_b_on)abcde_power[1]=200;
		else  abcde_power[1]=100;
	}
	else abcde_power[1]=0;

	if(abcd_lu[2]>0)abcde_power[2]=120;
	else abcde_power[2]=0;
	if(abcd_lu[3]>0)abcde_power[3]=180;
	else abcde_power[3]=0;

	if(abcd_lu[4]>0)
	{

		if(b_e_on==0)e_power=270;
		else if(b_e_on==1)e_power=175;
		else if(b_e_on==2)e_power=95;
	}
	else e_power=0;

	all_power1=all_power1+abcde_power[0];
	all_power1=all_power1+abcde_power[1];
	all_power1=all_power1+abcde_power[2];
	all_power1=all_power1+abcde_power[3];
	all_power1=all_power1+e_power;
	all_power=all_power1;
	all_power1=0;
}
*/
