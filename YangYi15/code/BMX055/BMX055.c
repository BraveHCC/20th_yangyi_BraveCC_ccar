/*
 * BMX055.c
 *
 *  Created on: 2022年4月14日
 *      Author: 86136
 */
#include "zf_driver_soft_iic.h"
#include "zf_common_headfile.h"
#include "BMX055.h"
#include "Attitude_Calculation.h"

static soft_iic_info_struct BMX055_IIC_struct;
int BMX_flag = 0;
int yaw_correct_flag = 0;
int32 yaw_correct_counter = 0;

#define BMX055_delay 100

#define simiic_delay()  for(uint32 i = BMX055_delay; i--; )
#define  simiic_write_reg(dev_add,reg,dat)     soft_iic_write_8bit_register(&BMX055_IIC_struct,reg,dat)
#define simiic_read_reg(dev_add,reg)     soft_iic_read_8bit_register(&BMX055_IIC_struct,reg)
#define  simiic_read_regs(dev_add,reg,dat_add,len)      soft_iic_read_8bit_registers(&BMX055_IIC_struct,reg,dat_add,len)

extern float QZAngle,AccZAngle;
float GYRO_Speed_Z=0;
float ori_pitch=0;
float pitch = 0;
float roll  = 0;
float yaw   = 0;
float yaw2  = 0;
float pitch_rate = 0;
float roll_rate  = 0;
float yaw_rate   = 0;


uint8 testid= 0;

void BMX055_IIC_init(void)
{
    soft_iic_init(&BMX055_IIC_struct,IIC_BMX055_ACC_ADR,BMX055_delay,P02_5,P02_4);//软件IIC初始化
}

uint8  BMX055_init(void)//引脚的配置在逐飞模拟iic的库里
{
  uint8 ErrCount = 0;

   /************************************/
  /*加速度配置*/
  /************************************/
  while(simiic_read_reg(IIC_BMX055_ACC_ADR, BMX055_ACC_ID) != 0xFA)   /////确认芯片ID
  {
     ErrCount++;
    if(ErrCount > 5)
      return 0;
  }
  simiic_write_reg(IIC_BMX055_ACC_ADR, BMX055_ACC_PMURANGE, 0x05);  ///4G
  simiic_delay();
  simiic_write_reg(IIC_BMX055_ACC_ADR, BMX055_ACC_PMUBW, 0x0F);   ///1000HZ
  simiic_delay();
  simiic_write_reg(IIC_BMX055_ACC_ADR, BMX055_ACC_PMULPM, 0x00);  ///Normal MODE


   /************************************/
  /*陀螺仪配置*/
  /************************************/
  BMX055_IIC_struct.addr = IIC_BMX055_GYRO_ADR;
  ErrCount = 0;
  while(simiic_read_reg(IIC_BMX055_GYRO_ADR, BMX055_GYRO_ID) != 0x0F)   /////确认芯片ID
  {
    ErrCount++;
    if(ErrCount > 5)
      return 0;
   }
  simiic_write_reg(IIC_BMX055_GYRO_ADR, BMX055_GYRO_RANGE, 0x01);   ///+-1000
  simiic_delay();
  simiic_write_reg(IIC_BMX055_GYRO_ADR, BMX055_GYRO_BW, 0x02);     ///1000HZ
  simiic_delay();
  simiic_write_reg(IIC_BMX055_GYRO_ADR, BMX055_GYRO_LPM, 0x00);   ///Normal MODE
  simiic_delay();
  simiic_write_reg(IIC_BMX055_GYRO_ADR, BMX055_GYRO_RATEHBW, 0x08);   ///高通滤波 ，可以不要
  simiic_delay();


  /************************************/
  /*磁力计配置*/
  /************************************/
  BMX055_IIC_struct.addr = IIC_BMX055_MAG_ADR;
  ErrCount = 0;
  simiic_write_reg(IIC_BMX055_MAG_ADR, BMX055_MAG_POM, 0x81);
  simiic_delay();
  while(simiic_read_reg(IIC_BMX055_MAG_ADR, BMX055_MAG_ID) != 0x32)   /////确认芯片ID
  {
    ErrCount++;
    if(ErrCount > 5)
      return 0;
  }
  simiic_write_reg(IIC_BMX055_MAG_ADR, BMX055_MAG_DATARATE, 0x38);   ///输出速率30HZ
  simiic_delay();
  simiic_write_reg(IIC_BMX055_MAG_ADR, BMX055_MAG_INTEN, 0x00);      ///不使能中断
  simiic_delay();

  return 1;
}

//////错误读取将返回false
uint8 BMX055_DataRead(BMX055Datatypedef *Q, uint8 type)
{
  uint8 datatemp[6] = {0};

  BMX055_IIC_struct.addr = IIC_BMX055_GYRO_ADR;

  simiic_read_regs(IIC_BMX055_GYRO_ADR, BMX055_GYRO_XDATALSB, datatemp, 6);
  Q->GYROXdata = (float)((int16)((datatemp[1] << 8) | datatemp[0]));
  Q->GYROYdata = (float)((int16)((datatemp[3] << 8) | datatemp[2]));
  Q->GYROZdata = (float)((int16)((datatemp[5] << 8) | datatemp[4]));

  BMX055_IIC_struct.addr = IIC_BMX055_ACC_ADR;

  simiic_read_regs(IIC_BMX055_ACC_ADR, BMX055_ACC_XDATALSB, datatemp, 6);
  Q->ACCXdata = (float)((int16)((datatemp[1] << 8) | datatemp[0]) >> 4);
  Q->ACCYdata = (float)((int16)((datatemp[3] << 8) | datatemp[2]) >> 4);
  Q->ACCZdata = (float)((int16)((datatemp[5] << 8) | datatemp[4]) >> 4);
  /************************************/
  /*磁力计数据读取*/
  /************************************/

  BMX055_IIC_struct.addr = IIC_BMX055_MAG_ADR;

  if(type)
  {
    simiic_read_regs(IIC_BMX055_MAG_ADR, BMX055_MAG_XDATALSB, datatemp, 6);
    Q->MAGXdata = (float)((int16)((datatemp[1] << 8) | datatemp[0]) >> 3);
    Q->MAGYdata = (float)((int16)((datatemp[3] << 8) | datatemp[2]) >> 3);
    Q->MAGZdata = (float)((int16)((datatemp[5] << 8) | datatemp[4]) >> 1);
  }

  return 1;
}




unsigned short int    enter_circle;
BMX055Datatypedef      BMX055_data;
EulerAngleTypedef      SystemAttitude;            /////姿态角
EulerAngleTypedef      SystemAttitudeRate;        /////姿态角速度
AttitudeDatatypedef    GyroOffset;
float AccZAngle = 0;//加速度计反正切角度
float QZAngle = 0; //欧拉角
void GyroOffset_init(void)      /////////陀螺仪零飘初始化
{
  static uint16 Count = 0;
  if(Count == 0)
  {
    GyroOffset.Xdata = 0;
    GyroOffset.Ydata = 0;
    GyroOffset.Zdata = 0;
  }

  if(Count == 1000)
  {
    GyroOffset.Xdata /= 1000;
    GyroOffset.Ydata /= 1000;
    GyroOffset.Zdata /= 1000;
   // IsGyroOffsetReset = false;
    Count = 0;
  }
  else
  {
    BMX055_DataRead(&BMX055_data, 0);
    GyroOffset.Xdata = BMX055_data.GYROXdata;
    GyroOffset.Ydata = BMX055_data.GYROYdata;
    GyroOffset.Zdata = BMX055_data.GYROZdata;
    Count++;
  }
}

void Negative_treatment()//将值加成正数方便使用
{
    pitch = SystemAttitude.Pitch;
    roll  = SystemAttitude.Roll;
    yaw2   = SystemAttitude.Yaw;

    pitch_rate = SystemAttitudeRate.Pitch + 100;
    roll_rate  = SystemAttitudeRate.Roll  + 100;
    yaw_rate   = SystemAttitudeRate.Yaw ;

}


void Get_Car_Angle(void) {
    static bool is_initialized = false;
    float acc_z, acc_z_angle;

    // 读取传感器原始数据
    BMX055_DataRead(&BMX055_data, 0);

    // 单位换算
    BMX055_data.GYROXdata = (BMX055_data.GYROXdata - GyroOffset.Xdata) * GYRO_SCALE_FACTOR;
    BMX055_data.GYROYdata = (BMX055_data.GYROYdata - GyroOffset.Ydata) * GYRO_SCALE_FACTOR;
    BMX055_data.GYROZdata = (BMX055_data.GYROZdata - GyroOffset.Zdata) * GYRO_SCALE_FACTOR;
    GYRO_Speed_Z = BMX055_data.GYROZdata;  // 使用已换算的值

    BMX055_data.ACCXdata *= ACC_SCALE_FACTOR;
    BMX055_data.ACCYdata *= ACC_SCALE_FACTOR;
    BMX055_data.ACCZdata *= ACC_SCALE_FACTOR;

    // 使用局部变量暂存减少访问次数
    const float acc_x = BMX055_data.ACCXdata;
    const float acc_y = BMX055_data.ACCYdata;
    const float acc_z_raw = BMX055_data.ACCZdata;
    const float gyro_x = BMX055_data.GYROXdata;
    const float gyro_y = BMX055_data.GYROYdata;
    const float gyro_z = BMX055_data.GYROZdata;

    // 更新全局结构
    Acc.Xdata = acc_x;
    Acc.Ydata = acc_y;
    Acc.Zdata = acc_z_raw;
    Gyro.Xdata = gyro_x;
    Gyro.Ydata = gyro_y;
    Gyro.Zdata = gyro_z;

    // 初始化检查
    if (!is_initialized) {
        Quaternion_init();
        is_initialized = true;
        return;  // 首次初始化后直接返回
    }

    // 姿态解算
    Attitude_UpdateGyro();
    Attitude_UpdateAcc();

    // 转换为角度值
    SystemAttitude.Pitch = -EulerAngle.Roll * RAD_TO_DEG;
    SystemAttitude.Roll  = EulerAngle.Pitch * RAD_TO_DEG;
    SystemAttitude.Yaw   = EulerAngle.Yaw * RAD_TO_DEG;

    SystemAttitudeRate.Pitch = -EulerAngleRate.Roll * RAD_TO_DEG;
    SystemAttitudeRate.Roll  = EulerAngleRate.Pitch * RAD_TO_DEG;
    SystemAttitudeRate.Yaw   = EulerAngleRate.Yaw * RAD_TO_DEG;

    // 互补滤波优化
    acc_z = -acc_z_raw;
    acc_z = fmaxf(fminf(acc_z, 1.0f), -1.0f);  // 使用标准库函数限幅
    acc_z_angle = asinf(acc_z) * RAD_TO_DEG;

    // 单次计算角度修正量
    SystemAttitude.Pitch += (-gyro_y + (acc_z_angle - SystemAttitude.Pitch)) * PERIODS;

    // 角度规范化
    Negative_treatment();
}


//void Get_Car_Angle(void)           //获取陀螺仪角度（完成）
//{
//    static uint8 IsAttitudeinit = 0;
//    BMX055_DataRead(&BMX055_data, 0);
//    GYRO_Speed_Z=(BMX055_data.GYROZdata - GyroOffset.Zdata);
//    BMX055_data.GYROXdata = (BMX055_data.GYROXdata - GyroOffset.Xdata) * 0.030517578;   //下面这六段就是单位换算
//    BMX055_data.GYROYdata = (BMX055_data.GYROYdata - GyroOffset.Ydata) * 0.030517578;
//    BMX055_data.GYROZdata = (BMX055_data.GYROZdata - GyroOffset.Zdata) * 0.030517578;
//  ///////1000 / 32768     //////BMX055本身零飘几乎可以忽略不计，但是安全起见还是矫正一下
//    BMX055_data.ACCXdata *= 0.001953125;    ///////4 / 2048
//    BMX055_data.ACCYdata *= 0.001953125;
//    BMX055_data.ACCZdata *= 0.001953125;
//
//    Acc.Xdata = BMX055_data.ACCXdata;
//    Acc.Ydata = BMX055_data.ACCYdata;
//    Acc.Zdata = BMX055_data.ACCZdata;
//    Gyro.Xdata = BMX055_data.GYROXdata;
//    Gyro.Ydata = BMX055_data.GYROYdata;
//    Gyro.Zdata = BMX055_data.GYROZdata;
//    if(IsAttitudeinit == 0)
//    {
//      Quaternion_init();                    ////姿态解算初始化
//      IsAttitudeinit = 1;
//    }
//    else
//    {
//      Attitude_UpdateGyro();                /////快速更新
//      Attitude_UpdateAcc();                 /////深度融合更新
//      SystemAttitude.Pitch = -EulerAngle.Roll / PI * 180;         ////转为角度
//      SystemAttitude.Roll = EulerAngle.Pitch / PI * 180;
//      SystemAttitude.Yaw = EulerAngle.Yaw / PI * 180;
//      SystemAttitudeRate.Pitch = -EulerAngleRate.Roll/ PI * 180;
//      SystemAttitudeRate.Roll = EulerAngleRate.Pitch / PI * 180;
//      SystemAttitudeRate.Yaw = EulerAngleRate.Yaw / PI * 180;//正负号需要根据芯片摆放修改
//    /////为了更精准的获得俯仰角，再次进行互补滤波
//     float AccZ = 0, AccZAdjust = 0;
//      AccZ = -Acc.Zdata;
//     if (AccZ > 1)
//    AccZ = 1;
//     if (AccZ < -1)
//    AccZ = -1;
//     AccZAngle = asinf(AccZ) * 180 / PI;
//     QZAngle = SystemAttitude.Pitch;
//     AccZAdjust = (AccZAngle - SystemAttitude.Pitch);
//     SystemAttitude.Pitch += (-Gyro.Ydata + AccZAdjust) * PERIODS;
//    }
//
//    Negative_treatment();//把角度转成0~360（原来是-180 ~ 180）
//}


void Get_Car_GYRO(void)           //获取陀螺仪角度（完成）
{
   BMX055_data.GYROXdata = (BMX055_data.GYROYdata - GyroOffset.Ydata) * 0.030517578;
   Gyro.Ydata = BMX055_data.GYROYdata;
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     去零漂
// 参数说明
// 返回参数
// 使用示例
// 备注信息     记得先打点再修正；   发车前开启，计算修正系数
//-------------------------------------------------------------------------------------------------------------------
void yaw_correct(void){
    system_delay_ms(1000);      //延时1s
    ips200_clear();
    yaw_correct_counter = 0;
    run_flag = 1;               //打开 发车标志位 以保证与实际跑车一致
    yaw_correct_flag = 1;       //开始 数据纠正集 的采集
    BMX_flag = 1;               //打开 陀螺仪数据 采集
    while(yaw_correct_flag == 1){    //等待采集完成
        ips200_show_int(0,0,yaw_correct_flag,1);
        ips200_show_int(20,0,yaw_correct_counter,6);
        ips200_show_float(0,20,bmx_reset,1,6);
        ips200_show_float(0,40,yaw2,1,6);
    }
//----------------------采集结束----------------------------------------------------------------------
    BMX_flag = 0;
    run_flag = 0;
    gpio_set_level  (BEEP, 1);  //采集结束，蜂鸣器响起
    system_delay_ms(1000);      //延时1s
    gpio_set_level  (BEEP, 0);  //采集结束，蜂鸣器关闭
    ips200_clear();
//----------------------采集结束----------------------------------------------------------------------
}
