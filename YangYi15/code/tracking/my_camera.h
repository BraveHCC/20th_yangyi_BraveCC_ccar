/*
 * my_camera.h
 *
 *  Created on: 2025年2月23日
 *      Author: HCC
 */

#ifndef CODE_TRACKING_MY_CAMERA_H_
#define CODE_TRACKING_MY_CAMERA_H_
#include "zf_common_headfile.h"

#define IMAGE_W1    188
#define IMAGE_H1    120
//种子生长实现
#define SEED_SEARCH_ROW     70
#define FIND_SEED_RANGE     25

extern bool camera_flag;        //图像循迹标志位
extern uint16 expose_time;
extern uint8 thres;

extern int switch_flag;
extern uint16 camera_steer_duty;
extern uint8 image_dealed_show[120][188];
extern uint8 image_dealed[IMAGE_H1][IMAGE_W1];
//---------------图像拉伸参数
extern uint8 cdf_min_percent;
extern uint8 cdf_max_percent;
//---------------图像拉伸参数
//---------------图像搜线
extern uint8 line_num[4];
extern uint8 line_x[4][2];
extern uint8 target_x;
extern uint8 target_y;
//---------------图像搜线
/*------------------------------写于7.9早上2：00------------------------------------------------------------------------------*/
#define __ssat(value, bits) ((value) < 0 ? 0 : ((value) >= (1<<bits)) ? ((1<<bits)-1) : (value))
#define ROWS            120
#define COLS            188
#define GRAY_LEVELS     256
#define PERCENT_MIN     2        // 下限百分比
#define PERCENT_MAX     98       // 上限百分比
void contrast_stretch_show(const uint8_t input[ROWS][COLS], uint8_t output[ROWS][COLS]);    //菜单显示使用
void contrast_stretch(void);
void blacken_border(int border_width);
void erzhihua_thres(void);

void camera_tracking(void);
void camera_tracking_seed(void);
#endif /* CODE_TRACKING_MY_CAMERA_H_ */
