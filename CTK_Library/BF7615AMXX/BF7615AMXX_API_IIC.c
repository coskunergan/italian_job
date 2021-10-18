#include ".\CTK_Library\Config.h"
#if IICS_EN
uint data  IICS_Soft_Cnt = 0;
uint xdata SCLEN_SoftCnt = 0;
#endif


#if (TRACEMODE==1)
#pragma message "编译,TRACEMODE功能"
//-----------------------------------------------------------------//
//函数名称： void Trace_Mode_IIC_ISR_PA() interrupt 10
//函数功能： PA口IIC中断子函数
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
#if SNS_NUM
void Trace_Mode_IIC_ISR_PA() interrupt 10
{
    uchar tmp;
    EA = 0;
    IIC_INT_FLAG_CLR;//清除IIC中断标志位
    if(IICS_WCOL) //写冲突标志位
    {
        IICS_WCOL_CLR;
    }
    if(IICS_RECOV) //读冲突标志位
    {

        IICS_RECOV_CLR;
        tmp = IICBUF;
    }
    if(IICS_AD == 0) //是地址
    {

        if(IICS_RW)//主机读
        {
            ReadCnt = 0;
            OddCheck = 0;
            DataNum = 0;

            TraceMode_Master_Read_Data(&raw_data[0], &base_line[0], keys_flag);

            SCLEN_SET;
        }
        else //主机写
        {
            tmp = IICBUF;
        }
    }
    else
    {
        if(IICS_RW) //主机读
        {
            TraceMode_Master_Read_Data(&raw_data[0], &base_line[0], keys_flag);
            SCLEN_SET;
        }
        else//主机写
        {

            if(IICS_BF)
            {
                TraceMode_Master_Write_Data();
            }
        }
    }
    SCLEN_SET;
    EA = 1;
}
#endif
#endif


#if IICS_EN
#if (TRACEMODE==0)
#pragma message "编译,IIC从机功能"
//-----------------------------------------------------------------//
//函数名称： void IIC_Slave_Init(uchar IICSlaveAddr,uchar iic_port)
//函数功能： IIC从机初始化
//输入参数： uchar IICSlaveAddr:IIC从机地址;,uchar iic_port://IIC功能映射选择0-为选择PC4/5为IIC通信口，1选择PE4/5为IIC通信口
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void IIC_Slave_Init(uchar IICSlaveAddr, uchar iic_port)
{
    EA = 0;//关总中断；；
    IIC_IP_SET; //设置IIC中断优先级为高，根据实际应运设置优先级
    IIC_INT_FLAG_CLR;//清除IIC中断标志位
    if(iic_port == 1)
    {
        SET_PE4_PU_ON;//开启上拉
        SET_PE5_PU_ON;//开启上拉

        SET_PE4_IO_IN;
        SET_PE5_IO_IN;
        IIC_PORT_SET(iic_port);
    }
    else
    {
        SET_PC4_PU_ON;//开启上拉
        SET_PC5_PU_ON;//开启上拉

        SET_PC4_IO_IN;
        SET_PC5_IO_IN;
        IIC_PORT_SET(iic_port);
    }

    IICADD = IICSlaveAddr;//设置IIC从机地址；
    IICSTAT = 0x00;//清除IIC状态寄存器；

    IICCON |= IIC_EN;//IIC工作使能
    IICCON |= (IIC_SR);//IIC转换速率适应100K
    IICCON |= IIC_SCLEN;//SLC时钟正常工作
    IICCON &= (~IIC_W_SCL_EN);//不使能写拉低,根据IIC主机读写时序设置
    IICCON |= (IIC_R_SCL_EN);//使能读拉低，根据IIC主机读写时序设置
    IIC_IE_SET; //开IIC中断使能

    EA = 1;//开总中断；
}
//-----------------------------------------------------------------//
//函数名称： void Master_Read_Data()
//函数功能： 将发送的数据写入IICBUF
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void Master_Read_Data()
{
    uchar tmp;
    tmp = IIC_Send[IIC_Send_Count];
    IICBUF = tmp;
    IIC_Send_Count++;
    SCLEN_SET;
    if(IIC_Send_Count == 1)
    {
        IIC_Send_Count = 0;
    }
}
//-----------------------------------------------------------------//
//函数名称： void Master_Write_Data()
//函数功能： 从IICBUF读取数据
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void Master_Write_Data()
{
    uchar tmp;
    tmp = IICBUF;
}
//-----------------------------------------------------------------//
//函数名称： void IIC_ISR_PA() interrupt 10
//函数功能： PA口IIC中断子函数
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void IIC_ISR_PA() interrupt 10
{
    uchar tmp;
    IIC_INT_FLAG_CLR;//清除IIC中断标志位

    if(IICS_WCOL) //写冲突标志位
    {
        IICS_WCOL_CLR;
    }
    if(IICS_RECOV) //读冲突标志位
    {
        IICS_RECOV_CLR;
        tmp = IICBUF;
    }
    if(IICS_AD == 0) //是地址
    {

        if(IICS_RW) //主机读
        {

            Master_Read_Data();
            SCLEN_SET;
        }
        else //主机写
        {
            tmp = IICBUF;
        }
    }
    else
    {
        if(IICS_RW) //主机读
        {
            Master_Read_Data();
            SCLEN_SET;
        }
        else//主机写
        {
            if(IICS_BF)
            {
                Master_Write_Data();
            }
        }
    }
    SCLEN_SET;
}

#endif
#endif//PA_SLAVE
