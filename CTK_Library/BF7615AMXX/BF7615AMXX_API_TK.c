#include ".\CTK_Library\Config.h"

#if SNS_NUM
#pragma message "编译,CTK功能"
uchar xdata Sns_Count = 0;
uchar xdata CFG_Rb = 0;
//-----------------------------------------------------------------//
//函数名称： void Rawdata_Un_Normal(uchar sns_num)
//函数功能： Rawdata异异常判断
//输入参数： uchar sns_num：通道索引
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void Rawdata_Un_Normal(uchar sns_num)
{
    if(un_normal_flag == 0)
    {
        if(raw_data[sensor_open[sns_num]] >= (((unsigned long)(((unsigned long)0x0001) << (((SNS_SCAN_CFG3 >> 4) & 0x07) + 9))) * 8 / 10))
        {
            un_normal_count++;
            if(un_normal_count >= un_normal_max_count)
            {
                un_normal_count = 0;
                if(un_normal_recover_count < un_normal_recover_max_count)//允许异常判断恢复un_normal_recover_max_count次
                {
                    if(ctk_mod == 1)
                    {
                        EA = 0;											//关总中断
                        CTK_Adjust(0);//常规模式电流源自适应初始化
                        un_normal_recover_count++;
                        CTK_IE_SET;
                        CTK_ADDR_SET(sensor_open[0]);
                        CTK_START;
                        EA = 1;											//开总中断
                    }
                    else
                    {
                        CTK_Set_Para();
                        CTK_Adjust(0);
                        un_normal_recover_count++;
                    }
                }
            }
        }
    }
}

#endif
//-----------------------------------------------------------------//
//函数名称： void BF7615AMXXX_Set_Touch_Flag(void)
//函数功能： 触摸判断并置位或者清除触摸标志位
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//

////void BF7615AMXX_Set_Touch_Flag(void)
////{
////#if SNS_NUM

////#if (IDLE_MODE == 1)
////    if(parallel_mode == 0)
////    {
////        if(sensor_open[Sns_Count] != 255)
////        {

////            CTK_BF7615AMXX_Get_SNS_Touch(Sns_Count, (FTH[sensor_open[Sns_Count]] * (CFG_Rb * 10 / 200)) / 10);
////            CTK_BF7615AMXX_Get_KEYS_Touch(Sns_Count);

////            ctk_soft_reset_count = 0;
////            Rawdata_Un_Normal(Sns_Count);
////        }
////        Sns_Count++;
////        if(Sns_Count >= sensor_num)
////        {
////            Sns_Count = 0;
////        }
////    }
////    else
////    {
////        if(ctk_mod == 0)//查询模式
////        {

////            CTK_BF7615AMXX_Get_SNS_Touch(Sns_Count, (FTH[sensor_open[Sns_Count]] * (CFG_Rb * 10 / 200)) / 10);

////        }
////        Idle();
////    }
////#else

////    if(ctk_mod == 0)//查询模式
////    {
////        ctk_soft_reset_count = 0;

////        if(sensor_open[Sns_Count] != 255)
////        {
////            CTK_BF7615AMXX_Get_SNS_Touch(Sns_Count, (FTH[sensor_open[Sns_Count]] * (CFG_Rb * 10 / 200)) / 10);
////            CTK_BF7615AMXX_Get_KEYS_Touch(Sns_Count);

////            Rawdata_Un_Normal(Sns_Count);
////        }
////        Sns_Count++;
////        if(Sns_Count >= sensor_num)
////        {
////            Sns_Count = 0;
////            ctk_circle_done = 1;
////            if(ctk_circle_done == 1)
////            {
////                ctk_circle_done = 0;
////            }
////        }

////    }
////    else
////    {
////        if(ctk_circle_done == 1)//中断模式
////        {

////            ctk_circle_done = 0;
////            for(Sns_Count = 0; Sns_Count < sensor_num; Sns_Count++)
////            {
////                if(sensor_open[Sns_Count] != 255)
////                {
////                    CTK_IE_CLR;//关CTK中断使
////                    CTK_BF7615AMXX_Get_SNS_Touch(Sns_Count, (FTH[sensor_open[Sns_Count]] * (CFG_Rb * 10 / 200)) / 10);
////                    CTK_BF7615AMXX_Get_KEYS_Touch(Sns_Count);
////                    CTK_IE_SET;//开CTK中断使
////                    Rawdata_Un_Normal(Sns_Count);
////                }
////            }

////        }
////    }
////#if (SLEEP_MODE == 1)
////    Sleep();
////#endif

////#endif
////#endif

////}
