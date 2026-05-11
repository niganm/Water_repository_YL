#ifndef __AS907XDT_M_API_IDLE_H__
#define __AS907XDT_M_API_IDLE_H__

#define IDLE_MODE						0//设置Idle模式功能：0关闭；1开启。
#define IDLE_SCAN_SNS_NUM		255//(0~SNS_NUM-1)/255,IDLE模式下选择已开启的其中一个按键来扫描，255时开启按键全扫描
#if IDLE_MODE	

	extern bit Idle_Flag;
	extern uint Idle_Wait_Count;
	extern uint xdata Step_In_Idle_Time;
	extern uint xdata Idle_Wake_UpTime;
	extern uint xdata Idle_Time_Count;
	extern uint xdata Idle_Time_Count1;
	extern void Idle(void);
	extern void Idle_Wake_Up_Init(uint _StepInIdleTime,uint _IdleWakeUpTime);
	extern void Idle_Delay_Us(uint us);

#endif

#endif