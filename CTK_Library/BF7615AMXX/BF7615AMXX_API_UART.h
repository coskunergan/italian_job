#ifndef __BF7615AMXX_API_UART_H__
#define __BF7615AMXX_API_UART_H__


#define UART0_EN							1	// 1:使能编译，0:不使能编译
#define UART0_PORT 						UART0_PC//选择UART0映射到UART0A_PE4/5(RXD,TXD),UART0B_PF4/5(RXD,TXD),UART0C_PC4/5(RXD,TXD)
#define UART0_CFG_BAUD_RATE   9600 // 波特率选择2400/4800/9600/14400/19200/38400/57600/115200

#define UART1_EN							0	// 1:使能编译，0:不使能编译
#define UART1_PORT 						UART1_PC//选择UART1映射到UART1A_PH4/5(RXD,TXD),UART1B_PC6/7(RXD,TXD)
#define UART1_CFG_BAUD_RATE   9600 // 波特率选择2400/4800/9600/14400/19200/38400/57600/115200


#define UART0_MUDULE_EN 	0x40//使能UAERT0模块
#define UART0_MULTI 			0x10//使能多处理器通信
#define UART0_RE_EN 			0x20//开启接收使能
#define UART0_STOP_BIT 		0x08//停止位;1:2位；0：1位
#define UART0_SEND_MODE 	0x04//发送数据模式bit[3]：0：八位模式：1：9位模式模式
#define UART0_ODD_EVEN_EN 0x02//奇偶校验使能1：开启奇偶校验；0:关闭奇偶校验
#define UART0_ODD_EVEN_SE 0x01//奇偶校验选择1：奇校验；0:偶校验

#define UART1_MUDULE_EN 	0x40//使能UAERT1模块
#define UART1_MULTI 			0x10//使能多处理器通信
#define UART1_RE_EN 			0x20//开启接收使能
#define UART1_STOP_BIT 		0x08//停止位;1:2位；0：1位
#define UART1_SEND_MODE 	0x04//发送数据模式bit[3]：0：八位模式：1：9位模式模式
#define UART1_ODD_EVEN_EN 0x02//奇偶校验使能1：开启奇偶校验；0:关闭奇偶校验
#define UART1_ODD_EVEN_SE 0x01//奇偶校验选择1：奇校验；0:偶校验



#define UART0_RX_EN 	0x04
#define UART0_TX_EN 	0x08
#define UART0_RI 			0x08
#define UART0_TI 			0x10
#define UART0_PE 			0x01
#define UART0_PF 			0x02
#define UART0_PC 			0x00


#define UART1_RX_EN 	0x04
#define UART1_TX_EN 	0x08
#define UART1_RI 			0x08
#define UART1_TI 			0x10
#define UART1_PH 			0x01
#define UART1_PC 			0x00

#define CFG_BUSCLK    24   // BUSCLK频率

#define _CFG_BUSCLK (CFG_BUSCLK * 1e6)

#define M_HEX_OF_BR(br)     (_CFG_BUSCLK/(16.0*br))


#define UART0_PORT_SET(x) {REG_ADDR = 0x34;REG_DATA &= ~(0x60);REG_DATA |= (0x60&(x<<5));}//串口功能映射选择0-为选择PC4/5为串口，1选择PE4/5为串口，2/3选择PF3/4为串口
#define UART0_ON_OFF(x) {UART0_CON1 &= ~(0x40);UART0_CON1 |= (0x40&(x<<6));}//UAERT模块开关,1为开，0为关
#define UART0_IE_SET IEN2 |= 0x04													//开UART中断使能
#define UART0_IE_CLR IEN2 &= ~0x04												//关UART中断使能
#define UART0_IP_SET IPL2 |= 0x04													//设置UART中断优先级为高
#define UART0_IP_CLR IPL2 &= ~0x04												//设置UART中断优先级为低
#define UART0_INT_FLAG_CLR IRCON2 &= ~0x04								// 清除UART中断标志位

#define UART1_PORT_SET(x) {REG_ADDR = 0x34;REG_DATA &= ~(0x80);REG_DATA |= (0x80&(x<<7));}//串口功能映射选择0-为选择PC6/7为串口，1选择PH4/5为串口
#define UART1_ON_OFF(x) 	{UART1_CON1 &= ~(0x40);UART1_CON1 |= (0x40&(x<<6));}//UAERT模块开关,1为开，0为关
#define UART1_IE_SET IEN2 |= 0x08													//开UART中断使能
#define UART1_IE_CLR IEN2 &= ~0x08												//关UART中断使能
#define UART1_IP_SET IPL2 |= 0x08													//设置UART中断优先级为高
#define UART1_IP_CLR IPL2 &= ~0x08												//设置UART中断优先级为低
#define UART1_INT_FLAG_CLR IRCON2 &= ~0x08								// 清除UART中断标志位


#if(UART0_EN == 1)
// 配置宏定义
extern void UART0_Init(void);
extern void UART0_Send_Word(unsigned int willSendWord);
extern void UART0_Send_Byte(unsigned char willSendByte);
extern void UART0_Send_NByte(uchar n, uchar *nSendByte);
#endif


#if(UART1_EN == 1)
// 配置宏定义
extern void UART1_Init(void);
extern void UART1_Send_Word(unsigned int willSendWord);
extern void UART1_Send_Byte(unsigned char willSendByte);
extern void UART1_Send_NByte(uchar n, uchar *nSendByte);
#endif

#if ((UART0_EN == 1)||(UART1_EN == 1))

extern uchar UART_Rece_Check(uchar n, uchar *nCheckByte1, uchar *nCheckByte2);

#endif

#endif