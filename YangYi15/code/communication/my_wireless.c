/*
 * my_wireless.c
 *
 *  Created on: 2025年1月15日
 *      Author: h-cc
 */
#include <communication/my_wireless.h>

/** 无线串口发送点的坐标（x，y）  **/
void VOFAwireless_send_map (void)
{
  for(int i = 0; i <  Point.number; i++ ){
    printf("(x,y):%f,%f\n",Point.point_XY [i][0],Point.point_XY [i][1]);
  }
}
/** 无线串口实时发送坐标（x，y）**/
void VOFAwireless_send_point(void){
    printf("(x,y):%f,%f\n",gps_x,gps_y);
}


//无线串口测试函数  测试通过
void wireless_test (void)
{
    uint8_t  key_num = key_scan();
    if(key_num == 5) { //若为press
        printf("wish us sucess");
    wireless_uart_send_string ("wish us sucess");
    wireless_uart_send_byte ('\r');
    wireless_uart_send_byte ('\n');
    }
}
