/*
 * speed_control.c
 *
 *  Created on: 2025年3月12日
 *      Author: HCC
 */
#include "speed_control.h"

float encoder_speed = 0;
move_filter_struct speed_filter;
float motor_error = 0;
uint8 speed_control_flag = 0;  //电机闭环控制逻辑的选择标志位


//-------------------------------------------------------------------------------------------------------------------
//  @brief      滑动平均滤波计算
//  @param      void
//  @return     void
//  @since      主要用于对数据滤波，存储目标数据最近的n个数据，并求出平均值
//-------------------------------------------------------------------------------------------------------------------
void move_filter_calc(move_filter_struct *move_filter, int16 new_data)
{
    //加上新的数值 减去最末尾的数值 求得最新的和
    speed_filter.data_sum = speed_filter.data_sum + new_data - speed_filter.data_buffer[speed_filter.index];
    //重新求平均值
    if((speed_filter.data_sum>0&&new_data<0)||(new_data>0&&speed_filter.data_sum<0))
        move_filter_init(&speed_filter);
    else
        speed_filter.data_average = speed_filter.data_sum / speed_filter.buffer_size;

    //将数据写入缓冲区
    speed_filter.data_buffer[speed_filter.index] = new_data;
    speed_filter.index++;
    if(speed_filter.buffer_size <= speed_filter.index)
    {
        speed_filter.index = 0;
    }
}
//-------------------------------------------------------------------------------------------------------------------
//  @brief      滑动平均滤波初始化
//  @param      void
//  @return     void
//  @since      主要用于对数据滤波，存储目标数据最近的n个数据，并求出平均值
//-------------------------------------------------------------------------------------------------------------------
void move_filter_init(move_filter_struct *move_filter)
{
    speed_filter.data_average = 0;
    speed_filter.data_sum = 0;
    speed_filter.index = 0;
    //设置缓冲区大小
    speed_filter.buffer_size = MOVE_AVERAGE_SIZE;

    uint8 i;
    for(i=0; i < speed_filter.buffer_size; i++)
    {
        speed_filter.data_buffer[i] = 0;
    }
}
//-------------------------------------------------------------------------------------------------------------------
//  @brief      指数滤波器
//  @param
//  @return     滤波后数值
//  @since      对编码器读数做平滑
//-------------------------------------------------------------------------------------------------------------------
float encoder_ema_filter(float raw_input, float alpha)
{
    static float filtered_value = 0;  // 上一次滤波输出，初始为0，可加初始化参数
    filtered_value = alpha * raw_input + (1.0f - alpha) * filtered_value;
    return filtered_value;
}
//-------------------------------------------------------------------------------------------------------------------
//  @brief      滑动滤波器
//  @param
//  @return     滤波后数值
//  @since      对编码器读数做平滑
//-------------------------------------------------------------------------------------------------------------------
float move_filter(float indata)
{
    static float buffer[3] = {0};   // 用于存储最近的三个数据
    static int index = 0;           // 当前写入的位置
    static int count = 0;           // 数据数量，用于初始化阶段

    // 存入当前数据
    buffer[index] = indata;
    index = (index + 1) % 3;

    // 数据个数最多为3
    if (count < 3)
        count++;

    // 计算平均值
    float sum = 0;
    for (int i = 0; i < count; i++)
        sum += buffer[i];

    return sum / count;
}
//-------------------------------------------------------------------------------------------------------------------
//  @brief      电机速度闭环控制
//  @param      void
//  @return     void
//  @since      对电机进行闭环控制
//          注意 不可以正转后反转  会有卡顿出现
//-------------------------------------------------------------------------------------------------------------------
void motor_control(void){

    motor_error = (float)goal_speed - encoder_speed ;   //计算速度差值

    switch (speed_control_flag){
        case 1:
            motor_control_1();
            break;
        case 2:
            motor_control_2();
            break;
        case 3:
            motor_control_3();
            break;
        default:
            motor_control_4();
            break;
    }

}
//-------------------------------------------------------------------------------------------------------------------
//  @brief      电机速度闭环控制  科目一
//  @param      void
//  @return     void
//  @since      对电机进行闭环控制       适应于高速，防止起步加速过快，烧板子
//-------------------------------------------------------------------------------------------------------------------
void motor_control_1(void)
{
    if(goal_speed == 0){        //快速制动
        speed_pwm = 0;
        pwm_set_duty( MOTOR,  (uint32)speed_pwm);
    }else if(encoder_speed < SPEED_RISE_1 && goal_speed > 3499){    //起步阶段
        increment_PID_limitValue = 250;
        speed_pwm += (int16)(increment_PID(&PID_motor,motor_error));
        speed_pwm = LIMIT(speed_pwm,0,4500); //速度限幅
//        printf("%d\n",speed_pwm);

        pwm_set_duty( MOTOR, (uint32)speed_pwm);
    }else{                                                          //加速阶段
        increment_PID_limitValue = 220;
        speed_pwm += (int16)(increment_PID(&PID_motor,motor_error));
        speed_pwm = LIMIT(speed_pwm,0,8000); //速度限幅
        if(speed_pwm > 0)
        {
            gpio_set_level    (MOTOR_DIR, 1);    //方向引脚 正转
            pwm_set_duty( MOTOR, (uint32)speed_pwm);
        }else if(speed_pwm < 0){
            gpio_set_level    (MOTOR_DIR, 0);    //方向引脚 反转
            pwm_set_duty( MOTOR, (uint32)(-speed_pwm));
        }
        else{
            pwm_set_duty( MOTOR,  (uint32)speed_pwm);
        }
    }
}
//-------------------------------------------------------------------------------------------------------------------
//  @brief      电机速度闭环控制  科目二
//  @param      void
//  @return     void
//  @since      对电机进行闭环控制       较低速度，较快的减速相应
//-------------------------------------------------------------------------------------------------------------------
void motor_control_2(void)
{
    if(goal_speed != 0){
         if(motor_error < -399) increment_PID_limitValue = 1500;  //减速阶段  调整此数值以求快速的刹车响应
         else increment_PID_limitValue = 250;                          //适应大多情况

//         if(motor_error > 199 && Point_GuanDao.point_type[goal_number] == 5)
//             increment_PID_limitValue = 1000;

         speed_pwm += (int16)(increment_PID(&PID_motor,motor_error));
         speed_pwm = LIMIT(speed_pwm,-6000,6000);    //速度限幅

         if(speed_pwm > 0)
         {
             gpio_set_level    (MOTOR_DIR, 1);    //方向引脚 正转
             pwm_set_duty( MOTOR, speed_pwm);
         }else if(speed_pwm < 0){
             gpio_set_level    (MOTOR_DIR, 0);    //方向引脚 反转
             pwm_set_duty( MOTOR, -speed_pwm);
         }else{
             pwm_set_duty( MOTOR,  speed_pwm);
         }
    }else{
        speed_pwm = goal_speed = 0;
        pwm_set_duty( MOTOR,  speed_pwm);
    }
}
//-------------------------------------------------------------------------------------------------------------------
//  @brief      电机速度闭环控制  科目三
//  @param      void
//  @return     void
//  @since      对电机进行闭环控制       适应于3000+速度要求较快的减速响应
//-------------------------------------------------------------------------------------------------------------------
void motor_control_3(void)
{
    if(motor_error > 3499) increment_PID_limitValue = 220;        //加速阶段
    else if(motor_error < -399) increment_PID_limitValue = 1500;  //减速阶段  调整此数值以求快速的刹车响应
    else increment_PID_limitValue = 500;                          //适应大多情况

    speed_pwm += (int16)(increment_PID(&PID_motor,motor_error));
    speed_pwm = LIMIT(speed_pwm,-6000,6000);    //速度限幅

    if(speed_pwm > 0)
    {
        gpio_set_level    (MOTOR_DIR, 1);    //方向引脚 正转
        pwm_set_duty( MOTOR, speed_pwm);
    }else if(speed_pwm < 0){
        gpio_set_level    (MOTOR_DIR, 0);    //方向引脚 反转
        pwm_set_duty( MOTOR, -speed_pwm);
    }
    else{
        pwm_set_duty( MOTOR,  speed_pwm);
    }

}
//-------------------------------------------------------------------------------------------------------------------
//  @brief      电机速度闭环控制  科目四       通用版本
//  @param      void
//  @return     void
//  @since      对电机进行闭环控制：          科目四对速度决策要求低
//-------------------------------------------------------------------------------------------------------------------
void motor_control_4(void)
{
    if(goal_speed != 0){
        motor_error = (float)goal_speed - encoder_speed ;   //计算速度差值

        increment_PID_limitValue = 250;   //动态限幅控制

        speed_pwm += (int16)(increment_PID(&PID_motor,motor_error));
        speed_pwm = LIMIT(speed_pwm,-5000,5000);    //速度限幅

        if(speed_pwm > 0)
        {
            gpio_set_level    (MOTOR_DIR, 1);    //方向引脚 正转
            pwm_set_duty( MOTOR, speed_pwm);
        }
        else if(speed_pwm < 0)
        {
            gpio_set_level    (MOTOR_DIR, 0);    //方向引脚 反转
            pwm_set_duty( MOTOR, -speed_pwm);
        }else{
            pwm_set_duty( MOTOR, speed_pwm);
        }
    }else{
        speed_pwm = goal_speed;
        pwm_set_duty( MOTOR, speed_pwm);
    }
}


//-------------------------------------------------------------------------------------------------------------------
//  @brief      简易版速度升降
//  @param      goal:期望值 times：分割倍数 counter：间隔计数值
//  @return     void
//  @since
//-------------------------------------------------------------------------------------------------------------------
void speed_reach(int16 goal,uint8 times,uint8 counter)
{
    static int speed_i = 0;
    int32 goal_delta = goal - speed_pwm;  //计算差值
        if( goal != speed_pwm ){
            speed_i++;
            //*******差值计算
            if(goal_delta < 300 && goal_delta > -300)
            {
                speed_pwm = goal;
                speed_i = 0;
            }else if(speed_i == counter)
            {
                speed_i = 0;   //清零计数
                speed_pwm += goal_delta/times;
            }
            //********方向引脚设置
            if(goal>0)  //正向
            {
                gpio_set_level    (MOTOR_DIR, 1);    //方向引脚 正转
            }
            else        //反向
            {
                if( speed_pwm <= 0 ){
                    gpio_set_level    (MOTOR_DIR, 0);    //方向引脚 反转
                }
            }
            pwm_set_duty( MOTOR, fabs(speed_pwm));
        }
}
//-------------------------------------------------------------------------------------------------------------------
//*  速度调试函数
// *   2025.4.17
//-------------------------------------------------------------------------------------------------------------------
void speed_test(void)
{
//    run_flag = 1;
    encoder_flag = 1;
//    bool send_flag = 0;
//            goal_speed = 2500;
    while (TRUE){
        uint8_t key = key_scan();

//        goal_speed = 0;
//        speed_pwm = 0;

        if(key == 1){
            if(place_index==0)   goal_speed += 100;
            else if(place_index==1)    PID_motor.Kp+=0.05;
            else if(place_index==2)    PID_motor.Ki+=0.05;
            else if(place_index==3)    PID_motor.Kd+=0.05;
        }
        else if(key == 2){
            if(place_index==0)   goal_speed -= 100;
            else if(place_index==1)    PID_motor.Kp-=0.05;
            else if(place_index==2)    PID_motor.Ki-=0.05;
            else if(place_index==3)    PID_motor.Kd-=0.05;
        }else if(key == 3){
            place_index+=1;
        }else if(key == 4){
            place_index-=1;
        }else if(key == 5){
//            send_flag = ~send_flag;
            goal_speed = 1000;
        }

        ips200_show_int(0,0,place_index,1);
        ips200_show_int(200,20,run_flag,1);
        ips200_show_int(210,20,encoder_flag,1);
        ips200_show_string(0,80,"goal:");
        ips200_show_int(150,80,goal_speed,6);
        ips200_show_string(0,100,"speed_pwm:");
        ips200_show_int(150,100,speed_pwm,6);
        ips200_show_string(0,120,"encoder_speed:");
        ips200_show_float(150,120,encoder_speed,5,3);
        ips200_show_string(0,140,"encoder_counter:");
        ips200_show_int(150,140,bmq_counter,6);
        ips200_show_string(0,160,"error:");
        ips200_show_float(150,160,motor_error,4,2);
        ips200_show_float(0,20,PID_motor.Kp,1,3);
        ips200_show_float(50,20,PID_motor.Ki,1,3);
        ips200_show_float(100,20,PID_motor.Kd,1,3);
        ips200_show_string(0,200,"Stanley_speed:");
        ips200_show_float(150,200,Stanley_speed,3,3);
//        if(send_flag)
//        printf("%d,%d,%f\n",goal_speed,speed_pwm,encoder_speed);
    }
}
