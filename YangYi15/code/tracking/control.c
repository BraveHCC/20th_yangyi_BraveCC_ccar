/*
 * control.c
 *
 *  Created on: 2025年1月15日
 *      Author: h-cc
 */
#include "control.h"

////  R车前轮极限打转角度  左30° 右30°
uint16 steer_pwm = 1400;
//--------------------------------新R车
//uint16 servo_mid_value= 3510;
//uint16 servo_steer_duty = 3510;
//uint16 LEFT_MAX = 4580;
//uint16 RIGHT_MAX = 2440;
//--------------------------------旧R车   1070
uint16 servo_mid_value= 4550;
uint16 servo_steer_duty = 4550;
uint16 LEFT_MAX = 5580;
uint16 RIGHT_MAX = 3520;

//--------------------------------
int subject_flag = 0;
int goal_number = 0;
int subject_mode = 0;
float distance = 0;
float distance_range = 1.5;

//--------------------------------科目一部分
float error_k = 0.15;
static uint8 turn_bmx_value = 0;     //陀螺仪判断转弯
static int turn_i = 0;  //转弯计数
bool subject1_turn_flag = 0;
//--------------------------------科目一部分
//--------------------------------科目二惯导部分
int goal_number_GuanDao = 0;
int GuanDao_state = 0;   //1:去  2：回
//--------------------------------科目二惯导部分
//--------------------------------科目三部分
float dis_k_3 = 3.0f;   //元素前减速系数
float dis_k_QiaoDong_3 = 4.0f;
uint8 piaoyi_counter  = 0;
bool camera_enable = 1;
//--------------------------------科目三部分

void Direction_Control(void)
{
    if(goal_number < Point.number){
       float angle = 0;
       distance = my_get_two_points_distance(gps_x,gps_y,Point.point_XY[goal_number][0],Point.point_XY[goal_number][1]);
       angle = direction_control_calculation(gps_x,gps_y,Point.point_XY[goal_number][0],Point.point_XY[goal_number][1]);  //舵机角度计算  error_angle

       test_angle = angle;      //测试

       servo_steer_duty =servo_mid_value + position_PID(&PID_steer,angle)*Angle2Duty;

       if(distance <= distance_range)//  判断距离根据速度调整
       {
           switch(Point.point_type[goal_number]){ //速度模式选择
           case 1:
               goal_speed = (int16)low_speed;     //减速
               break;
           case 2:
               goal_speed = (int16)high_speed;    //加速
               break;
           case 3:
               goal_speed = 1200;
               break;
           default:
               goal_speed = (int16)normal_speed;  //常速
               break;
           }
           goal_number += 1;
       }
      }else{
          goal_speed = 0;
          speed_pwm = 0;
          servo_steer_duty = RIGHT_MAX;
          run_flag = 0;
    }
}


//这个控制函数是针对纯gps绕锥桶的测试版 7.4
void Direction_Control_One_gps(void)
{
    if (goal_number >= Point.number) {
        goal_speed = 0;
//        run_flag = 0;
        return;
    }
    const float x0 = gps_x;     //当前位置
    const float y0 = gps_y;
    const float x2 = Point.point_XY[goal_number][0];        //目标点位置
    const float y2 = Point.point_XY[goal_number][1];

       distance = my_get_two_points_distance(x0, y0, x2, y2);

       float angle = 0.0f;
       if (distance > 0.1f) {
           angle = direction_control_calculation(x0, y0, x2, y2);
       }
       test_angle = angle;      //测试

       float control_gain = Angle_2_Duty_MAX;
       if (distance < 1.0f) {      //动态调节舵机控制增益，防止抖动
           control_gain = Angle_2_Duty_MIN +
                         (Angle_2_Duty_MAX - Angle_2_Duty_MIN) * distance;
       }

//*---------------------锥桶部分-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
       if(Point.point_type[goal_number] == 5){
           servo_steer_duty = servo_mid_value + position_PID(&PID_steer,angle)*Angle2Duty;

           if(x0 > 0.4f && servo_steer_duty > servo_mid_value)        goal_speed = (int16)speed_ZhuiTong_H;     //在锥桶右侧舵机已经左打
           else if(x0 > 0.4f && servo_steer_duty <= servo_mid_value)  goal_speed = (int16)speed_ZhuiTong_L;
           else if(x0 < -0.4f && servo_steer_duty < servo_mid_value)  goal_speed = (int16)speed_ZhuiTong_H;     //在锥桶左侧舵机已经左打
           else if(x0 < -0.4f && servo_steer_duty >= servo_mid_value) goal_speed = (int16)speed_ZhuiTong_L;     //在锥桶左侧舵机已经左打
           else if(fast_abs(x0) > 0.4f) goal_speed = (int16)speed_ZhuiTong_L;                             //在中间

//           goal_speed = (fast_abs(gps_x) > 0.4f) ? (int16_t)speed_ZhuiTong_L : (int16_t)speed_ZhuiTong_H;

//           if( distance < 1.0f && fast_abs(gps_x) > 0.4f )  goal_number ++;     //切点
           if( distance < 0.5f )  goal_number ++;     //切点
       }
//*---------------------锥桶部分-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//*---------------------调头区-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
       else if(Point.point_type[goal_number] == 3){   //掉头区

           goal_speed = (int16)low_speed;
           servo_steer_duty = RIGHT_MAX;
           if(distance < distance_range)goal_number++;
       }
//*---------------------调头区-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        else{
            servo_steer_duty = servo_mid_value + position_PID(&PID_steer,angle)*control_gain;
            goal_speed = (int16)normal_speed;

            if(distance <= distance_range)//  判断距离根据速度调整
                goal_number ++;
        }
}


/**   科目二控制函数   **/
/**     2025.7.5      **/
//***  7.10凌晨修改，实际是针对大锥桶距离的科目二函数
void Direction_Control_Two(void)
{
    if((speed_pwm > 1000&& encoder_speed < 150)&&(fast_abs(gps_x)>7.0||fast_abs(gps_y)>80)){ //保护
        goal_speed = 0;
        speed_pwm = 0;
        run_flag = 0;
        return;
    }

    if(goal_number < Point_2.number){

        float x1 = 0;
        float y1 = 0;
        float x0 = gps_x;
        float y0 = gps_y;
        float x2 = Point_2.point_XY[goal_number][0];
        float y2 = Point_2.point_XY[goal_number][1];

        x1 = (goal_number!=0)?Point_2.point_XY[goal_number-1][0]:0.0f;
        y1 = (goal_number!=0)?Point_2.point_XY[goal_number-1][1]:0.0f;

        distance = my_get_two_points_distance(x0,y0,x2,y2);

        float angle = 0;
        if (distance > 0.1f) {
            angle = direction_control_calculation(x0, y0, x2, y2);
        }
        float control_gain = Angle_2_Duty_MAX;
        if (distance < 1.0f) {      //动态调节舵机控制增益，防止抖动
            control_gain = Angle_2_Duty_MIN +
                    (Angle_2_Duty_MAX - Angle_2_Duty_MIN) * distance;
        }

        if(Point_2.point_type[goal_number] != 5)
            servo_steer_duty = servo_mid_value + position_PID(&PID_steer,angle)*control_gain;
        else
            servo_steer_duty = servo_mid_value + position_PID(&PID_steer,angle)*50.0f;

//        if(goal_number!=0){ //直道加速
//            if(Point_2.point_type[goal_number-1] == 0){
//                if(fast_abs(yaw)<10.0f||fast_abs(yaw)>170.0f){goal_speed = (int16)normal_speed;}//gpio_set_level(BEEP,1);}
//                else {goal_speed = (int16)low_speed;}//gpio_set_level(BEEP,0);}
//
//            }
//        }
        if(goal_number!=0){
            if(Point_2.point_type[goal_number-1] == 3){
                goal_speed = 2000;
            }
        }

        if(piaoyi_counter!=0){  //漂移计数
            piaoyi_counter++;
            goal_speed = 0;
            servo_steer_duty = RIGHT_MAX;
            if(piaoyi_counter>20) piaoyi_counter = 0;
        }

//**-------------------------------锥桶部分控制：结合IMU----------------------------------------------------------------------------------------------------------
        if(Point_2.point_type[goal_number] == 5){
            float target_angle = calc_angle_deg(x1,y1,x2,y2);       //计算连线角度
//            test_angle = target_angle;
            goal_speed = ((target_angle>0.0f && yaw>0.0f)||(target_angle<0.0f && yaw<0.0f))?(int16)speed_ZhuiTong_H:(int16)speed_ZhuiTong_L;
            if(goal_speed==speed_ZhuiTong_H)     gpio_set_level(BEEP,1);
            else if(goal_speed==speed_ZhuiTong_L)gpio_set_level(BEEP,0);

            if( distance < 1.0f)  {goal_number += 1;}     //切点
        }
//**-------------------------------锥桶部分控制：结合IMU----------------------------------------------------------------------------------------------------------
        else if(Point_2.point_type[goal_number] == 1){        //减速
            gpio_set_level(BEEP,0);
            goal_speed = (fast_abs(y0-y2) < dis_k_2)?(int16)low_speed:(int16)normal_speed;

        }

        if( distance < distance_range  && Point_2.point_type[goal_number] != 5){        //切点
            switch(Point_2.point_type[goal_number]){
                case 0:
                    goal_speed = (int16)normal_speed;
                    break;
                case 1:     //低速
                    goal_speed = (int16)low_speed;
                    break;
                case 2:     //高速
                    goal_speed = (int16)high_speed;
                    break;
                case 3:     //调头速度
                    goal_speed = 0;
                    piaoyi_counter += 1;
                    break;
//                case 5:     //锥桶
//                    gpio_set_level(BEEP,1);
//                    goal_speed = (int16)normal_speed;
//                    break;
                default:
                    gpio_set_level(BEEP,0);
                    goal_speed = (int16)normal_speed;
                    break;
            }
            goal_number += 1;
        }
    }else{
        goal_speed = 0;
        speed_pwm = 0;
    }
}

/**    科目三控制函数      **
**       2025.3.24        **
**   注意：               **/
void Direction_Control_Three(void)//更新时间：7.6晚
{
    if(goal_number < Point_3.number){
        if(fast_abs(roll) > 100.0f){
            goal_speed = 0;
            speed_pwm = 0;
            run_flag = 0;
            return;
        }

           float dis_encoder_start = 0.0f;     //桥洞的距离判据
           float angle = 0;
           float x0 = gps_x;
           float y0 = gps_y;
           float x2 = Point_3.point_XY[goal_number][0];
           float y2 = Point_3.point_XY[goal_number][1];
           distance = my_get_two_points_distance(gps_x,gps_y,x2,y2);

           if (distance > 0.1f) {
               angle = direction_control_calculation(x0, y0, x2, y2);
           }
           float control_gain = Angle_2_Duty_MAX;
           if (distance < 1.0f) {      //动态调节舵机控制增益，防止抖动
               control_gain = Angle_2_Duty_MIN +
                       (Angle_2_Duty_MAX - Angle_2_Duty_MIN) * distance;
           }
           if(goal_speed>2500)
               servo_steer_duty = servo_mid_value + position_PID(&PID_steer,angle)*control_gain;
           else
               servo_steer_duty = servo_mid_value + position_PID(&PID_steer,angle)*40.0f;
//           test_angle = angle;      //测试

           if(Point_3.point_type[goal_number] == 6){          //坡道
               float delta_y = fast_abs(y0-y2);
               if(delta_y < dis_k_3)    goal_speed = (int16)low_speed;

           }else if(Point_3.point_type[goal_number] == 7){    //颠簸
               float delta_y = fast_abs(y0-y2);
               if(delta_y < dis_k_3)    goal_speed = (int16)low_speed;

           }
           else if(Point_3.point_type[goal_number] == 8){    //桥洞
               float delta_y = fast_abs(y0-y2);
               if(delta_y < dis_k_QiaoDong_3)    goal_speed = (int16)1000;

           }

           if(camera_flag == 1)  gpio_set_level(BEEP,1);
           else  gpio_set_level(BEEP,0);

//           if(camera_flag == 1 && fast_abs(gps_y - dis_encoder_start)>1.5f){   //结束桥洞
//               camera_flag = 0;
//               goal_speed = (int16)normal_speed;
//           }

           if(distance < distance_range)//  判断距离根据速度调整
           {
               switch(Point_3.point_type[goal_number]){ //速度模式选择
               case 1:
                   goal_speed = (int16)low_speed;     //减速
                   break;
               case 2:
                   goal_speed = (int16)high_speed;    //加速
                   break;
               case 3:
                   goal_speed = 1400;
                   break;
               case 6:  //坡道
                   goal_speed = (int16)low_speed;
                   break;
               case 7:  //颠簸
                   goal_speed = (int16)low_speed;
                   break;
               case 8:  //桥洞
                   goal_speed = (int16)low_speed;
                   if(!camera_flag&&camera_enable)camera_flag = 1;                     //开启摄像头
                   dis_encoder_start = gps_y; //记录开始的位置
                   break;
               default:
                   camera_flag = 0;
                   goal_speed = (int16)normal_speed;  //常速
                   break;
               }

               if(camera_flag)      //图像中断
                   pit_enable(CCU61_CH0);
               else
                   pit_disable(CCU61_CH0);

               goal_number ++;
           }
          }else{
              goal_speed = 0;
              speed_pwm = 0;
              servo_steer_duty = servo_mid_value;
        }

}


/**   科目一(往返跑)控制函数    **/
/**          2025.7.2       **/
/**注意: 延时计数漂移
 * 优化：distance改为局部变量  **/
void Direction_Control_One_drift(void){
//    static bool subject1_finish_flag = 1;
//    bool flag_1 = 1;
//
//    if(goal_number < Point_1.number)
//    {
//
//        if(Point_1.point_XY[0][1]>0){
//            if((gps_y-Point_1.point_XY[0][1])>15.0f){
//                goal_speed = 0;
//                speed_pwm = 0;
//                run_flag = 0;
//                gpio_set_level(BEEP,1);
//                ips200_clear();
//                protect_flag = 1;
//
////                ips200_show_string(0,0,"PROTECT");
//                return;
//            }
//        }
//        else if(Point_1.point_XY[0][1]<0){
//            if((gps_y-Point_1.point_XY[0][1])<15.0f){
//                goal_speed = 0;
//                speed_pwm = 0;
//                run_flag = 0;
//                protect_flag = 1;
//                gpio_set_level(BEEP,1);
//                ips200_clear();
////                ips200_show_string(0,0,"PROTECT");
//                return;
//            }
//        }
//        if(fast_abs(gps_x)>6.0f){
//            goal_speed = 0;
//            speed_pwm = 0;
//            run_flag = 0;
//            protect_flag = 1;
//            gpio_set_level(BEEP,1);
//            ips200_clear();
//
//            return;
//        }
////***-----------------------测试
////        float direction = gnss.direction;
////        direction = (direction >= 180.0f) ? (direction - 360.0f) : direction;
//
////        if(encoder_speed > 4000 && gnss.state)
////            yaw = yaw*0.7f + direction*0.3f;
////            yaw = direction;
////***-----------------------测试
//        float angle = 0;
//        static int turn_bmx_delta = 0;
//        distance = fabs(gps_y-Point_1.point_XY[goal_number][1]);
//
//        if(yaw>=-90&&yaw<=90)
//        {
//        angle =yaw;
//        }
//        else if(yaw>90&&yaw<=180)
//        {
//        angle=yaw-180;
//        }else if(yaw<-90&&yaw>=-180)
//        {
//        angle=yaw+180;
//        }
//
//        if(!subject1_turn_flag)
//        {
//            if(flag_1 ==0)
//            {
//            if(distance < 3*distance_range && gps_y < Point_1.point_XY[goal_number][1])
//            {
//                servo_steer_duty =servo_mid_value + position_PID(&PID_steer,angle)*40.0f;
//                turn_bmx_value = yaw;
//                goal_speed = (int16)low_speed;     //预减速
//            }
//            else if(gps_y < Point_1.point_XY[goal_number][1])
//            {
//                servo_steer_duty =servo_mid_value + position_PID(&PID_steer,angle)*40.0f;
//                goal_speed = (int16)normal_speed;
//
//            }
//            if(gps_y > Point_1.point_XY[goal_number][1])
//            {
//                servo_steer_duty = RIGHT_MAX;         //右打死
//                goal_speed = (int16)high_speed;               //漂移
//                subject1_turn_flag = 1;
//                goal_number += 1;
//            }
//            }
//            else{
//                if(distance < 3*distance_range && gps_y > Point_1.point_XY[goal_number][1])
//                            {
//                                servo_steer_duty =servo_mid_value + position_PID(&PID_steer,angle)*40.0f;
//                                turn_bmx_value = yaw;
//                                goal_speed = (int16)low_speed;     //预减速
//                            }
//                            else if(gps_y > Point_1.point_XY[goal_number][1])
//                            {
//                                servo_steer_duty =servo_mid_value + position_PID(&PID_steer,angle)*40.0f;
//                                goal_speed = (int16)normal_speed;
//
//                            }
//                            if(gps_y < Point_1.point_XY[goal_number][1])
//                            {
//                                servo_steer_duty = RIGHT_MAX;         //右打死
//                                goal_speed = (int16)high_speed;               //漂移
//                                subject1_turn_flag = 1;
//                                goal_number += 1;
//                            }
//
//            }
//        }
//        else
//        {
//            turn_i++;
//            turn_bmx_delta = yaw - turn_bmx_value;
//            if(turn_bmx_delta > 120)//陀螺仪角度变化
//            {
//                 turn_i = 0;
//                 goal_speed = (int16)normal_speed;
//                 subject1_finish_flag = 0;
//             }
//            else if(turn_bmx_delta < 120 && turn_i > 100)
//            {
//                goal_speed = 2000;
//                servo_steer_duty = RIGHT_MAX;
//            }
//        }
//        if(!subject1_finish_flag)
//        {
//            servo_steer_duty =servo_mid_value + position_PID(&PID_steer,angle)*40.0f;
//
//            if(distance < 3*distance_range && gps_y > Point_1.point_XY[goal_number][1])
//            {
//                goal_speed = (uint16)low_speed;
//            }
//            else if(distance > 3*distance_range && gps_y > Point_1.point_XY[goal_number][1])
//            {
//                goal_speed = (uint16)normal_speed;
//            }
//            if(gps_y < Point_1.point_XY[goal_number][1])
//            {
//                servo_steer_duty = RIGHT_MAX;         //右打死
//                goal_speed = 0;
//                goal_number += 1;
//                subject1_finish_flag = 1;
//            }
//        }
//    }
//    else
//        {
//        goal_speed = 0;
//        speed_pwm = 0;
//        servo_steer_duty = RIGHT_MAX;
////        run_flag = 0;
//        }
}



/****  发车程序  ****/
/***  2025.2.20  ***/
/**  注意：       **/
void let_go(void)
{
    ips200_clear();
    system_delay_ms(1000);
    ref_define ();    //发车前确定原点
    run_flag = 1;     //sir.c 中 控制函数 启动标志位 同时关闭主循环菜单
    encoder_flag = 1;   //编码器开启标志位，用于速度闭环
    goal_speed = (int16)normal_speed;
}
