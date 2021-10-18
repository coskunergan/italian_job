#ifndef __BF7615AMXX_API_ADC_H__
#define __BF7615AMXX_API_ADC_H__


/******************************************ADC参数配置************************************/
/*********ADC开启关闭 OPEN-CLOSE********/
#define ADC_00 CLOSE
#define ADC_01 CLOSE
#define ADC_02 CLOSE
#define ADC_03 CLOSE
#define ADC_04 CLOSE
#define ADC_05 CLOSE
#define ADC_06 CLOSE


#define	ADC_MODE				  1		//ADC获取数据模式						1:查询模式，0:中断模式
#define ADC_SAMPT					255	//ADC采样时间配置选择，   	bit[7:0],(0~255)采样时间为(ADC_SPT+1)*4*T_adc_clk
#define ADC_FLTER					1		//ADC滤波电阻电容选择，			bit[7:6],(0~2),0:不接电阻；1：接10K电阻；2：接10pF电容
#define ADC_CALW					3		//转换时校准备修正位宽选择,	bit[5:4],(0~3)转换修正位宽(0和3)--校准4位，(1-2)--校准5-6位
#define ADC_CKV						3		//模拟输入信号时钟分频选择，bit[3:2],(0~3)-(12MhHz,8MHz,4MHz,2MHz)
#define ADC_ADCK					3		//ADC分频选择，							bit[1:0],(0~3)-(8MHz,6MhHz,4MHz,3MHz)
#define ADC_WAIT					31	//转换完毕距离转换时间选择，bit[6:2],(0~31)(X+3)*T_adc_clk,需要(X+3)T_adc_clk > 4*T_ADC_ANCK
#define ADC_OFFSETI				3		//ADC偏置电流大小选择，			bit[1:0],(0~3)(4uA,4uA,5uA,5uA)
#define ADC_ADJUST_SWITCH 1		//ADC校准备功能，1：为开校准；0为关校准功能；默认关
#define ADC_AD_AVG_NUM		64	//ADC校准平均次数
/******************************************ADC参数配置************************************/


#define ADC_IE_SET IEN1 |= 0x10																	//开ADC中断使能
#define ADC_IE_CLR IEN1 &= ~0x10																//关ADC中断使能
#define ADC_IP_SET IPL1  |= 0x10																//设置ADC中断优先级为高
#define ADC_IP_CLR IPL1 &= ~0x10																//设置ADC中断优先级为低
#define ADC_INT_FLAG_CLR IRCON1 &= ~0x10													// 清除ADC中断标志位


#define ADC_IO_CGF(x)	 			{REG_ADDR = 0x2A;REG_DATA &= ~(0x7F);REG_DATA |= (0x7F&x);TRISH |= x;}//ADC与IO功能选择，对应的位为1为ADC功能，0为IO功能
#define ADC_SAMP_SET(x)			ADC_SPT = x																			//ADC采样时间配置选择，     bit[7:0]，(0~255)采样时间为(ADC_SPT+1)*4*T_adc_clk
#define ADC_FLTER_SET(x)		{ADCCKC &= ~(0xC0);ADCCKC |= (0xC0&(x<<6));}		//转换完毕距离转换时间选择，bit[7:6],(0~2),0:不接电阻；1：接10K电阻；2：接10pF电容
#define ADC_WNUM_SET(x)			{REG_ADDR = 0x32;REG_DATA &= ~(0x7C);REG_DATA |= (0x7C&(x<<2));}//转换完毕距离转换时间选择，bit[6:2],(0~31)(X+3)*T_adc_clk,需要(X+3)*T_adc_cl > 4*ADC_ANCK
#define ADC_CALW_SET(x) 		{ADCCKC &= ~(0x30);ADCCKC |= (0x30&(x<<4));}		//转换时校准备修正位宽选择, bit[5:4],0/3：校准4位；1：校准5位；2：校准5位
#define ADC_CKV_SET(x) 			{ADCCKC &= ~(0x0C);ADCCKC |= (0x0C&(x<<2));}		//模拟输入信号时钟分频选择，bit[3:2],(0~3)-(12MHz,8MhHz,4MHz,2MHz)
#define ADC_ADCK_SET(x) 		{ADCCKC &= ~(0x03);ADCCKC |= (0x03&(x<<0));}		//ADC分频选择，							bit[1:0],(0~3)-(8MHz,6MhHz,4MHz,3MHz)
#define ADC_OFFSETI_SET(x) 	{REG_ADDR = 0x32;REG_DATA &= ~(0x03);REG_DATA |= (0x03&(x<<0));}//ADC偏置电流大小选择，			bit[1:0],(0~3)(4uA,4uA,5uA,5uA)
#define ADC_PD(x) 					{REG_ADDR = 0x2D;REG_DATA &= ~(0x01);REG_DATA |= (0x01&x);}//0为正常工作；1为不工作
#define ADC_CTRL(x) 				{REG_ADDR = 0x42;REG_DATA &= ~(0x07);REG_DATA |= (0x07&x);}//ADC比较器失调消除：1为时序1，2为时序2,5为时序3

#define ADC_ADJW_SET(x) {ADCALC &= ~(0x0E);ADCALC |= (0x0E&(x<<1));}	//ADC校准位选择，			bit[3:1],(0~5)-(D12,D11,D10,D9,D8,D7)
#define ADC_ADJ_EN	 	ADCALC |= 0x01																	//ADC校准使能，				bit[0],1为使能
#define ADC_ADJ_CLR	 	ADCALC &= ~0x01																	//ADC校准不使能，			bit[0],0为不使能

#define ADC_ADDR_SET(x)	 {ADC_SCAN_CFG &= ~(0x0E);ADC_SCAN_CFG |= (0x0E&(x<<1));}//ADC通道地址选择，			bit[3:1],(0~6)-(ADC0~ADC6)
#define ADC_SCAN_EN	 	 	 {ADC_SCAN_CFG &= ~0x01;ADC_SCAN_CFG |= 0x01;}									//ADC扫描开启，				bit[0],1为开启，硬件清零
#define ADC_SCAN_CLR	 	 ADC_SCAN_CFG &= ~0x01								//ADC扫描关闭，				bit[0],0为关闭，硬件清零

#define ADC_IS_OPEN ((ADC_00 == TRUE) || (ADC_01 == TRUE) || (ADC_02 == TRUE) || (ADC_03 == TRUE) || (ADC_04 == TRUE) || \
					 (ADC_05 == TRUE) || (ADC_06 == TRUE))

#define OPENADC (((uchar)ADC_00)<<0	|((uchar)ADC_01)<<1	|((uchar)ADC_02)<<2	|((uchar)ADC_03)<<3	|((uchar)ADC_04)<<4	|\
				 ((uchar)ADC_05)<<5 |((uchar)ADC_06)<<6)

#define OPENADC_NUM (ADC_00 + ADC_01 + ADC_02 + ADC_03 + ADC_04 + ADC_05 + ADC_06)

#if ADC_IS_OPEN
#if ADC_ADJUST_SWITCH
extern void  ADC_Adjust(void);
#endif
extern void ADC_Init(void);

#if (ADC_MODE == 1)
extern uint Get_ADC(uchar adc_ch);
#endif

extern ulong xdata raw_adc_avg3;
extern uint xdata raw_adc_avg_count3;
extern bit adc_scan_done;
#endif


#if ADC_IS_OPEN
extern void ADC_Delay_us(unsigned int us);
extern unsigned char ADC_Obtain(unsigned char adc_channel);
extern unsigned char ADC_Data_Deal(unsigned char xdata *data_array, unsigned char raw_count, unsigned char adc_noise);
extern unsigned char Sort(unsigned char *data_array, unsigned char raw_count);

//ADC处理相关变量
extern unsigned char xdata ADC_Tem[];
extern unsigned char xdata ADC_AVG_Base[];
extern unsigned char xdata ADC_AVG_Base_Flag;
extern unsigned char xdata channel_get;

#if ADC_MODE
extern bit ADC_Start_Flag;
extern uint  xdata ADC_Rest_Max_Count;
extern uint  xdata ADC_Start_Count;
extern void ADC_Reset_Count(void);
#endif

#endif

#endif