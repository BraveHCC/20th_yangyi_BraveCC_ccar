/*
 * site_to_xy.h
 *
 *  Created on: 2025年1月15日
 *      Author: h-cc
 */

#ifndef CODE_TRACKING_SITE_TO_XY_H_
#define CODE_TRACKING_SITE_TO_XY_H_
#include "zf_common_headfile.h"

#define TOTAL_NUM_MAX     (25)

typedef struct {    //GPS转(X,Y)点位信息
   double point_XY[TOTAL_NUM_MAX][2] ;   //存储(X,Y)坐标
//加减速标志位 0：normal   1：slow down  2：speed up  3：掉头  4：摄像头标志  5.锥桶部分  6.坡道 7.颠簸
   int8   point_type[TOTAL_NUM_MAX];
   uint8  number;     //存入点的总数   区别TOTAL_NUM_MAX
} Point_Struct;

extern Point_Struct Point;
extern Point_Struct Point_1;
extern Point_Struct Point_2;
extern Point_Struct Point_3;
extern Point_Struct Point_GuanDao;

extern double point_la_lo[TOTAL_NUM_MAX][2];  //存经纬度坐标
extern double gps_x,gps_y;   //实时坐标
extern double ref_lat , ref_lon;  //起始点经纬

void gpsToXY_save(void);
void gpsToXY(void);
void o_point_confirm(void);

void point_save(void);
void point_save_1(void);
void point_save_2(void);
void point_save_3(void);
void point_save_4(void);

void point_attay_clear(void);
void ref_define(void);


#endif /* CODE_TRACKING_SITE_TO_XY_H_ */
