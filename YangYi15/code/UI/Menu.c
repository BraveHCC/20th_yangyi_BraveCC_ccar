/*
 * Menu.c
 *
 *  Created on: 2025年2月19日
 *      Author: HCC
 */
#include "Menu.h"
int place_index = 1 ;
int value_index = 0 ;
int press_index = 0 ;
int point_save_type = 0;

float bmx_reset = 0.0001650;//旧车

/* 字体模式：8*16  */
/* 该菜单为标志位菜单 取自青山佬开源*/

/***  按键获取标志位  ***/
void menu_value_select(void)
{
    uint8_t key = key_scan();
    if     (key == 1) place_index -= 1;
    else if(key == 2) place_index += 1;
    else if(key == 3) value_index -= 1;
    else if(key == 4) value_index += 1;
    else if(key == 5) press_index += 1;

}

/***  按键获取标志位  ***/
// 2025.6.7
void menu_value_select2(void)
{
    uint8_t key = key_scan2();
    if     (key == 1) place_index -= 1;
    else if(key == 2) place_index += 1;
    else if(key == 3) value_index -= 1;
    else if(key == 4) value_index += 1;
    else if(key == 5) press_index += 1;

}

/*******   菜单光标   *******/
/**   max_index: 总行数    **/
/**   start_row：起始的行  **/
void menu_cursor(int max_index,int start_index)
{
    //形成循环
    if(place_index > max_index)    //最大时
        place_index = 0;
    else if(place_index < 0)
        place_index = max_index;  //最小时
    //用于消除其余箭头，避免了经常刷新屏幕
    for (int index = 0; index <= max_index; index++) {
        if (index != place_index ) {
            ips200_show_string(0, (index+start_index) * Font_size_H, "  ");
        }
    }

    if(gnss_flag == 1){
      gnss_flag = 0;
      gnss_data_parse();     //开始解析数据
      gpsToXY();             //实时坐标转换
    }

    // 显示箭头"->"
    ips200_show_string(0, (place_index+start_index) * Font_size_H, "->");
}

/*****主菜单*****/
/** 注意，该菜单内存在循环，会影响主循环 **/
void main_menu(void)
{
    int value_number = 14;
    while(1){
    menu_value_select();

    if (place_index == 0 ){
        if(value_index >= 1){
            place_index = 0;
            value_index = 0;
            subject_flag += 1;
        }else if(value_index <= -1){
            place_index = 0;
            value_index = 0;
            subject_flag -= 1;
        }
    }else if (place_index == 1 ){        //(Point_Save)  存点
        if(value_index >= 1){
            place_index = 0;
            value_index = 0;
            menu_OneZero();
        }
    }else if (place_index == 2){        //(Virtual_point)  //虚拟点位
        if(value_index >= 1){
            value_index = 0;
            menu_OneThree();
        }
    }else if (place_index == 3){        //(Run_Parameter)   调参
        if(value_index >= 1){
            place_index = 0;
            value_index = 0;
            menu_OneOne();
        }
    }
    else if(place_index == 4){      //图像调整
        if(value_index >= 1){
            place_index = 0;
            value_index = 0;
            menu_OneFour();
        }
    }
    else if(place_index == 5){              //使能
        if(value_index >= 1)
        {
           value_index = 0;
           camera_enable += 1;
        }else if(value_index <= -1)
        {
            value_index = 0;
            camera_enable -= 1;
        }
    }
    else if(place_index == 6){      //陀螺仪矫正
        if(value_index >= 1){
            value_index = 0;
            yaw_correct();
        }
    }
    else if(place_index == 7){      //读取所有参数
        if(value_index >= 1){
            value_index = 0;
            all_flash_read();
        }
    }
    else if(place_index == 8){       //陀螺仪补偿参数调整
        if(value_index >= 1)
        {
           value_index = 0;
           bmx_reset += 0.000005;
        }else if(value_index <= -1)
        {
            value_index = 0;
            bmx_reset -= 0.000005;
        }
    }
    else if(place_index == 9){      //打开 陀螺仪 数据采集
        if(value_index >= 1){
            value_index = 0;
            BMX_flag = 1;
            ips200_clear();
        }
    }
    else if(place_index == 10){
        if(value_index >= 1)
        {
           value_index = 0;
           increment_PID_limitValue += 1;
        }else if(value_index <= -1)
        {
            value_index = 0;
            increment_PID_limitValue -= 1;
        }

    }
    else if(place_index == 11){
        if(value_index >= 1){
            place_index = 0;
            value_index = 0;
            let_go();               //发车程序
        break;
        }
    }
    else if(place_index == 12){
        if(value_index >= 1)
        {
           value_index = 0;
           dis_k_3 += 0.1;
        }else if(value_index <= -1)
        {
            value_index = 0;
            dis_k_3 -= 0.1;
        }
    }
    else if(place_index == 13){
        if(value_index >= 1)
        {
           value_index = 0;
           dis_k_QiaoDong_3 += 0.1;
        }else if(value_index <= -1)
        {
            value_index = 0;
            dis_k_QiaoDong_3 -= 0.1;
        }
    }
    else if(place_index == value_number){
        if(value_index >= 1)
        {
           value_index = 0;
           dis_k_2 += 0.1;
        }else if(value_index <= -1)
        {
            value_index = 0;
            dis_k_2 -= 0.1;
        }
    }

    menu_cursor(value_number,0);

    show_string_value_int   (0*Font_size_H, subject_flag, 2, "subject_flag:");
    ips200_show_string(20, 1*Font_size_H, "Point_Save");             //存点
    ips200_show_string(20, 2*Font_size_H, "Virtual_point");          //虚拟点位
    ips200_show_string(20, 3*Font_size_H, "Run_Parameter");          //参数

    ips200_show_string(20, 4*Font_size_H, "Camera");
    ips200_show_string(20, 5*Font_size_H, "Camera_Enable");
    ips200_show_int(150, 5*Font_size_H, camera_enable, 1);
    ips200_show_string(20, 6*Font_size_H, "bmx_correct");
    ips200_show_string(20, 7*Font_size_H, "ALL_Flash_Read");
    ips200_show_string(20, 8*Font_size_H, "bmx_reset");
    ips200_show_float(150, 8*Font_size_H, bmx_reset, 1, 6);      //陀螺仪补偿参数
    ips200_show_string(20, 9*Font_size_H, "BMX_INIT");
    ips200_show_string(20, 10*Font_size_H, "increment");
    ips200_show_float(150, 10*Font_size_H, increment_PID_limitValue, 3, 2);      //陀螺仪补偿参数
    ips200_show_string(20, 11*Font_size_H, "Go go go!");        //发车.
    ips200_show_string(20, 12*Font_size_H, "dis_k_3");
    ips200_show_float(150, 12*Font_size_H, dis_k_3, 3, 1);      //减速距离系数
    ips200_show_string(20, 13*Font_size_H, "QiaoDong_K");
    ips200_show_float(150, 13*Font_size_H, dis_k_QiaoDong_3, 3, 1);      //减速距离系数

    ips200_show_string(20, value_number*Font_size_H, "Zhuitong_k");
    ips200_show_float(150, value_number*Font_size_H, dis_k_2, 3, 1);      //减速距离系数


//    show_string_value_int   ((value_number+1)*Font_size_H, goal_number, 2, "goal_number:");
//    show_string_value_float ((value_number+2)*Font_size_H,distance,3,3,"distance:");
//    show_string_value_float ((value_number+3)*Font_size_H,yaw,3,3,"yaw:");
//    show_string_value_int   ((value_number+4)*Font_size_H, servo_steer_duty, 4, "duty:");

   }
}



/***** 菜单1.0 (Point_Save)*****/
void menu_OneZero(void)
{
    ips200_clear();
    int value_number = 8;

    if(subject_flag == 1){
        while(1)
         {
             menu_value_select();


             if(place_index == 4)       ////读取Flash   <Read_from_Flash>
             {
                 if(value_index >= 1){
                     value_index = 0;
                     pointxy_read_from_flash_1();
                 }
             }else if (place_index == 5 ){         ////存原点  <O_Save>
                 if(value_index >= 1)
                 {
                     value_index = 0;
                     o_point_confirm ();
                 }
             }
             else if(place_index == 6)       ////存点    <Save>
                 {
                 //左右更改点的类型标志位
                 if(value_index >= 1){
                     value_index = 0;
                     if(point_save_type == 8)point_save_type = 0;
                     else point_save_type += 1;
                 }
                 else if(value_index <= -1){
                     value_index = 0;
                     if(point_save_type == 0)point_save_type = 8;
                     else point_save_type -= 1;
                 }

                 if(press_index >= 1){
                     press_index = 0;
                     if(point_save_type == 0){
                         Point_1.point_type[Point_1.number] = 0;  //普通点标志位置 0 normal
                     }else if(point_save_type == 1){
                         Point_1.point_type[Point_1.number] = 1;  //减速点标志位置 1 slow
                     }else if(point_save_type == 2){
                         Point_1.point_type[Point_1.number] = 2;  //加速点标志位置 2 up
                     }else if(point_save_type == 3){
                         Point_1.point_type[Point_1.number] = 3;  //漂移转弯点
                     }else if(point_save_type == 4){
                         Point_1.point_type[Point_1.number] = 4;  //wu打开点
                     }else if(point_save_type == 5){
                         Point_1.point_type[Point_1.number] = 5;  //惯导开始点
                     }else if(point_save_type == 6){
                         Point_1.point_type[Point_1.number] = 6;  //坡道开始点
                     }else if(point_save_type == 7){
                         Point_1.point_type[Point_1.number] = 7;  //颠簸开始点
                     }else if(point_save_type == 8){
                         Point_1.point_type[Point_1.number] = 8;  //tuxiang开始点
                     }
                     point_save_1 ();       //存点
                   }
                 }
             else if(place_index == 7)       ////存入Flash   <Point_Flash>
             {
                 if(value_index >= 1){
                     value_index = 0;
                     pointxy_saveto_flash_1 ();
                 }
             } else if(place_index == value_number)   ////返回上一页
             {
                 if(value_index >= 1){
                     ips200_clear();
                     value_index = 0;
                     place_index = 0;
                     break;
                 }
                 }

             menu_cursor(value_number,0);

             ips200_show_string(35, 0*Font_size_H, "<OneZero(Point_Save)>");

             ips200_show_string(20, 1*Font_size_H, "la");
             ips200_show_float (60, 1*Font_size_H, gnss.latitude, 3, 6);
             ips200_show_string(146, 1*Font_size_H, "X");
             ips200_show_float (176, 1*Font_size_H, gps_x, 3, 3);

             ips200_show_string(20, 2*Font_size_H, "lo");
             ips200_show_float (60, 2*Font_size_H, gnss.longitude, 3, 6);
             ips200_show_string(146, 2*Font_size_H, "Y");
             ips200_show_float (176, 2*Font_size_H, gps_y, 3, 3);

             show_string_value_int(3*Font_size_H, Point_1.number, 3, "Point_num");
             ips200_show_string(20, 4*Font_size_H, "Read_from_Flash");
             ips200_show_string(20, 5*Font_size_H, "O_Save");
             ips200_show_int(150, 5*Font_size_H, gnss.satellite_used,3);

             if(point_save_type == 0){
                 ips200_show_string(120, 6*Font_size_H, " Normal  ");
             }else if(point_save_type == 1){
                 ips200_show_string(120, 6*Font_size_H, " Low     ");
             }else if(point_save_type == 2){
                 ips200_show_string(120, 6*Font_size_H, " High    ");
             }else if(point_save_type == 3){
                 ips200_show_string(120, 6*Font_size_H, " DiaoTou ");
             }else if(point_save_type == 4){
                 ips200_show_string(120, 6*Font_size_H, "WU       ");
             }else if(point_save_type == 5){
                 ips200_show_string(120, 6*Font_size_H, "2zhuitong");
             }else if(point_save_type == 6){
                 ips200_show_string(120, 6*Font_size_H, "3PoDao   ");
             }else if(point_save_type == 7){
                 ips200_show_string(120, 6*Font_size_H, "3DianBo  ");
             }else if(point_save_type == 8){
                 ips200_show_string(120, 6*Font_size_H, "3Camera  ");
             }
             ips200_show_string(20, 6*Font_size_H, "Save");
             ips200_show_string(20, 7*Font_size_H, "Point_to_Flash");

             ips200_show_string(20, value_number*Font_size_H, "* Fuck *");
         }
    }
    else if(subject_flag == 2){
        while(1)
         {
             menu_value_select();


             if(place_index == 4)       ////读取Flash   <Read_from_Flash>
             {
                 if(value_index >= 1){
                     value_index = 0;
                     pointxy_read_from_flash_2();
                 }
             }else if (place_index == 5 ){         ////存原点  <O_Save>
                 if(value_index >= 1)
                 {
                     value_index = 0;
                     o_point_confirm ();
                 }
             }
             else if(place_index == 6)       ////存点    <Save>
                 {
                 //左右更改点的类型标志位
                 if(value_index >= 1){
                     value_index = 0;
                     if(point_save_type == 8)point_save_type = 0;
                     else point_save_type += 1;
                 }
                 else if(value_index <= -1){
                     value_index = 0;
                     if(point_save_type == 0)point_save_type = 8;
                     else point_save_type -= 1;
                 }

                 if(press_index >= 1){
                     press_index = 0;
                     if(point_save_type == 0){
                         Point_2.point_type[Point_2.number] = 0;  //普通点标志位置 0 normal
                     }else if(point_save_type == 1){
                         Point_2.point_type[Point_2.number] = 1;  //减速点标志位置 1 slow
                     }else if(point_save_type == 2){
                         Point_2.point_type[Point_2.number] = 2;  //加速点标志位置 2 up
                     }else if(point_save_type == 3){
                         Point_2.point_type[Point_2.number] = 3;  //漂移转弯点
                     }else if(point_save_type == 4){
                         Point_2.point_type[Point_2.number] = 4;  //wu
                     }else if(point_save_type == 5){
                         Point_2.point_type[Point_2.number] = 5;  //惯导开始点
                     }else if(point_save_type == 6){
                         Point_2.point_type[Point_2.number] = 6;  //坡道开始点
                     }else if(point_save_type == 7){
                         Point_2.point_type[Point_2.number] = 7;  //颠簸开始点
                     }else if(point_save_type == 8){
                         Point_2.point_type[Point_2.number] = 8;  //tuxiang开始点
                     }
                     point_save_2 ();       //存点
                   }
                 }
             else if(place_index == 7)       ////存入Flash   <Point_Flash>
             {
                 if(value_index >= 1){
                     value_index = 0;
                     pointxy_saveto_flash_2 ();
                 }
             } else if(place_index == value_number)   ////返回上一页
             {
                 if(value_index >= 1){
                     ips200_clear();
                     value_index = 0;
                     place_index = 0;
                     break;
                 }
                 }

             menu_cursor(value_number,0);

             ips200_show_string(35, 0*Font_size_H, "<OneZero(Point_Save)>");

             ips200_show_string(20, 1*Font_size_H, "la");
             ips200_show_float (60, 1*Font_size_H, gnss.latitude, 3, 6);
             ips200_show_string(146, 1*Font_size_H, "X");
             ips200_show_float (176, 1*Font_size_H, gps_x, 3, 3);

             ips200_show_string(20, 2*Font_size_H, "lo");
             ips200_show_float (60, 2*Font_size_H, gnss.longitude, 3, 6);
             ips200_show_string(146, 2*Font_size_H, "Y");
             ips200_show_float (176, 2*Font_size_H, gps_y, 3, 3);

             show_string_value_int(3*Font_size_H, Point_2.number, 3, "Point_num");
             ips200_show_string(20, 4*Font_size_H, "Read_from_Flash");
             ips200_show_string(20, 5*Font_size_H, "O_Save");
             ips200_show_int(150, 5*Font_size_H, gnss.satellite_used,3);

             if(point_save_type == 0){
                 ips200_show_string(120, 6*Font_size_H, " Normal  ");
             }else if(point_save_type == 1){
                 ips200_show_string(120, 6*Font_size_H, " Low     ");
             }else if(point_save_type == 2){
                 ips200_show_string(120, 6*Font_size_H, " High    ");
             }else if(point_save_type == 3){
                 ips200_show_string(120, 6*Font_size_H, " DiaoTou ");
             }else if(point_save_type == 4){
                 ips200_show_string(120, 6*Font_size_H, "WU       ");
             }else if(point_save_type == 5){
                 ips200_show_string(120, 6*Font_size_H, "2zhuitong");
             }else if(point_save_type == 6){
                 ips200_show_string(120, 6*Font_size_H, "3PoDao   ");
             }else if(point_save_type == 7){
                 ips200_show_string(120, 6*Font_size_H, "3DianBo  ");
             }else if(point_save_type == 8){
                 ips200_show_string(120, 6*Font_size_H, "3Camera  ");
             }
             ips200_show_string(20, 6*Font_size_H, "Save");
             ips200_show_string(20, 7*Font_size_H, "Point_to_Flash");

             ips200_show_string(20, value_number*Font_size_H, "* Fuck *");
         }
    }
    else if(subject_flag == 3){
        while(1)
         {
             menu_value_select();


             if(place_index == 4)       ////读取Flash   <Read_from_Flash>
             {
                 if(value_index >= 1){
                     value_index = 0;
                     pointxy_read_from_flash_3();
                 }
             }else if (place_index == 5 ){         ////存原点  <O_Save>
                 if(value_index >= 1)
                 {
                     value_index = 0;
                     o_point_confirm ();
                 }
             }
             else if(place_index == 6)       ////存点    <Save>
                 {
                 //左右更改点的类型标志位
                 if(value_index >= 1){
                     value_index = 0;
                     if(point_save_type == 8)point_save_type = 0;
                     else point_save_type += 1;
                 }
                 else if(value_index <= -1){
                     value_index = 0;
                     if(point_save_type == 0)point_save_type = 8;
                     else point_save_type -= 1;
                 }

                 if(press_index >= 1){
                     press_index = 0;
                     if(point_save_type == 0){
                         Point_3.point_type[Point_3.number] = 0;  //普通点标志位置 0 normal
                     }else if(point_save_type == 1){
                         Point_3.point_type[Point_3.number] = 1;  //减速点标志位置 1 slow
                     }else if(point_save_type == 2){
                         Point_3.point_type[Point_3.number] = 2;  //加速点标志位置 2 up
                     }else if(point_save_type == 3){
                         Point_3.point_type[Point_3.number] = 3;  //漂移转弯点
                     }else if(point_save_type == 4){
                         Point_3.point_type[Point_3.number] = 4;  //暂无
                     }else if(point_save_type == 5){
                         Point_3.point_type[Point_3.number] = 5;  //惯导开始点
                     }else if(point_save_type == 6){
                         Point_3.point_type[Point_3.number] = 6;  //坡道开始点
                     }else if(point_save_type == 7){
                         Point_3.point_type[Point_3.number] = 7;  //颠簸开始点
                     }else if(point_save_type == 8){
                         Point_3.point_type[Point_3.number] = 8;  //图像开始点
                     }
                     point_save_3 ();       //存点
                   }
                 }
             else if(place_index == 7)       ////存入Flash   <Point_Flash>
             {
                 if(value_index >= 1){
                     value_index = 0;
                     pointxy_saveto_flash_3 ();
                 }
             } else if(place_index == value_number)   ////返回上一页
             {
                 if(value_index >= 1){
                     ips200_clear();
                     value_index = 0;
                     place_index = 0;
                     break;
                 }
                 }

             menu_cursor(value_number,0);

             ips200_show_string(35, 0*Font_size_H, "<OneZero(Point_Save)>");

             ips200_show_string(20, 1*Font_size_H, "la");
             ips200_show_float (60, 1*Font_size_H, gnss.latitude, 3, 6);
             ips200_show_string(146, 1*Font_size_H, "X");
             ips200_show_float (176, 1*Font_size_H, gps_x, 3, 3);

             ips200_show_string(20, 2*Font_size_H, "lo");
             ips200_show_float (60, 2*Font_size_H, gnss.longitude, 3, 6);
             ips200_show_string(146, 2*Font_size_H, "Y");
             ips200_show_float (176, 2*Font_size_H, gps_y, 3, 3);

             show_string_value_int(3*Font_size_H, Point_3.number, 3, "Point_num");
             ips200_show_string(20, 4*Font_size_H, "Read_from_Flash");
             ips200_show_string(20, 5*Font_size_H, "O_Save");
             ips200_show_int(150, 5*Font_size_H, gnss.satellite_used,3);

             if(point_save_type == 0){
                 ips200_show_string(120, 6*Font_size_H, " Normal  ");
             }else if(point_save_type == 1){
                 ips200_show_string(120, 6*Font_size_H, " Low     ");
             }else if(point_save_type == 2){
                 ips200_show_string(120, 6*Font_size_H, " High    ");
             }else if(point_save_type == 3){
                 ips200_show_string(120, 6*Font_size_H, " DiaoTou ");
             }else if(point_save_type == 4){
                 ips200_show_string(120, 6*Font_size_H, "WU       ");
             }else if(point_save_type == 5){
                 ips200_show_string(120, 6*Font_size_H, "2zhuitong");
             }else if(point_save_type == 6){
                 ips200_show_string(120, 6*Font_size_H, "3PoDao   ");
             }else if(point_save_type == 7){
                 ips200_show_string(120, 6*Font_size_H, "3DianBo  ");
             }else if(point_save_type == 8){
                 ips200_show_string(120, 6*Font_size_H, "3Camera  ");
             }
             ips200_show_string(20, 6*Font_size_H, "Save");
             ips200_show_string(20, 7*Font_size_H, "Point_to_Flash");

             ips200_show_string(20, value_number*Font_size_H, "* Fuck *");
         }
    }
    else if(subject_flag == 4){
        while(1)
         {
             menu_value_select();


             if(place_index == 4)       ////读取Flash   <Read_from_Flash>
             {
                 if(value_index >= 1){
                     value_index = 0;
                     pointxy_read_from_flash_4();
                 }
             }else if (place_index == 5 ){         ////存原点  <O_Save>
                 if(value_index >= 1)
                 {
                     value_index = 0;
                     o_point_confirm ();
                 }
             }
             else if(place_index == 6)       ////存点    <Save>
                 {
                 //左右更改点的类型标志位
                 if(value_index >= 1){
                     value_index = 0;
                     if(point_save_type == 8)point_save_type = 0;
                     else point_save_type += 1;
                 }
                 else if(value_index <= -1){
                     value_index = 0;
                     if(point_save_type == 0)point_save_type = 8;
                     else point_save_type -= 1;
                 }

                 if(press_index >= 1){
                     press_index = 0;
                     if(point_save_type == 0){
                         Point_GuanDao.point_type[Point_GuanDao.number] = 0;  //普通点标志位置 0 normal
                     }else if(point_save_type == 1){
                         Point_GuanDao.point_type[Point_GuanDao.number] = 1;  //减速点标志位置 1 slow
                     }else if(point_save_type == 2){
                         Point_GuanDao.point_type[Point_GuanDao.number] = 2;  //加速点标志位置 2 up
                     }else if(point_save_type == 3){
                         Point_GuanDao.point_type[Point_GuanDao.number] = 3;  //漂移转弯点
                     }else if(point_save_type == 4){
                         Point_GuanDao.point_type[Point_GuanDao.number] = 4;  //WU
                     }else if(point_save_type == 5){
                         Point_GuanDao.point_type[Point_GuanDao.number] = 5;  //惯导开始点
                     }else if(point_save_type == 6){
                         Point_GuanDao.point_type[Point_GuanDao.number] = 6;  //坡道开始点
                     }else if(point_save_type == 7){
                         Point_GuanDao.point_type[Point_GuanDao.number] = 7;  //颠簸开始点
                     }else if(point_save_type == 8){
                         Point_GuanDao.point_type[Point_GuanDao.number] = 8;  //tuxiang开始点
                     }
                     point_save_4 ();       //存点
                   }
                 }
             else if(place_index == 7)       ////存入Flash   <Point_Flash>
             {
                 if(value_index >= 1){
                     value_index = 0;
                     pointxy_saveto_flash_4 ();
                 }
             } else if(place_index == value_number)   ////返回上一页
             {
                 if(value_index >= 1){
                     ips200_clear();
                     value_index = 0;
                     place_index = 0;
                     break;
                 }
                 }

             menu_cursor(value_number,0);

             ips200_show_string(35, 0*Font_size_H, "<OneZero(Point_Save)>");

             ips200_show_string(20, 1*Font_size_H, "la");
             ips200_show_float (60, 1*Font_size_H, gnss.latitude, 3, 6);
             ips200_show_string(146, 1*Font_size_H, "X");
             ips200_show_float (176, 1*Font_size_H, gps_x, 3, 3);

             ips200_show_string(20, 2*Font_size_H, "lo");
             ips200_show_float (60, 2*Font_size_H, gnss.longitude, 3, 6);
             ips200_show_string(146, 2*Font_size_H, "Y");
             ips200_show_float (176, 2*Font_size_H, gps_y, 3, 3);

             show_string_value_int(3*Font_size_H, Point_GuanDao.number, 3, "Point_num");
             ips200_show_string(20, 4*Font_size_H, "Read_from_Flash");
             ips200_show_string(20, 5*Font_size_H, "O_Save");
             ips200_show_int(150, 5*Font_size_H, gnss.satellite_used,3);

             if(point_save_type == 0){
                 ips200_show_string(120, 6*Font_size_H, " Normal  ");
             }else if(point_save_type == 1){
                 ips200_show_string(120, 6*Font_size_H, " Low     ");
             }else if(point_save_type == 2){
                 ips200_show_string(120, 6*Font_size_H, " High    ");
             }else if(point_save_type == 3){
                 ips200_show_string(120, 6*Font_size_H, " DiaoTou ");
             }else if(point_save_type == 4){
                 ips200_show_string(120, 6*Font_size_H, "WU       ");
             }else if(point_save_type == 5){
                 ips200_show_string(120, 6*Font_size_H, "2zhuitong");
             }else if(point_save_type == 6){
                 ips200_show_string(120, 6*Font_size_H, "3PoDao   ");
             }else if(point_save_type == 7){
                 ips200_show_string(120, 6*Font_size_H, "3DianBo  ");
             }else if(point_save_type == 8){
                 ips200_show_string(120, 6*Font_size_H, "3Camera  ");
             }
             ips200_show_string(20, 6*Font_size_H, "Save");
             ips200_show_string(20, 7*Font_size_H, "Point_to_Flash");

             ips200_show_string(20, value_number*Font_size_H, "* Fuck *");
         }
    }else{
        while(1)
         {
             menu_value_select();


             if(place_index == 4)       ////读取Flash   <Read_from_Flash>
             {
                 if(value_index >= 1){
                     value_index = 0;
                     pointxy_read_from_flash();
                 }
             }else if (place_index == 5 ){         ////存原点  <O_Save>
                 if(value_index >= 1)
                 {
                     value_index = 0;
                     o_point_confirm ();
                 }
             }
             else if(place_index == 6)       ////存点    <Save>
                 {
                 //左右更改点的类型标志位
                 if(value_index >= 1){
                     value_index = 0;
                     if(point_save_type == 7)point_save_type = 0;
                     else point_save_type += 1;
                 }
                 else if(value_index <= -1){
                     value_index = 0;
                     if(point_save_type == 0)point_save_type = 7;
                     else point_save_type -= 1;
                 }

                 if(press_index >= 1){
                     press_index = 0;
                     if(point_save_type == 0){
                         Point.point_type[Point.number] = 0;  //普通点标志位置 0 normal
                     }else if(point_save_type == 1){
                         Point.point_type[Point.number] = 1;  //减速点标志位置 1 slow
                     }else if(point_save_type == 2){
                         Point.point_type[Point.number] = 2;  //加速点标志位置 2 up
                     }else if(point_save_type == 3){
                         Point.point_type[Point.number] = 3;  //漂移转弯点
                     }else if(point_save_type == 4){
                         Point.point_type[Point.number] = 4;  //摄像头打开点
                     }else if(point_save_type == 5){
                         Point.point_type[Point.number] = 5;  //惯导开始点
                     }else if(point_save_type == 6){
                         Point.point_type[Point.number] = 6;  //坡道开始点
                     }else if(point_save_type == 7){
                         Point.point_type[Point.number] = 7;  //颠簸开始点
                     }else if(point_save_type == 8){
                         Point.point_type[Point.number] = 8;  //颠簸开始点
                     }
                     point_save ();       //存点
                   }
                 }
             else if(place_index == 7)       ////存入Flash   <Point_Flash>
             {
                 if(value_index >= 1){
                     value_index = 0;
                     pointxy_saveto_flash ();
                 }
             } else if(place_index == value_number)   ////返回上一页
             {
                 if(value_index >= 1){
                     ips200_clear();
                     value_index = 0;
                     place_index = 0;
                     break;
                 }
                 }

             menu_cursor(value_number,0);

             ips200_show_string(35, 0*Font_size_H, "<OneZero(Point_Save)>");

             ips200_show_string(20, 1*Font_size_H, "la");
             ips200_show_float (60, 1*Font_size_H, gnss.latitude, 3, 6);
             ips200_show_string(146, 1*Font_size_H, "X");
             ips200_show_float (176, 1*Font_size_H, gps_x, 3, 3);

             ips200_show_string(20, 2*Font_size_H, "lo");
             ips200_show_float (60, 2*Font_size_H, gnss.longitude, 3, 6);
             ips200_show_string(146, 2*Font_size_H, "Y");
             ips200_show_float (176, 2*Font_size_H, gps_y, 3, 3);

             show_string_value_int(3*Font_size_H, Point.number, 3, "Point_num");
             ips200_show_string(20, 4*Font_size_H, "Read_from_Flash");
             ips200_show_string(20, 5*Font_size_H, "O_Save");
             ips200_show_int(150, 5*Font_size_H, gnss.satellite_used,3);

             if(point_save_type == 0){
                 ips200_show_string(120, 6*Font_size_H, " Normal  ");
             }else if(point_save_type == 1){
                 ips200_show_string(120, 6*Font_size_H, " Low     ");
             }else if(point_save_type == 2){
                 ips200_show_string(120, 6*Font_size_H, " High    ");
             }else if(point_save_type == 3){
                 ips200_show_string(120, 6*Font_size_H, " DiaoTou ");
             }else if(point_save_type == 4){
                 ips200_show_string(120, 6*Font_size_H, "3camera  ");
             }else if(point_save_type == 5){
                 ips200_show_string(120, 6*Font_size_H, "2zhuitong");
             }else if(point_save_type == 6){
                 ips200_show_string(120, 6*Font_size_H, "3PoDao   ");
             }else if(point_save_type == 7){
                 ips200_show_string(120, 6*Font_size_H, "3DianBo  ");
             }
             ips200_show_string(20, 6*Font_size_H, "Save");
             ips200_show_string(20, 7*Font_size_H, "Point_to_Flash");

             ips200_show_string(20, value_number*Font_size_H, "* Fuck *");
         }
    }
}

/***** 菜单1.1(Run_Parameter) *****/
void menu_OneOne(void)
{
    int value_number = 15;
    ips200_clear();
    while(1){

        menu_value_select2();

        if (place_index == 1 ){    //调Kp
           if(value_index >= 1)
           {
              value_index = 0;
              PID_steer.Kp += 0.05;
           }else if(value_index <= -1)
           {
               value_index = 0;
               PID_steer.Kp -= 0.05;
           }
        }else if(place_index == 2 ){     //Ki
            if(value_index >= 1)
            {
               value_index = 0;
               PID_steer.Ki += 0.0001;
            }else if(value_index <= -1)
            {
                value_index = 0;
                PID_steer.Ki -= 0.0001;
            }
        }else if(place_index == 3 ){     //Kd
            if(value_index >= 1)
            {
               value_index = 0;
               PID_steer.Kd += 0.05;
            }else if(value_index <= -1)
            {
                value_index = 0;
                PID_steer.Kd -= 0.05;
            }
        }
        else if(place_index == 4 ){     //high_speed
            if(value_index >= 1)
            {
                value_index = 0;
                high_speed += 100;
            }else if(value_index <= -1)
            {
                value_index = 0;
                high_speed -= 100;
            }
        }else if(place_index == 5){      //low_speed
            if(value_index >= 1)
            {
                value_index = 0;
                low_speed += 100;
            }else if(value_index <= -1)
            {
                value_index = 0;
                low_speed -= 100;
            }
        }else if(place_index == 6){      //normal_speed
            if(value_index >= 1)
            {
                value_index = 0;
                normal_speed += 100;
            }else if(value_index <= -1)
            {
                value_index = 0;
                normal_speed -= 100;
            }
        }else if(place_index == 7){   //distance_range
            if(value_index >= 1)
            {
                value_index = 0;
                distance_range += 0.05;
            }else if(value_index <= -1)
            {
                value_index = 0;
                distance_range -= 0.05;
            }
        }else if(place_index == 8){
            if(value_index >= 1)
              {
                 value_index = 0;
                 speed_ZhuiTong_L += 50;
              }else if(value_index <= -1)
              {
                 value_index = 0;
                 speed_ZhuiTong_L -= 50;
              }
        }else if(place_index == 9){
            if(value_index >= 1)
              {
                 value_index = 0;
                 speed_ZhuiTong_H += 50;
              }else if(value_index <= -1)
              {
                 value_index = 0;
                 speed_ZhuiTong_H -= 50;
              }
        }else if(place_index == 10){       //陀螺仪补偿参数调整
            if(value_index >= 1)
            {
               value_index = 0;
               bmx_reset += 0.000005;
            }else if(value_index <= -1)
            {
                value_index = 0;
                bmx_reset -= 0.000005;
            }
        }else if(place_index == 11){   //参数存入Flash
            if(value_index >= 1)
            {
                value_index = 0;
                Parameter_To_Flash();
            }
        }else if(place_index == 12){   //从Flash读取参数
            if(value_index >= 1)
            {
                value_index = 0;
                Parameter_Read_From_Flash();
            }
        }else if(place_index == 13){      //MOTOR
            if(value_index >= 1)
            {
                value_index = 0;
                PID_motor.Kp += 0.05;
            }else if(value_index <= -1)
            {
                value_index = 0;
                PID_motor.Kp -= 0.05;
            }
        }else if(place_index == 14){
            if(value_index >= 1)
            {
                value_index = 0;
                PID_motor.Ki += 0.05;
            }else if(value_index <= -1)
            {
                value_index = 0;
                PID_motor.Ki -= 0.05;
            }
        }else if(place_index == value_number){   //返回上一页
            if(value_index >= 1){
                ips200_clear();
                value_index = 0;
                place_index = 0;
                break;
            }
        }

    menu_cursor(value_number,0);

    ips200_show_string(30, 0 *Font_size_H, "<OneOne(Run_Parameter)>");
    show_string_value_float(1 *Font_size_H, PID_steer.Kp, 2,2, "Kp:");
    show_string_value_float(2 *Font_size_H, PID_steer.Ki, 3,4, "Ki:");
    show_string_value_float(3 *Font_size_H, PID_steer.Kd, 2,2, "Kd:");
    show_string_value_int(4 *Font_size_H, high_speed, 5, "high_Speed:");
    show_string_value_int(5 *Font_size_H, low_speed, 5, "low_Speed:");
    show_string_value_int(6 *Font_size_H, normal_speed, 5, "normal_speed:");
    show_string_value_float(7 *Font_size_H, distance_range, 2,3, "distance_range:");
//    show_string_value_float(8 *Font_size_H, speed_ZhuiTong, 2,3, "speed_ZhuiTong:");
    ips200_show_string(20,8 *Font_size_H,"speed_Tong_L:");
    ips200_show_int(150,8 *Font_size_H,speed_ZhuiTong_L,6);
    ips200_show_string(20,9 *Font_size_H,"speed_Tong_H:");
    ips200_show_int(150,9 *Font_size_H,speed_ZhuiTong_H,6);
    show_string_value_float(10 *Font_size_H, bmx_reset, 1,6, "bmx_reset:");
    ips200_show_string(20, 11 *Font_size_H, "Save_to_Flash");
    ips200_show_string(20, 12 *Font_size_H, "Read_From_Flash");

    ips200_show_string(0, 13*Font_size_H, "P");
    ips200_show_float(20,13*Font_size_H,PID_motor.Kp,2,3);

    ips200_show_string(30, 14*Font_size_H, "I");
    ips200_show_float(20,14*Font_size_H,PID_motor.Ki,2,3);


    ips200_show_string(20, value_number *Font_size_H, "* Fuck *");
    }
}
/***** 菜单1.2(Remote) *****/
void menu_OneTwo(void)
{
    ips200_clear();
    int value_number = 3;

    while(1){
        menu_value_select();
        if (place_index == 1 ){        //开启遥控
           if(value_index >= 1)
           {
                value_index = 0;
                dum_start();
           }
        }
        else if(place_index == 2 ){    //关闭遥控
            if(value_index >= 1)
            {
                value_index = 0;
                dum_close();
            }
        }
        else if(place_index == value_number){   //返回上一页
            if(value_index >= 1){
                ips200_clear();
                value_index = 0;
                place_index = 0;
                break;
            }
        }

        menu_cursor(value_number,0);

        ips200_show_string(50, 0*Font_size_H, "<OneTwo(Remote)>");
        show_string_value_float(1*Font_size_H, PID_steer.Kp, 2,2, "Start:");
        show_string_value_float(2*Font_size_H, PID_steer.Ki, 2,2, "Close:");
        ips200_show_string(20, 3*Font_size_H, "* Fuck *");
    }
}
/***** 菜单1.3(Virtual_point) *****/
void menu_OneThree(void)
{
    ips200_clear();
    int value_number = 3;

    if(subject_flag == 1){              //1
        while(1){
                menu_value_select2();

                if(place_index == 0){
                    if(value_index >= 1)
                    {
                        value_index = 0;
                        virtual_point_flag ++;
                        if(virtual_point_flag == virtual_point.number) virtual_point_flag = 0;
                    }else if(value_index <= -1)
                    {
                        value_index = 0;
                        virtual_point_flag --;
                        if(virtual_point_flag == -1) virtual_point_flag = virtual_point.number-1;
                    }

                }
                else if(place_index == 1){           //调x值
                    if(value_index >= 1)
                    {
                        value_index = 0;
                        virtual_point_clear(virtual_point_flag);    //消除原来的点
                        Point_1.point_XY[(virtual_point_flag)][0] += 0.015625;
                    }else if(value_index <= -1)
                    {
                        value_index = 0;
                        virtual_point_clear(virtual_point_flag);    //消除原来的点
                        Point_1.point_XY[(virtual_point_flag)][0] -= 0.015625;
                    }else if(press_index >= 1){
                        press_index = 0;
                        virtual_point_clear(virtual_point_flag);    //消除原来的点
                        Point_1.point_XY[(virtual_point_flag)][0] = -Point_1.point_XY[(virtual_point_flag)][0];
                    }
                }
                else if(place_index == 2){          //调y值
                    if(value_index >= 1)
                    {
                        value_index = 0;
                        virtual_point_clear(virtual_point_flag);    //消除原来的点
                        Point_1.point_XY[(virtual_point_flag)][1] += 0.05;//0.15625;//0.3125;
                    }else if(value_index <= -1)
                    {
                        value_index = 0;
                        virtual_point_clear(virtual_point_flag);    //消除原来的点
                        Point_1.point_XY[(virtual_point_flag)][1] -= 0.05;//0.15625;
                    }else if(press_index >= 1){
                        press_index = 0;
                        virtual_point_clear(virtual_point_flag);    //消除原来的点
                        Point_1.point_XY[(virtual_point_flag)][1] = -Point_1.point_XY[(virtual_point_flag)][1];
                    }
                }else if(place_index == value_number){
                    if(value_index >= 1){
                        ips200_clear();
                        value_index = 0;
                        place_index = 0;
                        break;
                    }
                }
                menu_cursor(value_number,0);

                virtual_point_show_1();   //虚拟点位显示
                //加减速标志位 0：normal   1：slow down  2：speed up  3：掉头  4：摄像头标志  5.锥桶部分  6.坡道
                switch(Point_1.point_type[virtual_point_flag]){
                    case 0:
                        ips200_show_string(120, 0,"normal   ");
                        break;
                    case 1:
                        ips200_show_string(120, 0,"slow down");
                        break;
                    case 2:
                        ips200_show_string(120, 0,"speed up ");
                        break;
                    case 3:
                        ips200_show_string(120, 0,"Diao Tou ");
                        break;
                    case 4:
                        ips200_show_string(120, 0,"camera   ");
                        break;
                    case 5:
                        ips200_show_string(120, 0,"zhui tong");
                        break;
                    case 6:
                        ips200_show_string(120, 0,"Po Dao   ");
                        break;
                    case 7:
                        ips200_show_string(120, 0,"Dian Bo  ");
                        break;
                    case 8:
                        ips200_show_string(120, 0,"Camera   ");
                        break;
                }
                ips200_show_string(20, value_number*Font_size_H,"fuck");
            }
        }else if(subject_flag == 2){    //2
            while(1){
                    menu_value_select2();

                    if(place_index == 0){
                        if(value_index >= 1)
                        {
                            value_index = 0;
                            virtual_point_flag ++;
                            if(virtual_point_flag == virtual_point.number) virtual_point_flag = 0;
                        }else if(value_index <= -1)
                        {
                            value_index = 0;
                            virtual_point_flag --;
                            if(virtual_point_flag == -1) virtual_point_flag = virtual_point.number-1;
                        }

                    }
                    else if(place_index == 1){           //调x值
                        if(value_index >= 1)
                        {
                            value_index = 0;
                            virtual_point_clear(virtual_point_flag);    //消除原来的点
                            Point_2.point_XY[(virtual_point_flag)][0] += 0.015625;
                        }else if(value_index <= -1)
                        {
                            value_index = 0;
                            virtual_point_clear(virtual_point_flag);    //消除原来的点
                            Point_2.point_XY[(virtual_point_flag)][0] -= 0.015625;
                        }else if(press_index >= 1){
                            press_index = 0;
                            virtual_point_clear(virtual_point_flag);    //消除原来的点
                            Point_2.point_XY[(virtual_point_flag)][0] = -Point_2.point_XY[(virtual_point_flag)][0];
                        }
                    }
                    else if(place_index == 2){          //调y值
                        if(value_index >= 1)
                        {
                            value_index = 0;
                            virtual_point_clear(virtual_point_flag);    //消除原来的点
                            Point_2.point_XY[(virtual_point_flag)][1] += 0.05;//0.15625;//0.3125;
                        }else if(value_index <= -1)
                        {
                            value_index = 0;
                            virtual_point_clear(virtual_point_flag);    //消除原来的点
                            Point_2.point_XY[(virtual_point_flag)][1] -= 0.05;//0.15625;
                        }else if(press_index >= 1){
                            press_index = 0;
                            virtual_point_clear(virtual_point_flag);    //消除原来的点
                            Point_2.point_XY[(virtual_point_flag)][1] = -Point_2.point_XY[(virtual_point_flag)][1];
                        }
                    }else if(place_index == value_number){
                        if(value_index >= 1){
                            ips200_clear();
                            value_index = 0;
                            place_index = 0;
                            break;
                        }
                    }
                    menu_cursor(value_number,0);

                    virtual_point_show_2();   //虚拟点位显示
                    //加减速标志位 0：normal   1：slow down  2：speed up  3：掉头  4：摄像头标志  5.锥桶部分  6.坡道
                    switch(Point_2.point_type[virtual_point_flag]){
                        case 0:
                            ips200_show_string(120, 0,"normal   ");
                            break;
                        case 1:
                            ips200_show_string(120, 0,"slow down");
                            break;
                        case 2:
                            ips200_show_string(120, 0,"speed up ");
                            break;
                        case 3:
                            ips200_show_string(120, 0,"Diao Tou ");
                            break;
                        case 4:
                            ips200_show_string(120, 0,"camera   ");
                            break;
                        case 5:
                            ips200_show_string(120, 0,"zhui tong");
                            break;
                        case 6:
                            ips200_show_string(120, 0,"Po Dao   ");
                            break;
                        case 7:
                            ips200_show_string(120, 0,"Dian Bo  ");
                            break;
                        case 8:
                            ips200_show_string(120, 0,"Camera   ");
                            break;
                    }
                    ips200_show_string(20, value_number*Font_size_H,"fuck");
                }

        }else if(subject_flag == 3){    //3
            while(1){
                    menu_value_select2();

                    if(place_index == 0){
                        if(value_index >= 1)
                        {
                            value_index = 0;
                            virtual_point_flag ++;
                            if(virtual_point_flag == virtual_point.number) virtual_point_flag = 0;
                        }else if(value_index <= -1)
                        {
                            value_index = 0;
                            virtual_point_flag --;
                            if(virtual_point_flag == -1) virtual_point_flag = virtual_point.number-1;
                        }

                    }
                    else if(place_index == 1){           //调x值
                        if(value_index >= 1)
                        {
                            value_index = 0;
                            virtual_point_clear(virtual_point_flag);    //消除原来的点
                            Point_3.point_XY[(virtual_point_flag)][0] += 0.015625;
                        }else if(value_index <= -1)
                        {
                            value_index = 0;
                            virtual_point_clear(virtual_point_flag);    //消除原来的点
                            Point_3.point_XY[(virtual_point_flag)][0] -= 0.015625;
                        }else if(press_index >= 1){
                            press_index = 0;
                            virtual_point_clear(virtual_point_flag);    //消除原来的点
                            Point_3.point_XY[(virtual_point_flag)][0] = -Point_3.point_XY[(virtual_point_flag)][0];
                        }
                    }
                    else if(place_index == 2){          //调y值
                        if(value_index >= 1)
                        {
                            value_index = 0;
                            virtual_point_clear(virtual_point_flag);    //消除原来的点
                            Point_3.point_XY[(virtual_point_flag)][1] += 0.05;//0.15625;//0.3125;
                        }else if(value_index <= -1)
                        {
                            value_index = 0;
                            virtual_point_clear(virtual_point_flag);    //消除原来的点
                            Point_3.point_XY[(virtual_point_flag)][1] -= 0.05;//0.15625;
                        }else if(press_index >= 1){
                            press_index = 0;
                            virtual_point_clear(virtual_point_flag);    //消除原来的点
                            Point_3.point_XY[(virtual_point_flag)][1] = -Point_3.point_XY[(virtual_point_flag)][1];
                        }
                    }else if(place_index == value_number){
                        if(value_index >= 1){
                            ips200_clear();
                            value_index = 0;
                            place_index = 0;
                            break;
                        }
                    }
                    menu_cursor(value_number,0);

                    virtual_point_show_3();   //虚拟点位显示
                    //加减速标志位 0：normal   1：slow down  2：speed up  3：掉头  4：摄像头标志  5.锥桶部分  6.坡道
                    switch(Point_3.point_type[virtual_point_flag]){
                        case 0:
                            ips200_show_string(120, 0,"normal   ");
                            break;
                        case 1:
                            ips200_show_string(120, 0,"slow down");
                            break;
                        case 2:
                            ips200_show_string(120, 0,"speed up ");
                            break;
                        case 3:
                            ips200_show_string(120, 0,"Diao Tou ");
                            break;
                        case 4:
                            ips200_show_string(120, 0,"camera   ");
                            break;
                        case 5:
                            ips200_show_string(120, 0,"zhui tong");
                            break;
                        case 6:
                            ips200_show_string(120, 0,"Po Dao   ");
                            break;
                        case 7:
                            ips200_show_string(120, 0,"Dian Bo  ");
                            break;
                        case 8:
                            ips200_show_string(120, 0,"Camera   ");
                            break;
                    }
                    ips200_show_string(20, value_number*Font_size_H,"fuck");
                }

        }else if(subject_flag == 4){    //惯导
            while(1){
                               menu_value_select2();

                               if(place_index == 0){
                                   if(value_index >= 1)
                                   {
                                       value_index = 0;
                                       virtual_point_flag ++;
                                       if(virtual_point_flag == virtual_point.number) virtual_point_flag = 0;
                                   }else if(value_index <= -1)
                                   {
                                       value_index = 0;
                                       virtual_point_flag --;
                                       if(virtual_point_flag == -1) virtual_point_flag = virtual_point.number-1;
                                   }

                               }
                               else if(place_index == 1){           //调x值
                                   if(value_index >= 1)
                                   {
                                       value_index = 0;
                                       virtual_point_clear(virtual_point_flag);    //消除原来的点
                                       Point_GuanDao.point_XY[(virtual_point_flag)][0] += 0.015625;
                                   }else if(value_index <= -1)
                                   {
                                       value_index = 0;
                                       virtual_point_clear(virtual_point_flag);    //消除原来的点
                                       Point_GuanDao.point_XY[(virtual_point_flag)][0] -= 0.015625;
                                   }else if(press_index >= 1){
                                       press_index = 0;
                                       virtual_point_clear(virtual_point_flag);    //消除原来的点
                                       Point_GuanDao.point_XY[(virtual_point_flag)][0] = -Point_GuanDao.point_XY[(virtual_point_flag)][0];
                                   }
                               }
                               else if(place_index == 2){          //调y值
                                   if(value_index >= 1)
                                   {
                                       value_index = 0;
                                       virtual_point_clear(virtual_point_flag);    //消除原来的点
                                       Point_GuanDao.point_XY[(virtual_point_flag)][1] += 0.05;//0.15625;//0.3125;
                                   }else if(value_index <= -1)
                                   {
                                       value_index = 0;
                                       virtual_point_clear(virtual_point_flag);    //消除原来的点
                                       Point_GuanDao.point_XY[(virtual_point_flag)][1] -= 0.05;//0.15625;
                                   }else if(press_index >= 1){
                                       press_index = 0;
                                       virtual_point_clear(virtual_point_flag);    //消除原来的点
                                       Point_GuanDao.point_XY[(virtual_point_flag)][1] = -Point_GuanDao.point_XY[(virtual_point_flag)][1];
                                   }
                               }else if(place_index == value_number){
                                   if(value_index >= 1){
                                       ips200_clear();
                                       value_index = 0;
                                       place_index = 0;
                                       break;
                                   }
                               }
                               menu_cursor(value_number,0);

                               virtual_point_show_4();   //虚拟点位显示
                               //加减速标志位 0：normal   1：slow down  2：speed up  3：掉头  4：摄像头标志  5.锥桶部分  6.坡道
                               switch(Point_GuanDao.point_type[virtual_point_flag]){
                                   case 0:
                                       ips200_show_string(120, 0,"normal   ");
                                       break;
                                   case 1:
                                       ips200_show_string(120, 0,"slow down");
                                       break;
                                   case 2:
                                       ips200_show_string(120, 0,"speed up ");
                                       break;
                                   case 3:
                                       ips200_show_string(120, 0,"Diao Tou ");
                                       break;
                                   case 4:
                                       ips200_show_string(120, 0,"camera   ");
                                       break;
                                   case 5:
                                       ips200_show_string(120, 0,"zhui tong");
                                       break;
                                   case 6:
                                       ips200_show_string(120, 0,"Po Dao   ");
                                       break;
                                   case 7:
                                       ips200_show_string(120, 0,"Dian Bo  ");
                                       break;
                                   case 8:
                                       ips200_show_string(120, 0,"Camera   ");
                                       break;
                               }
                               ips200_show_string(20, value_number*Font_size_H,"fuck");
                           }


        }else{                          //0
            while(1){
                    menu_value_select2();

                    if(place_index == 0){
                        if(value_index >= 1)
                        {
                            value_index = 0;
                            virtual_point_flag ++;
                            if(virtual_point_flag == virtual_point.number) virtual_point_flag = 0;
                        }else if(value_index <= -1)
                        {
                            value_index = 0;
                            virtual_point_flag --;
                            if(virtual_point_flag == -1) virtual_point_flag = virtual_point.number-1;
                        }

                    }
                    else if(place_index == 1){           //调x值
                        if(value_index >= 1)
                        {
                            value_index = 0;
                            virtual_point_clear(virtual_point_flag);    //消除原来的点
                            Point.point_XY[(virtual_point_flag)][0] += 0.015625;
                        }else if(value_index <= -1)
                        {
                            value_index = 0;
                            virtual_point_clear(virtual_point_flag);    //消除原来的点
                            Point.point_XY[(virtual_point_flag)][0] -= 0.015625;
                        }else if(press_index >= 1){
                            press_index = 0;
                            virtual_point_clear(virtual_point_flag);    //消除原来的点
                            Point.point_XY[(virtual_point_flag)][0] = -Point.point_XY[(virtual_point_flag)][0];
                        }
                    }
                    else if(place_index == 2){          //调y值
                        if(value_index >= 1)
                        {
                            value_index = 0;
                            virtual_point_clear(virtual_point_flag);    //消除原来的点
                            Point.point_XY[(virtual_point_flag)][1] += 0.05;//0.15625;//0.3125;
                        }else if(value_index <= -1)
                        {
                            value_index = 0;
                            virtual_point_clear(virtual_point_flag);    //消除原来的点
                            Point.point_XY[(virtual_point_flag)][1] -= 0.05;//0.15625;
                        }else if(press_index >= 1){
                            press_index = 0;
                            virtual_point_clear(virtual_point_flag);    //消除原来的点
                            Point.point_XY[(virtual_point_flag)][1] = -Point.point_XY[(virtual_point_flag)][1];
                        }
                    }else if(place_index == value_number){
                        if(value_index >= 1){
                            ips200_clear();
                            value_index = 0;
                            place_index = 0;
                            break;
                        }
                    }
                    menu_cursor(value_number,0);

                    virtual_point_show();
                    //加减速标志位 0：normal   1：slow down  2：speed up  3：掉头  4：摄像头标志  5.锥桶部分  6.坡道
                    switch(Point.point_type[virtual_point_flag]){
                        case 0:
                            ips200_show_string(120, 0,"normal   ");
                            break;
                        case 1:
                            ips200_show_string(120, 0,"slow down");
                            break;
                        case 2:
                            ips200_show_string(120, 0,"speed up ");
                            break;
                        case 3:
                            ips200_show_string(120, 0,"Diao Tou ");
                            break;
                        case 4:
                            ips200_show_string(120, 0,"camera   ");
                            break;
                        case 5:
                            ips200_show_string(120, 0,"zhui tong");
                            break;
                        case 6:
                            ips200_show_string(120, 0,"Po Dao   ");
                            break;
                        case 7:
                            ips200_show_string(120, 0,"Dian Bo  ");
                            break;
                        case 8:
                            ips200_show_string(120, 0,"Camera   ");
                            break;
                    }
                    ips200_show_string(20, value_number*Font_size_H,"fuck");
        }
    }
}
/***** 菜单1.4(camera) *****/
void menu_OneFour(void)
{
    ips200_clear();
    int value_number = 4;
//    mt9v03x_set_exposure_time(expose_time);
    while(1){
        menu_value_select2();
        if (place_index == 0 ){        //曝光时间调整
           if(value_index >= 1)
           {
               value_index = 0;
               expose_time += 1;
               mt9v03x_set_exposure_time(expose_time);
           }else if(value_index <= -1)
           {
               value_index = 0;
               expose_time -= 1;
               mt9v03x_set_exposure_time(expose_time);
           }
        }
//        else if(place_index == 1 ){        //图像拉伸参数
//            if(value_index >= 1)
//            {
//                value_index = 0;
//                cdf_min_percent += 1;
//            }else if(value_index <= -1)
//            {
//                value_index = 0;
//                cdf_min_percent -= 1;
//            }
//         }else if(place_index == 2 ){        //图像拉伸参数
//             if(value_index >= 1)
//             {
//                 value_index = 0;
//                 cdf_max_percent += 1;
//             }else if(value_index <= -1)
//             {
//                 value_index = 0;
//                 cdf_max_percent -= 1;
//             }
//          }
         else if(place_index == 1 ){        //阈值
              if(value_index >= 1)
              {
                  value_index = 0;
                  thres += 1;
              }else if(value_index <= -1)
              {
                  value_index = 0;
                  thres -= 1;
              }
           }else if(place_index == 2){     //相机参数flash
            if(value_index >= 1){
                value_index = 0;
                camera_To_flash();
            }
        }else if(place_index == 3){     //相机参数读取
            if(value_index >= 1){
                value_index = 0;
                camera_ReadFrom_flash();
                mt9v03x_set_exposure_time(expose_time);
            }
        }else if(place_index == value_number){
            if(value_index >= 1){
                ips200_clear();
                value_index = 0;
                place_index = 0;
                break;
            }
        }

        menu_cursor(value_number,15);
        //以下为显示部分
        if(mt9v03x_finish_flag){

            ips200_show_int(200,0 ,mt9v03x_image[25][94],3);//显示点的像素值
            ips200_show_int(200,16,mt9v03x_image[35][94],3);
            ips200_show_int(200,32,mt9v03x_image[45][94],3);
            ips200_show_int(200,48,mt9v03x_image[55][94],3);

            camera_tracking_seed();

            ips200_show_gray_image(0,0,mt9v03x_image[0], 188, 120,188, 120,0);  //原图显示
            ips200_show_gray_image(0,120,image_dealed[0], 188, 120,188, 120,0);  //二值化图

            ips200_draw_point(target_x,target_y+120,RGB565_RED);    //显示种子
            ips200_draw_point(target_x+1,target_y+1+120,RGB565_RED);
            ips200_draw_point(target_x-1,target_y-1+120,RGB565_RED);
            ips200_draw_point(target_x+1,target_y-1+120,RGB565_RED);
            ips200_draw_point(target_x-1,target_y+1+120,RGB565_RED);

            mt9v03x_finish_flag = 0;
        }


        ips200_draw_line(94,59,94,61,RGB565_RED);   //显示点的位置，所看像素的点
        ips200_draw_line(93,59,93,61,RGB565_RED);
        ips200_draw_line(95,59,95,61,RGB565_RED);

        show_string_value_int(240+0*Font_size_H, expose_time, 3, "expose_time");    //曝光时间
//        show_string_value_int(256+1*Font_size_H, cdf_min_percent, 2, "cdf_MIN");    //图像拉伸参数
//        show_string_value_int(256+2*Font_size_H, cdf_max_percent, 2, "cdf_MAX");    //图像拉伸参数
        show_string_value_int(240+1*Font_size_H, thres          , 3, "Thres  ");    //阈值
        ips200_show_string(20,240+2*Font_size_H,"Flash");
        ips200_show_string(20,240+3*Font_size_H,"Read ");
        ips200_show_string(20,240+value_number*Font_size_H,"fuck");
    }
}


/*  转弯pid
 *  暂用
 *  2025.4.23   */
void menu_OneFive(void)
{
    ips200_clear();
    int value_number = 3;
    while(1){
        menu_value_select();
        if (place_index == 0 ){
           if(value_index >= 1)
           {
             value_index = 0;
             PID_steer_turn.Kp += 0.025;
        }else if(value_index <= -1)
         {
            value_index = 0;
            PID_steer_turn.Kp -=  0.025;
           }
        }else if(place_index == 1 ){
            if(value_index >= 1)
            {
              value_index = 0;
              PID_steer_turn.Kd += 0.01;
         }else if(value_index <= -1)
          {
             value_index = 0;
             PID_steer_turn.Kd -=  0.01;
           }
        }else if(place_index == 2 ){
            if(value_index >= 1)
            {
              value_index = 0;
              PID_steer_turn.Ki += 0.00005;
         }else if(value_index <= -1)
          {
             value_index = 0;
             PID_steer_turn.Ki -=  0.00005;
           }
         }else if(place_index == value_number ){
                if(value_index >= 1){
                    ips200_clear();
                    value_index = 0;
                    place_index = 0;
                    break;
            }
        }
        menu_cursor(value_number,0);
        ips200_show_string(20,0,"KP");
        ips200_show_float(150, 0, PID_steer_turn.Kp,2,4);
        ips200_show_string(20,1*Font_size_H,"KD");
        ips200_show_float(150, 1*Font_size_H, PID_steer_turn.Kd,2,4);
        ips200_show_string(20,2*Font_size_H,"KI");
        ips200_show_float(150, 2*Font_size_H, PID_steer_turn.Ki,2,4);

        ips200_show_string(20,value_number*Font_size_H,"FUCK");
    }
}
