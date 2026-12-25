/*
 * Data_transfer.c
 *
 *  Created on: 2022年1月23日
 *      Author: 86136
 */
#include "my_transfer.h"
#include "zf_common_headfile.h"
#include "stdint.h"
#define BYTE0(dwTemp)       (*(char *)(&dwTemp))
#define BYTE1(dwTemp)       (*((char *)(&dwTemp) + 1))
#define BYTE2(dwTemp)       (*((char *)(&dwTemp) + 2))
#define BYTE3(dwTemp)       (*((char *)(&dwTemp) + 3))

float warebuf[8] =  {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00};




#define uint  unsigned int
#define uchar unsigned char
void  UART_PutBuff(uart_index_enum uart,uchar *array,uchar  len);
//#define uart_putchar uart_write_string

/**************************************
函数功能：将数据用虚拟示波器表示出来
函数参数：所要发送的值
**************************************/
void virtual_Osc_send_data(int value)
{
   char value_h,value_l;
   uint8  cmdf[2] = {0x03,0xFC};    //串口调试 使用的前命令
   uint8  cmdr[2] = {0xFC,0x03};    //串口调试 使用的后命令
   UART_PutBuff(WIRELESS_UART_INDEX,cmdf,2);     //发送前命令
   value_h=value/256;  //高八位
   value_l=value%256;  //低八位
   uart_write_byte(WIRELESS_UART_INDEX,value_l);      //发送低八位
   uart_write_byte(WIRELESS_UART_INDEX,value_h);      //发送高八位
   UART_PutBuff(WIRELESS_UART_INDEX,cmdr,2);    //发送数组函数；发送后命令
}

/**************************************************
函数功能：将多个数组数据同时用虚拟示波器的图形表示出来
函数参数：array：所要发送的数组，最多支持8个数组
            len: 所发数组的长度，不得大于8
**************************************************/
void virtual_Osc_send_array(int *array,uchar len)
{
   char value_h[8],value_l[8],i;
   uint8 cmdf[2] = {0x03,0xFC};    //串口调试 使用的前命令
   uint8 cmdr[2] = {0xFC,0x03};    //串口调试 使用的后命令
   UART_PutBuff(WIRELESS_UART_INDEX,cmdf,2);     //发送前命令
   for(i=0;i<len;i++)
   {
      value_h[i]=array[i]/256;   //高八位
      value_l[i]=array[i]%256;   //低八位
      uart_write_byte(WIRELESS_UART_INDEX,value_l[i]);      //发送低八位
      uart_write_byte(WIRELESS_UART_INDEX,value_h[i]);      //发送高八位
   }
   UART_PutBuff(WIRELESS_UART_INDEX,cmdr,2);    //发送数组函数；发送后命令
}


void  UART_PutBuff(uart_index_enum uart,uchar *array,uchar  len)
{
   uchar i;
   for(i=0;i<len;i++)
   {
       uart_write_byte(uart,array[i]);
   }
}
uint8 testdatatosend[50];
/******************************/
void Test_Send_User(int16 data1, int16 data2, int16 data3)
{

    uint8 _cnt=0;
    uint8 sum=0;
    uint8 i=0;

    testdatatosend[_cnt++]=0x88;
    testdatatosend[_cnt++]=0xA1;
    testdatatosend[_cnt++]=0;

    testdatatosend[_cnt++]=BYTE1(data1);
    testdatatosend[_cnt++]=BYTE0(data1);

    testdatatosend[_cnt++]=BYTE1(data2);
    testdatatosend[_cnt++]=BYTE0(data2);

    testdatatosend[_cnt++]=BYTE1(data3);
    testdatatosend[_cnt++]=BYTE0(data3);



    testdatatosend[2] = _cnt-3;

    for(i=0;i<_cnt;i++)
        sum += testdatatosend[i];

    testdatatosend[_cnt++]=sum;

    uart_write_buffer(WIRELESS_UART_INDEX,testdatatosend,_cnt);
}
/**************************************************
函数功能：将float型数据用虚拟示波器的图形表示出来
函数参数：d1，d2，d3，d4联合体中的数据，左~右：0~xx
**************************************************/
void virtual_Osc_send_float(unsigned char d1,unsigned char d2,unsigned char d3,unsigned char d4)
{
    uint8 cmdf[2] = {0x03,0xFC};    //串口调试 使用的前命令
    uint8 cmdr[2] = {0xFC,0x03};    //串口调试 使用的后命令
    UART_PutBuff(WIRELESS_UART_INDEX,cmdf,2);     //发送前命令
    uart_write_byte(WIRELESS_UART_INDEX,d1);      //发送低八位
    uart_write_byte(WIRELESS_UART_INDEX,d2);      //发送高八位
    uart_write_byte(WIRELESS_UART_INDEX,d3);      //发送低八位
    uart_write_byte(WIRELESS_UART_INDEX,d4);      //发送高八位
    UART_PutBuff(WIRELESS_UART_INDEX,cmdr,2);    //发送数组函数；发送后命令
}
/**************************************************
函数功能：将float型数据用虚拟示波器的图形表示出来(vofa)
函数参数：fltData需要显示的float型数据
       d1，d2，d3，d4联合体中的数据，左~右：0~xx
**************************************************/
void JustFloat_Test(float fltData) //justfloat 数据协议测试
{
    typedef union flt{
       float flt_price;
       unsigned char flt_buff[4];//1个price对应4个buff，想要多发数据，可以多加，但要对应个数
   }flt_VALUE;
   flt_VALUE flt_data;

   flt_data.flt_price=fltData;

    uart_write_byte(WIRELESS_UART_INDEX,flt_data.flt_buff[0]);      //发送八位
    uart_write_byte(WIRELESS_UART_INDEX,flt_data.flt_buff[1]);      //发送八位
    uart_write_byte(WIRELESS_UART_INDEX,flt_data.flt_buff[2]);      //发送八位
    uart_write_byte(WIRELESS_UART_INDEX,flt_data.flt_buff[3]);      //发送八位

}
void JustFloat_Test_end(float fltData)
{
    uint8 tail[4]={0x00, 0x00, 0x80, 0x7f}; //帧尾
    typedef union flt{
        float flt_price;
        unsigned char flt_buff[4];//1个price对应4个buff，想要多发数据，可以多加，但要对应个数
    }flt_VALUE;
    flt_VALUE flt_data;

    flt_data.flt_price=fltData;

    uart_write_byte(WIRELESS_UART_INDEX,flt_data.flt_buff[0]);      //发送八位
    uart_write_byte(WIRELESS_UART_INDEX,flt_data.flt_buff[1]);      //发送八位
    uart_write_byte(WIRELESS_UART_INDEX,flt_data.flt_buff[2]);      //发送八位
    uart_write_byte(WIRELESS_UART_INDEX,flt_data.flt_buff[3]);      //发送八位
    //发送帧尾
    UART_PutBuff(WIRELESS_UART_INDEX,tail,4); //帧尾为 0x00 0x00 0x80 0x7f
}






