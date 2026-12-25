/*
 * BMX055.h
 *
 *  Created on: 2022年4月14日
 *      Author: 86136
 */

#ifndef CODE_BMX055_H_
#define CODE_BMX055_H_

#include "zf_common_headfile.h"
//#include "my_iic.h"
extern float yaw1;

//////////////地址在数据手册里均能找到///////////////
#define IIC_BMX055_ACC_ADR    0x18
#define IIC_BMX055_GYRO_ADR   0x68
#define IIC_BMX055_MAG_ADR    0x10

#define BMX055_ACC_XDATALSB   0x02
//#define BMX055_ACC_YDATALASB  0x04
//#define BMX055_ACC_ZDATALASB  0x06
#define BMX055_ACC_ID         0x00
#define BMX055_ACC_PMURANGE   0x0F
#define BMX055_ACC_PMUBW      0x10
#define BMX055_ACC_PMULPM     0x11


#define BMX055_GYRO_XDATALSB  0x02
//#define BMX055_GYRO_YDATALSB  0x04
//#define BMX055_GYRO_ZDATALSB  0x06
#define BMX055_GYRO_ID        0x00
#define BMX055_GYRO_RANGE     0x0F
#define BMX055_GYRO_BW        0x10
#define BMX055_GYRO_LPM       0x11
#define BMX055_GYRO_RATEHBW   0x13

#define BMX055_MAG_XDATALSB   0x42
//#define BMX055_MAG_YDATALSB   0X44
//#define BMX055_MAG_ZDATALSB   0X46
#define BMX055_MAG_ID         0x40
#define BMX055_MAG_POM        0x4B
#define BMX055_MAG_DATARATE   0x4C
#define BMX055_MAG_INTEN      0x4E

//-----------------2025.6.13------------------------------------------
#define GYRO_SCALE_FACTOR  (0.030517578f)  // 1000 / 32768
#define ACC_SCALE_FACTOR   (0.001953125f)  // 4 / 2048
#define RAD_TO_DEG         (57.2957795f)   // 180 / PI
//------------------------------------------------------------
typedef struct
{
  float GYROXdata;
  float GYROYdata;
  float GYROZdata;
  float ACCXdata;
  float ACCYdata;
  float ACCZdata;
  float MAGXdata;
  float MAGYdata;
  float MAGZdata;
}BMX055Datatypedef;


extern int BMX_flag;
extern int yaw_correct_flag;
extern int32 yaw_correct_counter;

extern float ori_pitch ;
extern float pitch ;
extern float roll  ;
extern float yaw   ;
extern float yaw2  ;
extern float pitch_rate ;
extern float roll_rate  ;
extern float yaw_rate   ;

extern float GYRO_Speed_Z;

void BMX055_IIC_init(void);
uint8 BMX055_init(void);
uint8 BMX055_DataRead(BMX055Datatypedef *Q, uint8 type);
void Get_Car_GYRO(void);
void Get_Car_Angle(void);
void Negative_treatment(void);
void yaw_correct(void);

#endif /* CODE_BMX055_H_ */
