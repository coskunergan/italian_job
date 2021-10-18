#include ".\CTK_Library\Config.h"

#if (IIC_MASTER_EN == 1)

void  Delay(uchar time); // unit: 10us
void 	IICM_Init(void);
void  Start();
void  Stop();
void  Respond(uchar ACKSignal);
uchar ReceiveByte();
bit   SendByteAndGetNACK(uchar dataToSend);
void IICM_WriteDeviceFromData(uchar deviceAddr, uchar *dataSource, uchar lengthOfData);
void IICM_ReadDeviceDataTo(uchar deviceAddr, uchar *target, uchar lengthOfData);

static void Delay(uchar time)
{
    unsigned char a, b;
    for(b = time; b > 0; b--)
    {
        for(a = 17; a > 0; a--);
    }
}


void IICM_Init(void)
{
    OUT_SDA();
    OUT_SCL();
    SET_SDA();
    SET_SCL();
}


static void Start()
{
    OUT_SDA();
    SET_SDA();
    SET_SCL();
    Delay(1);
    CLR_SDA();
    Delay(1);
    CLR_SCL();
    Delay(1);
}


static void Stop()
{
    CLR_SCL();
    OUT_SDA();
    CLR_SDA();
    Delay(1);
    SET_SCL();
    Delay(1);
    SET_SDA();
}


static uchar ReceiveByte()
{
    uchar i;
    uchar buffer;
    buffer = 0;
    IN_SDA();

    for(i = 0; i < 8; i++)
    {
        CLR_SCL();
        Delay(2);
        SET_SCL();
        Delay(2);
        if(SDA())
        {
            buffer |= 0x01;
        }
        if(i < 7)
        {
            buffer <<= 1;
        }
    }

    CLR_SCL();
    OUT_SDA();
    CLR_SDA();

    return (buffer);
}


static bit SendByteAndGetNACK(uchar dataToSend)
{
    uchar i;
    bit ack;

    for(i = 0; i < 8; i++)
    {
        CLR_SCL();
        Delay(1);
        if(dataToSend & 0x80)
        {
            SET_SDA();
        }
        else
        {
            CLR_SDA();
        }
        Delay(1);
        SET_SCL();
        Delay(1);

        dataToSend <<= 1;
    }

    CLR_SCL();
    Delay(1);

    IN_SDA();
    Delay(1);
    SET_SCL();
    Delay(2);

    ack = SDA();

    CLR_SCL();
    Delay(1);
    OUT_SDA();
    CLR_SDA();
    Delay(1);


    return (ack);
}


static void Respond(uchar ACKSignal)
{
    OUT_SDA();
    CLR_SDA();
    CLR_SCL();
    if(ACKSignal)
    {
        SET_SDA();
    }
    else
    {
        CLR_SDA();
    }
    Delay(1);
    SET_SCL();
    Delay(1);
    CLR_SCL();
}

//-----------------------------------------------------------------------------------------------------------//
//º¯ÊýÃû³Æ£º void IICM_WriteDeviceFromData(uchar deviceAddr, uchar *dataSource, uchar lengthOfData)
//º¯Êý¹¦ÄÜ£º IICÄ£ÄâÖ÷»úÐ´
//ÊäÈë²ÎÊý£º uchar deviceAddr£º´Ó»úÐ´µØÖ·£» uchar *dataSource£º´ýÐ´Êý¾ÝÖ¸ÕëµØÖ·£»	uchar lengthOfData£ºÐ´Êý¾Ý³¤¶È
//Êä³ö²ÎÊý£º ÎÞ
//·µ »Ø Öµ£º ÎÞ
//-----------------------------------------------------------------------------------------------------------//
void IICM_WriteDeviceFromData(uchar deviceAddr, uchar *dataSource, uchar lengthOfData)
{
    uchar i;

    EA = 0;//¹Ø×ÜÖÐ¶Ï£»
    Start();

    if(SendByteAndGetNACK(deviceAddr & ~0x01))
    {
        Stop();
        EA = 1;//¿ª×ÜÖÐ¶Ï£»
        return;
    }

    for(i = 0; i < lengthOfData; i++)
    {
        if(SendByteAndGetNACK(dataSource[i]))
        {
            Stop();
            EA = 1;//¿ª×ÜÖÐ¶Ï£»
            return;
        }
    }
    EA = 1;//¿ª×ÜÖÐ¶Ï£
    Stop();
}

//-----------------------------------------------------------------------------------------------------------//
//º¯ÊýÃû³Æ£º void IICM_ReadDeviceDataTo(uchar deviceAddr, uchar *target, uchar lengthOfData)
//º¯Êý¹¦ÄÜ£º IICÄ£ÄâÖ÷»úÐ´
//ÊäÈë²ÎÊý£º uchar deviceAddr£º´Ó»ú¶ÁµØÖ·£» uchar *dataSource£º¶ÁÈ¡Êý¾ÝÖ¸ÕëµØÖ·£»	uchar lengthOfData£º¶ÁÈ¡Êý¾Ý³¤¶È
//Êä³ö²ÎÊý£º ÎÞ
//·µ »Ø Öµ£º ÎÞ
//-----------------------------------------------------------------------------------------------------------//
void IICM_ReadDeviceDataTo(uchar deviceAddr, uchar *target, uchar lengthOfData)
{
    uchar i;

    EA = 0;//¹Ø×ÜÖÐ¶Ï£»
    Start();
    if(SendByteAndGetNACK(deviceAddr | 0x01))
    {
        Stop();
        EA = 1;//¿ª×ÜÖÐ¶Ï
        return;
    }

    for(i = 0; i < lengthOfData; i++)
    {
        target[i] = ReceiveByte();
        if(i == (lengthOfData - 1))
        {
            break;
        }
        Respond(ACK);
    }

    Respond(NACK);
    EA = 1;//¿ª×ÜÖÐ¶Ï
    Stop();
}
#endif