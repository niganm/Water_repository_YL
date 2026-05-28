#ifndef  __WATER_H__
#define  __WATER_H__


typedef struct 
{
   uint  Null_Data[SNS_NUM];            //缺水数据
   uint  Pull_i_Data[SNS_NUM];          //电流源数据
   uint  Raw_Data_Fil[SNS_NUM];         //滤波后的数据
   uchar EEP_Data[SNS_NUM * 4 + 5];     //EEPROM数据缓存区，前2*SNS_NUM个元素存储Null_Data和Pull_i_Data，最后5个元素存储标定状态、满水阈值和缺水阈值
} EEPROM;  //EEPROM数据结构体

typedef struct 
{
   volatile uchar Updata_CAL_flag;      //在标定中标志位，1表示正在标定过程中
   volatile uchar Cal_500MS_Flag;       //500ms标志位，1表示500ms到达，可以采集一次校准数据了
   volatile uchar CAL_again;            //再次标定标志位，1表示需要再次 标定    
   volatile uchar Catch_data_done_flag; //采集完成标志位，1表示已经采集完8个校准数据了
   volatile uchar Cal_Flag;             //主机校准标志位，1表示已进入校准流程
} Flag;  //标志位结构体

typedef struct 
{
   uchar Full_Diff;                     //满水阈值
   uchar Null_Diff;                     //缺水阈值
   uchar CAL_Fil_Queet_CNT;             //校准滤波队列计数器，记录已经采集了多少个校准数据
   uint  CAL_Fil_Queet_0[8];            //校准滤波队列0，存储采集到的8个校准数据
   uint  CAL_Fil_Queet_1[8];            //校准滤波队列1，存储采集到的8个校准数据
   ulong Queet_Sum[SNS_NUM];            //校准滤波队列0的和
   uint  Queet_average[SNS_NUM];        //校准滤波队列0的平均值
   
} CAL;  //标定数据结构体

typedef struct 
{
   uchar Differ_Max_Cnt[SNS_NUM];
   uchar Differ_Min_Cnt[SNS_NUM];
} Water; //水位判断结构体

extern  xdata EEPROM  EEPROM_buf;
extern  xdata Flag    Flag_buf;
extern  xdata Water   Water_buf;
extern  xdata CAL     Cal_buf;

void Water_Calibration();
void Water_Judge() ;
void CAL_Fil_Time(void);

#endif

