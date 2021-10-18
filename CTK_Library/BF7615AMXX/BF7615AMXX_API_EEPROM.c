#include ".\CTK_Library\Config.h"

#if (EEPROM_EN == 1)
#pragma message "编译,EEPROM功能"
uchar xdata Eeprom_Write_Buffer[10] = {0};
void Eeprom_Init(void);
void Eeprom_Erase_Page(void);
bit Eeprom_Write_Byte(uchar page, uint addr, uchar write_byte);
bit Eeprom_Write_NBytes(uchar page, uint addr, uchar *write_data, uint length);
uchar Eeprom_Read_Byte(uchar page, uint Byte_N);

//-----------------------------------------------------------------//
//函数名称： void Eeprom_Init(void)
//函数功能： Eeprom_Init擦写时间初始化
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void Eeprom_Init(void)
{
    EEPROM_ERASE_TIMER_SET(29);//擦出时间选择(1~31):2ms~32ms
    EEPROM_WRITE_TIMER_SET();//字节写时间选择(40)us
}

//-----------------------------------------------------------------//
//函数名称： void Eeprom_Erase_Page(void)
//函数功能： Eeprom页擦除
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void Eeprom_Erase_Page(void)
{
#if ((IICS_EN == 1)||(TRACEMODE == 1))
    IICCON &= ~IIC_EN;//IIC工作使能关闭
#endif
    EA = 0;//关总中断；
    SPROG_ADDR_L = 0x00;
    SPROG_ADDR_H = 0x00;
    SPROG_ADDR_H &= ~(0x7C);//选择要写的页
    SPROG_CMD = 0x96;
    _nop_();
    _nop_();
    _nop_();
    _nop_();
    SPROG_ADDR_L = 0x00;
    SPROG_ADDR_H = 0x00;
#if ((IICS_EN == 1)||(TRACEMODE == 1))
    IICCON |= IIC_EN;//IIC工作使能
#endif
    EA = 1;//开总中断
}

//-----------------------------------------------------------------//
//函数名称： bit Eeprom_Write_Byte(uchar page,uint addr,uchar write_byte)
//函数功能： Eeprom写数据
//输入参数： uchar rank：选择将要写入的页；uint addr:当前页对应的地址(0~1023)；uchar write_byte：将要写入的数据;uchar write_time:写操作时间选择：建议固定为7；(0-7)-(26,28,30,32,34,36,38,40)us
//输出参数： 无
//返 回 值： 0:写成功；1：写失败；
//-----------------------------------------------------------------//


bit Eeprom_Write_Byte(uchar page, uint addr, uchar write_byte)
{
    uint i = 0;
    bit Write_OK = 0;
#if ((IICS_EN == 1)||(TRACEMODE == 1))
    IICCON &= ~IIC_EN;//IIC工作使能关闭
#endif
    EA = 0;//关总中断；
    SPROG_ADDR_L = 0x00;
    SPROG_ADDR_H = 0x00;
    SPROG_ADDR_H &= ~(0x7C);//选择要写的页
    SPROG_ADDR_L = addr;
    SPROG_ADDR_H |= (addr >> 8) & 0x03; //选择要入地址
    SPROG_DATA = write_byte;//准备写入的数据
    SPROG_CMD = 0x69;
    _nop_();
    _nop_();
    _nop_();
    _nop_();
    SPROG_ADDR_L = 0x00;
    SPROG_ADDR_H = 0x00;
#if ((IICS_EN == 1)||(TRACEMODE == 1))
    IICCON |= IIC_EN;//IIC工作使能
#endif
    if(Eeprom_Read_Byte(page, addr) == write_byte)
    {
        Write_OK = 0;
    }
    else
    {
        Write_OK = 1;
    }

    EA = 1;//开总中断
    return Write_OK;

}

//-----------------------------------------------------------------//
//函数名称： bit Eeprom_Write_NBytes(uchar page,uint addr,uchar *write_data,uint length)
//函数功能： Eeprom写length Bytes数据
//输入参数： uchar rank：选择将要写入的页；uint addr:当前页对应的地址(0~1023)；uchar *write_data：
//将要写入的数据;uint length(1~1024):从当前页第addr字节开始写入length个字节(length<= (1024-addr))；
//uchar write_time:写操作时间选择：(0-7)-(26,28,30,32,34,36,38,40)us
//输出参数： 无
//返 回 值： 0:写成功；1：写失败；
//-----------------------------------------------------------------//

bit Eeprom_Write_NBytes(uchar page, uint addr, uchar *write_data, uint length)
{
    uint i = 0;
    bit Write_OK = 0;
    for(i = 0; i < length; i++)
    {
        if(Eeprom_Write_Byte(page, addr + i, *(write_data + i)) != 0)
        {
            Write_OK = 1;
        }
    }
    return Write_OK;

}

//-----------------------------------------------------------------//
//函数名称： uchar Eeprom_Read_Byte(uchar page,uint Byte_N)
//函数功能： Eeprom读数据
//输入参数： uchar page：选择将要读取的页；uint Byte_N：读取页的第Byte_N字节;
//输出参数： 无
//返 回 值： 返回读页的第Byte_N字节的内容；
//-----------------------------------------------------------------//
uchar Eeprom_Read_Byte(uchar page, uint Byte_N)
{
    uchar code *P_Rank;
    P_Rank = 0xFC00 - page * 1024;
    return (*(P_Rank + Byte_N));
}
#endif
