/*
 * control.h
 *
 *  Created on: 2025年1月15日
 *      Author: h-cc
 */

#ifndef CODE_TRACKING_CONTROL_H_
#define CODE_TRACKING_CONTROL_H_

#include "zf_common_headfile.h"
#define Angle2Duty  (40.0f)

extern uint16 steer_pwm;
//--------------------------------------------------------
extern bool subject1_turn_flag;
extern float error_k;
//--------------------------------------------------------6.30

extern int subject_flag;
extern int goal_number;
extern int subject_mode;
extern uint16 servo_mid_value;    //lsmall:1150  R:    中值：1530
extern uint16 servo_steer_duty;
extern uint16 LEFT_MAX;
extern uint16 RIGHT_MAX;
extern float distance;
extern float distance_range; //小圆半径
//--------------------------------科目二惯导部分
extern int goal_number_GuanDao;
extern int GuanDao_state;   //1:去  2：回
//--------------------------------科目二惯导部分
//--------------------------------科目三部分
extern float dis_k_3;   //元素前减速系数
extern float dis_k_QiaoDong_3;
extern uint8 piaoyi_counter ;
extern bool camera_enable;
//--------------------------------科目三部分


void Direction_Control(void);
void Direction_Control_Two(void);
void Direction_Control_Three(void);
void Direction_Control_One_gps(void);
void Direction_Control_One_drift(void);
void let_go(void);

#endif /* CODE_TRACKING_CONTROL_H_ */
