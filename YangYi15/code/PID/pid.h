/*
 * pid.h
 *
 *  Created on: 2025年1月15日
 *      Author: h-cc
 */

#ifndef CODE_PID_PID_H_
#define CODE_PID_PID_H_

#include "zf_common_headfile.h"

typedef struct {
    float      Kp;
    float      Kd;
    float      Ki;

    float      error_now;        //当前误差
    float      error_last;       //上次误差
    float      error_prev;
    float      integral;         //积分项

    float       integral_max;   //积分限幅
    float       integral_min;
}PID_struct ;
extern PID_struct PID_steer;
extern PID_struct PID_steer_turn;
extern PID_struct PID_motor;
extern PID_struct PID_steer_camera;

extern float increment_PID_limitValue;

float position_PID(PID_struct *p,float error);
float increment_PID(PID_struct *p, float error);
void PID_Init(PID_struct *p,float Kp,float Ki,float Kd,float integral_max,float integral_min);

#endif /* CODE_PID_PID_H_ */
