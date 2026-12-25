/*
 * Direction_control_calculation.c
 *
 *  Created on: 2025年1月15日
 *      Author: h-cc
 */
#include "Direction_control_calculation.h"

//角度归一化把(-180,180]归一化到[0,360)
float normalize_angle_360_fast(float angle_deg) {
    if (angle_deg < 0.0f) {
        return angle_deg + 360.0f;
    } else {
        return angle_deg;
    }
}

// 计算角度并归一化到 (-180, 180]
//float calc_angle_deg(float x1, float y1, float x2, float y2) {
//    float dx = x2 - x1;
//    float dy = y2 - y1;
//
//    // atan2 返回的是 (-π, π]，转换成角度
//    float angle_rad = atan2f(dy, dx);
//    float angle_deg = angle_rad * (180.0f / M_PI);
//
//    // 保证结果在 (-180, 180]
//    if (angle_deg <= -180.0f)
//        angle_deg += 360.0f;
//    else if (angle_deg > 180.0f)
//        angle_deg -= 360.0f;
//
//    return angle_deg;
//}

float calc_angle_deg(float x1, float y1, float x2, float y2) {
    float dx = x2 - x1;
    float dy = y2 - y1;
    if(dx == 0 && dy == 0) return   0;

    // 原始角度（X轴为0，逆时针为正）
    float angle_rad = atan2f(dy, dx);
    float angle_deg = angle_rad * (180.0f / M_PI);

    // 转换为以Y轴正方向为0，顺时针为正
    float angle_y_axis_deg = 90.0f - angle_deg;

    // 归一化到 (-180, 180]
    if (angle_y_axis_deg <= -180.0f)
        angle_y_axis_deg += 360.0f;
    else if (angle_y_axis_deg > 180.0f)
        angle_y_axis_deg -= 360.0f;

    return angle_y_axis_deg;
}

/**         舵机打转角度计算
 *  计算陀螺仪角度与目标点角度的差值  **/
/**         注意输出为：
 * 角度误差，右转为负值，左转为正值   **/
float direction_control_calculation(
        float x_now, float y_now,
        float goal_x, float goal_y
) {
    const float eps = 1e-5f;

    // 车辆航向角归一化
    float car_angle = fmodf(yaw + 360.0f, 360.0f);

    // 计算目标方位角（添加容差处理）
    float delta_x = goal_x - x_now;
    float delta_y = goal_y - y_now;
    if (fast_abs(delta_x) < eps && fabs(delta_y) < eps) {
        return 0.0f; // 目标点即当前点
    }
    float target_angle = my_get_two_points_azimuth(x_now, y_now, goal_x, goal_y);

    // 计算并归一化角度差
    float angle_diff = car_angle - target_angle;
    float normalized_diff = fmodf(angle_diff + 540.0f, 360.0f) - 180.0f;

    // 统一使用180°表示正后方
    if (fast_abs(normalized_diff + 180.0f) < eps) {
        return 180.0f;
    }

    return normalized_diff;
}
//float direction_control_calculation(double x_now,double y_now,double goal_x,double goal_y)   //舵机角度计算
//{
//    float car_angle = 0;
//    float current_to_aim_angle = 0;
//    float judge_angle = 0;
//    static float error_angle = 0;
//
//    car_angle=yaw>=0?yaw:yaw+360.0;  //这里yaw是-180到180，将yaw转换为[0,360]，车辆方向角
//
//// ******judge_angle为：   方向角  -   航向角   =   目标舵机打转角度
//    judge_angle = car_angle - my_get_two_points_azimuth(x_now ,y_now ,goal_x,goal_y);
//
//     //控制舵机转向与预瞄的方向角相等
//    //  2025.6.13：把judge_angle = 0时  剔除掉了
//     if( judge_angle >= 180.0)
//     {
//         current_to_aim_angle = 360.0 - judge_angle;
//         error_angle= - current_to_aim_angle;  //右转
//     }
//     else if(judge_angle > 0 && judge_angle < 180.0 )
//     {
//        current_to_aim_angle = judge_angle;
//        error_angle= + current_to_aim_angle;  //左转
//     }
//     else if(judge_angle < 0 && judge_angle >= -180.0)
//     {
//         current_to_aim_angle = - judge_angle;
//         error_angle= - current_to_aim_angle;  //右转
//     }
//     else if(judge_angle < -180.0 )
//     {
//        current_to_aim_angle = 360.0 + judge_angle;
//        error_angle= + current_to_aim_angle;  //左转
//     }
//     return error_angle;   //角度误差，右转为负值，左转为正值
//}


