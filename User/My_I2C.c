#include "Config.h"
#include "My_I2C.h"
#include "Project.h"



void	My_IIC_Start(void)
{//当SCL和SDA为高电平时，如果SDA由高变低，就产生起始条件，SCL为高时SDA的数据才有效
	IIC_SDA_H;
	Delay_Us(5);
	IIC_SCL_H;
	Delay_Us(5);
	IIC_SDA_L;
	Delay_Us(5);
	IIC_SCL_L;//保持IIC总线
}
//==================================================================================
//IIC停止信号
//==================================================================================
void  My_IIC_Stop(void)
{//当SCL为高电平时，如果SDA由低变高，就产生停止条件
	IIC_SCL_L;
	Delay_Us(5);
	IIC_SDA_L;
	Delay_Us(5);
	IIC_SCL_H;
	Delay_Us(5);
	IIC_SDA_H;  
}
//==================================================================================
//IIC等待应答信号
//==================================================================================
uchar  My_IIC_WaitAck(void)
{
	uchar WaitTimeCnt=0;
	uchar	temp;
	
	IIC_SDA_H;
	
	IIC_SDA_IN;//释放SDA，设SDA为输入
	
	do{//如果收到低电平应答或无应答一段时间跳出死循环
			Delay_Us(5);
	    WaitTimeCnt++;
	  }while((Read_SDA) && (WaitTimeCnt<5));
	if(Read_SDA)
		temp = 1;
	else
		temp = 0;
	IIC_SCL_H;
	Delay_Us(5);
	IIC_SCL_L;
	IIC_SDA_PUT;//重新设SDA为输出
	return temp;
}
//==================================================================================
//IIC是否发送应答位
//==================================================================================
void  My_IIC_SendACK(uchar Ack)
{
	if(Ack==1)
		IIC_SDA_L;//发送应答位
	else
		IIC_SDA_H;//不发送应答位
	
	Delay_Us(5);
	IIC_SCL_H;
	Delay_Us(5);
	IIC_SCL_L;
}
//==================================================================================
//IIC写8位数据
//==================================================================================
void  My_IIC_Write8bit(uchar WrData)
{
	uchar  WrDataCnt=0;

	for(WrDataCnt=0;WrDataCnt<8;WrDataCnt++)
	{
		if((WrData<<WrDataCnt)&0x80)
			IIC_SDA_H;
		else
			IIC_SDA_L;
		
		Delay_Us(5);
		IIC_SCL_H;
		Delay_Us(5);
		IIC_SCL_L;
	}
}
//==================================================================================
//IIC读8位数据
//==================================================================================
uchar  My_IIC_Read8bit(void)
{
	uchar  RdDataCnt=0,RdData=0;

	IIC_SDA_IN;
	
	for(RdDataCnt=0;RdDataCnt<8;RdDataCnt++)
	{
		IIC_SCL_H;
		Delay_Us(5);
		 
		RdData<<=1;
		if(Read_SDA)
		  RdData |= 0x01;
		
		IIC_SCL_L;
		Delay_Us(5);
	}
	
	IIC_SDA_PUT;
	
	return(RdData);
}
//==================================================================================
//MCU写数据到A1指定寄存器地址
//==================================================================================
void  My_WriteByte(uchar WrAdd,uchar WrData)
{
	My_IIC_Start();
	My_IIC_Write8bit(Slaveaddr);//从机地址-写
	My_IIC_WaitAck();
	My_IIC_Write8bit(WrAdd);//A1内部寄存器地址
	My_IIC_WaitAck();
	My_IIC_Write8bit(WrData);//写数值
	My_IIC_WaitAck();
	My_IIC_Stop();
}
//==================================================================================
//MCU写数据到A1指定寄存器地址，并检验，此函数可做IIC通信成功的检测
//==================================================================================
void  My_WriteChipReg(uchar ChipRegAdd,uchar ChipRegValueA)
{
	uchar  ChipRegValueB=0,WaitTimeCnt=0;

	do{
		My_WriteByte(ChipRegAdd,ChipRegValueA);
		Delay_Us(5);
		ChipRegValueB=My_ReadChipReg(ChipRegAdd);
		
		if(ChipRegValueB!=ChipRegValueA)
		{
			Delay_Ms(10);
			WaitTimeCnt++;
		}
	}while(ChipRegValueB!=ChipRegValueA);
}
//==================================================================================
//MCU读A1指定寄存器地址的数据
//==================================================================================
uchar  My_ReadChipReg(uchar RdAdd)
{
	uchar RdData=0;

	My_IIC_Start();
	My_IIC_Write8bit(Slaveaddr);//从机地址-写 
	My_IIC_WaitAck();
//	if(! My_IIC_WaitAck())
//	{
		My_IIC_Write8bit(RdAdd);//A1内部寄存器地址
		My_IIC_WaitAck();
		My_IIC_Start();
		My_IIC_Write8bit(Slaveaddr | 0x01);//从机地址-读
		My_IIC_WaitAck();
		RdData=My_IIC_Read8bit();//读数值
		
		My_IIC_SendACK(0);//不应答
		My_IIC_Stop();
//	}
	
	return RdData;
}

//void My_Read_N_Reg(uchar* RdAdd,uchar len)
//{
//	uchar i=0;
//	for(i=0;i<len;i++)
//	{
//		My_ReadChipReg(RdAdd+i);
//	}
//}

