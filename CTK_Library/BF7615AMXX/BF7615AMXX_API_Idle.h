#ifndef __BF7615AMXX_API_IDLE_H__
#define __BF7615AMXX_API_IDLE_H__


#define IDLE_MODE				0//设置Idle模式功能：0关闭；1开启。


#if IDLE_MODE
extern uint Idle_Cnt;
extern bit Idle_Flag;
extern uint xdata Idle_Wait_Count;
extern uint xdata Step_In_Idle_Time;
extern uint xdata Idle_Wake_UpTime;
extern uint xdata Idle_Time_Count;
extern uint xdata Idle_Time_Count1;
extern void Idle(void);
extern void Idle_Wake_Up_Init(uint _StepInIdleTime, uint _IdleWakeUpTime);
extern void Idle_IO_Init();
extern void Idle_IORecovrey();
extern void Idle_IOSet();
#endif

#endif