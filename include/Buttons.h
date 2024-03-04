#pragma once 

#include "Window.h"

#define button_1 32
#define button_2 31
#define button_3 30
#define button_4 29
#define button_5 28

void setup_buttons();
void setup_button_1(Window& button_display);
void setup_button_2(Window& button_display);
void setup_button_3(Window& button_display);
void setup_button_4(Window& button_display);
void setup_button_5(Window& button_display);
void update_buttons(Window& button_display);
unsigned long press_button_1();
unsigned long press_button_2();
unsigned long press_button_3();
unsigned long press_button_4();
unsigned long press_button_5();
