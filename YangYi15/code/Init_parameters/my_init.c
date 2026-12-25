/*
 * init.c
 *
 *  Created on: 2025年1月15日
 *      Author: h-cc
 */
#include "my_init.h"


/**  总初始化  **/
void my_init(void)
{
    system_delay_ms(1000);
//    wireless_uart_init();                                                           // 无线串口初始化
    keys_init();                                                                    //按键gpio初始化
    gpio_init(BEEP, GPO, 0, GPO_PUSH_PULL);                                         //蜂鸣器初始化
    gnss_init(TAU1201);                                                             //gps初始化
    pwm_init(STEER, 300, servo_mid_value);                                          //舵机初始化  初值为中值
    gpio_init(MOTOR_DIR,GPO,GPIO_HIGH,GPO_PUSH_PULL);                               //电机方向引脚初始化
    pwm_init(MOTOR, 5000, 0);                                                       //电机pwm输出初始化
    encoder_dir_init(TIM2_ENCODER,TIM2_ENCODER_CH1_P33_7,TIM2_ENCODER_CH2_P33_6);   //编码器初始化

//    my_bmx_init();                  //陀螺仪初始化
//    mt9v03x_init ();                //总钻风初始化

    PID_Init( &PID_steer, 1.5, 0, 0.5, 0, 0);           //PID参数初始化
//    PID_Init( &PID_steer_turn, 2.5, 0.0007, 12.0, 30 , -30);    //转弯PID参数
    PID_Init( &PID_motor, 1.5, 0.5, 0, 0, 0);                 //电机PID参数
    PID_Init( &PID_steer_camera, 1.5, 0, 0.5, 0, 0);
//------------------------------------定时器初始化-------------------------------------------------
    pit_ms_init (CCU61_CH1, 50);        //编码器+电机
    pit_ms_init (CCU61_CH0, 20);
    pit_ms_init (CCU60_CH1, 2);         //陀螺仪               定时器初始化
    pit_ms_init (CCU60_CH0, 10);        //控制函数+舵机       定时器初始化
//------------------------------------------------------------------------------------------------
    ips200_init(IPS200_TYPE_PARALLEL8); //ips200初始化
    ips200_clear ();                    //清屏
}


/**  陀螺仪初始化  **/
/**  HCC  **/
void my_bmx_init(void)
{
    BMX055_IIC_init ();
    BMX055_init ();       //陀螺仪初始化
}
