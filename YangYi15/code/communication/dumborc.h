/*
 * dumborc.h
 *
 *  Created on: 2025年1月16日
 *      Author: h-cc
 */
// *************************** 例程硬件连接说明 ***************************
// 模块引脚示意图如下，数字的右方有三列引脚,可以使用任意一组vcc和gnd进行供电

//  ------------------------------
//  |               1    * * *   |       ch1 vcc gnd
//  |     X6F       2    * * *   |       ch2 vcc gnd
//  |               3    * * *   |       ch3 vcc gnd
//  |               4    * * *   |       ch4 vcc gnd
//  |               5    * * *   |       ch5 vcc gnd
//  |               6    * * *   |       ch6 vcc gnd
//  ------------------------------

//      模块管脚            单片机管脚
//      CH1                 查看 X6F_CH1 宏定义 默认 P33_6 (26)ccu62_out
//      CH2                 查看 X6F_CH2 宏定义 默认 P33_7 (27)ccu62
//      CH3                 查看 X6F_CH3 宏定义 默认 P21_4
//      CH4                 查看 X6F_CH4 宏定义 默认 P21_2
//      CH5                 查看 X6F_CH5 宏定义 默认 P21_5
//      CH6                 查看 X6F_CH6 宏定义 默认 P21_3
//      GND                 核心板电源地 GND
//      3V3                 核心板 3V3 电源
#ifndef CODE_COMMUNICATION_DUMBORC_H_
#define CODE_COMMUNICATION_DUMBORC_H_
#include "zf_common_headfile.h"

#define X6F_CH1                     (P20_13)      //方向舵通道   上减小  下增大  129  150/151  170/171
#define X6F_CH2                     (P20_12)      //油门通道     上减小  下增大   上：128/129   167/168   按压195
#define X6F_CH3                     (P20_11)      //指示按钮通道   130/131   按下：169/170
#define X6F_CH4                     (P20_10)      //拨动挡位通道    130/131      149/150     169/170
#define X6F_CH5                     (P20_6)      //旋钮通道 CH5   顺时针100-200
#define X6F_CH6                     (P20_7)      //旋钮通道 CH6   顺时针100-200

extern bool steer_control_flag;    //控制标识位
extern bool motor_control_flag;   //电机控制标识位
extern int16 x6f_pin_map[6];
//各通道高电平计数变量
extern int16 x6f_count[6];
//各通道高电平计数输出
extern int16 x6f_out[6];
void dumborc_init(void);
void x6f_scan(void);                 // 通道扫描
void dum_steer_start(void);
void dum_steer_close(void);
void dum_steer_control(void);
void dum_motor_start(void);
void dum_motor_close(void);
void dum_motor_control(void);
void dum_start(void);
void dum_close(void);
#endif /* CODE_COMMUNICATION_DUMBORC_H_ */
