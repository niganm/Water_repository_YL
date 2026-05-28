#include "Config.h"

#if IICS_EN
	uint data  IICS_PA_Soft_Cnt = 0;
	uint xdata SCLEN_SoftCnt = 0; 
	
	uchar xdata IICAddData=0;  
	uchar xdata IICCnt=0; 
	
  xdata uchar  IIC_Full_Wirte_flag =0;
  xdata uchar  IIC_Null_Wirte_flag =0;
  
  
  xdata uchar  IIC_Full_Wirte_low =0 ;
  xdata uchar  IIC_Full_Wirte_high =0;
  xdata uchar  IIC_Null_Wirte_low =0 ;
  xdata uchar  IIC_Null_Wirte_high =0;
	
#endif 
  uchar i2c_rxbuf[2];
  uchar Vsion =0x06; //version

#if IICS_EN
	#if (TRACEMODE==0)
	//-----------------------------------------------------------------//
	//函数名称： void IIC_Slave_Init(uchar IICSlaveAddr,uchar iic_port)
	//函数功能： IIC从机初始化
	//输入参数： uchar IICSlaveAddr:IIC从机地址,iic_port:0:(PA1/PA0-SDA_A/SCL_A),1:(PC0/PB5-SDA_B/SCL_B),2:(PD6/PA1-SDA_C/SCL_C)
	//输出参数： 无
	//返 回 值： 无
	//-----------------------------------------------------------------//

	void IIC_Slave_Init(uchar IICSlaveAddr,uchar iic_port)
	{
		EA = 0;//关总中断;
		IIC_IP_SET; //设置IIC中断优先级为高，根据实际应运设置优先级
		IIC_INT_FLAG_CLR;//清除IIC中断标志位 
		if(iic_port == 0)
		{
			TRISA |= 0x03;//设置SDA、SCL为输入；(PA1/PA0-SDA_A/SCL_A)
		}
		else if(iic_port == 1)
		{
				TRISC |= 0x01;
				TRISB |= 0x20;//设置SDA、SCL为输入；(PC0/PB5-SDA_B/SCL_B)
		}
		else if(iic_port == 2)
		{
				TRISD |= 0x40;
				TRISA |= 0x02;//设置SDA、SCL为输入；(PD6/PA1-SDA_C/SCL_C)			
		}
		
		IICADD = IICSlaveAddr;//设置IIC从机地址；
		
		IICCON |= IIC_EN;//IIC工作使能
		IICCON |= (IIC_SR);//IIC转换速率适应100K
		IICCON |= IIC_SCLEN;//SLC时钟正常工作
		IICCON &= (~IIC_W_SCL_EN);//不使能写拉低,根据IIC主机读写时序设置
		IICCON |= (IIC_R_SCL_EN);//使能读拉低，根据IIC主机读写时序设置
		IIC_FIL_SEL(2);//1:为数字滤波(开数字滤波，Sleep模式下无唤醒功能)；2为模拟滤波；3为模拟和数字滤波(开数字滤波，Sleep模式下无唤醒功能);
		IIC_IO_MAP(0);//0:映射到SDA0_A/SCL0_A；1:映射到SDA0_B/SCL0_B；2:映射到SDA0_C/SCL0_C；
		IIC_IE_SET; //开IIC中断使能
		EA = 1;//开总中断；
	}
	//-----------------------------------------------------------------//
	//函数名称： void Master_Read_Data()  
	//函数功能： 将发送的数据写入IICBUF
	//输入参数： 无
	//输出参数： 无
	//返 回 值： 无
	//-----------------------------------------------------------------//

//	extern uchar sen_data;

	void Master_Read_Data()    
	{   
		uchar tmp;
		
		switch(IICAddData)
		{
			
		    case 0x24:		
			{

				tmp=Vsion;			//版本号
				break;
			}
			case 0x25:		
			{

				tmp=Read_Cal_Flag;//标定状态回读
				break;
			}

			case 0x26:	
			{

				tmp=Water_Out;		//需要发送的数据  flaaaaaaa=0x0F ,IIC协议是可以读出来的，但是Water_Out不行
				break;
			}
			
			case 0x27:		
			{

				tmp=0;	//base_line数值 ，高8位
				break;
			}
			
			case 0x28:		
			{

				tmp=EEPROM_buf.Null_Data[0]>>8;	//base_line数值 ，高8位
				break;
			}
			case 0x29:		
			{

				tmp=EEPROM_buf.Null_Data[0];		//base_line数值 ，低8位
				break;
			}
			
			case 0x2A:		
			{

				tmp=EEPROM_buf.Raw_Data_Fil[0]>>8;		//raw_Data数值 ，高8位,滤波后的
				break;
			}
			
			case 0x2B:		
			{

				tmp=EEPROM_buf.Raw_Data_Fil[0];	    //raw_Data数值 ，低8位，滤波后的
				break;
			}
			case 0x2C:		
			{

				tmp=Full_Diff>>8;		//raw_Data数值 ，高8位,滤波后的
				break;
			}
			
			case 0x2D:		
			{

				tmp=Full_Diff;	    //raw_Data数值 ，低8位，滤波后的
				break;
			}
			case 0x2E:		
			{

				tmp=Null_Diff>>8;		//raw_Data数值 ，高8位,滤波后的
				break;
			}
			
			case 0x2F:		
			{

				tmp=Null_Diff;	    //raw_Data数值 ，低8位，滤波后的
				break;
			}
			case 0x30:		
			{

				tmp=pull_i_value[0]>>8;		//raw_Data数值 ，高8位,滤波后的
				break;
			}
			
			case 0x31:		
			{

				tmp=pull_i_value[0];	    //raw_Data数值 ，低8位，滤波后的
				break;
			}			
			
					
			default:break;
		
		}
		IICAddData++;
		IICBUF = tmp;
		SCLEN_SET;
	}
	//-----------------------------------------------------------------//
	//函数名称： void Master_Write_Data()  
	//函数功能： 从IICBUF读取数据
	//输入参数： 无
	//输出参数： 无
	//返 回 值： 无
	//-----------------------------------------------------------------//
	void Master_Write_Data() 
	{   
		uchar tmp;
		tmp = IICBUF;
		if(!IICCnt)
			{
				IICAddData=tmp;
				IICCnt=1;
			}else 
			{
				switch(IICAddData++)
				{
		
		//------------------示例-----------------------------------------------------------		
		//------------------根据使用的寄存器地址，自行编辑从机接收，主机发送过来的数据-----		
//					case 0x30:			//将主机写入0x30地址寄存器的值，保存在tmp变量中
//						tmp=IICBUF;
//						if(tmp == 0x55)
//							SOFT_RST = 0x55;	//软件复位	
//						break;
					case 0x25:
					{						
						tmp=IICBUF;
                        Cal_Flag = tmp;						
						break;
					}
					
					case 0x27:
					{						
						tmp=IICBUF;
						if(tmp == 0x55)
						SOFT_RST = 0x55;	//软件复位	
						break;
					}
					
					case 0x2C:		
					{

						tmp=IICBUF;		//raw_Data数值 ，高8位,滤波后的
						IIC_Full_Wirte_high = tmp;	
						
						if (IIC_Full_Wirte_flag==0)
						{
						IIC_Full_Wirte_flag=1;
						}
						
						break;
					}
					
					case 0x2D:		
					{

						tmp=IICBUF;	    //raw_Data数值 ，低8位，滤波后的
						IIC_Full_Wirte_low = tmp;
						if (IIC_Full_Wirte_flag==1)
						{
						IIC_Full_Wirte_flag=2;
						}
						
					
						break;
					}
					case 0x2E:		
					{

						tmp=IICBUF;		//raw_Data数值 ，高8位,滤波后的
						IIC_Null_Wirte_high =tmp ;	
						if (IIC_Null_Wirte_flag==0)
						{
						IIC_Null_Wirte_flag=1;
						}
						
						
						break;
					}					
					case 0x2F:		
					{
						tmp=IICBUF;	    //raw_Data数值 ，低8位，滤波后的
						IIC_Null_Wirte_low = tmp;	
						if (IIC_Null_Wirte_flag==1)
						{
						IIC_Null_Wirte_flag=2;
						}
						
						break;
					}

					default:break;
				}
			}
	} 
	//-----------------------------------------------------------------//
	//函数名称： void IIC_ISR_PA() interrupt 10 
	//函数功能： PA口IIC中断子函数
	//输入参数： 无
	//输出参数： 无
	//返 回 值： 无
	//-----------------------------------------------------------------//
	void IIC_ISR_PA() interrupt 10
	{
			uchar tmp;
			IIC_INT_FLAG_CLR;//清除IIC中断标志位
			if((IICCON & 0x10) == 0)
			{
				IICCON |= (IIC_R_SCL_EN);//使能读拉低，根据IIC主机读写时序设置
			}
			if (IICS_WCOL)//写冲突标志位
			{ 
					IICS_WCOL_CLR;
			}
			if (IICS_RECOV)//读冲突标志位  
			{
					IICS_RECOV_CLR;
					tmp = IICBUF;
			}
			if (IICS_AD == 0)//是地址
			{	 
				IICCnt=0;
					if (IICS_RW)//主机读 
					{
							Master_Read_Data();
							SCLEN_SET; 
					}
					else //主机写
					{
							tmp = IICBUF;
					}   
			}
			else 
			{
					if (IICS_RW)//主机读 
					{        
							Master_Read_Data();
							SCLEN_SET;	  
					}
					else//主机写  
					{   
						if (IICS_BF) 
						{ 
							Master_Write_Data();
						}
					}
			}
			SCLEN_SET;
	}
	
	#endif
#endif//PA_SLAVE
