/*
 * my_flash.h
 *
 *  Created on: 2025年1月15日
 *      Author: h-cc
 */
#include "zf_common_headfile.h"

#ifndef CODE_SAVE_MY_FLASH_H_
#define CODE_SAVE_MY_FLASH_H_

#define SECTION         (0)    //存储数据用的扇区  无实际作用
#define POINT_PAGE_XY            (0)    //存储  点  坐标 用的页码，倒数第一个页码
//#define POINT_PAGE_TYPE          (2)    //该页码存点的类型标志位
#define POINT_PAGE_XY_1          (1)    //存储图像参数    科目一     页码
#define POINT_PAGE_XY_2          (2)    //存储图像参数    科目二     页码
#define POINT_PAGE_XY_3          (3)    //存储图像参数    科目三     页码
#define POINT_PAGE_XY_4          (4)    //存储图像参数    科目二惯导  页码

#define POINT_PAGE_PARAMETER     (5)    //该页码存储跑车  普通       参数
#define CAMERA_PAGE              (6)    //存储图像参数

void all_flash_read(void);

void pointxy_read_from_flash(void);
void pointxy_read_from_flash_1(void);
void pointxy_read_from_flash_2(void);
void pointxy_read_from_flash_3(void);
void pointxy_read_from_flash_4(void);

void pointxy_saveto_flash (void);
void pointxy_saveto_flash_1 (void);
void pointxy_saveto_flash_2 (void);
void pointxy_saveto_flash_3 (void);
void pointxy_saveto_flash_4 (void);


void Parameter_To_Flash(void);
void Parameter_Read_From_Flash(void);
void camera_To_flash(void);
void camera_ReadFrom_flash(void);

void pointxy_read_from_flash_1(void);

#endif /* CODE_SAVE_MY_FLASH_H_ */
