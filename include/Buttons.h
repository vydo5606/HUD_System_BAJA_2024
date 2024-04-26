#pragma once 

#include "Window.h"

const unsigned int BUTTON_1_PIN = 2;
const unsigned int BUTTON_2_PIN = 3;
const unsigned int BUTTON_3_PIN = 30;
const unsigned int BUTTON_4_PIN = 29;
const unsigned int BUTTON_5_PIN = 28;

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