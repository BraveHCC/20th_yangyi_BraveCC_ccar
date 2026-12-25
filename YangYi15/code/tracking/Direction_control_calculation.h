
/*
 * Direction_control_calculation.h
 *
 *  Created on: 2025Äê1ÔÂ15ÈÕ
 *      Author: h-cc
 */

#ifndef CODE_TRACKING_DIRECTION_CONTROL_CALCULATION_H_
#define CODE_TRACKING_DIRECTION_CONTROL_CALCULATION_H_

#include "zf_common_headfile.h"

float direction_control_calculation(float x_now,float y_now,float goal_x,float goal_y);
float normalize_angle_360_fast(float angle_deg);
float calc_angle_deg(float x1, float y1, float x2, float y2);
#endif /* CODE_TRACKING_DIRECTION_CONTROL_CALCULATION_H_ */
