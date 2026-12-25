/*
 * init.h
 *
 *  Created on: 2025年1月15日
 *      Author: h-cc
 */

#ifndef CODE_INIT_PARAMETERS_MY_INIT_H_
#define CODE_INIT_PARAMETERS_MY_INIT_H_
#include "zf_common_headfile.h"

#define STEER                   (ATOM0_CH2_P33_11)//(ATOM0_CH2_P33_11)   //21_7
#define MOTOR                   (ATOM0_CH0_P21_2)
#define MOTOR_DIR               (P21_5)

//图像部分变量定义
#define Row_start   20             //寻线起始行
#define Mid_start   MT9V03X_W/2    //寻线起点
#define Interval    5              //寻点间隔像素点的个数
#define DR_Threshold_value  5         //差比和 阈值
#define Color_Threshold_value   200   //判为白色 阈值

//初始化函数
void my_init(void);
void my_bmx_init(void);

#endif /* CODE_INIT_PARAMETERS_MY_INIT_H_ */
