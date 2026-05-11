#include "Config.h"

#if (EEPROM_EN == 1)
#pragma message "编译,EEPROM功能"
uint eep_addr_offset = 0;
uchar xdata Eeprom_Write_Buffer[10] = {0};
void Eeprom_Init(void);
void Eeprom_Erase_Page(void);
bit Eeprom_Write_Byte(uint addr, uchar write_byte);
bit Eeprom_Write_NBytes(uint addr, uchar *write_data, uint length);
uchar Eeprom_Read_Byte(uint Byte_N);

//-----------------------------------------------------------------//
//函数名称： void Eeprom_Init(void)
//函数功能： Eeprom_Init擦写时间初始化
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void Eeprom_Init(void)
{
    EA = 0;//关总中断
    REG_ADDR = 0x24;
    eep_addr_offset = ((uint)REG_DATA) << 8;
    REG_ADDR = 0x23;
    eep_addr_offset |= REG_DATA;
    EEPROM_ERASE_TIMER_SET(10);//(0~20:20ms~40ms),默认30ms,步进为1ms，写时间固定66us
    EA = 1;//开总中断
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
    #ifdef IICS_EN
    #if ((IICS_EN == 1))
    IICCON &= ~0x01;//IIC工作使能关闭
    #endif
    #endif
    #ifdef TRACEMODE
    #if ((TRACEMODE == 1))
    IICCON &= ~0x01;//IIC工作使能关闭
    #endif
    #endif
    EA = 0;//关总中断；
    SPROG_ADDR_L = 0x00;
    SPROG_ADDR_H = 0x00;
    SPROG_ADDR_H &= ~(0x02);//选择要写的页
    SPROG_CMD = 0x96;
    _nop_();
    _nop_();
    _nop_();
    _nop_();
    SPROG_ADDR_L = 0x00;
    SPROG_ADDR_H = 0x00;
    #ifdef IICS_EN
    #if ((IICS_EN == 1))
    IICCON |= 0x01;//IIC工作使能关闭
    #endif
    #endif
    #ifdef TRACEMODE
    #if ((TRACEMODE == 1))
    IICCON |= 0x01;//IIC工作使能关闭
    #endif
    #endif
    EA = 1;//开总中断
}


//-----------------------------------------------------------------//
//函数名称： bit Eeprom_Write_Byte(uint addr,uchar write_byte)
//函数功能： Eeprom写数据
//输入参数： uint addr:当前页对应的地址(0~511)；uchar write_byte：将要写入的数据;写时间固定66us
//输出参数： 无
//返 回 值： 0:写成功；1：写失败；
//-----------------------------------------------------------------//


bit Eeprom_Write_Byte(uint addr, uchar write_byte)
{
    uint i = 0;
    bit Write_OK = 0;
    #ifdef IICS_EN
    #if ((IICS_EN == 1))
    IICCON &= ~0x01;//IIC工作使能关闭
    #endif
    #endif
    #ifdef TRACEMODE
    #if ((TRACEMODE == 1))
    IICCON &= ~0x01;//IIC工作使能关闭
    #endif
    #endif
    EA = 0;//关总中断；
    SPROG_ADDR_L = 0x00;
    SPROG_ADDR_H = 0x00;
    SPROG_ADDR_H &= ~(0x02);//选择要写的页
    SPROG_ADDR_L = addr;
    SPROG_ADDR_H |= (addr >> 8) & 0x01; //选择要入地址
    SPROG_DATA = write_byte;//准备写入的数据
    SPROG_CMD = 0x69;
    _nop_();
    _nop_();
    _nop_();
    _nop_();
    SPROG_ADDR_L = 0x00;
    SPROG_ADDR_H = 0x00;
    #ifdef IICS_EN
    #if ((IICS_EN == 1))
    IICCON |= 0x01;//IIC工作使能关闭
    #endif
    #endif
    #ifdef TRACEMODE
    #if ((TRACEMODE == 1))
    IICCON |= 0x01;//IIC工作使能关闭
    #endif
    #endif

    if (Eeprom_Read_Byte(addr) == write_byte)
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
//函数名称： bit Eeprom_Write_NBytes(uint addr,uchar *write_data,uint length)
//函数功能： Eeprom写length Bytes数据
//输入参数： uint addr:当前页对应的地址(0~511)；uchar *write_data：
//将要写入的数据;uint length(1~512):从当前页第addr字节开始写入length个字节(length<= (512-addr))；
//字节写时间固定66us
//输出参数： 无
//返 回 值： 0:写成功；1：写失败；
//-----------------------------------------------------------------//

bit Eeprom_Write_NBytes(uint addr, uchar *write_data, uint length)
{
    uint i = 0;
    bit Write_OK = 0;

    for (i = 0; i < length; i++)
    {
        if (Eeprom_Write_Byte(addr + i, *(write_data + i)) != 0)
        {
            Write_OK = 1;
        }
    }

    return Write_OK;
}

//-----------------------------------------------------------------//
//函数名称： uchar Eeprom_Read_Byte(uint addr)
//函数功能： Eeprom读数据
//输入参数： uint Byte_N：读取页的第addr字节;
//输出参数： 无
//返 回 值： 返回读页的第addr字节的内容；
//-----------------------------------------------------------------//
uchar Eeprom_Read_Byte(int addr)
{
    uchar code *P_Rank;
    P_Rank = 0x3E00 - eep_addr_offset;
    return (*(P_Rank + addr));
}
#endif
