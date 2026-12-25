/*
 * speed_control.h
 *
 *  Created on: 2025年3月12日
 *      Author: HCC
 */

#ifndef CODE_SPEED_CONTROL_SPEED_CONTROL_H_
#define CODE_SPEED_CONTROL_SPEED_CONTROL_H_
#include "zf_common_headfile.h"

#define MOVE_AVERAGE_SIZE   3  //定义缓冲区大小

extern float encoder_speed;
extern uint8 speed_control_flag;
extern float motor_error;
//--------------------------------滑动滤波--------------------------------------
typedef struct
{
    uint8 index;            //下标
    uint8 buffer_size;      //buffer大小
    int16 data_buffer[MOVE_AVERAGE_SIZE];  //缓冲区
    int16 data_sum;         //数据和
    int16 data_average;     //数据平均值
}move_filter_struct;
extern move_filter_struct speed_filter;
void move_filter_init(move_filter_struct *move_average);
void move_filter_calc(move_filter_struct *move_average, int16 new_data);
float encoder_ema_filter(float raw_input, float alpha);
float move_filter(float indata);
//--------------------速度闭环策略---------------------------------------------------
void motor_control  (void);
void motor_control_1(void);
void motor_control_2(void);
void motor_control_3(void);
void motor_control_4(void);
//-----------------------------------------------------------------------
void speed_reach(int16 goal,uint8 times,uint8 counter);
void speed_test(void);

#endif /* CODE_SPEED_CONTROL_SPEED_CONTROL_H_ */
