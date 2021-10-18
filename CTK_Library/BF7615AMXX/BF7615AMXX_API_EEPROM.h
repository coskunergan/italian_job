#ifndef __BF7615AMXX_API_EEPROM_H__
#define __BF7615AMXX_API_EEPROM_H__


#define EEPROM_EN									0	// 1:使能编译，0:不使能编译
#define EEPROM_ERASE_TIMER_SET(x)  		{SPROG_TIM &= (~0x1F);SPROG_TIM |= (0x1F&x);}//擦出时间选择(1~31):2ms~32ms
#define EEPROM_WRITE_TIMER_SET()  		{SPROG_TIM &= (~0xE0);SPROG_TIM |= (0xE0);}//字节写时间选择(40)us

#if EEPROM_EN
extern uchar xdata Eeprom_Write_Buffer[];
extern void Eeprom_Init(void);
extern void Eeprom_Erase_Page(void);
extern bit Eeprom_Write_Byte(uchar page, uint addr, uchar write_byte);
extern bit Eeprom_Write_NBytes(uchar page, uint addr, uchar *write_data, uint length);
extern uchar Eeprom_Read_Byte(uchar page, uint Byte_N);
#endif

#endif