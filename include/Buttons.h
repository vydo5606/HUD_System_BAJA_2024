#pragma once 

#include "Window.h"

extern const unsigned int BUTTON_1_PIN;
extern const unsigned int BUTTON_2_PIN;
extern const unsigned int BUTTON_3_PIN;
extern const unsigned int BUTTON_4_PIN;
extern const unsigned int BUTTON_5_PIN;

extern unsigned int flag_press[5];

void io_state_buttons();
void debounce_button_1();
void debounce_button_2();
void debounce_button_3();
void debounce_button_4();
void debounce_button_5();
void update_buttons();
unsigned int get_button_state_1();
void get_button_state_2();
void get_button_state_3();
void get_button_state_4();
void get_button_state_5();