//**********************************************************************************
//********************   copyright(c) 2020, company   **************************
//************************    All rights reserved    *******************************
//*****************************  ---    ---  ************************************
//**********************************************************************************
//=========================================================================
//  Project Name : MCU02
//  File    Name : BF7615BMXX_XXXX.h
//  Date         : 2020.07.20
//  By           : xs
//  Version      : V1.0
//=========================================================================


#ifndef __BF7615BMXX_XXXX_H__
#define __BF7615BMXX_XXXX_H__
/*  ----------------BYTE Register------------------  */
sfr	DATAB					= 0x80;
sfr	SP						= 0x81;
sfr	DPL						= 0x82;
sfr	DPH						= 0x83;
sfr	TIMER3_CFG				= 0x84;
sfr	TIMER3_SET_H			= 0x85;
sfr	TIMER3_SET_L			= 0x86;
sfr	PCON					= 0x87;
sfr	TCON					= 0x88;
sfr	TMOD					= 0x89;
sfr	TL0						= 0x8A;
sfr	TL1						= 0x8B;
sfr	TH0						= 0x8C;
sfr	TH1						= 0x8D;
sfr	SOFT_RST				= 0x8E;
sfr	DATAC					= 0x90;
sfr	WDT_CTRL				= 0x91;
sfr	WDT_EN					= 0x92;
sfr	TIMER2_CFG				= 0x93;
sfr	TIMER2_SET_H			= 0x94;
sfr	TIMER2_SET_L			= 0x95;
sfr	REG_ADDR			= 0x96;
sfr	REG_DATA			= 0x97;
sfr	SCI_S1				= 0x98;//20-07-27
sfr	PWM0_L_L			= 0x99;
sfr	PWM0_L_H			= 0x9A;
sfr	PWM0_H_L			= 0x9B;
sfr	PWM0_H_H			= 0x9C;
sfr	PWM1_L_L			= 0x9D;
sfr	PWM1_L_H			= 0x9E;
sfr	PWM1_H_L			= 0x9F;
sfr	P2_XH					= 0xA0;//若使用到MOVX @Ri,A指令时，操作pdata区时，P2_XH需要清0
sfr	PWM1_H_H			= 0xA1;
sfr	PWM2_L_L			= 0xA2;
sfr	PWM2_L_H			= 0xA3;
sfr	PWM2_H_L			= 0xA4;
sfr	PWM2_H_H			= 0xA5;
sfr	PWM3_L_L			= 0xA6;
sfr	PWM3_L_H			= 0xA7;
sfr	IEN0					= 0xA8;
sfr	PWM3_H_L			= 0xA9;
sfr	PWM3_H_H			= 0xAA;
sfr	CSD_RAWDATAL	= 0xAB;
sfr	CSD_RAWDATAH	= 0xAC;
sfr	SYS_CLK_CFG		= 0xAD;
sfr	INT_PE_STAT		= 0xAE;
sfr	SCAN_START		= 0xAF;
sfr	DATAE					= 0xB0;
sfr	DP_CON				= 0xB1;
sfr	DP_MODE				= 0xB2;
sfr	SCAN_WIDTH		= 0xB3;
sfr	LED2_WIDTH		= 0xB4;
sfr	SPI_CFG1			= 0xB5;//20-07-27
sfr	SPI_CFG2			= 0xB6;//20-07-27
sfr	IPL0					= 0xB8;
sfr	DP_CON1				= 0xB9;
sfr	SCI_C2				= 0xBA;//20-07-27
sfr	SCI_C3				= 0xBB;//20-07-27
sfr	SCI_S2				= 0xBC;//20-07-27
sfr	SCI_D					= 0xBD;//20-07-27
sfr	SPI_STATE		= 0xBE;//20-07-27
sfr	SPI_SPID			= 0xBF;//20-07-27
sfr	DATAF					= 0xC0;
sfr	ADC_SPT				= 0xC1;
sfr	SCI_INT_CLR		= 0xC2;//20-07-27
sfr	ADC_SCAN_CFG	= 0xC3;
sfr	ADCCKC				= 0xC4;
sfr	ADC_RDATAH		= 0xC5;
sfr	ADC_RDATAL		= 0xC6;
sfr	EXINT_STAT		= 0xC7;
sfr	DATAG					= 0xC8;
sfr	CSD_START			= 0xC9;
sfr	PULL_I_SEL		= 0xCA;
sfr	SNS_SCAN_CFG1	= 0xCB;
sfr	SNS_SCAN_CFG2	= 0xCC;
sfr	SNS_SCAN_CFG3	= 0xCD;
sfr	SPROG_ADDR_H	= 0xCE;
sfr	SPROG_ADDR_L	= 0xCF;
sfr	PSW						= 0xD0;
sfr	SPROG_DATA		= 0xD1;
sfr	SPROG_CMD			= 0xD2;
sfr	SPROG_TIM			= 0xD3;
sfr	SPROG_RDATA		= 0xD4;
sfr	INT_POBO_STAT	= 0xD5;
sfr	UART1_BDL			= 0xD6;
sfr	UART1_CON1		= 0xD7;
sfr	DATAH					= 0xD8;
sfr	UART1_CON2		= 0xD9;
sfr	UART1_STATE		= 0xDA;
sfr	UART1_BUF			= 0xDB;
sfr	UART0_BDL			= 0xDC;
sfr	UART0_CON1		= 0xDD;
sfr	UART0_CON2		= 0xDE;
sfr	UART0_STATE		= 0xDF;
sfr	ACC						= 0xE0;
sfr	IRCON2				= 0xE1;
sfr	UART0_BUF			= 0xE2;
sfr	IICADD				= 0xE3;
sfr	IICBUF				= 0xE4;
sfr	IICCON				= 0xE5;
sfr	IEN1					= 0xE6;
sfr	IEN2					= 0xE7;
sfr	IICSTAT				= 0xE8;
sfr	IICBUFFER			= 0xE9;
sfr	TRISA					= 0xEA;
sfr	TRISB					= 0xEB;
sfr	TRISC					= 0xEC;
sfr	SCI_C1				= 0xED;//20-07-27
sfr	TRISE					= 0xEE;
sfr	TRISF					= 0xEF;
sfr	B							= 0xF0;
sfr	IRCON1				= 0xF1;
sfr	TRISG					= 0xF2;
sfr	IPL2					= 0xF4;
sfr	IPL1					= 0xF6;
sfr	TRISH					= 0xF7;
sfr	DATAA					= 0xF8;
sfr	PCD_BUF1			= 0xF9;
sfr	PCD_BUF2			= 0xFA;
sfr	PCD_CFG				= 0xFB;
sfr	PCD_CMD				= 0xFC;
sfr	PCD_CFG2			= 0xFD;
sfr	PCD_BIT_ER		= 0xFE;
sfr	PCD_CFG3			= 0xFF;
/*  ----------------BYTE Register------------------  */

/*  ----------------Bit Register------------------  */

/*  DATAA  */
sbit PA0  = DATAA ^ 0;
sbit PA1  = DATAA ^ 1;
sbit PA2  = DATAA ^ 2;
sbit PA3  = DATAA ^ 3;


/*  DATAB  */
sbit PB0  = DATAB ^ 0;
sbit PB1  = DATAB ^ 1;
sbit PB2  = DATAB ^ 2;
sbit PB3  = DATAB ^ 3;
sbit PB4  = DATAB ^ 4;
sbit PB5  = DATAB ^ 5;
sbit PB6  = DATAB ^ 6;
sbit PB7  = DATAB ^ 7;

/*  TCON  */
sbit IE0  = TCON ^ 1;
sbit IE1  = TCON ^ 3;
sbit TR0  = TCON ^ 4;
sbit TF0  = TCON ^ 5;
sbit TR1  = TCON ^ 6;
sbit TF1  = TCON ^ 7;


/*  DATAC  */
sbit PC0  = DATAC ^ 0;
sbit PC1  = DATAC ^ 1;
sbit PC2  = DATAC ^ 2;
sbit PC3  = DATAC ^ 3;
sbit PC4  = DATAC ^ 4;
sbit PC5  = DATAC ^ 5;
sbit PC6  = DATAC ^ 6;
sbit PC7  = DATAC ^ 7;

/*  IEN0  */
sbit EX0  = IEN0 ^ 0;
sbit ET0  = IEN0 ^ 1;
sbit EX1  = IEN0 ^ 2;
sbit ET1  = IEN0 ^ 3;
sbit EA  	= IEN0 ^ 7;


/*  DATAE  */
sbit PE0  = DATAE ^ 0;
sbit PE1  = DATAE ^ 1;
sbit PE2  = DATAE ^ 2;
sbit PE3  = DATAE ^ 3;
sbit PE4  = DATAE ^ 4;
sbit PE5  = DATAE ^ 5;
sbit PE6  = DATAE ^ 6;
sbit PE7  = DATAE ^ 7;


/*  IPL0  */
sbit PX0  = IPL0 ^ 0;
sbit PT0  = IPL0 ^ 1;
sbit PX2  = IPL0 ^ 2;
sbit PT1  = IPL0 ^ 3;

/*  DATAF  */
sbit PF0  = DATAF ^ 0;
sbit PF1  = DATAF ^ 1;
sbit PF2  = DATAF ^ 2;
sbit PF3  = DATAF ^ 3;
sbit PF4  = DATAF ^ 4;
sbit PF5  = DATAF ^ 5;
sbit PF6  = DATAF ^ 6;
sbit PF7  = DATAF ^ 7;

/*  DATAG  */
sbit PG0  = DATAG ^ 0;
sbit PG1  = DATAG ^ 1;
sbit PG2  = DATAG ^ 2;
sbit PG3  = DATAG ^ 3;



/*  PSW  */
sbit P   = PSW ^ 0;
sbit F1  = PSW ^ 1;
sbit OV  = PSW ^ 2;
sbit RS0 = PSW ^ 3;
sbit RS1 = PSW ^ 4;
sbit F0  = PSW ^ 5;
sbit AC  = PSW ^ 6;
sbit CY  = PSW ^ 7;


/*  DATAH  */
sbit PH0  = DATAH ^ 0;
sbit PH1  = DATAH ^ 1;
sbit PH2  = DATAH ^ 2;
sbit PH3  = DATAH ^ 3;
sbit PH4  = DATAH ^ 4;
sbit PH5  = DATAH ^ 5;
sbit PH6  = DATAH ^ 6;
sbit PH7  = DATAH ^ 7;

/*  IICSTAT  */
sbit IIC_RECOV  = IICSTAT ^ 0;
sbit IIC_WCOL  	= IICSTAT ^ 1;
sbit IIC_ACK 	 	= IICSTAT ^ 2;
sbit IIC_BF  		= IICSTAT ^ 3;
sbit IIC_AD  		= IICSTAT ^ 4;
sbit IIC_RW  		= IICSTAT ^ 5;
sbit IIC_STOP  	= IICSTAT ^ 6;
sbit IIC_START  = IICSTAT ^ 7;


/*  SCI_S1  */
sbit SCI_P  	= SCI_S1 ^ 0;
sbit SCI_F  	= SCI_S1 ^ 1;
sbit SCI_N  	= SCI_S1 ^ 2;
sbit SCI_RO 	= SCI_S1 ^ 3;
sbit SCI_I  	= SCI_S1 ^ 4;
sbit SCI_RI  	= SCI_S1 ^ 5;
sbit SCI_TF  	= SCI_S1 ^ 6;
sbit SCI_TE  	= SCI_S1 ^ 7;




/*  ----------------Bit Register------------------  */

/*  ----------------Bit Register------------------  */

/**********************PA¿Ú**********************/

#define SET_PA0_IO_IN REG_ADDR = 0x33;REG_DATA &= ~0x80;TRISA |= 0x01
#define SET_PA1_IO_IN TRISA |= 0x02
#define SET_PA2_IO_IN TRISA |= 0x04
#define SET_PA3_IO_IN TRISA |= 0x08

#define SET_PA0_IO_OUT REG_ADDR = 0x33;REG_DATA &= ~0x80;TRISA &= ~0x01
#define SET_PA1_IO_OUT TRISA &= ~0x02
#define SET_PA2_IO_OUT TRISA &= ~0x04
#define SET_PA3_IO_OUT TRISA &= ~0x08

#define SET_PA0_L DATAA &= ~0x01
#define SET_PA1_L DATAA &= ~0x02
#define SET_PA2_L DATAA &= ~0x04
#define SET_PA3_L DATAA &= ~0x08

#define SET_PA0_H DATAA |= 0x01
#define SET_PA1_H DATAA |= 0x02
#define SET_PA2_H DATAA |= 0x04
#define SET_PA3_H DATAA |= 0x08

#define GET_PA0 (DATAA&0x01)
#define GET_PA1 (DATAA&0x02)
#define GET_PA2 (DATAA&0x04)
#define GET_PA3 (DATAA&0x08)

#define SET_PA0_PU_ON REG_ADDR = 0x17;REG_DATA |= 0x01
#define SET_PA1_PU_ON REG_ADDR = 0x17;REG_DATA |= 0x02
#define SET_PA2_PU_ON REG_ADDR = 0x17;REG_DATA |= 0x04
#define SET_PA3_PU_ON REG_ADDR = 0x17;REG_DATA |= 0x08

#define SET_PA0_PU_OFF REG_ADDR = 0x17;REG_DATA &= ~0x01
#define SET_PA1_PU_OFF REG_ADDR = 0x17;REG_DATA &= ~0x02
#define SET_PA2_PU_OFF REG_ADDR = 0x17;REG_DATA &= ~0x04
#define SET_PA3_PU_OFF REG_ADDR = 0x17;REG_DATA &= ~0x08

/**********************PA¿Ú**********************/

/**********************PB¿Ú**********************/

#define SET_PB0_IO_IN TRISB |= 0x01
#define SET_PB1_IO_IN TRISB |= 0x02
#define SET_PB2_IO_IN REG_ADDR = 0x26;REG_DATA &= ~0x01;TRISB |= 0x04
#define SET_PB3_IO_IN REG_ADDR = 0x26;REG_DATA &= ~0x02;TRISB |= 0x08
#define SET_PB4_IO_IN REG_ADDR = 0x33;REG_DATA &= ~0x01;REG_ADDR = 0x26;REG_DATA &= ~0x04;TRISB |= 0x10
#define SET_PB5_IO_IN REG_ADDR = 0x33;REG_DATA &= ~0x08;REG_ADDR = 0x26;REG_DATA &= ~0x08;TRISB |= 0x20
#define SET_PB6_IO_IN REG_ADDR = 0x33;REG_DATA &= ~0x02;REG_ADDR = 0x26;REG_DATA &= ~0x10;TRISB |= 0x40
#define SET_PB7_IO_IN REG_ADDR = 0x33;REG_DATA &= ~0x10;REG_ADDR = 0x26;REG_DATA &= ~0x20;TRISB |= 0x80

#define SET_PB0_IO_OUT TRISB &= ~0x01
#define SET_PB1_IO_OUT TRISB &= ~0x02
#define SET_PB2_IO_OUT REG_ADDR = 0x26;REG_DATA &= ~0x01;TRISB &= ~0x04
#define SET_PB3_IO_OUT REG_ADDR = 0x26;REG_DATA &= ~0x02;TRISB &= ~0x08
#define SET_PB4_IO_OUT REG_ADDR = 0x33;REG_DATA &= ~0x01;REG_ADDR = 0x26;REG_DATA &= ~0x04;TRISB &= ~0x10
#define SET_PB5_IO_OUT REG_ADDR = 0x33;REG_DATA &= ~0x08;REG_ADDR = 0x26;REG_DATA &= ~0x08;TRISB &= ~0x20
#define SET_PB6_IO_OUT REG_ADDR = 0x33;REG_DATA &= ~0x02;REG_ADDR = 0x26;REG_DATA &= ~0x10;TRISB &= ~0x40
#define SET_PB7_IO_OUT REG_ADDR = 0x33;REG_DATA &= ~0x10;REG_ADDR = 0x26;REG_DATA &= ~0x20;TRISB &= ~0x80

#define SET_PB0_L DATAB &= ~0x01
#define SET_PB1_L DATAB &= ~0x02
#define SET_PB2_L DATAB &= ~0x04
#define SET_PB3_L DATAB &= ~0x08
#define SET_PB4_L DATAB &= ~0x10
#define SET_PB5_L DATAB &= ~0x20
#define SET_PB6_L DATAB &= ~0x40
#define SET_PB7_L DATAB &= ~0x80

#define SET_PB0_H DATAB |= 0x01
#define SET_PB1_H DATAB |= 0x02
#define SET_PB2_H DATAB |= 0x04
#define SET_PB3_H DATAB |= 0x08
#define SET_PB4_H DATAB |= 0x10
#define SET_PB5_H DATAB |= 0x20
#define SET_PB6_H DATAB |= 0x40
#define SET_PB7_H DATAB |= 0x80

#define GET_PB0 (DATAB&0x01)
#define GET_PB1 (DATAB&0x02)
#define GET_PB2 (DATAB&0x04)
#define GET_PB3 (DATAB&0x08)
#define GET_PB4 (DATAB&0x10)
#define GET_PB5 (DATAB&0x20)
#define GET_PB6 (DATAB&0x40)
#define GET_PB7 (DATAB&0x80)

#define SET_PB0_PU_ON REG_ADDR = 0x18;REG_DATA |= 0x01
#define SET_PB1_PU_ON REG_ADDR = 0x18;REG_DATA |= 0x02
#define SET_PB2_PU_ON REG_ADDR = 0x18;REG_DATA |= 0x04
#define SET_PB3_PU_ON REG_ADDR = 0x18;REG_DATA |= 0x08
#define SET_PB4_PU_ON REG_ADDR = 0x18;REG_DATA |= 0x10
#define SET_PB5_PU_ON REG_ADDR = 0x18;REG_DATA |= 0x20
#define SET_PB6_PU_ON REG_ADDR = 0x18;REG_DATA |= 0x40
#define SET_PB7_PU_ON REG_ADDR = 0x18;REG_DATA |= 0x80

#define SET_PB0_PU_OFF REG_ADDR = 0x18;REG_DATA &= ~0x01
#define SET_PB1_PU_OFF REG_ADDR = 0x18;REG_DATA &= ~0x02
#define SET_PB2_PU_OFF REG_ADDR = 0x18;REG_DATA &= ~0x04
#define SET_PB3_PU_OFF REG_ADDR = 0x18;REG_DATA &= ~0x08
#define SET_PB4_PU_OFF REG_ADDR = 0x18;REG_DATA &= ~0x10
#define SET_PB5_PU_OFF REG_ADDR = 0x18;REG_DATA &= ~0x20
#define SET_PB6_PU_OFF REG_ADDR = 0x18;REG_DATA &= ~0x40
#define SET_PB7_PU_OFF REG_ADDR = 0x18;REG_DATA &= ~0x80

/**********************PB¿Ú**********************/

/**********************PC¿Ú**********************/

#define SET_PC0_IO_IN TRISC |= 0x01
#define SET_PC1_IO_IN TRISC |= 0x02
#define SET_PC2_IO_IN REG_ADDR = 0x33;REG_DATA &= ~0x04;TRISC |= 0x04
#define SET_PC3_IO_IN REG_ADDR = 0x33;REG_DATA &= ~0x20;TRISC |= 0x08
#define SET_PC4_IO_IN REG_ADDR = 0x26;REG_DATA &= ~0x40;TRISC |= 0x10
#define SET_PC5_IO_IN REG_ADDR = 0x26;REG_DATA &= ~0x80;TRISC |= 0x20
#define SET_PC6_IO_IN TRISC |= 0x40
#define SET_PC7_IO_IN TRISC |= 0x80

#define SET_PC0_IO_OUT TRISC &= ~0x01
#define SET_PC1_IO_OUT TRISC &= ~0x02
#define SET_PC2_IO_OUT REG_ADDR = 0x33;REG_DATA &= ~0x04;TRISC &= ~0x04
#define SET_PC3_IO_OUT REG_ADDR = 0x33;REG_DATA &= ~0x20;TRISC &= ~0x08
#define SET_PC4_IO_OUT REG_ADDR = 0x26;REG_DATA &= ~0x40;TRISC &= ~0x10
#define SET_PC5_IO_OUT REG_ADDR = 0x26;REG_DATA &= ~0x80;TRISC &= ~0x20
#define SET_PC6_IO_OUT TRISC &= ~0x40
#define SET_PC7_IO_OUT TRISC &= ~0x80

#define SET_PC0_L DATAC &= ~0x01
#define SET_PC1_L DATAC &= ~0x02
#define SET_PC2_L DATAC &= ~0x04
#define SET_PC3_L DATAC &= ~0x08
#define SET_PC4_L DATAC &= ~0x10
#define SET_PC5_L DATAC &= ~0x20
#define SET_PC6_L DATAC &= ~0x40
#define SET_PC7_L DATAC &= ~0x80

#define SET_PC0_H DATAC |= 0x01
#define SET_PC1_H DATAC |= 0x02
#define SET_PC2_H DATAC |= 0x04
#define SET_PC3_H DATAC |= 0x08
#define SET_PC4_H DATAC |= 0x10
#define SET_PC5_H DATAC |= 0x20
#define SET_PC6_H DATAC |= 0x40
#define SET_PC7_H DATAC |= 0x80

#define GET_PC0 (DATAC&0x01)
#define GET_PC1 (DATAC&0x02)
#define GET_PC2 (DATAC&0x04)
#define GET_PC3 (DATAC&0x08)
#define GET_PC4 (DATAC&0x10)
#define GET_PC5 (DATAC&0x20)
#define GET_PC6 (DATAC&0x40)
#define GET_PC7 (DATAC&0x80)

#define SET_PC0_PU_ON REG_ADDR = 0x19;REG_DATA |= 0x01
#define SET_PC1_PU_ON REG_ADDR = 0x19;REG_DATA |= 0x02
#define SET_PC2_PU_ON REG_ADDR = 0x19;REG_DATA |= 0x04
#define SET_PC3_PU_ON REG_ADDR = 0x19;REG_DATA |= 0x08
#define SET_PC4_PU_ON REG_ADDR = 0x19;REG_DATA |= 0x10
#define SET_PC5_PU_ON REG_ADDR = 0x19;REG_DATA |= 0x20
#define SET_PC6_PU_ON REG_ADDR = 0x19;REG_DATA |= 0x40
#define SET_PC7_PU_ON REG_ADDR = 0x19;REG_DATA |= 0x80

#define SET_PC0_PU_OFF REG_ADDR = 0x19;REG_DATA &= ~0x01
#define SET_PC1_PU_OFF REG_ADDR = 0x19;REG_DATA &= ~0x02
#define SET_PC2_PU_OFF REG_ADDR = 0x19;REG_DATA &= ~0x04
#define SET_PC3_PU_OFF REG_ADDR = 0x19;REG_DATA &= ~0x08
#define SET_PC4_PU_OFF REG_ADDR = 0x19;REG_DATA &= ~0x10
#define SET_PC5_PU_OFF REG_ADDR = 0x19;REG_DATA &= ~0x20
#define SET_PC6_PU_OFF REG_ADDR = 0x19;REG_DATA &= ~0x40
#define SET_PC7_PU_OFF REG_ADDR = 0x19;REG_DATA &= ~0x80


#define SET_PC4_OD_ON REG_ADDR = 0x25;REG_DATA |= 0x01
#define SET_PC5_OD_ON REG_ADDR = 0x25;REG_DATA |= 0x02

#define SET_PC4_OD_OFF REG_ADDR = 0x25;REG_DATA &= ~0x01
#define SET_PC5_OD_OFF REG_ADDR = 0x25;REG_DATA &= ~0x02

/**********************PC¿Ú**********************/

/**********************PD¿Ú*********************/

#define SET_PD0_IO_IN TRISD |= 0x01
#define SET_PD1_IO_IN TRISD |= 0x02
#define SET_PD2_IO_IN TRISD |= 0x04
#define SET_PD3_IO_IN TRISD |= 0x08
#define SET_PD4_IO_IN TRISD |= 0x10
#define SET_PD5_IO_IN TRISD |= 0x20
#define SET_PD6_IO_IN TRISD |= 0x40
#define SET_PD7_IO_IN TRISD |= 0x80

#define SET_PD0_IO_OUT TRISD &= ~0x01
#define SET_PD1_IO_OUT TRISD &= ~0x02
#define SET_PD2_IO_OUT TRISD &= ~0x04
#define SET_PD3_IO_OUT TRISD &= ~0x08
#define SET_PD4_IO_OUT TRISD &= ~0x10
#define SET_PD5_IO_OUT TRISD &= ~0x20
#define SET_PD6_IO_OUT TRISD &= ~0x40
#define SET_PD7_IO_OUT TRISD &= ~0x80

#define SET_PD0_L DATAD &= ~0x01
#define SET_PD1_L DATAD &= ~0x02
#define SET_PD2_L DATAD &= ~0x04
#define SET_PD3_L DATAD &= ~0x08
#define SET_PD4_L DATAD &= ~0x10
#define SET_PD5_L DATAD &= ~0x20
#define SET_PD6_L DATAD &= ~0x40
#define SET_PD7_L DATAD &= ~0x80

#define SET_PD0_H DATAD |= 0x01
#define SET_PD1_H DATAD |= 0x02
#define SET_PD2_H DATAD |= 0x04
#define SET_PD3_H DATAD |= 0x08
#define SET_PD4_H DATAD |= 0x10
#define SET_PD5_H DATAD |= 0x20
#define SET_PD6_H DATAD |= 0x40
#define SET_PD7_H DATAD |= 0x80

#define GET_PD0 (DATAD&0x01)
#define GET_PD1 (DATAD&0x02)
#define GET_PD2 (DATAD&0x04)
#define GET_PD3 (DATAD&0x08)
#define GET_PD4 (DATAD&0x10)
#define GET_PD5 (DATAD&0x20)
#define GET_PD6 (DATAD&0x40)
#define GET_PD7 (DATAD&0x80)

#define SET_PD0_PU_ON REG_ADDR = 0x1A;REG_DATA |= 0x01
#define SET_PD1_PU_ON REG_ADDR = 0x1A;REG_DATA |= 0x02
#define SET_PD2_PU_ON REG_ADDR = 0x1A;REG_DATA |= 0x04
#define SET_PD3_PU_ON REG_ADDR = 0x1A;REG_DATA |= 0x08
#define SET_PD4_PU_ON REG_ADDR = 0x1A;REG_DATA |= 0x10
#define SET_PD5_PU_ON REG_ADDR = 0x1A;REG_DATA |= 0x20
#define SET_PD6_PU_ON REG_ADDR = 0x1A;REG_DATA |= 0x40
#define SET_PD7_PU_ON REG_ADDR = 0x1A;REG_DATA |= 0x80

#define SET_PD0_PU_OFF REG_ADDR = 0x1A;REG_DATA &= ~0x01
#define SET_PD1_PU_OFF REG_ADDR = 0x1A;REG_DATA &= ~0x02
#define SET_PD2_PU_OFF REG_ADDR = 0x1A;REG_DATA &= ~0x04
#define SET_PD3_PU_OFF REG_ADDR = 0x1A;REG_DATA &= ~0x08
#define SET_PD4_PU_OFF REG_ADDR = 0x1A;REG_DATA &= ~0x10
#define SET_PD5_PU_OFF REG_ADDR = 0x1A;REG_DATA &= ~0x20
#define SET_PD6_PU_OFF REG_ADDR = 0x1A;REG_DATA &= ~0x40
#define SET_PD7_PU_OFF REG_ADDR = 0x1A;REG_DATA &= ~0x80

/**********************PD¿Ú**********************/

/**********************PE¿Ú*********************/

#define SET_PE0_IO_IN TRISE |= 0x01
#define SET_PE1_IO_IN TRISE |= 0x02
#define SET_PE2_IO_IN TRISE |= 0x04
#define SET_PE3_IO_IN TRISE |= 0x08
#define SET_PE4_IO_IN REG_ADDR = 0x27;REG_DATA &= ~0x01;TRISE |= 0x10
#define SET_PE5_IO_IN REG_ADDR = 0x27;REG_DATA &= ~0x02;TRISE |= 0x20
#define SET_PE6_IO_IN REG_ADDR = 0x27;REG_DATA &= ~0x04;TRISE |= 0x40
#define SET_PE7_IO_IN REG_ADDR = 0x27;REG_DATA &= ~0x08;TRISE |= 0x80

#define SET_PE0_IO_OUT TRISE &= ~0x01
#define SET_PE1_IO_OUT TRISE &= ~0x02
#define SET_PE2_IO_OUT TRISE &= ~0x04
#define SET_PE3_IO_OUT TRISE &= ~0x08
#define SET_PE4_IO_OUT REG_ADDR = 0x27;REG_DATA &= ~0x01;TRISE &= ~0x10
#define SET_PE5_IO_OUT REG_ADDR = 0x27;REG_DATA &= ~0x02;TRISE &= ~0x20
#define SET_PE6_IO_OUT REG_ADDR = 0x27;REG_DATA &= ~0x04;TRISE &= ~0x40
#define SET_PE7_IO_OUT REG_ADDR = 0x27;REG_DATA &= ~0x08;TRISE &= ~0x80

#define SET_PE0_L DATAE &= ~0x01
#define SET_PE1_L DATAE &= ~0x02
#define SET_PE2_L DATAE &= ~0x04
#define SET_PE3_L DATAE &= ~0x08
#define SET_PE4_L DATAE &= ~0x10
#define SET_PE5_L DATAE &= ~0x20
#define SET_PE6_L DATAE &= ~0x40
#define SET_PE7_L DATAE &= ~0x80

#define SET_PE0_H DATAE |= 0x01
#define SET_PE1_H DATAE |= 0x02
#define SET_PE2_H DATAE |= 0x04
#define SET_PE3_H DATAE |= 0x08
#define SET_PE4_H DATAE |= 0x10
#define SET_PE5_H DATAE |= 0x20
#define SET_PE6_H DATAE |= 0x40
#define SET_PE7_H DATAE |= 0x80

#define GET_PE0 (DATAE&0x01)
#define GET_PE1 (DATAE&0x02)
#define GET_PE2 (DATAE&0x04)
#define GET_PE3 (DATAE&0x08)
#define GET_PE4 (DATAE&0x10)
#define GET_PE5 (DATAE&0x20)
#define GET_PE6 (DATAE&0x40)
#define GET_PE7 (DATAE&0x80)

#define SET_PE0_PU_ON REG_ADDR = 0x1B;REG_DATA |= 0x01
#define SET_PE1_PU_ON REG_ADDR = 0x1B;REG_DATA |= 0x02
#define SET_PE2_PU_ON REG_ADDR = 0x1B;REG_DATA |= 0x04
#define SET_PE3_PU_ON REG_ADDR = 0x1B;REG_DATA |= 0x08
#define SET_PE4_PU_ON REG_ADDR = 0x1B;REG_DATA |= 0x10
#define SET_PE5_PU_ON REG_ADDR = 0x1B;REG_DATA |= 0x20
#define SET_PE6_PU_ON REG_ADDR = 0x1B;REG_DATA |= 0x40
#define SET_PE7_PU_ON REG_ADDR = 0x1B;REG_DATA |= 0x80

#define SET_PE0_PU_OFF REG_ADDR = 0x1B;REG_DATA &= ~0x01
#define SET_PE1_PU_OFF REG_ADDR = 0x1B;REG_DATA &= ~0x02
#define SET_PE2_PU_OFF REG_ADDR = 0x1B;REG_DATA &= ~0x04
#define SET_PE3_PU_OFF REG_ADDR = 0x1B;REG_DATA &= ~0x08
#define SET_PE4_PU_OFF REG_ADDR = 0x1B;REG_DATA &= ~0x10
#define SET_PE5_PU_OFF REG_ADDR = 0x1B;REG_DATA &= ~0x20
#define SET_PE6_PU_OFF REG_ADDR = 0x1B;REG_DATA &= ~0x40
#define SET_PE7_PU_OFF REG_ADDR = 0x1B;REG_DATA &= ~0x80

#define SET_PE4_OD_ON REG_ADDR  = 0x25;REG_DATA |= 0x04
#define SET_PE5_OD_ON REG_ADDR  = 0x25;REG_DATA |= 0x08

#define SET_PE4_OD_OFF REG_ADDR = 0x25;REG_DATA &= ~0x04
#define SET_PE5_OD_OFF REG_ADDR = 0x25;REG_DATA &= ~0x08

/**********************PE¿Ú**********************/

/**********************PF¿Ú*********************/

#define SET_PF0_IO_IN REG_ADDR = 0x27;REG_DATA &= ~0x10;TRISF |= 0x01
#define SET_PF1_IO_IN REG_ADDR = 0x27;REG_DATA &= ~0x20;TRISF |= 0x02
#define SET_PF2_IO_IN REG_ADDR = 0x27;REG_DATA &= ~0x40;TRISF |= 0x04
#define SET_PF3_IO_IN REG_ADDR = 0x27;REG_DATA &= ~0x80;TRISF |= 0x08
#define SET_PF4_IO_IN REG_ADDR = 0x28;REG_DATA &= ~0x01;TRISF |= 0x10
#define SET_PF5_IO_IN REG_ADDR = 0x28;REG_DATA &= ~0x02;TRISF |= 0x20
#define SET_PF6_IO_IN REG_ADDR = 0x28;REG_DATA &= ~0x04;TRISF |= 0x40
#define SET_PF7_IO_IN REG_ADDR = 0x28;REG_DATA &= ~0x08;TRISF |= 0x80

#define SET_PF0_IO_OUT REG_ADDR = 0x27;REG_DATA &= ~0x10;TRISF &= ~0x01
#define SET_PF1_IO_OUT REG_ADDR = 0x27;REG_DATA &= ~0x20;TRISF &= ~0x02
#define SET_PF2_IO_OUT REG_ADDR = 0x27;REG_DATA &= ~0x40;TRISF &= ~0x04
#define SET_PF3_IO_OUT REG_ADDR = 0x27;REG_DATA &= ~0x80;TRISF &= ~0x08
#define SET_PF4_IO_OUT REG_ADDR = 0x28;REG_DATA &= ~0x01;TRISF &= ~0x10
#define SET_PF5_IO_OUT REG_ADDR = 0x28;REG_DATA &= ~0x02;TRISF &= ~0x20
#define SET_PF6_IO_OUT REG_ADDR = 0x28;REG_DATA &= ~0x04;TRISF &= ~0x40
#define SET_PF7_IO_OUT REG_ADDR = 0x28;REG_DATA &= ~0x08;TRISF &= ~0x80

#define SET_PF0_L DATAF &= ~0x01
#define SET_PF1_L DATAF &= ~0x02
#define SET_PF2_L DATAF &= ~0x04
#define SET_PF3_L DATAF &= ~0x08
#define SET_PF4_L DATAF &= ~0x10
#define SET_PF5_L DATAF &= ~0x20
#define SET_PF6_L DATAF &= ~0x40
#define SET_PF7_L DATAF &= ~0x80

#define SET_PF0_H DATAF |= 0x01
#define SET_PF1_H DATAF |= 0x02
#define SET_PF2_H DATAF |= 0x04
#define SET_PF3_H DATAF |= 0x08
#define SET_PF4_H DATAF |= 0x10
#define SET_PF5_H DATAF |= 0x20
#define SET_PF6_H DATAF |= 0x40
#define SET_PF7_H DATAF |= 0x80

#define GET_PF0 (DATAF&0x01)
#define GET_PF1 (DATAF&0x02)
#define GET_PF2 (DATAF&0x04)
#define GET_PF3 (DATAF&0x08)
#define GET_PF4 (DATAF&0x10)
#define GET_PF5 (DATAF&0x20)
#define GET_PF6 (DATAF&0x40)
#define GET_PF7 (DATAF&0x80)

#define SET_PF0_PU_ON REG_ADDR = 0x1C;REG_DATA |= 0x01
#define SET_PF1_PU_ON REG_ADDR = 0x1C;REG_DATA |= 0x02
#define SET_PF2_PU_ON REG_ADDR = 0x1C;REG_DATA |= 0x04
#define SET_PF3_PU_ON REG_ADDR = 0x1C;REG_DATA |= 0x08
#define SET_PF4_PU_ON REG_ADDR = 0x1C;REG_DATA |= 0x10
#define SET_PF5_PU_ON REG_ADDR = 0x1C;REG_DATA |= 0x20
#define SET_PF6_PU_ON REG_ADDR = 0x1C;REG_DATA |= 0x40
#define SET_PF7_PU_ON REG_ADDR = 0x1C;REG_DATA |= 0x80

#define SET_PF0_PU_OFF REG_ADDR = 0x1C;REG_DATA &= ~0x01
#define SET_PF1_PU_OFF REG_ADDR = 0x1C;REG_DATA &= ~0x02
#define SET_PF2_PU_OFF REG_ADDR = 0x1C;REG_DATA &= ~0x04
#define SET_PF3_PU_OFF REG_ADDR = 0x1C;REG_DATA &= ~0x08
#define SET_PF4_PU_OFF REG_ADDR = 0x1C;REG_DATA &= ~0x10
#define SET_PF5_PU_OFF REG_ADDR = 0x1C;REG_DATA &= ~0x20
#define SET_PF6_PU_OFF REG_ADDR = 0x1C;REG_DATA &= ~0x40
#define SET_PF7_PU_OFF REG_ADDR = 0x1C;REG_DATA &= ~0x80

/**********************PF¿Ú**********************/

/**********************PG¿Ú*********************/

#define SET_PG0_IO_IN REG_ADDR = 0x28;REG_DATA &= ~0x10;TRISG |= 0x01
#define SET_PG1_IO_IN REG_ADDR = 0x28;REG_DATA &= ~0x20;TRISG |= 0x02
#define SET_PG2_IO_IN REG_ADDR = 0x28;REG_DATA &= ~0x40;TRISG |= 0x04
#define SET_PG3_IO_IN REG_ADDR = 0x28;REG_DATA &= ~0x80;TRISG |= 0x08
#define SET_PG4_IO_IN TRISG |= 0x10

#define SET_PG0_IO_OUT REG_ADDR = 0x28;REG_DATA &= ~0x10;TRISG &= ~0x01
#define SET_PG1_IO_OUT REG_ADDR = 0x28;REG_DATA &= ~0x20;TRISG &= ~0x02
#define SET_PG2_IO_OUT REG_ADDR = 0x28;REG_DATA &= ~0x40;TRISG &= ~0x04
#define SET_PG3_IO_OUT REG_ADDR = 0x28;REG_DATA &= ~0x80;TRISG &= ~0x08
#define SET_PG4_IO_OUT TRISG &= ~0x10

#define SET_PG0_L DATAG &= ~0x01
#define SET_PG1_L DATAG &= ~0x02
#define SET_PG2_L DATAG &= ~0x04
#define SET_PG3_L DATAG &= ~0x08
#define SET_PG4_L DATAG &= ~0x10

#define SET_PG0_H DATAG |= 0x01
#define SET_PG1_H DATAG |= 0x02
#define SET_PG2_H DATAG |= 0x04
#define SET_PG3_H DATAG |= 0x08
#define SET_PG4_H DATAG |= 0x10

#define GET_PG0 (DATAG&0x01)
#define GET_PG1 (DATAG&0x02)
#define GET_PG2 (DATAG&0x04)
#define GET_PG3 (DATAG&0x08)
#define GET_PG4 (DATAG&0x10)

#define SET_PG0_PU_ON REG_ADDR = 0x1D;REG_DATA |= 0x01
#define SET_PG1_PU_ON REG_ADDR = 0x1D;REG_DATA |= 0x02
#define SET_PG2_PU_ON REG_ADDR = 0x1D;REG_DATA |= 0x04
#define SET_PG3_PU_ON REG_ADDR = 0x1D;REG_DATA |= 0x08
#define SET_PG4_PU_ON REG_ADDR = 0x1D;REG_DATA |= 0x10

#define SET_PG0_PU_OFF REG_ADDR = 0x1D;REG_DATA &= ~0x01
#define SET_PG1_PU_OFF REG_ADDR = 0x1D;REG_DATA &= ~0x02
#define SET_PG2_PU_OFF REG_ADDR = 0x1D;REG_DATA &= ~0x04
#define SET_PG3_PU_OFF REG_ADDR = 0x1D;REG_DATA &= ~0x08
#define SET_PG4_PU_OFF REG_ADDR = 0x1D;REG_DATA &= ~0x10

/**********************PG¿Ú**********************/

/**********************PH¿Ú*********************/

#define SET_PH0_IO_IN REG_ADDR = 0x29;REG_DATA &= ~0x01;TRISH |= 0x01
#define SET_PH1_IO_IN REG_ADDR = 0x29;REG_DATA &= ~0x02;TRISH |= 0x02
#define SET_PH2_IO_IN REG_ADDR = 0x29;REG_DATA &= ~0x04;TRISH |= 0x04
#define SET_PH3_IO_IN REG_ADDR = 0x29;REG_DATA &= ~0x08;TRISH |= 0x08
#define SET_PH4_IO_IN REG_ADDR = 0x29;REG_DATA &= ~0x10;TRISH |= 0x10
#define SET_PH5_IO_IN REG_ADDR = 0x29;REG_DATA &= ~0x20;TRISH |= 0x20
#define SET_PH6_IO_IN REG_ADDR = 0x29;REG_DATA &= ~0x40;TRISH |= 0x40
#define SET_PH7_IO_IN REG_ADDR = 0x33;REG_DATA &= ~0x40;REG_ADDR = 0x29;REG_DATA &= ~0x80;TRISH |= 0x80


#define SET_PH0_IO_OUT REG_ADDR = 0x29;REG_DATA &= ~0x01;TRISH &= ~0x01
#define SET_PH1_IO_OUT REG_ADDR = 0x29;REG_DATA &= ~0x02;TRISH &= ~0x02
#define SET_PH2_IO_OUT REG_ADDR = 0x29;REG_DATA &= ~0x04;TRISH &= ~0x04
#define SET_PH3_IO_OUT REG_ADDR = 0x29;REG_DATA &= ~0x08;TRISH &= ~0x08
#define SET_PH4_IO_OUT REG_ADDR = 0x29;REG_DATA &= ~0x10;TRISH &= ~0x10
#define SET_PH5_IO_OUT REG_ADDR = 0x29;REG_DATA &= ~0x20;TRISH &= ~0x20
#define SET_PH6_IO_OUT REG_ADDR = 0x29;REG_DATA &= ~0x40;TRISH &= ~0x40
#define SET_PH7_IO_OUT REG_ADDR = 0x33;REG_DATA &= ~0x40;REG_ADDR = 0x29;REG_DATA &= ~0x80;TRISH &= ~0x80

#define SET_PH0_L DATAH &= ~0x01
#define SET_PH1_L DATAH &= ~0x02
#define SET_PH2_L DATAH &= ~0x04
#define SET_PH3_L DATAH &= ~0x08
#define SET_PH4_L DATAH &= ~0x10
#define SET_PH5_L DATAH &= ~0x20
#define SET_PH6_L DATAH &= ~0x40
#define SET_PH7_L DATAH &= ~0x80

#define SET_PH0_H DATAH |= 0x01
#define SET_PH1_H DATAH |= 0x02
#define SET_PH2_H DATAH |= 0x04
#define SET_PH3_H DATAH |= 0x08
#define SET_PH4_H DATAH |= 0x10
#define SET_PH5_H DATAH |= 0x20
#define SET_PH6_H DATAH |= 0x40
#define SET_PH7_H DATAH |= 0x80

#define GET_PH0 (DATAH&0x01)
#define GET_PH1 (DATAH&0x02)
#define GET_PH2 (DATAH&0x04)
#define GET_PH3 (DATAH&0x08)
#define GET_PH4 (DATAH&0x10)
#define GET_PH5 (DATAH&0x20)
#define GET_PH6 (DATAH&0x40)
#define GET_PH7 (DATAH&0x80)

#define SET_PH0_PU_ON REG_ADDR = 0x1E;REG_DATA |= 0x01
#define SET_PH1_PU_ON REG_ADDR = 0x1E;REG_DATA |= 0x02
#define SET_PH2_PU_ON REG_ADDR = 0x1E;REG_DATA |= 0x04
#define SET_PH3_PU_ON REG_ADDR = 0x1E;REG_DATA |= 0x08
#define SET_PH4_PU_ON REG_ADDR = 0x1E;REG_DATA |= 0x10
#define SET_PH5_PU_ON REG_ADDR = 0x1E;REG_DATA |= 0x20
#define SET_PH6_PU_ON REG_ADDR = 0x1E;REG_DATA |= 0x40
#define SET_PH7_PU_ON REG_ADDR = 0x1E;REG_DATA |= 0x80

#define SET_PH0_PU_OFF REG_ADDR = 0x1E;REG_DATA &= ~0x01
#define SET_PH1_PU_OFF REG_ADDR = 0x1E;REG_DATA &= ~0x02
#define SET_PH2_PU_OFF REG_ADDR = 0x1E;REG_DATA &= ~0x04
#define SET_PH3_PU_OFF REG_ADDR = 0x1E;REG_DATA &= ~0x08
#define SET_PH4_PU_OFF REG_ADDR = 0x1E;REG_DATA &= ~0x10
#define SET_PH5_PU_OFF REG_ADDR = 0x1E;REG_DATA &= ~0x20
#define SET_PH6_PU_OFF REG_ADDR = 0x1E;REG_DATA &= ~0x40
#define SET_PH7_PU_OFF REG_ADDR = 0x1E;REG_DATA &= ~0x80

/**********************PH¿Ú**********************/

#endif