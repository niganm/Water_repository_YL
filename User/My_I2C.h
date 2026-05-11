#ifndef  __MY_I2C_H__
#define  __MY_I2C_H__

#include "Config.h"
#include "Project.h"

#define	Slaveaddr	0x22

#define	IIC_SDA_H	SET_PA1_H
#define	IIC_SDA_L	SET_PA1_L

#define	IIC_SCL_H	SET_PA0_H
#define	IIC_SCL_L	SET_PA0_L

#define	IIC_SDA_IN	SET_PA1_IO_IN
#define	IIC_SDA_PUT	SET_PA1_IO_OUT
#define	Read_SDA		GET_PA1

void	My_IIC_Start(void);
void  My_IIC_Stop(void);
uchar  My_IIC_WaitAck(void);
void  My_IIC_SendACK(uchar Ack);
void  My_IIC_Write8bit(uchar WrData);
uchar  My_IIC_Read8bit(void);
void  My_WriteByte(uchar A1WrAdd,uchar A1WrData);
uchar  My_ReadChipReg(uchar A1RdAdd);
void Delay_Us(uint us);


#endif

