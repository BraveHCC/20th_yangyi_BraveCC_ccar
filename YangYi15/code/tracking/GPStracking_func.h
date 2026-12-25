/*
 * GPStracking_func.h
 *
 *  Created on: 2025Äê1ÔÂ15ÈÕ
 *      Author: h-cc
 */

#ifndef CODE_TRACKING_GPSTRACKING_FUNC_H_
#define CODE_TRACKING_GPSTRACKING_FUNC_H_

#include "zf_common_headfile.h"

extern double aim_x,aim_y;
extern int16 speed_pwm;
extern uint32 speed_mid;
extern uint32 high_speed;
extern uint32 low_speed;
extern int16 goal_speed;
extern uint32 normal_speed;
float my_get_two_points_distance(float current_x,float current_y,float aimpoint_x,float aimpoint_y);
float my_get_two_points_azimuth(float current_x,float current_y,float aimpoint_x,float aimpoint_y );


#endif /* CODE_TRACKING_GPSTRACKING_FUNC_H_ */
