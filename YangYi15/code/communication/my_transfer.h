/* Data_transfer.h
 *
 *  Created on: 2022Äê1ÔÂ23ÈÕ
 *      Author: 86136
 */

#ifndef CODE_DATA_TRANSFER_H_
#define CODE_DATA_TRANSFER_H_



#include "zf_common_headfile.h"
#define uint  unsigned int
#define uchar unsigned char

extern float warebuf[8];
extern uint8 testdatatosend[50];
void Test_Send_User(int16 data1, int16 data2, int16 data3);
void  UART_PutBuff(uart_index_enum uart,uchar *array,uchar  len);
void virtual_Osc_send_data(int value);
void virtual_Osc_send_array(int *array,uchar len);
void virtual_Osc_send_float(unsigned char d1,unsigned char d2,unsigned char d3,unsigned char d4);
void JustFloat_Test(float fltData);
void JustFloat_Test_end(float fltData);
#endif /* CODE_DATA_TRANSFER_H_ */


