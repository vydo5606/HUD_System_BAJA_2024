#pragma once 

#include <Arduino.h>

#define button_1 32
#define button_2 31
#define button_3 30
#define button_4 29
#define button_5 28

#define led_1 33
#define led_2 34
#define led_3 35
#define led_4 36
#define led_5 37

String button_state_1;
String button_state_2;
String button_state_3;
String button_state_4;
String button_state_5;

int c_button_state_1;
int c_button_state_2;
int c_button_state_3;
int c_button_state_4;
int c_button_state_5;

int l_button_state_1 = LOW;
int l_button_state_2 = LOW;
int l_button_state_3 = LOW;
int l_button_state_4 = LOW;
int l_button_state_5 = LOW;

bool led_state_1 = true;
bool led_state_2 = true;
bool led_state_3 = true;
bool led_state_4 = true;
bool led_state_5 = true;

unsigned long button_d_time_1 = 0;
unsigned long button_d_time_2 = 0;
unsigned long button_d_time_3 = 0;
unsigned long button_d_time_4 = 0;
unsigned long button_d_time_5 = 0;

unsigned int debounce_default = 40; // Read the signal after 40ms

void setup_button_1();
void setup_button_2();
void setup_button_3();
void setup_button_4();
void setup_button_5();
void update_buttons();