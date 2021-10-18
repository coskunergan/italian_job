#include ".\CTK_Library\Config.h"


#if ((UART0_EN == 1)||(UART1_EN == 1))
/****************************************************************/
//函数名：uchar UART_Rece_Check(uchar n,uchar *nSendByte)
//功  能：UART接送校验
//参  数：uchar n:接送校验字节数；uchar *nSendByte：发送数据指针
//返回值：uchar 返回校验值
/****************************************************************/

uchar UART_Rece_Check(uchar n, uchar *nCheckByte1, uchar *nCheckByte2)
{
    uchar i = 0;
    for(i = 0; i < n; i++)
    {
        if((*(nCheckByte1 + i)) != (*(nCheckByte2 + i)))
        {
            return 1;
        }
    }
    return 0;
}
#endif

#if UART0_EN
#pragma message "编译,UART0功能"
/****************************************************************/
//函数名：void UART0_Send_NByte(uchar n,uchar *nSendByte)
//功  能：UART0发送N BYTES
//参  数：uchar n:发送字节数；uchar *nSendByte：发送数据指针
//返回值：无
/****************************************************************/

void UART0_Send_NByte(uchar n, uchar *nSendByte)
{
    uchar i = 0;
    for(i = 0; i < n; i++)
    {
        UART0_Send_Byte(*(nSendByte + i));
    }
}
#endif

#if UART1_EN
#pragma message "编译,UART1功能"
/****************************************************************/
//函数名：void UART1_Send_NByte(uchar n,uchar *nSendByte)
//功  能：UART1发送N BYTES
//参  数：uchar n:发送字节数；uchar *nSendByte：发送数据指针
//返回值：无
/****************************************************************/

void UART1_Send_NByte(uchar n, uchar *nSendByte)
{
    uchar i = 0;
    for(i = 0; i < n; i++)
    {
        UART1_Send_Byte(*(nSendByte + i));
    }
}
#endif


#if (UART0_EN == 1)




//-----------------------------------------------------------------//
//函数名称： void UART0_Init(void)
//函数功能： UART0初始化
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void UART0_Init(void)
{
    EA = 0;//关总中断；
    UART0_IP_SET;//设置UART0中断优级为高，根据实际应运设置优先级
    UART0_INT_FLAG_CLR;//清除UART0中断标志
    UART0_PORT_SET(UART0_PORT);//UART_PC(RXD0C-TXD0C)映射为PC4/5为串口，UART_PE(RXD0A-TXD0A)射为PE4/5为串口，UART_PF(RXD0B-TXD0B)射为PF4/5为串口

#if (UART0_PORT == UART0_PC)
    SET_PC4_PU_ON;//开启上拉
    SET_PC5_PU_ON;//开启上拉

    SET_PC4_IO_IN;//设置RXD0为输入
    SET_PC5_IO_OUT;//设置TXD0为输出
#elif(UART0_PORT == UART0_PE)
    SET_PE4_PU_ON;//开启上拉
    //	SET_PE5_PU_ON;//开启上拉

    SET_PE4_IO_IN;//设置RXD0为输入
//		SET_PE5_IO_OUT;//设置TXD0为输出
#elif(UART0_PORT == UART0_PF)
    SET_PF4_PU_ON;//开启上拉
    SET_PF5_PU_ON;//开启上拉

    SET_PF4_IO_IN;//设置RXD0为输入
    SET_PF5_IO_OUT;//设置TXD0为输出
#else

#endif

    UART0_BDL = (uchar)M_HEX_OF_BR(UART0_CFG_BAUD_RATE);//设置波特率=BUSCLK/(16*(UART0_BDH[0:1],UART0_BDL))
    UART0_CON2 = ((((uint)(M_HEX_OF_BR(UART0_CFG_BAUD_RATE))) >> 8) & 0x03); //设置UART0_BDH[0:1]高两位
    UART0_CON2 &= (~UART0_TX_EN);//发送中断使能，0为禁止发送中断，1为允许发送中断
    UART0_CON2 |= (UART0_RX_EN);//接收中断使能，0为禁止接收中断，1为允许接收中断
    UART0_CON1 |= (UART0_MUDULE_EN);//使能UAERT0模块
    UART0_CON1 &= (~UART0_MULTI);//1:使能多处理器通信,0:不使能多处理器通信
    UART0_CON1 |= (UART0_RE_EN);//开启接收使能
    UART0_CON1 &= (~UART0_SEND_MODE); //发送数据模式bit[3]：0：八位模式：1：9位模式模式
    UART0_CON1 |= (UART0_STOP_BIT);//停止位;1:2位；0：1位
    UART0_CON1 &= (~UART0_ODD_EVEN_EN);//奇偶校验使能1：开启奇偶校验；0:关闭奇偶校验
    UART0_CON1 |= (UART0_ODD_EVEN_SE);//奇偶校验选择1：奇校验；0:偶校验
    UART0_STATE &= ((~UART0_RI) & (~UART0_TI)); //清除接收中断标志位//清除发送中断标志位
    UART0_IE_SET;//开UART中断使能
    EA = 1;//开总中断
}

#pragma disable
void UART0_Send_Word(uint willSendWord)
{
    UART0_STATE = 0x0F;//清除发送中断标志位，发送8位模式


    UART0_BUF = willSendWord >> 8;

    while(!(UART0_STATE & UART0_TI));
    UART0_STATE = 0x0F;//清除发送中断标志位，发送8位模式

    UART0_BUF = (uchar)willSendWord;

    while(!(UART0_STATE & UART0_TI));
    UART0_STATE = 0x0F;//清除发送中断标志位，发送8位模式
}

#pragma disable
void UART0_Send_Byte(uchar willSendByte)
{
    UART0_STATE = 0x0F;//清除发送中断标志位，发送8位模式
    UART0_BUF = willSendByte;

    while(!(UART0_STATE & UART0_TI));

    UART0_STATE = 0x0F;//清除发送中断标志位，发送8位模式
}


/* 串口0中断服务子程序 */
void UART0_ISR() interrupt 17
{
    unsigned char temp;
    UART0_INT_FLAG_CLR;//清除UART0中断标志
    if((UART0_STATE & UART0_RI))
    {
        UART0_STATE = 0x17;//清除接收中断标志位，发送8位模式
        temp = UART0_BUF;
    }
    if((UART0_STATE & 0x01))
    {
        UART0_STATE = 0x1E;//奇偶校验错误
    }
    if((UART0_STATE & 0x02))
    {
        UART0_STATE = 0x1D;//帧错误
    }
    if((UART0_STATE & 0x04))
    {
        UART0_STATE = 0x1B;//接收溢出
    }
    if((UART0_STATE & 0x10))
    {
        UART0_STATE = 0x0F;//清除发送中断标志
    }

}

#endif

#if (UART1_EN == 1)




//-----------------------------------------------------------------//
//函数名称： void UART1_Init(void)
//函数功能： UART1初始化
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void UART1_Init(void)
{
    EA = 0;//关总中断；
    UART1_IP_SET;//设置UART0中断优级为高，根据实际应运设置优先级
    UART1_INT_FLAG_CLR;//清除UART0中断标志
    UART1_PORT_SET(UART1_PORT);//串口功能映射选择0-为选择PC6/7为串口，1选择PH4/5为串口

#if (UART1_PORT == UART1_PH)
    SET_PH4_PU_ON;//开启上拉
    SET_PH5_PU_ON;//开启上拉

    SET_PH4_IO_IN;//设置RXD0为输入
    SET_PH5_IO_OUT;//设置TXD0为输出
#elif(UART1_PORT == UART1_PC)
    SET_PC6_PU_ON;//开启上拉
    SET_PC7_PU_ON;//开启上拉

    SET_PC6_IO_IN;//设置RXD0为输入
    SET_PC7_IO_OUT;//设置TXD0为输出
#else

#endif

    UART1_BDL = (uchar)M_HEX_OF_BR(UART1_CFG_BAUD_RATE);//设置波特率=BUSCLK/(16*(UART1_BDH[0:1],UART1_BDL))
    UART1_CON2 = ((((uint)(M_HEX_OF_BR(UART1_CFG_BAUD_RATE))) >> 8) & 0x03); //设置UART1_BDH[0:1]高两位
    UART1_CON2 &= (~UART1_TX_EN);//发送中断使能，0为禁止发送中断，1为允许发送中断
    UART1_CON2 |= (UART1_RX_EN); //接收中断使能，0为禁止接收中断，1为允许接收中断
    UART1_CON1 |= (UART1_MUDULE_EN);//使能UAERT0模块
    UART1_CON1 &= (~UART1_MULTI);//1:使能多处理器通信,0:不使能多处理器通信
    UART1_CON1 |= (UART1_RE_EN);//开启接收使能
    UART1_CON1 &= (~UART1_SEND_MODE); //发送数据模式bit[3]：0：八位模式：1：9位模式模式
    UART1_CON1 |= (UART1_STOP_BIT);//停止位;1:2位；0：1位
    UART1_CON1 &= (~UART1_ODD_EVEN_EN);//奇偶校验使能1：开启奇偶校验；0:关闭奇偶校验
    UART1_CON1 |= (UART1_ODD_EVEN_SE);//奇偶校验选择1：奇校验；0:偶校验
    UART1_STATE &= ((~UART1_RI) & (~UART1_TI)); //清除接收中断标志位//清除发送中断标志位
    UART1_IE_SET;//开UART中断使能
    EA = 1;//开总中断
}

#pragma disable
void UART1_Send_Word(uint willSendWord)
{
    UART1_STATE = 0x0F;//清除发送中断标志位，发送8位模式

    UART1_BUF = willSendWord >> 8;

    while(!(UART1_STATE & UART1_TI));
    UART1_STATE = 0x0F;//清除发送中断标志位，发送8位模式

    UART1_BUF = (uchar)willSendWord;

    while(!(UART1_STATE & UART1_TI));
    UART1_STATE = 0x0F;//清除发送中断标志位，发送8位模式
}

#pragma disable
void UART1_Send_Byte(uchar willSendByte)
{
    UART1_STATE = 0x0F;//清除发送中断标志位，发送8位模式
    UART1_BUF = willSendByte;

    while(!(UART1_STATE & UART1_TI));
    UART1_STATE = 0x0F;//清除发送中断标志位，发送8位模式
}


/* 串口1中断服务子程序 */
void UART1_ISR() interrupt 18
{
    unsigned char temp;
    UART1_INT_FLAG_CLR;//清除UART1中断标志
    if((UART1_STATE & UART1_RI))
    {
        UART1_STATE = 0x17;//清除接收中断标志位，发送8位模式
        temp = UART1_BUF;
    }
    if((UART1_STATE & 0x01))
    {
        UART1_STATE = 0x1E;//奇偶校验错误
    }
    if((UART1_STATE & 0x02))
    {
        UART1_STATE = 0x1D;//帧错误
    }
    if((UART1_STATE & 0x04))
    {
        UART1_STATE = 0x1B;//接收溢出
    }
    if((UART1_STATE & 0x10))
    {
        UART1_STATE = 0x0F;//清除发送中断标志
    }

}
#endif
