
#ifndef _TYPEDEF_H
#define _TYPEDEF_H

typedef union
{
    uint16_t Value;
    struct
    {
        unsigned First_Pressed  : 1;
        unsigned Display_Flip   : 1;
        unsigned Select_Timer_Display : 1;
        unsigned System_Locked  : 1;
        unsigned Show_StartScreen: 1;
        unsigned System_Pause   : 1;
        unsigned Int_Overheat   : 1;
        unsigned Int_NTC_Fail   : 1;
        unsigned ShutdownDedect : 1;
    } bits;
} Global_Flag_t;

typedef enum
{
    SYSTEM_OFF = 0,
    SYSTEM_ON,
    SYSTEM_LOCK
} System_t;

typedef enum
{
    NO_ERROR =          0x00,
    OVERHEAT =          0x01,
    NO_CONNECTION_NTC = 0x02,
} Zone_Error_t;

typedef enum
{
    ZONE1 = 0,
    ZONE2,
    ZONE3,
    ZONE4,
    ZONE_NONE,
    NUMBER_OF_ZONE = ZONE_NONE
} Zone_t;

typedef enum
{
    STEP_0 = 0,
    STEP_1,
    STEP_2,
    STEP_3,
    STEP_4,
    STEP_5,
    STEP_6,
    STEP_7,
    STEP_8,
    STEP_9,
    STEP_B
} Zone_Step_t;

typedef enum
{
    NO_WARM = 0,
    WARM_1,
    NUMBER_OF_WARM
} Warm_t;

typedef enum
{
    LED_OFF =       0x00,
    LED_ON  =       0xFF,
    LED_DIMMER =    0x80
} StByLed_State;

typedef enum
{
    RESET = 0,
    SET = !RESET
} FlagStatus_t;

typedef enum
{
    ERROR = 0,
    SUCCESS = !ERROR
}
ErrorStatus;


#endif
