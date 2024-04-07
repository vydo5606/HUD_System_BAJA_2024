#pragma once 

#include "Window.h"

extern const unsigned int button_1;
extern const unsigned int button_2;
extern const unsigned int button_3;
extern const unsigned int button_4;
extern const unsigned int button_5;

extern unsigned int flag_press[5] = {0};

void io_state_buttons();
void debounce_button_1();
void debounce_button_2();
void debounce_button_3();
void debounce_button_4();
void debounce_button_5();
void update_buttons();
void get_button_state_1();
void get_button_state_2();
void get_button_state_3();
void get_button_state_4();
void get_button_state_5();