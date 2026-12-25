/*
 * virtual_point.h
 *
 *  Created on: 2025年3月10日
 *      Author: HCC
 */

#ifndef CODE_VIRTUAL_POINT_VIRTUAL_POINT_H_
#define CODE_VIRTUAL_POINT_VIRTUAL_POINT_H_
#include "zf_common_headfile.h"
#define  VIRTUAL_TOTAL_NUM_MAX      (25)

typedef struct {    //(X,Y)转 虚拟点位 坐标信息
        int16   virtual_point[VIRTUAL_TOTAL_NUM_MAX][2];    //虚拟点位 的 坐标  [0]:X  [1]:Y
        uint8   number;     //存入点的总数   区别TOTAL_NUM_MAX
}Virtual_Point_Struct ;


extern Virtual_Point_Struct virtual_point;
extern int8 virtual_point_flag;   //当前点的标志位

void virtual_point_show(void);
void pointXY_to_virtual(void);

void virtual_point_show_1(void);
void pointXY_to_virtual_1(void);

void virtual_point_show_2(void);
void pointXY_to_virtual_2(void);

void virtual_point_show_3(void);
void pointXY_to_virtual_3(void);

void virtual_point_show_4(void);
void pointXY_to_virtual_4(void);

void virtual_point_clear(int16 flag);

#endif /* CODE_VIRTUAL_POINT_VIRTUAL_POINT_H_ */
