/*
 * ips_show.c
 *
 *  Created on: 2025年1月15日
 *      Author: h-cc
 */
#include "ips_show.h"

int show_point_flag = 0;
//ips显示
void gps_xy_show_live(void)
{
    ips200_show_string (0, 0, "x:");
    ips200_show_float (50, 0, gps_x , 2, 6);
    ips200_show_string (0, 16, "y:");
    ips200_show_float (50, 16, gps_y , 2, 6);

    ips200_show_string (0, 32, "la:");    //实时显示la
    ips200_show_float (50, 32, gnss.latitude, 3, 6);
    ips200_show_string (0, 48, "lo:");    //实时显示lo
    ips200_show_float (50, 48, gnss.longitude, 3, 6);

    ips200_show_string (0, 64, "ref_la:");    //显示ref_la
    ips200_show_float (70, 64, ref_lat, 3, 6);
    ips200_show_string (0, 80, "ref_lo:");    //显示ref_lo
    ips200_show_float (70, 80, ref_lon, 3, 6);

    ips200_show_string (0, 100, "goal_number :");//显示存点的个数
    ips200_show_int (130, 100, goal_number, 2);

    ips200_show_string (0, 116, "point_number:");//显示存点的个数
    ips200_show_int (130, 116, Point.number, 2);

    ips200_show_string (0, 140, "MODE:");   //显示模式
    ips200_show_int (40, 140, key_mode, 2);

    ips200_show_string (0, 156, "gnss:");
    ips200_show_int (40, 156, gnss.satellite_used, 3);

    ips200_show_string (150, 140, "Kp:");   //P
    ips200_show_float (174, 140, PID_steer.Kp, 2, 2);

    ips200_show_string (150, 156, "Kd:");   //D
    ips200_show_float (174, 156, PID_steer.Kd, 2, 2);

    ips200_show_string (150, 172, "d:");   //d
    ips200_show_float (170, 172, distance_range, 2, 2);

    if(ref_lat!=0 || ref_lon!=0)    {ips200_show_string (140, 0, "ref OK");}  //若原点储存成功
    else {ips200_show_string (140, 0, "ref NO");}                               //若原点未储存成功

    if(run_flag == 0) {ips200_show_string (140, 16, "run NO");}
    else if(run_flag == 1){ips200_show_string (140, 16, "run OK");}

    ips200_show_string (0, 174, "yaw:");
    ips200_show_float (50, 174, yaw, 3,3);
//    ips200_show_string (0, 190, "yaw2:");
//    ips200_show_float (50, 190, yaw2, 3,3);

 //舵机  左( 1750 , 1250)右  中值：1550
//    ips200_show_string (0, 190, "e:");
//    ips200_show_int (20, 190, servo_steer_duty, 5);
    ips200_show_string (0, 206, "distance:");
    ips200_show_float (80, 206, distance, 2,4);
    ips200_show_string (0, 300, "C_FLAG:");   //显示控制模式
    ips200_show_int (60, 300, (steer_control_flag&motor_control_flag), 1);
    ips200_show_string (0, 280, "speed:");   //显示速度
    ips200_show_int (60, 280, speed_pwm, 4);
    ips200_show_uint(  150, 300, gnss.state, 2);
//        ips200_show_int (180, 300, imu660ra_gyro_x, 4);
}
//ips显示存点的坐标
void show_save_point_ips(void)
{
  if(Point.number<= 0)   {

    ips200_clear();
    ips200_show_string (20, 240, "NO POINT CAN SHOW");
    system_delay_ms(1000);
    ips200_clear();

  }
  else{
    if(show_point_flag >= Point.number) show_point_flag = 0;   //循环显示

    ips200_show_int (0, 240, show_point_flag, 2);
    ips200_show_string(0, 256,"x:");                    //显示x
    ips200_show_float (30, 256, (double)Point.point_XY[show_point_flag][0], 3, 6);      //显示x

    ips200_show_string(0, 272,"y:");                    //显示y
    ips200_show_float (30, 272, (double)Point.point_XY[show_point_flag][1], 3, 6);      //显示y
    show_point_flag++;
  }
}


/** 显示整型元素和值  **/
/** row:显示行 value：元素的值 str：元素的名称 length；显示的长度**/
void show_string_value_int(uint16 row, int value, uint8 length, const char* str)
{
    ips200_show_string(20, row, str);
    ips200_show_int(160,row, value, length); // 假设x坐标为0，可以根据需要调整
}
/** 显示浮点型元素和值  **/
void show_string_value_float(uint16 row, double value, uint8 in_length,uint8 fl_length, const char* str)
{
    ips200_show_string(20, row, str);
    ips200_show_float(150,row, value, in_length,fl_length); // 假设x坐标为0，可以根据需要调整
}
