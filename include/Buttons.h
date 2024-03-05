#pragma once 

#include "Window.h"

#define button_1 32
#define button_2 31
#define button_3 30
#define button_4 29
#define button_5 28

extern int flag_1_press;
extern int flag_2_press;
extern int flag_3_press;
extern int flag_4_press;
extern int flag_5_press;

void setup_buttons();
void setup_button_1(Window& button_display);
void setup_button_2(Window& button_display);
void setup_button_3(Window& button_display);
void setup_button_4(Window& button_display);
void setup_button_5(Window& button_display);
void update_buttons(Window& button_display);
int press_button_1();
int press_button_2();
unsigned long press_button_3();
unsigned long press_button_4();
unsigned long press_button_5();
