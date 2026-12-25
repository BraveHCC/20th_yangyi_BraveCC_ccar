/*
 * my_camera.c
 *
 *  Created on: 2025年2月23日
 *      Author: HCC
 */
#include "my_camera.h"
bool camera_flag = 0;       //图像控制标志位
uint16 expose_time = 10;
uint8 thres = 15;

uint8 image_dealed_show[120][188];
uint8 image_dealed[IMAGE_H1][IMAGE_W1];
//------------------图像拉伸参数
uint8 cdf_min_percent = 70;
uint8 cdf_max_percent = 98;
//------------------图像拉伸参数

//------------------控制参数
uint16 camera_steer_duty = 4430;    //旧车
int switch_flag = 0;
//------------------控制参数
//---------------图像搜线
//uint8 line_num[4] = {0};
//uint8 line_x[4][2] = {{0}};
//---------------图像搜线

/**
 * @brief 图像控制函数
 * @param input   void
 * @param output  void
 *  后面考虑分 左中右 给不同的计算方法
 */
#define SEARCH_ROW_1    10  //起始循迹找远处白线
#define SEARCH_ROW_2    15
#define SEARCH_ROW_3    20

#define SEARCH_ROW_4    60
#define SEARCH_ROW_5    70
#define SEARCH_ROW_6    80
void camera_tracking(void){
//**-------------------------------------图像处理部分
    contrast_stretch(); //拉伸
    blacken_border(5);  //黑框
//**-------------------------------------图像处理部分

//**-------------------------------------方案一：从左往右搜线
    uint16 x_sum1 = 0,x_sum2 = 0,x_sum3 = 0;   //x坐标总和
    uint8  x_num1 = 0,x_num2 = 0,x_num3 = 0;   //x坐标总数量
    uint8 start_cols = 5,end_cols = 183;

    if(switch_flag == -1)   //判断是否裁剪
    {
        start_cols = 70;end_cols = 120;

        for(uint8 i = start_cols;i<end_cols;i++){    //遍历  黑框内
            if((image_dealed[SEARCH_ROW_4][i]>thres&&image_dealed[SEARCH_ROW_4][i-2]>thres&&image_dealed[SEARCH_ROW_4][i+2]>thres)  //第一行
                    ||(image_dealed[SEARCH_ROW_4][i]>thres&&image_dealed[SEARCH_ROW_4][i+2]>thres&&image_dealed[SEARCH_ROW_4][i+3]>thres)
                    ||(image_dealed[SEARCH_ROW_4][i]>thres&&image_dealed[SEARCH_ROW_4][i-2]>thres&&image_dealed[SEARCH_ROW_4][i-3]>thres)
            ){
                x_sum1 += i;
                x_num1 ++;
            }
            if((image_dealed[SEARCH_ROW_5][i]>thres&&image_dealed[SEARCH_ROW_5][i-2]>thres&&image_dealed[SEARCH_ROW_5][i+2]>thres)  //第二行
                    ||(image_dealed[SEARCH_ROW_5][i]>thres&&image_dealed[SEARCH_ROW_5][i+2]>thres&&image_dealed[SEARCH_ROW_5][i+3]>thres)
                    ||(image_dealed[SEARCH_ROW_5][i]>thres&&image_dealed[SEARCH_ROW_5][i-2]>thres&&image_dealed[SEARCH_ROW_5][i-3]>thres)
            ){
                x_sum2 += i;
                x_num2 ++;
            }
            if((image_dealed[SEARCH_ROW_6][i]>thres&&image_dealed[SEARCH_ROW_6][i-2]>thres&&image_dealed[SEARCH_ROW_6][i+2]>thres)  //第三行
                    ||(image_dealed[SEARCH_ROW_6][i]>thres&&image_dealed[SEARCH_ROW_6][i+2]>thres&&image_dealed[SEARCH_ROW_6][i+3]>thres)
                    ||(image_dealed[SEARCH_ROW_6][i]>thres&&image_dealed[SEARCH_ROW_6][i-2]>thres&&image_dealed[SEARCH_ROW_6][i-3]>thres)
            ){
                x_sum3 += i;
                x_num3 ++;
            }
        }
    }else{
        for(uint8 i = start_cols;i<end_cols;i++){    //遍历  黑框内
            if((image_dealed[SEARCH_ROW_1][i]>thres&&image_dealed[SEARCH_ROW_1][i-2]>thres&&image_dealed[SEARCH_ROW_1][i+2]>thres)  //第一行
                    ||(image_dealed[SEARCH_ROW_1][i]>thres&&image_dealed[SEARCH_ROW_1][i+2]>thres&&image_dealed[SEARCH_ROW_1][i+3]>thres)
                    ||(image_dealed[SEARCH_ROW_1][i]>thres&&image_dealed[SEARCH_ROW_1][i-2]>thres&&image_dealed[SEARCH_ROW_1][i-3]>thres)
            ){
                x_sum1 += i;
                x_num1 ++;
            }
            if((image_dealed[SEARCH_ROW_2][i]>thres&&image_dealed[SEARCH_ROW_2][i-2]>thres&&image_dealed[SEARCH_ROW_2][i+2]>thres)  //第二行
                    ||(image_dealed[SEARCH_ROW_2][i]>thres&&image_dealed[SEARCH_ROW_2][i+2]>thres&&image_dealed[SEARCH_ROW_2][i+3]>thres)
                    ||(image_dealed[SEARCH_ROW_2][i]>thres&&image_dealed[SEARCH_ROW_2][i-2]>thres&&image_dealed[SEARCH_ROW_2][i-3]>thres)
            ){
                x_sum2 += i;
                x_num2 ++;
            }
            if((image_dealed[SEARCH_ROW_3][i]>thres&&image_dealed[SEARCH_ROW_3][i-2]>thres&&image_dealed[SEARCH_ROW_3][i+2]>thres)  //第三行
                    ||(image_dealed[SEARCH_ROW_3][i]>thres&&image_dealed[SEARCH_ROW_3][i+2]>thres&&image_dealed[SEARCH_ROW_3][i+3]>thres)
                    ||(image_dealed[SEARCH_ROW_3][i]>thres&&image_dealed[SEARCH_ROW_3][i-2]>thres&&image_dealed[SEARCH_ROW_3][i-3]>thres)
            ){
                x_sum3 += i;
                x_num3 ++;
            }
        }
    }
//**--------------误差计算部分
    float x1 = (x_num1<30&&x_num1>5)?((float)x_sum1/(float)x_num1):94.0f;     //第一个预瞄点
    float x2 = (x_num2<35&&x_num2>5)?((float)x_sum2/(float)x_num2):94.0f;     //第二个预瞄点
    float x3 = (x_num3<40&&x_num3>5)?((float)x_sum3/(float)x_num3):94.0f;     //第三个预瞄点
    float x = 94.0f;

    if(x1>70&&x1<120&&x2>70&&x2<120&&x3>70&&x3<120)         //三个都在图像中间部分
        x = x1*0.2f+x2*0.3f+x3*0.5f;
    else if((x1<70||x1>120)&&x2>70&&x2<120&&x3>70&&x3<120)  //一个在两侧
        x = x1*0.0f+x2*0.4f+x3*0.6f;
    else if(x1>70&&x1<120&&(x2<70||x2>120)&&x3>70&&x3<120)
        x = x1*0.3f+x2*0.0f+x3*0.7f;
    else if(x1>70&&x1<120&&x2>70&&x2<120&&(x3<70||x3>120))
        x = x1*0.4f+x2*0.6f+x3*0.0f;
    else if((x1<70||x1>120)&&(x2<70||x2>120)&&(x3<70||x3>120))  //三个都在两侧
        x = x1*0.1f+x2*0.1f+x3*0.8f;
    else    //两个在两侧
        x = x3;
//**--------------误差计算部分
//**-------------------------------------方案一：从左往右搜线

//**-------------------------------------方案二：从中间往两边搜线
//    uint16 x_sum = 0;
//    uint8  x_num = 0;
//    bool left_flag = 0;
//    bool right_flag = 0;
//    for(int i = 0;i<30;i++){   //遍历
//        if(image_dealed[60][94+i] > thres && image_dealed[60][94+i-2] > thres && image_dealed[60][94+i+2] > thres){
//            x_sum += 94+i;
//            x_num ++;
//        }
//        if(image_dealed[60][94-i] > thres && image_dealed[60][94-i-2] > thres && image_dealed[60][94-i+2] > thres){
//            x_sum += 94-i;
//            x_num ++;
//        }
//        if(image_dealed[60][94-i] > thres && image_dealed[60][94-i-2] < thres) left_flag = 1;   //左跳变点
//        if(image_dealed[60][94+i] > thres && image_dealed[60][94+i+2] < thres) right_flag = 1;  //右跳变点
//        if(left_flag && right_flag) break;      //找到左右跳变点
//    }
//
//    float x = (float)x_sum/(float)x_num;
//**-------------------------------------方案二：从中间往两边搜线

//**----------------控制部分        4430
    static float last_x_error = 0;
    float x_error = 94.0f - x;     //计算偏差
    float dx = x_error - last_x_error;

    if(fast_abs(x_error)>5)
        camera_steer_duty = (uint16)(servo_mid_value + x_error*10.0f + dx*3.0f);

    last_x_error = x_error;

    if(x_error < 15 && switch_flag >= 0)            switch_flag++;
    else if (x_error >= 15 && switch_flag >= 0)     switch_flag = 0;
    if(switch_flag > 10)                            switch_flag = -1;   //开始裁剪

    //测试    显示
    ips200_show_float(0,260,x,3,1);
    ips200_show_float(50,260,x_error,3,1);
    ips200_show_int(0,280,camera_steer_duty,4);
    ips200_show_int(120,280,image_dealed[60][94],4);

    ips200_show_int(40,280,cdf_min_percent,2);
    ips200_show_int(80,280,thres,3);

}



uint8 line_num[4] = {0};
uint8 line_x[4][2] = {{0}};
uint8 target_x = 94;
uint8 target_y = 80;
void camera_tracking_seed(void){
    memset(line_x, 0, sizeof(line_x));
    memset(line_num, 0, sizeof(line_num));  // 清空历史
//**-------------------------------------图像处理部分
//    contrast_stretch(); //拉伸
    erzhihua_thres();
    blacken_border(5);  //黑框
//**-------------------------------------图像处理部分
    static bool find_flag = 0;
//    uint8 find_num = 0;
    if(find_flag){    //已经找到种子
        uint8 left_x = target_x,right_x = target_x;
        if(image_dealed[SEED_SEARCH_ROW][target_x] >= thres){   //如果种子处仍然为白色像素
            bool  left_found = 0,right_found = 0;
            for(uint8 i = 1;i < FIND_SEED_RANGE;i++){      //朝种子左右生长
                if((right_found == 0) && (target_x+i < 183) && (image_dealed[SEED_SEARCH_ROW][target_x+i] >= thres)){
                    right_x = target_x + i;     //向右搜白色像素
                    if(image_dealed[SEED_SEARCH_ROW][target_x+i+1] < thres) right_found = 1;    //找到右边界
                }
                if((left_found == 0) && (target_x-i > 5  ) && image_dealed[SEED_SEARCH_ROW][target_x-i] >= thres){
                    left_x = target_x - i;
                    if(image_dealed[SEED_SEARCH_ROW][target_x-i-1] < thres) left_found = 1;    //找到左边界
                }
                if(left_found&&right_found) break;  //找到左右边界，提前结束循环
            }
            target_x = (right_x + left_x)>>1;

        }else{      //如果种子处不再是白色像素
            bool  left_found = 0,right_found = 0;
            for(uint8 i = 1;i < FIND_SEED_RANGE;i++){
                if((target_x+i < 175) && (image_dealed[SEED_SEARCH_ROW][target_x+i] >= thres)) {right_found = 1;right_x = target_x+i+5;}    //固定的，有待考究
                if((target_x-i > 10 ) && (image_dealed[SEED_SEARCH_ROW][target_x-i] >= thres)) {left_found  = 1; left_x = target_x-i-5;}
                if(right_found||left_found) break;
            }
            if(right_found)        target_x = right_x;
            else if(left_found)    target_x = left_x;
        }
    }else{                  //还未找到种子



        //****************************************************************************
        for(uint8 j = SEED_SEARCH_ROW; j > 20; j -= 2){ //从下往上
            uint8 line_index1 = 0;    //线段的个数

            for(uint8 i = 7;i<181;i++){    //遍历  黑框内
                if((image_dealed[j][i]>=thres
                        &&image_dealed[j][i-1]<thres
                        &&image_dealed[j][i-2]<thres
                        &&image_dealed[j][i+1]>=thres
                        &&image_dealed[j][i+2]>=thres)){

                    uint8 num = 0;
                    line_x[line_index1][0] = i;         //线段左边界
                    while(image_dealed[j][i] >= thres && i < 180){ num++;   i++;    }

                    line_x[line_index1][1] = i;
                    if(num > 10 && num < 60){   //选取指定线段长度
                        line_num[line_index1] = num;    //线段右边界
                        line_index1++;
                    }

                }
                if(line_index1 > 3)break;   //数量超出数组
            }
            //找出最长线段
            if(line_index1 > 0){
                uint8 max_index = 0;
                uint8 max_val = line_num[0];
                if(line_index1 != 0){
                    for(uint8 i = 1;i < line_index1;i++){
                        if( line_num[i] > max_val){
                            max_val = line_num[i];
                            max_index = i;
                        }
                    }
                }
                target_x = (line_x[max_index][0] + line_x[max_index][1])>>1;     //计算引导线中点x坐标，得到种子
                if( target_x!=94 && find_flag == 0)  {find_flag = 1; }             //得到种子后标志位置1

                // 改进的多行验证
                if(find_flag == 1){
                    bool valid_seed = true;
                    for(int k=1; k<=3; k++) {
                        if(j-k >= 20) { // 检查上方3行
                            uint8 check_x = target_x;
                            // 允许±5像素偏移
                            if(image_dealed[j-k][check_x] < thres) {
                                valid_seed = false;
                                break;
                            }
                        }
                    }
                    if(!valid_seed) {
                        find_flag = 0;
                        target_x = 94;
                    }
                }

//                if(find_flag == 1&&image_dealed[j-1][target_x] < thres&& image_dealed[j-2][target_x] < thres) {find_flag = 0;target_x = 94;}  //多行验证
            }else{
                target_x = 94;  // 重置到中心
                // 保持 find_flag=0 下次继续搜索
            }

            //-------------------------------------------注释
            if(find_flag == 1){
                target_y = j;
                break;
            //-------------------------------------------

            }
        }

        //*****************************************************************


   }
//**----------------控制部分        4430
    static float last_x_error = 0;
    target_x = LIMIT(target_x,8,180);
    float x_error = 94.0f - (float)target_x;     //计算偏差
    float dx = x_error - last_x_error;

    if(fast_abs(x_error)>2 )
        camera_steer_duty = servo_mid_value + (uint16)(x_error*10.0f+ dx*3.0f);

    last_x_error = x_error;

//    //测试    显示  find_flag
//    ips200_show_int(0,260,target_x,3);
//    ips200_show_float(50,260,x_error,3,1);
//    ips200_show_float(100,260,camera_steer_duty,4,1);
//    ips200_show_int(0,280,image_dealed[60][94],3);
//    ips200_show_int(40,280,cdf_min_percent,2);
//    ips200_show_int(80,280,thres,3);
//    ips200_draw_point(target_x,SEED_SEARCH_ROW,RGB565_RED);    //显示种子
//    ips200_draw_point(target_x+1,SEED_SEARCH_ROW+1,RGB565_RED);
//    ips200_draw_point(target_x-1,SEED_SEARCH_ROW-1,RGB565_RED);
//    ips200_draw_point(target_x+1,SEED_SEARCH_ROW-1,RGB565_RED);
//    ips200_draw_point(target_x-1,SEED_SEARCH_ROW+1,RGB565_RED);

}


/**
 * @brief 对 120×188 单通道灰度图像做 2%–98% 累积分布界限拉伸
 * @param input   原始图像像素，二维数组 [ROWS][COLS]
 * @param output  输出图像缓冲，大小同 input
 */
//第一版本，chat给出  测试用时5~6ms
//void contrast_stretch_2to98(const uint8_t input[ROWS][COLS], uint8_t output[ROWS][COLS]) {
//    const uint32_t total_pixels = (uint32_t)ROWS * COLS;
//    uint16_t hist[GRAY_LEVELS] = {0};
//    uint32_t cdf = 0;
//
//    const uint8_t *in_ptr = &input[0][0];
//    for (uint32_t i = 0; i < total_pixels; i++) {
//        hist[in_ptr[i]]++;
//    }
//
//    uint32_t thresh_min = (total_pixels * PERCENT_MIN + 50) / 100;
//    uint32_t thresh_max = (total_pixels * PERCENT_MAX + 50) / 100;
//
//    uint8_t data_min = 0;
//    cdf = hist[0];
//    while (data_min < GRAY_LEVELS - 1 && cdf < thresh_min) {
//        data_min++;
//        cdf += hist[data_min];
//    }
//
//    uint8_t data_max = data_min;
//    while (data_max < GRAY_LEVELS - 1 && cdf < thresh_max) {
//        data_max++;
//        cdf += hist[data_max];
//    }
//
//    if (data_max <= data_min) {
//        const uint8_t *in = &input[0][0];
//        uint8_t *out = &output[0][0];
//        for (uint32_t i = 0; i < total_pixels; i++) {
//            out[i] = in[i];
//        }
//        return;
//    }
//
//    uint32_t scale = ((uint32_t)255 << 16) / (data_max - data_min);
//    const uint8_t *src = &input[0][0];
//    uint8_t *dst = &output[0][0];
//
//    for (uint32_t i = 0; i < total_pixels; i++) {
//        uint8_t v = src[i];
//        if (v <= data_min) {
//            dst[i] = 0;
//        } else if (v >= data_max) {
//            dst[i] = 255;
//        } else {
//            dst[i] = (uint8_t)(((uint32_t)(v - data_min) * scale) >> 16);
//        }
//    }
//}
//第二版本，google给出   测试用时：5ms
//void contrast_stretch_2to98(const uint8_t input[ROWS][COLS], uint8_t output[ROWS][COLS]) {
//
//    // ----------------------------------------------------------------------
//    // 步骤 1: 计算图像的灰度直方图
//    // ----------------------------------------------------------------------
//    const uint32_t total_pixels = (uint32_t)ROWS * COLS;
//    uint16_t hist[GRAY_LEVELS] = {0}; // 初始化直方图数组为0
//
//    // 使用 restrict 关键字告知编译器输入和输出内存不重叠，有助于优化
//    const uint8_t *restrict in_ptr = &input[0][0];
//    for (uint32_t i = 0; i < total_pixels; i++) {
//        hist[in_ptr[i]]++;
//    }
//
//    // ----------------------------------------------------------------------
//    // 步骤 2: 计算 2% 和 98% 阈值对应的像素点数量
//    // 加上50再除以100是为了实现四舍五入，避免整数除法截断误差
//    // ----------------------------------------------------------------------
//    const uint32_t thresh_min = (total_pixels * PERCENT_MIN + 50) / 100;
//    const uint32_t thresh_max = (total_pixels * PERCENT_MAX + 50) / 100;
//
//    // ----------------------------------------------------------------------
//    // 步骤 3: 查找 data_min 和 data_max
//    // data_min: 累积像素数首次超过 thresh_min 时的灰度值
//    // data_max: 累积像素数首次超过 thresh_max 时的灰度值
//    // ----------------------------------------------------------------------
//    uint8_t data_min = 0;
//    uint32_t cdf = hist[0]; // cdf: 累积分布函数 (Cumulative Distribution Function)
//    while (data_min < GRAY_LEVELS - 1 && cdf < thresh_min) {
//        data_min++;
//        cdf += hist[data_min];
//    }
//
//    uint8_t data_max = data_min;
//    while (data_max < GRAY_LEVELS - 1 && cdf < thresh_max) {
//        data_max++;
//        cdf += hist[data_max];
//    }
//
//    // ----------------------------------------------------------------------
//    // 步骤 4: 处理边缘情况并生成查找表 (LUT)
//    // ----------------------------------------------------------------------
//    // 如果图像几乎是纯色 (data_max <= data_min)，直接复制图像并返回
//    // 使用 memcpy 通常比手写循环更高效，因为它由编译器高度优化
//    if (data_max <= data_min) {
//        memcpy(output, input, total_pixels * sizeof(uint8_t));
//        return;
//    }
//
//    // ⭐ 优化核心：创建并填充查找表 (LUT) ⭐
//    uint8_t lut[GRAY_LEVELS];
//
//    // 预计算缩放因子。使用定点数技巧(左移16位)来提高精度和效率，避免浮点运算。
//    const uint32_t scale = ((uint32_t)(GRAY_LEVELS - 1) << 16) / (data_max - data_min);
//
//    for (int i = 0; i < GRAY_LEVELS; i++) {
//        if (i <= data_min) {
//            lut[i] = 0;
//        } else if (i >= data_max) {
//            lut[i] = 255;
//        } else {
//            // 预先计算好所有可能的输入值对应的输出值
//            lut[i] = (uint8_t)(((uint32_t)(i - data_min) * scale) >> 16);
//        }
//    }
//
//    // ----------------------------------------------------------------------
//    // 步骤 5: 使用 LUT 高效映射整张图像
//    // ----------------------------------------------------------------------
//    uint8_t *restrict out_ptr = &output[0][0];
//    for (uint32_t i = 0; i < total_pixels; i++) {
//        // 运算最重的循环现在简化为一次内存访问，效率极高
//        out_ptr[i] = lut[in_ptr[i]];
//    }
//}


//第三版本，deep给出   测试用时4ms  最优
void contrast_stretch_show(const uint8_t input[ROWS][COLS], uint8_t output[ROWS][COLS])     //图像显示使用
{
    const uint32_t total_pixels = (uint32_t)ROWS * COLS;
    uint16_t hist[GRAY_LEVELS] = {0};

    // 1. 直方图构建优化（4路循环展开+寄存器缓存）
    const uint8_t *in_ptr = (const uint8_t*)input;
    uint32_t block_count = total_pixels >> 2;  // 除以4
    uint32_t remain = total_pixels & 0x3;      // 模4

    // 主块处理（每次处理4像素）
    while (block_count--) {
        uint8_t v0 = *in_ptr++;
        uint8_t v1 = *in_ptr++;
        uint8_t v2 = *in_ptr++;
        uint8_t v3 = *in_ptr++;

        hist[v0]++;
        hist[v1]++;
        hist[v2]++;
        hist[v3]++;
    }

    // 剩余像素处理
    while (remain--) {
        hist[*in_ptr++]++;
    }

    // 2. 阈值计算优化（避免整数除法）
    uint32_t thresh_min = (total_pixels * cdf_min_percent + 50) / 100;
    uint32_t thresh_max = (total_pixels * cdf_max_percent + 50) / 100;

    // 3. 查找min/max优化（单次遍历）
    uint8_t data_min = 0;
    uint32_t cdf = hist[0];

    // 查找最小值点
    while (data_min < GRAY_LEVELS - 1 && cdf < thresh_min) {
        data_min++;
        cdf += hist[data_min];
    }

    // 查找最大值点（复用当前CDF）
    uint8_t data_max = data_min;
    while (data_max < GRAY_LEVELS - 1 && cdf < thresh_max) {
        data_max++;
        cdf += hist[data_max];
    }

    // 4. 特殊情况处理（使用memcpy加速）
    if (data_max <= data_min) {
        memcpy(output, input, total_pixels);
        return;
    }

    // 5. 缩放计算优化（避免除法+预计算）
    uint32_t range = data_max - data_min;
    uint32_t scale;

    // 除法优化：使用倒数乘法
    if (range > 1) {
        // 计算 (255 << 16) / range 的等价形式
        scale = (uint32_t)(65535UL * 255UL / range);
    } else {
        scale = 255UL << 16;  // 避免除零
    }

    // 6. 像素处理优化（4路展开+无分支计算）
    const uint8_t *src = (const uint8_t*)input;
    uint8_t *dst = (uint8_t*)output;
    block_count = total_pixels >> 2;
    remain = total_pixels & 0x3;

    // 主处理块（每次4像素）
    while (block_count--) {
        // 读取4个像素
        uint8_t v0 = src[0];
        uint8_t v1 = src[1];
        uint8_t v2 = src[2];
        uint8_t v3 = src[3];
        src += 4;

        // 无分支计算像素0
        int32_t offset0 = (int32_t)(v0 - data_min);
        offset0 = (offset0 < 0) ? 0 : offset0;
        uint8_t res0 = (offset0 >= range) ? 255 : (uint8_t)((offset0 * scale) >> 16);

        // 无分支计算像素1
        int32_t offset1 = (int32_t)(v1 - data_min);
        offset1 = (offset1 < 0) ? 0 : offset1;
        uint8_t res1 = (offset1 >= range) ? 255 : (uint8_t)((offset1 * scale) >> 16);

        // 无分支计算像素2
        int32_t offset2 = (int32_t)(v2 - data_min);
        offset2 = (offset2 < 0) ? 0 : offset2;
        uint8_t res2 = (offset2 >= range) ? 255 : (uint8_t)((offset2 * scale) >> 16);

        // 无分支计算像素3
        int32_t offset3 = (int32_t)(v3 - data_min);
        offset3 = (offset3 < 0) ? 0 : offset3;
        uint8_t res3 = (offset3 >= range) ? 255 : (uint8_t)((offset3 * scale) >> 16);

        // 存储结果
        dst[0] = res0;
        dst[1] = res1;
        dst[2] = res2;
        dst[3] = res3;
        dst += 4;
    }

    // 剩余像素处理
    while (remain--) {
        int32_t offset = (int32_t)(*src++ - data_min);
        offset = (offset < 0) ? 0 : offset;
        *dst++ = (offset >= range) ? 255 : (uint8_t)((offset * scale) >> 16);
    }
}

// 裁剪区域起始坐标（根据实际需求定义）
#define CROP_START_X  ( (MT9V03X_W - IMAGE_W1) / 2 ) // 水平居中裁剪
#define CROP_START_Y  ( (MT9V03X_H - IMAGE_H1) / 2 ) // 垂直居中裁剪

void contrast_stretch(void) // 修改为无参数void型
{
    const uint32_t total_pixels = (uint32_t)IMAGE_W1 * IMAGE_H1; // 使用裁剪后的尺寸
    uint16_t hist[GRAY_LEVELS] = {0};

    // 1. 直方图构建（仅处理裁剪区域）
    for (uint32_t y = 0; y < IMAGE_H1; y++) {
        const uint8_t* row_ptr = &mt9v03x_image[CROP_START_Y + y][CROP_START_X];
        uint32_t x = 0;

        // 4路展开处理
        for (; x < IMAGE_W1 - 3; x += 4) {
            hist[row_ptr[x]]++;
            hist[row_ptr[x+1]]++;
            hist[row_ptr[x+2]]++;
            hist[row_ptr[x+3]]++;
        }

        // 剩余像素处理
        for (; x < IMAGE_W1; x++) {
            hist[row_ptr[x]]++;
        }
    }

    // 2. 阈值计算（保持不变）
    uint32_t thresh_min = (total_pixels * (uint32_t)cdf_min_percent + 50) / 100;
    uint32_t thresh_max = (total_pixels * (uint32_t)cdf_max_percent + 50) / 100;

    // 3. 查找min/max（保持不变）
    uint8_t data_min = 0;
    uint32_t cdf = hist[0];
    while (data_min < GRAY_LEVELS - 1 && cdf < thresh_min) {
        data_min++;
        cdf += hist[data_min];
    }

    uint8_t data_max = data_min;
    while (data_max < GRAY_LEVELS - 1 && cdf < thresh_max) {
        data_max++;
        cdf += hist[data_max];
    }

    // 4. 特殊情况处理（裁剪区域复制）
    if (data_max <= data_min) {
        for (uint32_t y = 0; y < IMAGE_H1; y++) {
            const uint8_t* src = &mt9v03x_image[CROP_START_Y + y][CROP_START_X];
            uint8_t* dst = &image_dealed[y][0];
            memcpy(dst, src, IMAGE_W1);
        }
        return;
    }

    // 5. 缩放计算优化（保持不变）
    uint32_t range = data_max - data_min;
    uint32_t scale = (range > 1) ? (65535UL * 255UL / range) : (255UL << 16);

    // 6. 像素处理（仅处理裁剪区域）
    for (uint32_t y = 0; y < IMAGE_H1; y++) {
        const uint8_t* src = &mt9v03x_image[CROP_START_Y + y][CROP_START_X];
        uint8_t* dst = &image_dealed[y][0];
        uint32_t x = 0;

        // 4路展开处理
        for (; x < IMAGE_W1 - 3; x += 4) {
            // 像素0
            int32_t offset0 = src[x] - data_min;
            offset0 = (offset0 < 0) ? 0 : offset0;
            dst[x] = (offset0 >= (int32_t)range) ? 255 : (scale * offset0) >> 16;

            // 像素1
            int32_t offset1 = src[x+1] - data_min;
            offset1 = (offset1 < 0) ? 0 : offset1;
            dst[x+1] = (offset1 >= (int32_t)range) ? 255 : (scale * offset1) >> 16;

            // 像素2
            int32_t offset2 = src[x+2] - data_min;
            offset2 = (offset2 < 0) ? 0 : offset2;
            dst[x+2] = (offset2 >= (int32_t)range) ? 255 : (scale * offset2) >> 16;

            // 像素3
            int32_t offset3 = src[x+3] - data_min;
            offset3 = (offset3 < 0) ? 0 : offset3;
            dst[x+3] = (offset3 >= (int32_t)range) ? 255 : (scale * offset3) >> 16;
        }

        // 剩余像素处理
        for (; x < IMAGE_W1; x++) {
            int32_t offset = src[x] - data_min;
            offset = (offset < 0) ? 0 : offset;
            dst[x] = (offset >= (int32_t)range) ? 255 : (scale * offset) >> 16;
        }
    }
}


// 高效边框刷黑函数
void blacken_border(int border_width) {
    // 有效性检查
    if (border_width <= 0) return;

    // 计算实际有效边框（防止越界）
    const int eff_border_h = (border_width > IMAGE_H1/2) ? IMAGE_H1/2 : border_width;
    const int eff_border_w = (border_width > IMAGE_W1/2) ? IMAGE_W1/2 : border_width;

    // 使用指针操作提高效率
    uint8_t *img_ptr = (uint8_t *)image_dealed;
    const int row_size = IMAGE_W1;

    // 1. 处理上边框（连续内存块）
    memset(img_ptr, 0, eff_border_h * row_size);

    // 2. 处理下边框（连续内存块）
    uint8_t *bottom_start = img_ptr + (IMAGE_H1 - eff_border_h) * row_size;
    memset(bottom_start, 0, eff_border_h * row_size);

    // 3. 处理左右边框（逐行操作）
    // 计算中间区域的行范围
    const int mid_start = eff_border_h;
    const int mid_end = IMAGE_H1 - eff_border_h;

    // 使用指针操作避免二维索引计算
    uint8_t *row_ptr = img_ptr + mid_start * row_size;

    // 优化循环：减少乘法计算
    for (int y = mid_start; y < mid_end; y++) {
        // 左边界
        memset(row_ptr, 0, eff_border_w);

        // 右边界
        memset(row_ptr + IMAGE_W1 - eff_border_w, 0, eff_border_w);

        // 移动到下一行
        row_ptr += row_size;
    }
}


void erzhihua_thres(void){
//    for(uint8 j = SEED_SEARCH_ROW; j > 20; j -= 5)
    for(uint8 i = SEED_SEARCH_ROW;i > 20;i--){
        for(uint8 j = 6;j < 182;j++){//
            image_dealed[i][j] = (mt9v03x_image[i][j]>thres&&mt9v03x_image[i-1][j]>thres&&mt9v03x_image[i+1][j]>thres&&mt9v03x_image[i][j-1]>thres&&mt9v03x_image[i][j+1]>thres)?255:0;
        }
    }
}

