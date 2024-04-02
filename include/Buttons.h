#pragma once 

#include "Window.h"

extern const unsigned int button_1;
extern const unsigned int button_2;
extern const unsigned int button_3;
extern const unsigned int button_4;
extern const unsigned int button_5;

extern int flag_1_press;
extern int flag_2_press;

void io_state_buttons();
void debounce_button_1();
void debounce_button_2();
void debounce_button_3();
void debounce_button_4();
void debounce_button_5();
void update_buttons();

unsigned long get_button_state_1();
int get_button_state_2();

unsigned long type_press_button_3();
unsigned long type_press_button_4();
unsigned long type_press_button_5();
