#pragma once 

#include <Arduino.h>
#include "Window.h"

void setup_buttons();
void setup_button_1(Window& button_display);
void setup_button_2(Window& button_display);
void setup_button_3();
void setup_button_4();
void setup_button_5();
void update_buttons(Window& button_display);