/*
 * GPStracking_func.c
 *
 *  Created on: 2025年1月15日
 *      Author: h-cc
 */

#include "GPStracking_func.h"

double aim_x,aim_y;

int16 speed_pwm = 0;
uint32 speed_mid = 0;
uint32 high_speed = 0;
uint32 low_speed = 0;
int16 goal_speed = 0;
uint32 normal_speed = 0;
/**  计算两点间距离      **/
/**     2025.1.15       **/
/**                     **/
float my_get_two_points_distance(float current_x,float current_y,float aimpoint_x,float aimpoint_y)
{
    float results = 0;
    results = fast_sqrt ( fast_pow (current_x-aimpoint_x,2) + fast_pow (current_y-aimpoint_y,2) );
    return results;
}
/**  计算两点间夹角  **/
/**  注意：
 * 返回的angle为以Y正方向为起点顺时针旋转[0，360）     **/
float my_get_two_points_azimuth(float current_x,float current_y,float aimpoint_x,float aimpoint_y )
{
    const float eps = 1e-10;  // 浮点误差阈值
    float delta_x = aimpoint_x - current_x;
    float delta_y = aimpoint_y - current_y;

    // 处理重合点
    if (fast_abs(delta_x) < eps && fast_abs(delta_y) < eps) {
        return 0.0;  // 默认返回0°
    }

    // 计算角度并转换为度数 (atan2参数顺序：y, x)
    float angle_rad = atan2_tab_calc(delta_y, delta_x);
    float angle_deg = angle_rad * 180.0 / PI;  // [-180°, 180°]

//atan2_tab_calc(y, x) 函数的返回值是点 (x,y)与x轴正方向之间的角度
//以弧度为单位   (-180°, 180°]

    float azimuth = 90.0 - angle_deg;
    // 规范化到[0, 360)
    azimuth = fmod(azimuth + 360.0, 360.0);
    if (azimuth < 0) azimuth += 360.0;  // 处理负零

    return azimuth ;   //返回的angle为以Y正方向为起点顺时针旋转（0，360）
}
//double my_get_two_points_azimuth(double current_x,double current_y,double aimpoint_x,double aimpoint_y )
//{
//    double angle=0;
//    double delta_x = aimpoint_x-current_x;
//    double delta_y = aimpoint_y-current_y;
//
//    double angle1 = atan2_tab_calc( delta_y,delta_x);//注意 （y,x）  弧度制
//    angle1 =  radiansToconvert (angle1);    //转为角度
//
////atan2_tab_calc(y, x) 函数的返回值是点 (x,y)与x轴正方向之间的角度
////以弧度为单位   (-180°, 180°]
//    if(delta_x > 0&& delta_y>0){       //（0，90）
//            angle = 90 - angle1;
//        }
//    else if(delta_x > 0&&delta_y < 0 ){  //(90,180)
//            angle = 90 - angle1;
//        }
//    else if(delta_x < 0&&delta_y < 0){
//            angle = 90 - angle1;
//        }
//    else if(delta_x < 0&&delta_y > 0){
//            angle = 360-(angle1 - 90);
//        }
//    else if( delta_x == 0&&delta_y > 0 )
//    { angle = 0;}
//    else if( delta_x == 0&&delta_y < 0 )
//    { angle = 180; }
//    else if( delta_x < 0&&delta_y == 0 )
//    { angle = 270;}
//    else if(  delta_x > 0&&delta_y == 0)
//    { angle = 90;}
//    return angle ;   //返回的angle为以Y正方向为起点顺时针旋转（0，360）
//}
