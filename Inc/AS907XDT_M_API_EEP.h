#ifndef __AS907XDT_M_API_EEP_H__
#define __AS907XDT_M_API_EEP_H__


#define EEPROM_EN											1	// 1:使能编译，0:不使能编译

#define EEPROM_ERASE_TIMER_SET(x)  		{SPROG_TIM &= (~0x1F);SPROG_TIM |= (0x1F&x);}//(0~20:20ms~40ms),默认30ms,步进为1ms，写时间固定66us

#if EEPROM_EN


	extern uchar xdata Eeprom_Fram_Write_Buffer[];
	extern uchar xdata Eeprom_Fram_Read_Buffer[];

	extern void Eeprom_Init(void);
	extern void Eeprom_Erase_Page(void);
	extern bit Eeprom_Write_Byte(uint addr,uchar write_byte);
	extern bit Eeprom_Write_NBytes(uint addr,uchar *write_data,uint length);
	extern uchar Eeprom_Read_Byte(uint addr);
	
#endif
	
#endif