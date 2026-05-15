#include "Config.h"


/****************************************************************/
//函数名：void Project(void)
//功  能：项目项目功能函数
//参  数：无
//返回值：无
/****************************************************************/
void Project(void)//范例
{
    uchar i;
//	EEP_Read(); 


   if (PB5==0)
   {
	Flag_buf.Cal_Flag=1;  //进入标定流程
   }


	if(Flag_buf.Cal_Flag)
	{
	  Read_Cal_Flag=0x01;  //已标定过的
	}
	else 
	{
		
	  	  switch(Water_Out)
		{
			case 1:{ 
							
							SET_PD2_H;  //有水亮灯
							break;
							
			}				 
			default: 
			        { 
							SET_PD2_L;  //没水灭灯
							break;
							}
		}
	
	}	

  Save_Data_Full_Null_Procesion();

    for (i = 0; i < SNS_NUM; i++)
    {
        EEPROM_buf.Raw_Data_Fil[i] = Filter_Dispose(i);//低通滤波
    }

    Water_Calibration();

    if(Raw_Data_Renew_Flag)  //每次跑完一轮进入触摸中断一次就会判断水位的判断
    {
        Raw_Data_Renew_Flag = 0;
        Water_Judge();
    }

    raw_data[SNS_NUM] = Water_Out;
	base_line[5] = EEPROM_buf.Pull_i_Data[0] ;
	base_line[6] = EEPROM_buf.Pull_i_Data[1] ;
	// raw_data[8]= Water_CAL_Catch_data_done_flag;
}