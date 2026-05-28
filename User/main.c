#include "Config.h"

void main(void)
{
    //MCU_Init()初始化函数，调用函数有WDT_Init()、Default_Set_IO()、
    //Init_IO()、Function_Init()。
    MCU_Init();
   SET_PB5_IO_IN;
   SET_PB5_PU_ON;
    while (adjust_done_flag == 0)  //如果没有自适应成功就卡住中断里面
    {
        WDT_CTRL = 7;
    }
	 EEP_Read();   //上电先读一次空的值

    while (1)
    {
        //清看门狗。
        WDT_CTRL = 7;
		AS907XDT_M_Set_Touch_Flag();
        //建议将项目功能函数定义在Project.c中或新建c文件。
        Project();
    }
}