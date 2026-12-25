/*
 * pid.c
 *
 *  Created on: 2025年1月15日
 *      Author: h-cc
 */
#include "pid.h"

PID_struct PID_steer;
PID_struct PID_steer_turn;
PID_struct PID_motor;
PID_struct PID_steer_camera;
//PID的限幅问题
float increment_PID_limitValue = 200;

void PID_Init(PID_struct *p,float Kp,float Ki,float Kd,float integral_max,float integral_min)
{
    p->Kp = Kp;
    p->Ki = Ki;
    p->Kd = Kd;

    p->error_last = 0.0f;
    p->error_now = 0.0f;
    p->error_prev = 0.0f;
    p->integral = 0.0f;

    p->integral_max = integral_max;   //积分限幅
    p->integral_min = -integral_min;

}

/*  位置式PID  */
float position_PID(PID_struct *p, float error)
{
    float out = 0;
    p->error_now = error;
    p->integral += error;   //积分项

//    p->integral = p->integral > 30? 30:p->integral;
//    p->integral = p->integral < (-30)? (-30):p->integral;

    out = p->Kp*p->error_now +
            p->Ki*p->integral +
            p->Kd*(p->error_now - p->error_last);

    p->error_last = p->error_now;

    return out;
}

///*  位置式PID
// *  限幅+条件积分     */
//float position_PID(PID_struct *p,float error)
//{
//    float out = 0;
//    float P = 0, I = 0, D = 0;
//
//    // 先计算 PID 各项
//    P = p->Kp * p->error_now;
//    D = p->Kd * (p->error_now - p->error_last);
//    I = p->Ki * p->integral;
//    // 预测输出
//    float temp_out = P + I + D;
//    // 只有在输出未饱和时才允许积分
//    if(temp_out <  p->output_max && temp_out > p->output_min)
//    {
//        p->integral += p->error_now;
//        // 积分限幅
//        if (p->integral > p->integral_max)
//            p->integral = p->integral_max;
//        else if (p->integral < -p->integral_max)
//            p->integral = -p->integral_max;
//    }
//
//    // 更新最终积分项
//    I = p->Ki * p->integral;
//    out = P + I + D;
//
//    p->error_last = p->error_now;
//
//    return out;
//}


/**
 * @brief    增量式PID控制器
 * @param    p       PID参数结构体指针
 * @param    error   本次控制的误差值（目标 - 当前值）
 * @return   PID控制输出增量（应直接加到上一次输出上）
 */
float increment_PID(PID_struct *p, float error)
{
    // 更新积分项
    p->integral = error;

    // 积分限幅
//    if (p->integral > p->integral_max) p->integral = p->integral_max;
//    else if (p->integral < p->integral_min) p->integral = p->integral_min;//integral=150

    // 计算 PID 三项
    float Pout = p->Kp * (error - p->error_last);
    float Iout = p->Ki * p->integral;
//    float Dout = p->Kd * (error - 2.0f * p->error_last + p->error_prev);    //780-2*0+0=780

    // 更新误差历史
//    p->error_prev = p->error_last;
    p->error_last = error;

    // 返回增量
    float delta_output = Pout + Iout ;//+ Dout;


    delta_output = LIMIT(delta_output,-increment_PID_limitValue, increment_PID_limitValue);     //限幅
    return delta_output;
}
