#include "my_test.h"
#include "math.h"
extern int16 bmq_counter = 0;
extern int GuanDao_flag = 0;
uint32 counter_total = 0;
float Stanley_k = 2.0;    //斯坦利增益系数
uint8 speed_times = 5;
uint8 speed_counter = 5;

bool back_flag = 0;
int distance_counter = 0;
int16 speed_ZhuiTong_L = 1100;
int16 speed_ZhuiTong_H = 1400;

//5.28  测试斯坦利  6.16
float e_angle = 0;
float e_distance = 0;
float Stanley_speed = 0;
float distance_angle = 0;
float pid_out = 0;
float last_distance = 0;
//5.28
//掉头区参数
float yaw_delta = 0;
//掉头区参数
//6.13
float test_angle = 0;
//6.13
float diatance_extend = 0.1; //小圆半径

//7.5
float yaw_val = 0;
float test_delta = 0;
float ya_error = 0;
float d_error = 0;
//7.6测试dis_DianBo_k
float dis_k_2 = 5.0f;
//-------------斯坦利测试----------------------------
// 添加全局变量存储上一目标点坐标
float prev_goal_x = 0.0f;
float prev_goal_y = 0.0f;
uint8_t path_initialized = 0;  // 路径初始化标志
float test_speed = 0;
//-----------------------------------------

Point_Struct Point_GuanDao  = {
        .number = 12,
        .point_XY = {
                { edge+0.2, 8 },
                {-edge, 11-0.5 },
                { edge, 14-0.5 },
                {-edge, 17-0.5},
                {-edge, 22 },
//                { edge+0.3, 17 },
//                {    0,14 },
//                {-edge, 20 },
                { 0, 24 },
                { edge, 22 },
                { edge+0.2,17 },
                {-edge,14+0.5 },
                { edge, 11+0.5 },
                {-edge, 8+0.5 },
                {0,0}
        },
        .point_type = {1,5,5,5,0,3,0,1,5,5,5,0}
};



/*      纯惯导控制函数      *
 *      给定点位数组：
 *      放弃使用斯坦利
 *      2025.7.4
 *      掉头区单点位写死  */
void Direction_Control_GuanDao_6_30(void)
{
    // 检查是否还有目标点
    if (goal_number >= Point_GuanDao.number) {
        goal_speed = 0;
        speed_pwm = 0;
        return;
    }

    if(fast_abs(roll)>100.0f){
        goal_speed = 0;
        speed_pwm = 0;
        run_flag = 0;
        return;
    }

//-------------------------------点位赋值----------------------------------------------------------------------------------------------------------
        const float x0 = pure_position_x*1.0f+gps_x*0.0f;               //当前位置
        const float y0 = pure_position_y*1.0f+gps_y*0.0f;
        const float x2 = Point_GuanDao.point_XY[goal_number][0];        //目标点位置
        const float y2 = Point_GuanDao.point_XY[goal_number][1];
//-------------------------------点位赋值----------------------------------------------------------------------------------------------------------
        distance = my_get_two_points_distance(x0 ,y0 ,x2 ,y2);

        float angle = 0.0f;
        if (distance > 0.1f) {
            angle = direction_control_calculation(x0, y0, x2, y2);
        }

        test_angle = angle;

        float control_gain = Angle_2_Duty_MAX;
        if (distance < 1.0f) {      //动态调节舵机控制增益，防止抖动
            control_gain = Angle_2_Duty_MIN +
                          (Angle_2_Duty_MAX - Angle_2_Duty_MIN) * distance;
        }
//-------------------------------锥桶部分控制：结合横向距离----------------------------------------------------------------------------------------------------------
        if(Point_GuanDao.point_type[goal_number] == 5){
            servo_steer_duty = servo_mid_value + position_PID(&PID_steer,angle)*Angle2Duty;

            if(x0 > 0.4f && servo_steer_duty > servo_mid_value)        goal_speed = (int16)speed_ZhuiTong_H;     //在锥桶右侧舵机已经左打
            else if(x0 > 0.3f && servo_steer_duty <= servo_mid_value)  goal_speed = (int16)speed_ZhuiTong_L;
            else if(x0 < -0.4f && servo_steer_duty < servo_mid_value)  goal_speed = (int16)speed_ZhuiTong_H;     //在锥桶左侧舵机已经右打
            else if(x0 < -0.3f && servo_steer_duty >= servo_mid_value) goal_speed = (int16)speed_ZhuiTong_L;
            else if(fast_abs(x0) < 0.4f) goal_speed = (int16)speed_ZhuiTong_H;                                   //中间
//            printf("%f\n",test_angle);
//            goal_speed = (fast_abs(x0) > 0.3) ? (int16_t)speed_ZhuiTong_L : (int16_t)speed_ZhuiTong_H;
//            if( distance < 0.3f )  goal_number ++;     //切点
            if( distance < 1.0f && fast_abs(x0) > 0.3f )  {goal_number ++;goal_speed = (int16)speed_ZhuiTong_L;}     //切点
        }
//-------------------------------锥桶部分控制：结合横向距离----------------------------------------------------------------------------------------------------------
//-------------------------------调头区----------------------------------------------------------------------------------------------------------
        else if(Point_GuanDao.point_type[goal_number] == 3){   //掉头区

            if(distance < 2.5f && back_flag == 0)   back_flag = 1;
//            test_delta = yaw_delta;
            goal_speed = 1400;

            if(back_flag == 1){
                if(Point_GuanDao.point_XY[goal_number+1][0]-Point_GuanDao.point_XY[goal_number][0] > 0){
                    servo_steer_duty = RIGHT_MAX;
                    gpio_set_level(BEEP,1);
                }else{
                    servo_steer_duty = LEFT_MAX;
                    gpio_set_level(BEEP,1);
                }
                if( fast_abs(yaw_delta) > 130.0f){
                    goal_number++;
                    gpio_set_level(BEEP,0);
                    back_flag = 0;
                }
            }
        }
//-------------------------------调头区----------------------------------------------------------------------------------------------------------
//-------------------------------fei锥桶部分控制----------------------------------------------------------------------------------------------------------
        else if(Point_GuanDao.point_type[goal_number] == 1){        //减速
            servo_steer_duty = servo_mid_value + position_PID(&PID_steer,angle)*Angle2Duty;

            goal_speed = (fast_abs(y0-y2) < dis_k_2)?(int16)low_speed:(int16)normal_speed;

            if(distance < distance_range)goal_number++;
        }else if(Point_GuanDao.point_type[goal_number] == 2){       //高速

            if((yaw > -20.0f&&yaw < 20.0f)||(yaw > 160.0f&&yaw < -160.0f)){
                goal_speed = (int16)high_speed;
//                gpio_set_level(BEEP,0);
            }else{
                goal_speed = (int16)low_speed;
//                gpio_set_level(BEEP,1);
            }
            if(distance < 2.5f)goal_number++;
        }else{                                                      //常速
            if((yaw > -20.0f&&yaw < 20.0f)||(yaw > 160.0f&&yaw < -160.0f)){
                goal_speed = (int16)normal_speed;
//                gpio_set_level(BEEP,0);
            }else{
                goal_speed = (int16)low_speed;
//                gpio_set_level(BEEP,1);
            }

            servo_steer_duty = servo_mid_value + position_PID(&PID_steer,angle)*control_gain;
            if(distance < 2.0f)goal_number++;
        }
//-------------------------------fei锥桶部分控制----------------------------------------------------------------------------------------------------------
}



void Direction_Control_GuanDao(void)
{
    static double last_x0 = 0;
    static double last_y0 = 0;
    double x1 = 0,x2 = 0,y1 = 0,y2 = 0,x0 = 0,y0 = 0;

    if(goal_number < Point_GuanDao.number){
//        float distance_angle = 0;
//        float e_distance = 0,e_angle = 0;

        if(goal_number != 0){
           x1 = Point_GuanDao.point_XY[goal_number - 1][0];
           y1 = Point_GuanDao.point_XY[goal_number - 1][1];
        }
          x2 = Point_GuanDao.point_XY[goal_number][0];
          y2 = Point_GuanDao.point_XY[goal_number][1];

          x0 = pure_position_x;
          y0 = pure_position_y;

//          //***点距计算
//          distance = my_get_two_points_distance((double)x0 ,(double)y0 ,(double)x2,(double)y2);

          if(Point_GuanDao.point_type[goal_number] == 5){            //如果在绕锥桶路段，启用斯坦利
              if(y2==y1 && x2==x1)
              { e_distance = 0;}
              else
              { e_distance = ((y2-y1)*(x0-x1)-(x2-x1)*(y0-y1))/sqrt(pow((y2-y1),2)+pow((x2-x1),2)); }    //横向偏差，点在直线左边时为负值

              e_angle = direction_control_calculation(x1,y1,x2,y2); //右转为负，左转为正

              distance_angle = atan2_tab_calc( e_distance*Stanley_k , Stanley_speed + 1 ) * 180.0f/PI;//左正右负

//-------------------方案三：y差值----参数调整策略-------------------------------------------------------------------------------------------------------------------
              if( fast_abs(y0-y1) < edge || fast_abs(y0-y2) < edge || fast_abs(x0) > edge)
              {goal_speed = (int16)low_speed;    PID_steer.Kp = 3.0;}
              else
              {goal_speed = (int16)normal_speed;   PID_steer.Kp = 2.5;}
//-------------------方案三：y差值----参数调整策略-------------------------------------------------------------------------------------------------------------------

              pid_out = position_PID(&PID_steer,e_angle);       //测试，看输出

              servo_steer_duty = servo_mid_value + (position_PID(&PID_steer,e_angle) + distance_angle)*Angle2Duty;  //直接加上横向偏差角度

              if( (fast_abs(y0-y2)<0.5f || fast_abs(x0) > edge) && (fast_abs(x0-last_x0)>0.5f) && (fast_abs(y0-last_y0)>0.5f) ) //锥桶区域切点
              {
                  switch(Point_GuanDao.point_type[goal_number]){ //速度选择
                  case 1:
                      goal_speed = (int16)low_speed;     //减速
                      break;
                  case 2:
                      goal_speed = (int16)high_speed;    //加速
                      break;
                  case 5:
                      last_x0 = x0;
                      last_y0 = y0;
                      goal_speed = (int16)normal_speed;
                      break;
                  default:
                      goal_speed = (int16)normal_speed;  //常速
                  }
                  goal_number ++;
              }

          }else{                                        //不在绕锥桶路段，用普通惯导
              //***点距计算
              distance = my_get_two_points_distance(x0 ,y0 ,x2 ,y2 );

              gpio_set_level  (BEEP, 1);
              float angle = direction_control_calculation(x0,y0,x2,y2);
              servo_steer_duty =servo_mid_value + (position_PID(&PID_steer,angle))*Angle2Duty;


//              if( fast_abs(y0-y2)<0.7f ) //非锥桶区域
              if(distance<distance_range)
              {
//                  if(Point_GuanDao.point_type[goal_number] == 5){
//                      last_x0 = x0;
//                      last_y0 = y0;
//                  }

                  switch(Point_GuanDao.point_type[goal_number]){ //速度选择
                      case 1:
                          goal_speed = (int16)low_speed;     //减速
                          break;
                      case 2:
                          goal_speed = (int16)high_speed;    //加速
                          break;
                      default:
                      goal_speed = (int16)normal_speed;  //常速
                  }
                  goal_number ++;
              }
          }
//----------------------------惯导（无斯坦利）-----------------------------------------------------------------------------------------------
//          float angle = direction_control_calculation(x0,y0,x2,y2);
//          servo_steer_duty =servo_mid_value + (position_PID(&PID_steer,angle))*13.0;
//------------------------------------------------------------------------------------------------------------------------------------------

        }else{
            goal_speed = 0;
            servo_steer_duty = RIGHT_MAX;
            run_flag = 0;
            gpio_set_level  (BEEP, 1);
       }
}

/**     直线惯导科一
 *                      */
void Direction_Control_Straight(void)
{
   static float straight_distance = 40;
    float angle = 0;
    angle = direction_control_calculation(pure_position_x,pure_position_y,0,straight_distance);
    servo_steer_duty =servo_mid_value + position_PID(&PID_steer,angle)*Angle2Duty;

    if(straight_distance>0&&pure_position_y>straight_distance&&abs(angle)>90){
        servo_steer_duty = RIGHT_MAX;
        goal_speed = 0;
        straight_distance=-straight_distance;
        pure_position_x = 0;
        pure_position_y = 0;
    }
    else if(straight_distance<0&&pure_position_y<straight_distance){
        servo_steer_duty = RIGHT_MAX;
        goal_speed = 0;
    }
    else{
        goal_speed = (int16)high_speed;
    }
}


void Direction_Control_test(void) {
    if (goal_number < Point_GuanDao.number) {

               float Stanley_k = 2.0;    //斯坦利增益系数
               float yaw_angle = 0;
               float distance_angle = 0;
               float x1,x2,y1,y2,x0,y0;
                 if(goal_number == 0)
                  x1 = 0;
                 else
                  x1 = Point_GuanDao.point_XY[goal_number - 1][0];
                 if(goal_number == 0)
                  y1 = 0;
                 else
                  y1 = Point_GuanDao.point_XY[goal_number - 1][1];

                 x2 = Point_GuanDao.point_XY[goal_number][0];
                 y2 = Point_GuanDao.point_XY[goal_number][1];

                 x0 = pure_position_x;
                 y0 = pure_position_y;

                 yaw_angle = direction_control_calculation(x1,y1,x2,y2);
                 ya_error = yaw_angle;
                 if(speed_counter!=0)
                 distance_angle = atan2_tab_calc(((y2-y1)*x0-(x2-x1)*y0+(x2-x1)*y1-(y2-y1)*x1),sqrt(pow((y2-y1),2)+pow((x2-x1),2))*((float)speed_counter/928.0f/Stanley_k))*180/3.1415926;//左正右负
                 d_error = distance_angle;

                 servo_steer_duty =servo_mid_value + (position_PID(&PID_steer,yaw_angle)+position_PID(&PID_steer,distance_angle))*Angle2Duty;//stanley
/*-----------------------------------------------------------------斯坦利--------------------------------------------------------------------------*/

                 distance = my_get_two_points_distance(x0 ,y0 ,x2 ,y2 );
        if (distance <= distance_range )//|| segment_completion >= 0.95 * path_length)
        {
            switch(Point_GuanDao.point_type[goal_number]) { // 速度模式选择
                case 1:
                    goal_speed = (int16_t)low_speed;     // 减速
                    break;
                case 2:
                    goal_speed = (int16_t)high_speed;    // 加速
                    break;
                case 3:
                    goal_speed = 1200;  // 特殊速度
                    break;
                default:
                    goal_speed = (int16_t)normal_speed;  // 常速
                    break;
            }
            goal_number++;
        }
    } else {
        // 所有点走完，停车
        goal_speed = 0;
        servo_steer_duty = RIGHT_MAX;  // 或设置为中位值，根据舵机特性决定
        run_flag = 0;

    }
}


/**     舵机调试
 *      2025.4.12   **/
void steer_adjust(void)
{
    uint8_t key = key_scan2();
    if(key == 3) servo_steer_duty += 5;
    else if(key == 4) servo_steer_duty -= 5;
//    else if(key==5)
    pwm_set_duty( STEER, (uint32)servo_steer_duty);
    ips200_show_int(50,50,servo_steer_duty,5);
}

void BoMa_test(void){
    if(gpio_get_level(Key_SW1)==0){
        gpio_set_level(BEEP,1);
    }else{
        gpio_set_level(BEEP,0);
    }
    if(gpio_get_level(Key_SW2)==0){
        gpio_set_level(BEEP,1);
    }else{
        gpio_set_level(BEEP,0);
    }
    if(gpio_get_level(Key_SW3)==0){
        gpio_set_level(BEEP,1);
    }else{
        gpio_set_level(BEEP,0);
    }
}


