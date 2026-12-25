/*
 * ips_show.h
 *
 *  Created on: 2025Äê1ÔÂ15ÈÕ
 *      Author: h-cc
 */

#ifndef CODE_UI_IPS_SHOW_H_
#define CODE_UI_IPS_SHOW_H_
#include "zf_common_headfile.h"

void gps_xy_show_live(void);
void show_save_point_ips(void);
void show_string_value_int(uint16 row, int value, uint8 length, const char* str);
void show_string_value_float(uint16 row, double value, uint8 in_length,uint8 fl_length, const char* str);

#endif /* CODE_UI_IPS_SHOW_H_ */
