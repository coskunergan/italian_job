/*************************************************************************
日期：2018-08-08
功能说明：
ADC_Filter.c主要完成ADC数据获取，以及ADC滤波处理。
“ADC_Obtain(unsigned char adc_channel)”采用ADC的查询模式,ADC_MODE宏为1
21次中每次采样间隔时间50us左右，建议每10ms采21次ADC值。
*************************************************************************/
#include ".\CTK_Library\Config.h"

#if ADC_IS_OPEN
//#pragma message "编译,ADC功能"
#if (ADC_MODE == 1)//ADC查询模式
#pragma message "编译,ADC查询模式功能"
bit ADC_Start_Flag = 0;
uint  xdata  ADC_Rest_Max_Count = 0;
uint  xdata  ADC_Start_Count = 0;
void ADC_Unormal_Count(void);

void ADC_Delay_us(unsigned int us);
unsigned char ADC_Obtain(unsigned char adc_channel);
unsigned char ADC_Data_Deal(unsigned char xdata *data_array, unsigned char raw_count, unsigned char adc_noise);
unsigned char Sort(unsigned char *data_array, unsigned char raw_count);

//ADC处理相关变量
unsigned char xdata ADC_Tem[21] = {0};//存储ADC数据,如果开启了多个ADC口,则按照ADC序号先后顺序分别存放21个.
unsigned char xdata ADC_AVG_Base[7] = {0, 0, 0, 0, 0, 0, 0}; //存储处理后的ADC值,数组从低到高逐个对应ADC0/ADC1/ADC2...
unsigned char xdata ADC_AVG_Base_Flag = 0;	//上电初始化ADC值的标志,0---未初始化，1---初始化过了，bit0.1.2.3.4.5.6分别对应ADC0.1.2.3.4.5.6
unsigned char xdata channel_get = 0xff;		//需要获取的ADC序号

//-----------------------------------------------------------------//
//函数名称： void ADC_Reset_Count()
//函数功能： ADC超时计数器累加函数
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
#if Timer0_EN
#if ADC_IS_OPEN
#if ADC_MODE
void ADC_Reset_Count(void)
{
    if(ADC_Start_Flag == 1)
    {
        ADC_Start_Count++;
        if(ADC_Start_Count >= ADC_Rest_Max_Count)
        {
            SOFT_RST = 0x55;
            ADC_Start_Count = 0;
            ADC_Start_Flag = 0;
        }
    }
}
#endif
#endif
#endif

//-----------------------------------------------------------------//
//函数名称： void ADC_Delay_us(unsigned int us)
//函数功能： 延时函数
//输入参数： uint us：1--2.38us@12MHz;10-11.8us@12MHz;100-106us@12MHz;1000-1.045ms
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void ADC_Delay_us(unsigned int us)
{
    for(; us > 0; us--)
    {
        WDT_CTRL = 0x07;
    }
}

//-----------------------------------------------------------------//
//函数名称： unsigned char ADC_Obtain(unsigned char adc_channel)
//函数功能： 获取每21次的采样处理后的ADC值,采用ADC的查询模式，获取21个数据时间= 21 * ADC出点时间间隔
//输入参数： unsigned char adc_channel：获取ADC的序号，取值0~6
//输出参数： 无
//返 回 值： 输出处理后的8位ADC值,如果ADC序号超出范围则固定输出0
//-----------------------------------------------------------------//
unsigned char ADC_Obtain(unsigned char adc_channel)
{
    unsigned char ADC_Tem_Count = 0;	//ADC个数累加器

    if(adc_channel < 7)								//如果输入的序号合法才进行ADC滤波处理
    {
        channel_get = adc_channel;			//需要获取的ADC序号转移到channel_get里面

        for(ADC_Tem_Count = 0; ADC_Tem_Count < 21; ADC_Tem_Count++)
        {
            ADC_Start_Flag = 1;
            ADC_Tem[ADC_Tem_Count] = (uchar)(Get_ADC(channel_get) >> 4) ;	//ADC转化为8位,存储到数组对应位置处
            ADC_Delay_us(9);
            ADC_Start_Count = 0;
            ADC_Start_Flag = 0;
        }

        ADC_SCAN_CLR;//在21次取数完成后关闭ADC扫描

        if((ADC_AVG_Base_Flag & (0x01 << channel_get)) == 0)	//上电后该ADC第一次满21个数后执行
        {
            ADC_AVG_Base_Flag |= (0x01 << channel_get);
            ADC_AVG_Base[channel_get] = Sort(ADC_Tem, 21);	//冒泡排序并取中间的均值作为初始上电ADC平均值
        }
        else
        {
            ADC_AVG_Base[channel_get] = ADC_Data_Deal(ADC_Tem, 21, 3); //获得处理后的ADC值
        }
        return ADC_AVG_Base[channel_get];
    }
    else//如果输入的序号不合法的则直接返回0
    {
        return 0;
    }
}

//-----------------------------------------------------------------//
//函数名称： unsigned char ADC_Data_Deal(unsigned int xdata *data_array,unsigned char raw_count,unsigned char adc_noise)
//函数功能： 获取在限制波动范围内的ADC平均值
//输入参数： uchar *data_array:数组;unsigned char raw_count:处理个数;unsigned char adc_noise：抛ADC噪声正负范围
//输出参数： 返回ADC_Data_Deal处理值
//返 回 值： 无
//-----------------------------------------------------------------//
unsigned char ADC_Data_Deal(unsigned char xdata *data_array, unsigned char raw_count, unsigned char adc_noise)
{
    unsigned char i = 0, j = 0;
    int adc_differ  = 0;
    unsigned int avg_tem  = 0;
    unsigned char avg_tem_count = 0;
    for(i = 0; i < raw_count; i++)
    {
        adc_differ = (*(data_array + i)) - ADC_AVG_Base[channel_get];
        if(adc_differ >= 0)
        {
            if(adc_differ <= adc_noise)
            {
                avg_tem_count++;
                avg_tem += (*(data_array + i));
            }
        }
        else
        {
            if(adc_differ >= -((int)adc_noise))
            {
                avg_tem_count++;
                avg_tem += (*(data_array + i));
            }
        }
    }

    if(avg_tem_count == 0)
    {
        ADC_AVG_Base[channel_get] = Sort(ADC_Tem, 21);
        avg_tem = ADC_AVG_Base[channel_get];
    }
    else
    {
        ADC_AVG_Base[channel_get] = avg_tem /= avg_tem_count;
    }

    return ADC_AVG_Base[channel_get];
}


//-----------------------------------------------------------------//
//函数名称： unsigned char Sort(unsigned char *data_array,unsigned char raw_count)
//函数功能： 把采到的数据排序，去头尾各3个后求平均值
//输入参数： uchar *data_array:数组
//输出参数： 返回Sort处理值
//返 回 值： 无
//-----------------------------------------------------------------//
unsigned char Sort(unsigned char *data_array, unsigned char raw_count)
{
    unsigned char i = 0, j = 0;
    unsigned char tem  = 0;
    unsigned int avg_tem  = 0;
    for(i = 0; i < raw_count; i++)
    {
        for(j = i; j < raw_count - 1; j++)
        {
            if((*(data_array + i)) >= (*(data_array + j + 1)))
            {
                tem = (*(data_array + i));
                (*(data_array + i)) = (*(data_array + j + 1));
                (*(data_array + j + 1)) = tem;
            }
        }

    }
    for(i = 3; i < raw_count - 3; i++) //改成去掉最大最小各3个值
    {
        avg_tem += (*(data_array + i));
    }

    return (unsigned char)(avg_tem / (raw_count - 6));
}
#endif
#endif


#if ADC_IS_OPEN
#if ADC_ADJUST_SWITCH
bit ADC_Adjust_Done = 0;
#else
bit ADC_Adjust_Done = 1;
#endif
uchar ADC_Adjust_Index = 0;
uchar ADC_Adjust_Index_Count = 0;
int ADC_Adjust_AVG = 0;
bit ADC_Done = 0;
uchar ADC_Index = 0;
uchar ADC_Index_Start = 0;
uchar ADC_Adjust_Code = 0;
ulong xdata raw_adc_avg3 = 0;
uint xdata raw_adc_avg_count3 = 0;
bit adc_scan_done = 0;
uchar xdata ADC_Access_Index[7] = {0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F};

//-----------------------------------------------------------------//
//函数名称： void ADC_Adjust(void)
//函数功能： ADC校准
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
#if ADC_ADJUST_SWITCH
void  ADC_Adjust(void)
{
    Delay_Ms(100);//延时

    ADC_ADJ_CLR;//关闭ADC校准使能
    ADC_Adjust_Index = 0;
    ADC_Adjust_Done = 0;

    ADC_ADJW_SET(ADC_Adjust_Index);//设置校准位从D12位开始
    ADC_IE_SET;//开启ADC中断使能

    EA = 1;//开总中断
    ADC_ADJ_EN;//开启ADC校准使能
    ADC_SCAN_EN;//开启ADC扫描

    while(ADC_Adjust_Done == 0)
    {
        WDT_TIMER(7);
    }
    ADC_IE_CLR;//关闭ADC中断使能
    ADC_ADJ_CLR;//关闭ADC校准使能
}
#endif
//-----------------------------------------------------------------//
//函数名称： void ADC_Find_Next(void)
//函数功能： ADC通道查找
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
#if (ADC_MODE == 0)
#pragma message "编译,ADC功能中断模式"
void  ADC_Find_Next(void)
{
    while(1)
    {
        ADC_Index++;
        if(ADC_Index >= 7)
        {
            ADC_Index = ADC_Index_Start;
            adc_scan_done = 1;
        }
        if((ADC_Access_Index[ADC_Index] & 0x80)) //如果下一个是ADC通道，开启中ADC
        {
            ADC_ADDR_SET((ADC_Access_Index[ADC_Index] & 0x7F));
            ADC_SCAN_EN;//开启ADC扫描
            break;
        }
        else
        {

        }
    }
}
#endif
//-----------------------------------------------------------------//
//函数名称： uint Get_ADC(uchar adc_ch)
//函数功能： 查询模式下获取ADC adc_ch的数据；
//输入参数： 无
//输出参数： uint：返回ADC数据
//返 回 值： 无
//-----------------------------------------------------------------//
#if (ADC_MODE == 1)
uint Get_ADC(uchar adc_ch)
{
    ADC_IO_CGF(adc_ch);
    ADC_IE_CLR;//关闭ADC中断使能

    if(adc_ch == 7)
    {
        ADC_IO_CGF(0x80);
        ADC_ADDR_SET(adc_ch);
    }
    else
    {
        if(OPENADC & (0x01 << (adc_ch)))
        {
            ADC_ADDR_SET(adc_ch);
        }
        else
        {
            return 0;
        }
    }


    ADC_SCAN_EN;//开启ADC扫描

    while(!(IRCON1 & 0x10));

    ADC_INT_FLAG_CLR;
    EA = 0;
    raw_data[adc_ch + 24] = ((uint)(ADC_RDATAH & 0x0F) << 8) | (uint)ADC_RDATAL;
    EA = 1;
    return ((uint)(ADC_RDATAH & 0x0F) << 8) | (uint)ADC_RDATAL;
}
#endif
//-----------------------------------------------------------------//
//函数名称： void ADC_Init(void)
//函数功能： ADC初始化,在SetAccessIndexes()之后初始化;
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void ADC_Init(void)
{
    uchar i = 0;

    EA = 0;//关总中断；
    ADC_IP_SET;//设置ADC中断优级为高，根据实际应运设置优先级
    ADC_INT_FLAG_CLR;//清除ADC中断标志位
    ADC_IO_CGF(OPENADC);//ADC与IO功能选择，对应的位为1为ADC功能，0为IO功能

    ADC_SAMP_SET(ADC_SAMPT);			//ADC采样时间配置选择，   	bit[7:0],(0~255)采样时间为(ADC_SPT+1)*4*T_adc_clk
    ADC_FLTER_SET(ADC_FLTER);			//ADC滤波电阻电容选择，bit[7:6],(0~2),0:不接电阻；1：接10K电阻；2：接10pF电容
    ADC_CALW_SET(ADC_CALW); 			//转换时校准备修正位宽选择,	bit[5:4],转换修正位宽(0和3)--校准4位，(1-2)--校准5-6位
    ADC_CKV_SET(ADC_CKV);					//模拟输入信号时钟分频选择，bit[3:2],(0~3)-(12MhHz,8MHz,4MHz,2MHz)
    ADC_ADCK_SET(ADC_ADCK);				//ADC分频选择，							bit[1:0],(0~3)-(8MHz,6MhHz,4MHz,3MHz)
    ADC_OFFSETI_SET(ADC_OFFSETI);	//ADC偏置电流大小选择，			bit[1:0],(0~3)(4uA,4uA,5uA,5uA)
    ADC_WNUM_SET(ADC_WAIT);				//转换完毕距离转换时间选择，bit[6:2],(0~31)(X+3)*T_adc_clk,需要(X+3)*T_adc_cl > 4*ADC_ANCK
    ADC_PD(0);//开启ADC模块
    ADC_CTRL(2);//ADC比较器失调消除：2为时序2,5为时序3,建议为2

#if ADC_ADJUST_SWITCH
    ADC_Adjust();//ADC校准
#endif

#if (ADC_MODE == 0)
    for(i = 0; i < 7; i++)
    {
        if(OPENADC & (0x01 << (i)))
        {
            ADC_Access_Index[i] = (i) | 0x80;
        }

    }

    for(ADC_Index_Start = 0; ADC_Index_Start < 7; ADC_Index_Start++) //查找第一个ADC通道
    {
        if(ADC_Access_Index[ADC_Index_Start] & 0x80)
        {
            break;
        }
    }

    ADC_ADDR_SET(ADC_Access_Index[ADC_Index_Start] & 0x7F);
    ADC_Index = ADC_Index_Start;
    ADC_SCAN_EN;//开启ADC扫描

    ADC_IE_SET;//开启ADC中断使能
#endif

#if (ADC_MODE == 1)
    ADC_SCAN_CLR;//关闭ADC扫描
    ADC_IE_CLR;//关闭ADC中断使能
#endif



    EA = 1;//开总中断


}

//-----------------------------------------------------------------//
//函数名称： void  ADC_ISR interrupt 11
//函数功能： ADC中断子函数
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//

void  ADC_ISR() interrupt 11
{
    ADC_INT_FLAG_CLR;//清除ADC中断标志位
    ADC_SCAN_CLR;//关闭ADC扫描
#if ADC_ADJUST_SWITCH
    if(ADC_Adjust_Done == 0)//校准完成判断
    {

        ADC_Adjust_Index_Count++;
        REG_ADDR = ADC_Adjust_Index + 0x10;
        ADC_Adjust_Code = REG_DATA;//获取校准备码
        if(ADC_Adjust_Code & 0x80)
        {
            ADC_Adjust_AVG -= (ADC_Adjust_Code & 0x7F);
        }
        else
        {
            ADC_Adjust_AVG += (ADC_Adjust_Code & 0x7F);
        }

        if(ADC_Adjust_Index_Count >= ADC_AD_AVG_NUM)
        {

            ADC_Adjust_Index_Count = 0;

            if(ADC_Adjust_AVG >= 0)
            {

                ADC_Adjust_AVG /= ADC_AD_AVG_NUM;//校准码求平均

                REG_ADDR = ADC_Adjust_Index + 0x10;
                REG_DATA = (ADC_Adjust_AVG & 0x7F); //写校准码
            }
            else
            {
                ADC_Adjust_AVG *= -1;
                ADC_Adjust_AVG /= ADC_AD_AVG_NUM;//校准码求平均

                REG_ADDR = ADC_Adjust_Index + 0x10;
                REG_DATA = (0x80) | (ADC_Adjust_AVG & 0x7F); //写校准码
            }

            ADC_Adjust_AVG = 0;

            ADC_Adjust_Index++;
            if(ADC_Adjust_Index >= 6)
            {
                ADC_Adjust_Done = 1;//校准完成
                ADC_Adjust_Index = 0;
                ADC_ADJ_CLR;//开启ADC校准使能关闭
            }
        }
        ADC_ADJW_SET(ADC_Adjust_Index);//设置校准位
        ADC_SCAN_EN;//开启ADC扫描

    }
    else//校准完成
#endif
    {
#if (ADC_MODE == 0)

        EA = 0;
        raw_data[ADC_Index + 24] = ((uint)(ADC_RDATAH & 0x0F) << 8) | (uint)ADC_RDATAL; //获取ADC数据
        EA = 1;

        ADC_Find_Next();//查找下一个开启的ADC

#else
        ADC_IE_CLR;//关闭ADC中断使能
        ADC_SCAN_CLR;//关闭ADC扫描
#endif
    }
}

#endif
