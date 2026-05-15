#include "Config.h"
#include "Water.h"
#include "Project.h"
extern xdata uchar  IIC_Full_Wirte_flag ;
extern xdata uchar  IIC_Null_Wirte_flag ;
  
  
extern  xdata uchar  IIC_Full_Wirte_low ;
extern  xdata uchar  IIC_Full_Wirte_high;
extern  xdata uchar  IIC_Null_Wirte_low ;
extern  xdata uchar  IIC_Null_Wirte_high;

extern xdata uint Cal_again_CNT;

/********************      全局变量结构体    *********************** */ 

xdata EEPROM EEPROM_buf;
xdata Flag   Flag_buf;
xdata Water  Water_buf;
xdata CAL    Cal_buf;
/********************      全局变量结构体    *********************** */ 



xdata uint Last_Fil_Num[SNS_NUM] = {0}; //保存上一次的滤波数据

uchar Cal_Flag=0 ;//写入的标定标志位  

uchar Read_Cal_Flag=0;
uchar Water_Out;//水位结果输出

xdata uint Full_Diff = 2700;  //6000
xdata uint Null_Diff = 200;   //4000
bit Raw_Data_Renew_Flag;


uchar CAL_again=0;


xdata  uchar Water_CAL_Catch_data_done_flag=0;




void Save_Data_Full_Null_Procesion(void)
{
	uchar i;
	for (i = 0; i < SNS_NUM * 4 + 5; i++)     EEPROM_buf.EEP_Data[i] = 0;   //数组数值清0
	
	 EEP_Read();  //数据读取
	if (EEPROM_buf.EEP_Data[SNS_NUM * 4] == 0x55) //已标定校准
	{
		 if(IIC_Full_Wirte_flag==2) //写入满水阈值
		 {
	      IIC_Full_Wirte_flag=0;
		  EEPROM_buf.EEP_Data[SNS_NUM * 4  + 1]=IIC_Full_Wirte_high;	
		  EEPROM_buf.EEP_Data[SNS_NUM * 4  + 2]=IIC_Full_Wirte_low;				 
	      Eeprom_Erase_Page();
          Eeprom_Write_NBytes(0, EEPROM_buf.EEP_Data, SNS_NUM * 4 + 5); //将读到的EEP_Data内的各元素的值写入 EEPROM区域里面
		   
		 }
			 
		 else if (IIC_Null_Wirte_flag==2)  //写入缺水阈值
		 {
		  IIC_Null_Wirte_flag=0;
		  EEPROM_buf.EEP_Data[SNS_NUM * 4  + 3]=IIC_Null_Wirte_high;	
		  EEPROM_buf.EEP_Data[SNS_NUM * 4  + 4]=IIC_Null_Wirte_low;
		  Eeprom_Erase_Page();
          Eeprom_Write_NBytes(0, EEPROM_buf.EEP_Data, SNS_NUM * 4 + 5); //将读到的EEP_Data内的各元素的值写入 EEPROM区域里面
		 
		 }
		 
		 EEP_Read();  //回读，刷新阈值的最新数值
		
		
	}
	else  //懒得写了
	{
	
	 return ;
	}
	

}



uint Filter_Dispose(uchar Fil_Ch)   //滤波函数
{
    float mi_data_Filter;
    uint Ch_Fil_Num = 0;

    if (Last_Fil_Num[Fil_Ch] == 0)
    {
        Ch_Fil_Num = Last_Fil_Num[Fil_Ch] = raw_data[Fil_Ch];
        return Ch_Fil_Num;
    }

    mi_data_Filter = (0.3) * ((float) raw_data[Fil_Ch]) + (0.7) * (float) Last_Fil_Num[Fil_Ch];
    Ch_Fil_Num = (uint) mi_data_Filter;
    Last_Fil_Num[Fil_Ch] = Ch_Fil_Num;
    return Ch_Fil_Num;
}


void EEP_Read()    
{
    uchar i;

    for (i = 0; i < SNS_NUM * 4 + 5; i++)
    {
        EEPROM_buf.EEP_Data[i] = Eeprom_Read_Byte(i);  //每个EEP_Data[i]数组的元素各自读取Eeprom_Read_Byte(i)里的元素值，
    }

    if (EEPROM_buf.EEP_Data[SNS_NUM * 4] == 0x55) //已校准
    {
		Read_Cal_Flag=0x01;  //已标定过的
        for (i = 0; i < SNS_NUM; i++)
        {
            EEPROM_buf.Null_Data[i]   = EEPROM_buf.EEP_Data[i * 2] << 8 | EEPROM_buf.EEP_Data[i * 2 + 1];
            EEPROM_buf.Pull_i_Data[i] = EEPROM_buf.EEP_Data[SNS_NUM * 2 + i * 2] << 8 | EEPROM_buf.EEP_Data[SNS_NUM * 2 + i * 2 + 1];
        }
		Full_Diff = EEPROM_buf.EEP_Data[SNS_NUM * 4 + 1] <<8 | EEPROM_buf.EEP_Data[SNS_NUM * 4 + 2];  
		Null_Diff = EEPROM_buf.EEP_Data[SNS_NUM * 4 + 3] <<8 | EEPROM_buf.EEP_Data[SNS_NUM * 4 + 4];
	
		
    }
    else
    {
		Read_Cal_Flag=0x00; //未标定过的
     
    }
}



xdata uint Cal_Time_Count_500MS=0;
xdata uint Obtain_Value_CNT=0;


bit judge_time_flag=0;  //40ms标志位，1表示40ms到达，可以获取一次数值了

void CAL_Fil_Time(void)  //标定滤波数据采集时间函数,1MS执行一次
{
    uchar i;
    Obtain_Value_CNT++;//每1ms计数一次
    base_line[9]=Flag_buf.Cal_Flag;
    base_line[8]++;

    if (Flag_buf.Cal_Flag==1) //主机校准标志位，1表示已进入校准流程
    {
        if (adjust_done_flag)//自适应调整完成标志位，1表示自适应调整完成
        {
            if (Flag_buf.Cal_500MS_Flag==0)//如果500ms标志位没有被置位，继续计数
            {
                Cal_Time_Count_500MS++;          //500ms计数
                if (Cal_Time_Count_500MS >= 1500) //500ms到达
                {
                    base_line[7]++;
                    Cal_Time_Count_500MS = 0;
                    Flag_buf. Cal_500MS_Flag = 1;          //500ms标志位被置位，表示500ms到达
                   
                }
            }
        }

    }

    if (Obtain_Value_CNT>=40)  //每次40毫秒获取一次数值
	{
        base_line[10]++;
		judge_time_flag = 1;
	    Obtain_Value_CNT= 0;	
        EEPROM_buf.Raw_Data_Fil[0] = Filter_Dispose (0);
        EEPROM_buf.Raw_Data_Fil[1] = Filter_Dispose (1);


        if (Flag_buf.Cal_500MS_Flag) //如果500ms标志位被置位，表示500ms到达，开始采集校准数据
        {  
            if (Cal_buf.CAL_Fil_Queet_CNT<8)//采8个值
            {
            Cal_buf.CAL_Fil_Queet_0[Cal_buf.CAL_Fil_Queet_CNT]=EEPROM_buf.Raw_Data_Fil[0];
            Cal_buf.CAL_Fil_Queet_1[Cal_buf.CAL_Fil_Queet_CNT]=EEPROM_buf.Raw_Data_Fil[1];

            Cal_buf.CAL_Fil_Queet_CNT++;                                
            }
            else  //如果已经采完8个值，开始处理数据  
            {
                Flag_buf.Cal_500MS_Flag=0; //500ms标志位清零，停止采集
                Cal_buf.CAL_Fil_Queet_CNT=0;    //采集完成，计数清零，为下一次采集做准备
                Water_CAL_Catch_data_done_flag = 1; //采集完成标志    
                base_line[11]++;    
                for (i = 0; i < 8; i++)
                {
                    base_line[12+i] =  Cal_buf.CAL_Fil_Queet_0[i]; //将采集到的校准数据赋值给基线，为后续水位判断做准备
                    raw_data[12+i]  =  Cal_buf.CAL_Fil_Queet_1[i];
                }
                
            }   

        }
	}
}

void Water_Data_handle(void)//水位数据处理函数
{
    uchar i,j;
    uint temp=0;
 

    if (Water_CAL_Catch_data_done_flag)
    {
        raw_data[7]++;
        for (i = 0; i < 8 - 1; i++)  //从小到大  冒泡排序检测通道的采集数值
            {
            for (j = 0; j < 8 - 1 - i; j++) 
                {
                if (Cal_buf.CAL_Fil_Queet_0[j] > Cal_buf.CAL_Fil_Queet_0[j + 1])
                    {
                    // 交换
                        temp = Cal_buf.CAL_Fil_Queet_0[j];
                        Cal_buf.CAL_Fil_Queet_0[j] = Cal_buf.CAL_Fil_Queet_0[j + 1];
                        Cal_buf.CAL_Fil_Queet_0[j + 1] = temp;
                    }
                }
            }

							
        for (i = 0; i < 8 - 1; i++)//从小到大  冒泡排序辅助通道的采集数值
            {
            for (j = 0; j < 8 - 1 - i; j++) 
                {
                    if (Cal_buf.CAL_Fil_Queet_1[j] > Cal_buf.CAL_Fil_Queet_1[j + 1]) 
                        {
                            // 交换
                            temp = Cal_buf.CAL_Fil_Queet_1[j];
                            Cal_buf.CAL_Fil_Queet_1[j] = Cal_buf.CAL_Fil_Queet_1[j + 1];
                            Cal_buf.CAL_Fil_Queet_1[j + 1] = temp;
                            
                        }
                }


            }
        for (i = 2; i <= 5; i++) //对中间辅助通道的四个数据求和
            {  
                Cal_buf.Queet_Sum[0] += Cal_buf.CAL_Fil_Queet_0[i];
            }
		for (i = 2; i <= 5; i++) //对中间辅助通道的四个数据求和
            {  
                Cal_buf.Queet_Sum[1] += Cal_buf.CAL_Fil_Queet_1[i]; 
            }
		Cal_buf.Queet_average[0]=(uint)(Cal_buf.Queet_Sum[0]>>2);  //对检测通道总和除于4，输出最终平均值
		Cal_buf.Queet_average[1]=(uint)(Cal_buf.Queet_Sum[1]>>2);  //对辅助通道总和除于4，输出最终平均值
        

        Cal_buf.Queet_Sum[0]=0; //求和完成后，清零，准备下一次校准使用
        Cal_buf.Queet_Sum[1]=0; 
        Water_CAL_Catch_data_done_flag = 0; //采集完成标志位清零，准备下一次校准使用


    
    }   
}



void  Water_Calibration()//水位数据标定   固定水位的电流源
{
    uchar i;

    if (Flag_buf.Cal_Flag==1)  //电流源的标定保存
    {
        
        Flag_buf.Updata_CAL_flag=1;     //在标定中
		adjust_done_flag=0;    //当adjust_done_flag为0时，重新自适应过程
        // Eeprom_Erase_Page();   //擦除EEPROM的第0页，为了后续写入标定数据做准备
		while (adjust_done_flag == 0)  //没自适应完一直卡在while里面，并喂狗
		{
			WDT_CTRL = 7;
            AS907XDT_M_Set_Touch_Flag();

		}	

        while(Water_CAL_Catch_data_done_flag == 0)  //等待水位标定数据准备好
        {
            WDT_CTRL = 7;
            AS907XDT_M_Set_Touch_Flag();

        }

        if (adjust_done_flag)
		{
           

            for (i = 0; i < SNS_NUM; i++) 
            {
                EEPROM_buf.Pull_i_Data[i]=pull_i_value[i];
            }

            Water_Data_handle(); //水位数据处理，得到最终的平均值  
            raw_data[5] ++; 
            
		   for (i = 0; i < SNS_NUM; i++)
			{
				EEPROM_buf.EEP_Data[i * 2] = Cal_buf.Queet_average[i]>> 8;
				EEPROM_buf.EEP_Data[i * 2 + 1] = Cal_buf.Queet_average[i]; //空值
				EEPROM_buf.EEP_Data[SNS_NUM * 2 + i * 2] = pull_i_value[i] >> 8;
				EEPROM_buf.EEP_Data[SNS_NUM * 2 + i * 2 + 1] = pull_i_value[i]; //电流源
				
				
			}

        EEPROM_buf.EEP_Data[SNS_NUM * 4] = 0x55;   //EEP_Data[SNS_NUM * 4]最后的一个元素记录 0x55确认标定
		EEPROM_buf.EEP_Data[SNS_NUM * 4 + 1] =Full_Diff >> 8;  //满水阈值
		EEPROM_buf.EEP_Data[SNS_NUM * 4 + 2] =Full_Diff ;
		EEPROM_buf.EEP_Data[SNS_NUM * 4 + 3] =Null_Diff >> 8;  //缺水阈值
		EEPROM_buf.EEP_Data[SNS_NUM * 4 + 4] =Null_Diff ;
		
        Eeprom_Erase_Page();
        raw_data[6]++;
        Eeprom_Write_NBytes(0, EEPROM_buf.EEP_Data, SNS_NUM * 4 + 5); //将读到的EEP_Data内的各元素的值写入 EEPROM区域里面

        for (i = 0; i < SNS_NUM * 4 + 5; i++)
            EEPROM_buf.EEP_Data[i] = 0;   

            EEP_Read();
            Flag_buf.Updata_CAL_flag=0;
            Flag_buf.Cal_Flag=0;
		}


    }
	
}



void Water_Judge()   //有水没水判断
{
    uint i;

    if (EEPROM_buf.EEP_Data[SNS_NUM * 4] == 0x55) //已校准
    {
        for(i = 0; i < SNS_NUM; i++)
        {
            base_line[i + SNS_NUM + 1] =EEPROM_buf. Null_Data[i];
            raw_data [i + SNS_NUM + 1] =EEPROM_buf. Raw_Data_Fil[i];
           


            if((EEPROM_buf.Raw_Data_Fil[i] + Full_Diff < EEPROM_buf.Null_Data[i]) && (((Water_Out) & (1 << i)) == 0))
            {
                Water_buf.Differ_Min_Cnt[i] = 0;
                Water_buf.Differ_Max_Cnt[i]++;

                if(Water_buf.Differ_Max_Cnt[i] > 5)
                {
                    Water_buf.Differ_Max_Cnt[i] = 0;
                    Water_Out |= (1 << i);
                }
            }
            else
            {
                Water_buf.Differ_Max_Cnt[i] = 0;
            }

            if((EEPROM_buf.Raw_Data_Fil[i] + Null_Diff > EEPROM_buf.Null_Data[i]) && (((Water_Out) & (1 << i)) ))
            {
                Water_buf.Differ_Max_Cnt[i] = 0;
                Water_buf.Differ_Min_Cnt[i]++;

                if(Water_buf.Differ_Min_Cnt[i] > 5)
                {
                    Water_buf. Differ_Min_Cnt[i] = 0;
                    Water_Out &= ~(1 << i);
                }
            }
            else
            {
                Water_buf.Differ_Min_Cnt[i] = 0;
            }


        }
    }
}
