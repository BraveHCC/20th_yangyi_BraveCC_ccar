#include "zf_common_headfile.h"
#include "My_Position.h"
//-------------------------------------------------------------------------------------------------------------------
 bool encoder_flag = 0;
 float border_x = 0,border_y = 0;
 float position_x1 = 0,position_y1 = 0;
 float acc_x = 0,acc_y = 0;
 float bmq_distance = 0;
 float imu_x = 0,imu_y = 0;
 float position_x2 = 0,position_y2 = 0;
 float coordination_x = 0,coordination_y = 0;
 int Kalman_flag = 0;
 float pure_position_x = 0,pure_position_y = 0;
//-------------------------------------------------------------------------------------------------------------------
// 函数简介     区块划分融合定位
// 参数说明     block_x, block_y GPS所测转换后实时值 block_width, block_length 区块的宽和长 Yaw_To_North 车头角度
// 返回参数     position_x1,position_y1 定位坐标
// 使用示例     无
// 备注信息     这个函数放在中断中，bmq_distance为中断周期所行驶的距离
//-------------------------------------------------------------------------------------------------------------------
 void Block_Position(float block_x,float block_y,float block_width,float block_length,float Yaw_To_North)
 {
     acc_x += sin(Yaw_To_North/180*3.1415)*bmq_distance;
     acc_y += cos(Yaw_To_North/180*3.1415)*bmq_distance;

     if(block_x - border_x > block_width){
         position_x1 = block_x;
         acc_x = 0;
         border_x = block_x;
     }
     else{
         position_x1 = acc_x + border_x;
     }

     if(block_y - border_y > block_length){
         position_y1 = block_y;
         acc_y = 0;
         border_y = block_y;
 }
     else{
         position_y1 = acc_y  + border_y;
     }
     coordination_x = position_x1;
     coordination_y = position_y1;
 }
//-------------------------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     卡尔曼滤波定位
// 参数说明     x1,y1 第一参考系坐标 x2,y2 第二参考系坐标 r1，r2 两个参考系的精度
// 返回参数     position_x2,position_y2 定位坐标
// 使用示例     无
// 备注信息     r1大于r2
//-------------------------------------------------------------------------------------------------------------------
void Kalman_Position(float x1,float y1,float r1,float x2,float y2,float r2){

    float center_error,r3,center_angle;
    center_error = sqrt(pow((x1 - x2),2) + pow((y1 - y2),2));
    center_angle = atan2(y1-y2,x1-x2);

    if(center_error >= (r1 + r2)){
        position_x2 = (x1 + x2)/2;
        position_y2 = (y1 + y2)/2;
    }
    else if(center_error <= (r1 - r2)){
        position_x2 = x2;
        position_y2 = y2;
    }
    else{
        r3 = (r1 + r2 - center_error)/2;
        position_x2 = x1 + cos(center_angle)*(r1-r3);
        position_y2 = y1 + sin(center_angle)*(r1-r3);
    }
    coordination_x = position_x2;
    coordination_y = position_y2;
    acc_x=0;
    acc_y=0;
//    Kalman_flag = 1;
}
//-------------------------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     惯导坐标
// 参数说明     Yaw_To_North 车头角度
// 返回参数     position_x2,position_y2 定位坐标
// 使用示例     无
// 备注信息     配合卡尔曼
//-------------------------------------------------------------------------------------------------------------------
void imu_position(float Yaw_To_North){
    acc_x += sin(Yaw_To_North)*bmq_distance;
    acc_y += cos(Yaw_To_North)*bmq_distance;
//    if(Kalman_flag == 0){
//        imu_x = acc_x;
//        imu_y = acc_y;
//    }
//    else{
        imu_x = position_x2+acc_x;
        imu_y = position_y2+acc_y;
//        bmq_distance = 0;
//    }
//    Kalman_flag = 0;
}
//-------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------
// 函数简介     纯惯导坐标
// 参数说明     speed 编码器记速 Yaw_To_North 车头角度
// 返回参数     pure_position_x,pure_position_y 定位坐标
// 使用示例     无
// 备注信息     无
//-------------------------------------------------------------------------------------------------------------------
void pure_imu_position(int counter,float Yaw_To_North){
    static float length = 0;
    static float angle = 0;
    static double sin_val = 0, cos_val = 0;

    length = (float)counter/9260.550f;
    angle = Deg2Rad(Yaw_To_North);
    fast_sincos_dp_1e7(angle, &sin_val, &cos_val);

    pure_position_x += sin_val*length;
    pure_position_y += cos_val*length;
}
