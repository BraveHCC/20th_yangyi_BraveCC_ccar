/*
 * my_flash.c
 *
 *  Created on: 2025年1月15日
 *      Author: h-cc
 */
#include <my_flash.h>

/*  读取所有参数
 *  2025.4.17
 *              */
void all_flash_read(void)
{
    pointxy_read_from_flash();          //读取 点位 信息
    Parameter_Read_From_Flash();        //读取 参数 信息
    camera_ReadFrom_flash();            //读取 图像 信息 && 设置 曝光时间
//    mt9v03x_set_exposure_time(expose_time);//设置 曝光时间
}

void pointxy_read_from_flash(void)
{
    flash_buffer_clear ();       // 清空缓冲区
    flash_read_page_to_buffer (SECTION , POINT_PAGE_XY );    // 将数据 从 flash 读取到缓冲区

    Point.number = flash_union_buffer[0].uint8_type;
    for(int i = 0; i < Point.number ; i++)       //读flash->X
        Point.point_XY [i][0] = flash_union_buffer [i + 1].float_type;

    for(int i = 0; i < Point.number ; i++)      //读flash->Y
        Point.point_XY [i][1] = flash_union_buffer [i + 1 + Point.number ].float_type ;

    for(int i = 0; i < Point.number ; i++){         //存标志位->缓冲区
        Point.point_type[i] = flash_union_buffer [i + 1 + 2*Point.number].int8_type;
    }

    flash_buffer_clear ();       // 清空缓冲区
//    flash_read_page_to_buffer (SECTION , POINT_PAGE_TYPE );    // 将数据（点的类型标志位）从 flash 读取到缓冲区
//    for(int i = 0; i < Point.number ; i++)       //读flash->X
//        Point.point_type [i] = flash_union_buffer [i].int8_type;
    //这部分清屏显示，不用理解
    ips200_clear();
    ips200_show_string (0, 200, "flash read sucess");
    system_delay_ms (300);
    ips200_clear ();
}

/**  7.14改,  科目一     **/
void pointxy_read_from_flash_1(void)
{
    flash_buffer_clear ();       // 清空缓冲区
    flash_read_page_to_buffer (SECTION , POINT_PAGE_XY_1 );    // 将数据 从 flash 读取到缓冲区

    Point_1.number = flash_union_buffer[0].uint8_type;
    for(int i = 0; i < Point_1.number ; i++)       //读flash->X
        Point_1.point_XY [i][0] = flash_union_buffer [i + 1].float_type;

    for(int i = 0; i < Point_1.number ; i++)      //读flash->Y
        Point_1.point_XY [i][1] = flash_union_buffer [i + 1 + Point_1.number ].float_type ;

    for(int i = 0; i < Point_1.number ; i++){         //存标志位->缓冲区
        Point_1.point_type[i] = flash_union_buffer [i + 1 + 2*Point_1.number].int8_type;
    }
    flash_buffer_clear ();       // 清空缓冲区
//    flash_read_page_to_buffer (SECTION , POINT_PAGE_TYPE );    // 将数据（点的类型标志位）从 flash 读取到缓冲区
//    for(int i = 0; i < Point.number ; i++)       //读flash->X
//        Point.point_type [i] = flash_union_buffer [i].int8_type;
    //这部分清屏显示，不用理解
    ips200_clear();
    ips200_show_string (0, 200, "flash read sucess");
    system_delay_ms (300);
    ips200_clear ();
}


/**  注意：  7.14改,  科目二     **/
void pointxy_read_from_flash_2(void)
{
    flash_buffer_clear ();       // 清空缓冲区
    flash_read_page_to_buffer (SECTION , POINT_PAGE_XY_2 );    // 将数据 从 flash 读取到缓冲区

    Point_2.number = flash_union_buffer[0].uint8_type;
    for(int i = 0; i < Point_2.number ; i++)       //读flash->X
        Point_2.point_XY [i][0] = flash_union_buffer [i + 1].float_type;

    for(int i = 0; i < Point_2.number ; i++)      //读flash->Y
        Point_2.point_XY [i][1] = flash_union_buffer [i + 1 + Point_2.number ].float_type ;

    for(int i = 0; i < Point_2.number ; i++){         //存标志位->缓冲区
        Point_2.point_type[i] = flash_union_buffer [i + 1 + 2*Point_2.number].int8_type;
    }
    flash_buffer_clear ();       // 清空缓冲区
//    flash_read_page_to_buffer (SECTION , POINT_PAGE_TYPE );    // 将数据（点的类型标志位）从 flash 读取到缓冲区
//    for(int i = 0; i < Point.number ; i++)       //读flash->X
//        Point.point_type [i] = flash_union_buffer [i].int8_type;
    //这部分清屏显示，不用理解
    ips200_clear();
    ips200_show_string (0, 200, "flash read sucess");
    system_delay_ms (300);
    ips200_clear ();
}


/**  注意：  7.14改,  科目三     **/
void pointxy_read_from_flash_3(void)
{
    flash_buffer_clear ();       // 清空缓冲区
    flash_read_page_to_buffer (SECTION , POINT_PAGE_XY_3 );    // 将数据 从 flash 读取到缓冲区

    Point_3.number = flash_union_buffer[0].uint8_type;
    for(int i = 0; i < Point_3.number ; i++)       //读flash->X
        Point_3.point_XY [i][0] = flash_union_buffer [i + 1].float_type;

    for(int i = 0; i < Point_3.number ; i++)      //读flash->Y
        Point_3.point_XY [i][1] = flash_union_buffer [i + 1 + Point_3.number ].float_type ;

    for(int i = 0; i < Point_3.number ; i++){         //存标志位->缓冲区
        Point_3.point_type[i] = flash_union_buffer [i + 1 + 2*Point_3.number].int8_type;
    }
    flash_buffer_clear ();       // 清空缓冲区
//    flash_read_page_to_buffer (SECTION , POINT_PAGE_TYPE );    // 将数据（点的类型标志位）从 flash 读取到缓冲区
//    for(int i = 0; i < Point.number ; i++)       //读flash->X
//        Point.point_type [i] = flash_union_buffer [i].int8_type;
    //这部分清屏显示，不用理解
    ips200_clear();
    ips200_show_string (0, 200, "flash read sucess");
    system_delay_ms (300);
    ips200_clear ();
}


/**  注意：  7.14改,  科目二 惯导     **/
void pointxy_read_from_flash_4(void)
{
    flash_buffer_clear ();       // 清空缓冲区
    flash_read_page_to_buffer (SECTION , POINT_PAGE_XY_4 );    // 将数据 从 flash 读取到缓冲区

    Point_GuanDao.number = flash_union_buffer[0].uint8_type;
    for(int i = 0; i < Point_GuanDao.number ; i++)       //读flash->X
        Point_GuanDao.point_XY [i][0] = flash_union_buffer [i + 1].float_type;

    for(int i = 0; i < Point_GuanDao.number ; i++)      //读flash->Y
        Point_GuanDao.point_XY [i][1] = flash_union_buffer [i + 1 + Point_GuanDao.number ].float_type ;

    for(int i = 0; i < Point_GuanDao.number ; i++){         //存标志位->缓冲区
        Point_GuanDao.point_type[i] = flash_union_buffer [i + 1 + 2*Point_GuanDao.number].int8_type;
    }
    flash_buffer_clear ();       // 清空缓冲区
//    flash_read_page_to_buffer (SECTION , POINT_PAGE_TYPE );    // 将数据（点的类型标志位）从 flash 读取到缓冲区
//    for(int i = 0; i < Point.number ; i++)       //读flash->X
//        Point.point_type [i] = flash_union_buffer [i].int8_type;
    //这部分清屏显示，不用理解
    ips200_clear();
    ips200_show_string (0, 200, "flash read sucess");
    system_delay_ms (300);
    ips200_clear ();
}


/**  坐标信息 存入FLASH     **/

void pointxy_saveto_flash (void)
{
//*****存点的 坐标
    flash_buffer_clear ();       // 清空缓冲区

    flash_union_buffer [0].uint8_type =  Point.number ;     //存点的数量 -> 缓冲区
    for(int i = 0; i < Point.number;i++)                //存X->缓冲区
        flash_union_buffer [i + 1].float_type = Point.point_XY[i][0];
    for(int i = 0; i < Point.number;i++)                //存Y->缓冲区
        flash_union_buffer [i + 1 + Point.number ].float_type = Point.point_XY [i][1];

    for(int i = 0; i < Point.number ; i++){         //存标志位->缓冲区
        flash_union_buffer [i + 1 + 2*Point.number].int8_type = Point.point_type[i];
    }

    //缓冲区->flash
    if(flash_check (SECTION , POINT_PAGE_XY ))         // 判断是否有数据
        flash_erase_page (SECTION, POINT_PAGE_XY );   // 擦除这一页

    flash_write_page_from_buffer (SECTION, POINT_PAGE_XY);   //写入flash

    flash_buffer_clear ();   //清空缓冲区
//    for(int i = 0; i < Point.number ; i++){         //存标志位->缓冲区
//        flash_union_buffer [i].int8_type = Point.point_type[i];
//    }
//    if(flash_check (SECTION, POINT_PAGE_TYPE ))         // 判断是否有数据
//        flash_erase_page (SECTION, POINT_PAGE_TYPE );   // 擦除这一页
//    flash_write_page_from_buffer  (SECTION , POINT_PAGE_TYPE );   //把点的类型标志位存入flash

    //这部分清屏显示，不用理解
    ips200_clear();
    ips200_show_string (0, 200, "flash down sucess" );
    system_delay_ms (400);
    ips200_clear ();
}


//**----------科目一
void pointxy_saveto_flash_1 (void)
{
//*****存点的 坐标
    flash_buffer_clear ();       // 清空缓冲区

    flash_union_buffer [0].uint8_type =  Point_1.number ;     //存点的数量 -> 缓冲区
    for(int i = 0; i < Point_1.number;i++)                //存X->缓冲区
        flash_union_buffer [i + 1].float_type = Point_1.point_XY[i][0];
    for(int i = 0; i < Point_1.number;i++)                //存Y->缓冲区
        flash_union_buffer [i + 1 + Point_1.number ].float_type = Point_1.point_XY [i][1];

    for(int i = 0; i < Point_1.number ; i++){         //存标志位->缓冲区
        flash_union_buffer [i + 1 + 2*Point_1.number].int8_type = Point_1.point_type[i];
    }

    //缓冲区->flash
    if(flash_check (SECTION , POINT_PAGE_XY_1 ))         // 判断是否有数据
        flash_erase_page (SECTION, POINT_PAGE_XY_1 );   // 擦除这一页

    flash_write_page_from_buffer (SECTION, POINT_PAGE_XY_1);   //写入flash

    flash_buffer_clear ();   //清空缓冲区
//    for(int i = 0; i < Point.number ; i++){         //存标志位->缓冲区
//        flash_union_buffer [i].int8_type = Point.point_type[i];
//    }
//    if(flash_check (SECTION, POINT_PAGE_TYPE ))         // 判断是否有数据
//        flash_erase_page (SECTION, POINT_PAGE_TYPE );   // 擦除这一页
//    flash_write_page_from_buffer  (SECTION , POINT_PAGE_TYPE );   //把点的类型标志位存入flash

    //这部分清屏显示，不用理解
    ips200_clear();
    ips200_show_string (0, 200, "flash down sucess" );
    system_delay_ms (400);
    ips200_clear ();
}


//**----------------科目二
void pointxy_saveto_flash_2 (void)
{
//*****存点的 坐标
    flash_buffer_clear ();       // 清空缓冲区

    flash_union_buffer [0].uint8_type =  Point_2.number ;     //存点的数量 -> 缓冲区
    for(int i = 0; i < Point_2.number;i++)                //存X->缓冲区
        flash_union_buffer [i + 1].float_type = Point_2.point_XY[i][0];
    for(int i = 0; i < Point_2.number;i++)                //存Y->缓冲区
        flash_union_buffer [i + 1 + Point_2.number ].float_type = Point_2.point_XY [i][1];

    for(int i = 0; i < Point_2.number ; i++){         //存标志位->缓冲区
        flash_union_buffer [i + 1 + 2*Point_2.number].int8_type = Point_2.point_type[i];
    }

    //缓冲区->flash
    if(flash_check (SECTION , POINT_PAGE_XY_2 ))         // 判断是否有数据
        flash_erase_page (SECTION, POINT_PAGE_XY_2 );   // 擦除这一页

    flash_write_page_from_buffer (SECTION, POINT_PAGE_XY_2);   //写入flash

    flash_buffer_clear ();   //清空缓冲区
//    for(int i = 0; i < Point.number ; i++){         //存标志位->缓冲区
//        flash_union_buffer [i].int8_type = Point.point_type[i];
//    }
//    if(flash_check (SECTION, POINT_PAGE_TYPE ))         // 判断是否有数据
//        flash_erase_page (SECTION, POINT_PAGE_TYPE );   // 擦除这一页
//    flash_write_page_from_buffer  (SECTION , POINT_PAGE_TYPE );   //把点的类型标志位存入flash

    //这部分清屏显示，不用理解
    ips200_clear();
    ips200_show_string (0, 200, "flash down sucess" );
    system_delay_ms (400);
    ips200_clear ();
}


//**----------------------科目三
void pointxy_saveto_flash_3 (void)
{
//*****存点的 坐标
    flash_buffer_clear ();       // 清空缓冲区

    flash_union_buffer [0].uint8_type =  Point_3.number ;     //存点的数量 -> 缓冲区
    for(int i = 0; i < Point_3.number;i++)                //存X->缓冲区
        flash_union_buffer [i + 1].float_type = Point_3.point_XY[i][0];
    for(int i = 0; i < Point_3.number;i++)                //存Y->缓冲区
        flash_union_buffer [i + 1 + Point_3.number ].float_type = Point_3.point_XY [i][1];

    for(int i = 0; i < Point_3.number ; i++){         //存标志位->缓冲区
        flash_union_buffer [i + 1 + 2*Point_3.number].int8_type = Point_3.point_type[i];
    }

    //缓冲区->flash
    if(flash_check (SECTION , POINT_PAGE_XY_3 ))         // 判断是否有数据
        flash_erase_page (SECTION, POINT_PAGE_XY_3 );   // 擦除这一页

    flash_write_page_from_buffer (SECTION, POINT_PAGE_XY_3);   //写入flash

    flash_buffer_clear ();   //清空缓冲区
//    for(int i = 0; i < Point.number ; i++){         //存标志位->缓冲区
//        flash_union_buffer [i].int8_type = Point.point_type[i];
//    }
//    if(flash_check (SECTION, POINT_PAGE_TYPE ))         // 判断是否有数据
//        flash_erase_page (SECTION, POINT_PAGE_TYPE );   // 擦除这一页
//    flash_write_page_from_buffer  (SECTION , POINT_PAGE_TYPE );   //把点的类型标志位存入flash

    //这部分清屏显示，不用理解
    ips200_clear();
    ips200_show_string (0, 200, "flash down sucess" );
    system_delay_ms (400);
    ips200_clear ();
}


//**------------------科目二   惯导
void pointxy_saveto_flash_4 (void)
{
//*****存点的 坐标
    flash_buffer_clear ();       // 清空缓冲区

    flash_union_buffer [0].uint8_type =  Point_GuanDao.number ;     //存点的数量 -> 缓冲区
    for(int i = 0; i < Point_GuanDao.number;i++)                //存X->缓冲区
        flash_union_buffer [i + 1].float_type = Point_GuanDao.point_XY[i][0];
    for(int i = 0; i < Point_GuanDao.number;i++)                //存Y->缓冲区
        flash_union_buffer [i + 1 + Point_GuanDao.number ].float_type = Point_GuanDao.point_XY [i][1];

    for(int i = 0; i < Point_GuanDao.number ; i++){         //存标志位->缓冲区
        flash_union_buffer [i + 1 + 2*Point_GuanDao.number].int8_type = Point_GuanDao.point_type[i];
    }

    //缓冲区->flash
    if(flash_check (SECTION , POINT_PAGE_XY_4 ))         // 判断是否有数据
        flash_erase_page (SECTION, POINT_PAGE_XY_4 );   // 擦除这一页

    flash_write_page_from_buffer (SECTION, POINT_PAGE_XY_4);   //写入flash

    flash_buffer_clear ();   //清空缓冲区
//    for(int i = 0; i < Point.number ; i++){         //存标志位->缓冲区
//        flash_union_buffer [i].int8_type = Point.point_type[i];
//    }
//    if(flash_check (SECTION, POINT_PAGE_TYPE ))         // 判断是否有数据
//        flash_erase_page (SECTION, POINT_PAGE_TYPE );   // 擦除这一页
//    flash_write_page_from_buffer  (SECTION , POINT_PAGE_TYPE );   //把点的类型标志位存入flash

    //这部分清屏显示，不用理解
    ips200_clear();
    ips200_show_string (0, 200, "flash down sucess" );
    system_delay_ms (400);
    ips200_clear ();
}


/****** 跑车参数存入Flash *******/
/**   HCC  2025.2.21  **/
/**  注意：             **/
void Parameter_To_Flash(void)
{
    //数据->缓冲区
    flash_buffer_clear ();       // 清空缓冲区
    flash_union_buffer [0].float_type = PID_steer.Kp;
    flash_union_buffer [1].float_type = PID_steer.Ki;
    flash_union_buffer [2].float_type = PID_steer.Kd;
    flash_union_buffer [3].int16_type = goal_speed;
    flash_union_buffer [4].float_type = distance_range;
    flash_union_buffer [5].uint32_type = high_speed;
    flash_union_buffer [6].uint32_type = low_speed;
    flash_union_buffer [7].uint32_type = normal_speed;
    flash_union_buffer [8].float_type = Stanley_k;
    flash_union_buffer [9].float_type = bmx_reset;

    //缓冲区->flash
    if(flash_check (SECTION , POINT_PAGE_PARAMETER ))            // 判断是否有数据
        flash_erase_page (SECTION, POINT_PAGE_PARAMETER );       // 擦除这一页
    flash_write_page_from_buffer (SECTION, POINT_PAGE_PARAMETER);   //写入flash

    ips200_clear();
    ips200_show_string (0, 200, "flash down sucess" );
    system_delay_ms (400);
    ips200_clear ();
}

/****** 跑车参数从Flash读出 *******/
/**   HCC  2025.2.21  **/
/**  注意：             **/
void Parameter_Read_From_Flash(void)
{
    flash_buffer_clear ();       // 清空缓冲区
    flash_read_page_to_buffer (SECTION , POINT_PAGE_PARAMETER );    // 从 flash -> 缓冲区
    //从缓冲区读出  Stanley_k
    PID_steer.Kp   = flash_union_buffer [0].float_type;
    PID_steer.Ki   = flash_union_buffer [1].float_type;
    PID_steer.Kd   = flash_union_buffer [2].float_type;
    goal_speed     = flash_union_buffer [3].int16_type;
    distance_range = flash_union_buffer [4].float_type;
    high_speed     = flash_union_buffer [5].uint32_type;
    low_speed      = flash_union_buffer [6].uint32_type;
    normal_speed   = flash_union_buffer [7].uint32_type;
    Stanley_k      = flash_union_buffer [8].float_type;
    bmx_reset      = flash_union_buffer [9].float_type;

    ips200_clear();
    ips200_show_string (0, 200, "flash read sucess");
    system_delay_ms (400);
    ips200_clear ();
}

/*   摄像头参数存入Flash
 *       2025.4.11
 *                          */
void camera_To_flash(void)
{
    flash_buffer_clear ();       // 清空缓冲区
//    uint8 thres_upper = 200;
//    uint8 thres_lower = 80;  uint16 expose_time = 5;
    // -> 缓冲区
    flash_union_buffer [0].uint8_type = cdf_min_percent;
    flash_union_buffer [1].uint8_type = cdf_max_percent;
    flash_union_buffer [2].uint16_type = expose_time;
    flash_union_buffer [3].uint8_type = thres;

    if(flash_check (SECTION , CAMERA_PAGE ))            // 判断是否有数据
        flash_erase_page (SECTION, CAMERA_PAGE );       // 擦除这一页
    flash_write_page_from_buffer (SECTION, CAMERA_PAGE);   //写入flash

    ips200_clear();
    ips200_show_string (0, 200, "flash down sucess" );
    system_delay_ms (400);
    ips200_clear ();
}

/*   摄像头参数从Flash读出
 *       2025.4.11
 *   同时重新设置曝光时间    */
void camera_ReadFrom_flash(void)
{
    flash_buffer_clear ();       // 清空缓冲区
    flash_read_page_to_buffer (SECTION , CAMERA_PAGE );    // 从 flash -> 缓冲区
/*--------从缓冲区读出---------*/
    cdf_min_percent = flash_union_buffer [0].uint8_type;
    cdf_max_percent = flash_union_buffer [1].uint8_type;
    expose_time = flash_union_buffer [2].uint16_type;
    thres = flash_union_buffer [3].uint8_type;
    ips200_clear();
    ips200_show_string (0, 200, "flash Read sucess");
    system_delay_ms (400);
    ips200_clear ();
}





