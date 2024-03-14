#pragma once 

#include "Window.h"

extern unsigned int button_1_state;
extern unsigned int button_2_state;
extern unsigned int button_3_state;
extern unsigned int button_4_state;
extern unsigned int button_5_state;

void io_state_buttons();
void debounce_button_1(Window& button_display);
void debounce_button_2(Window& button_display);
void debounce_button_3(Window& button_display);
void debounce_button_4(Window& button_display);
void debounce_button_5(Window& button_display);
void update_buttons(Window& button_display);

int type_press_button_1();
int type_press_button_2();

unsigned long type_press_button_3();
unsigned long type_press_button_4();
unsigned long type_press_button_5();
