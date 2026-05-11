#ifndef __AS907XDT_M_API_PWM_H__
#define __AS907XDT_M_API_PWM_H__

#define PWM0_EN					0	//PWM0使能配置,1:使能编译，0:不使能编译,PWM 周期 TPWM0/1_data = (PWM0/1_H + PWM0/1_L)* T_PWM0_CLK_DIV(us)；
#define PWM0_CLK_DIV 		1//bit[2:0]0~7,PWM0时钟预分频选择，0-24MHz,1-12MHz,2-6MHz,3-4MHz,4-3MHz,5-2MHz,6-1.7MHz,7-1.5MHz
#define PWM0_MAP				0//bit[3:0]0~9,0-PB0,1-PB1,2-PB2,3-PB3,4-PB5,5-PC0,6-PC3,7-PC5,8-PC6,9-PC7

#define PWM1_EN					0	//PWM1使能配置,1:使能编译，0:不使能编译,PWM TPWM0/1_data = (PWM0/1_H + PWM0/1_L)* T_PWM0_CLK_DIV(us)；
#define PWM1_CLK_DIV 		1//bit[2:0]0~7,PWM1时钟预分频选择，0-24MHz,1-12MHz,2-6MHz,3-4MHz,4-3MHz,5-2MHz,6-1.7MHz,7-1.5MHz
#define PWM1_CH_EN 			0x01//bit[1:0]-PWM1B_CH1/PWM1A_CH0，对应的位为1时选择该通道，为0时不选择该通道
#define PWM1_POLO_SEL 	0x00//PWM1B_CH1/PWM1A_CH0，对应的位为1时计数器溢出使能输出低，为0时计数器溢出使能输出高


#if(PWM0_CLK_DIV == 0)
#define PWM0_DIV 24
#elif(PWM0_CLK_DIV == 1)
#define PWM0_DIV 12
#elif(PWM0_CLK_DIV == 2)
#define PWM0_DIV 6
#elif(PWM0_CLK_DIV == 3)
#define PWM0_DIV 4
#elif(PWM0_CLK_DIV == 4)
#define PWM0_DIV 3
#elif(PWM0_CLK_DIV == 5)
#define PWM0_DIV 2
#elif(PWM0_CLK_DIV == 6)
#define PWM0_DIV 1.7
#elif(PWM0_CLK_DIV == 7)
#define PWM0_DIV 1.5
#else
#endif


#if(PWM1_CLK_DIV == 0)
#define PWM1_DIV 24
#elif(PWM1_CLK_DIV == 1)
#define PWM1_DIV 12
#elif(PWM1_CLK_DIV == 2)
#define PWM1_DIV 6
#elif(PWM1_CLK_DIV == 3)
#define PWM1_DIV 4
#elif(PWM1_CLK_DIV == 4)
#define PWM1_DIV 3
#elif(PWM1_CLK_DIV == 5)
#define PWM1_DIV 2
#elif(PWM1_CLK_DIV == 6)
#define PWM1_DIV 1.7
#elif(PWM1_CLK_DIV == 7)
#define PWM1_DIV 1.5
#else
#endif

#if (PWM0_EN == 1)
extern 	void PWM0_Init(void);
extern void PWM0_Set(bit pwm0_switch,ulong pwm0a_fre, ulong pwm0a_rank);
#endif


#if (PWM1_EN == 1)
	extern void PWM1_Init(void);
	extern void PWM1_Set(bit pwm1_switch,ulong pwm1_fre,ulong pwm1_duty);
#endif



#endif