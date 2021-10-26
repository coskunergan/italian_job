#include ".\CTK_Library\Config.h"

#if SNS_NUM

unsigned char code  SNS[32] = {SCAN_00, SCAN_01, SCAN_02, SCAN_03, SCAN_04, SCAN_05, SCAN_06, SCAN_07, SCAN_08, SCAN_09, SCAN_10, SCAN_11, SCAN_12, SCAN_13, SCAN_14, SCAN_15, \
                               SCAN_16, SCAN_17, SCAN_18, SCAN_19, SCAN_20, SCAN_21, SCAN_22, SCAN_23, SCAN_24, SCAN_25, SCAN_26, SCAN_27, SCAN_28, SCAN_29, SCAN_30, SCAN_31
                              };

unsigned int code   FTH[32] = {FTH00, FTH01, FTH02, FTH03, FTH04, FTH05, FTH06, FTH07, FTH08, FTH09, FTH10, FTH11, FTH12, FTH13, FTH14, FTH15, \
                               FTH16, FTH17, FTH18, FTH19, FTH20, FTH21, FTH22, FTH23, FTH24, FTH25, FTH26, FTH27, FTH28, FTH29, FTH30, FTH31
                              };
unsigned int code   PUIV[32] = {PUIV00, PUIV01, PUIV02, PUIV03, PUIV04, PUIV05, PUIV06, PUIV07, PUIV08, PUIV09, PUIV10, PUIV11, PUIV12, PUIV13, PUIV14, PUIV15, \
                                PUIV16, PUIV17, PUIV18, PUIV19, PUIV20, PUIV21, PUIV22, PUIV23, PUIV24, PUIV25, PUIV26, PUIV27, PUIV28, PUIV29, PUIV30, PUIV31
                               };

unsigned char  xdata sensor_open[SNS_NUM] = {0};
unsigned int   xdata pull_i_value[SNS_NUM] = {255};
unsigned char  xdata touch_left_count[SNS_NUM] = {0};
unsigned char  xdata over_p_noise_count[SNS_NUM] = {0};
unsigned char  xdata under_p_noise_count[SNS_NUM] = {0};
unsigned char  xdata over_n_noise_count[SNS_NUM] =  {0};
unsigned char  xdata under_n_noise_count[SNS_NUM] = {0};
unsigned char  xdata n_base_line_reno_count[SNS_NUM] = {0};
unsigned int     xdata rawData_Tem[CS_RAW_COUNT] = {1};
unsigned int     xdata differ_tem[SNS_NUM]  = {0};
unsigned int   xdata n_base_line[SNS_NUM] = {0};
unsigned char  xdata touch_confirm_count[SNS_NUM] = {0};


//-----------------------------------------------------------------//
//函数名称： void CTK_Set_Para(void)
//函数功能： 设置CTK扫描参数及基线更新参数
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void CTK_Set_Para(void)
{

    unsigned char i = 0;


    sensor_num = SNS_NUM;//1~32：配置按键扫描数，0时无按键

    for(i = 0; i < sensor_num; i++)
    {
        sensor_open[i] = SNS[i];
        open_sns |= ((ulong)0x01) << sensor_open[i];
    }//通道配置

    for(i = 0; i < sensor_num; i++)
    {
        pull_i_value[i] = PUIV[sensor_open[i]];
        raw_data[sensor_open[i]] = 0;
    }//上拉电流源初始化


    Reso    = 4;        //0~7 CTK电容扫描分辨率，计数器位数：(CFG_CTK_RESOLUTION+9)位。
    Prs     = 62;       //CSD_PRS_EN = 1,63/62-1~1.5~3MHz,61-400K,40-1MHz,16-2MHz,24-1.5MHz,22-1.6MHz,8-3MHz,4-4MHz,0-6MHz
    //CSD_LP_EN = 0，CSD_PRS_EN(芯片配置字) = 0时，PRS(充放电频率) = 96/2/(x+8)；x = 61时，PRS(充放电频率) = 400K；x = 62或63，PRS(充放电频率) = 6MHz。
    //CSD_LP_EN = 0，CSD_PRS_EN(芯片配置字) = 1时，PRS(充放电频率) = 96/2/(x+8)；x = 61时，PRS(充放电频率) = 400K；x = 62(正态)或63(均匀)，PRS(充放电频率) = (1~1.5~3)MHz。
    //CSD_LP_EN = 1，PRS(充放电频率) = 24/2/(x+2);

    Rb      = 1;        //选择RB电阻大小0:20K,1:40K,2:60K,3:80K,4:150K,5:200K,6:250K,7:300K。


#if IDLE_MODE
    Mode    = 1;        //ctk_mod = 0时，0为单通道模式，1为多通道并联模式
#else
    Mode    = 0;        //ctk_mod = 0时，0为单通道模式，1为多通道并联模式
#endif

    Ref     = 5;
    //PD_VTH_SEL(芯片配置字CFG8)= 0时，0~1 参考电压(0:1.81V),(1:2.14V);
    //PD_VTH_SEL(芯片配置字CFG8)= 1时，0~3 参考电压(0:1.81V),(1:2.14V),(2:2.49V),(3:2.82V);
    //PD_VTH_SEL(芯片配置字CFG8)= 2时，0~5 参考电压(0:1.1V),(1:2.14V),(2:2.49V),(3:2.82V),(4:3.17V),(5:3.51V);
    //PD_VTH_SEL(芯片配置字CFG8)= 3时，0~7 参考电压(0:1.9V),(1:2.22V),(2:2.56V),(3:2.82V),(4:3.17V),(5:3.51V),(6:3.86V),(7:4.10V);
    //注：VCC-VTH>0.5V

    Ds = 1;//检测速度0:24MHz,1:12MHz,2:6MHz,3:4MHz


    CTK_LP_Set = 0; //1：CTK模块低功耗;0：CTK模块正常模式，CSD_LP_EN = 1，PRS(充放电频率) = 24/2/(x+2);
    CTK_Prs_Sw = 0; //前端充放电开关,1为关，0为开

    Adjust_line = ((uint)(0x0001 << (Reso + 8))); //自适应目标线(建议设置在最大分辨率计数的60%~70%)
    Tk_Left_Count = 3;          //手指离开判断次数；
    Long_Key_Count = 60000; //定时器0开启1ms定时，长按键清除判断次数,1000为1S;
    Tk_Eot = 0;                         //超过eot*fht消顶判断，0为无消顶
    Tk_Comfirm_Count = 3;       //手指触摸确认次数；

    renovate_mode                           = 0;            //基线更新模式：0:常规模式；1：防水模式
    keys_renovate_flag                  = 0xFFFFFFFF;//0xFFFFFFFF//0x00000000;//按键基线更新屏蔽标志1：开启基线更新；0：关闭基线更新
    renovate_fth_rate                   = 7;            //按键手指阈值= fht*renovate_fth_rate/10
    renovate_nth_rate                   = 3;            //按键基线更新噪声阈值= fht*renovate_nth_rate/10

    renovate_mode1_fth_rate         = 5;    //renovate_mode = 1时,mode_flag对应的按键置位时，手指阈值= fht*renovate_mode1_fth_rate/10
    water_flow_left_max_count   = 50;//renovate_mode = 1时,溢水离开判断次数;
    water_flow_max_count                = 2;    //renovate_mode = 1时,溢水判断个数;
    multi_key_max_count                 = 2;    //renovate_mode = 1时,多按键消除判断个数;
    water_flow_rate                         = 5;    //renovate_mode = 1时,溢水判断比例,(((long)n_base_line[i] - (long)base_line[i])) > (renovate_water_flow_rate*FingerThreshold/10)的个数大于2时为溢水。
    n_base_line_reno_max_count  = 5;    //renovate_mode = 1时,n_base_line基线更新判断次数；

    over_p_noise_max_count          = 10;   //按键基线更新differ>=正噪声计数,更新基线，值越小，基线更新越快
    under_p_noise_max_count         = 12; //按键基线更新differ<=正噪声计数,更新基线，值越小，基线更新越快
    over_n_noise_max_count          = 12;   //按键基线更新differ>=负噪声计数,更新基线，值越小，基线更新越快
    under_n_noise_max_count         = 10; //按键基线更新differ<=负噪声计数,更新基线，值越小，基线更新越快

    ctk_mod = 0;                                            //0为查询模式，1为中断模式
    Cs_Sw = 0;                                              //查询模式ctk_mod = 0时，Cs_Sw = 1进行Raw滤波处理
    Raw_count = CS_RAW_COUNT;                   //滤波处理按键扫描次数

    un_normal_max_count = 3;                    //Rawdata>=分辨率最大计数的80%时异常判断次数
    un_normal_recover_max_count = 3;    //判断Rawdata异常时允许适应次数


}
#endif