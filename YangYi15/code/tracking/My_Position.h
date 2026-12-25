#ifndef CODE_MY_POSITION_H_
#define CODE_MY_POSITION_H_
#include "zf_common_headfile.h"

//--------------------------------------------------------------
#define My_Position_Plan (0)       //0:´¿¹ßµ¼ 1£ºBlock
//--------------------------------------------------------------
extern bool encoder_flag ;
extern float border_x,border_y;
extern float position_x1,position_y1;
extern float acc_x,acc_y;
extern float bmq_distance;
extern float imu_x,imu_y;
extern float position_x2,position_y2;
extern float coordination_x,coordination_y;
extern int Kalman_flag;
extern float pure_position_x,pure_position_y;
//--------------------------------------------------------------
void Block_Position(float block_x,float block_y,float block_width,float block_length,float Yaw_To_North);
void Kalman_Position(float x1,float y1,float r1,float x2,float y2,float r2);
void imu_position(float Yaw_To_North);
void pure_imu_position(int counter,float Yaw_To_North);
//--------------------------------------------------------------

#endif /* CODE_MY_POSITION_H_ */
