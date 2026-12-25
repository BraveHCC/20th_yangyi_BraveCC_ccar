/*
 * key.h
 *
 *  Created on: 2025年1月15日
 *      Author: h-cc
 */

#ifndef CODE_UI_KEY_H_
#define CODE_UI_KEY_H_
#include "zf_common_headfile.h"

extern int key_mode;
extern bool run_flag;
extern bool protect_flag;
//五向按键引脚定义
#define Key_DOWN                           P22_1
#define Key_RIGHT                          P22_3
#define Key_PRESS                          P22_2
#define Key_UP                             P22_0    //
#define Key_LEFT                           P23_1
#define Key_SW1                            P15_8
#define Key_SW2                            P20_14
#define Key_SW3                            P20_8


void keys_init(void);
uint8_t key_scan(void);
uint8_t key_scan2(void);
void keys_test(void);
void keys_control(void);


#endif /* CODE_UI_KEY_H_ */
