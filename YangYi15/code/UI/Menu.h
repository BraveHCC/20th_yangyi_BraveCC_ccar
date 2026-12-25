/*
 * Menu.h
 *
 *  Created on: 2025年2月19日
 *      Author: HCC
 */

#ifndef CODE_UI_MENU_H_
#define CODE_UI_MENU_H_
#include "zf_common_headfile.h"

#define Font_size_H      16  //字体高度
extern int place_index;
extern int value_index;
extern int press_index;
extern int point_save_type;

extern float bmx_reset;//旧车

void menu_cursor(int max_index,int start_row);    //光标
void menu_value_select(void);
void menu_value_select2(void);
void main_menu(void);
void menu_OneZero(void);
void menu_OneOne(void);
void menu_OneTwo(void);
void menu_OneThree(void);
void menu_OneFour(void);
void menu_OneFive(void);
#endif /* CODE_UI_MENU_H_ */
