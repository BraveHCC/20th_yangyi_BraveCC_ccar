/*
 * key.c
 *
 *  Created on: 2025年1月15日
 *      Author: h-cc
 */
#include "key.h"

int key_mode = 0;
bool run_flag = 0;
bool protect_flag = 0;

/** 五向按键控制  **/
void keys_control(void)
{
    uint8_t key = key_scan();

    //***模式选择
    if( key == 1) {key_mode++;} //若为up
    else if( key == 2) {key_mode--;} //若为down

    if( key == 5){        //若为press，执行对应模式下的操作

      if( key_mode == 0 )       //模式0   确定起点经纬度 （10次平均值）
      { o_point_confirm ();}
      else if( key_mode == 1 )  //模式1   则存点(x,y) (10次平均值)
      { point_save (); }
      else if( key_mode == 2 )  //模式2   存进flash
      { pointxy_saveto_flash ();}
      else if( key_mode == 3 )  //模式3   从flash读取坐标
      { pointxy_read_from_flash  ();}
      else if( key_mode == 4 )  //模式4   再次确定原点 陀螺仪初始化
      {
        ref_define ();
        run_flag = 1;
        my_bmx_init ();
      }
      else if( key_mode == 5 )  //模式5
      {
        //speed_init ();     //电机
      }
      else if( key_mode == 6)   //模式6    ips显示坐标
      {show_save_point_ips (); }
      else if( key_mode == -1)   //模式-1  打开遥控
      {
          dum_start();
      }
      else if( key_mode == -2)   //模式-2
      {
          dum_close();       //关闭遥控模式

      }
      else if( key_mode == -3 )   //模式-3  无线串口发送地图（将存的点发送）
      { VOFAwireless_send_map (); }

    }else if( key == 3)   //   PD 调节
    {
        if( key_mode == 1) PID_steer.Kp -= 0.1;
        if( key_mode == 2) PID_steer.Kd -= 0.1;
        if( key_mode == 3) distance_range  -= 0.05;
        if( key_mode == 0) servo_steer_duty  -= 10;
//        if( key_mode == 0) speed_pwm  -= 25;    //speed_pwm

    }else if( key == 4){
        if( key_mode == 1) PID_steer.Kp += 0.1;
        if( key_mode == 2) PID_steer.Kd += 0.1;
        if( key_mode == 3) distance_range  += 0.05;
        if( key_mode == 0) servo_steer_duty  += 10;
//        if( key_mode == 0) speed_pwm  += 25;
    }
}

/** 五向按键初始化  **/
/**   HCC    **/
void keys_init (void)
{
    gpio_init(Key_UP, GPI, 1, GPO_PUSH_PULL);
    gpio_init(Key_DOWN, GPI, 1, GPO_PUSH_PULL);
    gpio_init(Key_LEFT, GPI, 1, GPO_PUSH_PULL);
    gpio_init(Key_RIGHT, GPI, 1, GPO_PUSH_PULL);
    gpio_init(Key_PRESS, GPI, 1, GPO_PUSH_PULL);
}


/** 五向按键扫描  **/
uint8_t key_scan(void)
{
    uint8_t Key_Num;
    Key_Num = 0;
    if(gpio_get_level(Key_UP)==0)
    {
        system_delay_ms(20);
        if(gpio_get_level(Key_UP)==0){Key_Num=1;}    //up
        system_delay_ms(20);
        while(!gpio_get_level(Key_UP));
    }
    else if(gpio_get_level(Key_DOWN)==0)
    {
        system_delay_ms(20);
        if(gpio_get_level(Key_DOWN)==0){Key_Num=2;}  //down
        system_delay_ms(20);
        while(!gpio_get_level(Key_DOWN));
    }
    else if(gpio_get_level(Key_LEFT)==0)
    {
        system_delay_ms(20);
        if(gpio_get_level(Key_LEFT)==0){Key_Num=3;}   //LEFT
        system_delay_ms(20);
        while(!gpio_get_level(Key_LEFT));
    }
    else if(gpio_get_level(Key_RIGHT)==0)
    {
        system_delay_ms(20);
        if(gpio_get_level(Key_RIGHT)==0){Key_Num=4;}   //RIGHT
        system_delay_ms(20);
        while(!gpio_get_level(Key_RIGHT));
    }
    else if(gpio_get_level(Key_PRESS)==0)
    {
        system_delay_ms(20);
        if(gpio_get_level(Key_PRESS)==0){Key_Num=5;}   //PRESS
        system_delay_ms(20);
        while(!gpio_get_level(Key_PRESS));
    }
    return Key_Num;
}


//---------- 五向按键扫描
//** 用于参数/点位调整，可以连续调动
uint8_t key_scan2(void)
{
    uint8_t Key_Num;
    Key_Num = 0;
    if(gpio_get_level(Key_UP)==0)
    {
        system_delay_ms(20);
        if(gpio_get_level(Key_UP)==0){Key_Num=1;}    //up
        system_delay_ms(20);
        while(!gpio_get_level(Key_UP));
    }
    else if(gpio_get_level(Key_DOWN)==0)
    {
        system_delay_ms(20);
        if(gpio_get_level(Key_DOWN)==0){Key_Num=2;}  //down
        system_delay_ms(20);
        while(!gpio_get_level(Key_DOWN));
    }
    else if(gpio_get_level(Key_LEFT)==0)
    {
        system_delay_ms(20);
        if(gpio_get_level(Key_LEFT)==0){Key_Num=3;}   //LEFT
        system_delay_ms(25);
//        while(!gpio_get_level(Key_LEFT));
    }
    else if(gpio_get_level(Key_RIGHT)==0)
    {
        system_delay_ms(20);
        if(gpio_get_level(Key_RIGHT)==0){Key_Num=4;}   //RIGHT
        system_delay_ms(25);
//        while(!gpio_get_level(Key_RIGHT));
    }
    else if(gpio_get_level(Key_PRESS)==0)
    {
        system_delay_ms(20);
        if(gpio_get_level(Key_PRESS)==0){Key_Num=5;}   //PRESS
        system_delay_ms(20);
        while(!gpio_get_level(Key_PRESS));
    }
    return Key_Num;
}


//按键测试   测试通过    hcc
void keys_test(void)
{
    uint8_t Key_Num;
    Key_Num = key_scan ();
    if(Key_Num == 1)        {ips200_clear();ips200_show_string (0, 0, "up"); }   //up
    else if(Key_Num == 2) { ips200_clear();ips200_show_string (0, 0, "down");} //down
    else if(Key_Num == 3) { ips200_clear();ips200_show_string (0, 0, "left");} //left
    else if(Key_Num == 4) { ips200_clear();ips200_show_string (0, 0, "right");} //right
    else if(Key_Num == 5) { ips200_clear();ips200_show_string (0, 0, "press");}  //press
}

