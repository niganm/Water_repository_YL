#include "Config.h"

//-----------------------------------------------------------------//
//函数名称： void CFG_Check(void)
//函数功能： 配置字对比判断(对应MCU04芯片)
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
uchar CFG_Rb_Rate = 100;
void CFG_Check(void)
{
    unsigned char i = 0;
    unsigned int    code add_cfg[9] =     {0x41FF, 0x41FD, 0x41FB, 0x41F9, 0x41F7, 0x41F5, 0x41F3, 0x41F1, 0x41EF};
    unsigned char code add_cfg_Bit[9] = {0x86,   0x7F,  0xFF,    0x30,  0x0F,    0x1F,  0x1F,    0x7F,  0x3F};
    uint rom_offset = 0;
    EA = 0;//关总中断
    REG_ADDR = 0x24;
    rom_offset = ((uint)REG_DATA) << 8;
    REG_ADDR = 0x23;
    rom_offset |= REG_DATA;

    for (i = 0; i < 9; i++)
    {
        REG_ADDR = i + 1;

        if ((CBYTE[add_cfg[i] - rom_offset]&add_cfg_Bit[i]) != (REG_DATA & add_cfg_Bit[i]))
        {
            SOFT_RST = 0x55;
        }
    }

    if ((CBYTE[0x41CD - rom_offset] >= 64) && (CBYTE[0x41CD - rom_offset] <= 96))
    {
        CFG_Rb_Rate = ((ulong)(CBYTE[0x41CD - rom_offset] * 100) / 80);
    }

    P2_XH = 0;//使用MOVX 操作PDATA区时，P2_XH清0
    EA = 1;//开总中断
}
//-----------------------------------------------------------------//
//函数名称： void Delay_Us(uint us)
//函数功能： 延时为几us
//输入参数： us
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//


void Delay_Us(uint us)//1--2.38us@12MHz;10-11.8us@12MHz;100-106us@12MHz;1000-1.045ms
{
    for (; us > 0; us--)
    {
        WDT_CTRL = 0x07;
    }
}


//-----------------------------------------------------------------//
//函数名称： void Bor_Init(void)
//函数功能： 掉电复位初始化
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void Bor_Init(void)
{
    EA = 0;
    V_BOR_SET(1);//BOR掉电复位:(0-保留)-(1-2.8V)-(2-3.3V)-(3-3.7V)-(4/others-4.2V)
    BOR_ON;//开启掉电复位
    EA = 1;
}

//-----------------------------------------------------------------//
//函数名称： void Set_Sys_Clk(void)
//函数功能： 系统时钟设置
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void Set_Sys_Clk(void)
{
    SYS_CLK_SET(SYSCLK_SEL);//系统时钟选择0-12MHz,1-6MHZ,2-4MHZ,3-1MHz
}


//-----------------------------------------------------------------//
//函数名称： void Pow_Delay(uint t)
//函数功能： 上电延时函数，根据实际应用情况选择调用。
//输入参数： t
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//



//void Pow_Up_Delay(uint ms)//1--1ms@12MHz;10-10.05ms@12MHz;100-100ms*2@12MHz;1000-1000ms
//{
//  uint a = 954,b = ms;

//  for (b = ms; b > 0; b--)
//  {
//      for (a = 954; a > 0; a--)
//      {
//          WDT_CTRL = 0x07;
//      }
//  }

//}


//-----------------------------------------------------------------//
//函数名称： void Delay_Ms(uint t)
//函数功能： ms延时函数
//输入参数： t
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//


void Delay_Ms(uint ms)//1--1ms@12MHz;10-10.05ms@12MHz;100-100ms@12MHz;1000-1000ms
{
    uint a = 954, b = ms;

    for (b = ms; b > 0; b--)
    {
        for (a = 954; a > 0; a--)
        {
            WDT_CTRL = 0x07;
        }
    }
}





//-----------------------------------------------------------------//
//函数名称： void WDT_Init(void)
//函数功能： 看门狗初始化
//输入参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void WDT_Init(void)
{
    EA = 0;//关总中断；
    WDT_IP_CLR;//设置WDT中断优级为低，根据实际应运设置优先级
    WDT_INT_FLAG_CLR;//清除看门狗中断标志
    WDT_ON_OFF(0);//仅等于0x55时关闭看门狗
    WDT_CTRL = 7;//设置WDT溢出时间(0~7--18ms~2.304S)7--2.304S
    WDT_IE_SET; //开WDT中断使能
    EA = 1;//开总中断
}


//-----------------------------------------------------------------//
//函数名称： void Init_IO(void)
//函数功能： IO口初始化,将没有用到的或悬空的IO口，设置为IO输出为低
//输入参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void Init_IO(void)
{
	

	SET_PD2_IO_OUT;
    SET_PD2_L;
    #if (TRACEMODE == FALSE)
    //IO口初化
    //例:SET_PB0_IO_OUT;
    //例:SET_PB0_H;
    #endif
    #if (TRACEMODE == TRUE)
    //      SET_PB3_IO_OUT;
    //      SET_PB3_H;
    #endif
}

//-----------------------------------------------------------------//
//函数名称： void Default_Set_IO(void)
//函数功能： 默认IO口设置
//输入参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void Default_Set_IO(void)
{
    SNS_IO_SEL1 = 0x00;//bit0~bit7-0：设置为IO口；1：设置为SNS；
    SNS_IO_SEL2 = 0x00;//bit0~bit7-0：设置为IO口；1：设置为SNS；
    SNS_IO_SEL3 = 0x00;//bit0~bit7-0：设置为IO口；1：设置为SNS；
    SNS_IO_SEL4 = 0x00;//bit0~bit1-0：设置为IO口；1：设置为SNS；
    PU_PA = 0x00;       //0：设置为上拉不使能；1：设置为上拉使能；
    PU_PB = 0x00;       //0：设置为上拉不使能；1：设置为上拉使能；
    PU_PC = 0x00;       //0：设置为上拉不使能；1：设置为上拉使能；
    PU_PD = 0x00;       //0：设置为上拉不使能；1：设置为上拉使能；
    PD_PB = 0x00;       //0：设置为下拉不使能；1：设置为下拉使能；
    DATAA = 0x00;
    DATAB = 0x00;
    DATAC = 0x00;
    DATAD = 0x00;     //0：设置为输出低；1：设置为输出高；
    TRISA = 0x00;
    TRISB = 0x00;
    TRISC = 0x00;
    TRISD = 0x00;      //0：设置为输出；1：设置为输入；
}


//-----------------------------------------------------------------//
//函数名称： void Function_Init(void)
//函数功能： 功能模块初始化
//输入参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void Function_Init(void)
{
    #if (TRACEMODE == TRUE)
    AS907XDT_M_Trace_Mode_Init(0);//调试模式初始化
    #endif
    #ifdef Timer0_EN
    #if Timer0_EN
    Timer0_Init(1000);//定时器0初始化
    #endif
    #endif
    #ifdef Timer1_EN
    #if Timer1_EN
    Timer1_Init(1000);//定时器1初始化
    #endif
    #endif
    #ifdef Timer2_EN
    #if Timer2_EN
    Timer2_Init(1);//定时器2初始化
    #endif
    #endif
    #ifdef IDLE_MODE
    #if IDLE_MODE
    Idle_Wake_Up_Init(5000, 3); //Idle初始化
    #endif
    #endif
    #ifdef UART0_EN
    #if(UART0_EN == 1)
    UART0_Init();//UART0_初始化
    #endif
    #endif
    #ifdef UART1_EN
    #if(UART1_EN == 1)
    UART1_Init();//UART1_初始化
    #endif
    #endif
    #ifdef PWM0_EN
    #if (PWM0_EN == 1)
    PWM0_Init();
    PWM0_Set(1, 4000, 1500);
    #endif
    #endif
    #ifdef PWM1_EN
    #if (PWM1_EN == 1)
    PWM1_Init();
    PWM1_Set(1, 4000, 1500);
    #endif
    #endif
    #ifdef ExtInt0_EN
    #if ExtInt0_EN
    ExtInt0_Init(0);
    #endif
    #endif
    #ifdef ExtInt1_EN
    #if ExtInt1_EN
    ExtInt1_Init(0);
    #endif
    #endif
    #ifdef ExtInt2_EN
    #if ExtInt2_EN
    ExtInt2_Init(0);
    #endif
    #endif
    #ifdef ExtInt3_EN
    #if ExtInt3_EN
    ExtInt3_Init(0, ExtInt3_SEL);
    #endif
    #endif
    #ifdef VolDet_EN
    #if ((VolDet_EN == 1))
    LVDT_Init();
    #endif
    #endif
    #ifdef EEPROM_EN
    #if ((EEPROM_EN == 1))
    Eeprom_Init();
    #endif
    #endif
    #ifdef ADC_IS_OPEN
    #if ADC_IS_OPEN
    ADC_Init();
    #endif
    #endif
   

	#if (TRACEMODE == FALSE)
    #ifdef IICS_EN
    #if IICS_EN
    IIC_Slave_Init(0x22, 0);
    #endif
    #endif
    #endif
    #ifdef LED_EN
    #if LED_EN
    LED_SER_Init();
    #endif
    #endif
    #ifdef SNS_NUM
    #if SNS_NUM
    //CTK初始化
    CTK_Init();
    #endif
    #endif
}

//-----------------------------------------------------------------//
//函数名称： void MCU_Init(void)
//函数功能:     MUC初始化
//输入参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void MCU_Init(void)
{
    //掉电复位初始化
    Bor_Init();
    //看门狗初始化
    WDT_Init();
    //配置核工作时钟
    Set_Sys_Clk();
    //配置字对比判断
    CFG_Check();
    //IO口默认设置
    Default_Set_IO();
    //IO口初始化
    Init_IO();
    //功能函数初始化
    Function_Init();
}