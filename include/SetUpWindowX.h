/*
 * Purpose: This is the header file for the SetupWindowX.cpp. It includes the declaration
 * of all the windows that the LCD can render
*/
#pragma once

#include "Window.h"

void setup_windows(Window& window);  /*Combine the set up of the 5 windows(window id, static labels,
                                       dynamic labels, rows' id info*/
void setup_window_1(Window& window);
void setup_window_2(Window& window);
void setup_window_3(Window& window);
void setup_window_4(Window& window);
void setup_window_5(Window& window);
