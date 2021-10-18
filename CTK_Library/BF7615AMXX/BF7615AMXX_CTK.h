#ifndef __BF7615AMXX_CTK_H__
#define __BF7615AMXX_CTK_H__

#define CTK_START 				{CSD_START &= ~0X01;CSD_START |= 0X01;}//CTK模块开启
#define CTK_STOP 					(CSD_START &= ~0X01)//CTK模块停止
#define CTK_PULL_I_SET(x) {PULL_I_SEL = x;SNS_SCAN_CFG2 &= (~0x40);SNS_SCAN_CFG2 |= ((0x100&x)>>2);}//上拉电流源设置
#define CTK_PRS_SW_SET(x) {SNS_SCAN_CFG1 &= ~(0x40);SNS_SCAN_CFG1 |= (0x40&(((unsigned char)x)<<6));}//前端充放电开关,1为关，0为开
#define CTK_LP_EN_SET(x)	{SYS_CLK_CFG &= ~(0x20);SYS_CLK_CFG |= (0x20&(((unsigned char)x)<<5));}//1：CTK模块低功耗;0：CTK模块正常模式
#define CTK_PRS_SET(x) 		{SNS_SCAN_CFG1 &= ~(0x3F);SNS_SCAN_CFG1 |= (0x3F&(x<<0));}
//CSD_LP_EN = 0，CSD_PRS_EN(芯片配置字) = 0时，PRS(充放电频率) = 96/2/(x+8)；x = 61时，PRS(充放电频率) = 400K；x = 62或63，PRS(充放电频率) = 6MHz。
//CSD_LP_EN = 0，CSD_PRS_EN(芯片配置字) = 1时，PRS(充放电频率) = 96/2/(x+8)；x = 61时，PRS(充放电频率) = 400K；x =  62(正态)或63(均匀)，PRS(充放电频率) = (1~1.5~3)MHz。
//CSD_LP_EN = 1，PRS(充放电频率) = 24/2/(x+2);
#define CTK_PAR_SET(x) 				{SNS_SCAN_CFG2 &= ~(0x20);SNS_SCAN_CFG2 |= (0x20&(x<<5));}//1:为多通道并联模式；0：为单通道模式
#define CTK_ADDR_SET(x) 			{SNS_SCAN_CFG2 &= ~(0x1F);SNS_SCAN_CFG2 |= (0x1F&(x<<0));}//设置通道地址0~31
#define CTK_RESO_SET(x) 			{SNS_SCAN_CFG3 &= ~(0x70);SNS_SCAN_CFG3 |= (0x70&(x<<4));}//0~7 CTK电容扫描分辨率，计数器位数：(CFG_CTK_RESOLUTION+9)位。
#define CTK_DS_SET(x) 				{SNS_SCAN_CFG3 &= ~(0x0C);SNS_SCAN_CFG3 |= (0x0C&(x<<2));}//检测速度0:24MHz,1:12MHz,2:6MHz,3:4MHz
#define CTK_PRE_CH_SET(x) 		{SNS_SCAN_CFG3 &= ~(0x02);SNS_SCAN_CFG3 |= (0x02&(x<<1));}//预充电时间：0为20us,1为40us
#define CTK_PRE_DISCH_SET(x) 	{SNS_SCAN_CFG3 &= ~(0x01);SNS_SCAN_CFG3 |= (0x01&(x<<0));}//预放电时间：0为2us,1为10us

#define CTK_PD_SET(x) 				{REG_ADDR = 0x2D;REG_DATA &= ~0x02;REG_DATA |= (0x02&(x<<1));}//0为CTK开，1为CTK关
#define CTK_RB_SET(x) 				{REG_ADDR = 0x2B;REG_DATA &= (~0x38);REG_DATA |= (0x38&(x<<3));}//选择RB电阻大小0:20K,1:40K,2:60K,3:80K,4:150K,5:200K,6:250K,7:300K。
#define CTK_VTH_SET(x) 				{REG_ADDR = 0x2B;REG_DATA &= (~0x07);REG_DATA |= (0x07&(x<<0));}
//PD_VTH_SEL(芯片配置字)= 0时，0~1 参考电压(0:1.81V),(1:2.14V);
//PD_VTH_SEL(芯片配置字)= 1时，0~3 参考电压(0:1.81V),(1:2.14V),(2:2.49V),(3:2.82V);
//PD_VTH_SEL(芯片配置字)= 2时，0~5 参考电压(0:1.1V),(1:2.14V),(2:2.49V),(3:2.82V),(4:3.17V),(5:3.51V);
//PD_VTH_SEL(芯片配置字)= 3时，0~7 参考电压(0:1.9V),(1:2.22V),(2:2.56V),(3:2.82V),(4:3.17V),(5:3.51V),(6:3.86V),(7:4.10V);

#define CTK_INT_FLAG_CLR IRCON1 &= ~0X20//清除CTK中断标志位

#define CTK_IE_SET IEN1 |= 0X20//开CTK中断使能
#define CTK_IE_CLR IEN1 &= ~0X20//关CTK中断使

#define CTK_IP_SET IPL1 |= 0X20//设置CTK中断优级为高
#define CTK_IP_CLR IPL1 &= ~0X20//设置CTK中断优级为低

#if SNS_NUM
extern unsigned char xdata sensor_num;					//通道扫描数
extern unsigned char xdata sensor_open[];				//0~31
extern unsigned char xdata Reso;								//0~7 CTK电容扫描分辨率，计数器位数：(CFG_CTK_RESOLUTION+9)位。
extern unsigned char xdata Prs;									//设置PRS时钟0:400K,1:1MHz,2:2MHz,3:3MHz,4:4MHz,5:6MHz,6:中心频率1.5MHz正态分布,7:中心频率1.5MHz均匀分布,默认:1MHz.
extern unsigned char xdata Rb;									//选择RB电阻大小0:20K,1:40K,2:60K,3:80K,4:150K,5:200K,6:250K,7:300K。
extern unsigned char xdata Mode;								//0为单通道模式，1为多通道并联模式
extern unsigned char xdata Ref;									//0~7 参考电压(0:1.9V),(1:2.22V),(2:2.56V),(3:2.73V)(默认:2.56V)。
extern unsigned char xdata Ds;									//检测速度0:24MHz,1:12MHz,2:6MHz,3:4MHz
extern bit 	CTK_LP_Set;													//1：CTK模块低功耗;0：CTK模块正常模式
extern bit 	CTK_Prs_Sw;													//前端充放电开关,1为关，0为开
extern unsigned int  xdata Adjust_line;					//自适应目标线(建议设置在最大分辨率计数的60%~70%)
extern unsigned char xdata Tk_Left_Count;				//手指离开判断次数；
extern unsigned int  xdata Long_Key_Count;			//定时器0开启1ms定时，长按键清除判断次数,1000为1S;
extern unsigned char xdata Tk_Eot;							//超过eot*fht消顶判断;
extern unsigned char xdata Tk_Comfirm_Count;		//手指触摸确认次数；
extern unsigned long xdata open_sns;

extern bit ctk_mod;//0为查询模式，1为中断模式
extern bit ctk_circle_done;//0为ctk扫描中，1为扫描一轮完成

extern unsigned int xdata pull_i_value[];
extern unsigned int xdata pull_i_value_parallel;

extern bit adjust_done_flag;

extern unsigned int  xdata raw_data_parallel[];
extern unsigned int  xdata base_line_parallel[];
extern unsigned char xdata parallel_mode;
extern unsigned int  xdata ctk_soft_reset_count;


extern unsigned int  xdata raw_data[];
extern unsigned int  xdata base_line[];
extern unsigned int  xdata n_base_line[];
extern unsigned char xdata n_base_line_reno_count[];
extern unsigned char xdata touch_confirm_count[];

extern unsigned long xdata keys_flag;
extern unsigned long xdata mode_flag;
extern unsigned long xdata sensor_flag;
extern unsigned long xdata muli_key_flag;
extern unsigned char xdata touch_left_count[];
extern unsigned int  xdata long_key_clear_count;

extern unsigned char  xdata over_p_noise_count[];
extern unsigned char  xdata under_p_noise_count[];
extern unsigned char  xdata over_n_noise_count[];
extern unsigned char  xdata under_n_noise_count[];

extern bit water_flow_flag ;
extern unsigned int 	xdata water_flow_left_count;
extern unsigned char  xdata water_flow_key_count;//溢水计数
extern unsigned char 	xdata multi_key_count;


extern bit renovate_mode;														//基线更新模式：0:常规模式；1：防水模式
extern unsigned long xdata keys_renovate_flag;			//按键基线更新屏蔽标志1：开启基线更新；0：关闭基线更新
extern unsigned char xdata renovate_fth_rate;				//按键手指阈值= fht*renovate_fth_rate/10

extern unsigned char xdata multi_key_max_count;				//renovate_mode = 1时,多按键消除判断个数;
extern unsigned char xdata water_flow_rate;						//renovate_mode = 1时,溢水判断比例,(((long)n_base_line[i] - (long)base_line[i])) > (renovate_water_flow_rate*FingerThreshold/10)的个数大于2时为溢水。
extern unsigned char xdata water_flow_max_count;			//renovate_mode = 1时,溢水判断个数,water_flow_key_count>water_flow_max_count时，判断为溢水
extern unsigned int  xdata water_flow_left_max_count;	//renovate_mode = 1时,溢水离开判断次数;
extern unsigned char xdata n_base_line_reno_max_count;//renovate_mode = 1时,n_base_line基线更新判断次数;
extern unsigned char xdata renovate_mode1_fth_rate;		//renovate_mode = 1时,mode_flag对应的按键置位时，手指阈值= fht*renovate_mode1_fth_rate/10

extern unsigned char xdata renovate_nth_rate;					//按键基线更新噪声阈值= fht*renovate_nth_rate/10
extern unsigned char xdata over_p_noise_max_count;		//按键基线更新differ>=正噪声计数,更新基线，值越小，基线更新越快
extern unsigned char xdata under_p_noise_max_count;		//按键基线更新differ<=正噪声计数,更新基线，值越小，基线更新越快
extern unsigned char xdata over_n_noise_max_count;		//按键基线更新differ>=负噪声计数,更新基线，值越小，基线更新越快
extern unsigned char xdata under_n_noise_max_count;		//按键基线更新differ<=负噪声计数,更新基线，值越小，基线更新越快


extern unsigned int  xdata rawData_Tem[];
extern unsigned int  xdata differ_tem[];
extern unsigned char xdata differ_tem_Count;
extern bit Cs_Sw;
extern unsigned char  xdata Raw_count;
extern unsigned int   xdata differ_noise;


extern unsigned char xdata un_normal_count;
extern unsigned char xdata un_normal_max_count;				//Rawdata 导常判断次数，超过此数重新学习环境//18-11-03
extern unsigned char xdata un_normal_recover_count;
extern unsigned char xdata un_normal_recover_max_count;//Rawdata 导常允许恢复次数	//18-11-03
extern bit un_normal_flag;


//-----------------------------------------------------------------//
//函数名称： void Base_Line_Init()
//函数功能： 基线初始化
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
extern void Base_Line_Init();

//-----------------------------------------------------------------//
//函数名称： void CTK_BF7615AMXX_Set_Next_Para(unsigned int i_rank)
//函数功能： 配置所有通道参数
//输入参数： unsigned int i_rank:电流源级数;
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void CTK_BF7615AMXX_Set_Next_Para(unsigned int i_rank);

//-----------------------------------------------------------------//
//函数名称： unsigned long CTK_BF7615AMXX_Get_KEYS_Touch(unsigned char sns)
//函数功能： 获取按键标志，长按超时清除
//输入参数： unsigned char sns:对应的Sensor通道｝
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
extern unsigned long CTK_BF7615AMXX_Get_KEYS_Touch(unsigned char sns);

///-----------------------------------------------------------------//
//函数名称： bit CTK_BF7615AMXX_Get_SNS_Touch(unsigned char addr,unsigned int fth)
//函数功能：获取按键标志位
//输入参数： unsigned char addr：开启SNS通道地址;unsigned int fth:手指阈值;
//输出参数： 无
//返 回 值： 1：有按键按下；0：无按键按下；
//-----------------------------------------------------------------//
extern bit CTK_BF7615AMXX_Get_SNS_Touch(unsigned char addr, unsigned int fth);

//-----------------------------------------------------------------//
//函数名称： void CTK_BF7615AMXX_Set_Para(unsigned int i_rank)
//函数功能： 配置所有通道参数
//输入参数： unsigned int i_rank:电流源级数;
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
extern void CTK_BF7615AMXX_Set_Para(unsigned int i_rank);

//-----------------------------------------------------------------//
//函数名称： unsigned int CTK_BF7615AMXX_Get_SNS_Data(unsigned char addr)
//函数功能：获取CTK SNS扫描数据
//输入参数： unsigned char addr：开启SNS通道地址
//输出参数： unsigned int:返回SNS通道数据
//返 回 值： 无
//-----------------------------------------------------------------//
extern unsigned int CTK_BF7615AMXX_Get_SNS_Data(unsigned char addr);
//-----------------------------------------------------------------//
//函数名称： unsigned char CTK_BF7615AMXX_Adjust(unsigned char addr)
//函数功能：通道电流源自适应
//输入参数： unsigned char addr：自适应SNS通道地址;自适应目标线(建议设置在最大分辨率计数的50%~70%)；
//输出参数： 无
//返 回 值： uchar:PULL_I_SELA_L;
//-----------------------------------------------------------------//
extern unsigned char CTK_BF7615AMXX_Adjust(unsigned char addr);

//-----------------------------------------------------------------//
//函数名称： unsigned int Data_Sort(unsigned int  xdata *data_array,unsigned char raw_count)
//函数功能： 查找
//输入参数： uint *data_array:数组
//输出参数： 返回Sort处理值
//返 回 值： 无
//-----------------------------------------------------------------//
extern unsigned int Data_Sort(unsigned int xdata *data_array, unsigned char raw_count);


#endif

#endif