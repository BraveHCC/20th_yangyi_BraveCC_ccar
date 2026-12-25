/*
 * dumborc.c
 *
 *  Created on: 2025年1月16日
 *      Author: h-cc
 */
#include <dumborc.h>


bool steer_control_flag = 0;    //遥控标识位 0：循迹模式  1：遥控模式
bool motor_control_flag = 0;    //遥控模式的标志位

int16 x6f_pin_map[6] = {X6F_CH1, X6F_CH2, X6F_CH3, X6F_CH4, X6F_CH5, X6F_CH6};
//各通道高电平计数变量
int16 x6f_count[6];
//各通道高电平计数输出
int16 x6f_out[6];

void dumborc_init(void)
{
    //初始化接收机引脚
        gpio_init(X6F_CH1, GPI, GPIO_LOW, GPI_PULL_UP);
        gpio_init(X6F_CH2, GPI, GPIO_LOW, GPI_PULL_UP);
        gpio_init(X6F_CH3, GPI, GPIO_LOW, GPI_PULL_UP);
        gpio_init(X6F_CH4, GPI, GPIO_LOW, GPI_PULL_UP);
        gpio_init(X6F_CH5, GPI, GPIO_LOW, GPI_PULL_UP);
        gpio_init(X6F_CH6, GPI, GPIO_LOW, GPI_PULL_UP);
}

void x6f_scan(void)                 // 通道扫描
{
    for(int i = 0; i < 6; i ++)
    {
        if(gpio_get_level(x6f_pin_map[i]))
        {
            x6f_count[i]++;
        }
        else if(x6f_count[i] > 0)
        {
            x6f_out[i] = x6f_count[i];
            x6f_count[i] = 0;
        }
    }
}

/*****  #舵机#  ******/
void  dum_steer_start(void)
{
    steer_control_flag = 1;     //更改控制标志位  0：循迹 or 1：小飞象
}

void  dum_steer_close(void)
{
    steer_control_flag = 0;     //关闭遥控器
}

void dum_steer_control(void)    //需要3ms
{    //舵机赋值  R   左( 1800 , 1260)右  中值：1530
    //新舵机   R   (1750 , 1050)  中值：1400
    int16 duty = 0;
    duty = 150 - x6f_out[0];    //上左转  下右转
    if(duty>2 || duty<-2) {servo_steer_duty = servo_mid_value + duty*18;}
    else {servo_steer_duty = servo_mid_value;}
}

/*****  #电机#  ******/
void dum_motor_start(void)
{
    motor_control_flag = 1;
}

void dum_motor_close(void)
{
    motor_control_flag = 0;
}
void dum_motor_control(void)
{
    int16 speed = 0;
    speed = x6f_out[1]-167;

    if(speed<-4){
        speed_pwm = (int16)(speed_mid - speed*200);
        gpio_set_level(MOTOR_DIR,0);
    }else if(speed>4){
        gpio_set_level(MOTOR_DIR,1);
        speed_pwm = (int16)(speed_mid + speed*200);
    }else {speed_pwm = (int16)speed_mid;}

    speed_pwm = speed_pwm<=2000?speed_pwm:2000;   //电机限幅
    speed_pwm = speed_pwm>=0?speed_pwm:0;       //电机限幅
    pwm_set_duty( MOTOR, speed_pwm);
}

/*****  开启遥控模式  ******/
void dum_start(void)
{
    dumborc_init();      //遥控器对应gpio初始化
    dum_steer_start();
    dum_motor_start();
}
/*****  关闭遥控模式  ******/
void dum_close(void)
{
    dum_steer_close();      //关闭 舵机 遥控模式
    dum_motor_close();      //关闭 电机 遥控模式
}
