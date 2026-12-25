/*
 * my_test.h
 *
 *  Crea
 *  ted on: 2025年4月1日
 *      Author: y7000p
 */

#ifndef CODE_MY_TEST_H_
#define CODE_MY_TEST_H_
#include "zf_common_headfile.h"
#define Angle_2_Duty_MAX    (40.0f)
#define Angle_2_Duty_MIN    (10.0f)
#define SPEED_RISE_1        (3499.0f)   //科目一速度闭环方案 提速点  3400是编码器读数，对应pwm值2500
#define BEEP   P00_9
#define edge   0.5f
//将[-pi,pi]归一化到[0，360]
#define NORMALIZE_ANGLE_DEG(deg) ((deg) < 0.0f ? (deg) + 360.0f : (deg))

extern int distance_counter;
extern bool back_flag;
extern float test_angle;
extern int16 speed_ZhuiTong_L;
extern int16 speed_ZhuiTong_H;
//5.28    6.16
extern float e_angle;
extern float e_distance;
extern float Stanley_speed;
extern float distance_angle;
extern float pid_out;
extern float last_distance;
//5.28

//掉头区参数
extern float yaw_delta;
//掉头区参数

extern int16 bmq_counter;
extern float Stanley_k;
extern int GuanDao_flag ;
extern float diatance_extend; //小圆半径
/*-----------速度控制------------*/
extern uint8 speed_times;
extern uint8 speed_counter;
/*-----------速度控制------------*/
extern float yaw_val;
extern float test_delta ;
extern float ya_error;
extern float d_error;
//-------------斯坦利测试----------------------------
// 添加全局变量存储上一目标点坐标
extern float prev_goal_x;
extern float prev_goal_y;
extern uint8_t path_initialized;  // 路径初始化标志
extern float test_speed;
//-----------------------------------------
//7.6测试
extern float dis_k_2;

extern uint32 counter_total;

void steer_adjust(void);
void BoMa_test(void);
void Direction_Control_GuanDao(void);
void Direction_Control_Straight(void);
void Direction_Control_GuanDao_6_30(void);
void Direction_Control_test(void);

#endif /* CODE_MY_TEST_H_ */
