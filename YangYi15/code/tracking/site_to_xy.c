/*
 * site_to_xy.c
 *
 *  Created on: 2025年1月15日
 *      Author: h-cc
 */
#include "site_to_xy.h"

#define CONSTANTS_RADIUS_OF_EARTH (6371000.0f)//单位m
#define EARTH_RADIUS 6371000 // 地球半径，单位为米

Point_Struct Point = {
        .number = 0,
        .point_XY = {{0}},
        .point_type = {0}
};
Point_Struct Point_1 = {
        .number = 0,
        .point_XY = {{0}},
        .point_type = {0}
};
Point_Struct Point_2 = {
        .number = 0,
        .point_XY = {{0}},
        .point_type = {0}
};
Point_Struct Point_3 = {
        .number = 0,
        .point_XY = {{0}},
        .point_type = {0}
};

double point_la_lo[TOTAL_NUM_MAX][2];    //存储经纬度坐标
double gps_x = 0;                    //实时坐标
double gps_y = 0;                    //实时坐标
double ref_lat = 0;
double ref_lon = 0;

/**  转换坐标并存储进数组: point_XY[total_number][2]  **/
/**     2025.1.15  **/
/**  注意：             **/
void gpsToXY_save(void)
{
        double origin_latitude = ref_lat; // 原点纬度
        double origin_longitude = ref_lon; // 原点经度

        double delta_latitude = point_la_lo[ Point.number][0] - origin_latitude;  //***convertToRadians转换为弧度
        delta_latitude = Deg2Rad(delta_latitude);
        double delta_longitude = point_la_lo[ Point.number][1] - origin_longitude;//***差值
        delta_longitude = Deg2Rad(delta_longitude);
        //x坐标--->point_XY[point_number][0]
        Point.point_XY[ Point.number][0] = CONSTANTS_RADIUS_OF_EARTH * delta_longitude * func_cos(Deg2Rad(point_la_lo[ Point.number][0]));
        //y坐标--->point_XY[point_number][1]
        Point.point_XY[ Point.number][1] = CONSTANTS_RADIUS_OF_EARTH * delta_latitude;
}

/**  转换坐标并存储进数组: point_XY[total_number][2]  **/
/**     2025.1.15  **/
/**  注意：             **/
void gpsToXY_save_1(void)
{
        double origin_latitude = ref_lat; // 原点纬度
        double origin_longitude = ref_lon; // 原点经度

        double delta_latitude = point_la_lo[ Point_1.number][0] - origin_latitude;  //***convertToRadians转换为弧度
        delta_latitude = Deg2Rad(delta_latitude);
        double delta_longitude = point_la_lo[ Point_1.number][1] - origin_longitude;//***差值
        delta_longitude = Deg2Rad(delta_longitude);
        //x坐标--->point_XY[point_number][0]
        Point_1.point_XY[ Point_1.number][0] = CONSTANTS_RADIUS_OF_EARTH * delta_longitude * func_cos(Deg2Rad(point_la_lo[ Point_1.number][0]));
        //y坐标--->point_XY[point_number][1]
        Point_1.point_XY[ Point_1.number][1] = CONSTANTS_RADIUS_OF_EARTH * delta_latitude;
}

/**  转换坐标并存储进数组: point_XY[total_number][2]  **/
/**     2025.1.15  **/
/**  注意：             **/
void gpsToXY_save_2(void)
{
        double origin_latitude = ref_lat; // 原点纬度
        double origin_longitude = ref_lon; // 原点经度

        double delta_latitude = point_la_lo[ Point_2.number][0] - origin_latitude;  //***convertToRadians转换为弧度
        delta_latitude = Deg2Rad(delta_latitude);
        double delta_longitude = point_la_lo[ Point_2.number][1] - origin_longitude;//***差值
        delta_longitude = Deg2Rad(delta_longitude);
        //x坐标--->point_XY[point_number][0]
        Point_2.point_XY[ Point_2.number][0] = CONSTANTS_RADIUS_OF_EARTH * delta_longitude * func_cos(Deg2Rad(point_la_lo[ Point_2.number][0]));
        //y坐标--->point_XY[point_number][1]
        Point_2.point_XY[ Point_2.number][1] = CONSTANTS_RADIUS_OF_EARTH * delta_latitude;
}


/**  转换坐标并存储进数组: point_XY[total_number][2]  **/
/**     2025.1.15  **/
/**  注意：             **/
void gpsToXY_save_3(void)
{
        double origin_latitude = ref_lat; // 原点纬度
        double origin_longitude = ref_lon; // 原点经度

        double delta_latitude = point_la_lo[ Point_3.number][0] - origin_latitude;  //***convertToRadians转换为弧度
        delta_latitude = Deg2Rad(delta_latitude);
        double delta_longitude = point_la_lo[ Point_3.number][1] - origin_longitude;//***差值
        delta_longitude = Deg2Rad(delta_longitude);
        //x坐标--->point_XY[point_number][0]
        Point_3.point_XY[ Point_3.number][0] = CONSTANTS_RADIUS_OF_EARTH * delta_longitude * func_cos(Deg2Rad(point_la_lo[ Point_3.number][0]));
        //y坐标--->point_XY[point_number][1]
        Point_3.point_XY[ Point_3.number][1] = CONSTANTS_RADIUS_OF_EARTH * delta_latitude;
}


/**  转换坐标并存储进数组: point_XY[total_number][2]  **/
/**     2025.1.15  **/
/**  注意：             **/
void gpsToXY_save_4(void)
{
        double origin_latitude = ref_lat; // 原点纬度
        double origin_longitude = ref_lon; // 原点经度

        double delta_latitude = point_la_lo[ Point_GuanDao.number][0] - origin_latitude;  //***convertToRadians转换为弧度
        delta_latitude = Deg2Rad(delta_latitude);
        double delta_longitude = point_la_lo[ Point_GuanDao.number][1] - origin_longitude;//***差值
        delta_longitude = Deg2Rad(delta_longitude);
        //x坐标--->point_XY[point_number][0]
        Point_GuanDao.point_XY[ Point_GuanDao.number][0] = CONSTANTS_RADIUS_OF_EARTH * delta_longitude * func_cos(Deg2Rad(point_la_lo[ Point_GuanDao.number][0]));
        //y坐标--->point_XY[point_number][1]
        Point_GuanDao.point_XY[ Point_GuanDao.number][1] = CONSTANTS_RADIUS_OF_EARTH * delta_latitude;
}

/**  实时转换坐标（用于实时显示坐标）  **/
/**     2025.1.15  **/
/**  注意：             **/
void gpsToXY(void)
{

    if(gnss.state){
        double origin_latitude = ref_lat; // 原点纬度
        double origin_longitude = ref_lon; // 原点经度

        double delta_latitude = gnss.latitude - origin_latitude;     //***convertToRadians转换为弧度
        delta_latitude = Deg2Rad(delta_latitude);
        double delta_longitude = gnss.longitude - origin_longitude;  //***差值
        delta_longitude = Deg2Rad(delta_longitude);

  //gps_x,gps_y是实时坐标
        gps_x = CONSTANTS_RADIUS_OF_EARTH * delta_longitude * func_cos(Deg2Rad(gnss.latitude));
        gps_y = CONSTANTS_RADIUS_OF_EARTH * delta_latitude;
    }
}

/**  确定起始点（原点）  **/
/**     2025.1.15  **/
/**  注意：             **/
void o_point_confirm(void)
{
    int time = 0;
    while(time<5){
        ref_lat += gnss.latitude;
        ref_lon += gnss.longitude;
        time++;
        system_delay_ms(120);
    }
    ref_lat /= 5;
    ref_lon /= 5;

    //这部分清屏显示，不用理解
    ips200_clear();
}

/**  再次确定起始点（出发）  **/
/**     2025.1.15  **/
/**  注意：             **/
void ref_define(void)
{
    ref_lat = 0;
    ref_lon = 0;
    int time = 0;
    while(time<10){
        ref_lat += gnss.latitude ;
        ref_lon += gnss.longitude ;
        time++;
        system_delay_ms(105);
    }
    ref_lat /= 10;
    ref_lon /= 10;
}

/**  存普通点到数组  **/
/**     2025.1.15  **/
/**  注意：             **/
void point_save(void)
{
    int time = 0;
    while(time < 5){
        point_la_lo[ Point.number][0] += gnss.latitude;
        point_la_lo[ Point.number][1] += gnss.longitude;
        time++;
        system_delay_ms(105);
    }
    point_la_lo[ Point.number][0] /= 5;
    point_la_lo[ Point.number][1] /= 5;

    gpsToXY_save();      //转换＋储存
    Point.number++;

    //这部分清屏显示，不用理解
    ips200_clear();
}


/**  存普通点到数组  **/
/**     2025.1.15  **/
/**  注意：             **/
void point_save_1(void)
{
    int time = 0;
    while(time < 5){
        point_la_lo[ Point_1.number][0] += gnss.latitude;
        point_la_lo[ Point_1.number][1] += gnss.longitude;
        time++;
        system_delay_ms(105);
    }
    point_la_lo[ Point_1.number][0] /= 5;
    point_la_lo[ Point_1.number][1] /= 5;

    gpsToXY_save_1();      //转换＋储存
    Point_1.number++;

    //这部分清屏显示，不用理解
    ips200_clear();
}


/**  存普通点到数组  **/
/**     2025.1.15  **/
/**  注意：             **/
void point_save_2(void)
{
    int time = 0;
    while(time < 5){
        point_la_lo[ Point_2.number][0] += gnss.latitude;
        point_la_lo[ Point_2.number][1] += gnss.longitude;
        time++;
        system_delay_ms(105);
    }
    point_la_lo[ Point_2.number][0] /= 5;
    point_la_lo[ Point_2.number][1] /= 5;

    gpsToXY_save_2();      //转换＋储存
    Point_2.number++;

    //这部分清屏显示，不用理解
    ips200_clear();
}


/**  存普通点到数组  **/
/**     2025.1.15  **/
/**  注意：             **/
void point_save_3(void)
{
    int time = 0;
    while(time < 5){
        point_la_lo[ Point_3.number][0] += gnss.latitude;
        point_la_lo[ Point_3.number][1] += gnss.longitude;
        time++;
        system_delay_ms(105);
    }
    point_la_lo[ Point_3.number][0] /= 5;
    point_la_lo[ Point_3.number][1] /= 5;

    gpsToXY_save_3();      //转换＋储存
    Point_3.number++;

    //这部分清屏显示，不用理解
    ips200_clear();
}


/**  存普通点到数组  **/
/**     2025.1.15  **/
/**  注意：             **/
void point_save_4(void)
{
    int time = 0;
    while(time < 5){
        point_la_lo[ Point_GuanDao.number][0] += gnss.latitude;
        point_la_lo[ Point_GuanDao.number][1] += gnss.longitude;
        time++;
        system_delay_ms(105);
    }
    point_la_lo[ Point_GuanDao.number][0] /= 5;
    point_la_lo[ Point_GuanDao.number][1] /= 5;

    gpsToXY_save_4();      //转换＋储存
    Point_GuanDao.number++;

    //这部分清屏显示，不用理解
    ips200_clear();
}

/**  清空数组  **/
/**     2025.1.15  **/
/**  注意：             **/
void point_attay_clear(void)
{

    memset(point_la_lo, 0, sizeof(point_la_lo));
    memset(Point.point_XY, 0, sizeof(Point.point_XY));
    Point.number = 0;
    ref_lat = 0;
    ref_lon = 0;

    //这部分清屏显示，不用理解
    ips200_clear();
    ips200_show_string (20, 200, "arr clear success");
    system_delay_ms(500);
    ips200_clear();
    //不用理解
}

