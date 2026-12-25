/*
 * virtual_point.c
 *
 *  Created on: 2025年3月10日
 *      Author: HCC
 *
 *  最大分辨率 320 * 240
 *  Point.point_XY
 *  15/240 = 0.0625    100/320 = 0.3125
*/
#include "virtual_point.h"

Virtual_Point_Struct virtual_point = {
        .number = 0
};

int8 virtual_point_flag = 0;   //当前点的标志位

/* (x,y)坐标转换为虚拟点位 */
/*   2025.3.10   */
void pointXY_to_virtual(void)
{
    double K_x = 0.1;           //x轴缩放系数  24m/240
    double K_y = 0.46875;       //y轴缩放系数  150m/320
    int16  offset_x = 119;      //x轴上偏移量
    int16  offset_y = 159;      //y轴上的偏移量
    for(int i = 0;i < virtual_point.number;i++)    //转换为虚拟点位坐标，并存入数组
    {
        double x = Point.point_XY[i][0] / K_x;
        double y = Point.point_XY[i][1] / K_y;
        //四舍五入转换为int16类型，并加上偏移量
        virtual_point.virtual_point[i][0] = (int16)(x >= 0 ? floor(x + 0.5) : ceil(x - 0.5)) + offset_x;
        virtual_point.virtual_point[i][1] = 319 - offset_y - (int16)(y >= 0 ? floor(y + 0.5) : ceil(y - 0.5));

        virtual_point.virtual_point[i][0] = LIMIT(virtual_point.virtual_point[i][0],0,239);
        virtual_point.virtual_point[i][1] = LIMIT(virtual_point.virtual_point[i][1],0,319);
    }
}



/* (x,y)坐标转换为虚拟点位 */
/*   2025.3.10   */
void pointXY_to_virtual_1(void)
{
    double K_x = 0.1;           //x轴缩放系数  24m/240
    double K_y = 0.46875;       //y轴缩放系数  150m/320
    int16  offset_x = 119;      //x轴上偏移量
    int16  offset_y = 159;      //y轴上的偏移量
    for(int i = 0;i < virtual_point.number;i++)    //转换为虚拟点位坐标，并存入数组
    {
        double x = Point_1.point_XY[i][0] / K_x;
        double y = Point_1.point_XY[i][1] / K_y;
        //四舍五入转换为int16类型，并加上偏移量
        virtual_point.virtual_point[i][0] = (int16)(x >= 0 ? floor(x + 0.5) : ceil(x - 0.5)) + offset_x;
        virtual_point.virtual_point[i][1] = 319 - offset_y - (int16)(y >= 0 ? floor(y + 0.5) : ceil(y - 0.5));

        virtual_point.virtual_point[i][0] = LIMIT(virtual_point.virtual_point[i][0],0,239);
        virtual_point.virtual_point[i][1] = LIMIT(virtual_point.virtual_point[i][1],0,319);
    }
}

/* (x,y)坐标转换为虚拟点位 */
/*   2025.3.10   */
void pointXY_to_virtual_2(void)
{
    double K_x = 0.1;           //x轴缩放系数  24m/240
    double K_y = 0.46875;       //y轴缩放系数  150m/320
    int16  offset_x = 119;      //x轴上偏移量
    int16  offset_y = 159;      //y轴上的偏移量
    for(int i = 0;i < virtual_point.number;i++)    //转换为虚拟点位坐标，并存入数组
    {
        double x = Point_2.point_XY[i][0] / K_x;
        double y = Point_2.point_XY[i][1] / K_y;
        //四舍五入转换为int16类型，并加上偏移量
        virtual_point.virtual_point[i][0] = (int16)(x >= 0 ? floor(x + 0.5) : ceil(x - 0.5)) + offset_x;
        virtual_point.virtual_point[i][1] = 319 - offset_y - (int16)(y >= 0 ? floor(y + 0.5) : ceil(y - 0.5));

        virtual_point.virtual_point[i][0] = LIMIT(virtual_point.virtual_point[i][0],0,239);
        virtual_point.virtual_point[i][1] = LIMIT(virtual_point.virtual_point[i][1],0,319);
    }
}

/* (x,y)坐标转换为虚拟点位 */
/*   2025.3.10   */
void pointXY_to_virtual_3(void)
{
    double K_x = 0.1;           //x轴缩放系数  24m/240
    double K_y = 0.46875;       //y轴缩放系数  150m/320
    int16  offset_x = 119;      //x轴上偏移量
    int16  offset_y = 159;      //y轴上的偏移量
    for(int i = 0;i < virtual_point.number;i++)    //转换为虚拟点位坐标，并存入数组
    {
        double x = Point_3.point_XY[i][0] / K_x;
        double y = Point_3.point_XY[i][1] / K_y;
        //四舍五入转换为int16类型，并加上偏移量
        virtual_point.virtual_point[i][0] = (int16)(x >= 0 ? floor(x + 0.5) : ceil(x - 0.5)) + offset_x;
        virtual_point.virtual_point[i][1] = 319 - offset_y - (int16)(y >= 0 ? floor(y + 0.5) : ceil(y - 0.5));

        virtual_point.virtual_point[i][0] = LIMIT(virtual_point.virtual_point[i][0],0,239);
        virtual_point.virtual_point[i][1] = LIMIT(virtual_point.virtual_point[i][1],0,319);
    }
}

/* (x,y)坐标转换为虚拟点位 */
/*   2025.3.10   */
void pointXY_to_virtual_4(void)
{
    double K_x = 0.1;           //x轴缩放系数  24m/240
    double K_y = 0.46875;       //y轴缩放系数  150m/320
    int16  offset_x = 119;      //x轴上偏移量
    int16  offset_y = 159;      //y轴上的偏移量
    for(int i = 0;i < virtual_point.number;i++)    //转换为虚拟点位坐标，并存入数组
    {
        double x = Point_GuanDao.point_XY[i][0] / K_x;
        double y = Point_GuanDao.point_XY[i][1] / K_y;
        //四舍五入转换为int16类型，并加上偏移量
        virtual_point.virtual_point[i][0] = (int16)(x >= 0 ? floor(x + 0.5) : ceil(x - 0.5)) + offset_x;
        virtual_point.virtual_point[i][1] = 319 - offset_y - (int16)(y >= 0 ? floor(y + 0.5) : ceil(y - 0.5));

        virtual_point.virtual_point[i][0] = LIMIT(virtual_point.virtual_point[i][0],0,239);
        virtual_point.virtual_point[i][1] = LIMIT(virtual_point.virtual_point[i][1],0,319);
    }
}

/** 虚拟点位显示 **/
/**  2025.3.10  **/
void virtual_point_show(void)
{
    virtual_point.number = Point.number;
    pointXY_to_virtual();   //虚拟点位转换

    ips200_draw_line (100, 0, 100, 319, RGB565_GREEN);    //画y轴
    ips200_draw_line (0, 150, 239, 150, RGB565_GREEN);    //画x轴

    ips200_show_int (20, 0, virtual_point_flag, 2);   //显示当前点的 标志位(第几个点)
    ips200_show_string(20, 1*Font_size_H,"x:");                                  //显示x坐标
    ips200_show_float (36, 1*Font_size_H, Point.point_XY[(virtual_point_flag)][0], 3, 4);
    ips200_show_string(20, 2*Font_size_H,"y:");                                  //显示y坐标
    ips200_show_float (36, 2*Font_size_H, Point.point_XY[(virtual_point_flag)][1], 3, 4);

   if(virtual_point.number != 0)
    for(int i = 0;i < virtual_point.number;i++)    //描点
    {
        if(i == virtual_point_flag) {
            ips200_draw_point(virtual_point.virtual_point[i][0], virtual_point.virtual_point[i][1], RGB565_RED);        //选中 点 变红显示
            ips200_draw_point(virtual_point.virtual_point[i][0]+1, virtual_point.virtual_point[i][1]+1, RGB565_RED);
            ips200_draw_point(virtual_point.virtual_point[i][0]+1, virtual_point.virtual_point[i][1]-1, RGB565_RED);
            ips200_draw_point(virtual_point.virtual_point[i][0]-1, virtual_point.virtual_point[i][1]+1, RGB565_RED);
            ips200_draw_point(virtual_point.virtual_point[i][0]-1, virtual_point.virtual_point[i][1]+1, RGB565_RED);
        }else {
            ips200_draw_point(virtual_point.virtual_point[i][0], virtual_point.virtual_point[i][1], RGB565_BLACK);      //未选中 点
            ips200_draw_point(virtual_point.virtual_point[i][0]+1, virtual_point.virtual_point[i][1]+1, RGB565_BLACK);
            ips200_draw_point(virtual_point.virtual_point[i][0]+1, virtual_point.virtual_point[i][1]-1, RGB565_BLACK);
            ips200_draw_point(virtual_point.virtual_point[i][0]-1, virtual_point.virtual_point[i][1]+1, RGB565_BLACK);
            ips200_draw_point(virtual_point.virtual_point[i][0]-1, virtual_point.virtual_point[i][1]+1, RGB565_BLACK);
        }
   }
}


/** 虚拟点位显示 **/
/**  2025.3.10  **/
void virtual_point_show_1(void)
{
    virtual_point.number = Point_1.number;
    pointXY_to_virtual_1();   //虚拟点位转换

    ips200_draw_line (100, 0, 100, 319, RGB565_GREEN);    //画y轴
    ips200_draw_line (0, 150, 239, 150, RGB565_GREEN);    //画x轴

    ips200_show_int (20, 0, virtual_point_flag, 2);   //显示当前点的 标志位(第几个点)
    ips200_show_string(20, 1*Font_size_H,"x:");                                  //显示x坐标
    ips200_show_float (36, 1*Font_size_H, Point_1.point_XY[(virtual_point_flag)][0], 3, 4);
    ips200_show_string(20, 2*Font_size_H,"y:");                                  //显示y坐标
    ips200_show_float (36, 2*Font_size_H, Point_1.point_XY[(virtual_point_flag)][1], 3, 4);

   if(virtual_point.number != 0)
    for(int i = 0;i < virtual_point.number;i++)    //描点
    {
        if(i == virtual_point_flag) {
            ips200_draw_point(virtual_point.virtual_point[i][0], virtual_point.virtual_point[i][1], RGB565_RED);        //选中 点 变红显示
            ips200_draw_point(virtual_point.virtual_point[i][0]+1, virtual_point.virtual_point[i][1]+1, RGB565_RED);
            ips200_draw_point(virtual_point.virtual_point[i][0]+1, virtual_point.virtual_point[i][1]-1, RGB565_RED);
            ips200_draw_point(virtual_point.virtual_point[i][0]-1, virtual_point.virtual_point[i][1]+1, RGB565_RED);
            ips200_draw_point(virtual_point.virtual_point[i][0]-1, virtual_point.virtual_point[i][1]+1, RGB565_RED);
        }else {
            ips200_draw_point(virtual_point.virtual_point[i][0], virtual_point.virtual_point[i][1], RGB565_BLACK);      //未选中 点
            ips200_draw_point(virtual_point.virtual_point[i][0]+1, virtual_point.virtual_point[i][1]+1, RGB565_BLACK);
            ips200_draw_point(virtual_point.virtual_point[i][0]+1, virtual_point.virtual_point[i][1]-1, RGB565_BLACK);
            ips200_draw_point(virtual_point.virtual_point[i][0]-1, virtual_point.virtual_point[i][1]+1, RGB565_BLACK);
            ips200_draw_point(virtual_point.virtual_point[i][0]-1, virtual_point.virtual_point[i][1]+1, RGB565_BLACK);
        }
   }
}

/** 虚拟点位显示 **/
/**  2025.3.10  **/
void virtual_point_show_2(void)
{
    virtual_point.number = Point_2.number;
    pointXY_to_virtual_2();   //虚拟点位转换

    ips200_draw_line (100, 0, 100, 319, RGB565_GREEN);    //画y轴
    ips200_draw_line (0, 150, 239, 150, RGB565_GREEN);    //画x轴

    ips200_show_int (20, 0, virtual_point_flag, 2);   //显示当前点的 标志位(第几个点)
    ips200_show_string(20, 1*Font_size_H,"x:");                                  //显示x坐标
    ips200_show_float (36, 1*Font_size_H, Point_2.point_XY[(virtual_point_flag)][0], 3, 4);
    ips200_show_string(20, 2*Font_size_H,"y:");                                  //显示y坐标
    ips200_show_float (36, 2*Font_size_H, Point_2.point_XY[(virtual_point_flag)][1], 3, 4);

   if(virtual_point.number != 0)
    for(int i = 0;i < virtual_point.number;i++)    //描点
    {
        if(i == virtual_point_flag) {
            ips200_draw_point(virtual_point.virtual_point[i][0], virtual_point.virtual_point[i][1], RGB565_RED);        //选中 点 变红显示
            ips200_draw_point(virtual_point.virtual_point[i][0]+1, virtual_point.virtual_point[i][1]+1, RGB565_RED);
            ips200_draw_point(virtual_point.virtual_point[i][0]+1, virtual_point.virtual_point[i][1]-1, RGB565_RED);
            ips200_draw_point(virtual_point.virtual_point[i][0]-1, virtual_point.virtual_point[i][1]+1, RGB565_RED);
            ips200_draw_point(virtual_point.virtual_point[i][0]-1, virtual_point.virtual_point[i][1]+1, RGB565_RED);
        }else {
            ips200_draw_point(virtual_point.virtual_point[i][0], virtual_point.virtual_point[i][1], RGB565_BLACK);      //未选中 点
            ips200_draw_point(virtual_point.virtual_point[i][0]+1, virtual_point.virtual_point[i][1]+1, RGB565_BLACK);
            ips200_draw_point(virtual_point.virtual_point[i][0]+1, virtual_point.virtual_point[i][1]-1, RGB565_BLACK);
            ips200_draw_point(virtual_point.virtual_point[i][0]-1, virtual_point.virtual_point[i][1]+1, RGB565_BLACK);
            ips200_draw_point(virtual_point.virtual_point[i][0]-1, virtual_point.virtual_point[i][1]+1, RGB565_BLACK);
        }
   }
}


/** 虚拟点位显示 **/
/**  2025.3.10  **/
void virtual_point_show_3(void)
{
    virtual_point.number = Point_3.number;
    pointXY_to_virtual_3();   //虚拟点位转换

    ips200_draw_line (100, 0, 100, 319, RGB565_GREEN);    //画y轴
    ips200_draw_line (0, 150, 239, 150, RGB565_GREEN);    //画x轴

    ips200_show_int (20, 0, virtual_point_flag, 2);   //显示当前点的 标志位(第几个点)
    ips200_show_string(20, 1*Font_size_H,"x:");                                  //显示x坐标
    ips200_show_float (36, 1*Font_size_H, Point_3.point_XY[(virtual_point_flag)][0], 3, 4);
    ips200_show_string(20, 2*Font_size_H,"y:");                                  //显示y坐标
    ips200_show_float (36, 2*Font_size_H, Point_3.point_XY[(virtual_point_flag)][1], 3, 4);

   if(virtual_point.number != 0)
    for(int i = 0;i < virtual_point.number;i++)    //描点
    {
        if(i == virtual_point_flag) {
            ips200_draw_point(virtual_point.virtual_point[i][0], virtual_point.virtual_point[i][1], RGB565_RED);        //选中 点 变红显示
            ips200_draw_point(virtual_point.virtual_point[i][0]+1, virtual_point.virtual_point[i][1]+1, RGB565_RED);
            ips200_draw_point(virtual_point.virtual_point[i][0]+1, virtual_point.virtual_point[i][1]-1, RGB565_RED);
            ips200_draw_point(virtual_point.virtual_point[i][0]-1, virtual_point.virtual_point[i][1]+1, RGB565_RED);
            ips200_draw_point(virtual_point.virtual_point[i][0]-1, virtual_point.virtual_point[i][1]+1, RGB565_RED);
        }else {
            ips200_draw_point(virtual_point.virtual_point[i][0], virtual_point.virtual_point[i][1], RGB565_BLACK);      //未选中 点
            ips200_draw_point(virtual_point.virtual_point[i][0]+1, virtual_point.virtual_point[i][1]+1, RGB565_BLACK);
            ips200_draw_point(virtual_point.virtual_point[i][0]+1, virtual_point.virtual_point[i][1]-1, RGB565_BLACK);
            ips200_draw_point(virtual_point.virtual_point[i][0]-1, virtual_point.virtual_point[i][1]+1, RGB565_BLACK);
            ips200_draw_point(virtual_point.virtual_point[i][0]-1, virtual_point.virtual_point[i][1]+1, RGB565_BLACK);
        }
   }
}



/** 虚拟点位显示 **/
/**  2025.3.10  **/
void virtual_point_show_4(void)
{
    virtual_point.number = Point_GuanDao.number;
    pointXY_to_virtual_4();   //虚拟点位转换

    ips200_draw_line (100, 0, 100, 319, RGB565_GREEN);    //画y轴
    ips200_draw_line (0, 150, 239, 150, RGB565_GREEN);    //画x轴

    ips200_show_int (20, 0, virtual_point_flag, 2);   //显示当前点的 标志位(第几个点)
    ips200_show_string(20, 1*Font_size_H,"x:");                                  //显示x坐标
    ips200_show_float (36, 1*Font_size_H, Point_GuanDao.point_XY[(virtual_point_flag)][0], 3, 4);
    ips200_show_string(20, 2*Font_size_H,"y:");                                  //显示y坐标
    ips200_show_float (36, 2*Font_size_H, Point_GuanDao.point_XY[(virtual_point_flag)][1], 3, 4);

   if(virtual_point.number != 0)
    for(int i = 0;i < virtual_point.number;i++)    //描点
    {
        if(i == virtual_point_flag) {
            ips200_draw_point(virtual_point.virtual_point[i][0], virtual_point.virtual_point[i][1], RGB565_RED);        //选中 点 变红显示
            ips200_draw_point(virtual_point.virtual_point[i][0]+1, virtual_point.virtual_point[i][1]+1, RGB565_RED);
            ips200_draw_point(virtual_point.virtual_point[i][0]+1, virtual_point.virtual_point[i][1]-1, RGB565_RED);
            ips200_draw_point(virtual_point.virtual_point[i][0]-1, virtual_point.virtual_point[i][1]+1, RGB565_RED);
            ips200_draw_point(virtual_point.virtual_point[i][0]-1, virtual_point.virtual_point[i][1]+1, RGB565_RED);
        }else {
            ips200_draw_point(virtual_point.virtual_point[i][0], virtual_point.virtual_point[i][1], RGB565_BLACK);      //未选中 点
            ips200_draw_point(virtual_point.virtual_point[i][0]+1, virtual_point.virtual_point[i][1]+1, RGB565_BLACK);
            ips200_draw_point(virtual_point.virtual_point[i][0]+1, virtual_point.virtual_point[i][1]-1, RGB565_BLACK);
            ips200_draw_point(virtual_point.virtual_point[i][0]-1, virtual_point.virtual_point[i][1]+1, RGB565_BLACK);
            ips200_draw_point(virtual_point.virtual_point[i][0]-1, virtual_point.virtual_point[i][1]+1, RGB565_BLACK);
        }
   }
}


/* 消除原来的点 */
/* 2025.3.11*/
void virtual_point_clear(int16 flag)
{
    ips200_draw_point(virtual_point.virtual_point[flag][0]+1, virtual_point.virtual_point[flag][1]+1, RGB565_WHITE);
    ips200_draw_point(virtual_point.virtual_point[flag][0]+1, virtual_point.virtual_point[flag][1]-1, RGB565_WHITE);
    ips200_draw_point(virtual_point.virtual_point[flag][0]-1, virtual_point.virtual_point[flag][1]+1, RGB565_WHITE);
    ips200_draw_point(virtual_point.virtual_point[flag][0]-1, virtual_point.virtual_point[flag][1]+1, RGB565_WHITE);
    ips200_draw_point(virtual_point.virtual_point[flag][0], virtual_point.virtual_point[flag][1], RGB565_WHITE);
}
