#include ".\CTK_Library\Config.h"


//uchar code up_aa_timer[10]=  {0,2, 4, 6, 8, 10,15,10,10,20};
//uchar code down_aa_timer[10]={0,64,64,53,52,52,55,40,28,30};
uint code PreHeat[11] = {0, 15, 15, 15, 20, 20, 20, 30, 30, 900, 1800};

uchar code down_a_timer[10] = {0, 62, 60, 47, 44, 42, 40, 30, 18, 10};
uchar code up_a_timer[10] =   {0, 2, 4, 6, 8, 10, 15, 10, 10, 15};



bit  b_J1_ONOFF = 0;
bit  b_J2_ONOFF = 0;
bit  b_J3_ONOFF = 0;
bit  b_J4_ONOFF = 0;
bit  b_J5_ONOFF = 0;
bit  b_all_ONOFF = 0;
bit  b_auto_colse = 0;

uchar xdata r_error3_10s = 0;
uchar xdata loog_key10s = 0;
uchar xdata beep_30s = 0;
uint xdata s_beep_beep = 0;
uint xdata s_beep_off = 0;
uchar xdata delay_auto_off = 0;
uchar xdata b_PreHeat[4] = 0;
uchar xdata b_high[4] = 0;
uint xdata r_high[4] = 0;
//uchar xdata PreHeat[3]=0;
uchar xdata count_5s[4] = 0;
uchar xdata work_1m[4] = 0;
uint xdata h_muber[4] = 0;
uint xdata delay_h[4] = 0;
uint xdata delay_work1[4] = 0;

uchar xdata r_fick1s = 0;
uchar xdata r_count1s = 0;
uchar xdata work_timer_abcd[4] = 0;


//const u8 down_9_timer[9]={0,15,15,15,20,20,20,30,30};
//const u8 up_9_timer[9]=  {0,15,15,15,20,20,20,30,30};
/**********************************************
*函数名称： void Work_Stste(void)
*功能描述：工作状态
*参	   数:
*返 回 值：
**********************************************/

void Work_Stste(void)
{
    if(work_state == 2)
    {
        /*
        	if((abcd_lu[0]==9)||(abcd_lu[1]==9)||(abcd_lu[2]==9)||(abcd_lu[3]==9))
        	{
        		b_high[0]=0;
        		b_high[1]=0;
        		b_high[2]=0;
        		b_high[3]=0;
        	}
        	 else
        	{
        		if(abcd_lu[0]==9)b_high[0]=1;
        		else b_high[0]=0;
        		if(abcd_lu[1]==9)b_high[1]=1;
        		else b_high[1]=0;
        		if(abcd_lu[2]==9)b_high[2]=1;
        		else b_high[2]=0;
        		if(abcd_lu[3]==9)b_high[3]=1;
        		else b_high[3]=0;
        	 }
        	  *

        	  /////////////////////A//////////////////////////////////////////
        	if((abcd_lu[0]==0)||(count_5s[0]>0))
        	{
        		b_J1_ONOFF=0;
        	}
        	else
        	{
        	   if((abcd_lu[0]==9)&&((r_high[0]<b_30mt)&&(b_high[0])))
        	   {
        	   	 work_timer[0]=0;
        	   	 b_J1_ONOFF=1;
        	   }
        	   else if(!b_PreHeat[0])
        	   {
        	   	 if(abcd_lu[0]==9)
        	   	 {
        		   	  if(work_timer[0]<=PreHeat[9]){b_J1_ONOFF=1;}
        		   	  else {b_PreHeat[0]=1;work_timer[0]=0;}
        	   	 }
        	   	 else
        	   	 {
        		   	  if(work_timer[0]<=PreHeat[abcd_lu[0]]){b_J1_ONOFF=1;}
        		   	  else {b_PreHeat[0]=1;work_timer[0]=0;}
        	   	 }
        	   }
        	   else
        	   {
        	       if(work_timer[0]<=down_aa_timer[abcd_lu[0]]){b_J1_ONOFF=0;}
        	       else if(work_timer[0]<=up_aa_timer[abcd_lu[0]]){b_J1_ONOFF=1;}
        	       else work_timer[0]=0;
        	   }
        	}
        	*/
        /////////////////////A//////////////////////////////////////////
        if((abcd_lu[0] == 0) || (count_5s[0] > 0))
        {
            b_J1_ONOFF = 0;
            work_timer[0] = 0;
            if(abcd_lu[0] == 0)
            {
                delay_work1[0] = 0;
            }
        }
        else
        {
            work_timer[0]++;
            if(work_timer_abcd[0] == 0) //预加热
            {
                b_J1_ONOFF = 1;
                if(work_timer[0] >= PreHeat[abcd_lu[0]])
                {
                    work_timer_abcd[0] = 1;
                    work_timer[0] = 0;
                }
            }
            else if(work_timer_abcd[0] == 1)
            {
                b_J1_ONOFF = 0;
                if(work_timer[0] >= down_a_timer[abcd_lu[0]])
                {
                    work_timer_abcd[0] = 2;
                    work_timer[0] = 0;
                }
            }
            else if(work_timer_abcd[0] == 2)
            {
                b_J1_ONOFF = 1;
                if(work_timer[0] >= up_a_timer[abcd_lu[0]])
                {
                    work_timer_abcd[0] = 1;
                    work_timer[0] = 0;
                }
            }
        }
        /////////////////////B//////////////////////////////////////////
        /*
        if((abcd_lu[1]==0)||(count_5s[1]>0))
        {
        	b_J2_ONOFF=0;
        }
        else
        {
           if((abcd_lu[1]==9)&&((r_high[1]<b_30mt)&&(b_high[1])))
           {
           	 work_timer[1]=0;
           	 b_J2_ONOFF=1;
           }
           else if(!b_PreHeat[1])
           {
           	   if(abcd_lu[1]==9)
           	   {
        		   	if(work_timer[1]<=PreHeat[10]){b_J2_ONOFF=1;}
        		   	else {b_PreHeat[1]=1;work_timer[1]=0;}
           	   }
           	   else
           	   {
        		   	if(work_timer[1]<=PreHeat[abcd_lu[1]]){b_J2_ONOFF=1;}
        		   	else {b_PreHeat[1]=1;work_timer[1]=0;}
           	   }
           }
           else
           {
               if(work_timer[1]<=down_aa_timer[abcd_lu[1]]){b_J2_ONOFF=0;}
               else if(work_timer[1]<=up_aa_timer[abcd_lu[1]]){b_J2_ONOFF=1;}
               else work_timer[1]=0;
        	}
        }
        */
        /////////////////////B//////////////////////////////////////////
        if((abcd_lu[1] == 0) || (count_5s[1] > 0))
        {
            b_J2_ONOFF = 0;
            work_timer[1] = 0;
            if(abcd_lu[1] == 0)
            {
                delay_work1[1] = 0;
            }
        }
        else
        {
            work_timer[1]++;
            if(work_timer_abcd[1] == 0) //预加热
            {
                b_J2_ONOFF = 1;
                if(abcd_lu[1] == 9)
                {
                    if(work_timer[1] >= PreHeat[abcd_lu[1]])
                    {
                        work_timer_abcd[1] = 1;
                        work_timer[1] = 0;
                    }
                }
                else
                {
                    if(work_timer[1] >= PreHeat[abcd_lu[1]])
                    {
                        work_timer_abcd[1] = 1;
                        work_timer[1] = 0;
                    }
                }
            }
            else if(work_timer_abcd[1] == 1)
            {
                b_J2_ONOFF = 0;
                if(work_timer[1] >= down_a_timer[abcd_lu[1]])
                {
                    work_timer_abcd[1] = 2;
                    work_timer[1] = 0;
                }
            }
            else if(work_timer_abcd[1] == 2)
            {
                b_J2_ONOFF = 1;
                if(work_timer[1] >= up_a_timer[abcd_lu[1]])
                {
                    work_timer_abcd[1] = 1;
                    work_timer[1] = 0;
                }
            }
        }
        /////////////////////C//////////////////////////////////////////
        /*
        if((abcd_lu[2]==0)||(count_5s[2]>0))
        {
        	b_J3_ONOFF=0;
        }
        else
        {
           if((abcd_lu[2]==9)&&((r_high[2]<b_30mt)&&(b_high[2])))
           {
           	 work_timer[2]=0;
           	 b_J3_ONOFF=1;
           }
           else if(!b_PreHeat[2])
           {
             if(abcd_lu[2]==9)
             {
        	   	if(work_timer[2]<=PreHeat[11]){b_J3_ONOFF=1;}
        	   	else {b_PreHeat[2]=1;work_timer[2]=0;}
             }
             else
             {
        	   	if(work_timer[2]<=PreHeat[abcd_lu[2]]){b_J3_ONOFF=1;}
        	   	else {b_PreHeat[2]=1;work_timer[2]=0;}
             }
           }
           else
           {
               if(work_timer[2]<=down_aa_timer[abcd_lu[2]]){b_J3_ONOFF=0;}
               else if(work_timer[2]<=up_aa_timer[abcd_lu[2]]){b_J3_ONOFF=1;}
               else work_timer[2]=0;
           }
        }
           */
        /////////////////////C//////////////////////////////////////////
        if((abcd_lu[2] == 0) || (count_5s[2] > 0))
        {
            b_J3_ONOFF = 0;
            work_timer[2] = 0;
            if(abcd_lu[2] == 0)
            {
                delay_work1[2] = 0;
            }
        }
        else
        {
            work_timer[2]++;
            if(work_timer_abcd[2] == 0) //预加热
            {
                b_J3_ONOFF = 1;
                if(work_timer[2] >= PreHeat[abcd_lu[2]])
                {
                    work_timer_abcd[2] = 1;
                    work_timer[2] = 0;
                }
            }
            else if(work_timer_abcd[2] == 1)
            {
                b_J3_ONOFF = 0;
                if(work_timer[2] >= down_a_timer[abcd_lu[2]])
                {
                    work_timer_abcd[2] = 2;
                    work_timer[2] = 0;
                }
            }
            else if(work_timer_abcd[2] == 2)
            {
                b_J3_ONOFF = 1;
                if(work_timer[2] >= up_a_timer[abcd_lu[2]])
                {
                    work_timer_abcd[2] = 1;
                    work_timer[2] = 0;
                }
            }
        }
        /*
        /////////////////////D//////////////////////////////////////////
        if((abcd_lu[3]==0)||(count_5s[3]>0))
        {
        	b_J4_ONOFF=0;
        }
        else
        {
           if((abcd_lu[3]==9)&&((r_high[3]<b_30mt)&&(b_high[3])))
           {
           	 work_timer[3]=0;
           	 b_J4_ONOFF=1;
           }
           else if(!b_PreHeat[3])
           {
             if(abcd_lu[3]==9)
             {
        	   	if(work_timer[3]<=PreHeat[11]){b_J4_ONOFF=1;}
        	   	else {b_PreHeat[3]=1;work_timer[3]=0;}
             }
             else
             {
        	   	if(work_timer[3]<=PreHeat[abcd_lu[3]]){b_J4_ONOFF=1;}
        	   	else {b_PreHeat[3]=1;work_timer[3]=0;}
             }
           }
           else
           {
               if(work_timer[3]<=down_aa_timer[abcd_lu[3]]){b_J4_ONOFF=0;}
               else if(work_timer[3]<=up_aa_timer[abcd_lu[3]]){b_J4_ONOFF=1;}
               else work_timer[3]=0;
           }
        }
        */
        /////////////////////D//////////////////////////////////////////
        if((abcd_lu[3] == 0) || (count_5s[3] > 0))
        {
            b_J4_ONOFF = 0;
            work_timer[3] = 0;
            if(abcd_lu[3] == 0)
            {
                delay_work1[3] = 0;
            }
        }
        else
        {
            work_timer[3]++;
            if(work_timer_abcd[3] == 0) //预加热
            {
                b_J4_ONOFF = 1;
                if(work_timer[3] >= PreHeat[abcd_lu[3]])
                {
                    work_timer_abcd[3] = 1;
                    work_timer[3] = 0;
                }
            }
            else if(work_timer_abcd[3] == 1)
            {
                b_J4_ONOFF = 0;
                if(work_timer[3] >= down_a_timer[abcd_lu[3]])
                {
                    work_timer_abcd[3] = 2;
                    work_timer[3] = 0;
                }
            }
            else if(work_timer_abcd[3] == 2)
            {
                b_J4_ONOFF = 1;
                if(work_timer[3] >= up_a_timer[abcd_lu[3]])
                {
                    work_timer_abcd[3] = 1;
                    work_timer[3] = 0;
                }
            }
        }
    }
}
/**********************************************
*函数名称： void close_work_timer(void)
*功能描述：自动关机
*参	   数:
*返 回 值：
**********************************************/
/*
void close_work_timer(void)
{
    if(b_auto_colse==1)
    {
		if(abcd_lu[choose_abcde]<=2)delay_work1[choose_abcde]=21600;//360*60
		else if(abcd_lu[choose_abcde]<=4)delay_work1[choose_abcde]=18000;//300*60
		else if(abcd_lu[choose_abcde]==5)delay_work1[choose_abcde]=14400;//240*60;
		else if(abcd_lu[choose_abcde]<=9)delay_work1[choose_abcde]=3600;//60*60
		b_auto_colse=0;
    }
}
*/
/**********************************************
*函数名称： void long_work_timer(void)
*功能描述：工作时间设置
*参	   数:
*返 回 值：
**********************************************/
void long_work_timer(void)
{
    uchar i;
    for(i = 0; i < 4; i++)
    {
        if(abcd_lu[i] > 0)
        {
            h_muber[i]++;
            work_1m[i]++;
            if(work_1m[i] >= 60)
            {
                work_1m[i] = 60;
            }
            if((h_muber[i] > 10) && (h_muber[i] <= 20))
            {
                delay_h[i] = 600;
            }
            else if((h_muber[i] > 20) && (h_muber[i] <= 30))
            {
                delay_h[i] = 900;
            }
            else if((h_muber[i] > 30) && (h_muber[i] <= 120))
            {
                delay_h[i] = 1800;
            }
            else if((h_muber[i] > 120) && (h_muber[i] <= 600))
            {
                delay_h[i] = 3000;
            }
            else if(h_muber[i] > 1800)
            {
                h_muber[i] = 1800;
                delay_h[i] = 3600;
            }
        }
        else
        {
            work_1m[i] = 0;
            if(delay_h[i] > 0)
            {
                delay_h[i]--;
                if(delay_h[i] == 0)
                {
                    h_muber[i] = 0;
                }
            }
        }
    }
}
/**********************************************
*函数名称： void long_work_timer(void)
*功能描述：工作时间设置
*参	   数:
*返 回 值：
**********************************************/
void delay_work_timer(void)
{

    //开机//
    if(key_long_onoff > 0)
    {
        if(--key_long_onoff == 0)
        {
            work_state = 2;
            s_beep = B_buer;
        }
    }

    //声音////////
    if(s_beep > 0)
    {
        s_beep--;
        PWM3_Set(1, 4000, 1500);
        if(s_beep == 0)
        {
            PWM3_Set(0, 4000, 1500);
        }
    }
    /////////////////1秒闪烁///////////////
    r_fick1s++;
    if(r_fick1s == 50)
    {
        fick_flag = 1;
    }
    else if(r_fick1s >= 100)
    {
        fick_flag = 0;
        r_fick1s = 0;
    }

    if(delay_10s == 0)
    {
        pwm_duty[0] = 0;
        pwm_duty[1] = 0;
        pwm_duty[2] = 0;
        pwm_duty[3] = 0;
    }

    //声音////////
    if(s_beep_off > 0)
    {
        s_beep_off--;
        if(s_beep_off > 40)
        {
            PWM3_Set(1, 4000, 1500);
        }
        else if(s_beep_off > 30)
        {
            PWM3_Set(0, 4000, 1500);
        }
        else if(s_beep_off > 20)
        {
            PWM3_Set(1, 4000, 1500);
        }
        else if(s_beep_off > 10)
        {
            PWM3_Set(0, 4000, 1500);
        }
        else if(s_beep_off > 0)
        {
            PWM3_Set(1, 4000, 1500);
        }
        else
        {
            PWM3_Set(0, 4000, 1500);
        }
    }
    /////////////////
    if(beep_30s > 0)
    {
        s_beep_beep--;
        if(s_beep_beep > 300)
        {
            PWM3_Set(1, 4000, 1500);
        }
        else if(s_beep_beep > 280)
        {
            PWM3_Set(0, 4000, 1500);
        }
        else if(s_beep_beep > 260)
        {
            PWM3_Set(1, 4000, 1500);
        }
        else if(s_beep_beep > 160)
        {
            PWM3_Set(0, 4000, 1500);
        }
        else if(s_beep_beep > 140)
        {
            PWM3_Set(1, 4000, 1500);
        }
        else if(s_beep_beep > 120)
        {
            PWM3_Set(0, 4000, 1500);
        }
        else if(s_beep_beep > 100)
        {
            PWM3_Set(1, 4000, 1500);
        }
        else if(s_beep_beep > 0)
        {
            PWM3_Set(0, 4000, 1500);
        }
        else
        {
            s_beep_beep = 320;
        }
    }
    //////////////////////////
    //长按
    ////////////////////////
    if(key_long_up > 0)
    {
        if(--key_long_up == 0)
        {
            key_long_up = 20;
            b_key_long_up = 1;
        }
    }
    ////////////////////////
    else if(key_long_down > 0)
    {
        if(--key_long_down == 0)
        {
            key_long_down = 20;
            b_key_long_down = 1;
        }
    }

    if(r_count1s++ >= 100)
    {
        r_count1s = 0;
        //长按
        if(loog_key10s > 0)
        {
            if(--loog_key10s == 0)
            {
                error_state = 4;
                work_state = 1;
            }
        }
        /////////////////
        if(beep_30s > 0)
        {
            beep_30s--;
            if(beep_30s == 0)
            {
                PWM3_Set(0, 4000, 1500);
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
                if(timing[3] == 0)
                {
                    b_timing[3] = 0;
                }
                if(timing[4] == 0)
                {
                    b_timing[4] = 0;
                }
                if((abcd_lu[0] == 0) && (abcd_lu[1] == 0) && (abcd_lu[2] == 0) && (abcd_lu[3] == 0))
                {
                    delay_auto_off = 20;
                }
            }
        }
        /////////////////////////
        if(r_lock > 0)
        {
            r_lock--;
            if(r_lock == 0)
            {
                if(b_lock)
                {
                    b_lock = 0;
                    r_lock_5s = 0;
                }
                else
                {
                    b_lock = 1;
                    r_lock_5s = 5;
                }
                s_beep = B_buer;
            }
        }
        if(r_lock_5s > 0)
        {
            r_lock_5s--;
        }

        if(count_banhao > 0)
        {
            count_banhao--;
            if(count_banhao == 0)
            {
                r_ban_hao = 500;
                // count_banhao=3;
                s_beep = B_buer;
            }
        }
        /*
        ///////////////////////
        if(delay_3s>0)
        {
        	delay_3s--;
        	if(delay_3s==0)
        	{
        		b_poweronoff=1;
        		power_state=0;
        		s_beep=B_buer;
        	}
        }
        */
        /////////////////////////
        if(delay_10s > 0)
        {
            //操作时间//
            delay_10s--;
            if(delay_10s == 0)
            {
                if(b_timer)
                {
                    b_timer = 0;
                    b_ting_ok = 1;
                }
            }
        }
        /////////////////////////////
        if(r_error3_10s > 0)
        {
            r_error3_10s--;
            if(r_error3_10s == 0)
            {
                error_state = 0;
                PWM3_Set(0, 4000, 1500);
            }
        }
        ///////////////////////////////
        if(work_state > 1)
        {
            if(delay_auto_off > 0)
            {
                if(--delay_auto_off == 0)
                {
                    if((abcd_lu[0] == 0) && (abcd_lu[1] == 0) && (abcd_lu[2] == 0) && (abcd_lu[3] == 0))
                    {
                        work_state = 1;
                        if(beep_30s > 0)
                        {
                            beep_30s = 0;
                            PWM3_Set(0, 4000, 1500);
                            b_ting_ok = 1;
                            s_beep_beep = 0;
                        }
                        else
                        {
                            s_beep = B_buer;
                        }
                    }
                }
            }
        }
    }
}
