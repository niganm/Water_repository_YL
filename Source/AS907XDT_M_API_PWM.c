#include "Config.h"


#if (PWM0_EN == 1)
#pragma message "编译，void PWM0_Init(void)函数"

//函数名：PWM0_Init(void)
//功  能：初始化PWM0
//参  数：无
//返回值：无

void PWM0_Init(void)
{
    EA = 0;
    PWM0_IO_SEL = PWM0_MAP;//bit[3:0]0~9,0-PB0,1-PB1,2-PB2,3-PB3,4-PB5,5-PC0,6-PC3,7-PC5,8-PC6,9-PC7
    PWM_CLK_SEL &= ~0x07;
    PWM_CLK_SEL |= PWM0_CLK_DIV;//PWM0时钟预分频选择，0-24MHz,1-12MHz,2-6MHz,3-4MHz,4-3MHz,5-2MHz,6-1.7MHz,7-1.5MHz
    #if (PWM0_MAP == 0)
    TRISB &= ~0x01;
#elif(PWM0_MAP == 1)
    TRISB &= ~0x02;
#elif(PWM0_MAP == 2)
    TRISB &= ~0x04;
#elif(PWM0_MAP == 3)
    TRISB &= ~0x08;
#elif(PWM0_MAP == 4)
    TRISB &= ~0x20;
#elif(PWM0_MAP == 5)
    TRISC &= ~0x01;
#elif(PWM0_MAP == 6)
    TRISC &= ~0x08;
#elif(PWM0_MAP == 7)
    TRISC &= ~0x20;
#elif(PWM0_MAP == 8)
    TRISC &= ~0x40;
#elif(PWM0_MAP == 9)
    TRISC &= ~0x80;
    #else
    #endif
    PWM_CTRL &= 0x01;
    PWM_CTRL |= 0x01;//使能PWM0模块
    PWM0_L_L = 0x00;
    PWM0_L_H = 0x00;
    PWM0_H_L = 0x00;
    PWM0_H_H = 0x00;
    EA = 1;
}

#pragma message "编译 void PWM0_Set(bit pwm0_switch,ulong pwm0_fre,ulong pwm0_duty)函数"
//函数名：void PWM0_Set(bit pwm0_switch,ulong pwm0_fre,ulong pwm0_duty)
//功  能：PWM0配置,
//输出周期：TPWM0/1_data = (PWM0/1_H + PWM0/1_L)*T_PWM0_CLK_DIV(us)；
//输出占空比：DPWM0/1_data = PWM0/1_H/(PWM0/1_L + PWM0/1_H)；
//参  数：bit pwm0_switch:PWM0功能模块开关控制，0为关，1为开；ulong pwm0_fre频率(Hz);ulong pwm0_duty:PWM高电平级数 (0 <= pwm0_duty <= pwm0_h_l);
//返回值：无
//((PWMX_DIV*1000000*1.0) / (pwmX_fre*1.0))必须<=4096
//PWM0_CLK_DIV=24MHz时，[pwm0_fre,pwm0_duty]-[4000-6000]-[4K,100%];[pwm0_fre,pwm0_duty]-[2000-12000]-[2K,100%];
void PWM0_Set(bit pwm0_switch, ulong pwm0_fre, ulong pwm0_duty)
{
    uint xdata pwm0_h = 0X00;
    uint xdata pwm0_l = 0X00;
    ulong xdata pwm0_h_l = ((PWM0_DIV * 1000000 * 1.0) / (pwm0_fre * 1.0));

    if (pwm0_switch == 1)
    {
        #if (PWM0_MAP == 0)
        TRISB &= ~0x01;
#elif(PWM0_MAP == 1)
        TRISB &= ~0x02;
#elif(PWM0_MAP == 2)
        TRISB &= ~0x04;
#elif(PWM0_MAP == 3)
        TRISB &= ~0x08;
#elif(PWM0_MAP == 4)
        TRISB &= ~0x20;
#elif(PWM0_MAP == 5)
        TRISC &= ~0x01;
#elif(PWM0_MAP == 6)
        TRISC &= ~0x08;
#elif(PWM0_MAP == 7)
        TRISC &= ~0x20;
#elif(PWM0_MAP == 8)
        TRISC &= ~0x40;
#elif(PWM0_MAP == 9)
        TRISC &= ~0x80;
        #else
        #endif
        PWM_CTRL |= 0x01;

        if (pwm0_duty <= pwm0_h_l)
        {
            pwm0_h = pwm0_duty;
            pwm0_l = pwm0_h_l - (ulong)pwm0_h;
        }
        else
        {
            pwm0_h = (uint)pwm0_h_l;
            pwm0_l = 0;
        }

        PWM0_L_L = (uchar)(pwm0_l);
        PWM0_L_H = (uchar)(pwm0_l >> 4);
        PWM0_H_L = (uchar)(pwm0_h);
        PWM0_H_H = (uchar)(pwm0_h >> 4);
    }
    else
    {
        PWM0_L_L = 0x00;
        PWM0_L_H = 0x00;
        PWM0_H_L = 0x00;
        PWM0_H_H = 0x00;
        PWM_CTRL &= ~0x01;
        #if (PWM0_MAP == 0)
        TRISB |= 0x01;
#elif(PWM0_MAP == 1)
        TRISB |= 0x02;
#elif(PWM0_MAP == 2)
        TRISB |= 0x04;
#elif(PWM0_MAP == 3)
        TRISB |= 0x08;
#elif(PWM0_MAP == 4)
        TRISB |= 0x20;
#elif(PWM0_MAP == 5)
        TRISC |= 0x01;
#elif(PWM0_MAP == 6)
        TRISC |= 0x08;
#elif(PWM0_MAP == 7)
        TRISC |= 0x20;
#elif(PWM0_MAP == 8)
        TRISC |= 0x40;
#elif(PWM0_MAP == 9)
        TRISC |= 0x80;
        #else
        #endif
    }
}

#endif

#if (PWM1_EN == 1)
#pragma message "编译，void PWM1_Init(void)函数"

//函数名：PWM1_Init(void)
//功  能：初始化PWM1
//参  数：无
//返回值：无

void PWM1_Init(void)
{
    EA = 0;
    PWM_CLK_SEL &= ~0x38;
    PWM_CLK_SEL |= ((PWM1_CLK_DIV << 3) & 0x38); //PWM1时钟预分频选择，0-24MHz,1-12MHz,2-6MHz,3-4MHz,4-3MHz,5-2MHz,6-1.7MHz,7-1.5MHz
    PWM_CTRL &= ~0x3E;
    PWM_CTRL |= ((PWM1_POLO_SEL << 4) & 0x30); //对应的位为1时计数器溢出使能输出低，为0时计数器溢出使能输出高
    PWM_CTRL |= ((PWM1_CH_EN << 2) & 0x0C); //对应的位为1时选择该通道，为0时不选择该通道
    PWM_CTRL |= 0x02;//PMW1模块使能
    PWM1_L_L = 0x00;
    PWM1_L_H = 0x00;
    PWM1_H_L = 0x00;
    PWM1_H_H = 0x00;
    EA = 1;
}



#pragma message "编译void PWM1_Set(bit pwm1_switch,ulong pwm1_fre,ulong pwm1_duty)函数"
//函数名：void PWM1_Set(bit pwm1_switch,ulong pwm1_fre,ulong pwm1_duty);
//功  能：PWM1配置
//输出周期：TPWM1/2_data = (PWM1/2_H + PWM1/2_L)*T_PWM1_CLK_DIV(us)；
//输出占空比：DPWM1/2_data = PWM1/2_H/(PWM1/2_L + PWM1/2_H)；
//参  数：bit pwm1_switch:PWM1功能模块开关控制，0为关，1为开；ulong pwm1_fre频率(Hz);ulong pwm1_duty:PWM高电平级数 (0 <= pwm1_duty <= pwm1_h_l);
//返回值：无
//((PWMX_DIV*1000000*1.0) / (pwmX_fre*1.0))必须<=4096
//PWM1_CLK_DIV=24MHz时，[pwm1_fre,pwm1_duty]-[4000-6000]-[4K,100%];[pwm1_fre,pwm1_duty]-[2000-12000]-[2K,100%];
void PWM1_Set(bit pwm1_switch, ulong pwm1_fre, ulong pwm1_duty)
{
    uint xdata pwm1_h = 0X00;
    uint xdata pwm1_l = 0X00;
    ulong xdata pwm1_h_l = ((PWM1_DIV * 1000000 * 1.0) / (pwm1_fre * 1.0));

    if (pwm1_switch == 1)
    {
        #if ((PWM1_CH_EN & 0x01) != 0)
        TRISD &= ~0x01;
        #endif
        #if ((PWM1_CH_EN & 0x02) != 0)
        TRISD &= ~0x02;
        #endif
        PWM_CTRL |= 0x02;

        if (pwm1_duty <= pwm1_h_l)
        {
            pwm1_h = pwm1_duty;
            pwm1_l = pwm1_h_l - (ulong)pwm1_h;
        }
        else
        {
            pwm1_h = (uint)pwm1_h_l;
            pwm1_l = 0;
        }

        PWM1_L_L = (uchar)(pwm1_l);
        PWM1_L_H = (uchar)(pwm1_l >> 4);
        PWM1_H_L = (uchar)(pwm1_h);
        PWM1_H_H = (uchar)(pwm1_h >> 4);
    }
    else
    {
        PWM1_L_L = 0x00;
        PWM1_L_H = 0x00;
        PWM1_H_L = 0x00;
        PWM1_H_H = 0x00;
        PWM_CTRL &= ~0x02;
        #if ((PWM1_CH_EN & 0x01) != 0)
        TRISD |= 0x01;
        #endif
        #if ((PWM1_CH_EN & 0x02) != 0)
        TRISD |= 0x02;
        #endif
    }
}

#endif

